#include "EngineUIManager.h"

#include "Viewport.h"
#include "ViewportCamera.h"


#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>
#include <imgui_internal.h>


#include <imgui.h>
#include "ImGuizmo.h"
#include <glm/gtc/type_ptr.hpp>

#include "CloverEngine.h"
#include "EngineResourceLibrary.h"
#include "EngineUIContentBrowser.h"
#include "EngineUIElement.h"
#include "EngineUIHierarchy.h"
#include "EngineUIInspector.h"
#include "EngineUIToolbar.h"
#include "EngineUIViewport.h"
#include "EngineUIWindowInputContext.h"
#include "FunctionUtility.h"

#include "Scene.h"
#include "GameElement.h"
#include "GameStatics.h"
#include "IconsFontAwesome6.h"
#include "MeshComponent.h"
#include "MeshElement.h"
#include "MeshResource.h"
#include "PhysicsEngine.h"


int EngineUIManager::Init()
{
	Super::Init();

	IMGUI_CHECKVERSION();
	ImGui::CreateContext();
	ImGuiIO& io = ImGui::GetIO();
	io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard; // Enable keyboard controls

	//font setup
	io.Fonts->Clear(); // Clear existing fonts 
	ImFont* mainCustomFont = io.Fonts->AddFontFromFileTTF("fonts/sanchez-regular.ttf", 25.0f);
	//merging icon font into main font
	ImFontConfig config;
	config.MergeMode = true;
	config.PixelSnapH = true;
	static const ImWchar IconRanges[] = { ICON_MIN_FA, ICON_MAX_FA, 0 };
	io.Fonts->AddFontFromFileTTF("fonts/FA6FreeSolid.otf", 20.0f, &config, IconRanges);

	io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;
	io.ConfigFlags |= ImGuiConfigFlags_ViewportsEnable; 
	io.ConfigFlags |= ImGuiConfigFlags_NoMouseCursorChange;


	ImGuiStyle& style = ImGui::GetStyle();
	ImVec4* colors = style.Colors;

	style.TabRounding = 0.0f;

	ImVec4 DefaultGreen = ImVec4(0.0f, 0.9f, 0.0f, 1.0f);
	ImVec4 DefaultDarkGreen = ImVec4(0.0f, 0.5f, 0.15f, 1.0f);
	ImVec4 DefaultWhite = ImVec4(1.0f, 1.0f, 1.0f, 1.0f);
	ImVec4 DefaultVeryLightGrey = ImVec4(0.8f, 0.8f, 0.8f, 1.0f);
	ImVec4 DefaultLightGrey = ImVec4(0.7f, 0.7f, 0.7f, 1.0f);
	ImVec4 DefaultDarkGrey = ImVec4(0.3f, 0.3f, 0.3f, 1.0f);


	colors[ImGuiCol_WindowBg] = ImVec4(0.13f, 0.13f, 0.15f, 1.00f);

	colors[ImGuiCol_Button] = ImVec4(0.25f, 0.25f, 0.30f, 1.00f);
	colors[ImGuiCol_ButtonHovered] = ImVec4(0.30f, 0.30f, 0.30f, 1.00f);
	colors[ImGuiCol_ButtonActive] = DefaultDarkGreen;

	colors[ImGuiCol_Tab] = ImVec4(0.25f, 0.25f, 0.30f, 1.00f);
	colors[ImGuiCol_TabHovered] = ImVec4(0.38f, 0.38f, 0.45f, 1.00f);
	colors[ImGuiCol_TabActive] = ImVec4(0.28f, 0.28f, 0.35f, 1.00f);
	colors[ImGuiCol_TabUnfocused] = ImVec4(0.18f, 0.18f, 0.20f, 1.00f);
	colors[ImGuiCol_TabUnfocusedActive] = ImVec4(0.25f, 0.25f, 0.30f, 1.00f);


	colors[ImGuiCol_TitleBg] = ImVec4(0.15f, 0.15f, 0.18f, 1.00f);
	colors[ImGuiCol_TitleBgActive] = ImVec4(0.25f, 0.25f, 0.28f, 1.00f);
	colors[ImGuiCol_TitleBgCollapsed] = ImVec4(0.10f, 0.10f, 0.10f, 1.00f);


	colors[ImGuiCol_Border] = ImVec4(0.40f, 0.40f, 0.44f, 1.00f);
	colors[ImGuiCol_BorderShadow] = ImVec4(0.10f, 0.10f, 0.10f, 1.00f);

	colors[ImGuiCol_Header] = ImVec4(0.15f, 0.15f, 0.18f, 1.00f);
	colors[ImGuiCol_HeaderHovered] = ImVec4(0.25f, 0.25f, 0.28f, 1.00f);
	colors[ImGuiCol_HeaderActive] = DefaultDarkGreen;

	colors[ImGuiCol_DockingPreview] = DefaultVeryLightGrey;

	colors[ImGuiCol_ResizeGrip] = DefaultWhite;
	colors[ImGuiCol_ResizeGripActive] = DefaultDarkGreen;
	colors[ImGuiCol_ResizeGripHovered] = DefaultLightGrey;



	colors[ImGuiCol_TabDimmedSelectedOverline] = DefaultWhite;
	colors[ImGuiCol_TabSelectedOverline] = DefaultGreen;

	colors[ImGuiCol_MenuBarBg] = ImVec4(0.15f, 0.15f, 0.18f, 1.00f);

	colors[ImGuiCol_PopupBg] = ImVec4(0.13f, 0.13f, 0.15f, 1.00f);

	colors[ImGuiCol_FrameBg] = ImVec4(0.25f, 0.25f, 0.30f, 1.00f);
	colors[ImGuiCol_FrameBgActive] = DefaultDarkGreen;
	colors[ImGuiCol_FrameBgHovered] = ImVec4(0.25f, 0.25f, 0.28f, 1.00f);


	ImGui::GetStyle().WindowPadding = ImVec2(0,0);
	
	// Setup ImGui for GLFW + OpenGL
	ImGui_ImplGlfw_InitForOpenGL(CurrentViewportWindow, true);
	ImGui_ImplOpenGL3_Init("#version 330 core");

	CreateUIElements();
	InitUIElements();

	return 0;
}

