#ifndef GAME_MAIN_REL_PROG_TYPES_H
#define GAME_MAIN_REL_PROG_TYPES_H

#include "types.h"

/* The progressive scan prompt. */
typedef struct {
    u32 enabled;
    s8 state;
    u8 progressive;
    s16 timer;
} ProgScan;

#endif
