#ifndef SURV_SHADER_H
#define SURV_SHADER_H

#include "surv/common.h"

enum ShaderType {
    SHADER_TYPE_VERTEX,
    SHADER_TYPE_FRAGMENT,
    SHADER_TYPE_MAX,
};

#define SHADER_MAX 1024

#ifdef __cplusplus
extern "C" {
#endif

int setShaderVertex(Window* window, const char* spir_v_shader, usize size);
int setShaderFragment(Window* window, const char* spir_v_shader, usize size);

#ifdef __cplusplus
}
#endif

#endif /* SURV_SHADER_H */