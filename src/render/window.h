#ifndef SURVWINDOW_H
#define SURVWINDOW_H

#include "SDL3/SDL.h"
#include "SDL3/SDL_vulkan.h"
#include <vulkan/vulkan.h>

struct Window {
    SDL_Window*  source_win;
    VkInstance   instance;
    VkSurfaceKHR surface;
    VkDevice     device;

    VkSemaphore* image_ready;
    VkSemaphore* render_done;
    VkFence*     in_flight;

    VkCommandBuffer* cmd_buffers;
    VkCommandPool    cmd_pool;
    VkSwapchainKHR   swapchain;

    VkImage*     swapchain_images;
    VkImageView* image_views;

    VkQueue graphic_queue;
    VkQueue present_queue;

    VkPhysicalDevice physical_device;

    VkFormat format;

    uint32_t extent_width;
    uint32_t extent_height;
    uint32_t image_count;
    uint32_t frame;

    uint32_t graphic_family;
    uint32_t present_family;
};

#endif /* SURVWINDOW_H */