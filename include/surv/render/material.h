#ifndef SURV_SHADER_H
#define SURV_SHADER_H

#include "surv/common.h"
#include "surv/file.h"
#include "surv/render/material.h"
#include "surv/render/window.h"

typedef struct SurvRenderMaterial SurvRenderMaterial;

typedef struct {
    enum SurvShaderStageBits {
        SURV_SHADER_STAGE_VERTEX_BIT                    = 1 << 0,
        SURV_SHADER_STAGE_TESSELLATION_CONTROL_BIT      = 1 << 1,
        SURV_SHADER_STAGE_TESSELLATION_EVALUATION_BIT   = 1 << 2,
        SURV_SHADER_STAGE_GEOMETRY_BIT                  = 1 << 3,
        SURV_SHADER_STAGE_FRAGMENT_BIT                  = 1 << 4,
        SURV_SHADER_STAGE_COMPUTE_BIT                   = 1 << 5,
    } stage;
    const char* entryPoint;
    const File file;
} Shader;

#define SHADER_MAX 1024

#ifdef __cplusplus
extern "C" {
#endif

// ... = struct Shader s1, struct Shader s2 ... struct Shader s(count-1)
int survMakeMaterial(SurvRenderMaterial** material, usize count, ...);
int survSetCurrentMaterial(Window* window, SurvRenderMaterial* material);
void survDestroyMaterial(SurvRenderMaterial* material);

#ifdef __cplusplus
}
#endif

#endif /* SURV_SHADER_H */