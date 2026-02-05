#include "CloverEngine.h"
#include "BaseShader.h"
#include "BaseTexture.h"
#include "EngineUIManager.h"
#include "GameStatics.h"
#include "Scene.h"

#include "Viewport.h"

#include "GameElement.h"
#include "SceneRenderer.h"
#include "Material.h"
#include "MeshLoader.h"
#include "MeshResource.h"
#include "EngineResourceLibrary.h"

#include "LightElement.h"
#include "MeshElement.h"
#include "TestElementSubclass.h"
#include "ViewportElement.h"
#include "EngineUIHierarchy.h"
#include "FunctionUtility.h"
#include "NormalPassRenderer.h"
#include "PhysicsEngine.h"
#include "ProjectLoader.h"
#include "SkyBoxElement.h"
#include "SSAOPassRenderer.h"
#include "TriggerElement.h"
#include "TriggerComponent.h"


int CloverEngine::InitEngine()
{
	EngineViewport = std::make_shared<Viewport>();
	EngineViewport->Init();

	SetAppIcon(EngineViewport->GetViewportWindow());

	AssetManager::Init();

	EngineResourceLibrary::Init();
	CloverPhysicsEngine::Init();


	LoadProject();

	CurrentLoadedScene->Init();


	UIManager = std::make_shared<EngineUIManager>(EngineViewport,shared_from_this());
	
	UIManager->SetCurrentViewportWindow(EngineViewport->GetViewportWindow());
	UIManager->SetCurrentScene(CurrentLoadedScene);
	UIManager->Init();

	Renderer = std::make_shared<SceneRenderer>();
	Renderer->SetActiveCamera(EngineViewport->ViewportCam);

	NormalRenderer = std::make_shared<NormalPassRenderer>();
	NormalRenderer->Init(EngineViewport->GetContext().ViewportWidth, EngineViewport->GetContext().ViewportHeight);
	SSAORenderer = std::make_shared<SSAOPassRenderer>();
	SSAORenderer->Init(EngineViewport->GetContext().ViewportWidth, EngineViewport->GetContext().ViewportHeight);

	EngineViewport->NormalRenderer = NormalRenderer;
	EngineViewport->SSAORenderer = SSAORenderer;



	return 0;
}

void CloverEngine::RunEngine()
{
	if(EngineViewport == nullptr)
	{
		return;
	}


	while (!glfwWindowShouldClose(EngineViewport->GetViewportWindow())) {


		CalculateDeltaTimeAndFPS();
		DisplayFPSInWindow();

		//ticking/updating
		EngineViewport->Tick(static_cast<float>(DeltaTime));

		CurrentLoadedScene->Tick(static_cast<float>(DeltaTime));

		//physics 
		SyncAllKinematicMeshComponents();
		CloverPhysicsEngine::Tick(static_cast<float>(DeltaTime));
		SyncAllPhysicsMeshComponents();
		

		UIManager->Tick(static_cast<float>(DeltaTime));

		//passing the current scene to render
		EngineViewport->Render();


		NormalRenderer->Render(GetAllMeshComponents(), EngineViewport->ViewportCam);


		SSAORenderer->Render(NormalRenderer->GetNormalTexture(), NormalRenderer->GetDepthTexture(), EngineViewport->ViewportCam->GetProjectionMatrix());
		SSAORenderer->Blur();
		
		//rendering
		Renderer->UpdateLightComponentMatrices(EngineViewport->ViewportCam, CurrentLoadedScene->LightComponentsToPass);
		RenderAllMeshComponents(SSAORenderer->GetBlurredTexture());

		CloverPhysicsEngine::DebugDrawWorld(EngineViewport->ViewportCam->GetViewProjectionMatrix());

		EngineViewport->RenderViewportElements();
		EngineViewport->LateRender();

	

		//Engine UI is Rendered last
		UIManager->RenderUI();
		UIManager->ProcessEngineUIEvents();
		UIManager->ProcessViewportClick(GetAllMeshComponents());
		UIManager->HandleViewportFocus();

		//late frame executions
		CurrentLoadedScene->AddNewlySpawnedElementsIntoMainList();
	
		EngineViewport->SwapBuffers();

	}


}

int CloverEngine::ExitEngine()
{
	CurrentLoadedScene->DeInit();
	EngineViewport->DeInit();

	UIManager->DeInit();
	return 0;
}

