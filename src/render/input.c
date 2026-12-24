#include "surv/common.h"
#include "surv/render/input.h"

#include "input.h"

static const EventHandler*	handlers = NULL;
static size_t 			handler_count = 0;


int survUploadHandlers ( const EventHandler* array, usize count ) {
	if (!array) return FAIL;
	handlers = array;
	handler_count = count;
	return OK;
}

/* INTERNAL */

handler getEventHandler(enum InputEventType type) {
	if (handlers == NULL || handler_count == 0 || type > handler_count) return NULL;
	return handlers[type].fn;
}