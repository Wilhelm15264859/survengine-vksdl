#ifndef RENDEROBJECT_H
#define RENDEROBJECT_H

#include "surv/render/renderobject.h"
#include "surv/core.h"

#ifndef VERTICES_SIZE
#   define VERTICES_SIZE 0xFFFF
#endif

#ifdef __cplusplus
extern "C" {
#endif

struct Color {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
};

struct Position {
    float x;
    float y;
    float z;
};

struct Vertex {
    Position position;
    Color color;
};

#ifdef __cplusplus
}
#endif

#endif /* RENDEROBJECT_H */