#ifndef SURV_INPUT_H
#define SURV_INPUT_H

#include "surv/common.h"

#ifdef __cplusplus
extern "C" {
#endif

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
enum SurvKeyModifier {
    SURV_KEYMOD_NONE = 1 << 0,
    SURV_KEYMOD_LSHIFT = 1 << 1,
    SURV_KEYMOD_RSHIFT = 1 << 2,
    SURV_KEYMOD_LEVEL5 = 1 << 3,
    SURV_KEYMOD_LCTRL = 1 << 4,
    SURV_KEYMOD_RCTRL = 1 << 5,
    SURV_KEYMOD_LALT = 1 << 6,
    SURV_KEYMOD_RALT = 1 << 7,
    SURV_KEYMOD_LGUI = 1 << 8,
    SURV_KEYMOD_RGUI = 1 << 9,
    SURV_KEYMOD_NUM = 1 << 10,
    SURV_KEYMOD_CAPS = 1 << 11,
    SURV_KEYMOD_MODE = 1 << 12,
    SURV_KEYMOD_SCROLL = 1 << 13,
    SURV_KEYMOD_CTRL = (SURV_KEYMOD_LCTRL | SURV_KEYMOD_RCTRL),
    SURV_KEYMOD_SHIFT = (SURV_KEYMOD_LSHIFT | SURV_KEYMOD_RSHIFT),
    SURV_KEYMOD_ALT = (SURV_KEYMOD_LALT | SURV_KEYMOD_RALT),
    SURV_KEYMOD_GUI = (SURV_KEYMOD_LGUI | SURV_KEYMOD_RGUI),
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
    float xrel, yrel;
} InputEventMouseMotion;

typedef struct {
    enum SurvButton button;
    enum SurvAction action;
    float x, y;
} InputEventMouseButton;
typedef struct {
    int key;
    int scancode;
    enum SurvAction action;
    enum SurvKeyModifier mod;
} InputEventKey;

union InputEvents {
    InputEventKey k;
    InputEventMouseButton mb;
    InputEventMouseMotion mm;
};
typedef struct {
    enum InputEventType type;
    union InputEvents event;
} InputEvent;

typedef struct {
	void (*fn)(InputEvent event);
} EventHandler;


int survUploadHandlers ( const EventHandler* array, usize count );
/* 
typedef void ( *keyhandlerfn )( const InputEventKey* event );
typedef void ( *mousebuttonhandlerfn )( const InputEventMouseButton* event );
typedef void ( *mousemotionhandlerfn )( const InputEventMouseMotion* event );
*/

#ifdef __cplusplus
}
#endif

#endif /* SURV_INPUT_H */