//used for primitive mesh spawning in editor
//binded to editor button
void CloverEngine::SpawnMeshElement(MeshSpawnType type)
{

	std::shared_ptr<MeshElement> NewElement = GameStatics::GetCurrentScene()->InstantiateGameElement<MeshElement>("NewMeshElement");
	switch (type)
	{
	case CubeMesh:
		NewElement->MeshComp->SetMesh(EngineResourceLibrary::DefaultCubeMesh);
		break;
	case SphereMesh:
		NewElement->MeshComp->SetMesh(EngineResourceLibrary::DefaultSphereMesh);
		break;
	case CapsuleMesh:
		NewElement->MeshComp->SetMesh(EngineResourceLibrary::DefaultCapsuleMesh);
		break;
	case CylinderMesh:
		NewElement->MeshComp->SetMesh(EngineResourceLibrary::DefaultCylinderMesh);
		break;
	}

	NewElement->MeshComp->SetMaterial(EngineResourceLibrary::DefaultMaterial, 0);
	UIManager->DeselectAllElements();
	NewElement->SetSelected(true);
	UIManager->SelectedGameElements.push_back(NewElement);



}

void CloverEngine::SpawnLightElement(LightType type)
{
	std::shared_ptr<LightElement> NewElement = GameStatics::GetCurrentScene()->InstantiateGameElement<LightElement>("NewLightElement");

	NewElement->LightComp->SetLightType(type);

	UIManager->DeselectAllElements();
	NewElement->SetSelected(true);
	UIManager->SelectedGameElements.push_back(NewElement);
}

void CloverEngine::SpawnSkybox()
{
	std::shared_ptr<SkyBoxElement> NewElement = GameStatics::CurrentScene->InstantiateGameElement<SkyBoxElement>("NewSkybox");

	UIManager->DeselectAllElements();
	NewElement->SetSelected(true);
	UIManager->SelectedGameElements.push_back(NewElement);
}

void CloverEngine::UpdateViewport()
{
}

void CloverEngine::UpdateGame()
{
}

