#ifndef GAME_VEC3_H
#define GAME_VEC3_H

// Three-float vector shared by the main_rel type headers (camera, car, font, ghost,
// live_camera each carried an identical private copy); Vec3f likewise (car, screen_effect,
// stcoli). Hand-owned (librarian).

#include "types.h"

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

// Three-s16 vector (angles, packed positions).
typedef struct S16Vec3 {
    s16 x, y, z;
} S16Vec3;

typedef struct Vec3f {
    f32 x, y, z;
} Vec3f;

/* The bits of a float as an integer: the game seeds its small random offsets with those of a position. */
#define FLOAT_BITS(f) (*(u32 *)&(f))

#endif  // GAME_VEC3_H
