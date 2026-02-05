#pragma once

#include <memory>

#include <string>


class EngineUIManager;

//base class for engine UI 
class EngineUIElement 
{

protected:
	std::string WindowTitle;
	bool IsOpen = true;
	
	//using a weak pointer to avoid circular refrencing 
	std::weak_ptr<EngineUIManager> UIManager;

	

public:
	EngineUIElement(const std::string& title, const std::shared_ptr<EngineUIManager>& GivenUIManager) : WindowTitle(title), UIManager(GivenUIManager) {}

	virtual int Init();
	virtual void RenderWindow();

};

