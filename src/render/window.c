#include "surv/render/common.h"
#include "render.h"

#include "surv/common.h"
#include "surv/render/input.h"
#include "surv/render/window.h"

#include "SDL3/SDL.h"
#include "SDL3/SDL_vulkan.h"
#include "vulkan/vulkan.h"

#include <stdbool.h>
#include <string.h>
#include <stdlib.h>

#define WINDOW_PAYLOAD_MAX 128

/* WINDOW PAYLOAD */
/*
    RENDER_OBJECT_COUNT = (ushort) 0
*/

Window* survSpawnWindow(const char* name, unsigned int width, unsigned int height, unsigned int x, unsigned int y) {
    Window* w = calloc(1, sizeof *w);
    if (w == NULL) return NULL;

    w->source_win = SDL_CreateWindow(
        name,
        width,
        height,
        (SDL_WINDOW_VULKAN)
    );
    if (w->source_win == NULL) {
        free(w);
        return NULL;
    }
    SDL_SetWindowPosition(w->source_win, x, y);

    if (initVulkan(w) != OK) {
        SDL_DestroyWindow(w->source_win);
        free(w);
        return NULL;
    }

    return w;
}

int survDestroyWindow(Window* window) {
    if (window == NULL) return FAIL;

    destroyVulkan(window);
    SDL_DestroyWindow(window->source_win);
    free(window);
    return OK;
}