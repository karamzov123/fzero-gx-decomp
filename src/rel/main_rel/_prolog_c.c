/* Timers and the three frame flags. A unit of its own: its .bss (0xD78..0xDA7) starts after the pad unit's unread
   tail object, and event_exec calls these small functions where MWCC would inline them from the same file. */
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

/* Microseconds elapsed since the tick stored in slot arg0 (the expression is the SDK's OSTicksToMicroseconds). */
/* The volatile parameter is evidenced, not a device: the original source made the compiler spill the index across
 * OSGetTick in three separate builds. GX and F-Zero AX do it here, and Super Monkey Ball, the engine's earlier game with
 * another compiler version, does it in the same function (camthesaxman/smb-decomp, src/perf.c, perf_stop_timer, where
 * the matching source also needs `volatile int timerId`). No optimization level or plain form does (880 forms). An address
 * taken of the parameter gives the same bytes, so the exact spelling is inferred. */
u32 timer_slot_elapsed_us(volatile s32 timer_index) /* volatile: retail spills the slot index to the frame across OSGetTick */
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
