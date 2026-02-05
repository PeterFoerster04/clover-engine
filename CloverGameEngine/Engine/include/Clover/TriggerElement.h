#pragma once
#include "GameElement.h"

class TriggerComponent;

class TriggerElement : public GameElement
{
	using Super = GameElement;
public:
	std::shared_ptr<TriggerComponent> TriggerComp;


	void AddComponents() override;
	int Init() override;
	void Start() override;
	void Tick(float DeltaTime) override;
	int DeInit() override;

	std::string GetClassName() const override { return "TriggerElement"; }
};
REGISTER_GAME_ELEMENT(TriggerElement);
