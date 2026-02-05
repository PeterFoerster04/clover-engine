#pragma once
#include <memory>
#include <string>
#include <vector>
#include <glm/fwd.hpp>
#include <glm/vec3.hpp>

#include "glad.h"
class BaseShader;
class BaseTexture;

class Material
{

public:
    

    Material(const std::shared_ptr<BaseShader>& shader, const std::shared_ptr<BaseTexture>& texture) : Shader(shader), Texture(texture)
    {

    }
    Material(const std::shared_ptr<BaseShader>& shader) : Shader(shader)
    {
	    
    }
    Material() = default;

    //copy constructor to create a new material copy form an existing one
    Material(const Material& other)
    {
        //setting all the required members
        Shader = other.Shader;
        Texture = other.Texture;
        DiffuseBaseColor = other.DiffuseBaseColor;
    }

    void SetTexture(const std::shared_ptr<BaseTexture>& texture)
    {
        Texture = texture;
    }

    void SetShader(const std::shared_ptr<BaseShader>& shader)
    {
        Shader = shader;
    }

    void Use() const; // Bind shader, textures, etc.


    void SetMat4(const std::string& name, const glm::mat4& mat) const;

    void SetVec3(const std::string& name, const glm::vec3& vec) const;

    void SetInt(const std::string& name, int value) const;

    void SetFloat(const std::string& name, float value) const;

    void SetMat4Array(const std::string& name, const std::vector<glm::mat4>& matrices) const;

    void SetIntArray(const std::string& name, const std::vector<int>& values) const;

    void SetDiffuseColor(const glm::vec3& color)
    {
	    DiffuseBaseColor = color;
    }

    glm::vec3 GetDiffuseColor() const { return DiffuseBaseColor; }

    GLuint GetShaderID() const;

private:
    std::shared_ptr<BaseShader> Shader;
    std::shared_ptr<BaseTexture> Texture;
    glm::vec3 DiffuseBaseColor = glm::vec3(1.0f);


    
};

