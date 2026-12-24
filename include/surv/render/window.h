#ifndef SURV_RENDER_WINDOW_H
#define SURV_RENDER_WINDOW_H

#include "surv/render/input.h"

#include <SDL3/SDL.h>
#include <vulkan/vulkan.h>

#include "surv/core.h"
#include "surv/vma.h"

#ifndef CMD_BUFFERS
#   define CMD_BUFFERS 2
#endif

#define WINDOW_MAX ((size_t) 16)
#define WINDOW_NULL ((WINDOW_MAX) + (1))

#define DEFAULT_WIDTH 800
#define DEFAULT_HEIGHT 450
#define DEFAULT_SIZE ((Vector2) {DEFAULT_WIDTH, DEFAULT_HEIGHT})
#define DEFAULT_RECT ((Rect2) { {0, 0}, DEFAULT_SIZE})

typedef struct vertex_t Vertex;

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

    u32 extent_width;
    u32 extent_height;
    u32 image_count;
    u32 frame;

    u32 graphic_family;
    u32 present_family;

    Vertex* vertices;
    usize   vertex_count;
    usize   vertices_capacity;

    const char* vertex_shader;
    const char* fragment_shader;

    VmaAllocator      allocator;
    VkBuffer          vertex_buffers[CMD_BUFFERS];
    VmaAllocation     vertex_allocations[CMD_BUFFERS];
    VmaAllocationInfo vertex_infos[CMD_BUFFERS];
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
