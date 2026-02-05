#pragma once
#include <future>
#include <memory>
#include <vector>
#include <glm/fwd.hpp>

#include "glad.h"

class ViewportCamera;
class BaseShader;
class MeshComponent;

class NormalPassRenderer
{
public:
    void Init(int width, int height);
    void Render(const std::vector<std::shared_ptr<MeshComponent>>& meshes, const std::shared_ptr<ViewportCamera>& RenderCam);

    void Resize(int newWidth, int newHeight);

    GLuint GetNormalTexture() const { return normalTexture; }
    GLuint GetDepthTexture() const { return depthTexture; }

private:

    int Width, Height;
    GLuint normalFBO;
    GLuint normalTexture;
    GLuint depthTexture;
    std::shared_ptr<BaseShader> normalShader;
};

