#ifndef GAME_MARKER_MATRIX_H
#define GAME_MARKER_MATRIX_H

#include "types.h"

/* A 3x4 matrix copied as a whole; the ghost code keeps one per marker that accessory_b.c draws. */
typedef struct GMtx {
    f32 m[3][4];
} GMtx;

extern GMtx ghost_draw_mtxs[5];

#endif
