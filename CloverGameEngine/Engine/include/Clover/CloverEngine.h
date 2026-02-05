#pragma once
#include <memory>
#include <random>
#include <vector>

#include "glad.h"

enum class LightType;
class GameElement;
class MeshComponent;
class SSAOPassRenderer;
class NormalPassRenderer;
class CloverPhysicsEngine;
class SceneRenderer;
class EngineUIManager;
class GameInstance;
class Scene;
class Viewport;
class GLFWwindow;

class CloverEngine: public std::enable_shared_from_this<CloverEngine>
{


	std::shared_ptr<Viewport> EngineViewport;
	std::shared_ptr<Scene> CurrentLoadedScene;
	std::shared_ptr<GameInstance> RunningGameInstance;
	std::shared_ptr<EngineUIManager> UIManager;

	//the main forward renderer
	//will be split up into lighting and shadow pass renderer later
	std::shared_ptr<SceneRenderer> Renderer;

	//used for SSAO, implementation still in the works
	std::shared_ptr<NormalPassRenderer> NormalRenderer;
	std::shared_ptr<SSAOPassRenderer> SSAORenderer;

	double DeltaTime = 0.0f;
	double LastTime = 0.0f;
	int FrameCount = 0.0f;
	int CurrentFPS = 0.0f;
	double FPSTimer = 0.0f;

public:

	//used for primitve mesh spawning
	enum MeshSpawnType
	{
		CubeMesh,
		SphereMesh,
		CapsuleMesh,
		CylinderMesh
	};

	int InitEngine();
	void RunEngine();
	int ExitEngine();

	void SpawnMeshElement(MeshSpawnType type);

	void SpawnLightElement(LightType type);

	void SpawnSkybox();

private:
	void UpdateViewport();
	void UpdateGame();

	int LoadProject();

	void CalculateDeltaTimeAndFPS();

	void DisplayFPSInWindow();


	void RenderAllMeshComponents(GLuint ssaoTexID);

	void SetAppIcon(GLFWwindow* window);

	//translation between physics transformations and rendered transformations
	void SyncAllPhysicsMeshComponents();

	//all kinematic bodies (static meshes that move) also need to be updated every frame to sync transforms
	void SyncAllKinematicMeshComponents();

	std::vector<std::shared_ptr<MeshComponent>> GetAllMeshComponents() const;


	void TestSpawnFunc(std::shared_ptr<GameElement> Element);

	// random float between min and max
	float RandomFloat(float min, float max) {
		static std::random_device rd;  // Seed
		static std::mt19937 gen(rd()); 
		std::uniform_real_distribution<float> dis(min, max);
		return dis(gen);
	}

};

