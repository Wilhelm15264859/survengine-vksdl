#include "surv/render/shader.h"
#include <GLFW/glfw3.h>
#include <stdio.h>
#include <stdlib.h>
#include "glad/gl.h"
#include "render.h"
#include "surv/common.h"
#include "surv/render/common.h"
#include "surv/render/window.h"


static shader_t shaders[SHADER_MAX];
static shader_t shader_last;
static char* readfile ( const char* path, int* length ) {
    if ( !length ) goto no_file;
    FILE* f = fopen ( path, "rb" );
    char* buffer = NULL;
    
    if (!f) goto no_file;
    
    fseek(f, 0, SEEK_END);
    *length = ftell(f);
    fseek(f, 0, SEEK_SET);
    
    buffer = calloc ( *length, sizeof(char) );
    
    if (!buffer) goto no_buffer;
    fread(buffer, *length, sizeof(char), f);
    
/* When */ no_buffer:
    fclose(f);

/* When */ no_file:
    return buffer;
}

/*!
    \brief read some shader code from `path`
    \param[in]    path    path to file
    \param[in]    type    type of shader
    \retval `-1` when errors shader idx when `OK`
*/
shader_t readShader( window_t window, const char* path, enum ShaderType type ) {
    if (shader_last >= SHADER_MAX || window > WINDOW_MAX) return -1;
    int flen = 0;
    char* file = readfile( path, &flen );
    if (!file) return -1;
    GladGLContext* gl;
    windowGetContext(&gl, window);
    int stype;
    switch (type) {
    case SHADER_TYPE_VERTEX:
        stype = GL_VERTEX_SHADER;
        break;
    case SHADER_TYPE_FRAGMENT:
        stype = GL_FRAGMENT_SHADER;
        break;
    default: return -1;
    }
    shaders[shader_last] = gl->CreateShader(stype);

    gl->ShaderSource ( shaders[shader_last], 1, (const GLchar* const*) &file, &flen );
    gl->CompileShader ( shaders[shader_last] );
    int status = GL_TRUE;
    gl->GetShaderiv( shaders[shader_last], GL_COMPILE_STATUS, &status );
    if (status == GL_TRUE) return shader_last++;
#ifdef SHADER_DEBUG
    gl->GetShaderiv( shaders[shader_last], GL_INFO_LOG_LENGTH, &status );
    char* buffer = calloc ( status, sizeof (char) );
    gl->GetShaderInfoLog ( shaders[shader_last], status, &status, buffer );
    fprintf ( stderr, "%*s\n", status, buffer);
#endif
    gl->DeleteShader(shaders[shader_last]);
    shaders[shader_last] = 0;
    return -1;
}

void destroyShader ( window_t window, shader_t shader ) {
    if ( shader > shader_last || window > WINDOW_MAX) return;
    GladGLContext* gl;
    if (windowGetContext(&gl, window) == FAIL) return;
    gl->DeleteShader(shaders[shader_last]);
}