#ifndef SHADER_H
#define SHADER_H

#include "surv/render/material.h"
#include <vulkan/vulkan_core.h>

#ifdef __cplusplus
extern "C" {
#endif
struct SurvRenderMaterial {
    VkShaderModule*             shaders;
    const char**                shader_entry_points;
    enum SurvShaderStageBits*   shader_stages;
    usize                       shader_count;
};

#ifdef __cplusplus
}
#endif

#endif /* SHADER_H */