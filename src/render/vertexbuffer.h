#ifndef VERTEXBUFFER_H
#define VERTEXBUFFER_H

#include "surv/render/vertexbuffer.h"
#include "surv/render/vma.h"
#include <vulkan/vulkan_core.h>

struct SurvVertexBuffer {
    VkBuffer buffer;
    VmaAllocation allocation;
    VmaAllocationInfo info;
    usize capacity;
    usize vertex_count;
};

#endif /* RENDERBUFFER_H */