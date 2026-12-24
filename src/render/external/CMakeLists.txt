enable_language(CXX)

add_library(vma_connector vma.cpp)

set_target_properties(vma_connector PROPERTIES
    CXX_STANDARD 17
    CXX_STANDARD_REQUIRED ON
    CXX_EXTENSIONS OFF
)

target_link_libraries(vma_connector PRIVATE Vulkan::Vulkan VulkanMemoryAllocator)