void EngineUIManager::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
}

int EngineUIManager::DeInit()
{
	Super::DeInit();

	ImGui_ImplOpenGL3_Shutdown();
	ImGui_ImplGlfw_Shutdown();
	ImGui::DestroyContext();

	return 0;
}


void EngineUIManager::CreateUIElements()
{
	InspectorWindow = std::make_shared<EngineUIInspector>(InspectorWindowName,GetThis<EngineUIManager>());
	ContentBrowserWindow = std::make_shared<EngineUIContentBrowser>(ContentBrowserWindowName, GetThis<EngineUIManager>());
	HierarchyWindow = std::make_shared<EngineUIHierarchy>(HierarchyWindowName, GetThis<EngineUIManager>());
	ViewportUIWindow = std::make_shared<EngineUIViewport>(ViewportWindowName, GetThis<EngineUIManager>());

	ListOfEngineUIElements.push_back(InspectorWindow);
	ListOfEngineUIElements.push_back(ContentBrowserWindow);
	ListOfEngineUIElements.push_back(HierarchyWindow);
	ListOfEngineUIElements.push_back(ViewportUIWindow);
}

int EngineUIManager::InitUIElements()
{
	for (std::shared_ptr<EngineUIElement>& element : ListOfEngineUIElements)
	{
		element->Init();
	}
	return 0;
}

void EngineUIManager::RenderUI()
{
	//Start the ImGui frame
	ImGui_ImplOpenGL3_NewFrame();
	ImGui_ImplGlfw_NewFrame();
	ImGui::NewFrame();


	//ui elements need to be created and rendered in between of dockspace creation and configuration
	//otherwise imGUI does not know what windows exist to dock

	CreateDockSpace();


	RenderMenuBar();
	RenderActionBar();
	RenderEngineUIElements();

	ConfigureDockSpace();

	ImGuiIO& io = ImGui::GetIO();

	ImGui::Render();
	
	ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
	// Required for viewports
	if (io.ConfigFlags & ImGuiConfigFlags_ViewportsEnable)
	{
		GLFWwindow* backup_current_context = glfwGetCurrentContext();
		ImGui::UpdatePlatformWindows();
		ImGui::RenderPlatformWindowsDefault();
		glfwMakeContextCurrent(backup_current_context);
	}

	

}
//functions triggered by ui elements are not called and executed directly, they are put into the event queue to be handled
void EngineUIManager::ProcessEngineUIEvents()
{
	//processing all button events
	while (!EngineUIEventQueue.empty()) {

		EngineUIEventQueue.front()();  
		EngineUIEventQueue.pop();      
	}

}

