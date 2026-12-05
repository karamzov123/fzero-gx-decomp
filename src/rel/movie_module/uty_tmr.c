#include "types.h"
#include "dolphin/hw_regs.h"
#include "ppc_ops.h"
extern s64 lbl_12_bss_1B778;
extern s32 lbl_12_bss_1B770[4];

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
    s32 *state = lbl_12_bss_1B770;
    s32 zero;
    u32 clock;

    if (state[1] != 0 && state[0] == movie_id) {
        return;
    }

    state[1] = 1;
    state[0] = movie_id;
    if (movie_id == -1) {
        state[3] = 1;
        state[2] = 0;
        return;
    } else {
        zero = 0;
        state[3] = OS_TIMER_CLOCK;
        state[2] = zero;
    }
}
