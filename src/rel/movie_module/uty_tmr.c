#include "types.h"
#include "dolphin/hw_regs.h"
#include "ppc_ops.h"

s32 lbl_12_bss_1B770 = 0;
s32 lbl_12_bss_1B774 = 0;
s64 lbl_12_bss_1B778 = 0;

/* --- rel/movie_module/UTY_TmrGetFreq.c --- */

s64 UTY_TmrGetFreq(void) {
    return lbl_12_bss_1B778;
}

/* --- rel/movie_module/UTY_TmrGetTick.c --- */

s64 UTY_TmrGetTick(void) {
    if (lbl_12_bss_1B778 == 1) {
        return 0;
    }
    return ppc_get_time_base();
}

/* --- rel/movie_module/UTY_TmrSetMovieId.c --- */

void UTY_TmrSetMovieId(s32 movie_id) {
    if (lbl_12_bss_1B774 != 0 && lbl_12_bss_1B770 == movie_id) {
        return;
    }

    lbl_12_bss_1B774 = 1;
    lbl_12_bss_1B770 = movie_id;
    if (movie_id == -1) {
        lbl_12_bss_1B778 = 1;
        return;
    }
    lbl_12_bss_1B778 = OS_TIMER_CLOCK;
}
