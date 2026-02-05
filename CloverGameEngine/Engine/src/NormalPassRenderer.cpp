#include "NormalPassRenderer.h"

#include <complex>
#include <iostream>

#include "BaseShader.h"
#include "MeshComponent.h"
#include "MeshResource.h"
#include "ViewportCamera.h"

void NormalPassRenderer::Init(int width, int height)
{
    glGenFramebuffers(1, &normalFBO);
    glBindFramebuffer(GL_FRAMEBUFFER, normalFBO);

    glGenTextures(1, &normalTexture);
    glBindTexture(GL_TEXTURE_2D, normalTexture);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB16F, width, height, 0, GL_RGB, GL_FLOAT, NULL);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, normalTexture, 0);

    glGenTextures(1, &depthTexture);
    glBindTexture(GL_TEXTURE_2D, depthTexture);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT24, width, height, 0, GL_DEPTH_COMPONENT, GL_FLOAT, NULL);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, depthTexture, 0);

    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
        ENGINE_LOG("Normal FBO is not complete!", LogCategory::Renderer, LogType::Error);
       

    glBindFramebuffer(GL_FRAMEBUFFER, 0);

    normalShader = std::make_shared<BaseShader>("shaders/NormalPass.vert", "shaders/NormalPass.frag");
}

void NormalPassRenderer::Render(const std::vector<std::shared_ptr<MeshComponent>>& meshes,const std::shared_ptr<ViewportCamera>& RenderCam)
{
    glViewport(0, 0, Width, Height);
    glEnable(GL_DEPTH_TEST);
    glDisable(GL_BLEND);


    GLint prevFBO;
    glGetIntegerv(GL_FRAMEBUFFER_BINDING, &prevFBO);

    glBindFramebuffer(GL_FRAMEBUFFER, normalFBO);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    normalShader->use();
    normalShader->setMat4("view", RenderCam->GetViewMatrix());
    normalShader->setMat4("projection", RenderCam->GetProjectionMatrix());

    for (auto& mesh : meshes) {
        normalShader->setMat4("model", mesh->GetWorldTransform().ToMatrix());
        mesh->GetMesh()->BindAndRenderAllSubMeshes();// render using same VAO, but bound to this shader
    }

    glBindFramebuffer(GL_FRAMEBUFFER, prevFBO);
}

void NormalPassRenderer::Resize(int newWidth, int newHeight)
{
   
    Width = newWidth;
    Height = newHeight;

    glBindTexture(GL_TEXTURE_2D, normalTexture);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB16F, Width, Height, 0, GL_RGB, GL_FLOAT, nullptr);

    glBindTexture(GL_TEXTURE_2D, depthTexture);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT24, Width, Height, 0, GL_DEPTH_COMPONENT, GL_FLOAT, nullptr);

    glBindFramebuffer(GL_FRAMEBUFFER, normalFBO);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, normalTexture, 0);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, depthTexture, 0);

    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
		ENGINE_LOG("NormalPassRenderer: FBO is not complete after resize!", LogCategory::Renderer, LogType::Error);

    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}
