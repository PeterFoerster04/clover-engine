#pragma once
#include <algorithm>
#include <filesystem>
#include <iostream>
#include <memory>
#include <ostream>

#include "AssetLibrary.h"
#include "AssetManager.h"
#include "BaseTexture.h"
#include "CollisionGenerator.h"
#include "EngineMacros.h"
#include "MeshData.h"
#include "MeshResource.h"
#include "EngineResourceLibrary.h"
#include "assimp/Importer.hpp"
#include "assimp/mesh.h"
#include "assimp/postprocess.h"
#include "assimp/scene.h"

class MeshLoader
{
public:
    static std::shared_ptr<MeshResource> LoadMesh(const std::string& path, bool isEngineAsset = false) {
        Assimp::Importer importer;

        const aiScene* scene = importer.ReadFile(path,
            aiProcess_Triangulate |
            aiProcess_GenNormals |
            aiProcess_CalcTangentSpace |
            aiProcess_JoinIdenticalVertices |
            aiProcess_ImproveCacheLocality |
            aiProcess_LimitBoneWeights |
            aiProcess_OptimizeMeshes |
            aiProcess_ValidateDataStructure);

        if (!scene || scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE || !scene->mRootNode) {
          

            std::string error = std::string("Assimp Error: ");
            error += importer.GetErrorString();

            ENGINE_LOG(error.c_str(),LogCategory::Asset,LogType::Error);
            return nullptr;
        }


        // a custom import transform can be applied later
        glm::mat4 ImportTransform = glm::mat4(1.0);

        auto meshRes = std::make_shared<MeshResource>(isEngineAsset);
        ProcessNode(scene->mRootNode, scene, meshRes,ImportTransform);
        meshRes->SetupSubMeshes();
        for (unsigned int i = 0; i < scene->mNumMaterials; ++i) {
            meshRes->Materials.push_back(LoadMaterial(scene->mMaterials[i], path));
        }

        //asset management
        meshRes->CreateVirtualPath(path);
        std::vector<std::string> paths;
        paths.push_back(meshRes->VirtualPath);
        AssetManager::RegisterNewAsset(paths, AssetType::Mesh, meshRes,isEngineAsset);

        return meshRes;
    }

private:
    //recursive method to load all meshes contained inside a file
    static void ProcessNode(aiNode* node, const aiScene* scene, std::shared_ptr<MeshResource>& meshRes, glm::mat4 parentTransform) {

        glm::mat4 currentTransform = parentTransform * AssimpToGLMNoScale(node->mTransformation);
        for (unsigned int i = 0; i < node->mNumMeshes; ++i) {
            aiMesh* mesh = scene->mMeshes[node->mMeshes[i]];
            meshRes->SubMeshes.push_back(ProcessMesh(mesh, scene,currentTransform));
        }

        for (unsigned int i = 0; i < node->mNumChildren; ++i) {
            ProcessNode(node->mChildren[i], scene, meshRes,currentTransform);
        }
    }
    //creates a sub mesh from a node
    static SubMesh ProcessMesh(aiMesh* mesh, const aiScene* scene, const glm::mat4& transform) {
        std::vector<Vertex> vertices;
        std::vector<unsigned int> indices;

        glm::mat3 normalMatrix = glm::transpose(glm::inverse(glm::mat3(transform)));

        for (unsigned int i = 0; i < mesh->mNumVertices; ++i) {
            Vertex vertex;

            // Position
            glm::vec4 pos = transform * glm::vec4(mesh->mVertices[i].x, mesh->mVertices[i].y, mesh->mVertices[i].z, 1.0f);
            vertex.Position = glm::vec3(pos);

            // Normal
            if (mesh->HasNormals()) {
                glm::vec3 normal(mesh->mNormals[i].x, mesh->mNormals[i].y, mesh->mNormals[i].z);
                vertex.Normal = glm::normalize(normalMatrix * normal);
            }
            else {
                vertex.Normal = glm::vec3(0);
            }

            // Tangent
            if (mesh->HasTangentsAndBitangents()) {
                glm::vec3 tangent(mesh->mTangents[i].x, mesh->mTangents[i].y, mesh->mTangents[i].z);
                vertex.Tangent = glm::normalize(normalMatrix * tangent);

                glm::vec3 bitangent(mesh->mBitangents[i].x, mesh->mBitangents[i].y, mesh->mBitangents[i].z);
                vertex.BiTangent = glm::normalize(normalMatrix * bitangent);
            }
            else {
                vertex.Tangent = glm::vec3(0);
                vertex.BiTangent = glm::vec3(0);
            }

            // Texture Coordinates
            if (mesh->mTextureCoords[0]) {
                vertex.TexCoords = glm::vec2(mesh->mTextureCoords[0][i].x, mesh->mTextureCoords[0][i].y);
            }
            else {
                vertex.TexCoords = glm::vec2(0.0f);
            }
            
            vertices.push_back(vertex);
        }

        for (unsigned int i = 0; i < mesh->mNumFaces; ++i) {
            const aiFace& face = mesh->mFaces[i];
            for (unsigned int j = 0; j < face.mNumIndices; ++j) {
                indices.push_back(face.mIndices[j]);
            }
        }

        SubMesh subMesh;
        subMesh.Vertices = std::move(vertices);
        subMesh.Indices = std::move(indices);
        return subMesh;
    }

