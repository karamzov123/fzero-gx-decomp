#ifndef REL_MOVIE_MODULE_MPV_STATE_H
#define REL_MOVIE_MODULE_MPV_STATE_H

#include "types.h"

typedef struct {
    u32 movie;
    u8 unrecovered[8];
} MovieSelection;

extern MovieSelection lbl_12_bss_5280;
extern u32 lbl_12_bss_528C[25];

#endif
