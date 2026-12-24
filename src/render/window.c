/* STD */
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>

/* EXTERNAL */
#include "SDL3/SDL.h"
#include "SDL3/SDL_vulkan.h"
#include "vulkan/vulkan.h"

/* PUBLIC */
#include "surv/render/common.h"
#include "surv/common.h"
#include "surv/render/input.h"
#include "surv/render/window.h"

/* INTERNAL */
#include "window.h"
#include "render.h"




#define WINDOW_PAYLOAD_MAX 128

/* WINDOW PAYLOAD */
/*
    RENDER_OBJECT_COUNT = (ushort) 0
*/

/*!
    \brief Spawns window
    \param[out] pwindow Pointer to pointer for Window
    \param[in] name     Window's name
    \param[in] width    Window's width
    \param[in] height   Window's height
    \param[in] x        Window's position at x axis
    \param[in] y        Window's position at y axis
    \retval 0 (`OK`) when success
    \retval -1 (`FAIL`) when failed
*/
int survSpawnWindow(Window** pwindow, const char* name, unsigned int width, unsigned int height, unsigned int x, unsigned int y) {
    if (pwindow == NULL) return FAIL;
    Window* window = calloc(1, sizeof(struct Window));
    if (window == NULL) return FAIL;

    window->source_win = SDL_CreateWindow(
        name,
        width,
        height,
        (SDL_WINDOW_VULKAN)
    );
    if (window->source_win == NULL) {
        free(window);
        return FAIL;
    }
    SDL_SetWindowPosition(window->source_win, x, y);

    if (attachVulkan(window) != OK) {
        SDL_DestroyWindow(window->source_win);
        free(window);
        return FAIL;
    }
    *pwindow = window;
    return OK;
}

/*!
    \brief Destroys window
    \param[out] pwindow Pointer to pointer for Window
    \retval 0 (`OK`) when successful
    \retval -1 (`FAIL`) when no window provided
*/
int survDestroyWindow(Window* window) {
    if (window == NULL) return FAIL;

    detachVulkan(window);
    SDL_DestroyWindow(window->source_win);
    free(window);
    return OK;
}
