#pragma once
#include <btBulletDynamicsCommon.h>
#include <memory>
#include <vector>
#include <glm/fwd.hpp>

#include "Vector.h"


class GameElement;
class BasicDebugLineRenderer;
class MeshComponent;
class PhysicsDebugDrawer;


struct RaycastHitResult {
	bool Hit;
	Vector HitPoint;
	Vector HitNormal;
	btRigidBody* hitBody;
	std::weak_ptr<GameElement> HitElement;
};



class CloverPhysicsEngine  
{

public:

	//the gravity does not have a realistic value, but a realistic feel :) thats what counts xD
	constexpr static float GravityMultiplier = 1.6f;
	constexpr static float Gravity = -9.81f*GravityMultiplier;

	static inline std::unique_ptr<btBroadphaseInterface> BroadPhase = nullptr;
	static inline std::unique_ptr<btDefaultCollisionConfiguration> CollisionConfig = nullptr;
	static inline std::unique_ptr<btCollisionDispatcher> Dispatcher = nullptr;
	static inline std::unique_ptr<btSequentialImpulseConstraintSolver> Solver = nullptr;
	static inline std::shared_ptr<btDiscreteDynamicsWorld> PhysicsWorld = nullptr;

	static inline std::shared_ptr<PhysicsDebugDrawer> DebugDrawer = nullptr;
	static inline std::shared_ptr<BasicDebugLineRenderer> LineRender = nullptr;

	//only engine class should be able to call these
	friend class CloverEngine;

	static void DebugDrawWorld(const glm::mat4& viewProj);

	static void DrawDebugLine(const Vector& from, const Vector& to, const Vector& color);

	static inline float LinearSleepingThreshold = 0.1f;
	static inline float AngularSleepingThreshold = 0.1f;

	static inline float DefaultLinearDamping = 0.05f;
	static inline float DefaultAngularDamping = 0.12f;



	static RaycastHitResult RayCast(const Vector& StartPosition, const Vector& ShootDirection);

private:
	static int Init();
	static void Tick(float DeltaTime);
	static void SyncAllPhysicsMeshComponents(const std::vector<std::shared_ptr<MeshComponent>>& components);

	static void SyncAllKinematicMeshComponents(const std::vector<std::shared_ptr<MeshComponent>>& components);


};






