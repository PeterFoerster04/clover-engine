#include "CollisionGenerator.h"

#include "EngineMacros.h"
#include "MeshResource.h"
#include "BulletCollision/Gimpact/btGImpactCollisionAlgorithm.h"

//generates collision shape based on selected type
std::shared_ptr<btCollisionShape> CollisionGenerator::GenerateCollisionShape(const std::shared_ptr<MeshResource>& MeshSource,ColliderType Type)
{
    std::shared_ptr<btCollisionShape> Shape;
    switch (Type)
    {
    case ColliderType::BoxCollider:
        Shape = CreateBoxCollisionShape(MeshSource);
        break;
    case ColliderType::SphereCollider:
        Shape = CreateSphereCollisionShape(MeshSource);
        break;
    case ColliderType::PlaneCollider:
        Shape = CreatePlaneCollisionShape(MeshSource);
        break;
    case ColliderType::CapsuleCollider:
        Shape = CreateCapsuleCollisionShape(MeshSource);
        break;
    case ColliderType::ConvexHullCollider:
        Shape = CreateConvexHullCollisionShape(MeshSource);
        break;
    case ColliderType::ComplexMeshCollider:
        Shape = CreateComplexMeshCollisionShape(MeshSource);
        break;
    case ColliderType::ComplexDynamicMeshCollider:
        Shape = CreateComplexDynamicMeshCollisionShape(MeshSource);
        break;

    }
    ENGINE_LOG("Generated Collision Shape", LogCategory::Engine, LogType::Success);
    return Shape;
}

std::shared_ptr<btCompoundShape> CollisionGenerator::CreateBoxCollisionShape(const std::shared_ptr<MeshResource>& MeshSource)
{
    AABB bounds = CalculateMeshAABB(MeshSource->GetAllSubMeshVertices());

    glm::vec3 halfExtents = bounds.GetHalfExtents();
    glm::vec3 center = bounds.GetCenter();  // offset due to pivot

    auto boxShape = new btBoxShape(btVector3(halfExtents.x, halfExtents.y, halfExtents.z));

    //wrap in compound to apply center offset
    auto compound = std::make_shared<btCompoundShape>();

    btTransform offset;
    offset.setIdentity();
    offset.setOrigin(btVector3(center.x, center.y, center.z)); // apply mesh offset

    compound->addChildShape(offset, boxShape);

    return compound;
}

std::shared_ptr<btSphereShape> CollisionGenerator::CreateSphereCollisionShape(const std::shared_ptr<MeshResource>& MeshSource)
{
    return std::make_shared<btSphereShape>(1.0f);
}

std::shared_ptr<btStaticPlaneShape> CollisionGenerator::CreatePlaneCollisionShape(
	const std::shared_ptr<MeshResource>& MeshSource)
{
    return nullptr;
}

std::shared_ptr<btCapsuleShape> CollisionGenerator::CreateCapsuleCollisionShape(
	const std::shared_ptr<MeshResource>& MeshSource)
{
    return nullptr;
}


std::shared_ptr<btConvexHullShape> CollisionGenerator::CreateConvexHullCollisionShape(const std::shared_ptr<MeshResource>& MeshSource, const Vector& Scale)
{
    std::shared_ptr<btConvexHullShape> shape = std::make_shared<btConvexHullShape>();

    for (const Vertex& vertex : MeshSource->GetAllSubMeshVertices()) {
        shape->addPoint(btVector3(vertex.Position.x*Scale.X, vertex.Position.y * Scale.Y, vertex.Position.z * Scale.Z));
    }

    shape->recalcLocalAabb();
    shape->optimizeConvexHull(); // improves performance
    shape->initializePolyhedralFeatures(); 

    return shape;
}

std::shared_ptr<btBvhTriangleMeshShape> CollisionGenerator::CreateComplexMeshCollisionShape(const std::shared_ptr<MeshResource>& MeshSource)
{
    auto triangleMesh = new btTriangleMesh();

    const auto& vertices = MeshSource->GetAllSubMeshVertices();
    const auto& indices = MeshSource->GetAllSubMeshIndices();


    for (size_t i = 0; i < indices.size(); i += 3)
    {
        const glm::vec3& v0 = vertices[indices[i + 0]].Position;
        const glm::vec3& v1 = vertices[indices[i + 1]].Position;
        const glm::vec3& v2 = vertices[indices[i + 2]].Position;

        triangleMesh->addTriangle(
            btVector3(v0.x, v0.y, v0.z),
            btVector3(v1.x, v1.y, v1.z),
            btVector3(v2.x, v2.y, v2.z)
        );
    }

    return std::make_shared<btBvhTriangleMeshShape>(triangleMesh, true);
 
}

std::shared_ptr<btGImpactMeshShape> CollisionGenerator::CreateComplexDynamicMeshCollisionShape(
	const std::shared_ptr<MeshResource>& MeshSource)
{
    
    auto triMesh = new btTriangleMesh();

    const auto& verts = MeshSource->GetAllSubMeshVertices();
    const auto& indices = MeshSource->GetAllSubMeshIndices();

    // Ensure index count is a multiple of 3
    if (indices.size() % 3 != 0) {
        ENGINE_LOG("SubMesh index count not divisible by 3", LogCategory::Engine, LogType::Warning);
        return nullptr;
    }

    for (size_t i = 0; i < indices.size(); i += 3)
    {
        const glm::vec3& v0 = verts[indices[i + 0]].Position;
        const glm::vec3& v1 = verts[indices[i + 1]].Position;
        const glm::vec3& v2 = verts[indices[i + 2]].Position;

        triMesh->addTriangle(
            btVector3(v0.x, v0.y, v0.z),
            btVector3(v1.x, v1.y, v1.z),
            btVector3(v2.x, v2.y, v2.z),
            true // remove duplicate vertices
        );
    }

    auto shape = std::make_shared<btGImpactMeshShape>(triMesh);
    shape->updateBound(); 
    return shape;
}

CollisionGenerator::AABB CollisionGenerator::CalculateMeshAABB(const std::vector<Vertex>& vertices)
{
    AABB bounds;
    bounds.min = glm::vec3(std::numeric_limits<float>::max());
    bounds.max = glm::vec3(std::numeric_limits<float>::lowest());

    for (const Vertex& vertex : vertices) {
        bounds.min = glm::min(bounds.min, vertex.Position);
        bounds.max = glm::max(bounds.max, vertex.Position);
    }

    return bounds;
}

