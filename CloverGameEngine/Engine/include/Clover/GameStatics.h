#pragma once
#include <memory>
#include "Scene.h"



class GameStatics
{
	//only engine is allowed to set the current scene
	//otherwise it can only be got

	friend class CloverEngine;
	friend class SceneSerializer;
	friend class EngineUIManager;

	static inline std::shared_ptr<Scene> CurrentScene = nullptr;

public:

	static  std::shared_ptr<Scene>& GetCurrentScene()
	{
		return CurrentScene;
	}

};
