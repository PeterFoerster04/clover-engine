#include "ProjectLoader.h"

#include "AssetManager.h"
#include "Scene.h"
#include "SceneSerializer.h"

void ProjectLoader::LoadProject()
{

	AssetManager::LoadAssets();
	//if json file is empty a new blank scene will be created
	StartUpScene = SceneSerializer::LoadSceneFromFile("test.json");
}

void ProjectLoader::SaveProject()
{
	AssetManager::SaveAssets();

}

std::shared_ptr<Scene> ProjectLoader::GetLoadedStartupScene()
{
	return StartUpScene;
}
