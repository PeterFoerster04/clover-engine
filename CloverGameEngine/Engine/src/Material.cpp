#include "Material.h"

#include "BaseShader.h"
#include "BaseTexture.h"
#include "EngineMacros.h"


void Material::Use() const
{
	if (!Shader)
	{
		ENGINE_LOG("No shader set for material", LogCategory::Engine, LogType::Error);
		return;
	}




	Shader->use();
	
	Shader->setVec3("diffuseColor", DiffuseBaseColor);
	//std::cout << DiffuseBaseColor.r << ", " << DiffuseBaseColor.g << ", " << DiffuseBaseColor.b << "\n";
	if (Texture) {

		
		Texture->SetActiveTexture();
		Texture->Bind();
		Shader->setInt("useTexture", 1);
		Shader->setInt("diffuseTexMap", 0);
	}
	else
	{
		Shader->setInt("useTexture", 0);
		
	}
		
}

	



void Material::SetMat4(const std::string& name, const glm::mat4& mat) const{
	if (Shader) Shader->setMat4(name, mat);
}

void Material::SetVec3(const std::string& name, const glm::vec3& vec) const
{
	if (Shader) Shader->setVec3(name, vec);
}

void Material::SetInt(const std::string& name, int value) const
{
	if (Shader) Shader->setInt(name, value);
}

void Material::SetFloat(const std::string& name, float value) const
{

	if (Shader) Shader->setFloat(name, value);
}

void Material::SetMat4Array(const std::string& name, const std::vector<glm::mat4>& matrices) const
{
	if (Shader) Shader->setMat4Array(name, matrices);
}

void Material::SetIntArray(const std::string& name, const std::vector<int>& values) const
{
	if (Shader) Shader->setIntArray(name, values);
}

GLuint Material::GetShaderID() const
{
	if (Shader) return Shader->ID;
}
