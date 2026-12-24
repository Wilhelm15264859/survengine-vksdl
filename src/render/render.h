#ifndef RENDER_H
#define RENDER_H

#ifndef CMD_BUFFERS
#   define CMD_BUFFERS 2
#endif

#include "surv/common.h"
#include "surv/render/input.h"
#include "surv/render/window.h"

#include "window.h"

#ifdef __cplusplus
extern "C" {
#endif

int attachVulkan ( Window* window );
void detachVulkan ( Window* window );

int start ( Window* window );

#ifdef __cplusplus
}
#endif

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
int draw(Window* window);
int createVertexBuffers(Window* window);
int setShaders(Window* window);
int start(Window* window);

#endif /* RENDER_H */
