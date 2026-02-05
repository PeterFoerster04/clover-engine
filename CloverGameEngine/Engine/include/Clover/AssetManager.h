#pragma once
#include <memory>
#include <string>
#include <vector>

class BaseResource;
class AssetLibrary;
enum class AssetType;

//stores static asset library for each project
//saves and loads the library with json file
class AssetManager
{





public:
	static inline std::shared_ptr<AssetLibrary> ProjectAssetLibrary = nullptr;

	static void Init();

	static void LoadAssets();

	static void SaveAssets();

	static void RegisterNewAsset(const std::vector<std::string>& ListOfVirtualPaths, AssetType type, const std::shared_ptr<BaseResource>& Resource, bool isEngineAsset);

};

