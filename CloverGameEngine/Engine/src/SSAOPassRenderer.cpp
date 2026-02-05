#include "SSAOPassRenderer.h"

#include <random>

#include "BaseShader.h"

void SSAOPassRenderer::Init(int width, int height)
{
    Width = width;
    Height = height;

    // Create SSAO + Blur framebuffers
    glGenFramebuffers(1, &ssaoFBO);
    glGenTextures(1, &ssaoTexture);

    glGenFramebuffers(1, &blurFBO);
    glGenTextures(1, &blurredSSAOTexture);

    CreateFramebufferTextures();
    GenerateKernelAndNoise();

    ssaoShader = std::make_shared<BaseShader>("shaders/SSAOPass.vert", "shaders/SSAOPass.frag");
    blurShader = std::make_shared<BaseShader>("shaders/SSAOBlur.vert", "shaders/SSAOBlur.frag");

    // Screen quad
    float quadVertices[] = {
        // positions   // texCoords
        -1, -1,  0, 0,
         1, -1,  1, 0,
        -1,  1,  0, 1,
         1,  1,  1, 1,
    };

    glGenVertexArrays(1, &quadVAO);
    glGenBuffers(1, &quadVBO);
    glBindVertexArray(quadVAO);
    glBindBuffer(GL_ARRAY_BUFFER, quadVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(quadVertices), quadVertices, GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)(2 * sizeof(float)));
}

void SSAOPassRenderer::Resize(int newWidth, int newHeight)
{
    Width = newWidth;
    Height = newHeight;
    CreateFramebufferTextures();
}

void SSAOPassRenderer::GenerateKernelAndNoise()
{
    kernel.clear();
    for (unsigned int i = 0; i < 64; ++i) {
        glm::vec3 sample = glm::normalize(glm::vec3(
            RandBetween(-1.0f, 1.0f),
            RandBetween(-1.0f, 1.0f),
            RandBetween(0.0f, 1.0f)
        ));
        sample *= RandBetween(0.0f, 1.0f);

        float scale = float(i) / 64.0f;
        scale = glm::mix(0.1f, 1.0f, scale * scale);
        sample *= scale;

        kernel.push_back(sample);
    }

    std::vector<glm::vec3> noise;
    for (unsigned int i = 0; i < 16; ++i) {
        noise.emplace_back(
            RandBetween(-1.0f, 1.0f),
            RandBetween(-1.0f, 1.0f),
            0.0f
        );
    }

    glGenTextures(1, &noiseTexture);
    glBindTexture(GL_TEXTURE_2D, noiseTexture);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB16F, 4, 4, 0, GL_RGB, GL_FLOAT, &noise[0]);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
}

void SSAOPassRenderer::Render(GLuint normalTex, GLuint depthTex, const glm::mat4& projection)
{
    glViewport(0, 0, Width, Height);

    GLint prevFBO;
    glGetIntegerv(GL_FRAMEBUFFER_BINDING, &prevFBO);
    glBindFramebuffer(GL_FRAMEBUFFER, ssaoFBO);
    glClear(GL_COLOR_BUFFER_BIT);

    ssaoShader->use();
    ssaoShader->setMat4("projection", projection);
    ssaoShader->setVec2("screenSize", glm::vec2(Width, Height));
    ssaoShader->setFloat("nearPlane", 0.1f); // ADD THIS
    ssaoShader->setFloat("farPlane", 100.0f);

    // kernel
    for (int i = 0; i < 64; ++i)
        ssaoShader->setVec3("samples[" + std::to_string(i) + "]", kernel[i]);

    // BIND TEXTURES
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, normalTex);
    ssaoShader->setInt("normalTex", 0);

    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, depthTex);
    ssaoShader->setInt("depthTex", 1);

    glActiveTexture(GL_TEXTURE2);
    glBindTexture(GL_TEXTURE_2D, noiseTexture);
    ssaoShader->setInt("noiseTex", 2);

    // draw quad
    glBindVertexArray(quadVAO);
    glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
    glBindFramebuffer(GL_FRAMEBUFFER, prevFBO);
}

void SSAOPassRenderer::Blur()
{

    GLint prevFBO;
    glGetIntegerv(GL_FRAMEBUFFER_BINDING, &prevFBO);

    glBindFramebuffer(GL_FRAMEBUFFER, blurFBO);
    glViewport(0, 0, Width, Height); 
    glClear(GL_COLOR_BUFFER_BIT);

    blurShader->use();
    blurShader->setVec2("screenSize", glm::vec2(Width, Height)); 
    blurShader->setInt("ssaoInput", 0);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, ssaoTexture);

    glBindVertexArray(quadVAO);
    glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
    glBindFramebuffer(GL_FRAMEBUFFER, prevFBO);

}

GLuint SSAOPassRenderer::GetSSAOTexture() const
{
	return ssaoTexture;
}

GLuint SSAOPassRenderer::GetBlurredTexture() const
{
	return blurredSSAOTexture;
}

void SSAOPassRenderer::CreateFramebufferTextures()
{
    // SSAO texture
    glBindTexture(GL_TEXTURE_2D, ssaoTexture);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RED, Width, Height, 0, GL_RED, GL_FLOAT, NULL);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

    glBindFramebuffer(GL_FRAMEBUFFER, ssaoFBO);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, ssaoTexture, 0);

    // SSAO blurred texture
    glBindTexture(GL_TEXTURE_2D, blurredSSAOTexture);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RED, Width, Height, 0, GL_RED, GL_FLOAT, NULL);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

    glBindFramebuffer(GL_FRAMEBUFFER, blurFBO);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, blurredSSAOTexture, 0);
}

//placeholder random fucntion
float SSAOPassRenderer::RandBetween(float min, float max) {
    static std::mt19937 gen(std::random_device{}());
    std::uniform_real_distribution dist(min, max);
    return dist(gen);
}