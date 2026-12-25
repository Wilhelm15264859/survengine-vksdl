#ifndef TEXTURE_H
#define TEXTURE_H

#include "surv/render/texture.h"

#ifdef __cplusplus
extern "C" {
#endif

struct SurvTexture {
    int width, height, channels;
    usize size;

    VkImage image;
    VkImageView image_view;
    VkSampler sampler;
    VmaAllocation allocation;
};

#ifdef __cplusplus
}
#endif

#endif /* TEXTURE_H */