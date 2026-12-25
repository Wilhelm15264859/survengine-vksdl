#version 450 core

layout(set = 0, binding = 0) uniform TriangleUBO {
    mat4 model;
    mat4 view;
    mat4 projection;
} ubo;

layout (location = 0) in vec3 a_Pos;
layout (location = 1) in vec3 a_Color;

layout (location = 0) out vec3 fragColor;


void main() {
    gl_Position = ubo.projection * ubo.view * ubo.model * vec4(a_Pos, 1.0);
    fragColor = a_Color;
}