void EngineUIManager::ProcessViewportClick(const std::vector<std::shared_ptr<MeshComponent>>& ListOfAllMeshComponents)
{
	if(ViewportUIWindow->ClickedIntoViewport)
	{
		float closestT = std::numeric_limits<float>::max();
		std::shared_ptr<MeshComponent> selectedMeshComp = nullptr;


		float y = ExistingViewport.lock()->GetContext().ViewportHeight;
		float x = ExistingViewport.lock()->GetContext().ViewportWidth;

		Vector from = Vector::GlmVecToVector(ExistingViewport.lock()->ViewportCam->Position);
		//std::cout << ViewportUIWindow->LastRelativeMouseScreenPos.y << " " << ViewportUIWindow->LastRelativeMouseScreenPos.x << "\n";

		Vector to = from + ExistingViewport.lock()->ViewportCam->ScreenToWorldDirection(ViewportUIWindow->LastRelativeMouseScreenPos, glm::vec2(x, y)) * MaxGameElementPickRange;
		//CloverPhysicsEngine::DrawDebugLine(from, to, Vector(1.0f, 0.0f, 0.0f));


		for (const std::shared_ptr<MeshComponent>& MeshComp : ListOfAllMeshComponents)
		{
			const glm::mat4 modelMatrix = MeshComp->GetWorldTransform().ToMatrix(); // Position, rotation, scale

			auto verts = MeshComp->GetMesh()->GetAllSubMeshVertices();
			auto indices = MeshComp->GetMesh()->GetAllSubMeshIndices();

			for (size_t i = 0; i < indices.size(); i += 3)
			{
				glm::vec3 v0 = glm::vec3(modelMatrix * glm::vec4(verts[indices[i]].Position, 1.0f));
				glm::vec3 v1 = glm::vec3(modelMatrix * glm::vec4(verts[indices[i + 1]].Position, 1.0f));
				glm::vec3 v2 = glm::vec3(modelMatrix * glm::vec4(verts[indices[i + 2]].Position, 1.0f));

				float t;

				if (RayIntersectsTriangle(from.ToGlmVec(), to.ToGlmVec(), v0, v1, v2, t) && t < closestT)
				{
					closestT = t;
					selectedMeshComp = MeshComp;
				}
			}
		}

		if (selectedMeshComp != nullptr)
		{
			// Do something with selected object
			//ENGINE_LOG("Hit bro");
			DeselectAllElements();
			SelectedGameElements.push_back(selectedMeshComp->GetOwner());
		}

		ViewportUIWindow->ClickedIntoViewport = false;
	}

}

void EngineUIManager::RenderMenuBar()
{

	if (ImGui::BeginMainMenuBar())
	{
		if (ImGui::BeginMenu("File"))
		{
			if (ImGui::MenuItem(ICON_FA_FOLDER_PLUS" New Project"))
			{
				
			}
			if (ImGui::MenuItem(ICON_FA_FOLDER_OPEN" Open Project"))
			{
				GameStatics::CurrentScene = SceneSerializer::LoadSceneFromFile("test.json");
			}
			if (ImGui::MenuItem(ICON_FA_FLOPPY_DISK" Save Project"))
			{
				SceneSerializer::SaveSceneToFile(GameStatics::GetCurrentScene(), "test.json");
			}
			ImGui::EndMenu();
		}

		if (ImGui::BeginMenu("Edit"))
		{
			if (ImGui::MenuItem(ICON_FA_SLIDERS" Editor Preferences"))
			{
				
			}
			if (ImGui::MenuItem(ICON_FA_GEAR" Project Settings"))
			{
				
			}
			ImGui::EndMenu();
		}

		ImGui::EndMainMenuBar();
	}

	



}

void EngineUIManager::RenderEngineUIElements()
{

	for (std::shared_ptr<EngineUIElement>& window : ListOfEngineUIElements)
	{
		window->RenderWindow();
	}

}

void EngineUIManager::CreateDockSpace()
{

	ImGuiWindowFlags window_flags = ImGuiWindowFlags_NoDocking;
	ImGuiViewport* viewport = ImGui::GetMainViewport();
	ImGui::SetNextWindowPos(viewport->WorkPos);
	ImGui::SetNextWindowSize(viewport->WorkSize);
	ImGui::SetNextWindowViewport(viewport->ID);
	ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.0f);
	ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);

	window_flags |= ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoCollapse |
		ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove |
		ImGuiWindowFlags_NoBringToFrontOnFocus | ImGuiWindowFlags_NoNavFocus |
		ImGuiWindowFlags_NoBackground;

	//uncomment to make docking space visible for debugging
	//window_flags &= ~ImGuiWindowFlags_NoBackground;

	ImGui::Begin("DockSpaceRoot", nullptr, window_flags);
	ImGui::PopStyleVar(2);

	// Create the dockspace
	dockspace_id = ImGui::GetID("MyDockspace");
	ImGui::DockSpace(dockspace_id, ImVec2(0.0f, 0.0f), ImGuiDockNodeFlags_NoWindowMenuButton);

}

