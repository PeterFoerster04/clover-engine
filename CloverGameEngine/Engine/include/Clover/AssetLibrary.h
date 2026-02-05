#pragma once
#include <memory>
#include <string>
#include <unordered_map>

class BaseResource;
class MeshResource;


enum class AssetType
{
	Shader,
	Texture,
	Mesh

};


//this struct is there to store all the data needed to recreate assets and store the finished resource inside of it
struct AssetData
{
	//some assets contain multiple paths, like shaders
	std::vector<std::string> AllVirtualPaths;

	AssetType Type;

	std::shared_ptr<BaseResource> FinishedAsset;

	bool IsEngineAsset = false;

};


class AssetLibrary
{
public:

	

	

	//mapping virtual path for creating the specific object, to the object
	//std::unordered_map<std::string, MeshResource> LibraryOfAllMeshResourcesInProject;


	//stores all information about an asset inside of struct, also the finished pointer
	std::vector<AssetData> LibraryOfAllAssetsInProject;


	void RecreateAllAssetData();

};

