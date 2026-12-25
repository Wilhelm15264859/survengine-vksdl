#version 450 core

layout (location = 0) in vec3 v_Color;
layout (location = 1) in vec2 v_texCoord;
layout (location = 0) out vec4 FragColor;

layout (binding = 1) uniform sampler2D tex;

void main() {
    FragColor = texture(tex, v_texCoord) * vec4(v_Color, 1.0);
}
