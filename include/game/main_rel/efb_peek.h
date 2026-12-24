#ifndef GAME_MAIN_REL_EFB_PEEK_H
#define GAME_MAIN_REL_EFB_PEEK_H

#include "types.h"

/* The debug frame buffer magnifier (enemy_ctrl_c.c): the pixel it reads, its window and the values it read. */
typedef struct EfbPeekState {
    s32 enabled;
    u16 x;
    u16 y;
    u16 screen_y;
    u32 depth;
    u16 cols;
    u16 rows;
    u16 cell_size;
    u16 draw_x;
    u16 draw_y;
    u32 color;
    u8 alpha;
    u8 red;
    u8 green;
    u8 blue;
    u32 unread_word;
} EfbPeekState;

#endif
