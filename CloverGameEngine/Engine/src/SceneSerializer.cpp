#include "SceneSerializer.h"

#include <regex>


#include "GameStatics.h"
#include "json.hpp"
#include "MeshElement.h"
#include "Scene.h"
#include "MeshComponent.h"
#include "MeshResource.h"

bool SceneSerializer::SaveSceneToFile(const std::shared_ptr<Scene>& scene, const std::string& filename)
{

    std::filesystem::path savePath = std::filesystem::current_path() / "scenes" / filename;
    std::ofstream outFile(savePath);
    if (!outFile.is_open())
    {
        std::cerr << "Failed to open scene file for writing: " << savePath << "\n";
        return false;
    }

    nlohmann::ordered_json SceneJson;
    SceneJson["elements"] = nlohmann::ordered_json::array();

    for (const auto& element : scene->GameElementsInScene)
    {
	    nlohmann::ordered_json ElementEntry;
        element->Serialize(ElementEntry);

        nlohmann::ordered_json Components = nlohmann::ordered_json::array();
        for (const auto& component : element->ListOfTransformComponents)
        {
	        nlohmann::ordered_json ComponentEntry;
            component->Serialize(ComponentEntry);
            Components.push_back(ComponentEntry);
        }

        
        ElementEntry["components"] = Components;
        SceneJson["elements"].push_back(ElementEntry);
    }

    outFile << DumpWithInlineVectors(SceneJson,2);

   
    outFile.close();
    return true;

}

std::shared_ptr<Scene> SceneSerializer::LoadSceneFromFile(const std::string& filename)
{
    std::filesystem::path loadPath = std::filesystem::current_path() / "scenes" / filename;

    std::ifstream inFile(loadPath);
    if (!inFile.is_open())
    {
        std::cerr << "Failed to open scene file for reading: " << loadPath << "\n";
        return std::make_shared<Scene>();
    }

    nlohmann::ordered_json jsonScene;

    try {
        inFile >> jsonScene;
    }
    catch (const std::exception& e) {
        std::cerr << "Failed to parse scene JSON: " << e.what() << "\n";
        return std::make_shared<Scene>();
    }

    if (!jsonScene.contains("elements") || !jsonScene["elements"].is_array()) {
        std::cerr << "Scene file does not contain valid 'elements' array: " << loadPath << "\n";
        return std::make_shared<Scene>();  // Return empty scene instead of crashing
    }

    auto scene = std::make_shared<Scene>();
    GameStatics::CurrentScene = scene;

    // Iterate through all elements
    for (auto& elementEntry : jsonScene["elements"])
    {
        if (!elementEntry.contains("type") || !elementEntry.contains("name"))
            continue;

        std::string type = elementEntry["type"];
        std::string name = elementEntry["name"];

        // Create element instance of the correct subclass (e.g. LightElement, MeshElement, etc.)
        auto element = scene->InstantiateSerializedGameElementByName(type, name);
        if (!element)
            continue;

        // Let the element load its base data
        element->Deserialize(elementEntry);

        // Now load the element's components (new structure)
        if (elementEntry.contains("components") && elementEntry["components"].is_array())
        {
          
            for (int i = 0; i < element->ListOfTransformComponents.size(); ++i)
            {
                element->ListOfTransformComponents[i]->Deserialize(elementEntry["components"].at(i));
                
            }

        }

        // Example: special handling for mesh elements (unchanged)
        if (auto mesh = std::dynamic_pointer_cast<MeshElement>(element))
        {
            if (elementEntry.contains("meshPath"))
            {
                std::string path = elementEntry["meshPath"];
                for (const AssetData& assetdata : AssetManager::ProjectAssetLibrary->LibraryOfAllAssetsInProject)
                {
                    if (assetdata.AllVirtualPaths[0] == path)
                    {
                        auto newMesh = std::dynamic_pointer_cast<MeshResource>(assetdata.FinishedAsset);
                        mesh->MeshComp->SetMesh(newMesh);
                        ENGINE_LOG("set Mesh from Path"+path);
                        
                    }
                }
            }
        }
    }

    ENGINE_LOG("Loaded Scene from " + loadPath.string());
    return scene;

}

std::string SceneSerializer::DumpWithInlineVectors(const nlohmann::ordered_json& json, int indent)
{
    std::string s = json.dump(indent);

    // Regex that matches 3D vectors formatted with line breaks/spaces
    std::regex vecPattern(
        R"(\[\s*([-+]?[0-9]*\.?[0-9]+(?:[eE][-+]?[0-9]+)?),\s*\n\s*([-+]?[0-9]*\.?[0-9]+(?:[eE][-+]?[0-9]+)?),\s*\n\s*([-+]?[0-9]*\.?[0-9]+(?:[eE][-+]?[0-9]+)?)\s*\])"
    );

    // Replace them with compact inline arrays
    s = std::regex_replace(s, vecPattern, "[$1, $2, $3]");

    return s;

}





