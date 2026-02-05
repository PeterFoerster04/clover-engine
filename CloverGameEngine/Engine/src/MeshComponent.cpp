#include "MeshComponent.h"
#include "glad.h"
#include "GLFW/glfw3.h"

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "CollisionGenerator.h"
#include "EngineResourceLibrary.h"
#include "Material.h"
#include "ViewportCamera.h"
#include "MeshResource.h"

#include "LightComponent.h"
#include "PhysicsEngine.h"

int MeshComponent::Init()
{
	Super::Init();

   
	return 0;
}

void MeshComponent::Start()
{
	Super::Start();
}

void MeshComponent::Tick(float DeltaTime)
{

	Super::Tick(DeltaTime);

    //std::cout << GetWorldPosition().X << " " << GetWorldPosition().Y << " " << GetWorldPosition().Z << "\n";
}

int MeshComponent::DeInit()
{
	Super::DeInit();
   
	return 0;
}

void MeshComponent::Render(const glm::mat4& view, const glm::mat4& projection, const glm::vec3& cameraPosition, const std::vector<std::shared_ptr<LightComponent>>& lights, GLuint ssaoTexID)
{
    if(!Mesh)
    {
        return;
    }
    int MaximumLightCount = 16;
   
    glm::mat4 model = GetWorldTransform().ToMatrix();
    std::vector<int> shadowMapUnits(MaximumLightCount, 0);
    std::vector<int> shadowCubeMapUnits(MaximumLightCount, 0);
    int lightCount = std::min(static_cast<int>(lights.size()), MaximumLightCount);

    for (size_t i = 0; i < Mesh->SubMeshes.size(); ++i) {
        const auto& subMesh = Mesh->SubMeshes[i];

        std::shared_ptr<Material> materialToUse;

        if (i < MaterialInstances.size() && MaterialInstances[i]) {
            materialToUse = MaterialInstances[i];
        }
        else {
            materialToUse = EngineResourceLibrary::DefaultMaterial;// default fallback
       
        }

        materialToUse->Use();

        //setting the matrix uniforms
        materialToUse->SetMat4("model", model);
        materialToUse->SetMat4("view", view);
        materialToUse->SetMat4("projection", projection);

        //setting camera uniforms
        materialToUse->SetVec3("viewPos", cameraPosition);

        //setting light uniforms

        materialToUse->SetInt("numLights", lightCount);
        
      
        std::vector<int> lightTypes;
        lightTypes.reserve(MaximumLightCount);
        //to cache all light matrices 
        std::vector<glm::mat4> lightSpaceMatrices;
        lightSpaceMatrices.reserve(MaximumLightCount);

        // initialize all matrices to identity first
        for (int j = 0; j < MaximumLightCount; ++j) {
            lightSpaceMatrices.push_back(glm::mat4(1.0f));
        }
        for (int j = 0; j < MaximumLightCount; ++j) {
            lightTypes.push_back(0);
        }


        for (int j = 0; j < lights.size() && j < MaximumLightCount; ++j) {
            const auto& lctx = lights[j]->LightContext;
            std::string prefix = "lights[" + std::to_string(j) + "]";


            int lightType = static_cast<int>(lights[j]->GetLightType());
            lightTypes[j] = lightType;

            materialToUse->SetInt(prefix + ".type", static_cast<int>(lights[j]->GetLightType()));
            materialToUse->SetVec3(prefix + ".position", lctx.Position);
            materialToUse->SetVec3(prefix + ".direction", lctx.Direction);
            materialToUse->SetVec3(prefix + ".color", lctx.Color);
            materialToUse->SetFloat(prefix + ".intensity", lctx.Intensity);
            materialToUse->SetFloat(prefix + ".innerCutoff", glm::cos(glm::radians(lctx.InnerCutoff)));
            materialToUse->SetFloat(prefix + ".outerCutoff", glm::cos(glm::radians(lctx.OuterCutoff)));
            materialToUse->SetFloat(prefix + ".farPlane", lights[j]->ShadowData ? lights[j]->ShadowData->FarPlane : 100.0f);

            materialToUse->SetFloat("dirLightShadowResolution", static_cast<float>(lights[j]->ShadowData->DirLightShadowResolution));

            // set the matrix at the same index as the light
            if (lights[j]->ShadowData &&
                (lights[j]->GetLightType() == LightType::DirectionalLight ||
                    lights[j]->GetLightType() == LightType::SpotLight)) {
                lightSpaceMatrices[j] = lights[j]->ShadowData->LightSpaceMatrix;
            }
            // Point lights and lights without shadows keep identity matrix at their index
        }

        // upload lightSpaceMatrices array uniform
        materialToUse->SetMat4Array("lightSpaceMatrices", lightSpaceMatrices);
        materialToUse->SetIntArray("lightTypes", lightTypes);

        int nextTexUnit = 1;

        //ssao

       const int fixedSSAOTexUnit = 30;
       glActiveTexture(GL_TEXTURE0 + fixedSSAOTexUnit);
       glBindTexture(GL_TEXTURE_2D, ssaoTexID);
       materialToUse->SetInt("ssaoTex", fixedSSAOTexUnit);



        //shadow texture binding
        for (int j = 0; j < lightCount && nextTexUnit < 32; ++j) {


            GLuint dummy2D = ShadowMap::GetDummyShadow2DTexture();
            GLuint dummyCube = ShadowMap::GetDummyShadowCubeMap();

            if (!lights[j]->ShadowData) {
                // bind dummy depending on light type
                if (lights[j]->GetLightType() == LightType::DirectionalLight ||
                    lights[j]->GetLightType() == LightType::SpotLight) {

                    glActiveTexture(GL_TEXTURE0 + nextTexUnit);
                    glBindTexture(GL_TEXTURE_2D, dummy2D);
                    shadowMapUnits[j] = nextTexUnit++;
                }
                else if (lights[j]->GetLightType() == LightType::PointLight) {
                    glActiveTexture(GL_TEXTURE0 + nextTexUnit);
                    glBindTexture(GL_TEXTURE_CUBE_MAP, dummyCube);
                    shadowCubeMapUnits[j] = nextTexUnit++;
                }
                continue;
            }


            if (lights[j]->GetLightType() == LightType::DirectionalLight ||
                lights[j]->GetLightType() == LightType::SpotLight) {

                glActiveTexture(GL_TEXTURE0 + nextTexUnit);
                glBindTexture(GL_TEXTURE_2D, lights[j]->ShadowData->DepthTexture);

                shadowMapUnits[j] = nextTexUnit;
                nextTexUnit++;
            }
            else if (lights[j]->GetLightType() == LightType::PointLight) {

                // validating cubemap before binding
                if (lights[j]->ShadowData->ShadowCubemap == 0) {
                    std::cout << "Warning: Invalid shadow cubemap for light " << j << "\n";
                    continue;
                }
                glActiveTexture(GL_TEXTURE0 + nextTexUnit);
                glBindTexture(GL_TEXTURE_CUBE_MAP, lights[j]->ShadowData->ShadowCubemap);

                shadowCubeMapUnits[j] = nextTexUnit;
                nextTexUnit++;
            }


            // check for texture binding errors
            GLenum texError = glGetError();
            if (texError != GL_NO_ERROR) {
                ENGINE_LOG(std::string("OpenGL Error during texture binding for light " + std::to_string(j) + ": " + std::to_string(texError)), LogCategory::GameComponent, LogType::Error);
                break; // stop processing to avoid cascading errors
            }
        }
        GLuint dummy2D = ShadowMap::GetDummyShadow2DTexture();
        GLuint dummyCube = ShadowMap::GetDummyShadowCubeMap();

        // filling remaining slots with dummy textures
        for (int j = 0; j < MaximumLightCount; ++j) {
            if (shadowMapUnits[j] == 0) {
                glActiveTexture(GL_TEXTURE0 + nextTexUnit);
                glBindTexture(GL_TEXTURE_2D, dummy2D);
                shadowMapUnits[j] = nextTexUnit++;
            }
            if (shadowCubeMapUnits[j] == 0) {
                glActiveTexture(GL_TEXTURE0 + nextTexUnit);
                glBindTexture(GL_TEXTURE_CUBE_MAP, dummyCube);
                shadowCubeMapUnits[j] = nextTexUnit++;
            }
        }
            
        
       
        // full arrays to match shader expectations
        materialToUse->SetIntArray("shadowMaps", shadowMapUnits);
        materialToUse->SetIntArray("shadowCubeMaps", shadowCubeMapUnits);

        GLenum uniformArrayError = glGetError();
        if (uniformArrayError != GL_NO_ERROR) {
            ENGINE_LOG(std::string("OpenGL Error setting shadow uniform arrays: " + uniformArrayError), LogCategory::GameComponent, LogType::Error);
        }

        //int maxTexUnits = 0;
        //glGetIntegerv(GL_MAX_TEXTURE_IMAGE_UNITS, &maxTexUnits);
        //std::cout << "Max texture units: " << maxTexUnits << "\n";
        //std::cout << "Current units: " << nextTexUnit << "\n";

        //each sub mesh gets bound and rendered with its material after each other
        subMesh.Bind();
        subMesh.Render();
        subMesh.UnBind();

       
    }

}

