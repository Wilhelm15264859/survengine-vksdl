#ifndef INPUT_H
#define INPUT_H

#include "surv/render/input.h"
typedef void (*handler)(InputEvent);

handler getEventHandler(enum InputEventType);

#endif /* INPUT_H */