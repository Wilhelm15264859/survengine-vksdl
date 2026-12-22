#include "surv/core.h"
#include "surv/common.h"
#include "freeecs/common.h"

extern Scene MainMenu;

int preinit ( void ) {
	ecsInit();

	return OK;
}

void postterminate ( void ) {
	ecsShutdown();
}