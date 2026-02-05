#pragma once
#include "EngineUIWindow.h"

class GameElement;

class EngineUIHierarchy : public EngineUIWindow
{

public:
	EngineUIHierarchy(const std::string& Title, const std::shared_ptr<EngineUIManager>& GivenUIManager) : EngineUIWindow(Title, GivenUIManager)
	{
	}

	int Init() override;
	void RenderWindow() override;
	void DisplaySceneHierarchy();
	void DrawGameElementNode(std::shared_ptr<GameElement>& Element);


	
};

