#include "LightComponent.h"

#include "ViewportCamera.h"


int LightComponent::Init()
{
	Super::Init();

	CreateShadowData();
	return 0;
}

void LightComponent::Start()
{
	Super::Start();
}

void LightComponent::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	LightContext.Position = GetWorldPosition().ToGlmVec();
	//getting the down vector als default for directional light
	LightContext.Direction = GetWorldTransform().GetDownVector().ToGlmVec();

	//std::cout << GetWorldPosition().X << " " << GetWorldPosition().Y << " " << GetWorldPosition().Z << "\n";


	

}



int LightComponent::DeInit()
{
	Super::DeInit();
	if (ShadowData) ShadowData->DeInit();
	return 0;
}

void LightComponent::CreateShadowData()
{

	ShadowData = std::make_unique<ShadowMap>();
	ShadowData->Init(LightContext.Type);
	ENGINE_LOG("Shadow Frame buffer Complete for: " + GetName(), LogCategory::GameComponent, LogType::Success);
	
	
}

void LightComponent::UpdateShadowMatrix(const std::shared_ptr<ViewportCamera>& camera)
{
	if (!ShadowData)
		CreateShadowData();

	if (LightContext.Type == LightType::DirectionalLight)
	{
		glm::vec3 lightDir = glm::normalize(LightContext.Direction);

		float focusDist = 20.0f; // how far in front of camera shadows should follow
		glm::vec3 shadowCenter = camera->Position + camera->Front * focusDist;

		float orthoSize = 50.0f;
		float near_plane = 1.0f;
		float far_plane = 300.0f;
		
		glm::mat4 lightProj = glm::ortho(-orthoSize, orthoSize, -orthoSize, orthoSize, near_plane, far_plane);
		glm::vec3 lightPos = shadowCenter - lightDir * 200.0f;
		glm::mat4 lightView = glm::lookAt(lightPos, shadowCenter, glm::vec3(0, 1, 0));

		// Stabilize shadows across texels
		float shadowMapResolution = static_cast<float>(ShadowData->DirLightShadowResolution);
		float texelsPerUnit = shadowMapResolution / (2.0f * orthoSize);

		glm::vec4 shadowOrigin = lightProj * lightView * glm::vec4(shadowCenter, 1.0f);
		shadowOrigin *= texelsPerUnit;

		glm::vec4 roundedOrigin = glm::round(shadowOrigin);
		glm::vec4 offset = (roundedOrigin - shadowOrigin) / texelsPerUnit;

		shadowCenter += glm::transpose(glm::mat3(lightView)) * glm::vec3(offset);

		lightPos = shadowCenter - lightDir * 200.0f;
		lightView = glm::lookAt(lightPos, shadowCenter, glm::vec3(0, 1, 0));

		ShadowData->LightSpaceMatrix = lightProj * lightView;
	}
	else if (LightContext.Type == LightType::SpotLight)
	{
		glm::vec3 lightPos = LightContext.Position;
		glm::vec3 lightDir = glm::normalize(LightContext.Direction);
		glm::vec3 lightTarget = lightPos + lightDir;

		float fov = LightContext.OuterCutoff * 2.0f; // spotlight cone angle
		float aspect = 1.0f;
		float near_plane = 0.1f;
		float far_plane = 100.0f;

		glm::mat4 lightProj = glm::perspective(glm::radians(fov), aspect, near_plane, far_plane);
		glm::mat4 lightView = glm::lookAt(lightPos, lightTarget, glm::vec3(0, 1, 0));

		ShadowData->LightSpaceMatrix = lightProj * lightView;
	}
	else if (LightContext.Type == LightType::PointLight)
	{
		glm::vec3 lightPos = LightContext.Position;
		float near_plane = ShadowData->NearPlane;
		float far_plane = ShadowData->FarPlane;

		glm::mat4 shadowProj = glm::perspective(glm::radians(90.0f), 1.0f, near_plane, far_plane);

		ShadowData->ShadowTransforms.clear();
		ShadowData->ShadowTransforms.push_back(shadowProj * glm::lookAt(lightPos, lightPos + glm::vec3(1, 0, 0), glm::vec3(0, -1, 0)));
		ShadowData->ShadowTransforms.push_back(shadowProj * glm::lookAt(lightPos, lightPos + glm::vec3(-1, 0, 0), glm::vec3(0, -1, 0)));
		ShadowData->ShadowTransforms.push_back(shadowProj * glm::lookAt(lightPos, lightPos + glm::vec3(0, 1, 0), glm::vec3(0, 0, 1)));
		ShadowData->ShadowTransforms.push_back(shadowProj * glm::lookAt(lightPos, lightPos + glm::vec3(0, -1, 0), glm::vec3(0, 0, -1)));
		ShadowData->ShadowTransforms.push_back(shadowProj * glm::lookAt(lightPos, lightPos + glm::vec3(0, 0, 1), glm::vec3(0, -1, 0)));
		ShadowData->ShadowTransforms.push_back(shadowProj * glm::lookAt(lightPos, lightPos + glm::vec3(0, 0, -1), glm::vec3(0, -1, 0)));
	}
}


void LightComponent::SetLightType(LightType type)
{
	LightContext.Type = type;

	if (ShadowData) ShadowData->DeInit();

	CreateShadowData();
}


