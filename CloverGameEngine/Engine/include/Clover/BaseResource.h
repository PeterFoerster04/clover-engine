#pragma once
#include <memory>
#include <string>

class BaseResource : public std::enable_shared_from_this<BaseResource>
{


public:
	virtual ~BaseResource() = default;

	BaseResource(bool isEngineAsset) : IsEngineAsset(isEngineAsset)
	{
		
	}

	// the path that is relative either to the project ot to the engine if it is an engine asset
	std::string VirtualPath;


	bool IsEngineAsset = false;

	//to differentiate between engine and project assets, since they use different relative paths
	void CreateVirtualPath(const std::string& path)
	{
		if(IsEngineAsset)
		{
			VirtualPath = EnginePathPrefix + path;
		}
		else
		{
			VirtualPath = ProjectPathPrefix + path;
		}

	}

	//virtual paths
	std::string EnginePathPrefix = "ENGINE://";

	std::string ProjectPathPrefix = "PROJECT://";

	//enable children of this clas to get reference to them self
	template <typename Derived>
	std::shared_ptr<Derived> GetThis()
	{
		return std::dynamic_pointer_cast<Derived>(shared_from_this());
	}

};

