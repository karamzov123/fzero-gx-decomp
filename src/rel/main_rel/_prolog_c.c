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
u8 lbl_1_bss_D7C[40] __attribute__((aligned(4)));
u8 lbl_1_bss_DA4 __attribute__((aligned(4)));
u8 lbl_1_bss_DA5 __attribute__((aligned(1)));
u8 lbl_1_bss_DA6 __attribute__((aligned(2)));

void timer_slot_start(u32 arg0) {
    u32 t0;
    t0 = OSGetTick();
    *(u32 *)((u8 *)&lbl_1_bss_D7C + (arg0 << 2)) = t0;
}

/* Microseconds elapsed since the tick stored in slot arg0 (the expression is the SDK's OSTicksToMicroseconds). */
/* WARNING: compiler-diff device, not original code: the volatile parameter. Without it 7 rows
 * differ: the slot index stays in a register. Retail stores it to the frame before the call and loads it back
 * afterwards. Measured with GC/1.3.2: taking the parameter's address with its own type, a struct, union or
 * `register` parameter, a K&R definition, optimization levels 0 to 4 and every compiler build from 1.0 to 3.0a5.2
 * all keep it in a register. Three forms give retail: this qualifier, a read of the parameter as another type of
 * the same size (`*(u32 *)&arg0`), and a local union written as s32 and read as u32. Nothing shows which, if any,
 * the original had. Narrow parameter types (u8, s8, s16, char), plain or K&R, give 11 to 14 rows; a read through
 * `*(u32 *)&arg0` gives 0 rows too, so it is not evidence for the qualifier either.
 * Round 4: GFZP01 and GFZJ01 spill identically. F-Zero AX's counterpart (evidence only, nothing copied) also
 * stores r3 to 8(r1) before OSGetTick and reloads it after, while its start function keeps the index in r31 as
 * here, so the spill comes from the original source. Also measured with no change (11 rows): a void * parameter,
 * a local for the tick, passing arg0 to the unprototyped OSGetTick, and 26 file flag combinations. */
u32 timer_slot_elapsed_us(volatile s32 arg0) /* volatile: retail spills the slot index to the frame across OSGetTick */
{
    return ((OSGetTick() - ((u32 *)(((u8 *)&lbl_1_bss_D7C)))[arg0]) * 8) / (OS_TIMER_CLOCK / 125000);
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
