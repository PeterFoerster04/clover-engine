#include "EngineUIElement.h"

#include <imgui.h>

int EngineUIElement::Init()
{

    return 0;
}

void EngineUIElement::RenderWindow()
{

    ImGui::Begin(WindowTitle.c_str());
    ImGui::End();
}
