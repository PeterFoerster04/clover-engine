#pragma once
#include "EngineUIElement.h"

//base class for engine ui windows
class EngineUIWindow : public EngineUIElement
{

protected:
	std::string WindowTextContent;

public:
	EngineUIWindow(const std::string& Title, const std::shared_ptr<EngineUIManager>& GivenUIManager): EngineUIElement(Title,GivenUIManager)
	{
	}


	int Init() override;
	void RenderWindow() override;
};

