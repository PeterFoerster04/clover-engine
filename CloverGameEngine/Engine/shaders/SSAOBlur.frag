#version 330 core
out float FragColor;

in vec2 TexCoords;

uniform sampler2D ssaoInput;
uniform vec2 screenSize;

void main() {
    float result = 0.0;
    float weights[9] = float[](
        1.0 / 16.0, 2.0 / 16.0, 1.0 / 16.0,
        2.0 / 16.0, 4.0 / 16.0, 2.0 / 16.0,
        1.0 / 16.0, 2.0 / 16.0, 1.0 / 16.0
    );

    ivec2 offsets[9] = ivec2[](
        ivec2(-1, -1), ivec2( 0, -1), ivec2( 1, -1),
        ivec2(-1,  0), ivec2( 0,  0), ivec2( 1,  0),
        ivec2(-1,  1), ivec2( 0,  1), ivec2( 1,  1)
    );

    vec2 texelSize = 1.0 / screenSize;

    for (int i = 0; i < 9; i++) {
        vec2 offset = TexCoords + texelSize * offsets[i];
        result += texture(ssaoInput, offset).r * weights[i];
    }

    FragColor = result;
}
