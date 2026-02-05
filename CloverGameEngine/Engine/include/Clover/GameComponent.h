#pragma once
#include <memory>

#include "GameUnitBase.h"

class GameElement;

// most primitive component class
class GameComponent : public GameUnitBase
{

	using Super = GameUnitBase;


	std::shared_ptr<GameElement> Owner;

public:


	int Init() override;
	void Start() override;
	void Tick(float DeltaTime) override;
	int DeInit() override;

	
	std::shared_ptr<GameElement> GetOwner() const
	{
		return Owner;
	}

	void SetOwner(const std::shared_ptr<GameElement>& NewOwner)
	{
		Owner = NewOwner;
	}

	virtual std::string GetClassName() const { return "GameComponent"; }

	void Serialize(nlohmann::ordered_json& out) override;
	void Deserialize(nlohmann::ordered_json& in) override;
};



