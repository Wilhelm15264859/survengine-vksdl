#ifndef SURVWINDOW_H
#define SURVWINDOW_H

#include "SDL3/SDL.h"
#include "SDL3/SDL_vulkan.h"
#include <vulkan/vulkan.h>

#include <stdbool.h>

#include "surv/core.h"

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
    usize       vertex_shader_size;
    const char* fragment_shader;
    usize       fragment_shader_size;

    VmaAllocator      allocator;
    VkBuffer          vertex_buffers[CMD_BUFFERS];
    VmaAllocation     vertex_allocations[CMD_BUFFERS];
    VmaAllocationInfo vertex_infos[CMD_BUFFERS];
    usize             vertex_buffer_capacity[CMD_BUFFERS];
    bool              vertices_dirty[CMD_BUFFERS];

    VkPipelineLayout pipeline_layout;
    VkPipeline       pipeline;

    VkBuffer* storage_buffers;
    usize storage_buffers_count;
    usize storage_buffers_capacity;
};

#endif /* SURVWINDOW_H */