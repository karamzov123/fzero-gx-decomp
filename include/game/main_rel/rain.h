#ifndef GAME_MAIN_REL_RAIN_H
#define GAME_MAIN_REL_RAIN_H

#include "types.h"
#include "game/vec3.h"
#include "dolphin/gx/GXStruct.h"

/* The rain of a course (bg_common.c): a pool of short lines, shared evenly by the views. */

typedef struct RainMotion {
    Vec3 velocity;
    u8 life; /* frames left */
    u8 pad_D[3];
} RainMotion;

/* A line as avline.c draws it: two vertices of a position and a colour. */
typedef struct RainLine {
    Vec3 start;
    u8 start_color[4];
    Vec3 end;
    u8 end_color[4];
} RainLine;

typedef struct RainWork {
    RainMotion motions[1024] __attribute__((aligned(32)));
    RainLine lines[1024];
    s32 lines_per_view;
    GXColor start_color;
    GXColor end_color;
} RainWork;

void rain_init_view(RainWork *rain, s32 view);                                            /* fills a view's lines */
void rain_update_view(RainWork *rain, s32 view, f32 brightness, f32 distance, f32 limit);   /* moves them */
void rain_draw_view(RainWork *rain, f32 distance, f32 limit);                             /* draws them */

#endif
