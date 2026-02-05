#include "AssetManager.h"
#include "AssetLibrary.h"

void AssetManager::Init()
{
	ProjectAssetLibrary = std::make_shared<AssetLibrary>();
}

void AssetManager::LoadAssets()
{


}

void AssetManager::SaveAssets()
{

	//engine assets do not get serialized, they are created in the initialisation process anyway and also added to the library manually
}

void AssetManager::RegisterNewAsset(const std::vector<std::string>& ListOfVirtualPaths, AssetType type, const std::shared_ptr<BaseResource>& Resource, bool isEngineAsset)
{

	AssetData data;
	data.AllVirtualPaths = ListOfVirtualPaths;
	data.Type = type;
	data.FinishedAsset = Resource;
	data.IsEngineAsset = isEngineAsset;

	ProjectAssetLibrary->LibraryOfAllAssetsInProject.push_back(data);

}
