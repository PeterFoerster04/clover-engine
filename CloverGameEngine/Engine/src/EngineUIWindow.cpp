#include "EngineUIWindow.h"

#include <imgui.h>

int EngineUIWindow::Init()
{
	return 0;
}

void EngineUIWindow::RenderWindow()
{

	ImGui::Begin(WindowTitle.c_str());
	ImGui::Text(WindowTextContent.c_str());
	ImGui::End();
}
