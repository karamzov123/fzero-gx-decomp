#ifndef GAME_MAIN_REL_ROB_TYPES_H
#define GAME_MAIN_REL_ROB_TYPES_H

#include "types.h"

/* The motions the debug viewer plays one after another. */
typedef struct RobMotionQueue {
    u8 count;
    u8 current;
    u16 motions[10];
    f32 blend[10];  /* frames over which the next motion blends in */
    f32 length[10];
    f32 frame;
    f32 total;
} RobMotionQueue;

#endif
