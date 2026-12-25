#include "surv/core.h"
#include "surv/common.h"
#include "freeecs/common.h"

extern Scene Game;

extern "C" int preinit ( void ) {
	ecsInit ( );

	survLoadScene ( &Game );

	return OK;
}

extern "C" void postterminate ( void ) {
	ecsShutdown ( );
}