void MeshComponent::SetMesh(const std::shared_ptr<MeshResource>& mesh)
{

    Mesh = mesh;
    //copying the mesh resources materials so that each mesh component has its own materials to its shared mesh
    MaterialInstances.clear();
    for (const auto& mat : Mesh->Materials) {
        MaterialInstances.push_back(std::make_shared<Material>(*mat)); // deep copy
    }
}

void MeshComponent::EnablePhysics(bool UseMass)
{

    if (PhysicsEnabled) return;

    if(!CollisionShape)
    {
        ENGINE_LOG("Mesh must have collision shape (collider) to enable physics. A default box collider will be created and used.", LogCategory::GameComponent, LogType::Warning);
        CollisionShape = CollisionGenerator::GenerateCollisionShape(Mesh, ColliderType::BoxCollider);
    }

    btTransform startTransform;
    startTransform.setIdentity();
    startTransform.setOrigin(btVector3(GetWorldPosition().X, GetWorldPosition().Y, GetWorldPosition().Z));

    glm::quat startRot = GetWorldRotation().ToQuaternion();
    startTransform.setRotation(btQuaternion(startRot.x, startRot.y, startRot.z, startRot.w));

    int group;
    int mask;
    btVector3 localInertia(0, 0, 0);
    if (Mass != 0.0f&& UseMass)
    {
        CollisionShape->calculateLocalInertia(Mass, localInertia);
    }
    if(Mass == 0.0f ||!UseMass)
    {
        group = btBroadphaseProxy::StaticFilter;
        mask = btBroadphaseProxy::AllFilter ^ btBroadphaseProxy::StaticFilter; //no collision detection between static objects
    }
    else
    {
        group = btBroadphaseProxy::DefaultFilter;
        mask = btBroadphaseProxy::AllFilter; // collide with everything
    }
    btDefaultMotionState* motionState = new btDefaultMotionState(startTransform);
    btRigidBody::btRigidBodyConstructionInfo rbInfo(Mass, motionState, CollisionShape.get(), localInertia);
    RigidBody = std::make_shared<btRigidBody>(rbInfo);
    RigidBody->setSleepingThresholds(CloverPhysicsEngine::LinearSleepingThreshold, CloverPhysicsEngine::AngularSleepingThreshold);
    RigidBody->setDamping(CloverPhysicsEngine::DefaultLinearDamping, CloverPhysicsEngine::DefaultAngularDamping);
    PhysicsEnabled = true;

    //storing raw owner pointer to safe in ray cast hit
    RigidBody->setUserPointer(GetOwner().get());
    
    CloverPhysicsEngine::PhysicsWorld->addRigidBody(RigidBody.get(),group,mask);
}

