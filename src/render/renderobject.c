#include "surv/render/renderobject.h"
#include "surv/common.h"
#include "glad/gl.h"
#include "render.h"
#include "surv/render/common.h"
#include "surv/render/window.h"
#include <GL/glext.h>
#include <stddef.h>

static GLuint vbos[RENDER_OBJECT_MAX * WINDOW_MAX];
static GLuint vaos[RENDER_OBJECT_MAX * WINDOW_MAX];


int renderObjectsInit ( window_t window ) {
    if ( window > WINDOW_MAX ) return FAIL;
    GladGLContext* gl = NULL;
    if (windowGetContext ( &gl, window ) == FAIL) return FAIL;
    
    gl->GenVertexArrays ( RENDER_OBJECT_MAX, vaos + RENDER_OBJECT_MAX * window);
    gl->GenBuffers ( RENDER_OBJECT_MAX, vaos + RENDER_OBJECT_MAX * window);

    char* pl = NULL;
    windowGetPayload ( window, &pl );
    ((unsigned short*) pl)[0] = 0; /* RENDER_OBJECT_COUNT = 0 */
    return OK;
}
int renderObjectsTerminate ( window_t window ) {
    if ( window > WINDOW_MAX ) return FAIL;
    GladGLContext* gl = NULL;
    if (windowGetContext ( &gl, window ) == FAIL) return FAIL;
    gl->DeleteBuffers ( RENDER_OBJECT_MAX, vbos + RENDER_OBJECT_MAX * window );
    gl->DeleteVertexArrays ( RENDER_OBJECT_MAX, vaos + RENDER_OBJECT_MAX * window );
    return OK;
}

int spawnRenderObject ( renderobject_t* robject, window_t window ) {
    if (!robject) return FAIL;
    GladGLContext* gl = NULL;
    if (windowGetContext ( &gl, window ) == FAIL) return FAIL;
    
    char* pl = NULL;
    windowGetPayload ( window, &pl );
    unsigned short count = ((unsigned short*) pl)[0];
    GLuint  vbo = vbos[count],
            vao = vaos[count];

    robject->object = count;
    robject->window = window;
    ((unsigned short*) pl)[0] = count + 1;
    return OK;
}
void dropRenderObject ( renderobject_t robject ) {

}