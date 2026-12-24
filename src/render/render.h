#ifndef RENDER_H
#define RENDER_H

#ifndef CMD_BUFFERS
#   define CMD_BUFFERS 2
#endif

#include "surv/render/common.h"
#include "surv/render/input.h"
#include "surv/render/window.h"

#include "window.h"

#ifdef __cplusplus
extern "C" {
#endif

int attachVulkan ( Window* window );
void detachVulkan ( Window* window );

int start ( Window* window );
int draw ( Window* window );

#ifdef __cplusplus
}
#endif

#endif /* RENDER_H */
