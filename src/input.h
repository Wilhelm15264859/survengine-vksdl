#ifndef INPUT_H
#define INPUT_H

#include "surv/input.h"
typedef void (*handler)(InputEvent);

handler getEventHandler(enum InputEventType);

#endif /* INPUT_H */