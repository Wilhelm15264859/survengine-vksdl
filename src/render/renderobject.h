#ifndef RENDEROBJECT_H
#define RENDEROBJECT_H

#include "surv/render/renderobject.h"

#ifdef __cplusplus
extern "C" {
#endif

unsigned int getRenderObjectVao ( renderobject_t robject );
unsigned int getRenderObjectVbo ( renderobject_t robject );
unsigned int getRenderObjectEbo ( renderobject_t robject );

#ifdef __cplusplus
}
#endif

#endif /* RENDEROBJECT_H */