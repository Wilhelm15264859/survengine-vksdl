/* STD */
#include <stdlib.h>


#include "surv/common.h"
#include "surv/render/window.h"
#include "surv/render/ssbo.h"

/* Local */
#include "window.h"
#include "ssbo.h"
#include "render.h"

int survGMalloc(Window* window, usize size, StorageAllocation** pstorage) {
    if (!pstorage)
        return FAIL;

    StorageAllocation* out_storage = calloc(1, sizeof(StorageAllocation));
    out_storage->window = window;

    VkBufferCreateInfo buffer_info = {
    .sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO,
        .size = size,
        .usage = VK_BUFFER_USAGE_STORAGE_BUFFER_BIT,
        .sharingMode = VK_SHARING_MODE_EXCLUSIVE
    };

    VmaAllocationCreateInfo alloc_info = {
        .usage = VMA_MEMORY_USAGE_AUTO,
        .flags = VMA_ALLOCATION_CREATE_HOST_ACCESS_SEQUENTIAL_WRITE_BIT |
                 VMA_ALLOCATION_CREATE_MAPPED_BIT
    };

    VkResult res = vmaCreateBuffer(
        getRenderEngine()->allocator,
        &buffer_info,
        &alloc_info,
        &out_storage->buffer,
        &out_storage->allocation,
        &out_storage->info
    );

    if (res != VK_SUCCESS)
        return FAIL;

    *pstorage = out_storage;

    return OK;
}

void survGFree(StorageAllocation* storage) {
    vmaDestroyBuffer(getRenderEngine()->allocator, storage->buffer, storage->allocation);
}

void survGMemCpy(StorageAllocation* storage, void* src, usize size) {
    memcpy(storage->info.pMappedData, src, size);
    vmaFlushAllocation(getRenderEngine()->allocator, storage->allocation, 0, size);
}