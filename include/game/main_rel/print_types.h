#ifndef GAME_MAIN_REL_PRINT_TYPES_H
#define GAME_MAIN_REL_PRINT_TYPES_H

#include "types.h"

typedef struct {
    u8 kind;
    u8 color_code;
    u8 flags;
    u8 pad_3;
    s16 x;
    s16 y;
    s16 cursor_x;
    u8 pad_A[2];
    char *name;
} PrintEntry;

#endif
