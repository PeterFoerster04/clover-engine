#pragma once
#include <functional>
#include <memory>
#include <string>

#include "json.hpp"

class GameElement;
class Scene;

class SceneSerializer
{

public:

    static bool SaveSceneToFile(const std::shared_ptr<Scene>& scene, const std::string& filename);
    static std::shared_ptr<Scene> LoadSceneFromFile(const std::string& filename);

    static std::string DumpWithInlineVectors(const nlohmann::ordered_json& json, int indent = 4);




    using CreateFunc = std::function<std::shared_ptr<GameElement>(Scene*, const std::string&)>;


   

    static void Register(const std::string& className, CreateFunc func) {
        Registry[className] = func;
    }

    static std::shared_ptr<GameElement> Create(const std::string& className, const std::weak_ptr<Scene>& scene, const std::string& name) {
        auto it = Registry.find(className);
        if (it != Registry.end())
            return it->second(scene.lock().get(), name);
        return nullptr;
    }

  

   //using ComponentCreateFunc = std::function<std::shared_ptr<GameComponent>(GameElement*, const std::string&)>;
   //
   //
   //static void RegisterComponent(const std::string& className, ComponentCreateFunc func) {
   //    ComponentRegistry[className] = func;
   //}
   //
   //static std::shared_ptr<GameComponent> CreateComponent(const std::string& className, const std::weak_ptr<GameElement>& element, const std::string& name) {
   //    auto it = ComponentRegistry.find(className);
   //    if (it != ComponentRegistry.end())
   //        return it->second(element.lock().get(), name);
   //    return nullptr;
   //}

private:
    static inline std::unordered_map<std::string, CreateFunc> Registry = {};

    //static inline std::unordered_map<std::string, ComponentCreateFunc> ComponentRegistry = {};

};

