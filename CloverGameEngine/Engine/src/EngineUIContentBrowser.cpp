#include "EngineUIContentBrowser.h"

#include <imgui.h>

int EngineUIContentBrowser::Init()
{
	return 0;
}

void EngineUIContentBrowser::RenderWindow()
{
	ImGui::Begin(WindowTitle.c_str());
	ImGui::Text(WindowTextContent.c_str());
	ImGui::End();
}
