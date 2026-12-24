#ifndef GAME_MAIN_REL_BG_WIN_TYPES_H
#define GAME_MAIN_REL_BG_WIN_TYPES_H

#include "types.h"

/* The loaded string table, kept as an address word. */
typedef struct {
    void *table;
    u32 unused_word;
    u8 pad_8[0x8];
} BgWinStrings;

#endif
