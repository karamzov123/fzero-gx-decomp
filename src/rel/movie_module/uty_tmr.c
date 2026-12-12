#include "types.h"
#include "dolphin/hw_regs.h"
#include "ppc_ops.h"

s32 lbl_12_bss_1B770 = 0;
s32 lbl_12_bss_1B774 = 0;
s64 lbl_12_bss_1B778 = 0;

/* --- rel/movie_module/fn_12_335A4.c --- */

s64 fn_12_335A4(void) {
    return lbl_12_bss_1B778;
}

/* --- rel/movie_module/fn_12_335B8.c --- */

s64 fn_12_335B8(void) {
    if (lbl_12_bss_1B778 == 1) {
        return 0;
    }
    return ppc_get_time_base();
}

/* --- rel/movie_module/fn_12_33604.c --- */

void fn_12_33604(s32 movie_id) {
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
