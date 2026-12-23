#ifndef SURV_RENDER_WINDOW_H
#define SURV_RENDER_WINDOW_H

#include "surv/render/input.h"

#include <SDL3/SDL.h>
#include <vulkan/vulkan.h>

#define WINDOW_MAX ((size_t) 16)
#define WINDOW_NULL ((WINDOW_MAX) + (1))

#define DEFAULT_WIDTH 800
#define DEFAULT_HEIGHT 450
#define DEFAULT_SIZE ((Vector2) {DEFAULT_WIDTH, DEFAULT_HEIGHT})
#define DEFAULT_RECT ((Rect2) { {0, 0}, DEFAULT_SIZE})

typedef struct {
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
} Window;

typedef struct {
    unsigned int x, y;
} Vector2;

typedef struct {
    Vector2 start;
    Vector2 size;
} Rect2;

#ifdef __cplusplus
extern "C" {
#endif

Window* survSpawnWindow(const char* name, unsigned int width, unsigned int height, unsigned int x, unsigned int y);
int survDestroyWindow(Window* window);

#ifdef __cplusplus
}
#endif

#endif /* SURV_RENDER_WINDOW_H */ 
