/* STD */
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>

/* EXTERNAL */
#include <vulkan/vulkan.h>
#include <SDL3/SDL_vulkan.h>


/* PUBLIC  */
#include "surv/common.h"
#include "surv/render/window.h"

/* INTERNAL */
#include "window.h"
#include "render.h"


#define NO_FAMILY UINT32_MAX

static int findQueueFamilies(
    VkPhysicalDevice physical_device,
    VkSurfaceKHR surface,
    uint32_t* out_graphic,
    uint32_t* out_present
) {
    uint32_t count = 0;
    vkGetPhysicalDeviceQueueFamilyProperties(physical_device, &count, NULL);
    if (count == 0) return FAIL;

    VkQueueFamilyProperties* properties = malloc(count * sizeof(VkQueueFamilyProperties));
    if (properties == NULL) return FAIL;
    vkGetPhysicalDeviceQueueFamilyProperties(physical_device, &count, properties);

    uint32_t graphic = NO_FAMILY;
    uint32_t present = NO_FAMILY;
    uint32_t i = 0;
    while (i < count) {
        VkBool32 can_present = VK_FALSE;
        if (vkGetPhysicalDeviceSurfaceSupportKHR(
            physical_device, i, surface, &can_present
        ) != VK_SUCCESS) {
            can_present = VK_FALSE;
        }
        bool can_draw = (properties[i].queueFlags & VK_QUEUE_GRAPHICS_BIT) != 0;
        if (can_draw && can_present) {
            graphic = i;
            present = i;
            break;
        }
        if (can_draw && graphic == NO_FAMILY) graphic = i;
        if (can_present && present == NO_FAMILY) present = i;
        i++;
    }
    free(properties);

    if (graphic == NO_FAMILY || present == NO_FAMILY) return FAIL;
    *out_graphic = graphic;
    *out_present = present;
    return OK;
}

static bool hasSwapchainExtension(VkPhysicalDevice physical_device) {
    uint32_t count = 0;
    if (vkEnumerateDeviceExtensionProperties(
        physical_device, NULL, &count, NULL
    ) != VK_SUCCESS || count == 0) return false;

    VkExtensionProperties* properties = malloc(count * sizeof(VkExtensionProperties));
    if (properties == NULL) return false;

    bool found = false;
    if (vkEnumerateDeviceExtensionProperties(
        physical_device, NULL, &count, properties
    ) == VK_SUCCESS) {
        uint32_t i = 0;
        while (i < count && !found) {
            found = strcmp(properties[i].extensionName, VK_KHR_SWAPCHAIN_EXTENSION_NAME) == 0;
            i++;
        }
    }
    free(properties);
    return found;
}

static bool isDeviceSuitable(
    VkPhysicalDevice physical_device,
    VkSurfaceKHR surface,
    uint32_t* graphic,
    uint32_t* present
) {
    VkPhysicalDeviceProperties properties;
    vkGetPhysicalDeviceProperties(physical_device, &properties);
    if (properties.apiVersion < VK_API_VERSION_1_3) return false;

    VkPhysicalDeviceVulkan13Features features13 = {
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_3_FEATURES
    };
    VkPhysicalDeviceFeatures2 features = {
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2,
        .pNext = &features13
    };
    vkGetPhysicalDeviceFeatures2(physical_device, &features);
    if (!features13.dynamicRendering || !features13.synchronization2) return false;

    return hasSwapchainExtension(physical_device) &&
        findQueueFamilies(physical_device, surface, graphic, present) == OK;
}

/* INTERNAL */

