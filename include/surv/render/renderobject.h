#ifndef SURV_RENDER_OBJECT_H
#define SURV_RENDER_OBJECT_H

#define RENDER_OBJECT_MAX 32768

#include <stddef.h>
#include "surv/render/window.h"
#include "surv/common.h"

typedef struct Color Color;
typedef struct Position Position;
typedef struct Vertex Vertex;
#ifdef __cplusplus
extern "C" {
#endif

Vertex* survAddVertices(Window* window, usize count);
int initRender(Window* window);
int reallocRender(Window* window);
unsigned int survGetVertexCount(Window* window);

#ifdef __cplusplus
}
#endif
#endif /* SURV_RENDER_OBJECT_H */
