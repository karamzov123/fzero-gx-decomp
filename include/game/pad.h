#ifndef GAME_PAD_H
#define GAME_PAD_H

#include "types.h"

/* One word of pad buttons: the controller's own button bits, and the bits fn_1_1C00 derives from
 * its sticks, triggers and analog buttons (stick direction thresholds, shoulder levels). */
typedef struct GamePadWord {
    u16 buttons;
    u16 analog;
} GamePadWord;

/* lbl_1_bss_9F8[port]: the per-port button state fn_1_3308 rebuilds every frame (0x14 bytes, four ports).
 * Evidence: input_update_buttons writes held/prev/pressed/released (prev = held; held.buttons = pad;
 * pressed = held & ~prev; released = prev & ~held; held.analog from fn_1_1C00), fn_1_2F04 writes
 * `repeat` from `pressed` (press, then auto-repeat timers 20/4 frames). */
typedef struct GamePad {
    GamePadWord held;     /* +0x00 buttons down this frame */
    GamePadWord prev;     /* +0x04 buttons down last frame */
    GamePadWord pressed;  /* +0x08 newly down (held & ~prev) */
    GamePadWord released; /* +0x0C newly up (prev & ~held) */
    GamePadWord repeat;   /* +0x10 pressed, re-asserted by the auto-repeat timers */
} GamePad;

/* Pad button test: bit n of a pad button word (lbl_1_bss_9F8 / lbl_1_bss_D58 entries).
 * REVIEW NOTE (accepted for now): PAD_BIT is a reconstruction. Retail tests a pad bit with
 * lhz + rlwinm and loads the word again in each statement; only the CodeWarrior __rlwinm
 * intrinsic reproduces that (a plain shift keeps the word in a register, a volatile view
 * reloads inside one condition, a 1-bit bit-field reads it with lbz). No retail name proves it. */
#ifdef __MWERKS__
#define PAD_BIT(word, n) __rlwinm((word), (32 - (n)) & 31, 31, 31)
#else
/* Other compilers (ports): the same bit, without the CodeWarrior intrinsic. */
#define PAD_BIT(word, n) (((u32)(word) >> (n)) & 1)
#endif

#endif
