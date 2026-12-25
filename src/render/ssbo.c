/* STD */
#include <stdlib.h>


#include "surv/common.h"
#include "surv/render/window.h"
#include "surv/render/ssbo.h"

/* Local */
#include "window.h"
#include "ssbo.h"
#include "render.h"
#include "texture.h"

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
int survGSrcMalloc(Window* window, usize size, StorageAllocation** pstorage) {
    if (!pstorage)
        return FAIL;

    StorageAllocation* out_storage = calloc(1, sizeof(StorageAllocation));
    out_storage->window = window;

    VkBufferCreateInfo buffer_info = {
    .sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO,
        .size = size,
        .usage = VK_BUFFER_USAGE_TRANSFER_SRC_BIT,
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

int survGImageMalloc(Window* window, SurvTexture* texture) {
    VkImageCreateInfo image_info = {
        .sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO,
        .imageType = VK_IMAGE_TYPE_2D,
        .format = VK_FORMAT_R8G8B8A8_SRGB,
        .extent = { (u32)texture->width, (u32)texture->height, 1 },
        .mipLevels = 1,
        .arrayLayers = 1,
        .samples = VK_SAMPLE_COUNT_1_BIT,
        .tiling = VK_IMAGE_TILING_OPTIMAL,
        .usage = VK_IMAGE_USAGE_TRANSFER_DST_BIT | VK_IMAGE_USAGE_SAMPLED_BIT,
        .sharingMode = VK_SHARING_MODE_EXCLUSIVE,
        .initialLayout = VK_IMAGE_LAYOUT_UNDEFINED
    };

    VmaAllocationCreateInfo alloc_info = {
        .usage = VMA_MEMORY_USAGE_AUTO
    };

    VkImage image = VK_NULL_HANDLE;
    VmaAllocation image_alloc = VK_NULL_HANDLE;

    VkResult res = vmaCreateImage(
        getRenderEngine()->allocator,
        &image_info,
        &alloc_info,
        &image,
        &image_alloc,
        NULL
    );
    if (res != VK_SUCCESS) return FAIL;

    texture->allocation = image_alloc;
    texture->image      = image;

    VkImageViewCreateInfo view_info = {
        .sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO,
        .image = image,
        .viewType = VK_IMAGE_VIEW_TYPE_2D,
        .format = VK_FORMAT_R8G8B8A8_SRGB,
        .subresourceRange = {
            .aspectMask = VK_IMAGE_ASPECT_COLOR_BIT,
            .baseMipLevel = 0,
            .levelCount = 1,
            .baseArrayLayer = 0,
            .layerCount = 1
        }
    };

    VkImageView view = VK_NULL_HANDLE;
    res = vkCreateImageView(getRenderEngine()->device, &view_info, NULL, &view);
    if (res != VK_SUCCESS) {
        vmaDestroyImage(getRenderEngine()->allocator, image, image_alloc);
        return FAIL;
    }

    VkSamplerCreateInfo sampler_info = {
        .sType = VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO,

        .magFilter = VK_FILTER_LINEAR,
        .minFilter = VK_FILTER_LINEAR,
        .mipmapMode = VK_SAMPLER_MIPMAP_MODE_LINEAR,

        .addressModeU = VK_SAMPLER_ADDRESS_MODE_REPEAT,
        .addressModeV = VK_SAMPLER_ADDRESS_MODE_REPEAT,
        .addressModeW = VK_SAMPLER_ADDRESS_MODE_REPEAT,

        .anisotropyEnable = VK_FALSE,
        .maxAnisotropy = 1.0f,
        .minLod = 0.0f,
        .maxLod = VK_LOD_CLAMP_NONE
    };

    VkSampler sampler = VK_NULL_HANDLE;
    res = vkCreateSampler(getRenderEngine()->device, &sampler_info, NULL, &sampler);
    if (res != VK_SUCCESS) {
        vkDestroyImageView(getRenderEngine()->device, view, NULL);
        return FAIL;
    }

    texture->image_view = view;
    texture->sampler = sampler;
    return OK;
}

void survGFree(StorageAllocation* storage) {
    vmaDestroyBuffer(getRenderEngine()->allocator, storage->buffer, storage->allocation);
    free(storage);
}
void survGImageFree(SurvTexture* texture) {
    vkDestroySampler(
        getRenderEngine()->device,
        texture->sampler,
        NULL
    );
    vkDestroyImageView(
        getRenderEngine()->device,
        texture->image_view,
        NULL
    );
    vmaDestroyImage(getRenderEngine()->allocator, texture->image, texture->allocation);
}

void survGMemCpy(StorageAllocation* storage, void* src, usize size) {
    memcpy(storage->info.pMappedData, src, size);
    vmaFlushAllocation(getRenderEngine()->allocator, storage->allocation, 0, size);
}