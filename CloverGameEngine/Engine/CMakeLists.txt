file(GLOB_RECURSE ENGINE_SOURCES "src/*.cpp" "src/*.c")
file(GLOB_RECURSE ENGINE_HEADERS "include/*.h" "include/*.hpp")
file(GLOB_RECURSE ENGINE_SHADERS "shaders/*.*")

add_library(EngineLib STATIC
    ${ENGINE_SOURCES}
    ${ENGINE_HEADERS}
    ${ENGINE_SHADERS} 
    ${IMGUIZMO_SRC}
)

target_include_directories(EngineLib PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/include/Clover
    ${imgui_SOURCE_DIR}
    ${imgui_SOURCE_DIR}/backends
    ${imguizmo_SOURCE_DIR}
    ${bullet_SOURCE_DIR}/src
)

target_link_libraries(EngineLib PRIVATE
    OpenGL::GL
    glfw
    glm
    assimp
    imgui
    BulletDynamics
    BulletCollision
    LinearMath
)


# Group files for IDE visibility
source_group(TREE ${CMAKE_CURRENT_SOURCE_DIR}/src PREFIX "Source Files" FILES ${ENGINE_SOURCES})
source_group(TREE ${CMAKE_CURRENT_SOURCE_DIR}/include PREFIX "Header Files" FILES ${ENGINE_HEADERS})
source_group(TREE ${CMAKE_CURRENT_SOURCE_DIR}/shaders PREFIX "Shaders" FILES ${ENGINE_SHADERS})
source_group(TREE ${imguizmo_SOURCE_DIR} PREFIX "ImGuizmo" FILES ${IMGUIZMO_SRC})


