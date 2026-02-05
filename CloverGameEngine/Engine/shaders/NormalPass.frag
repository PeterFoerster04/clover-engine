#version 330 core
in vec3 Normal;
out vec3 FragColor;

void main() {
    vec3 normal = normalize(Normal);
    FragColor = normal * 0.5 + 0.5;
}