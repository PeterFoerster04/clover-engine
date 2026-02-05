#pragma once
#include "GameElement.h"

class LightComponent;

class LightElement: public GameElement
{

	using Super = GameElement;
	

public:

	std::shared_ptr<LightComponent> LightComp;
	
	void AddComponents() override;
	int Init() override;
	void Start() override;
	void Tick(float DeltaTime) override;
	int DeInit() override;

	std::string GetClassName() const override { return "LightElement"; }
};
REGISTER_GAME_ELEMENT(LightElement);
