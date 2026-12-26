enable_language(CXX)


include(FetchContent)
FetchContent_Declare(
    VulkanMemoryAllocator
    GIT_REPOSITORY https://github.com/GPUOpen-LibrariesAndSDKs/VulkanMemoryAllocator
    GIT_TAG        v3.5.0
    GIT_SHALLOW    TRUE
)
FetchContent_MakeAvailable(VulkanMemoryAllocator)

add_library(survvma STATIC vma.cpp)
target_link_libraries(survvma PUBLIC GPUOpen::VulkanMemoryAllocator)
target_link_libraries(survvma PRIVATE survheaders stdc++)