void EngineUIManager::ConfigureDockSpace()
{


	if (firstTimeDocking)
	{
		
		ImGui::DockBuilderRemoveNode(dockspace_id); // clear previous layout
		ImGui::DockBuilderAddNode(dockspace_id, ImGuiDockNodeFlags_DockSpace);
		ImGui::DockBuilderSetNodeSize(dockspace_id, ImGui::GetMainViewport()->Size);

		ImGuiID ActionBarNode = ImGui::DockBuilderSplitNode(dockspace_id, ImGuiDir_Up, 0.0f, nullptr, &dockspace_id);
		ImGuiID HierarchyNode = ImGui::DockBuilderSplitNode(dockspace_id, ImGuiDir_Left, 0.0f, nullptr, &dockspace_id);
		ImGuiID InspectorNode = ImGui::DockBuilderSplitNode(dockspace_id, ImGuiDir_Right, 0.0f, nullptr, &dockspace_id);
		ImGuiID ContentBrowserNode = ImGui::DockBuilderSplitNode(dockspace_id, ImGuiDir_Down, 0.0f, nullptr, &dockspace_id);

		

		ImGui::DockBuilderSetNodeSize(ActionBarNode, ImVec2(100, 50));
		ImGui::DockBuilderSetNodeSize(HierarchyNode, ImVec2(350, 500));
		ImGui::DockBuilderSetNodeSize(InspectorNode, ImVec2(350, 500));
		ImGui::DockBuilderSetNodeSize(ContentBrowserNode, ImVec2(300, 350));
	
		ImGui::DockBuilderDockWindow(ActionBarName.c_str(), ActionBarNode);
		ImGui::DockBuilderDockWindow(HierarchyWindowName.c_str(), HierarchyNode);
		ImGui::DockBuilderDockWindow(ContentBrowserWindowName.c_str(), ContentBrowserNode);
		ImGui::DockBuilderDockWindow(InspectorWindowName.c_str(), InspectorNode);

		//dock the viewport into the preserved central node instead of splitting
		ImGui::DockBuilderDockWindow(ViewportWindowName.c_str(), dockspace_id);

		
		ImGui::DockBuilderFinish(dockspace_id);

		ImGuiDockNode* ActionBarDockNode = ImGui::DockBuilderGetNode(ActionBarNode);
		ActionBarDockNode->LocalFlags |= ImGuiDockNodeFlags_NoTabBar;
		ActionBarDockNode->LocalFlags |= ImGuiDockNodeFlags_NoResize;
		ActionBarDockNode->LocalFlags |= ImGuiDockNodeFlags_NoDocking;
		ActionBarDockNode->LocalFlags |= ImGuiDockNodeFlags_NoDockingOverMe;
		ActionBarDockNode->LocalFlags |= ImGuiDockNodeFlags_NoUndocking;

		// Mark the windows as docked, used so that this is not called every frame
		firstTimeDocking = false;
		ENGINE_LOG("Docked Windows one time.", LogCategory::Engine, LogType::Success);
	}

	ImGui::End();
}

//moeller trumbore traingle testfor "raycasting in viewport"

bool EngineUIManager::RayIntersectsTriangle(const glm::vec3& rayOrigin, const glm::vec3& rayDir, const glm::vec3& v0,
	const glm::vec3& v1, const glm::vec3& v2, float& t)
{
	const float EPSILON = 1e-8f;
	glm::vec3 edge1 = v1 - v0;
	glm::vec3 edge2 = v2 - v0;

	glm::vec3 h = glm::cross(rayDir, edge2);
	float a = glm::dot(edge1, h);

	if (fabs(a) < EPSILON)
		return false;

	float f = 1.0f / a;
	glm::vec3 s = rayOrigin - v0;
	float u = f * glm::dot(s, h);

	if (u < 0.0f || u > 1.0f)
		return false;

	glm::vec3 q = glm::cross(s, edge1);
	float v = f * glm::dot(rayDir, q);

	if (v < 0.0f || u + v > 1.0f)
		return false;

	// Ray intersects triangle
	t = f * glm::dot(edge2, q);
	return t > EPSILON;
}


