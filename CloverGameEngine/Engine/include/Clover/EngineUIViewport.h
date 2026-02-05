#pragma once

#include <imgui.h>
#include <ImGuizmo.h>
#include <glm/vec2.hpp>

#include "EngineUIWindow.h"

class EngineUIToolbar;
class Viewport;

class EngineUIViewport : public EngineUIWindow
{
public:

	EngineUIViewport(const std::string& Title, const std::shared_ptr<EngineUIManager>& GivenUIManager) : EngineUIWindow(Title, GivenUIManager)
	{
		
	}


	std::weak_ptr<Viewport> ExistingViewport;
	int Init() override;
	void RenderWindow() override;

	bool ViewportIsHovered;
	bool GizmoIsLocal = false;

	ImGuizmo::OPERATION GizmoOperation = ImGuizmo::OPERATION::TRANSLATE;
	ImGuizmo::MODE GizmoMode = ImGuizmo::MODE::WORLD;


	void ChangeGizmoType(ImGuizmo::OPERATION type)
	{
		GizmoOperation = type;
	}

	void ToggleGizmoMode()
	{
		GizmoIsLocal = !GizmoIsLocal;

		GizmoMode = GizmoIsLocal ? ImGuizmo::MODE::LOCAL : ImGuizmo::MODE::WORLD;

	}

	bool ClickedIntoViewport = false;
	glm::vec2 LastRelativeMouseScreenPos;
private:

	std::shared_ptr<EngineUIToolbar> ViewportToolbar;
	const std::string ToolbarForViewportName = "Viewport Toolbar";
};