/*!
    `window` must be zeroed except for `source_win`

    \retval `OK` on success
    \retval `FAIL` on any error, everything created so far is destroyed
*/
int attachVulkan(Window* window) {
    uint32_t api_version = VK_API_VERSION_1_4;
    if (vkEnumerateInstanceVersion(&api_version) != VK_SUCCESS) goto fail;
    if (api_version < VK_API_VERSION_1_3) goto fail;
    if (api_version > VK_API_VERSION_1_4)
        api_version = VK_API_VERSION_1_4;

    VkApplicationInfo info = {
        .sType = VK_STRUCTURE_TYPE_APPLICATION_INFO,
        .pNext = NULL,
        .pApplicationName = "sruv-app",
        .applicationVersion = VK_MAKE_VERSION(0, 0, 1),
        .pEngineName = "surv-engine",
        .engineVersion = 0,
        .apiVersion = api_version
    };

    VkInstanceCreateInfo instance_info = {
        .sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO,
        .pNext = NULL,
        .flags = 0,
        .enabledLayerCount = 0,
        .ppEnabledLayerNames = NULL,
        .pApplicationInfo = &info
    };

    instance_info.ppEnabledExtensionNames = SDL_Vulkan_GetInstanceExtensions(
        &instance_info.enabledExtensionCount
    );

    if (instance_info.ppEnabledExtensionNames == NULL) goto fail;

    VkInstance instance = VK_NULL_HANDLE;
    if (vkCreateInstance(&instance_info, NULL, &instance) != VK_SUCCESS) goto fail;
    window->instance = instance;

    VkSurfaceKHR surface = VK_NULL_HANDLE;
    if (!SDL_Vulkan_CreateSurface(window->source_win, instance, NULL, &surface)) goto fail;
    window->surface = surface;

    uint32_t physical_devices_count = 0;
    if (vkEnumeratePhysicalDevices(
        instance, &physical_devices_count, NULL
    ) != VK_SUCCESS || physical_devices_count == 0) goto fail;

    VkPhysicalDevice* physical_devices = malloc(
        physical_devices_count * sizeof(VkPhysicalDevice)
    );
    if (physical_devices == NULL) goto fail;
    if (vkEnumeratePhysicalDevices(
        instance, &physical_devices_count, physical_devices
    ) != VK_SUCCESS) {
        free(physical_devices);
        goto fail;
    }

    VkPhysicalDevice using_physical_device = VK_NULL_HANDLE;
    uint32_t graphic = NO_FAMILY;
    uint32_t present = NO_FAMILY;
    uint32_t i = 0;
    while (i < physical_devices_count) {
        uint32_t device_graphic, device_present;
        if (isDeviceSuitable(
            physical_devices[i], surface, &device_graphic, &device_present
        )) {
            VkPhysicalDeviceProperties properties;
            vkGetPhysicalDeviceProperties(physical_devices[i], &properties);
            bool discrete = properties.deviceType == VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU;

            if (discrete || using_physical_device == VK_NULL_HANDLE) {
                using_physical_device = physical_devices[i];
                graphic = device_graphic;
                present = device_present;
            }
            if (discrete) break;
        }
        i++;
    }
    free(physical_devices);
    if (using_physical_device == VK_NULL_HANDLE) goto fail;

    VkPhysicalDeviceVulkan13Features supported13 = {
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_3_FEATURES
    };
    VkPhysicalDeviceVulkan12Features supported12 = {
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_2_FEATURES,
        .pNext = &supported13
    };
    VkPhysicalDeviceFeatures2 supported = {
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2,
        .pNext = &supported12
    };
    vkGetPhysicalDeviceFeatures2(using_physical_device, &supported);

    VkPhysicalDeviceVulkan13Features features13 = {
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_3_FEATURES,
        .pNext = NULL,
        .dynamicRendering = VK_TRUE,
        .synchronization2 = VK_TRUE,
        .maintenance4 = supported13.maintenance4
    };
    VkPhysicalDeviceVulkan12Features features12 = {
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_2_FEATURES,
        .pNext = &features13,
        .timelineSemaphore = supported12.timelineSemaphore,
        .bufferDeviceAddress = supported12.bufferDeviceAddress,
        .descriptorIndexing = supported12.descriptorIndexing,
        .runtimeDescriptorArray = supported12.runtimeDescriptorArray,
        .descriptorBindingPartiallyBound = supported12.descriptorBindingPartiallyBound
    };

    float priority = 1.0f;
    VkDeviceQueueCreateInfo queues[2];
    uint32_t queue_count = 0;

    queues[queue_count++] = (VkDeviceQueueCreateInfo){
        .sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO,
        .pNext = NULL,
        .flags = 0,
        .queueFamilyIndex = graphic,
        .queueCount = 1,
        .pQueuePriorities = &priority
    };
    if (present != graphic) {
        queues[queue_count++] = (VkDeviceQueueCreateInfo){
            .sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO,
            .pNext = NULL,
            .flags = 0,
            .queueFamilyIndex = present,
            .queueCount = 1,
            .pQueuePriorities = &priority
        };
    }

    const char* extensions[] = { VK_KHR_SWAPCHAIN_EXTENSION_NAME };
    VkPhysicalDeviceFeatures2 features = {
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2,
        .pNext = &features12,
        .features = { .samplerAnisotropy = supported.features.samplerAnisotropy }
    };

    VkDeviceCreateInfo device_info = {
        .sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO,
        .pNext = &features,
        .flags = 0,
        .queueCreateInfoCount = queue_count,
        .pQueueCreateInfos = queues,
        .enabledLayerCount = 0,
        .ppEnabledLayerNames = NULL,
        .enabledExtensionCount = 1,
        .ppEnabledExtensionNames = extensions,
        .pEnabledFeatures = NULL
    };

    VkDevice device = VK_NULL_HANDLE;
    if (vkCreateDevice(
        using_physical_device, &device_info, NULL, &device
    ) != VK_SUCCESS) goto fail;
    window->device = device;

    VkQueue graphic_queue = VK_NULL_HANDLE;
    vkGetDeviceQueue(device, graphic, 0, &graphic_queue);
    VkQueue present_queue = VK_NULL_HANDLE;
    vkGetDeviceQueue(device, present, 0, &present_queue);

    int window_width, window_height;
    if (!SDL_GetWindowSizeInPixels(
        window->source_win, &window_width, &window_height
    )) goto fail;

    VkSurfaceCapabilitiesKHR surface_capabilities;
    if (vkGetPhysicalDeviceSurfaceCapabilitiesKHR(
        using_physical_device, surface, &surface_capabilities
    ) != VK_SUCCESS) goto fail;

    uint32_t format_count = 0;
    if (vkGetPhysicalDeviceSurfaceFormatsKHR(
        using_physical_device, surface, &format_count, NULL
    ) != VK_SUCCESS || format_count == 0) goto fail;

    VkSurfaceFormatKHR* formats = malloc(format_count * sizeof(VkSurfaceFormatKHR));
    if (formats == NULL) goto fail;
    if (vkGetPhysicalDeviceSurfaceFormatsKHR(
        using_physical_device, surface, &format_count, formats
    ) != VK_SUCCESS) {
        free(formats);
        goto fail;
    }

    VkSurfaceFormatKHR chosen = formats[0];
    i = 0;
    while (i < format_count) {
        if (formats[i].format == VK_FORMAT_B8G8R8A8_SRGB &&
            formats[i].colorSpace == VK_COLOR_SPACE_SRGB_NONLINEAR_KHR
        ) {
            chosen = formats[i];
            break;
        }
        i++;
    }
    free(formats);

    uint32_t mode_count = 0;
    if (vkGetPhysicalDeviceSurfacePresentModesKHR(
        using_physical_device, surface, &mode_count, NULL
    ) != VK_SUCCESS || mode_count == 0) goto fail;

    VkPresentModeKHR* modes = malloc(mode_count * sizeof(VkPresentModeKHR));
    if (modes == NULL) goto fail;
    if (vkGetPhysicalDeviceSurfacePresentModesKHR(
        using_physical_device, surface, &mode_count, modes
    ) != VK_SUCCESS) {
        free(modes);
        goto fail;
    }

    VkPresentModeKHR mode = VK_PRESENT_MODE_FIFO_KHR;
    i = 0;
    while (i < mode_count) {
        if (modes[i] == VK_PRESENT_MODE_MAILBOX_KHR) {
            mode = VK_PRESENT_MODE_MAILBOX_KHR;
            break;
        }
        i++;
    }
    free(modes);

    VkExtent2D extent = surface_capabilities.currentExtent;
    if (extent.width == UINT32_MAX) {
        extent.width = (uint32_t)window_width;
        extent.height = (uint32_t)window_height;

        if (extent.width < surface_capabilities.minImageExtent.width)
            extent.width = surface_capabilities.minImageExtent.width;

        if (extent.width > surface_capabilities.maxImageExtent.width)
            extent.width = surface_capabilities.maxImageExtent.width;

        if (extent.height < surface_capabilities.minImageExtent.height)
            extent.height = surface_capabilities.minImageExtent.height;

        if (extent.height > surface_capabilities.maxImageExtent.height)
            extent.height = surface_capabilities.maxImageExtent.height;
    }

    uint32_t images = surface_capabilities.minImageCount + 1;
    if (
        surface_capabilities.maxImageCount != 0 &&
        images > surface_capabilities.maxImageCount
    ) {
        images = surface_capabilities.maxImageCount;
    }

    VkImageUsageFlags usage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;
    if (surface_capabilities.supportedUsageFlags & VK_IMAGE_USAGE_TRANSFER_DST_BIT) {
        usage |= VK_IMAGE_USAGE_TRANSFER_DST_BIT;
    }

    VkCompositeAlphaFlagBitsKHR alpha = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR;
    if (!(surface_capabilities.supportedCompositeAlpha & alpha)) {
        VkCompositeAlphaFlagBitsKHR options[] = {
            VK_COMPOSITE_ALPHA_PRE_MULTIPLIED_BIT_KHR,
            VK_COMPOSITE_ALPHA_POST_MULTIPLIED_BIT_KHR,
            VK_COMPOSITE_ALPHA_INHERIT_BIT_KHR
        };
        i = 0;
        while (i < 3) {
            if (surface_capabilities.supportedCompositeAlpha & options[i]) {
                alpha = options[i];
                break;
            }
            i++;
        }
    }

    uint32_t families[2] = {graphic, present};
    int shared = graphic != present;

    VkSwapchainCreateInfoKHR swapchain_info = {
        .sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR,
        .pNext = NULL,
        .flags = 0,
        .surface = surface,
        .minImageCount = images,
        .imageFormat = chosen.format,
        .imageColorSpace = chosen.colorSpace,
        .imageExtent = extent,
        .imageArrayLayers = 1,
        .imageUsage = usage,
        .imageSharingMode = shared ? VK_SHARING_MODE_CONCURRENT : VK_SHARING_MODE_EXCLUSIVE,
        .queueFamilyIndexCount = shared ? 2 : 0,
        .pQueueFamilyIndices = shared ? families : NULL,
        .preTransform = surface_capabilities.currentTransform,
        .compositeAlpha = alpha,
        .presentMode = mode,
        .clipped = VK_TRUE,
        .oldSwapchain = VK_NULL_HANDLE
    };

    VkSwapchainKHR swapchain = VK_NULL_HANDLE;
    if (vkCreateSwapchainKHR(
        device, &swapchain_info, NULL, &swapchain
    ) != VK_SUCCESS) goto fail;
    window->swapchain = swapchain;

    VkCommandPoolCreateInfo cmd_pool_info = {
        .sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO,
        .pNext = NULL,
        .flags = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT,
        .queueFamilyIndex = graphic
    };

    VkCommandPool pool = VK_NULL_HANDLE;
    if (vkCreateCommandPool(
        device, &cmd_pool_info, NULL, &pool
    ) != VK_SUCCESS) goto fail;
    window->cmd_pool = pool;

    VkCommandBufferAllocateInfo cmd_buffers_alloca_info = {
        .sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO,
        .pNext = NULL,
        .commandPool = pool,
        .level = VK_COMMAND_BUFFER_LEVEL_PRIMARY,
        .commandBufferCount = (uint32_t)CMD_BUFFERS
    };

    window->cmd_buffers = calloc(CMD_BUFFERS, sizeof(VkCommandBuffer));
    if (window->cmd_buffers == NULL) goto fail;
    if (vkAllocateCommandBuffers(
        device, &cmd_buffers_alloca_info, window->cmd_buffers
    ) != VK_SUCCESS) goto fail;

    uint32_t images_count = 0;
    if (vkGetSwapchainImagesKHR(
        device, swapchain, &images_count, NULL
    ) != VK_SUCCESS || images_count == 0) goto fail;

    window->image_count      = images_count;
    window->swapchain_images = calloc(images_count, sizeof(VkImage));
    window->image_views      = calloc(images_count, sizeof(VkImageView));
    window->render_done      = calloc(images_count, sizeof(VkSemaphore));
    window->image_ready      = calloc(CMD_BUFFERS, sizeof(VkSemaphore));
    window->in_flight        = calloc(CMD_BUFFERS, sizeof(VkFence));
    if (
        window->swapchain_images == NULL ||
        window->image_views == NULL ||
        window->render_done == NULL ||
        window->image_ready == NULL ||
        window->in_flight == NULL
    ) goto fail;

    if (vkGetSwapchainImagesKHR(
        device, swapchain, &images_count, window->swapchain_images
    ) != VK_SUCCESS) goto fail;

    i = 0;
    while (i < images_count) {
        VkImageViewCreateInfo image_view_info = {
            .sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO,
            .pNext = NULL,
            .flags = 0,
            .image = window->swapchain_images[i],
            .viewType = VK_IMAGE_VIEW_TYPE_2D,
            .format = chosen.format,
            .components = {
                VK_COMPONENT_SWIZZLE_IDENTITY,
                VK_COMPONENT_SWIZZLE_IDENTITY,
                VK_COMPONENT_SWIZZLE_IDENTITY,
                VK_COMPONENT_SWIZZLE_IDENTITY
            },
            .subresourceRange = {
                .aspectMask = VK_IMAGE_ASPECT_COLOR_BIT,
                .baseMipLevel = 0,
                .levelCount = 1,
                .baseArrayLayer = 0,
                .layerCount = 1
            }
        };
        VkImageView view = VK_NULL_HANDLE;
        if (vkCreateImageView(
            device, &image_view_info, NULL, &view
        ) != VK_SUCCESS) goto fail;
        window->image_views[i] = view;
        i++;
    }

    VkSemaphoreCreateInfo semaphore_info = {
        .sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO,
        .pNext = NULL,
        .flags = 0
    };

    i = 0;
    while (i < CMD_BUFFERS) {
        VkSemaphore semaphore = VK_NULL_HANDLE;
        if (vkCreateSemaphore(
            device, &semaphore_info, NULL, &semaphore
        ) != VK_SUCCESS) goto fail;
        window->image_ready[i] = semaphore;
        i++;
    }
    i = 0;
    while (i < images_count) {
        VkSemaphore semaphore = VK_NULL_HANDLE;
        if (vkCreateSemaphore(
            device, &semaphore_info, NULL, &semaphore
        ) != VK_SUCCESS) goto fail;
        window->render_done[i] = semaphore;
        i++;
    }

    VkFenceCreateInfo fence_info = {
        .sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO,
        .pNext = NULL,
        .flags = VK_FENCE_CREATE_SIGNALED_BIT
    };
    i = 0;
    while (i < CMD_BUFFERS) {
        VkFence fence = VK_NULL_HANDLE;
        if (vkCreateFence(
            device, &fence_info, NULL, &fence
        ) != VK_SUCCESS) goto fail;
        window->in_flight[i] = fence;
        i++;
    }

    window->physical_device = using_physical_device;
    window->graphic_family  = graphic;
    window->present_family  = present;
    window->graphic_queue   = graphic_queue;
    window->present_queue   = present_queue;
    window->format          = chosen.format;
    window->extent_width    = extent.width;
    window->extent_height   = extent.height;
    window->frame           = 0;
    return OK;

fail:
    detachVulkan(window);
    return FAIL;
}

