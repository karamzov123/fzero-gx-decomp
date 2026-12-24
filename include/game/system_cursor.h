#ifndef GAME_SYSTEM_CURSOR_H
#define GAME_SYSTEM_CURSOR_H

/* The menu cursor every front-end module shares (main_rel .bss, defined in mode.c): a countdown the
   menus run on entry or confirmation, and the highlighted row. Hand-owned. */
#include "types.h"

typedef struct SystemCursor {
    s32 countdown;
    u8 selected;
} SystemCursor;

extern SystemCursor system_cursor;

#endif
