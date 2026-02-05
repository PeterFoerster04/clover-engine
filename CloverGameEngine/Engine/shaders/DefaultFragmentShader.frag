#version 330 core
out vec4 FragColor;

in vec2 TexCoord;
in vec3 FragPos;
in vec3 Normal;


#define MAX_LIGHTS 8
#define LIGHT_TYPE_POINT 0
#define LIGHT_TYPE_DIRECTIONAL 1
#define LIGHT_TYPE_SPOT 2

struct Light {
    int type;   // 0 = Point, 1 = Directional, 2 = Spot; is passed by casted enum value
    vec3 position;
    vec3 direction;
    vec3 color;
    float intensity;
    float innerCutoff;
    float outerCutoff;
    float farPlane;
};

uniform int lightTypes[MAX_LIGHTS];
uniform Light lights[MAX_LIGHTS];
uniform int numLights;

uniform vec3 viewPos;
uniform sampler2D diffuseTexMap;
uniform vec3 diffuseColor;
uniform bool useTexture;

uniform sampler2D ssaoTex;

uniform samplerCube shadowCubeMaps[MAX_LIGHTS];
uniform sampler2D shadowMaps[MAX_LIGHTS];
uniform mat4 lightSpaceMatrices[MAX_LIGHTS];
in vec4 FragPosLightSpaces[MAX_LIGHTS];

uniform float dirLightShadowResolution;


vec3 CalculateLight(Light light, int lightIndex, vec3 normal, vec3 fragPos, vec3 viewDir);
float CalculateShadow(vec4 fragPosLightSpace, vec3 normal, vec3 lightDir, int lightIndex);
float CalculatePointShadow(vec3 fragPos, vec3 normal, Light light, int lightIndex);

void main()
{
   
   float ao = texture(ssaoTex, TexCoord).r;

   vec3 normal = normalize(Normal);
   vec3 viewDir = normalize(viewPos - FragPos);
   // choosing color source based on whether texture is used
   vec3 baseColor = useTexture ? texture(diffuseTexMap, TexCoord).rgb : diffuseColor;
   

   // Ambient lighting (apply SSAO here only!)
   vec3 ambient = 0.1 * ao * baseColor;


   vec3 finalColor = ambient;
   
    // Only process lights that are actually set
    int actualLights = min(numLights, MAX_LIGHTS);
    for (int i = 0; i < actualLights; ++i) {
        finalColor += CalculateLight(lights[i], i, normal, FragPos, viewDir);
    }
   

    vec3 gammaCorrectedColor = pow(finalColor * baseColor, vec3(1.0 / 2.2));
   
  
    //float occlusion = texture(ssaoTex, TexCoords).r;
    //FragColor = vec4(vec3(occlusion), 1.0);

    FragColor = vec4(gammaCorrectedColor, 1.0);

}

vec3 CalculateLight(Light light, int lightIndex, vec3 normal, vec3 fragPos, vec3 viewDir)
{
    vec3 lightDir;
    float attenuation = 1.0;
    float spotEffect = 1.0;
    float distance = 1.0;

    if (light.type == LIGHT_TYPE_DIRECTIONAL) {
        lightDir = normalize(-light.direction);
    } else {
        lightDir = normalize(light.position - fragPos);
        distance = length(light.position - fragPos);
        float constant = 1.0;
        float linear = 0.09;
        float quadratic = 0.032;
        attenuation = 1.0 / (constant + linear * distance + quadratic * (distance * distance));
    }

    if (light.type == LIGHT_TYPE_SPOT) {
        float theta = dot(lightDir, normalize(-light.direction));
        if (theta > light.outerCutoff) {
            float epsilon = light.innerCutoff - light.outerCutoff;
            spotEffect = clamp((theta - light.outerCutoff) / epsilon, 0.0, 1.0);
        } else {
            return vec3(0.0);
        }
    }

    float diff = max(dot(normal, lightDir), 0.0);
    vec3 reflectDir = reflect(-lightDir, normal);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), 32.0);

    vec3 ambient  = 0.1 * light.color;
    vec3 diffuse  = diff * light.color;
    vec3 specular = 0.5 * spec * light.color;

    // --- SHADOW CALCULATION FOR DIRECTIONAL LIGHT 0 ---
    float shadow = 0.0;
    if (light.type == LIGHT_TYPE_DIRECTIONAL||light.type == LIGHT_TYPE_SPOT) {
        shadow = CalculateShadow(FragPosLightSpaces[lightIndex],normal,lightDir,lightIndex);
    }
    else if (light.type == LIGHT_TYPE_POINT) {
        shadow = CalculatePointShadow(fragPos, normal, light, lightIndex);
    }


    // Only darken diffuse + specular
    vec3 lighting = ambient + (1.0 - shadow) * (diffuse + specular);
    return lighting * light.intensity * attenuation * spotEffect;
   
}

float CalculateShadow(vec4 fragPosLightSpace, vec3 normal, vec3 lightDir, int lightIndex)
{
    vec3 projCoords = fragPosLightSpace.xyz / fragPosLightSpace.w;
    projCoords = projCoords * 0.5 + 0.5;
    
    //discard garbage out of bounds shadow coordinates
    if(projCoords.z > 1.0 || projCoords.x < 0.0 || projCoords.x > 1.0 || projCoords.y < 0.0 || projCoords.y > 1.0)
        return 0.0;

    float currentDepth = projCoords.z;

    // shadow bias
  
    float ndotl = clamp(dot(normalize(normal), normalize(lightDir)), 0.0, 1.0);
    float bias = max(0.000025 * (1.0 - ndotl), 0.000015); // balanced

   
        
    // PCF sampling (soft shadows)
    float shadow = 0.0;
    float texelSize = 1.0 / dirLightShadowResolution; 

    int samples = 1; // 3x3 kernel
    for(int x = -samples; x <= samples; ++x)
    {
        for(int y = -samples; y <= samples; ++y)
        {
            float pcfDepth = texture(shadowMaps[lightIndex], projCoords.xy + vec2(x, y) * texelSize).r;
            shadow += currentDepth - bias > pcfDepth ? 1.0 : 0.0;
        }
    }
    shadow /= pow((2 * samples + 1), 2);


    //float closestDepth = texture(shadowMap, projCoords.xy).r;
    //shadow = currentDepth - bias > closestDepth ? 1.0 : 0.0;


    return shadow;
}


float CalculatePointShadow(vec3 fragPos, vec3 normal, Light light, int lightIndex)
{
    vec3 fragToLight = fragPos - light.position;
    float distance = length(fragToLight); // used multiple times
    float currentDepth = distance;

    // Sample shadow map
    float closestDepth = texture(shadowCubeMaps[lightIndex], fragToLight).r;
    closestDepth *= light.farPlane;

    // Bias based on angle and distance to reduce shadow acne
    float angleFactor = 1.0 - dot(normalize(normal), normalize(fragToLight));
    float distanceFactor = distance / light.farPlane;
    float bias = max(0.05 + 0.015 * angleFactor + 0.01 * distanceFactor, 0.005);

    // Shadow test
    float shadow = currentDepth - bias > closestDepth ? 1.0 : 0.0;

    // Smooth shadow fade near edge of light's range
    float smoothEdge = 0.2; // tweak this between 0.1 0.3
    float fade = smoothstep(light.farPlane, light.farPlane * (1.0 - smoothEdge), distance);
    
    // Multiply shadow amount by fade   makes it blend out near the edge
    shadow *= fade;

    return shadow;
}