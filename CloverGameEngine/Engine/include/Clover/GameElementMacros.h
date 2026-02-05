#pragma once

//registers game elements to be saved and loaded into scenes
#define REGISTER_GAME_ELEMENT(T) \
    static inline bool T##_registered = []() { \
        SceneSerializer::Register(#T, [](Scene* scene, const std::string& name) { \
            return scene->InstantiateGameElement<T>(name); \
        }); \
        return true; \
    }()