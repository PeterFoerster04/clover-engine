#pragma once
#include <btBulletDynamicsCommon.h>
#include <memory>
#include <vector>
#include <glm/vec3.hpp>
#include <BulletCollision/Gimpact/btGImpactShape.h>

#include "Vector.h"


class MeshResource;
struct Vertex;


enum class ColliderType
{
    BoxCollider,
    SphereCollider,
    PlaneCollider,
    CapsuleCollider,
    ConvexHullCollider,
    ComplexMeshCollider,
    ComplexDynamicMeshCollider
};

//layers to be assgined for collision matrix later
enum class CollisionLayer {
    COLLISION_NONE = 0,
    COLLISION_DEFAULT = 1 << 0,
    COLLISION_PLAYER = 1 << 1,
    COLLISION_ENEMY = 1 << 2,
    COLLISION_TRIGGER = 1 << 3,
    COLLISION_PROJECTILE = 1 << 4,
    COLLISION_ALL = 0xFFFF
};

class CollisionGenerator
{


public:

    static std::shared_ptr<btCollisionShape> GenerateCollisionShape(const std::shared_ptr<MeshResource>& MeshSource,ColliderType Type);

    static std::shared_ptr<btCompoundShape> CreateBoxCollisionShape(const std::shared_ptr<MeshResource>& MeshSource);
    static std::shared_ptr<btSphereShape> CreateSphereCollisionShape(const std::shared_ptr<MeshResource>& MeshSource);
    static std::shared_ptr<btStaticPlaneShape> CreatePlaneCollisionShape(const std::shared_ptr<MeshResource>& MeshSource);
    static std::shared_ptr<btCapsuleShape> CreateCapsuleCollisionShape(const std::shared_ptr<MeshResource>& MeshSource);

    static std::shared_ptr<btConvexHullShape> CreateConvexHullCollisionShape(const std::shared_ptr<MeshResource>& MeshSource, const Vector& Scale = Vector(1.0f));

    static std::shared_ptr<btBvhTriangleMeshShape> CreateComplexMeshCollisionShape(const std::shared_ptr<MeshResource>& MeshSource);
    static std::shared_ptr<btGImpactMeshShape> CreateComplexDynamicMeshCollisionShape(const std::shared_ptr<MeshResource>& MeshSource);

    //bounding box calculation
    struct AABB {
        glm::vec3 min;
        glm::vec3 max;

        glm::vec3 GetCenter() const { return (min + max) * 0.5f; }
        glm::vec3 GetHalfExtents() const { return (max - min) * 0.5f; }
    };

    static AABB CalculateMeshAABB(const std::vector<Vertex>& vertices);

};

