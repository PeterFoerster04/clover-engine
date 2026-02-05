#include "EngineUIHierarchy.h"

#include <imgui.h>

#include "EngineUIManager.h"
#include "Scene.h"
#include "GameElement.h"
#include "IconsFontAwesome6.h"

int EngineUIHierarchy::Init()
{
	return 0;
}

void EngineUIHierarchy::RenderWindow()
{
	ImGui::Begin(WindowTitle.c_str());
	ImGui::Text(WindowTextContent.c_str());

	DisplaySceneHierarchy();
	ImGui::End();
}

void EngineUIHierarchy::DisplaySceneHierarchy()
{

	if(UIManager.lock()->CurrentScene.expired())
	{
		ENGINE_LOG("No Scene Currently Loaded",LogCategory::UI,LogType::Warning);
		return;
	}

    for (auto&& element : UIManager.lock()->CurrentScene.lock()->GameElementsInScene)
    {
		//only render and display elements that hav no parent
		//if game element has a parent, it is a child and also needs to be displayed as a child in the hierarchy 
		if(element->ParentGameElement.expired())
		{
			DrawGameElementNode(element);
		}

    }

}

void EngineUIHierarchy::DrawGameElementNode(std::shared_ptr<GameElement>& Element)
{
	ImGuiTreeNodeFlags flags = ImGuiTreeNodeFlags_OpenOnArrow;

	if (Element->GetSelected())
		flags |= ImGuiTreeNodeFlags_Selected;

	bool opened = ImGui::TreeNodeEx((void*)Element.get(), flags, "%s", Element->GetName().c_str());


	if (ImGui::IsItemClicked())
	{
		//TODO: only call the deselect if multiselect is off
		UIManager.lock()->DeselectAllElements();
		Element->SetSelected(!Element->GetSelected());
		UIManager.lock()->SelectedGameElements.push_back(Element);
		
	}

	// Context menu
	if (ImGui::BeginPopupContextItem())
	{
		if (ImGui::MenuItem(ICON_FA_ADDRESS_CARD" Rename"))
		{
			
		}
		if(ImGui::MenuItem(ICON_FA_TRASH" Delete"))
		{
			//TODO: Mark for deletion
		}
		if (ImGui::MenuItem(ICON_FA_COPY" Copy"))
		{

		}
		if(ImGui::MenuItem(ICON_FA_CLONE" Duplicate"))
		{
			
		}
		
		ImGui::EndPopup();
	}



	if (opened)
	{
		for (auto& child : Element->GetChildren())
		{
			DrawGameElementNode(child);
		}
		ImGui::TreePop();
	}

}


