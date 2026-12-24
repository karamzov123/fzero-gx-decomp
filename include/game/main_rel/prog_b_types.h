#ifndef GAME_MAIN_REL_PROG_B_TYPES_H
#define GAME_MAIN_REL_PROG_B_TYPES_H

#include "types.h"

/* The perspective of the 3D view. */
typedef struct {
    f32 fovy;
    f32 aspect;
    f32 near;
    f32 far;
    f32 tan;
    f32 invTan;
} Perspective;

#endif
