#include "EngineResourceLibrary.h"

#include "MeshLoader.h"


void EngineResourceLibrary::Init()
{
    //loading and creating all engine assets

    DefaultLitShader = std::make_shared<BaseShader>("shaders/DefaultVertexShader.vert", "shaders/DefaultFragmentShader.frag",nullptr,true);
    DefaultLitShader->NameOfShader = "DefaultLitShader";

    DefaultTexture = std::make_shared<BaseTexture>("textures/Debug.png",true);

    DefaultMaterial = std::make_shared<Material>(DefaultLitShader, DefaultTexture);

    DefaultShadowShader = std::make_shared<BaseShader>("shaders/DefaultShadowDepth.vert", "shaders/DefaultShadowDepth.frag", nullptr,true);
    DefaultShadowShader->NameOfShader = "DefaultShadowShader";

    PointLightShadowShader = std::make_shared<BaseShader>("shaders/DefaultPointShadow.vert", 
        "shaders/DefaultPointShadow.frag", "shaders/DefaultPointShadow.geom",true);
    PointLightShadowShader->NameOfShader = "PointLightShadowShader";

    DefaultCubeMesh = MeshLoader::LoadMesh("models/CubeUVCube.fbx",true);

    DefaultSphereMesh = MeshLoader::LoadMesh("models/Sphere.fbx", true);

    DefaultCapsuleMesh = MeshLoader::LoadMesh("models/Capsule.fbx", true);

    DefaultCylinderMesh = MeshLoader::LoadMesh("models/Cylinder.fbx", true);


    std::string path = "textures/skyboxes/Stylized/";

    std::string imageType = ".png";

    DefaultSkyboxImages = {
		path + "right"+ imageType,  // GL_TEXTURE_CUBE_MAP_POSITIVE_X
        path + "left"+ imageType,   // GL_TEXTURE_CUBE_MAP_NEGATIVE_X
		path + "top"+ imageType,    // GL_TEXTURE_CUBE_MAP_POSITIVE_Y
		path + "bottom"+ imageType, // GL_TEXTURE_CUBE_MAP_NEGATIVE_Y
		path + "front"+ imageType,  // GL_TEXTURE_CUBE_MAP_POSITIVE_Z
		path + "back"+ imageType    // GL_TEXTURE_CUBE_MAP_NEGATIVE_Z
    };
}
