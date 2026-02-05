#version 330 core
in vec2 TexCoords;
out float FragColor;

uniform sampler2D normalTex;
uniform sampler2D depthTex;
uniform sampler2D noiseTex;
uniform vec3 samples[64];
uniform mat4 projection;
uniform vec2 screenSize;

const float radius = 0.5;
const float bias = 0.025;

// Add near and far plane uniforms
uniform float nearPlane;
uniform float farPlane;

float LinearizeDepth(float depth) {
    float z = depth * 2.0 - 1.0; // Convert to NDC [-1,1]
    return (2.0 * nearPlane * farPlane) / (farPlane + nearPlane - z * (farPlane - nearPlane));
}

vec3 ReconstructPosition(vec2 uv, float depth) {
    // Use the linear depth for reconstruction
    float linearDepth = LinearizeDepth(depth);
    
    // Convert UV to NDC
    vec4 clip = vec4(uv * 2.0 - 1.0, depth * 2.0 - 1.0, 1.0);
    vec4 viewPos = inverse(projection) * clip;
    viewPos.xyz /= viewPos.w;
    
   
    viewPos.z = -linearDepth; // Negative because view space Z is negative
    
    return viewPos.xyz;
}

void main() {
    vec3 normal = texture(normalTex, TexCoords).rgb;
    normal = normalize(normal * 2.0 - 1.0);
    
    float depth = texture(depthTex, TexCoords).r;
    
    // Skip background pixels
    if (depth >= 1.0) {
        FragColor = 1.0;
        return;
    }
    
    vec3 fragPos = ReconstructPosition(TexCoords, depth);
    
    // Generate random vector for rotation
    vec3 randomVec = normalize(texture(noiseTex, TexCoords * screenSize / 4.0).xyz);
    
    // Create TBN matrix
    vec3 tangent = normalize(randomVec - normal * dot(randomVec, normal));
    vec3 bitangent = cross(normal, tangent);
    mat3 TBN = mat3(tangent, bitangent, normal);
    
    float occlusion = 0.0;
    for (int i = 0; i < 64; ++i) {
        // Get sample position
        vec3 samplePos = TBN * samples[i];
        samplePos = fragPos + samplePos * radius;
        
        // Project sample position to screen space
        vec4 offset = projection * vec4(samplePos, 1.0);
        offset.xyz /= offset.w;
        offset.xyz = offset.xyz * 0.5 + 0.5;
        
        // Check if sample is within screen bounds
        if (offset.x < 0.0 || offset.x > 1.0 || offset.y < 0.0 || offset.y > 1.0) {
            continue;
        }
        
        // Get sample depth
        float sampleDepth = texture(depthTex, offset.xy).r;
        float sampleDepthLinear = LinearizeDepth(sampleDepth);
        
        // Range check to reduce false occlusion from distant objects
        float rangeCheck = smoothstep(0.0, 1.0, radius / abs(fragPos.z - (-sampleDepthLinear)));
        
        // Check if sample is occluded
        if (-sampleDepthLinear >= samplePos.z + bias) {
            occlusion += rangeCheck;
        }
    }
    
    occlusion = 1.0 - (occlusion / 64.0);
    FragColor = occlusion;
}