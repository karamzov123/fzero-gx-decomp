/* Timers and the three frame flags. A unit of its own: its .bss (0xD78..0xDA7) starts after the pad unit's unread
   tail object, and fn_1_407C calls these small functions where MWCC would inline them from the same file. */
#include "types.h"
#include "version.h"
#include "dolphin/types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/data/lbl_1_data_2A88.h"
#include "rel/main_rel/data/lbl_1_data_2B80.h"
#include "ppc_intrinsics.h"
#include "dolphin/hw_regs.h"
#include "rel/main_rel/task_manager.h"
#include "rel/main_rel/pad_analog.h"
#include "rel/main_rel/task.h"
#include "rel/main_rel/heap.h"

extern u32 OSGetTick();

u8 lbl_1_bss_D78 __attribute__((aligned(8))) = 0;
u8 lbl_1_bss_D7C[40] __attribute__((aligned(4)));
u8 lbl_1_bss_DA4 __attribute__((aligned(4)));
u8 lbl_1_bss_DA5 __attribute__((aligned(1)));
u8 lbl_1_bss_DA6 __attribute__((aligned(2)));

void fn_1_3BDC(u32 arg0) {
    u32 t0;
    t0 = OSGetTick(arg0);
    *(u32 *)((u8 *)&lbl_1_bss_D7C + (arg0 << 2)) = t0;
}

/* Milliseconds elapsed since the tick stored in slot arg0. */
/* WARNING: compiler-diff device, not original code: the volatile parameter. Without it 7 rows
 * differ: the slot index stays in a register. */
u32 fn_1_3C18(volatile s32 arg0) /* volatile: retail spills the slot index to the frame across OSGetTick */
{
    return ((OSGetTick() - ((u32 *)(((u8 *)&lbl_1_bss_D7C)))[arg0]) * 8) / (OS_TIMER_CLOCK / 125000);
}

void fn_1_3C78(void) {
    if (lbl_1_bss_D78 == 0) { return; }
    lbl_1_bss_DA4 = 0;
}

void fn_1_3C98(void) {
    if (lbl_1_bss_D78 == 0) { return; }
    if (lbl_1_bss_DA5 != 0) { return; }
    lbl_1_bss_DA5 = 1;
}

void fn_1_3CC4(void) {
    if (lbl_1_bss_D78 == 0) {
        return;
    }
    if (lbl_1_bss_DA6 == 0) {
        lbl_1_bss_DA6 = 1;
    }
}
