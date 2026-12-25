#ifndef SURVWINDOW_H
#define SURVWINDOW_H

#include "SDL3/SDL_vulkan.h"
#include <vulkan/vulkan.h>

#include <stdbool.h>
#include <vulkan/vulkan_core.h>

#include "surv/render/window.h"
#include "render.h"

struct Window {
    SDL_Window*  source_win;

    VkSurfaceKHR        surface;
    VkSwapchainKHR      swapchain;
    VkImage*            swapchain_images;
    VkImageView*        image_views;

    VkSemaphore* image_ready;
    VkSemaphore* render_done;
    VkFence*     in_flight;

    VkFormat format;

    u32 extent_width;
    u32 extent_height;
    u32 image_count;
    u32 frame;

    VkCommandBuffer*    cmd_buffers;

    SurvMaterial* current_material;
    SurvMaterial* default_material;
    
    VkBuffer* storage_buffers;
    usize storage_buffers_count;
    usize storage_buffers_capacity;
};

int getWindowCount ( void );

#endif /* SURVWINDOW_H */