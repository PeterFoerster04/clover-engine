#include "EngineUIButton.h"

#include <imgui.h>

void EngineUIButton::RenderButton()
{
    if (ImGui::Button(ButtonLabel.c_str())) {
        // Push the action into the event queue
        EventQueue->push(OnClickEventFunc);
    }
}
