cmake_minimum_required(VERSION 3.10)


set(SURV_DEBUG OFF CACHE BOOL "Enable or disable debug build")

#
# DEPENDENCIES
#

add_subdirectory(deps/glad)

project(surv LANGUAGES C VERSION 0.1.0)

find_package(glfw3)

add_library(surv_headers INTERFACE)
target_include_directories(surv_headers INTERFACE $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>)

add_library(render src/render/window.c
    src/render/render.c
    src/render/renderobject.c
    src/render/shader.c
)
if ( SURV_DEBUG )
    target_compile_definitions(render PRIVATE SHADER_DEBUG)
endif()

target_compile_definitions(render PRIVATE ENGINE GLFW_INCLUDE_NONE RENDER)

target_link_libraries(render PRIVATE surv_headers glfw gl)

add_library(core src/core.c)
target_compile_definitions(core PRIVATE ENGINE)
target_link_libraries(core PUBLIC surv_headers render)

add_library(${PROJECT_NAME} ALIAS core)
