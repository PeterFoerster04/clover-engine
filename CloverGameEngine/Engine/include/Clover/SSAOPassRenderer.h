#pragma once
#include <memory>

#include <vector>
#include <glm/fwd.hpp>
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>

#include "glad.h"

class BaseShader;

class SSAOPassRenderer
{
public:
    void Init(int width, int height);
    void Resize(int newWidth, int newHeight); 

    void GenerateKernelAndNoise();

    void Render(GLuint normalTex, GLuint depthTex, const glm::mat4& projection);
    void Blur();

    GLuint GetSSAOTexture() const;
    GLuint GetBlurredTexture() const;

private:
    void CreateFramebufferTextures();

    int Width, Height;

    GLuint ssaoFBO, ssaoTexture;
    GLuint blurFBO, blurredSSAOTexture;
    GLuint noiseTexture;

    std::vector<glm::vec3> kernel;
    std::shared_ptr<BaseShader> ssaoShader;
    std::shared_ptr<BaseShader> blurShader;

    GLuint quadVAO, quadVBO;

    float RandBetween(float min, float max);
};

