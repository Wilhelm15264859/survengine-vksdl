/* STD */
#include <stdlib.h>

/* Local */
#include "surv/render/common.h"
#include "ssbo.h"
#include "render.h"

#include "surv/common.h"
#include "surv/render/window.h"
#include "surv/render/renderobject.h"
#include "surv/render/ssbo.h"


struct StorageAllocation {
    Window*           window;
    VmaAllocationInfo info;
    VmaAllocation     allocation;
    VkBuffer          buffer;
};

int surveGMalloc(Window* window, usize size, StorageAllocation** pstorage) {
    if (!pstorage)
        return FAIL;

    StorageAllocation* out_storage = calloc(0, sizeof(StorageAllocation));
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
        window->allocator,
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
void surveGFree(StorageAllocation* storage) {
    vmaDestroyBuffer(storage->window->allocator, storage->buffer, storage->allocation);
}
void surveGMemCpy(StorageAllocation* storage, void* src, usize size) {
    memcpy(storage->info.pMappedData, src, size);
    vmaFlushAllocation(storage->window->allocator, storage->allocation, 0, size);
}