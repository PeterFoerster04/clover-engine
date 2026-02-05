#pragma once
#include "GameElement.h"

//used for engine internal tests with custom subclass of game element
class TestElementSubclass : public GameElement
{

	using Super = GameElement;


public:
	std::shared_ptr<MeshComponent> MeshComp;

	void AddComponents() override;
	int Init() override;
	void Start() override;
	void Tick(float DeltaTime) override;
	int DeInit() override;

	std::string GetClassName() const override { return "TestElementSubclass"; }

};
REGISTER_GAME_ELEMENT(TestElementSubclass);
