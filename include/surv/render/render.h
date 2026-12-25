#ifndef SURV_RENDER_H
#define SURV_RENDER_H

#include "surv/render/vertexbuffer.h"
#include "surv/render/window.h"
#include "surv/common.h"

#ifdef __cplusplus
extern "C" {
#endif


typedef struct {
    u32 location;
    u32 binding;
    enum SurvVertexFormat {
        SURV_VERTEX_FLOAT,   // float
        SURV_VERTEX_VEC2,    // vec2
        SURV_VERTEX_VEC3,    // vec3
        SURV_VERTEX_VEC4,    // vec4
        SURV_VERTEX_INT,     // int
        SURV_VERTEX_UINT,    // uint
        SURV_VERTEX_RGBA8,   // vec4 (сжатый цвет 0..255)
    } format;
    u32 offset;
} SurvVertexAttribute;
typedef struct {
    usize binding;
    usize stride;
    enum SurvVertexInputRate {
        SURV_INPUT_RATE_VERTEX = 0,
        SURV_INPUT_RATE_INSTANCE = 1,
        SURV_INPUT_RATE_MAXENUM = 0xFFFFFFFF,
    } rate;
} SurvVertexBinding;

int survSetVertexBindings ( SurvVertexBinding* bindings, usize count );
int survSetVertexAttributes ( SurvVertexAttribute* attrs, usize count );
int survDrawVertices(Window* window, SurvVertexBuffer* vb, u32 vertex_count);

int initVMA();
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

#ifdef __cplusplus
}
#endif

#endif /* SURV_RENDER_H */