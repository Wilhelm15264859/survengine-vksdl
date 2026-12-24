#ifndef SURV_RENDER_H
#define SURV_RENDER_H

#include "surv/render/window.h"
#include "surv/common.h"

int initVMA(Window* window);
int allocaImages(Window* window);
int setImageViews(Window* window);
int setRenderDone(Window* window);
int setImageReady(Window* window);
int setInFlight(Window* window);

VkSwapchainKHR createSwapchainKHR(
    VkPhysicalDevice physicalDevice,
    VkDevice device,
    VkSurfaceKHR surface,
    size_t width,
    size_t height,
    u32 graphicsFamily,
    u32 presentFamily,
    VkSwapchainKHR oldSwapchain,
    VkFormat* format,
    u32* extentWidth,
    u32* extentHeight,
    u32* imageCount
);

#endif /* SURV_RENDER_H */