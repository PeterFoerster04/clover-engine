#include "SkyBoxComponent.h"
#include "BaseShader.h"

int SkyBoxComponent::Init()
{
	Super::Init();

	skyBoxShader = std::make_shared<BaseShader>("shaders/DefaultSkyBox.vert", "shaders/DefaultSkyBox.frag");

	return 0;
}

void SkyBoxComponent::Start()
{
	Super::Start();
}

void SkyBoxComponent::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

int SkyBoxComponent::DeInit()
{
	Super::DeInit();
	return 0;
	
}

void SkyBoxComponent::Render(const glm::mat4& view, const glm::mat4& projection)
{
	glDepthFunc(GL_LEQUAL);
	glEnable(GL_CULL_FACE);
	glCullFace(GL_FRONT);

	skyBoxShader->use();
	glm::mat4 NewView = glm::mat4(glm::mat3(view)); // Remove translation
	skyBoxShader->setMat4("view", NewView);
	skyBoxShader->setMat4("projection", projection);

	// Render the cube
	glBindVertexArray(skyboxVAO);
	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_CUBE_MAP, textureID);
	glDrawArrays(GL_TRIANGLES, 0, 36);
	glBindVertexArray(0);


	glDepthFunc(GL_LESS);

}