void EngineUIManager::HandleViewportFocus()
{

	//small code snippet handles if viewport is hovered and right mouse button is held down
	GlobalEngineInputContext.ViewportHovered = ViewportUIWindow->ViewportIsHovered;
	GlobalEngineInputContext.ViewportRightClickActive = GlobalEngineInputContext.ViewportHovered &&ImGui::IsMouseDown(ImGuiMouseButton_Right);



	// Only calling this once when entering/exiting control mode
	if (GlobalEngineInputContext.ViewportRightClickActive && !ViewportIsFocused) {
		glfwSetInputMode(CurrentViewportWindow, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
		ExistingViewport.lock()->ViewportCam->firstMouse = true;
		ViewportIsFocused = true;
		CursorIsLocked = true;
	}
	else if (!GlobalEngineInputContext.ViewportRightClickActive && ViewportIsFocused) {
		glfwSetInputMode(CurrentViewportWindow, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
		ViewportIsFocused = false;
		CursorIsLocked = false;
	}
}

void EngineUIManager::RenderActionBar()
{

	ImGui::Begin(ActionBarName.c_str(), nullptr);
	
	if (ImGui::Button("Add " ICON_FA_CIRCLE_PLUS))
	{
		ImGui::OpenPopup("Add Elements");
	}

	if (ImGui::BeginPopup("Add Elements"))
	{
		// --- Meshes Category ---
		if (ImGui::BeginMenu("Meshes " ICON_FA_CUBE))
		{
			if (ImGui::Selectable(ICON_FA_CUBE " Cube"))
			{
				EngineUIEventQueue.push(Bind(Engine, &CloverEngine::SpawnMeshElement, CloverEngine::MeshSpawnType::CubeMesh));
			}
			if (ImGui::Selectable(ICON_FA_CIRCLE " Sphere"))
			{
				EngineUIEventQueue.push(Bind(Engine, &CloverEngine::SpawnMeshElement, CloverEngine::MeshSpawnType::SphereMesh));
			}
			if (ImGui::Selectable(ICON_FA_CAPSULES " Capsule"))
			{
				EngineUIEventQueue.push(Bind(Engine, &CloverEngine::SpawnMeshElement, CloverEngine::MeshSpawnType::CapsuleMesh));
			}
			if (ImGui::Selectable(ICON_FA_BATTERY_FULL " Cylinder"))
			{
				EngineUIEventQueue.push(Bind(Engine, &CloverEngine::SpawnMeshElement, CloverEngine::MeshSpawnType::CylinderMesh));
			}
			ImGui::EndMenu();
		}

		// --- Lights Category ---
		if (ImGui::BeginMenu("Lights " ICON_FA_LIGHTBULB))
		{
			if (ImGui::Selectable(ICON_FA_SUN " Directional Light"))
			{
				EngineUIEventQueue.push(Bind(Engine, &CloverEngine::SpawnLightElement, LightType::DirectionalLight));
			}
			if (ImGui::Selectable(ICON_FA_LIGHTBULB " Point Light"))
			{
				EngineUIEventQueue.push(Bind(Engine, &CloverEngine::SpawnLightElement, LightType::PointLight));
			}
			if (ImGui::Selectable(ICON_FA_BOLT " Spot Light"))
			{
				EngineUIEventQueue.push(Bind(Engine, &CloverEngine::SpawnLightElement, LightType::SpotLight));
			}
			ImGui::EndMenu();
		}

		if(ImGui::BeginMenu("Sky " ICON_FA_CLOUD))
		{
			if (ImGui::Selectable(ICON_FA_CUBE  " SkyBox"))
			{
				EngineUIEventQueue.push(Bind(Engine, &CloverEngine::SpawnSkybox));
			}
			ImGui::EndMenu();
		}

		ImGui::EndPopup();
	}




	ImGui::SameLine();
	if (ImGui::Button(ICON_FA_PAUSE,ImVec2(30,30)))
	{

	}
	ImGui::SameLine();
	if (ImGui::Button(ICON_FA_PLAY, ImVec2(30, 30)))
	{

	}
	ImGui::SameLine();
	if (ImGui::Button(ICON_FA_STOP, ImVec2(30, 30)))
	{

	}


		
	
	ImGui::End();
}

void EngineUIManager::DeselectAllElements()
{
	for (auto&& element : CurrentScene.lock()->GameElementsInScene)
	{
		element->SetSelected(false);
	}
	SelectedGameElements.clear();
}
