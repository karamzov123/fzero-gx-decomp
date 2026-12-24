#ifndef GAME_MAIN_REL_STCOLI_TYPES_H
#define GAME_MAIN_REL_STCOLI_TYPES_H

#include "types.h"

typedef struct StcoliEntry {
    s32 sect;
    s32 branch;
    s8 joined_prev;
    s8 joined_next;
} StcoliEntry;

#endif
