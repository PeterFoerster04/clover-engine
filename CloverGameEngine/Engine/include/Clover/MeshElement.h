#pragma once
#include "GameElement.h"


class MeshElement : public GameElement
{

	using Super = GameElement;
	

public:
	std::shared_ptr<MeshComponent> MeshComp;


	void AddComponents() override;
	int Init() override;
	void Start() override;
	void Tick(float DeltaTime) override;
	int DeInit() override;

	std::string GetClassName() const override { return "MeshElement"; }

};

REGISTER_GAME_ELEMENT(MeshElement);