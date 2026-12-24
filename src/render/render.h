#ifndef RENDER_H
#define RENDER_H

#   ifdef ENGINE
#       include "surv/render/common.h"
#       include "surv/render/input.h"
#       include "surv/render/window.h"

#       ifdef __cplusplus
extern "C" {
#       endif

int initVulkan(Window* window);
void destroyVulkan(Window* window);

#       ifdef __cplusplus
}
#       endif

#   endif
#endif /* RENDER_H */