#pragma once
#include <memory>
#include <vector>

#include "EngineUnitBase.h"
#include "LightComponent.h"
#include "SkyBoxComponent.h"

class GameElement;

class Scene : public EngineUnitBase
{

	

	using Super = EngineUnitBase;

	//new game elements need to be cached into here because adding them into the global list directly during the frame causes issues
	std::vector<std::shared_ptr<GameElement>> NewSpawnedCachedGameElements;

public:

	std::weak_ptr<SkyBoxComponent> SkyboxComp;

	std::vector<std::shared_ptr<GameElement>> GameElementsInScene;

	//stores all light components of game elements to pass to the render function
	//list gets filled by each instantiation of a game element, where the new element is checked for light components
	std::vector<std::shared_ptr<LightComponent>> LightComponentsToPass;

	int Init() override;
	void Tick(float DeltaTime) override;
	int DeInit() override;


	/*void AddGameElementToList(const std::shared_ptr<GameElement>& ElementToAdd)
	{
		GameElementsInScene.push_back(ElementToAdd);
	}*/

	//TODO: Add spawn Position to func.


	
	//a given subclass of GameElement is required to execute this function
	template<typename T,typename = std::enable_if_t<std::is_base_of_v<GameElement, T>>>
	std::shared_ptr<T> InstantiateGameElement(const std::string& Name)
	{
		static_assert(std::is_base_of<GameElement, T>::value, "T must derive from Base");
		std::shared_ptr<T> NewGameElement = std::make_shared<T>();

		//every game element handles initialization on its own now, since spawning
		//elements in runtime must be possible, hence the scene can now not call init for all objects anymore
		NewGameElement->SetName(Name);
		//all components are created and then initialized 
		NewGameElement->AddComponents();

		
		//all created transform components are checked for light components, they need to be stored extra to be passed to the renderer
		for (std::shared_ptr<TransformComponent>& component : NewGameElement->ListOfTransformComponents)
		{
			if (std::shared_ptr<LightComponent> lightComp = std::dynamic_pointer_cast<LightComponent>(component))
			{
				LightComponentsToPass.push_back(lightComp);
				ENGINE_LOG("Found and stored light component for GameElement: " + Name, LogCategory::GameElement, LogType::Call);
			}
			else if(std::shared_ptr<SkyBoxComponent> skyBoxComp = std::dynamic_pointer_cast<SkyBoxComponent>(component))
			{
				SkyboxComp = skyBoxComp;
				ENGINE_LOG("Found and stored SkyBox component for GameElement: " + Name, LogCategory::GameElement, LogType::Call);
			}
		}



		NewGameElement->Init();

		
		NewSpawnedCachedGameElements.push_back(NewGameElement);
		ENGINE_LOG("Created GameElement: " + Name,LogCategory::Scene,LogType::Success);
		return NewGameElement;


	}

	//this is called at the end of the frame to ensure no conflicts arise when adding new elements to the scene
	void AddNewlySpawnedElementsIntoMainList()
	{
		if (NewSpawnedCachedGameElements.empty()) return;

		GameElementsInScene.insert(GameElementsInScene.end(), NewSpawnedCachedGameElements.begin(), NewSpawnedCachedGameElements.end());
		NewSpawnedCachedGameElements.clear();
		
	}

	std::shared_ptr<GameElement> InstantiateSerializedGameElementByName(const std::string& className, const std::string& name);
};

