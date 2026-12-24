#version 450 core

layout (location = 0) in vec2 TexCoord;
layout (location = 1) in vec3 v_Color;
layout (location = 0) out vec4 FragColor;

// uniform sampler2D u_Texture;

void main() {
    FragColor = vec4(v_Color, 1.0);
}
