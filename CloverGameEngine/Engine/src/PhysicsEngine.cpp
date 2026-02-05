#include "PhysicsEngine.h"

#include "BasicDebugLineRenderer.h"
#include "MeshComponent.h"
#include "PhysicsDebugDrawer.h"

#include <glm/gtx/string_cast.hpp>

#include "GameElement.h"
#include "BulletCollision/CollisionDispatch/btGhostObject.h"
#include "BulletCollision/Gimpact/btGImpactCollisionAlgorithm.h"




int CloverPhysicsEngine::Init()
{
    BroadPhase = std::make_unique<btDbvtBroadphase>();
    CollisionConfig = std::make_unique<btDefaultCollisionConfiguration>();
    Dispatcher = std::make_unique<btCollisionDispatcher>(CollisionConfig.get());
    Solver = std::make_unique<btSequentialImpulseConstraintSolver>();

    btGImpactCollisionAlgorithm::registerAlgorithm(Dispatcher.get());


    DebugDrawer = std::make_shared<PhysicsDebugDrawer>();
    LineRender = std::make_shared<BasicDebugLineRenderer>();
    LineRender->Init();

    PhysicsWorld = std::make_unique<btDiscreteDynamicsWorld>(
        Dispatcher.get(),
        BroadPhase.get(),
        Solver.get(),
        CollisionConfig.get()
    );

    PhysicsWorld->setGravity(btVector3(0, Gravity, 0));
    DebugDrawer->setDebugMode(btIDebugDraw::DBG_DrawWireframe);
    PhysicsWorld->setDebugDrawer(DebugDrawer.get());
    PhysicsWorld->getBroadphase()->getOverlappingPairCache()->setInternalGhostPairCallback(new btGhostPairCallback());

	return 0;
}

void CloverPhysicsEngine::Tick(float DeltaTime)
{
    PhysicsWorld->stepSimulation(DeltaTime, 10);
}

void CloverPhysicsEngine::SyncAllPhysicsMeshComponents(const std::vector<std::shared_ptr<MeshComponent>>& components)
{
	for (auto& component : components)
	{
        component->SyncPhysicsTransformToTransform();
	}
}

void CloverPhysicsEngine::SyncAllKinematicMeshComponents(const std::vector<std::shared_ptr<MeshComponent>>& components)
{
    for (auto& component : components)
    {
        component->SyncTransformToPhysicsTransform();
    }
}


void CloverPhysicsEngine::DebugDrawWorld(const glm::mat4& viewProj)
{

    

    if (DebugDrawer) {
        PhysicsWorld->debugDrawWorld();
       
        std::vector<glm::vec3> verts;
        std::vector<glm::vec3> colors;
        for (const auto& l : DebugDrawer->GetLines()) {
            verts.push_back(l.from);
            verts.push_back(l.to);
            colors.push_back(l.color);
            colors.push_back(l.color);
           
        }
        for (const auto& l : DebugDrawer->GetAdditionalLines()) {
            verts.push_back(l.from);
            verts.push_back(l.to);
            colors.push_back(l.color);
            colors.push_back(l.color);

        }

        //std::string mat = "ViewProj: %s";
        //mat += glm::to_string(viewProj);
        //ENGINE_LOG(mat.c_str());
        LineRender->Render(verts, colors, viewProj);
        DebugDrawer->clearLines();
    }
}

void CloverPhysicsEngine::DrawDebugLine(const Vector& from, const Vector& to, const Vector& color)
{
    DebugDrawer->DrawExtraLine(from, to, color);
}

RaycastHitResult CloverPhysicsEngine::RayCast(const Vector& StartPosition, const Vector& ShootDirrection)
{
    btVector3 startPos = btVector3(StartPosition.X, StartPosition.Y, StartPosition.Z);
    btVector3 dir = btVector3(ShootDirrection.X, ShootDirrection.Y, ShootDirrection.Z);

    RaycastHitResult result{};
    btCollisionWorld::ClosestRayResultCallback callback(startPos, dir);
    PhysicsWorld->rayTest(startPos, dir, callback);

    if (callback.hasHit()) {


        result.Hit = true;
        result.HitPoint = Vector(callback.m_hitPointWorld.x(), callback.m_hitPointWorld.y(), callback.m_hitPointWorld.z());
        result.HitNormal = Vector(callback.m_hitNormalWorld.x(), callback.m_hitNormalWorld.y(), callback.m_hitNormalWorld.z());
        result.hitBody = (btRigidBody*)btRigidBody::upcast(callback.m_collisionObject);

        GameElement* raw = static_cast<GameElement*>(result.hitBody->getUserPointer());
        //storing retrieving the shared version of raw instance to store in weak ptr
        result.HitElement = raw->GetThis<GameElement>();
    }

    return result;
}

