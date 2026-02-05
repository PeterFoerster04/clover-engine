#pragma once
#include <memory>
#include <vector>
#include <glm/glm.hpp>
#include "glad.h"

class BaseShader;
//used for physics raycast debugging
class BasicDebugLineRenderer
{
public:
    void Init();
    void Render(const std::vector<glm::vec3>& vertices, const std::vector<glm::vec3>& colors, const glm::mat4& viewProj);
    void Shutdown();

private:
    GLuint vao = 0, vbo = 0, cbo = 0;
    std::shared_ptr<BaseShader> shader;
};

