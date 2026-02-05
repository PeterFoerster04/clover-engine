#include "BasicDebugLineRenderer.h"

#include "BaseShader.h"



void BasicDebugLineRenderer::Init() {
    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &vbo);
    glGenBuffers(1, &cbo);

    glBindVertexArray(vao);

    // Position buffer
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, nullptr);

    // Color buffer
    glBindBuffer(GL_ARRAY_BUFFER, cbo);
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 0, nullptr);

    glBindVertexArray(0); 

    shader = std::make_shared<BaseShader>("shaders/BasicLineShader.vert", "shaders/BaiscLineShader.frag"); 
}

void BasicDebugLineRenderer::Render(const std::vector<glm::vec3>& verts, const std::vector<glm::vec3>& cols, const glm::mat4& viewProj) {

    if (verts.empty()) return;

    shader->use();
    shader->setMat4("uViewProj", viewProj);

    glBindVertexArray(vao);

    // Upload vertex positions
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, verts.size() * sizeof(glm::vec3), verts.data(), GL_DYNAMIC_DRAW);

    // Upload vertex colors
    glBindBuffer(GL_ARRAY_BUFFER, cbo);
    glBufferData(GL_ARRAY_BUFFER, cols.size() * sizeof(glm::vec3), cols.data(), GL_DYNAMIC_DRAW);

    glBindBuffer(GL_ARRAY_BUFFER, vbo);

    glDrawArrays(GL_LINES, 0, static_cast<GLsizei>(verts.size()));

    glBindVertexArray(0);


}

void BasicDebugLineRenderer::Shutdown() {
    glDeleteProgram(shader->ID);
    glDeleteBuffers(1, &vbo);
    glDeleteBuffers(1, &cbo);
    glDeleteVertexArrays(1, &vao);
}