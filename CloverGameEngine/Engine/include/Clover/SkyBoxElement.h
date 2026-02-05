#pragma once
#include "GameElement.h"


class SkyBoxComponent;

class SkyBoxElement : public GameElement
{
	using Super = GameElement;

public:

	std::shared_ptr<SkyBoxComponent> SkyBoxComp;


	void AddComponents() override;
	int Init() override;
	void Start() override;
	void Tick(float DeltaTime) override;
	int DeInit() override;

	std::string GetClassName() const override { return "SkyBoxElement"; }

};

REGISTER_GAME_ELEMENT(SkyBoxElement);