int CloverEngine::LoadProject()
{
	//a scene loader will be implemented here
	//now a new scene is just created every time the engine starts

	ProjectLoader::LoadProject();
	CurrentLoadedScene = ProjectLoader::GetLoadedStartupScene();

	GameStatics::CurrentScene = CurrentLoadedScene;

	//creating assets and elements here for testing
	std::shared_ptr<MeshResource> CliffMesh = MeshLoader::LoadMesh("models/Testo3.fbx");
	std::shared_ptr<MeshResource> CVMesh = MeshLoader::LoadMesh("models/Room.fbx");
	std::shared_ptr<MeshResource> Titan = MeshLoader::LoadMesh("models/TT.fbx");
	std::shared_ptr<MeshResource> PlaneMesh = MeshLoader::LoadMesh("models/DefaultPlane.fbx");


	//testing making own Materials using textures that get loaded in
	std::shared_ptr<BaseTexture> texture = std::make_shared<BaseTexture>("textures/logo5.png");
	std::shared_ptr<BaseTexture> cliffTex = std::make_shared<BaseTexture>("textures/cliff.png");

	std::shared_ptr<Material> material = std::make_shared<Material>(EngineResourceLibrary::DefaultLitShader,texture);
	std::shared_ptr<Material> cliffMat = std::make_shared<Material>(EngineResourceLibrary::DefaultLitShader, cliffTex);
	
	//game element creation

	//std::shared_ptr<SkyBoxElement> SkyBox = GameStatics::CurrentScene->InstantiateGameElement<SkyBoxElement>("Skybox");
	//
	//std::shared_ptr<TestElementSubclass> Cube = GameStatics::CurrentScene->InstantiateGameElement<TestElementSubclass>("CubeObject");
	//std::shared_ptr<TestElementSubclass> Cube2 = GameStatics::CurrentScene->InstantiateGameElement<TestElementSubclass>("CubeObject");
	//
	//std::shared_ptr<TestElementSubclass> cliff = GameStatics::CurrentScene->InstantiateGameElement<TestElementSubclass>("CliffObject");
	//std::shared_ptr<TestElementSubclass> Room = GameStatics::CurrentScene->InstantiateGameElement<TestElementSubclass>("Room");
	//std::shared_ptr<TestElementSubclass> Ship = GameStatics::CurrentScene->InstantiateGameElement<TestElementSubclass>("Ship");
	//std::shared_ptr<TestElementSubclass> Plane = GameStatics::CurrentScene->InstantiateGameElement<TestElementSubclass>("Ground");
	//
	//std::shared_ptr<LightElement> DirLight = GameStatics::CurrentScene->InstantiateGameElement<LightElement>("DirLight");
	//
	////std::shared_ptr<LightElement> Light = GameStatics::CurrentScene->InstantiateGameElement<LightElement>("LightSpot");
	////std::shared_ptr<LightElement> Light2 = GameStatics::CurrentScene->InstantiateGameElement<LightElement>("LightPoint2");
	//std::shared_ptr<LightElement> Light3 = GameStatics::CurrentScene->InstantiateGameElement<LightElement>("LightPoint3");
	////std::shared_ptr<LightElement> Light4 = GameStatics::CurrentScene->InstantiateGameElement<LightElement>("LightPoint2");
	//
	//std::shared_ptr<TriggerElement> trigger = GameStatics::CurrentScene->InstantiateGameElement<TriggerElement>("MyCoolTrigger");
	//trigger->TriggerComp->OnBeginOverlap = Bind(shared_from_this(), &CloverEngine::TestSpawnFunc);




	//editing elements here for testing

	//trigger->SetWorldPosition(Vector(10, 10, 10));
	//
	//
	//Cube->MeshComp->SetMesh(EngineResourceLibrary::DefaultCubeMesh);
	//Cube->MeshComp->SetMaterial(material,0);
	//
	//Cube->SetWorldPosition(Vector(5, 8.8f, 0));
	//Cube->SetWorldRotation(Rotator(0, 45, 0));
	//Cube->MeshComp->ChangeCollider(ColliderType::BoxCollider);
	//Cube->MeshComp->EnablePhysics(true);
	//
	//
	//Cube2->MeshComp->SetMesh(EngineResourceLibrary::DefaultCubeMesh);
	//Cube2->SetWorldPosition(Vector(0, 3.8f, 0));
	//Cube2->MeshComp->EnablePhysics(false);
	//Cube2->MeshComp->ToggleGravity(false);
	//Cube2->MeshComp->SetIsKinematic(true);
	//
	//
	//
	//cliff->MeshComp->SetMesh(CliffMesh);
	//cliff->MeshComp->SetMaterial(cliffMat, 0);
	//cliff->SetWorldPosition(Vector(0, 5.0f , -20));
	//cliff->SetWorldRotation(Rotator(0, 180, 0));
	//cliff->MeshComp->ChangeCollider(ColliderType::ConvexHullCollider);
	//cliff->MeshComp->EnablePhysics(false);
	//cliff->MeshComp->ToggleGravity(false);
	//
	//Room->MeshComp->SetMesh(CVMesh);
	//Room->SetWorldPosition(Vector(0, 0, 25));
	//Room->MeshComp->ChangeCollider(ColliderType::ComplexMeshCollider);
	//Room->MeshComp->EnablePhysics(false);
	//Room->MeshComp->ToggleGravity(false);
	//
	//Ship->MeshComp->SetMesh(Titan);
	//Ship->SetWorldPosition(Vector(0, 15, 25));
	//Ship->MeshComp->ChangeCollider(ColliderType::ConvexHullCollider);
	//Ship->MeshComp->EnablePhysics(true);
	//
	//
	//Plane->MeshComp->SetMesh(PlaneMesh);
	//Plane->MeshComp->SetMaterial(material, 0);
	//Plane->SetWorldPosition(Vector(0, -2.1f, 0));
	//
	//Plane->MeshComp->ChangeCollider(ColliderType::PlaneCollider);
	//Plane->MeshComp->EnablePhysics(false);
	//Plane->MeshComp->ToggleGravity(false);
	//Plane->MeshComp->SetWorldScale(Vector(100.0f));
	//
	//DirLight->LightComp->SetLightType(LightType::DirectionalLight);
	//DirLight->SetWorldPosition(Vector(0.0f, 1.0f, 0.0f));
	//DirLight->SetWorldRotation(Rotator(0,0,-35));





	//Light->LightComp->SetLightType(LightType::PointLight);
	//Light->LightComp->LightContext.Intensity = 1.5f;
	//Light->LightComp->LightContext.Color = glm::vec3(1.0f,1.0f,1.0f);
	//Light->SetWorldPosition(Vector(2, 1.0f, 8.0f));
	//Light->SetWorldRotation(Rotator(0,0,-35));
	
	//Light2->LightComp->SetLightType(LightType::PointLight);
	//Light2->LightComp->LightContext.Intensity = 1.5f;
	//Light2->LightComp->LightContext.Color = glm::vec3(1.0f, 0.0f, 0.0f);
	//Light2->SetWorldPosition(Vector(2.0f, 1.0f, -8.0f));
	//Light2->SetWorldRotation(Rotator(50, 0, -35));
   	
	//Light3->LightComp->SetLightType(LightType::PointLight);
	//Light3->LightComp->LightContext.Intensity = 1.5f;
	//Light3->LightComp->LightContext.Color = glm::vec3(0.0f, 0.0f, 1.0f);
	//Light3->SetWorldPosition(Vector(2, 1.0f, 25.0f));
	//Light3->SetWorldRotation(Rotator(0, 0, -35));
   	//
	//Light4->LightComp->SetLightType(LightType::PointLight);
	//Light4->LightComp->LightContext.Intensity = 1.5f;
	//Light4->LightComp->LightContext.Color = glm::vec3(.0f, 1.0f, 0.0f);
	//Light4->SetWorldPosition(Vector(2.0f, 1.0f, -15.0f));
	//Light4->SetWorldRotation(Rotator(50, 0, -35));



	return 0;
}

