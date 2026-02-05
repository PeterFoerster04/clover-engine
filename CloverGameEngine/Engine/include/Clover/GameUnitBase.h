#pragma once

#include <string>
#include "EngineUnitBase.h"
#include "json.hpp"

// most primitive class for game functionality implementation
class GameUnitBase : public EngineUnitBase
{


	using Super = EngineUnitBase;
public:

	int Init() override;
	void Tick(float DeltaTime) override;
	int DeInit() override;


	virtual void Start();

	virtual void Serialize(nlohmann::ordered_json& out)
	{
		
	}

	virtual void Deserialize(nlohmann::ordered_json& in)
	{
		
	}

protected:
	bool IsActive = true;

	std::string GameUnitName;


public:

	bool GetActivity() { return IsActive; }
	void SetActive(bool ToggleActive) { IsActive = ToggleActive; }



	std::string GetName() const
	{
		return GameUnitName;
	}


	void SetName(const std::string& NewName)
	{
		GameUnitName = NewName;
	}
};

