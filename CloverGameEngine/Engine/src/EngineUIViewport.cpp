#include "EngineUIViewport.h"

#include <glm/fwd.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "EngineUIManager.h"
#include "EngineUIToolbar.h"
#include "EngineUIWindowInputContext.h"
#include "Transform.h"
#include "Viewport.h"
#include "ViewportCamera.h"
#include "GameElement.h"
#include "MeshComponent.h"
#include "PhysicsEngine.h"

int EngineUIViewport::Init()
{
	ExistingViewport = UIManager.lock()->ExistingViewport;

	ViewportToolbar = std::make_shared<EngineUIToolbar>(ToolbarForViewportName, UIManager.lock());
	ViewportToolbar->Init();

	return 0;
}

void EngineUIViewport::RenderWindow()
{

	glDisable(GL_FRAMEBUFFER_SRGB);
	//NEVER FORGET TO CALL THIS FUCKING SHITTY LINE -_-
	//otherwise gizmo will not work...
	ImGuizmo::BeginFrame();

	
	ImGui::Begin(WindowTitle.c_str());



	ViewportIsHovered = ImGui::IsWindowHovered(ImGuiHoveredFlags_AllowWhenBlockedByActiveItem);
	ImVec2 viewportTopLeft = ImGui::GetCursorScreenPos();
	ImVec2 avail = ImGui::GetContentRegionAvail();
	float availW = avail.x;
	float availH = avail.y;
	ImVec2 cursorPos = ImGui::GetCursorScreenPos();
	ImVec2 mousePos = ImGui::GetMousePos();
	LastRelativeMouseScreenPos = glm::vec2(mousePos.x - cursorPos.x, mousePos.y - cursorPos.y);


	

	ViewportContext& ctx = ExistingViewport.lock()->GetContext();

	if (abs(availW - ctx.ViewportWidth) > 1 || abs(availH - ctx.ViewportHeight) > 1) {
		ctx.ViewportWidth = availW;
		ctx.ViewportHeight = availH;
		ExistingViewport.lock()->CreateOrResizeFBO();
	}

	GLuint Tex = ExistingViewport.lock()->colorTex;
	ImTextureID texID = (ImTextureID)(intptr_t)Tex;

	ImGui::Image(texID, avail, ImVec2(0, 1), ImVec2(1, 0));

	//std::cout << availW << " " << availH << "\n";

	if (GlobalEngineInputContext.ViewportHovered && ImGui::IsMouseClicked(ImGuiMouseButton_Left))
	{
		ClickedIntoViewport = true;

		//Physics RayCast Example
		//float y = ExistingViewport.lock()->GetContext().ViewportHeight;
		//float x = ExistingViewport.lock()->GetContext().ViewportWidth;

		//Vector from = Vector::GlmVecToVector(ExistingViewport.lock()->ViewportCam->Position);
		//Vector to = from + ExistingViewport.lock()->ViewportCam->ScreenToWorldDirection(LastRelativeMouseScreenPos, glm::vec2(x, y)) * 100.0f;

		//RaycastHitResult hit = CloverPhysicsEngine::RayCast(from, to);

		//if (hit.Hit)
		//{
		//	std::cout << hit.HitElement.lock()->GetName()<<"\n";
		//}

	}


	//GIZMO RENDERING

	//TODO: not only manipulate the last element, but also all the ones selected
	if (UIManager.lock()->SelectedGameElements.empty())
	{

		//Toolbar Rendering
		ViewportToolbar->ToolbarPos = viewportTopLeft;
		ViewportToolbar->ViewportSizeX = availW;
		ViewportToolbar->RenderWindow();

		ImGui::End();
		return;
	}
	glm::mat4 elementTransform = UIManager.lock()->SelectedGameElements.back()->GetWorldTransform().ToMatrix();

	ImGuizmo::SetOrthographic(false); // perspective
	ImGuizmo::SetDrawlist(ImGui::GetWindowDrawList()); // default ImGui draw list

	ImVec2 gizmoPos = ImGui::GetItemRectMin();// top left corner of last item (the Image)
	ImVec2 gizmoSize = ImGui::GetItemRectSize();// size of the Image


	ImGuizmo::SetRect(gizmoPos.x, gizmoPos.y, gizmoSize.x, gizmoSize.y);

	
	glm::mat4 viewMatrix = ExistingViewport.lock()->ViewportCam->GetViewMatrix();
	glm::mat4 projectionMatrix = ExistingViewport.lock()->ViewportCam->GetProjectionMatrix();

	//cube for debugging
	//ImGuizmo::DrawCubes(glm::value_ptr(viewMatrix), glm::value_ptr(projectionMatrix), glm::value_ptr(testMat), 1);


	ImGuizmo::Manipulate(glm::value_ptr(viewMatrix),glm::value_ptr(projectionMatrix),GizmoOperation
		, GizmoMode,glm::value_ptr(elementTransform));
	//only apply changes if the gizmo was moved
	if (ImGuizmo::IsUsing())
	{
		ClickedIntoViewport = false;
		UIManager.lock()->SelectedGameElements.back()->SetWorldTransform(Transform::MatrixToTransform(elementTransform));
		if(!UIManager.lock()->SelectedGameElements.back()->ListOfRenderComponents.empty())UIManager.lock()->SelectedGameElements.back()->ListOfRenderComponents[0]->SyncTransformToPhysicsTransform();
	}

	//Toolbar Rendering
	ViewportToolbar->ToolbarPos = viewportTopLeft;
	ViewportToolbar->ViewportSizeX = availW;
	ViewportToolbar->RenderWindow();





	ImGui::End();

	

	
	
}
