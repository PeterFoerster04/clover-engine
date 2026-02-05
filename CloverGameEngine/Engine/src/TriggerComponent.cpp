#include "TriggerComponent.h"

#include "CollisionGenerator.h"
#include "GameElement.h"
#include "PhysicsEngine.h"
#include "EngineResourceLibrary.h"

int TriggerComponent::Init()
{
	Super::Init();

	btTransform startTransform;
	startTransform.setIdentity();
	startTransform.setOrigin(btVector3(GetWorldPosition().X, GetWorldPosition().Y, GetWorldPosition().Z));

	glm::quat startRot = GetWorldRotation().ToQuaternion();
	startTransform.setRotation(btQuaternion(startRot.x, startRot.y, startRot.z, startRot.w));

	collisionShape = CollisionGenerator::GenerateCollisionShape(EngineResourceLibrary::DefaultCubeMesh, ColliderType::BoxCollider);

	ghostObject = std::make_unique<btPairCachingGhostObject>();
	ghostObject->setCollisionShape(collisionShape.get());
	ghostObject->setWorldTransform(startTransform);
	ghostObject->setCollisionFlags(btCollisionObject::CF_NO_CONTACT_RESPONSE);
	int group = btBroadphaseProxy::SensorTrigger;
	int mask = btBroadphaseProxy::AllFilter;

	CloverPhysicsEngine::PhysicsWorld->addCollisionObject(ghostObject.get(),group,mask);
	CloverPhysicsEngine::PhysicsWorld->updateSingleAabb(ghostObject.get());
	return 0;
}

void TriggerComponent::Start()
{
	TransformComponent::Start();
}

void TriggerComponent::Tick(float DeltaTime)
{
	TransformComponent::Tick(DeltaTime);

	previousOverlaps = currentOverlaps;
	currentOverlaps.clear();

	int num = ghostObject->getNumOverlappingObjects();

	for (int i = 0; i < num; ++i) {

		btCollisionObject* other = ghostObject->getOverlappingObject(i);
		currentOverlaps.insert(other);

		if (previousOverlaps.find(other) == previousOverlaps.end()) {
			
			if (OnBeginOverlap)
			{
				OnBeginOverlap(GetSharedOwnerObject(other));
			} 
		}
		else {
			if (OnStayOverlap)
			{
				OnStayOverlap(GetSharedOwnerObject(other), DeltaTime);
			}
		}
	}

	for (btCollisionObject* obj : previousOverlaps) {
		if (currentOverlaps.find(obj) == currentOverlaps.end()) {
			if (OnEndOverlap)
			{
				OnEndOverlap(GetSharedOwnerObject(obj));
				
			}
		}
	}
}

int TriggerComponent::DeInit()
{
	Super::DeInit();

	if (ghostObject) {
		CloverPhysicsEngine::PhysicsWorld->removeCollisionObject(ghostObject.get());
	}
	return 0;
}

std::shared_ptr<GameElement> TriggerComponent::GetSharedOwnerObject(btCollisionObject* obj)
{
	GameElement* raw = static_cast<GameElement*>(obj->getUserPointer());
	return raw ? raw->GetThis<GameElement>() : nullptr; // implement GetSharedPtr in GameElement

}
