#include "surv/core.h"
#include "render/render.h"
#include "surv/common.h"
#include "surv/render/window.h"
#include <stdio.h>
#include <stdlib.h>


static struct {
    int status;
    int playing;
    Payload payload;
    sceneTerminate sterm;
    sceneRender srender;
    sceneUpdate supdate;
    const Scene* nextScene;
} state = {
    0, 1, { .ptr = NULL },
    NULL, NULL, NULL, NULL,
};

extern int preinit ( void );


void survLoadScene ( const Scene* scene ) {
    state.nextScene = scene;
}
void survSetExitCode ( int code ) {
    state.status = code;
}
void survStopPlay ( void ) {
    state.playing = 0;
}

static void applyScene ( void ) {
    state.payload.ptr = state.nextScene->payload;
    state.srender = state.nextScene->render;
    state.supdate = state.nextScene->update;
    state.sterm = state.nextScene->terminate;

    if ( state.nextScene->init ) state.nextScene->init ( &state.payload );
}

int main ( int argc, const char* argv[argc] ) {
    if ( renderInit ( ) != OK ) {
        printf ( "Failed to init render\n");
        return -1;
    }
    state.status = preinit ( );

    while ( state.playing == 1 ) {
        if ( state.nextScene ) {
            if ( state.sterm ) state.sterm ( &state.payload );
            applyScene ( );
            state.nextScene = NULL;
        }
        
        if ( state.supdate ) state.supdate ( &state.payload );
        
        if ( state.srender ) state.srender ( &state.payload );
        renderPollEvents ( );
    }
    if ( state.sterm ) state.sterm ( &state.payload );
    renderTerminate ( );
    return state.status;
}