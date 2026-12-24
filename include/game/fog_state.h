#ifndef GAME_FOG_STATE_H
#define GAME_FOG_STATE_H

#include "types.h"

/* The fog of the course on screen (fog_state). car_test_b.c sets it from the course's fog table. */
typedef struct CourseFogState {
    s8 type; /* GXFogType */
    u8 pad_1[3];
    f32 start;
    f32 end;
    u8 r;
    u8 g;
    u8 b;
    s8 enabled;
    u8 pad_10[0x1C];
} CourseFogState; /* 0x2C */

#endif
