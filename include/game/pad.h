#ifndef GAME_PAD_H
#define GAME_PAD_H

#include "types.h"
#include "game/flag_bit.h"

/* One word of pad buttons: the controller's own button bits, and the bits pad_update_analog_bits derives from
 * its sticks, triggers and analog buttons (stick direction thresholds, shoulder levels). */
typedef struct GamePadWord {
    u16 buttons;
    u16 analog;
} GamePadWord;

/* lbl_1_bss_9F8[port]: the per-port button state pad_update_connections rebuilds every frame (0x14 bytes, four ports).
 * Evidence: input_update_buttons writes held/prev/pressed/released (prev = held; held.buttons = pad;
 * pressed = held & ~prev; released = prev & ~held; held.analog from pad_update_analog_bits), pad_update_all writes
 * `repeat` from `pressed` (press, then auto-repeat timers 20/4 frames). */
typedef struct GamePad {
    GamePadWord held;     /* +0x00 buttons down this frame */
    GamePadWord prev;     /* +0x04 buttons down last frame */
    GamePadWord pressed;  /* +0x08 newly down (held & ~prev) */
    GamePadWord released; /* +0x0C newly up (prev & ~held) */
    GamePadWord repeat;   /* +0x10 pressed, re-asserted by the auto-repeat timers */
} GamePad;

/* Pad button test: bit n of a pad button word (lbl_1_bss_9F8 / lbl_1_bss_D58 entries). Retail tests a pad
 * bit with lhz + rlwinm and loads the word again in each statement; see game/flag_bit.h. A volatile view
 * reloads inside one condition and a 1-bit bit-field reads the word with lbz, so neither is the original. */
#define PAD_BIT(word, n) FLAG_BIT((word), (n))

#endif
