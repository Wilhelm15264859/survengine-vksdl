#version 450 core

layout(set = 0, binding = 0) uniform TriangleUBO {
    mat4 model;
    mat4 view;
    mat4 projection;
} ubo;

layout (location = 0) in vec3 a_Pos;
layout (location = 1) in vec3 a_Color;
layout (location = 2) in vec2 a_TexCoord;

layout (location = 0) out vec3 v_Color;
layout (location = 1) out vec2 v_texCoord;

void main() {
    gl_Position = ubo.projection * ubo.view * ubo.model * vec4(a_Pos, 1.0);
    v_Color = a_Color;
    v_texCoord = a_TexCoord;
}
