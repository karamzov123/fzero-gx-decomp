#ifndef REL_MOVIE_MODULE_MPV_STATE_H
#define REL_MOVIE_MODULE_MPV_STATE_H

#include "types.h"
#include "sofdec/mpv_context.h"

typedef struct {
    MPVContext *movie; /* the handle last checked (mpvlib_mpvobj) */
    u8 unrecovered[8];
} MovieSelection;

extern MovieSelection lbl_12_bss_5280;

#endif
