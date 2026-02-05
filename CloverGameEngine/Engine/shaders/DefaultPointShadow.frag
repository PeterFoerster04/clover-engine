#version 460 core
in vec4 FragPosWorld;

uniform vec3 lightPos;
uniform float farPlane;

void main()
{
    float lightDist = length(FragPosWorld.xyz - lightPos);
    lightDist = lightDist / farPlane; // normalize
    gl_FragDepth = lightDist;
}