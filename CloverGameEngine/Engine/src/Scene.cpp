#include "Scene.h"

#include "GameElement.h"

int Scene::Init()
{
	Super::Init();
	

	return 0;
}

void Scene::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	for (std::shared_ptr<GameElement>& element : GameElementsInScene)
	{
		element->Tick(DeltaTime);
	}
}

int Scene::DeInit()
{
	Super::DeInit();
	for (std::shared_ptr<GameElement>& element : GameElementsInScene)
	{
		element->DeInit();
	}
	return 0;
}

std::shared_ptr<GameElement> Scene::InstantiateSerializedGameElementByName(const std::string& className, const std::string& name)
{
	return SceneSerializer::Create(className, GetThis<Scene>(), name);
}





