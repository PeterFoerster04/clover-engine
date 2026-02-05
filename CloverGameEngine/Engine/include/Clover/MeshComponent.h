#pragma once


#include <vector>
#include <glm/fwd.hpp>

#include "TransformComponent.h"
#include <btBulletDynamicsCommon.h>
#include "glad.h"

enum class ColliderType;
struct Vertex;
class LightComponent;
class MeshResource;
class Material;
class ViewportCamera;

enum class ForceMode
{
	Force,
    Impulse
};

// component for mesh rendering and physics
class MeshComponent : public TransformComponent
{

	using Super = TransformComponent;


public:

    
	int Init() override;
	void Start() override;
	void Tick(float DeltaTime) override;
	int DeInit() override;

	void Render(const glm::mat4& view, 
        const glm::mat4& projection, 
        const glm::vec3& cameraPosition,
        const std::vector<std::shared_ptr<LightComponent>>& lights, GLuint ssaoTexID);


    void SetMesh(const std::shared_ptr<MeshResource>& mesh);

    std::shared_ptr<MeshResource> GetMesh() const
    {
        return Mesh;
    }


	void SetMaterial(const std::shared_ptr<Material>& material, int index)
    {
        if (index < 0 || index >= static_cast<int>(MaterialInstances.size()))
        {
        	return;
        }
        MaterialInstances[index] = material;
    }


 

    std::shared_ptr<btCollisionShape> CollisionShape;
    std::shared_ptr<btDefaultMotionState> MotionState;
    std::shared_ptr<btRigidBody> RigidBody;

    //toggles
    void EnablePhysics(bool UseMass = true);
    void DisablePhysics();

    void ToggleGravity(bool Toggle) const;
    //marks static non-dynamic objects as moveable and allows them to affect/update or wake up dynamic objects (only works for simple colliders)
    void SetIsKinematic(bool Toggle);

    //force stuff
    void AddForce(const Vector& DirectionalForce, ForceMode Mode);

    void AddTorque(const Vector& DirectionalForce, ForceMode Mode);

    //velocity
    void SetLinearVelocity(const Vector& Velocity);

    void SetAngularVelocity(const Vector& AngularVelocity);


    //syncing 
    void SyncPhysicsTransformToTransform();
    void SyncTransformToPhysicsTransform();

    void ChangeCollider(ColliderType NewType);


    bool GetPhysicsEnabled() const
    {
        return PhysicsEnabled;
    }

    bool GetIsKinematic() const
    {
        return IsKinematic;
    }


    void SetRelativeScale(const Vector& scale) override;
    void SetWorldScale(const Vector& scale) override;



    void Serialize(nlohmann::ordered_json& out) override;
    void Deserialize(nlohmann::ordered_json& in) override;
    std::string GetClassName() const override { return "MeshComponent"; }


private:

    bool PhysicsEnabled = false;
    bool GravityEnabled = true;
    bool IsKinematic = false;
    float Mass = 1.0f;

    std::shared_ptr<MeshResource> Mesh;
    //these are copied instances of the shared resource mesh
    std::vector<std::shared_ptr<Material>> MaterialInstances;

};

