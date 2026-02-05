#include "EngineUIToolbar.h"

#include <imgui.h>
#include <iostream>

#include "EngineUIButton.h"

#include "EngineUIManager.h"
#include "EngineUIViewport.h"
#include "FunctionUtility.h"
#include "Viewport.h"
#include "WorldGrid.h"


int EngineUIToolbar::Init()
{
	//binding all the toolbar buttons to functions
	
	auto WireframeFunc = Bind(UIManager.lock()->ExistingViewport.lock(), &Viewport::ToggleWireframeMode);

	ToggleWireframeButton = std::make_shared<EngineUIButton>(WireframeButtonLabel, WireframeFunc,&UIManager.lock()->EngineUIEventQueue);

	ListOfButtons.push_back(ToggleWireframeButton);


	auto ToggleGridFunc = Bind(UIManager.lock()->ExistingViewport.lock()->ViewportWorldGrid,&WorldGrid::ToggleGrid);

	ToggleGridButton = std::make_shared<EngineUIButton>(GridButtonLabel, ToggleGridFunc, &UIManager.lock()->EngineUIEventQueue);

	ListOfButtons.push_back(ToggleGridButton);

	//Gizmo functions

	auto SetGizmoTranslateFunc = Bind(UIManager.lock()->ViewportUIWindow, &EngineUIViewport::ChangeGizmoType,ImGuizmo::OPERATION::TRANSLATE);

	TranslationButton = std::make_shared<EngineUIButton>(TranslationButtonLabel,SetGizmoTranslateFunc, &UIManager.lock()->EngineUIEventQueue);

	ListOfButtons.push_back(TranslationButton);

	auto SetGizmoRotateFunc = Bind(UIManager.lock()->ViewportUIWindow, &EngineUIViewport::ChangeGizmoType, ImGuizmo::OPERATION::ROTATE);

	RotationButton = std::make_shared<EngineUIButton>(RotationButtonLabel, SetGizmoRotateFunc, &UIManager.lock()->EngineUIEventQueue);

	ListOfButtons.push_back(RotationButton);

	auto SetGizmoScaleFunc = Bind(UIManager.lock()->ViewportUIWindow, &EngineUIViewport::ChangeGizmoType, ImGuizmo::OPERATION::SCALE);

	ScaleButton = std::make_shared<EngineUIButton>(ScaleButtonLabel, SetGizmoScaleFunc, &UIManager.lock()->EngineUIEventQueue);

	ListOfButtons.push_back(ScaleButton);

	auto ToggleGizmoModeFunc = Bind(UIManager.lock()->ViewportUIWindow, &EngineUIViewport::ToggleGizmoMode);

	GizmoModeButton = std::make_shared<EngineUIButton>(GizmoModeButtonLabel, ToggleGizmoModeFunc, &UIManager.lock()->EngineUIEventQueue);

	ListOfButtons.push_back(GizmoModeButton);


	return 0;
}



void EngineUIToolbar::RenderWindow()
{

	// draw a translucent background behind buttons
	ImDrawList* drawList = ImGui::GetWindowDrawList();
	drawList->AddRectFilled(
		ImVec2(ToolbarPos.x + ViewportSizeX - ToolbarSize.x-ToolbarBGOffsetX, ToolbarPos.y+ ToolbarOffsetY-ToolbarBGOffsetY),
		ImVec2(ToolbarPos.x + ViewportSizeX - ToolbarBGOffsetX, ToolbarPos.y + ToolbarSize.y+ ToolbarOffsetY + ToolbarBGOffsetY),
		IM_COL32(0, 0, 0, 160), // black with alpha
		6.0f // corner radius
	);


	ImGui::SetCursorScreenPos(ImVec2(ToolbarPos.x + ViewportSizeX - ToolbarSize.x,ToolbarPos.y+ToolbarOffsetY));
	ImGui::BeginGroup();

	RenderAllButtons();

	ImGui::EndGroup();



}

void EngineUIToolbar::RenderAllButtons()
{
	for (std::shared_ptr<EngineUIButton>& Button : ListOfButtons)
	{
		Button->RenderButton();
		ImGui::SameLine();
	}
	
}
