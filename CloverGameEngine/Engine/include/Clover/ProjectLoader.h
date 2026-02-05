#pragma once
#include <memory>
#include <string>

class Scene;

class ProjectLoader
{

public:

	static void LoadProject();

	static void SaveProject();


	static std::string GetCurrentProjectPath() 
	{
		return CurrentProjectPath;
	}

	static std::shared_ptr<Scene> GetLoadedStartupScene();


private:

	static inline std::shared_ptr<Scene> StartUpScene = nullptr;

	static inline std::string CurrentProjectPath = {};
};

