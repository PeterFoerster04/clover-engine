#pragma once
#pragma once

#include <memory>
#include "BaseShader.h"
#include "BaseTexture.h"
#include "Material.h"

class MeshResource;

class EngineResourceLibrary {
public:

    //shader stuff
    static inline std::shared_ptr<BaseShader> DefaultLitShader = nullptr;

    static inline std::shared_ptr<BaseTexture> DefaultTexture = nullptr;

    static inline std::shared_ptr<Material> DefaultMaterial = nullptr;

    static inline std::shared_ptr<BaseShader> DefaultShadowShader = nullptr;

    static inline std::shared_ptr<BaseShader> PointLightShadowShader = nullptr;

    //meshes
    static inline std::shared_ptr<MeshResource> DefaultCubeMesh = nullptr;

    static inline std::shared_ptr<MeshResource> DefaultSphereMesh = nullptr;

    static inline std::shared_ptr<MeshResource> DefaultCapsuleMesh = nullptr;

    static inline std::shared_ptr<MeshResource> DefaultCylinderMesh = nullptr;


    static inline std::vector<std::string> DefaultSkyboxImages = {};

    
    static void Init();

   
};
