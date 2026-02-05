#pragma once
#include <imgui.h>
#include <vector>

#include "EngineUIElement.h"
#include "IconsFontAwesome6.h"
class EngineUIButton;

class EngineUIToolbar : public EngineUIElement
{

protected:
	std::vector<std::shared_ptr<EngineUIButton>> ListOfButtons;

	std::shared_ptr<EngineUIButton> ToggleWireframeButton;
	std::shared_ptr<EngineUIButton> ToggleGridButton;

	std::shared_ptr<EngineUIButton> TranslationButton;
	std::shared_ptr<EngineUIButton> RotationButton;
	std::shared_ptr<EngineUIButton> ScaleButton;

	std::shared_ptr<EngineUIButton> GizmoModeButton;

	std::string WireframeButtonLabel = ICON_FA_BORDER_NONE;
	std::string GridButtonLabel = ICON_FA_TABLE_CELLS_LARGE;

	std::string TranslationButtonLabel = ICON_FA_UP_DOWN_LEFT_RIGHT;
	std::string RotationButtonLabel = ICON_FA_ARROWS_ROTATE;
	std::string ScaleButtonLabel = ICON_FA_UP_RIGHT_AND_DOWN_LEFT_FROM_CENTER;

	std::string GizmoModeButtonLabel = ICON_FA_GLOBE;

public:

	EngineUIToolbar(const std::string& Title, const std::shared_ptr<EngineUIManager>& GivenUIManager) : EngineUIElement(Title,GivenUIManager)
	{


	}
	int Init() override;
	void RenderWindow() override;

	void RenderAllButtons();

	ImVec2 ToolbarPos;

	ImVec2 ToolbarSize = ImVec2(400, 30);

	float ViewportSizeX = 0.0f;

	float ToolbarBGOffsetX = 10.0f;
	float ToolbarBGOffsetY = 5.0f;

	float ToolbarOffsetY = 10.0f;


};

