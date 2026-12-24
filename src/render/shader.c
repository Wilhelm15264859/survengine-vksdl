#include "surv/render/window.h"
#include "surv/render/shader.h"

#include "window.h"
#include "shader.h"

#include "surv/common.h"


int setShaderVertex(Window* window, const char* spir_v_shader, usize size) {
    window->vertex_shader      = spir_v_shader;
    window->vertex_shader_size = size;
    return OK;
}
int setShaderFragment(Window* window, const char* spir_v_shader, usize size) {
    window->fragment_shader      = spir_v_shader;
    window->fragment_shader_size = size;
    return OK;
}