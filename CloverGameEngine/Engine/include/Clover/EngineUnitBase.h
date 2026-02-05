#pragma once


#include "EngineMacros.h"

//base class for all engine behaviour
class EngineUnitBase :public std::enable_shared_from_this<EngineUnitBase>
{

public:
	virtual ~EngineUnitBase() = default;
	virtual int Init() = 0;
	virtual void Tick(float DeltaTime) = 0;
	virtual int DeInit() = 0;



	template <typename Derived>
	std::shared_ptr<Derived> GetThis()
	{
		return std::dynamic_pointer_cast<Derived>(shared_from_this());
	}

};

