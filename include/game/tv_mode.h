#ifndef GAME_TV_MODE_H
#define GAME_TV_MODE_H

#include "types.h"

/* PAL only: the 50/60 Hz display choice (prog.c asks, title.c and _prolog.c use it). */
typedef struct {
    s16 ask;     /* the console can show 60 Hz */
    s16 use60;   /* the answer: 1 for 60 Hz */
    s16 timer;
    s16 state;   /* 0 question, 1 result text, 2 done */
    s16 euRgb60; /* the console's 60 Hz setting at the start */
} TvMode;

extern TvMode rgn_lbl_1_bss_7031C;

#endif