void MeshComponent::DisablePhysics()
{
    if (!PhysicsEnabled) return;

    CloverPhysicsEngine::PhysicsWorld->removeRigidBody(RigidBody.get());

  
    RigidBody.reset();
    MotionState.reset();
    CollisionShape.reset();

    PhysicsEnabled = false;
}

void MeshComponent::ToggleGravity(bool Toggle) const
{
    if(!PhysicsEnabled)
    {
        ENGINE_LOG("Mesh must have physics enabled inorder to set gravity", LogCategory::GameComponent, LogType::Warning);
        return;
    }


    if(!Toggle)
    {
        RigidBody->setGravity(btVector3(0, 0, 0));
        RigidBody->setMassProps(0.0f, btVector3(0, 0, 0));
    }
    else
    {
        RigidBody->setGravity(btVector3(0, CloverPhysicsEngine::Gravity, 0));
        RigidBody->setMassProps(Mass, btVector3(0, 0, 0));
    }
   
}

void MeshComponent::SetIsKinematic(bool Toggle)
{
    if(!RigidBody)
    {
        return;
    }
    if (Toggle)
    {
        // make a rigid body kinematic:
        RigidBody->setCollisionFlags(RigidBody->getCollisionFlags() | btCollisionObject::CF_KINEMATIC_OBJECT);
    }
    else
    {
        // remove the kinematic flag (make it non-kinematic):
        RigidBody->setCollisionFlags(RigidBody->getCollisionFlags() & ~btCollisionObject::CF_KINEMATIC_OBJECT);
    }
    IsKinematic = Toggle;
    
}

