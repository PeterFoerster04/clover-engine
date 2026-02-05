#pragma once

#include "glad.h"
#include "TransformComponent.h"

class ViewportCamera;

enum class LightType
{
	PointLight = 0,
	DirectionalLight = 1,
	SpotLight = 2
};

struct Light
{
private:
	LightType Type = LightType::PointLight;

public:
	glm::vec3 Position = glm::vec3(0.0f);
	glm::vec3 Direction = glm::vec3(-1.0f);
	glm::vec3 Color = glm::vec3(1.0f, 1.0f, 1.0f);
	float Intensity = 1.0f;
	float InnerCutoff = 12.5f; // degrees
	float OuterCutoff = 17.5f; // degrees

	//only light component should be able to change the light type
    //because shadow map creation depends on it
    friend class LightComponent;
};

struct ShadowMap;

class LightComponent :public TransformComponent
{
	using Super = TransformComponent;


public:


	Light LightContext;
    std::unique_ptr<ShadowMap> ShadowData;


	int Init() override;
	void Start() override;
	void Tick(float DeltaTime) override;
	int DeInit() override;

    LightType GetLightType() const
    {
        return LightContext.Type;
    }

    void SetLightType(LightType type);

    void CreateShadowData();

    void UpdateShadowMatrix(const std::shared_ptr<ViewportCamera>& camera);

    std::string GetClassName() const override { return "LightComponent"; }
};

struct ShadowMap
{
    GLuint FBO = 0;
    GLuint DepthTexture = 0;
    glm::mat4 LightSpaceMatrix;

    //const int ShadowWidth = 1024;
    //const int ShadowHeight = 1024;

    const int PointShadowResolution = 1024;
    const int DirLightShadowResolution = 8192;



    // For point light shadows
    GLuint ShadowCubemap = 0;          
    float FarPlane = 80.0f;
    float NearPlane = 0.1f;
    std::vector<glm::mat4> ShadowTransforms; //6 view projection matrices


    void Init(LightType lightType)
    {
        glGenFramebuffers(1, &FBO);

        if (lightType == LightType::PointLight)
        {
            // Allocate cubemap depth texture
            glGenTextures(1, &ShadowCubemap);
            glBindTexture(GL_TEXTURE_CUBE_MAP, ShadowCubemap);
            for (unsigned int i = 0; i < 6; ++i)
            {
                glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + i, 0, GL_DEPTH_COMPONENT,
                    PointShadowResolution, PointShadowResolution, 0, GL_DEPTH_COMPONENT, GL_FLOAT, nullptr);
            }

            glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
            glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
            glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
            glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
            glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);


            glBindFramebuffer(GL_FRAMEBUFFER, FBO);
            glFramebufferTexture(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, ShadowCubemap, 0);
            glDrawBuffer(GL_NONE);
            glReadBuffer(GL_NONE);


        }
        else
        {
            // Standard 2D depth texture for spot/directional
            glGenTextures(1, &DepthTexture);
            glBindTexture(GL_TEXTURE_2D, DepthTexture);
            glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT, DirLightShadowResolution, DirLightShadowResolution, 0,
                GL_DEPTH_COMPONENT, GL_FLOAT, nullptr);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_COMPARE_MODE, GL_NONE);
            float borderColor[] = { 1.0, 1.0, 1.0, 1.0 };
            glTexParameterfv(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR, borderColor);

            glBindFramebuffer(GL_FRAMEBUFFER, FBO);
            glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, DepthTexture, 0);
            glDrawBuffer(GL_NONE);
            glReadBuffer(GL_NONE);
        }

        if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
			ENGINE_LOG("Shadow Map FBO is not complete!", LogCategory::GameComponent, LogType::Error);

        glBindFramebuffer(GL_FRAMEBUFFER, 0);
    }


    void DeInit()
    {
        if (FBO) glDeleteFramebuffers(1, &FBO);
        if (DepthTexture) glDeleteTextures(1, &DepthTexture);
        if (ShadowCubemap) glDeleteTextures(1, &ShadowCubemap);
    }


    static GLuint GetDummyShadow2DTexture() {
        static GLuint dummyTex = 0;
        if (dummyTex == 0) {
            glGenTextures(1, &dummyTex);
            glBindTexture(GL_TEXTURE_2D, dummyTex);
            float zero = 1.0f; // white/maximum depth
            glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT32, 1, 1, 0, GL_DEPTH_COMPONENT, GL_FLOAT, &zero);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);
            float borderColor[] = { 1.0f, 1.0f, 1.0f, 1.0f };
            glTexParameterfv(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR, borderColor);
        }
        return dummyTex;
    }

    // dummy maps to fill in empty cube maps spots in array for shadow pass
    static GLuint GetDummyShadowCubeMap() {
        static GLuint dummyCube = 0;
        if (dummyCube == 0) {
            glGenTextures(1, &dummyCube);
            glBindTexture(GL_TEXTURE_CUBE_MAP, dummyCube);
            for (GLuint i = 0; i < 6; ++i) {
                float zero = 1.0f;
                glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + i, 0, GL_DEPTH_COMPONENT32, 1, 1, 0, GL_DEPTH_COMPONENT, GL_FLOAT, &zero);
            }
            glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
            glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
            glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
            glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
            glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);
        }
        return dummyCube;
    }
};
