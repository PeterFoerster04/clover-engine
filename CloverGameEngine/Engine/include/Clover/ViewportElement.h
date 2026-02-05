#pragma once
#include "EngineUnitBase.h"

class ViewportElement : public EngineUnitBase
{
	using Super = EngineUnitBase;

public:

	int Init() override;
	void Tick(float DeltaTime) override;
	int DeInit() override;
	
	virtual void Render();


};

