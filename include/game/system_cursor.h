#ifndef GAME_SYSTEM_CURSOR_H
#define GAME_SYSTEM_CURSOR_H

/* The menu cursor every front-end module shares (main_rel .bss, defined in mode.c): a countdown the
   menus run on entry or confirmation, and the highlighted row. Hand-owned. */
#include "types.h"

typedef struct SystemCursor {
    s32 unk_0;
    u8 unk_4;
} SystemCursor;

extern SystemCursor lbl_1_bss_970;

#endif
