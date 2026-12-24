#version 450 core
layout (location = 0) in vec3 a_Pos;
layout (location = 1) in vec2 a_TexCoord;
layout (location = 2) in vec3 a_Color;

layout(set = 0, binding = 0) uniform UniformBufferObject {
    uniform mat4 u_Model;
    uniform mat4 u_View;
    uniform mat4 u_Projection;
} ubo;

layout (location = 0) out vec2 TexCoord;
layout (location = 1) out vec3 v_Color;

void main() {
    v_Color = a_Color;
    gl_Position = ubo.u_Projection * ubo.u_View * ubo.u_Model * vec4(a_Pos, 1.0);
    TexCoord = a_TexCoord;
}
