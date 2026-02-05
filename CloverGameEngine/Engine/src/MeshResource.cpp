#include "MeshResource.h"


void MeshResource::Bind() const
{
    for (auto& subMesh : SubMeshes) {
        subMesh.Bind(); 
    }
    
}

void MeshResource::Unbind() const
{
    for (auto& subMesh : SubMeshes) {
        subMesh.UnBind();
    }
}

void MeshResource::Render() const
{

    for (auto& subMesh : SubMeshes) {
        subMesh.Render();
    }
}

void MeshResource::BindAndRenderAllSubMeshes() const
{
    for (auto& subMesh : SubMeshes) {
        subMesh.Bind();
        subMesh.Render();
        subMesh.UnBind();
    }
}


void MeshResource::SetupSubMeshes()
{
    
    for (auto& subMesh : SubMeshes) {
        subMesh.Setup();
    }
}
//collects all vertices for all sub meshes
std::vector<Vertex> MeshResource::GetAllSubMeshVertices() const
{
    std::vector<Vertex> AllVertices;

    for (const SubMesh& subMesh : SubMeshes)
    {
	    for (const Vertex& vertex : subMesh.Vertices)
	    {
            AllVertices.push_back(vertex);
	    }
    }
    return AllVertices;
}

std::vector<uint32_t> MeshResource::GetAllSubMeshIndices() const
{
    std::vector<uint32_t> AllIndices;
    uint32_t vertexOffset = 0;

    for (const SubMesh& subMesh : SubMeshes)
    {
        for (const uint32_t& index : subMesh.Indices)
        {
            AllIndices.push_back(index + vertexOffset);
        }

        vertexOffset += static_cast<uint32_t>(subMesh.Vertices.size());
    }

    return AllIndices;
}
