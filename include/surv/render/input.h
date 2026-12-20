#ifndef SURV_INPUT_H
#define SURV_INPUT_H


#include "surv/render/common.h"

enum SurvKey {
    SURV_KEY_SPECIAL = 256,
    SURV_KEY_UP = SURV_KEY_SPECIAL,
    SURV_KEY_DOWN,
    SURV_KEY_LEFT,
    SURV_KEY_RIGHT,
    SURV_KEY_ESCAPE,
    SURV_KEY_ENTER,
    SURV_KEY_EXIT,
};

enum SurvAction {
    SURV_ACTION_UNKNOWN = -1,
    SURV_ACTION_PRESS,
    SURV_ACTION_RELEASE,
    SURV_ACTION_REPEAT,
};
enum SurvButton {
    SURV_BUTTON_UNKNOWN = -1,
    SURV_BUTTON_LEFT,
    SURV_BUTTON_MIDDLE,
    SURV_BUTTON_RIGHT,
};

enum InputEventType {
    INPUT_EVENT_KEY,
    INPUT_EVENT_MOUSE_BUTTON,
    INPUT_EVENT_MOUSE_MOTION,
    INPUT_EVENT_TYPE_MAX,
};
typedef struct {
    window_t target;
    /* Literally key event */
    int key;
    enum SurvAction action;
} InputEventKey;

typedef struct {
    window_t target;
    enum SurvButton button;
    enum SurvAction action;
} InputEventMouseButton;

typedef struct {
    window_t target;
    double dx, dy;
} InputEventMouseMotion;

typedef union {
    struct {
        window_t target;
    };
    InputEventKey key;
    InputEventMouseButton mbutton;
    InputEventMouseMotion mmotion;
} InputEvent;

typedef void ( *keyhandlerfn )( const InputEventKey* event );
typedef void ( *mousebuttonhandlerfn )( const InputEventMouseButton* event );
typedef void ( *mousemotionhandlerfn )( const InputEventMouseMotion* event );

#endif /* SURV_INPUT_H */