CLOVER GAME ENGINE:

This project showcases the development of a C++ game engine leveraging OpenGL for graphics rendering. 
It features a custom render pipeline, physics, meshes, materials and UI. Incorporating multiple libraries, 
this engine provides a framework for game development. As a bachelor's project, it demonstrates proficiency in programming, 
graphics, and software architecture.

This project was completed as part of my bachelor's degree, 
aiming to develop a lightweight 3D game engine utilizing modern C++.
The OpenGL graphics API was utilized for rendering, Visual Studio was used for coding in C++, and CMake to build the project.
The timeframe for developing and writing the bachelor's thesis was six months excluding the project's planning phase.

Project Highlights:

The complete render pipeline was built from the ground up using the OpenGL API, 
resulting in a forward renderer that incorporates multiple light types, materials, shadows, and additional features.
The Assimp Library was utilized for importing meshes and materials, and it supports .fbx and .obj file formats.
GLSL was utilized as the shader language for rendering. 
The engine offers opaque materials and skybox materials complete with textures.
The engine architecture and scripting draw inspiration from Unreal Engine utilizing components and 
Unreal-style actors for scripting purposes.
A debug console was implemented to provide a clear overview of the scripted code for debugging and execution order.
The Bullet Physics library was utilized to implement the physics for the engine, enabling collision detection, 
forces, raycasts, and overlaps.

Libraries used:

GLAD & GLFW;
Bullet Physics;
GLM;
STBI;
Assimp;
ImGuizmo;
ImGUI;
