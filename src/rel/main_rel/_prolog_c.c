/* Timers and the three frame flags. A unit of its own: its .bss (0xD78..0xDA7) starts after the pad unit's unread
   tail object, and event_exec calls these small functions where MWCC would inline them from the same file. */
#include "must_match.h"
#include "types.h"
#include "dolphin/os/OSTime.h"
#include "version.h"
#include "dolphin/types.h"
#include "rel/main_rel/globals.h"
#include "ppc_intrinsics.h"
#include "dolphin/hw_regs.h"
#include "rel/main_rel/task_manager.h"
#include "rel/main_rel/pad_analog.h"
#include "rel/main_rel/heap.h"

u8 timer_debug_enabled __attribute__((aligned(8))) = 0;
u32 timer_slot_ticks[10];
u8 timer_cleared_flag __attribute__((aligned(4)));
u8 timer_main_done __attribute__((aligned(1)));
u8 timer_main_events_done __attribute__((aligned(2)));

void timer_slot_start(u32 timer_index) {
    u32 tick;
    tick = OSGetTick();
    timer_slot_ticks[timer_index] = tick;
}

/* Microseconds elapsed since the tick stored in slot timer_index (the expression is the SDK's OSTicksToMicroseconds). */
/* WARNING: compiler-diff device, not original code: the volatile parameter. Without it 7 rows differ (the slot index
 * stays in a register). The original source did cause the spill: GX and F-Zero AX have it, and so does Super Monkey
 * Ball, the engine's earlier game (camthesaxman/smb-decomp, src/perf.c, perf_stop_timer, whose matching source has to
 * declare the parameter the same way). Reading it through a cast of its address, `*(u32 *)&timer_index`, gives the same
 * bytes; plain `*&timer_index`, a pointer local, an old-style definition and a struct, union or enum parameter do not,
 * and neither does any optimization level (375 forms, 2026-12-24) or its address taken in compiled-out code (39 forms).
 * Pikmin's decompilation does the same for three functions of jaudio/bankdrv.c.
 * Nothing shows which form the original had. Only the matching build has it (must_match.h). */
u32 timer_slot_elapsed_us(MATCH_VOLATILE s32 timer_index) /* retail spills the slot index to the frame across OSGetTick */
{
    return ((OSGetTick() - timer_slot_ticks[timer_index]) * 8) / (OS_TIMER_CLOCK / 125000);
}

void timer_clear_unread_flag(void) {
    if (timer_debug_enabled == 0) { return; }
    timer_cleared_flag = 0;
}

void timer_set_main_done(void) {
    if (timer_debug_enabled == 0) { return; }
    if (timer_main_done != 0) { return; }
    timer_main_done = 1;
}

void timer_set_main_events_done(void) {
    if (timer_debug_enabled == 0) {
        return;
    }
    if (timer_main_events_done == 0) {
        timer_main_events_done = 1;
    }
}
