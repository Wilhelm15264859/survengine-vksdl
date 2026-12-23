#ifndef RENDER_H
#define RENDER_H

#ifndef CMD_BUFFERS
#   define CMD_BUFFERS 2
#endif

#   ifdef ENGINE
#       ifndef GLFW_INCLUDE_NONE
#          define GLFW_INCLUDE_NONE
#       endif

#       include "surv/render/common.h"
#       include "surv/render/input.h"
#       include "surv/render/window.h"
#       include "GLFW/glfw3.h"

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