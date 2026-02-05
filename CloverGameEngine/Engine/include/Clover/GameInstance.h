#pragma once
#include "GameUnitBase.h"

class GameInstance : public GameUnitBase
{

	using Super = GameUnitBase;

public:
	int Init() override;
	void Start() override;
	void Tick(float DeltaTime) override;
	int DeInit() override;

};

