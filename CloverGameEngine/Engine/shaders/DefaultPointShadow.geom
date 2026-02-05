// Point Light Shadow Geometry Shader - Fixed Version
#version 330 core
layout (triangles) in;
layout (triangle_strip, max_vertices = 18) out;

in vec4 FragPos[];

uniform mat4 shadowMatrices[6];

out vec4 FragPosWorld;

void main()
{
    for (int face = 0; face < 6; ++face)
    {
        gl_Layer = face; // This tells OpenGL which cubemap face to render to
        
        for (int i = 0; i < 3; ++i)
        {
            FragPosWorld = FragPos[i];
            gl_Position = shadowMatrices[face] * FragPos[i];
            EmitVertex();
        }
        EndPrimitive();
    }
}