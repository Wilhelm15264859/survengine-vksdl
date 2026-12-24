#ifndef RENDER_H
#define RENDER_H

#include "surv/render/material.h"
#include "surv/render/vertexbuffer.h"
#ifndef CMD_BUFFERS
#   define CMD_BUFFERS 2
#endif

#include <vulkan/vulkan_core.h>

#include "surv/common.h"
#include "surv/render/window.h"


typedef struct {
    SurvRenderMaterial* defaultMaterial;

    VkInstance          instance;
    VkDevice            device;
    VkPhysicalDevice    physical_device;
    VmaAllocator        allocator;
    VkCommandPool       cmd_pool;
    VkQueue             graphic_queue;
    VkQueue             present_queue;
    u32                 graphic_family;
    u32                 present_family;
} RenderEngine;

#ifdef __cplusplus
extern "C" {
#endif

int attachVulkan ( Window* window );
void detachVulkan ( Window* window );

int start ( Window* window );


int attachVulkan(Window* window);
void clearVk(Window* window);
void detachVulkan(Window* window);
void cmdPipelineBarrier2(
    VkCommandBuffer commandBuffer,
    VkImage image,
    VkImageLayout oldLayout,
    VkImageLayout newLayout
);
VkResult queueSubmit2(
    VkQueue queue,
    VkCommandBuffer commandBuffer,
    VkSemaphore waitSemaphore,
    VkSemaphore signalSemaphore,
    VkFence fence
);
VkResult queuePresentKHR(
    VkQueue queue,
    VkSwapchainKHR swapchain,
    size_t imageIndex,
    VkSemaphore waitSemaphore
);
int recreate(Window* window);

int createVertexBuffers(Window* window);

RenderEngine* getRenderEngine ( void );

#ifdef __cplusplus
}
#endif
#endif /* RENDER_H */
