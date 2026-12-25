#include <stdlib.h>
#include <string.h>
#include <vulkan/vulkan_core.h>
#include <wchar.h>
#include "vertexbuffer.h"
#include "render.h"
#include "surv/render/vertexbuffer.h"
#include "window.h"
#include "surv/common.h"
#include "surv/render/vma.h"
#include "surv/render/window.h"

static const VkBufferCreateInfo BUFFER_CREATE_INFO = {
    .sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO,
};
static const VmaAllocationCreateInfo alloc_info = {
    .usage = VMA_MEMORY_USAGE_AUTO,
    .flags = VMA_ALLOCATION_CREATE_HOST_ACCESS_SEQUENTIAL_WRITE_BIT |
             VMA_ALLOCATION_CREATE_MAPPED_BIT,
};
enum SurvVBUsage {
    SURV_BUFFER_USAGE_WRITE = 1 << 0,
    SURV_BUFFER_USAGE_READ = 1 << 1,
};

static VmaAllocationCreateFlagBits vbUsageGetFlags(enum SurvVBUsage usage) {
    VmaAllocationCreateFlagBits bits = 0;
    if (usage & SURV_BUFFER_USAGE_WRITE) bits |= VMA_ALLOCATION_CREATE_HOST_ACCESS_SEQUENTIAL_WRITE_BIT;
    if (usage & SURV_BUFFER_USAGE_READ) bits |= VMA_ALLOCATION_CREATE_HOST_ACCESS_RANDOM_BIT;
    return bits;
}

int survVBCreate(SurvVertexBuffer** out, usize size) {
    if (out == NULL || size == 0) return FAIL;
    VkBufferCreateInfo bci = BUFFER_CREATE_INFO;
    bci.sharingMode = VK_SHARING_MODE_EXCLUSIVE;
    bci.usage = VK_BUFFER_USAGE_VERTEX_BUFFER_BIT;
    bci.size = size;

    SurvVertexBuffer* buffer = calloc(1, sizeof(SurvVertexBuffer));

    if (vmaCreateBuffer(
        getRenderEngine()->allocator,
        &bci,
        &alloc_info,
        &buffer->buffer, 
        &buffer->allocation,
        &buffer->info
    ) != VK_SUCCESS) {
        free(buffer);
        return FAIL;
    }
    buffer->capacity = size;
    *out = buffer;
    return OK;
}

int survVBDestroy(SurvVertexBuffer** pbuffer) {
    if (pbuffer == NULL || *pbuffer == NULL) return FAIL;
    SurvVertexBuffer* buffer = *pbuffer;
    vmaDestroyBuffer(getRenderEngine()->allocator, buffer->buffer, buffer->allocation);
    free(buffer);
    *pbuffer = NULL;
    return OK;
}

int survVBWrite(SurvVertexBuffer* buffer, const void* data, usize offset, usize size) {
    if (buffer == NULL || data == NULL || size == 0) return FAIL; 
    if (offset + size > buffer->capacity) return FAIL;
    u8* dst = (u8*) buffer->info.pMappedData + offset;
    memcpy(dst, data, size);

    if (vmaFlushAllocation(
        getRenderEngine()->allocator,
        buffer->allocation,
        offset,
        size
    ) != VK_SUCCESS) return FAIL;
    return OK;
}
int survVBRead(SurvVertexBuffer* buffer, void* data, usize offset, usize size) {
    if (buffer == NULL || data == NULL || size == 0) return FAIL; 
    if (offset + size > buffer->capacity) return FAIL;


    if (vmaInvalidateAllocation(
        getRenderEngine()->allocator,
        buffer->allocation,
        offset,
        size
    ) != VK_SUCCESS) return FAIL;
    u8* src = (u8*) buffer->info.pMappedData + offset;
    memcpy(data, src, size);
    return OK;
}