#include "GameComponent.h"

int GameComponent::Init()
{
	Super::Init();
	ENGINE_LOG("Component Init called for: " + GameUnitName,LogCategory::GameComponent,LogType::Call);
	return 0;
}

void GameComponent::Start()
{
	Super::Start();
}

void GameComponent::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

int GameComponent::DeInit()
{
	Super::DeInit();

	return 0;
}

void GameComponent::Serialize(nlohmann::ordered_json& out)
{
	GameUnitBase::Serialize(out);
	out["type"] = GetClassName();
	out["name"] = GetName();


}

void GameComponent::Deserialize(nlohmann::ordered_json& in)
{
	GameUnitBase::Deserialize(in);


}
