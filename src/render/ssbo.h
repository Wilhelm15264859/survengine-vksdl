#ifndef SSBO_H
#define SSBO_H

#include "surv/common.h"
#include "surv/render/window.h"
#include "surv/render/ssbo.h"


struct StorageAllocation {
    Window*           window;
    VmaAllocationInfo info;
    VmaAllocation     allocation;
    VkBuffer          buffer;
};

#endif /* SSBO_H */
