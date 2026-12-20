#ifndef SURV_RENDER_OBJECT_H
#define SURV_RENDER_OBJECT_H

#define RENDER_OBJECT_MAX 32768

#include "surv/render/common.h"

typedef struct {
    window_t window;
    unsigned int object;
} renderobject_t;

int spawnRenderObject ( renderobject_t*, window_t );
void dropRenderObject ( renderobject_t );

#endif /* SURV_RENDER_OBJECT_H */
