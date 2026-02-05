#pragma once
#include <vector>
#include <glm/glm.hpp>

// Packed vertex data
struct Vertex {
    glm::vec3 Position;
    glm::vec3 Normal;
    glm::vec2 TexCoords;
    glm::vec3 Tangent;
    glm::vec3 BiTangent;
};

//sub meshes are created by assimp because fbx file could consist of multiple meshes
class SubMesh {
public:
    std::vector<Vertex> Vertices;
    std::vector<uint32_t> Indices;

    unsigned int VAO = 0;
    unsigned int VBO = 0;
    unsigned int EBO = 0;

    int MaterialIndex = -1;

    void Setup();
    void Render() const;
    void Bind() const;
    void UnBind() const;
};

//also created by assimp at the end when all sub meshes were loaded to create the mesh resource from this packed data
struct MeshData {
    std::vector<SubMesh> SubMeshes;

    MeshData(std::vector<SubMesh>&& submeshes) : SubMeshes(std::move(submeshes))
    {
	    
    }
};
