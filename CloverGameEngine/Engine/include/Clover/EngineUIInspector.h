#pragma once
#include <glm/fwd.hpp>

#include "EngineUIWindow.h"

class TransformComponent;

class EngineUIInspector : public EngineUIWindow
{

	float ScaleMinValue = 0.005f;
public:
	EngineUIInspector(const std::string& Title, const std::shared_ptr<EngineUIManager>& GivenUIManager) : EngineUIWindow(Title ,GivenUIManager)
	{
	}

	int Init() override;
	void RenderWindow() override;
	bool IsMatrixValid(const glm::mat4& mat);

	bool DrawTransformPanel();
	void DrawComponentTreePanel();
	void DrawComponentTree(const std::shared_ptr<TransformComponent>& component);
};

