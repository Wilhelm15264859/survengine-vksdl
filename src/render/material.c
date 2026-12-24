#include <stdarg.h>
#include <stdlib.h>
#include <vulkan/vulkan_core.h>

#include "surv/file.h"
#include "surv/render/render.h"
#include "surv/render/window.h"
#include "surv/render/material.h"
#include "surv/common.h"

#include "window.h"
#include "render.h"
#include "material.h"


static VkVertexInputBindingDescription* vert_bindings = NULL;
static usize vert_binding_count = 0;
static VkVertexInputAttributeDescription* vert_attributes = NULL;
static usize vert_attribute_count = 0;

static VkPipeline createPipeline( Window*, SurvRenderMaterial*, VkPipelineLayout );

static VkShaderStageFlagBits convertStage(enum SurvShaderStageBits stage) {
    return (VkShaderStageFlagBits) stage;
}

/*!
    \brief make shader stage list
    \brief[in] window The window
    \brief[out] pstages     Stages
    \brief[out] count       Stage count
    \retval 0 OK
    \retval -1 FAIL
*/
int makeShaderStages(SurvRenderMaterial* material, VkPipelineShaderStageCreateInfo** pstages, usize* count) {
    if (material == NULL || pstages == NULL || count == NULL) return FAIL;
    *pstages = calloc(material->shader_count, sizeof(VkPipelineShaderStageCreateInfo));
    if (!*pstages) {
        return FAIL;
    }
    for (usize i = 0; i < material->shader_count; i++) {
        (*pstages)[i].sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
        (*pstages)[i].stage = convertStage(material->shader_stages[i]);
        (*pstages)[i].module = material->shaders[i];
        (*pstages)[i].pName = material->shader_entry_points[i];
    }
    *count = material->shader_count;
    return OK;
}
static VkFormat toVkFormat(enum SurvVertexFormat format) {
    switch ( format ) {
    case SURV_VERTEX_FLOAT: return VK_FORMAT_R32_SFLOAT;
    case SURV_VERTEX_VEC2: return VK_FORMAT_R32G32_SFLOAT;
    case SURV_VERTEX_VEC3: return VK_FORMAT_R32G32B32_SFLOAT;
    case SURV_VERTEX_VEC4: return VK_FORMAT_R32G32B32A32_SFLOAT;
    case SURV_VERTEX_INT: return VK_FORMAT_R32_SINT;
    case SURV_VERTEX_UINT: return VK_FORMAT_R32_UINT;
    case SURV_VERTEX_RGBA8: return VK_FORMAT_R8G8B8A8_UNORM;
    }
}
static VkVertexInputRate toVkInputRate(enum SurvVertexInputRate rate) {
    return (VkVertexInputRate) rate;
}

int survSetVertexBindings ( SurvVertexBinding* bindings, usize count ) {
    if (bindings == NULL || count == 0) return FAIL;
    if (vert_bindings != NULL || vert_binding_count != 0) {
        free(vert_bindings);
        vert_bindings = NULL;
        vert_binding_count = 0;
    }
    vert_bindings = calloc(count, sizeof(VkVertexInputBindingDescription));
    vert_binding_count = count;
    for (usize i = 0; i < count; i++) {
        vert_bindings[i].binding = bindings[i].binding;
        vert_bindings[i].stride = bindings[i].stride;
        vert_bindings[i].inputRate = toVkInputRate(bindings[i].rate);
    }
    return OK;
}
int survSetVertexAttributes ( SurvVertexAttribute* attrs, usize count ) {
    if ( attrs == NULL || count == 0) return FAIL;
    if (vert_attributes != NULL || vert_attribute_count != 0) {
        free(vert_attributes);
        vert_attributes = NULL;
        vert_attribute_count = 0;
    }
    vert_attributes = calloc(count, sizeof(VkVertexInputAttributeDescription));
    vert_attribute_count = count;
    for (usize i = 0; i < count; i++) {
        vert_attributes[i].binding = attrs[i].binding;
        vert_attributes[i].location = attrs[i].location;
        vert_attributes[i].format = toVkFormat(attrs[i].format);
        vert_attributes[i].offset = attrs[i].offset;
    }
    return OK;
}
static VkShaderModule createShaderModule(VkDevice device, const char* code, usize size) {
    if (code == NULL || size == 0 || size % 4 != 0) return VK_NULL_HANDLE;

    VkShaderModuleCreateInfo info = {
        .sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO,
        .codeSize = size,
        .pCode = (const u32*)code
    };
    VkShaderModule module = VK_NULL_HANDLE;
    if (vkCreateShaderModule(device, &info, NULL, &module) != VK_SUCCESS)
        return VK_NULL_HANDLE;
    return module;
}

