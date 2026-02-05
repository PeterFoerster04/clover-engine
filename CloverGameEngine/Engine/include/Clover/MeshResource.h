#pragma once
#include "BaseResource.h"
#include "Material.h"
#include "MeshData.h"
#include "BulletCollision/CollisionShapes/btCollisionShape.h"

// used for sharing meshes across multiple components
class MeshResource :public BaseResource
{


public:

    MeshResource(bool isEngineAsset = false) : BaseResource(isEngineAsset)
    {
	    
    }
    //is filled by the Mesh loader
    std::vector<SubMesh> SubMeshes;
    std::vector<std::shared_ptr<Material>> Materials;
    //combined function for sub mesh binding and rendering
    void BindAndRenderAllSubMeshes() const;

    void SetupSubMeshes();

    std::vector<Vertex> GetAllSubMeshVertices() const;
    std::vector<uint32_t> GetAllSubMeshIndices() const;


    

private:
    //basically deprecated use combined function
    //ONLY USED FOR BULK RENDERING, sub meshes are usually rendered separate with their materials
    void Bind() const;
    //ONLY USED FOR BULK RENDERING, sub meshes are usually rendered separate with their materials
    void Unbind() const;
    //ONLY USED FOR BULK RENDERING, sub meshes are usually rendered separate with their materials
    void Render() const;

   

   

};

