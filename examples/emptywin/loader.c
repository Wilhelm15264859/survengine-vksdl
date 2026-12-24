#include <stdio.h>

#include "surv/core.h"
#include "surv/common.h"
#include "surv/render/input.h"

static void keyhandler(InputEvent event);
static void mousebtnhandler(InputEvent event);

static const EventHandler handlers[] = {
	[INPUT_EVENT_KEY] = {.fn = keyhandler},
	[INPUT_EVENT_MOUSE_BUTTON] = {.fn = mousebtnhandler}
};

void keyhandler(InputEvent event) {
	InputEventKey keye = event.event.k;
	if (keye.action == SURV_ACTION_PRESS) {
		printf("KEY: %c!\n", keye.key );
	}
}

void mousebtnhandler(InputEvent event) {
	InputEventMouseButton me = event.event.mb;
	if (me.action == SURV_ACTION_PRESS) {
		printf("MOUSE: %d!\n", me.button );
		printf("\tAT: (%f,%f)!\n", me.x, me.y );
	}
}

int preinit ( void ) {
	survUploadHandlers(handlers, 2u);
	return OK;
}

void postterminate ( void ) {

}