#ifndef SHADER_H
#define SHADER_H

#include "surv/render/material.h"
#include <vulkan/vulkan_core.h>

#ifdef __cplusplus
extern "C" {
#endif
struct SurvMaterial {
    VkPipeline              pipeline;
    VkPipelineLayout        pipeline_layout;
    VkDescriptorSet         set;
    VkDescriptorSetLayout   set_layout;
};

#ifdef __cplusplus
}
#endif

#endif /* SHADER_H */