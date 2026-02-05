#pragma once
#include <functional>
#include <unordered_set>

#include "TransformComponent.h"
#include <btBulletDynamicsCommon.h>

#include "BulletCollision/CollisionDispatch/btGhostObject.h"

class TriggerComponent :public TransformComponent
{
	using Super = TransformComponent;
public:

	int Init() override;
	void Start() override;
	void Tick(float DeltaTime) override;
	int DeInit() override;


    // Callback Event Fucntion Overlaps
    std::function<void(std::shared_ptr<GameElement> Element)> OnBeginOverlap;
    std::function<void(std::shared_ptr<GameElement> Element)> OnEndOverlap;
    //stay also needs delta time
    std::function<void(std::shared_ptr<GameElement> Element,float)> OnStayOverlap;

    btPairCachingGhostObject* GetGhostObject() const { return ghostObject.get(); }

    std::string GetClassName() const override { return "TriggerComponent"; }

private:
    std::shared_ptr<GameElement> owner;

    std::unique_ptr<btPairCachingGhostObject> ghostObject;
    std::shared_ptr<btCollisionShape> collisionShape;

    std::unordered_set<btCollisionObject*> currentOverlaps;
    std::unordered_set<btCollisionObject*> previousOverlaps;

    std::shared_ptr<GameElement> GetSharedOwnerObject(btCollisionObject* obj); 
};

