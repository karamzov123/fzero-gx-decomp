#include "types.h"
#include "dolphin/hw_regs.h"
#include "ppc_ops.h"

s32 uty_tmr_mode = 0;
s32 uty_tmr_init_flag = 0;
s64 uty_tmr_unit = 0;

/* --- rel/movie_module/UTY_InitTmr.c --- */

void UTY_InitTmr(s32 mode) {
    if (uty_tmr_init_flag != 0 && uty_tmr_mode == mode) {
        return;
    }

    uty_tmr_init_flag = 1;
    uty_tmr_mode = mode;
    if (mode == -1) {
        uty_tmr_unit = 1;
        return;
    }
    uty_tmr_unit = OS_TIMER_CLOCK;
}

/* --- rel/movie_module/UTY_GetTmr.c --- */

s64 UTY_GetTmr(void) {
    if (uty_tmr_unit == 1) {
        return 0;
    }
    return ppc_get_time_base();
}

/* --- rel/movie_module/UTY_GetTmrUnit.c --- */

s64 UTY_GetTmrUnit(void) {
    return uty_tmr_unit;
}
