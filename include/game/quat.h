#ifndef GAME_QUAT_H
#define GAME_QUAT_H

#include "types.h"

/* A quaternion, w last. */
typedef struct Quat {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Quat;

#endif