    // gets correct rotation for fbx files
    //static glm::mat4 GetRootTransformForFile(const std::string& path)
    //{
    //    
    //    if (path.find(".fbx") != std::string::npos)
    //    {
    //        ENGINE_LOG("Applying FBX Rotation");
    //        // Apply -90 degree rotation around X to convert from Z-up to Y-up
    //        return glm::rotate(glm::mat4(1.0f), glm::radians(-90.0f), glm::vec3(1.0f, 0.0f, 0.0f));
    //    }
    //    return glm::mat4(1.0f);
    //}

    static glm::mat4 AssimpToGLM(const aiMatrix4x4& mat) {
        glm::mat4 result;
        result[0][0] = mat.a1; result[1][0] = mat.a2; result[2][0] = mat.a3; result[3][0] = mat.a4;
        result[0][1] = mat.b1; result[1][1] = mat.b2; result[2][1] = mat.b3; result[3][1] = mat.b4;
        result[0][2] = mat.c1; result[1][2] = mat.c2; result[2][2] = mat.c3; result[3][2] = mat.c4;
        result[0][3] = mat.d1; result[1][3] = mat.d2; result[2][3] = mat.d3; result[3][3] = mat.d4;
        return result;
    }

    //for normalizing the conversion between assimp and glm matrices
    static glm::mat4 AssimpToGLMNoScale(const aiMatrix4x4& aiMat) {
        glm::mat4 mat = AssimpToGLM(aiMat);
        // Remove scale by re-normalizing the basis vectors
        glm::vec3 x = glm::normalize(glm::vec3(mat[0]));
        glm::vec3 y = glm::normalize(glm::vec3(mat[1]));
        glm::vec3 z = glm::normalize(glm::vec3(mat[2]));

        mat[0] = glm::vec4(x, 0.0f);
        mat[1] = glm::vec4(y, 0.0f);
        mat[2] = glm::vec4(z, 0.0f);
        return mat;
    }

    static std::shared_ptr<Material> LoadMaterial(aiMaterial* aiMat, const std::string& modelPath) {

        std::shared_ptr<Material> material = std::make_shared<Material>();

        if (aiMat->GetTextureCount(aiTextureType_DIFFUSE) > 0) {
            aiString texPath;
            aiMat->GetTexture(aiTextureType_DIFFUSE, 0, &texPath);

            // Resolve path relative to model
            std::filesystem::path base = std::filesystem::path(modelPath).parent_path();
            std::filesystem::path fullTexPath = base / texPath.C_Str();

            std::shared_ptr<BaseTexture> tex = std::make_shared<BaseTexture>(fullTexPath.string());
            material->SetTexture(tex);

        }
        //retrieving the diffuse color to render if no texture is contained
        aiColor3D color(1.0f, 1.0f, 1.0f); // default white
        if (AI_SUCCESS == aiMat->Get(AI_MATKEY_COLOR_DIFFUSE, color)) {
            material->SetDiffuseColor(glm::vec3(color.r, color.g, color.b));
        }
        material->SetShader(EngineResourceLibrary::DefaultLitShader);

        return material;
    }

};

