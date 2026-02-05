#pragma once
#include <functional>
#include <imgui.h>
#include <queue>
#include <glm/vec3.hpp>

#include "EngineUnitBase.h"


class MeshComponent;
class CloverEngine;
class GameElement;
class Scene;
class EngineUIViewport;
class Viewport;
class EngineUIToolbar;
class EngineUIHierarchy;
class EngineUIContentBrowser;
class EngineUIInspector;
class EngineUIWindow;
class EngineUIElement;
struct GLFWwindow;

class EngineUIManager : public EngineUnitBase
{


	using Super = EngineUnitBase;

	bool firstTimeDocking = true;

	std::weak_ptr<CloverEngine> Engine;
public:

	EngineUIManager(const std::shared_ptr<Viewport>& GivenViewport, const std::weak_ptr<CloverEngine>& EngineRef) : ExistingViewport(GivenViewport)
	{
		Engine = EngineRef;
	}

	//stores all button events called
	std::queue<std::function<void()>> EngineUIEventQueue;

	std::vector<std::shared_ptr<EngineUIElement>> ListOfEngineUIElements;

	GLFWwindow* CurrentViewportWindow = nullptr;

	std::weak_ptr<Viewport> ExistingViewport;
	std::weak_ptr<Scene> CurrentScene;

	//needs to be shared to keep objects alive when selected
	std::vector<std::shared_ptr<GameElement>> SelectedGameElements;

	ImGuiID dockspace_id;

	bool ViewportIsFocused;
	bool CursorIsLocked;

	int Init() override;
	void Tick(float DeltaTime) override;
	int DeInit() override;


	void CreateUIElements();

	int InitUIElements();
	void RenderUI();
	void ProcessEngineUIEvents();
	void ProcessViewportClick(const std::vector<std::shared_ptr<MeshComponent>>& ListOfAllMeshComponents);

	void RenderMenuBar();

	void RenderEngineUIElements();
	void HandleViewportFocus();

	void RenderActionBar();

	void SetCurrentViewportWindow(GLFWwindow* Window)
	{
		CurrentViewportWindow = Window;
	}

	void SetCurrentScene(std::shared_ptr<Scene>& NewScene)
	{
		CurrentScene = NewScene;
	}

	void DeselectAllElements();

	std::shared_ptr<EngineUIInspector> InspectorWindow;
	std::shared_ptr<EngineUIContentBrowser> ContentBrowserWindow;
	std::shared_ptr<EngineUIHierarchy> HierarchyWindow;
	std::shared_ptr<EngineUIViewport> ViewportUIWindow;

	ImVec2 DefaultWindowPadding = ImVec2(10.0f, 10.f);
private:

	void CreateDockSpace();
	void ConfigureDockSpace();

	const std::string InspectorWindowName = "Inspector";
	const std::string ContentBrowserWindowName = "Content Browser";
	const std::string HierarchyWindowName = "Hierarchy";
	const std::string ViewportWindowName = "Viewport";

	const std::string ActionBarName = "###ActionBar";

	// for editor viewport object picking
	bool RayIntersectsTriangle(const glm::vec3& rayOrigin,
		const glm::vec3& rayDir,
		const glm::vec3& v0,
		const glm::vec3& v1,
		const glm::vec3& v2,
		float& t);


	float MaxGameElementPickRange = 1000.0f;
};

