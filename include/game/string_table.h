#ifndef GAME_STRING_TABLE_H
#define GAME_STRING_TABLE_H

#include "types.h"

/* A table of strings that follow one another; game_b_strtable_get and game_b_strtable_find read it. */
typedef struct StringTable {
    /* 0x00 */ u32 count;   /* bit 31: game_b_reloc_table has turned the offsets into addresses */
    /* 0x04 */ char *strings;
} StringTable;

#endif  // GAME_STRING_TABLE_H
