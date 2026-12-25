#ifndef SURV_CORE_H
#define SURV_CORE_H

#include "surv/common.h"
#include "surv/render/window.h"

typedef struct {
    double delta;
    Window* rootwin;
    void* ptr;
} Payload;

typedef void (*sceneInit)( Payload* );
typedef void (*sceneTerminate)( Payload* );
typedef void (*sceneUpdate)( Payload* );
typedef void (*sceneRender)( Payload* );

typedef struct {
    void* payload;
    sceneInit init;
    sceneTerminate terminate;
    sceneUpdate update;
    sceneRender render;
} Scene;

/* Functions */

#ifdef __cplusplus
extern "C" {
#endif

void survSetApplicationName(const char* name);
const char* survGetApplicationName(void);

void survSetApplicationVersion(unsigned int major, unsigned int minor, unsigned int patch);
unsigned int survGetApplicationVersion(void);

void survLoadScene ( const Scene* );
void survSetExitCode ( int code );
void survStopPlay ( void );
void survSetTitle ( const char _title[64] );

#ifdef __cplusplus
}
#endif
#endif /* SURV_CORE_H */ 