static int setShader(SurvRenderMaterial* material, usize idx, const File file) {
    if (!material || idx >= material->shader_count) return FAIL;
    material->shaders[idx] = createShaderModule(getRenderEngine()->device, (const char*) file.bytes, file.length);
    if (material->shaders[idx] == VK_NULL_HANDLE) {
        /* CLEANUP */
        return FAIL;
    }
    return OK;
}

void cleanShaders(SurvRenderMaterial* material) {
    for (usize i = 0; i < material->shader_count; i++) 
        if (material->shaders[i] != VK_NULL_HANDLE) 
            vkDestroyShaderModule(getRenderEngine()->device, material->shaders[i], NULL);
    free(material->shaders);
    free(material->shader_entry_points);
    free(material->shader_stages);
    material->shaders = NULL;
    material->shader_entry_points = NULL;
    material->shader_stages = NULL;
    material->shader_count = 0;
}

int survMakeMaterial(SurvRenderMaterial** pmaterial, usize count, ...) {
    if (pmaterial == NULL || count == 0) return FAIL;
    SurvRenderMaterial* material = calloc(1, sizeof(SurvRenderMaterial));
    material->shaders = calloc(count, sizeof(VkShaderModule));
    material->shader_entry_points = calloc (count, sizeof(const char*)); // Who owns funcname? Not me
    material->shader_stages = calloc (count, sizeof(enum SurvShaderStageBits));
    material->shader_count = count;
    va_list args;
    va_start(args, count);
    for (usize i = 0; i < count; i++) {
        Shader shader = va_arg(args, Shader);
        if (setShader(material, i, shader.file) != OK) {
            va_end(args);
            survDestroyMaterial(material);
            return FAIL;
        }
        material->shader_entry_points[i] = shader.entryPoint;
        material->shader_stages[i] = shader.stage;
    }
    va_end(args);
    *pmaterial = material;
    return OK;
}
int setupMaterials(Window* window, VkPipeline* ppipeline, VkPipelineLayout* playout, SurvRenderMaterial* material) {
    if (!ppipeline || !playout || !material) return FAIL;
    VkDevice device = getRenderEngine()->device;
    VkPipelineLayout layout = VK_NULL_HANDLE;
    VkPipeline pipeline = VK_NULL_HANDLE;
    
    VkPipelineLayoutCreateInfo layout_info = {
        .sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO
    };
    
    if (vkCreatePipelineLayout(device, &layout_info, NULL, &layout) == VK_SUCCESS)
        pipeline = createPipeline(window, material, layout);
    else {
        layout = VK_NULL_HANDLE;
        cleanShaders(material);
    }

    if (pipeline == VK_NULL_HANDLE) {
        vkDestroyPipelineLayout(device, layout, NULL);
        return FAIL;
    }

    vkDeviceWaitIdle(device);
    if (*ppipeline != VK_NULL_HANDLE) vkDestroyPipeline(device, *ppipeline, NULL);
    if (playout && *playout != VK_NULL_HANDLE) vkDestroyPipelineLayout(device, *playout, NULL);
    *ppipeline        = pipeline;
    *playout = layout;
    
    return OK;
}
int survSetCurrentMaterial(Window* window, SurvRenderMaterial* material) {
    if (!window || !material) return FAIL;
    return setupMaterials(window, &window->pipeline, &window->pipeline_layout, material);
}
void survDestroyMaterial(SurvRenderMaterial* material) {
    if (!material) return;
    cleanShaders(material);
    free(material);
}
VkPipeline createPipeline(
    Window* window,
    SurvRenderMaterial* material,
    VkPipelineLayout layout
) {
    VkPipelineVertexInputStateCreateInfo vertex_input_state = {
        .sType = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO,
        .vertexBindingDescriptionCount = vert_binding_count,
        .pVertexBindingDescriptions = vert_bindings,
        .vertexAttributeDescriptionCount = vert_attribute_count,
        .pVertexAttributeDescriptions = vert_attributes
    };
    VkPipelineInputAssemblyStateCreateInfo input_asm_state = {
        .sType = VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO,
        .topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST,
        .primitiveRestartEnable = VK_FALSE
    };

    VkPipelineViewportStateCreateInfo viewport_state = {
        .sType = VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO,
        .viewportCount = 1,
        .scissorCount = 1
    };
    VkDynamicState dynamic_states[] = {
        VK_DYNAMIC_STATE_VIEWPORT,
        VK_DYNAMIC_STATE_SCISSOR
    };
    VkPipelineDynamicStateCreateInfo dynamic_state = {
        .sType = VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO,
        .dynamicStateCount = 2,
        .pDynamicStates = dynamic_states
    };

    VkPipelineRasterizationStateCreateInfo rasterization_state = {
        .sType = VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO,
        .polygonMode = VK_POLYGON_MODE_FILL,
        .cullMode = VK_CULL_MODE_NONE,
        .frontFace = VK_FRONT_FACE_COUNTER_CLOCKWISE,
        .lineWidth = 1.0f
    };
    VkPipelineMultisampleStateCreateInfo multisample_state = {
        .sType = VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO,
        .rasterizationSamples = VK_SAMPLE_COUNT_1_BIT
    };

    VkPipelineColorBlendAttachmentState blend_attachment = {
        .blendEnable = VK_FALSE,
        .colorWriteMask =
            VK_COLOR_COMPONENT_R_BIT | VK_COLOR_COMPONENT_G_BIT |
            VK_COLOR_COMPONENT_B_BIT | VK_COLOR_COMPONENT_A_BIT
    };
    VkPipelineColorBlendStateCreateInfo blend_state = {
        .sType = VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO,
        .attachmentCount = 1,
        .pAttachments = &blend_attachment
    };

    VkPipelineRenderingCreateInfo rendering_info = {
        .sType = VK_STRUCTURE_TYPE_PIPELINE_RENDERING_CREATE_INFO,
        .colorAttachmentCount = 1,
        .pColorAttachmentFormats = &window->format
    };

    VkPipelineShaderStageCreateInfo* stages = NULL;
    usize stage_count = 0;
    makeShaderStages(material, &stages, &stage_count);

    VkGraphicsPipelineCreateInfo info = {
        .sType = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO,
        .pNext = &rendering_info,
        .stageCount = stage_count,
        .pStages = stages,
        .pVertexInputState = &vertex_input_state,
        .pInputAssemblyState = &input_asm_state,
        .pViewportState = &viewport_state,
        .pRasterizationState = &rasterization_state,
        .pMultisampleState = &multisample_state,
        .pColorBlendState = &blend_state,
        .pDynamicState = &dynamic_state,
        .layout = layout,
        .renderPass = VK_NULL_HANDLE,
        .basePipelineIndex = -1
    };

    VkPipeline pipeline = VK_NULL_HANDLE;
    if (vkCreateGraphicsPipelines(
        getRenderEngine()->device,
        VK_NULL_HANDLE,
        1,
        &info,
        NULL,
        &pipeline
    ) != VK_SUCCESS) pipeline = VK_NULL_HANDLE;
    free(stages);
    return pipeline;
}
