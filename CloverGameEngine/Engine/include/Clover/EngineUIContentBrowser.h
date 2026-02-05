#pragma once
#include "EngineUIWindow.h"

class EngineUIContentBrowser : public EngineUIWindow
{

public:
	EngineUIContentBrowser(const std::string& Title, const std::shared_ptr<EngineUIManager>& GivenUIManager) : EngineUIWindow(Title, GivenUIManager)
	{
	}

	int Init() override;
	void RenderWindow() override;
};

