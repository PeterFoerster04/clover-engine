#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;
layout (location = 2) in vec2 aTexCoord;

#define MAX_LIGHTS 8


uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;
uniform mat4 lightSpaceMatrices[MAX_LIGHTS];

uniform int lightTypes[MAX_LIGHTS];
uniform int numLights;

out vec2 TexCoord;
out vec3 FragPos;
out vec3 Normal;
out vec4 FragPosLightSpaces[MAX_LIGHTS];

#define LIGHT_TYPE_POINT 0
#define LIGHT_TYPE_DIRECTIONAL 1
#define LIGHT_TYPE_SPOT 2


void main()
{
	FragPos = vec3(model * vec4(aPos, 1.0));
    Normal = mat3(transpose(inverse(model))) * aNormal;
    TexCoord = aTexCoord;
    
    // Only calculate light space positions for directional and spot lights
    for (int i = 0; i < MAX_LIGHTS; ++i) {
        if (i < numLights && (lightTypes[i] == LIGHT_TYPE_DIRECTIONAL || lightTypes[i] == LIGHT_TYPE_SPOT)) {
            FragPosLightSpaces[i] = lightSpaceMatrices[i] * vec4(FragPos, 1.0);
        } else {
            // Set to zero vector for point lights or unused lights
            FragPosLightSpaces[i] = vec4(0.0);
        }
    }
    
    gl_Position = projection * view * model * vec4(aPos, 1.0);
	
}