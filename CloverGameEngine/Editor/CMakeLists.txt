file(GLOB_RECURSE EDITOR_SOURCES "src/*.cpp" "src/*.c")
message(STATUS "Editor sources found: ${EDITOR_SOURCES}")

add_executable(EditorApp ${EDITOR_SOURCES})

# Show in Visual Studio as "Source Files"
source_group(TREE ${CMAKE_CURRENT_SOURCE_DIR}/src PREFIX "Source Files" FILES ${EDITOR_SOURCES})

target_include_directories(EditorApp PRIVATE
    ${CMAKE_SOURCE_DIR}/Engine/include
)

target_link_libraries(EditorApp PRIVATE EngineLib)

# Set Visual Studio debugger working dir to .exe output dir
set_target_properties(EditorApp PROPERTIES
    VS_DEBUGGER_WORKING_DIRECTORY "$<TARGET_FILE_DIR:EditorApp>"
)

# Asset directories to copy
set(ENGINE_ASSET_DIRS models shaders textures fonts scenes)

# Copy assets after build
foreach(dir IN LISTS ENGINE_ASSET_DIRS)
    add_custom_command(TARGET EditorApp POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E make_directory "$<TARGET_FILE_DIR:EditorApp>/${dir}"
        COMMAND ${CMAKE_COMMAND} -E copy_directory
                "${CMAKE_SOURCE_DIR}/Engine/${dir}"
                "$<TARGET_FILE_DIR:EditorApp>/${dir}"
        COMMENT "Copying ${dir} to output directory..."
    )
endforeach()
