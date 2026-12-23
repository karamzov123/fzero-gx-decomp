/* Timers and the three frame flags. A unit of its own: its .bss (0xD78..0xDA7) starts after the pad unit's unread
   tail object, and fn_1_407C calls these small functions where MWCC would inline them from the same file. */
#include "types.h"
#include "dolphin/os/OSTime.h"
#include "version.h"
#include "dolphin/types.h"
#include "rel/main_rel/globals.h"
#include "ppc_intrinsics.h"
#include "dolphin/hw_regs.h"
#include "rel/main_rel/task_manager.h"
#include "rel/main_rel/pad_analog.h"
#include "rel/main_rel/task.h"
#include "rel/main_rel/heap.h"

u8 lbl_1_bss_D78 __attribute__((aligned(8))) = 0;
u32 lbl_1_bss_D7C[10];
u8 lbl_1_bss_DA4 __attribute__((aligned(4)));
u8 lbl_1_bss_DA5 __attribute__((aligned(1)));
u8 lbl_1_bss_DA6 __attribute__((aligned(2)));

void timer_slot_start(u32 arg0) {
    u32 t0;
    t0 = OSGetTick();
    lbl_1_bss_D7C[arg0] = t0;
}

/* Microseconds elapsed since the tick stored in slot arg0 (the expression is the SDK's OSTicksToMicroseconds). */
/* WARNING: compiler-diff device, not original code: the volatile parameter. Without it 7 rows differ (the slot index
 * stays in a register). Retail and F-Zero AX both spill it, so the original source caused the spill, but
 * `*(u32 *)&arg0` and a union local give the same bytes and nothing shows which form the original had. */
u32 timer_slot_elapsed_us(volatile s32 arg0) /* volatile: retail spills the slot index to the frame across OSGetTick */
{
    return ((OSGetTick() - lbl_1_bss_D7C[arg0]) * 8) / (OS_TIMER_CLOCK / 125000);
}

void timer_clear_flag_da4(void) {
    if (lbl_1_bss_D78 == 0) { return; }
    lbl_1_bss_DA4 = 0;
}

void timer_set_flag_da5(void) {
    if (lbl_1_bss_D78 == 0) { return; }
    if (lbl_1_bss_DA5 != 0) { return; }
    lbl_1_bss_DA5 = 1;
}

void timer_set_flag_da6(void) {
    if (lbl_1_bss_D78 == 0) {
        return;
    }
    if (lbl_1_bss_DA6 == 0) {
        lbl_1_bss_DA6 = 1;
    }
}
