#include "render.h"
#include "GLFW/glfw3.h"
#include "surv/common.h"
#include "surv/render/input.h"
#include "surv/render/window.h"
#include "glad/gl.h"


static enum SurvAction getAction ( int action ) {
    switch (action) {
    case GLFW_PRESS:
        return SURV_ACTION_PRESS;
    case GLFW_RELEASE:
        return SURV_ACTION_RELEASE;
    case GLFW_REPEAT:
        return SURV_ACTION_REPEAT;
    }
    return SURV_ACTION_UNKNOWN;
}
static int getKey ( int key ) {
    switch (key) {
    case GLFW_KEY_UP:
        return SURV_KEY_UP;
    case GLFW_KEY_DOWN:
        return SURV_KEY_DOWN;
    case GLFW_KEY_LEFT:
        return SURV_KEY_LEFT;
    case GLFW_KEY_RIGHT:
        return SURV_KEY_RIGHT;
    case GLFW_KEY_ESCAPE:
        return SURV_KEY_ESCAPE;
    default:
        if (key <= 127)
            return key;
    }
    return -1;
}
static int getMouse ( int button ) {
    switch (button) {
    case GLFW_MOUSE_BUTTON_LEFT:
        return SURV_BUTTON_LEFT;
    case GLFW_MOUSE_BUTTON_MIDDLE:
        return SURV_BUTTON_MIDDLE;
    case GLFW_MOUSE_BUTTON_RIGHT:
        return SURV_BUTTON_RIGHT;
    }
    return SURV_BUTTON_UNKNOWN;
}

void renderKeyCallback ( GLFWwindow* window, int key, int scancode, int action, int mods) {
    enum SurvAction act = getAction(action);
    int k = getKey(key);
    window_t win;
    
    if ( windowGetIndex ( &win, window ) != OK ) return;

    const InputEventKey event = {
        .target = win,
        .key = k,
        .action = act
    };
    keyhandlerfn handler = windowGethandler ( win, INPUT_EVENT_KEY );
    if ( handler ) handler ( &event );
}

void renderMouseCallback ( GLFWwindow* window, int button, int action, int mods ) {
    enum SurvAction act = getAction ( action );
    int m = getMouse ( button );
    window_t win;
    
    if ( windowGetIndex ( &win, window ) != OK ) return;

    const InputEventMouseButton event = {
        .target = win,
        .button = m,
        .action = act
    };
    mousebuttonhandlerfn handler = windowGethandler ( win, INPUT_EVENT_MOUSE_BUTTON );
    if ( handler ) handler ( &event );

}

int renderInit ( void ) {
    if ( glfwInit ( ) != GLFW_TRUE ) return FAIL;
    return OK;
}
void renderTerminate ( void ) {
    glfwTerminate();
}

void renderPollEvents ( void ) { 
    glfwPollEvents ( );
}