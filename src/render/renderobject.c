#include <stdlib.h>

#include "util.h"
#include "render.h"
#include "renderobject.h"

#include "surv/common.h"
#include "surv/render/common.h"
#include "surv/render/window.h"
#include "surv/render/renderobject.h"

Vertex* survAddVertices(Window* window, usize count) {
    while (window->vertex_count + count > window->vertices_capacity) {
        if (reallocRender(window) != OK) return NULL;
    }

    usize end = window->vertex_count;
    window->vertex_count += count;
    for (usize i = 0; i < CMD_BUFFERS; i++)
        window->vertices_dirty[i] = true;

    return &window->vertices[end];
}

int initRender(Window* window) {
    window->vertices = malloc(VERTICES_SIZE * sizeof(Vertex));
    if (!window->vertices)
        return FAIL;

    window->vertex_count      = 0;
    window->vertices_capacity = VERTICES_SIZE;

    return OK;
}
int reallocRender(Window* window) {
    usize capacity = window->vertices_capacity + VERTICES_SIZE;
    Vertex* new_vertices = realloc(
        window->vertices,
        capacity * sizeof(Vertex)
    );
    if (!new_vertices)
        return FAIL;

    window->vertices = new_vertices;
    window->vertices_capacity = capacity;

    return OK;
}

/*!
    \brief Get vertex count of render object
    \param[in]  robject render object index
    \returns vertex count
*/
unsigned int survGetVertexCount(Window* window) {
    return window->vertex_count;
}