#pragma once
#include <memory>

#include "EngineResourceLibrary.h"
#include "LightComponent.h"
#include "MeshComponent.h"
#include "ViewportCamera.h"
#include "MeshResource.h"
#include "SkyBoxComponent.h"

class SceneRenderer
{
    std::shared_ptr<ViewportCamera> ActiveCam;
public:
    void SetActiveCamera(const std::shared_ptr<ViewportCamera>& cam) { ActiveCam = cam; }

    void RenderScene(const std::vector<std::shared_ptr<MeshComponent>>& meshComponents, 
        const std::vector<std::shared_ptr<LightComponent>>& lightComponents, const std::shared_ptr<SkyBoxComponent>& SkyBox, GLuint ssaoTexID) {

      
        glm::mat4 view = ActiveCam->GetViewMatrix();
        glm::mat4 proj = ActiveCam->GetProjectionMatrix();

        //LogActiveGPU();
        if(lightComponents.empty())
        {
            ENGINE_LOG("NO lights in scene", LogCategory::Scene, LogType::Warning);
            
        }
        // Reset all texture bindings before mesh rendering
        for (int i = 0; i < 32; ++i) {
            glActiveTexture(GL_TEXTURE0 + i);
            glBindTexture(GL_TEXTURE_2D, 0);
            glBindTexture(GL_TEXTURE_CUBE_MAP, 0);
        }
        glActiveTexture(GL_TEXTURE0); // Reset to unit 0
    	for (auto& meshComp : meshComponents) {
            meshComp->Render(view, proj,ActiveCam->Position,lightComponents,ssaoTexID); // passing required matrices for shaders of meshes
        }

        if(SkyBox != nullptr)
        {
            //render skybox last
            SkyBox->Render(view, proj);
        }
       

    }
    void LogActiveGPU()
    {
        const GLubyte* renderer = glGetString(GL_RENDERER);  // e.g., "NVIDIA GeForce RTX 3070 Laptop GPU"
        const GLubyte* vendor = glGetString(GL_VENDOR);    // e.g., "NVIDIA Corporation"
        const GLubyte* version = glGetString(GL_VERSION);   // e.g., "4.6.0 NVIDIA 531.61"

        std::cout << "[GPU INFO] Vendor  : " << vendor << "\n";
        std::cout << "[GPU INFO] Renderer: " << renderer << "\n";
        std::cout << "[GPU INFO] Version : " << version << "\n";
    }
    void RenderShadowMaps(const std::vector<std::shared_ptr<MeshComponent>>& meshComponents,
        const std::vector<std::shared_ptr<LightComponent>>& lightComponents)
    {
        glEnable(GL_DEPTH_TEST);
        glDepthFunc(GL_LESS);

        GLint prevFBO;
        glGetIntegerv(GL_FRAMEBUFFER_BINDING, &prevFBO);
        glEnable(GL_CULL_FACE);

        // Filter valid shadow-casting lights first
        std::vector<std::shared_ptr<LightComponent>> shadowCastingDirAndSpotLights;
        for (auto& light : lightComponents)
        {
            if ((light->GetLightType() == LightType::DirectionalLight || light->GetLightType() == LightType::SpotLight)
                && light->ShadowData)
            {
                shadowCastingDirAndSpotLights.push_back(light);
            }
        }

        if (!EngineResourceLibrary::DefaultShadowShader)
        {
            ENGINE_LOG("Shadow Shader not loaded", LogCategory::Engine, LogType::Error);
            return;
        }

        if(!shadowCastingDirAndSpotLights.empty())
        {
            EngineResourceLibrary::DefaultShadowShader->use();
        }
       

        // Upload lightSpaceMatrices array
        std::vector<glm::mat4> allLightMatrices;
        for (auto& light : shadowCastingDirAndSpotLights)
        {
            allLightMatrices.push_back(light->ShadowData->LightSpaceMatrix);
        }
        if (!shadowCastingDirAndSpotLights.empty())
        {
            EngineResourceLibrary::DefaultShadowShader->setMat4Array("lightSpaceMatrices", allLightMatrices);
        }
       

        // Render each light's shadow map
        int lightIndex = 0;
        for (auto& light : shadowCastingDirAndSpotLights)
        {
            glBindFramebuffer(GL_FRAMEBUFFER, light->ShadowData->FBO);
            glViewport(0, 0, light->ShadowData->DirLightShadowResolution, light->ShadowData->DirLightShadowResolution);
            glClear(GL_DEPTH_BUFFER_BIT);

            glCullFace(GL_BACK);
            glEnable(GL_POLYGON_OFFSET_FILL);
            glPolygonOffset(5.5f, 8.0f);

            // Set current light index
            EngineResourceLibrary::DefaultShadowShader->setInt("lightIndex", lightIndex);

            for (auto& meshComp : meshComponents)
            {
                glm::mat4 model = meshComp->GetWorldTransform().ToMatrix();
                EngineResourceLibrary::DefaultShadowShader->setMat4("model", model);

                meshComp->GetMesh()->BindAndRenderAllSubMeshes();
            }

            glDisable(GL_POLYGON_OFFSET_FILL);
            ++lightIndex;
        }


        //for point lights shadows

        std::vector<std::shared_ptr<LightComponent>> pointLights;
        for (auto& light : lightComponents)
        {
            if (light->GetLightType() == LightType::PointLight && light->ShadowData)
                pointLights.push_back(light);
        }

        if (!EngineResourceLibrary::PointLightShadowShader)
        {
            ENGINE_LOG("Point light shadow shader not loaded", LogCategory::Engine, LogType::Error);
            return;
        }


        for (auto& light : pointLights)
        {
            auto& shadowData = light->ShadowData;

            // Validate shadow data
            if (shadowData->FBO == 0 || shadowData->ShadowCubemap == 0) {
                std::cout << "Warning: Invalid shadow data for point light\n";
                continue;
            }
            // Check if cubemap texture is valid
            glBindTexture(GL_TEXTURE_CUBE_MAP, shadowData->ShadowCubemap);
            GLint width;
            glGetTexLevelParameteriv(GL_TEXTURE_CUBE_MAP_POSITIVE_X, 0, GL_TEXTURE_WIDTH, &width);
            if (width == 0) {
                std::cout << "Error: Invalid cubemap texture\n";
                continue;
            }

          
            glBindFramebuffer(GL_FRAMEBUFFER, shadowData->FBO);
            glViewport(0, 0, shadowData->PointShadowResolution, shadowData->PointShadowResolution);
            glClear(GL_DEPTH_BUFFER_BIT);

            //glCullFace(GL_FRONT);
            //glEnable(GL_POLYGON_OFFSET_FILL);
        	//glPolygonOffset(2.0f, 4.0f); // factor, units


            // Bind point shadow shader
            auto& shader = EngineResourceLibrary::PointLightShadowShader;
            shader->use();

            // check for shader errors
            GLenum shaderError = glGetError();
            if (shaderError != GL_NO_ERROR) {
                ENGINE_LOG(std::string("Shader use error: " + shaderError), LogCategory::Renderer, LogType::Error);
                continue;
            }

            // upload uniforms
            for (unsigned int i = 0; i < 6; ++i)
            {
                std::string uniformName = "shadowMatrices[" + std::to_string(i) + "]";
                shader->setMat4("shadowMatrices[" + std::to_string(i) + "]", light->ShadowData->ShadowTransforms[i]);
                // Check for uniform setting errors
                GLenum uniformError = glGetError();
                if (uniformError != GL_NO_ERROR) {
                    std::cout << "Error setting uniform " << uniformName << ": " << uniformError << "\n";
                    ENGINE_LOG(std::string("Error setting uniform " + uniformName + ": " + std::to_string(uniformError)), LogCategory::Renderer, LogType::Error);
                }
            }

            shader->setVec3("lightPos", light->LightContext.Position);
            shader->setFloat("farPlane", light->ShadowData->FarPlane);

            // Check for uniform errors
            GLenum uniformError = glGetError();
            if (uniformError != GL_NO_ERROR) {
                ENGINE_LOG(std::string("Error setting light uniforms: " +std::to_string(uniformError) ), LogCategory::Renderer, LogType::Error);
                continue;
            }


            // render all meshes 
            for (auto& meshComp : meshComponents)
            {
                glm::mat4 model = meshComp->GetWorldTransform().ToMatrix();
                shader->setMat4("model", model);

                meshComp->GetMesh()->BindAndRenderAllSubMeshes();

            }
            glDisable(GL_POLYGON_OFFSET_FILL);
       
        }
        glBindFramebuffer(GL_FRAMEBUFFER, prevFBO);


        // check for any remaining errors
        GLenum finalError = glGetError();
        if (finalError != GL_NO_ERROR) {
            ENGINE_LOG(std::string("OpenGL Error at end of RenderShadowMaps: " + std::to_string(finalError)), LogCategory::Renderer, LogType::Error);

        }
    }


    void UpdateLightComponentMatrices(const std::shared_ptr<ViewportCamera>& activeCamera, const std::vector<std::shared_ptr<LightComponent>>& lightComponents)
    {
        for (auto& light : lightComponents)
        {
            light->UpdateShadowMatrix(activeCamera);
        }
    }
};

