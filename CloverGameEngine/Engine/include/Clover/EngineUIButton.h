#pragma once
#include <functional>
#include <queue>
#include <string>

class EngineUIButton
{


public:

	std::string ButtonLabel;
	std::function<void()> OnClickEventFunc;

	std::queue<std::function<void()>>* EventQueue;

	EngineUIButton(const std::string& Label, std::function<void()> Callback, std::queue<std::function<void()>>* EventQueue)
		: ButtonLabel(Label), OnClickEventFunc(Callback), EventQueue(EventQueue)
	{


	}
	void RenderButton();
	
};

