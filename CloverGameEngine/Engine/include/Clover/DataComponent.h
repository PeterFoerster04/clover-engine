#pragma once
#include "GameComponent.h"

//base component to store data inside of a component without representation in space
class DataComponent : public GameComponent
{


	using Super = GameComponent;
public:

	int Init() override;
	void Start() override;
	void Tick(float DeltaTime) override;
	int DeInit() override;
};

