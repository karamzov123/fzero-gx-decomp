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

/* pad_buttons[port]: the per-port button state pad_update rebuilds every frame (0x14 bytes, four ports).
 * Evidence: pad_update_buttons writes held/prev/pressed/released (prev = held; held.buttons = pad;
 * pressed = held & ~prev; released = prev & ~held; held.analog from pad_update_analog_bits), pad_update_repeat writes
 * `repeat` from `pressed` (press, then auto-repeat timers 20/4 frames). */
typedef struct GamePad {
    GamePadWord held;     /* +0x00 buttons down this frame */
    GamePadWord prev;     /* +0x04 buttons down last frame */
    GamePadWord pressed;  /* +0x08 newly down (held & ~prev) */
    GamePadWord released; /* +0x0C newly up (prev & ~held) */
    GamePadWord repeat;   /* +0x10 pressed, re-asserted by the auto-repeat timers */
} GamePad;

/* Pad button test: bit n of a pad button word (pad_buttons / pad_any_buttons entries). Retail tests a pad
 * bit with lhz + rlwinm and loads the word again in each statement; see game/flag_bit.h. A volatile view
 * reloads inside one condition and a 1-bit bit-field reads the word with lbz, so neither is the original. */
#define PAD_BIT(word, n) FLAG_BIT((word), (n))

/* The bit numbers of GamePadWord.buttons, the controller's own order ... */
#define PAD_LEFT 0
#define PAD_RIGHT 1
#define PAD_DOWN 2
#define PAD_UP 3
#define PAD_Z 4
#define PAD_R 5
#define PAD_L 6
#define PAD_A 8
#define PAD_B 9
#define PAD_X 10
#define PAD_Y 11
#define PAD_START 12

/* ... and of GamePadWord.analog, set past a threshold (pad_update_analog_bits). */
#define PAD_STICK_LEFT 0
#define PAD_STICK_RIGHT 1
#define PAD_STICK_DOWN 2
#define PAD_STICK_UP 3
#define PAD_CSTICK_LEFT 4
#define PAD_CSTICK_RIGHT 5
#define PAD_CSTICK_DOWN 6
#define PAD_CSTICK_UP 7
#define PAD_TRIGGER_L 8
#define PAD_TRIGGER_R 9
#define PAD_ANALOG_A 10
#define PAD_ANALOG_B 11

#endif
