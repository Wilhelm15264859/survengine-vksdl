#include <stdio.h>
#include <stdlib.h>
#include <string.h>


#include <SDL3/SDL.h>

#include "surv/core.h"
#include "surv/common.h"
#include "surv/render/window.h"

#include "render/render.h"
#include "render/input.h"

#define MAX_DELTA_TIME 0.1


static struct {
    int status;
    int playing;
    char title[64];
    Payload payload;
    sceneTerminate sterm;
    sceneRender srender;
    sceneUpdate supdate;
    const Scene* nextScene;
} state = {
    0, 1, "Surv engine", { .ptr = NULL },
    NULL, NULL, NULL, NULL,
};

extern int preinit ( void );
extern void postterminate ( void );
extern void postterminate ( void );

void survLoadScene ( const Scene* scene ) {
    state.nextScene = scene;
}
void survSetExitCode ( int code ) {
    state.status = code;
}
void survStopPlay ( void ) {
    state.playing = 0;
}

void survSetTitle ( const char _title[64] ) {
    memcpy(state.title, _title, MIN(strlen(_title), 64));
}
static void pollEvents ( void ) {
    SDL_Event event;
    union InputEvents e;
    handler h;
    enum InputEventType type;
    while ( SDL_PollEvent ( &event ) ) {
        switch (event.type)
        {
        case SDL_EVENT_MOUSE_MOTION:
            e.mm.xrel = event.motion.xrel;
            e.mm.yrel = event.motion.yrel;
            if ((h = getEventHandler(type = INPUT_EVENT_MOUSE_MOTION)) != NULL) h ((InputEvent) {.type = type, .event = e});
        case SDL_EVENT_MOUSE_BUTTON_DOWN:
        case SDL_EVENT_MOUSE_BUTTON_UP:
            e.mb.action = event.type - SDL_EVENT_MOUSE_BUTTON_DOWN + SURV_ACTION_PRESS;
            e.mb.button = event.button.button;
            e.mb.x = event.button.x;
            e.mb.y = event.button.y;
            if ((h = getEventHandler(type = INPUT_EVENT_MOUSE_BUTTON)) != NULL) h ((InputEvent) {.type = type, .event = e});
            break;
        case SDL_EVENT_KEY_DOWN:
        case SDL_EVENT_KEY_UP:
            e.k.action = event.type - SDL_EVENT_KEY_DOWN + SURV_ACTION_PRESS;
            if (event.key.key > 0xFF) break;
            e.k.key = event.key.key;
            e.k.mod = event.key.mod;
            e.k.scancode = event.key.scancode;
            if ((h = getEventHandler(type = INPUT_EVENT_KEY)) != NULL) h ((InputEvent) {.type = type, .event = e});
            break;
        case SDL_EVENT_QUIT:
        case SDL_EVENT_WINDOW_CLOSE_REQUESTED:
            survStopPlay();
            break;
        
        default:
            break;
        }
    }
}
static void applyScene ( void ) {
    state.payload.ptr = state.nextScene->payload;
    state.srender = state.nextScene->render;
    state.supdate = state.nextScene->update;
    state.sterm = state.nextScene->terminate;

    if ( state.nextScene->init ) state.nextScene->init ( &state.payload );
}

int main ( int argc, const char* argv[] ) {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        fprintf( stderr, "Failed to init SDL\n");
        return -1;
    }
    state.status = preinit ( );
    if ( survSpawnWindow ( &state.payload.rootwin, state.title, DEFAULT_WIDTH, DEFAULT_HEIGHT, 0, 0 ) != OK ) {
		return FAIL;
	}
    if (state.status != 0) {
        state.playing = 0;
    }

    u64 last_time = SDL_GetPerformanceCounter ( );
    const double perf_freq = (double)SDL_GetPerformanceFrequency ( );

    while ( state.playing == 1 ) {
        u64 current_time = SDL_GetPerformanceCounter ( );
        double delta = (double)( current_time - last_time ) / perf_freq;
        last_time = current_time;

        if (delta > MAX_DELTA_TIME) delta = MAX_DELTA_TIME;
        state.payload.delta = delta;

        if ( state.nextScene ) {
            if ( state.sterm ) state.sterm ( &state.payload );
            applyScene ( );
            state.nextScene = NULL;
        }
        
        if ( state.supdate ) state.supdate ( &state.payload );
        
        // survWindowClear( state.payload.rootwin );
        if ( state.srender ) state.srender ( &state.payload );
        if (draw(state.payload.rootwin) == FAIL) {
            survSetExitCode ( -1 );
            survStopPlay ( );
        }
        pollEvents ( );
    }
    
    if ( state.sterm ) state.sterm ( &state.payload );
    postterminate();
    survDestroyWindow( state.payload.rootwin );
    return state.status;
}