void CloverEngine::CalculateDeltaTimeAndFPS()
{
	double currentTime = glfwGetTime();
	DeltaTime = currentTime - LastTime;
	LastTime = currentTime;

	FrameCount++;
	FPSTimer += DeltaTime;

	//only updating fps count display every second
	if (FPSTimer >= 1.0f) {
		CurrentFPS = FrameCount;
		FrameCount = 0;
		FPSTimer = 0.0f;
	}

	


}

void CloverEngine::DisplayFPSInWindow()
{

	std::string Title = "Clover Game Engine: " + std::to_string(CurrentFPS) + " FPS";

	glfwSetWindowTitle(EngineViewport->GetViewportWindow(), Title.c_str());
}

void CloverEngine::RenderAllMeshComponents(GLuint ssaoTexID)
{
	//passing all render components from all the game elements together to the renderer
	std::vector<std::shared_ptr<MeshComponent>> allMeshComponents;

	for (const auto& element : CurrentLoadedScene->GameElementsInScene) {
		for (const auto& component : element->ListOfRenderComponents) {
			if (component && component->GetMesh() != nullptr) {
				allMeshComponents.push_back(component);
			}
		}
	}
	// render shadow maps for all components
	Renderer->RenderShadowMaps(allMeshComponents, CurrentLoadedScene->LightComponentsToPass);
	glViewport(0, 0, EngineViewport->GetContext().ViewportWidth, EngineViewport->GetContext().ViewportHeight);
	glCullFace(GL_BACK);
	glEnable(GL_DEPTH_TEST);

	// render the full scene
	Renderer->RenderScene(allMeshComponents, CurrentLoadedScene->LightComponentsToPass,CurrentLoadedScene->SkyboxComp.lock(),ssaoTexID);

}

void CloverEngine::SetAppIcon(GLFWwindow* window)
{
	GLFWimage icon;
	icon.pixels = stbi_load("textures/icons/EngineIcon.png", &icon.width, &icon.height, 0, 4); // 4 = RGBA

	if (icon.pixels) {
		glfwSetWindowIcon(window, 1, &icon);
		stbi_image_free(icon.pixels);
	}
	else {
		
		ENGINE_LOG("Failed to load icon image", LogCategory::Engine, LogType::Error);
	}
}

void CloverEngine::SyncAllPhysicsMeshComponents()
{

	std::vector<std::shared_ptr<MeshComponent>> AllPhysicsMeshes;

	for (const auto& element : CurrentLoadedScene->GameElementsInScene) {
		for (const auto& component : element->ListOfRenderComponents) {
			if (component && component->GetMesh() != nullptr&& component->GetPhysicsEnabled()) {
				AllPhysicsMeshes.push_back(component);
			}
		}
	}
	CloverPhysicsEngine::SyncAllPhysicsMeshComponents(AllPhysicsMeshes);


}

void CloverEngine::SyncAllKinematicMeshComponents()
{
	std::vector<std::shared_ptr<MeshComponent>> AllKinematicBodies;

	for (const auto& element : CurrentLoadedScene->GameElementsInScene) {
		for (const auto& component : element->ListOfRenderComponents) {
			if (component && component->GetMesh() != nullptr && component->GetPhysicsEnabled()&& component->GetIsKinematic()) {
				AllKinematicBodies.push_back(component);
			}
		}
	}
	CloverPhysicsEngine::SyncAllKinematicMeshComponents(AllKinematicBodies);
}

std::vector<std::shared_ptr<MeshComponent>> CloverEngine::GetAllMeshComponents() const
{

	std::vector<std::shared_ptr<MeshComponent>> allMeshComponents;

	for (const auto& element : CurrentLoadedScene->GameElementsInScene) {
		for (const auto& component : element->ListOfRenderComponents) {
			if (component && component->GetMesh() != nullptr) {
				allMeshComponents.push_back(component);
			}
		}
	}
	return allMeshComponents;

}
 //used for testing trigger volumes
void CloverEngine::TestSpawnFunc(std::shared_ptr<GameElement> Element)
{
	std::shared_ptr<TestElementSubclass> NewElement = GameStatics::GetCurrentScene()->InstantiateGameElement<TestElementSubclass>("NewElement");

	NewElement->MeshComp->SetMesh(EngineResourceLibrary::DefaultSphereMesh);
	NewElement->MeshComp->SetMaterial(EngineResourceLibrary::DefaultMaterial, 0);
	NewElement->SetWorldPosition(Vector(RandomFloat(-15, 15), RandomFloat(10, 20), RandomFloat(-15, 15)));

	NewElement->MeshComp->CollisionShape = CollisionGenerator::CreateSphereCollisionShape(EngineResourceLibrary::DefaultSphereMesh);
	NewElement->MeshComp->EnablePhysics(true);
	
}