void detachVulkan(Window* window) {
    VkDevice device = window->device;
    uint32_t i;

    if (device != VK_NULL_HANDLE) {
        vkDeviceWaitIdle(device);

        i = 0;
        while (i < CMD_BUFFERS) {
            if (window->in_flight) vkDestroyFence(device, window->in_flight[i], NULL);
            if (window->image_ready) vkDestroySemaphore(device, window->image_ready[i], NULL);
            i++;
        }
        i = 0;
        while (i < window->image_count) {
            if (window->render_done) vkDestroySemaphore(device, window->render_done[i], NULL);
            if (window->image_views) vkDestroyImageView(device, window->image_views[i], NULL);
            i++;
        }

        vkDestroyCommandPool(device, window->cmd_pool, NULL);
        vkDestroySwapchainKHR(device, window->swapchain, NULL);
        vkDestroyDevice(device, NULL);
    }

    free(window->in_flight);
    free(window->image_ready);
    free(window->render_done);
    free(window->image_views);
    free(window->swapchain_images);
    free(window->cmd_buffers);

    if (window->instance != VK_NULL_HANDLE) {
        if (window->surface != VK_NULL_HANDLE)
            SDL_Vulkan_DestroySurface(window->instance, window->surface, NULL);
        vkDestroyInstance(window->instance, NULL);
    }

    SDL_Window* source_win = window->source_win;
    memset(window, 0, sizeof *window);
    window->source_win = source_win;
}