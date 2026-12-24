#ifndef GAME_MODE_H
#define GAME_MODE_H

/* Game mode and submode state scalars (defined in src/rel/main_rel/mode.c). Hand-owned. */
#include "types.h"

extern s16 mode_current;
extern s16 mode_current_submode;
extern s16 mode_prev;
extern s16 mode_prev_submode;
extern s16 mode_next;
extern s16 mode_next_submode;
extern s32 mode_draw_before_exit;

#endif