void MeshComponent::AddForce(const Vector& DirectionalForce, ForceMode Mode)
{

    if (!RigidBody || !PhysicsEnabled)
    {
        ENGINE_LOG("Mesh must have physics enabled to apply force.", LogCategory::GameComponent, LogType::Warning);
        return;
    }

    if(Mode == ForceMode::Force)
    {
        RigidBody->applyCentralForce(btVector3(DirectionalForce.X, DirectionalForce.Y, DirectionalForce.Z));
    }
    else
    {
        RigidBody->applyCentralImpulse(btVector3(DirectionalForce.X, DirectionalForce.Y, DirectionalForce.Z));
    }
    
}

void MeshComponent::AddTorque(const Vector& DirectionalForce, ForceMode Mode)
{
    if(!RigidBody || !PhysicsEnabled)
    {
        ENGINE_LOG("Mesh must have physics enabled to apply force.", LogCategory::GameComponent, LogType::Warning);
        return;
    }


    if (Mode == ForceMode::Force)
    {
        RigidBody->applyTorque(btVector3(DirectionalForce.X, DirectionalForce.Y, DirectionalForce.Z));
    }
    else
    {
        RigidBody->applyTorqueImpulse(btVector3(DirectionalForce.X, DirectionalForce.Y, DirectionalForce.Z));
    }
}

void MeshComponent::SetLinearVelocity(const Vector& Velocity)
{
    if (!RigidBody || !PhysicsEnabled)
    {
        ENGINE_LOG("Mesh must have physics enabled to set velocity.", LogCategory::GameComponent, LogType::Warning);
        return;
    }
    RigidBody->setLinearVelocity(btVector3(Velocity.X, Velocity.Y, Velocity.Z));
}

void MeshComponent::SetAngularVelocity(const Vector& AngularVelocity)
{
    if (!RigidBody || !PhysicsEnabled)
    {
        ENGINE_LOG("Mesh must have physics enabled to set velocity.", LogCategory::GameComponent, LogType::Warning);
        return;
    }
    RigidBody->setAngularVelocity(btVector3(AngularVelocity.X, AngularVelocity.Y, AngularVelocity.Z));
}

//used to transfer physics world calculated transform to mesh objects transform
void MeshComponent::SyncPhysicsTransformToTransform()
{
    if (!PhysicsEnabled || !RigidBody) return;


    btTransform transform;
    RigidBody->getMotionState()->getWorldTransform(transform);

    btVector3 pos = transform.getOrigin();
    btQuaternion rot = transform.getRotation();

    glm::quat newRot(rot.getW(), rot.getX(), rot.getY(), rot.getZ());
   
    SetWorldPosition(Vector(pos.x(), pos.y(), pos.z()));
    SetWorldRotation(Rotator::FromQuaternion(newRot));
}
//used to transfer mesh objects transform to physics world
void MeshComponent::SyncTransformToPhysicsTransform()
{
    if (!PhysicsEnabled || !RigidBody) return;

    Vector pos = GetWorldPosition();
    glm::quat rot = GetWorldRotation().ToQuaternion();
    Vector newScale = GetWorldScale();

    btTransform transform;
    transform.setOrigin(btVector3(pos.X, pos.Y, pos.Z));
    transform.setRotation(btQuaternion(rot.x, rot.y, rot.z, rot.w));

    RigidBody->setWorldTransform(transform);
    if (RigidBody->getMotionState())
        RigidBody->getMotionState()->setWorldTransform(transform);

    CollisionShape->setLocalScaling(btVector3(newScale.X, newScale.Y, newScale.Z));

    // Always update AABB
    CloverPhysicsEngine::PhysicsWorld->updateSingleAabb(RigidBody.get());

    // Always activate to ensure Bullet processes collisions
    RigidBody->activate(true);

}

void MeshComponent::ChangeCollider(ColliderType NewType)
{
    CollisionShape = CollisionGenerator::GenerateCollisionShape(Mesh, NewType);
}

void MeshComponent::SetRelativeScale(const Vector& scale)
{
	Super::SetRelativeScale(scale);
    SyncTransformToPhysicsTransform();
}

void MeshComponent::SetWorldScale(const Vector& scale)
{
	Super::SetWorldScale(scale);
    SyncTransformToPhysicsTransform();
}

void MeshComponent::Serialize(nlohmann::ordered_json& out)
{
	Super::Serialize(out);

    if (!GetMesh()->VirtualPath.empty()) out["meshPath"] = GetMesh()->VirtualPath;

}

void MeshComponent::Deserialize(nlohmann::ordered_json& in)
{
	Super::Deserialize(in);


}

