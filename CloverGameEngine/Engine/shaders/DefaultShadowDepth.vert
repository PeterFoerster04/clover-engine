#version 330 core
layout (location = 0) in vec3 aPos;

#define MAX_LIGHTS 8

uniform mat4 model;
uniform mat4 lightSpaceMatrices[MAX_LIGHTS]; 
uniform int lightIndex;

void main()
{
    gl_Position = lightSpaceMatrices[lightIndex] * model * vec4(aPos, 1.0);
}