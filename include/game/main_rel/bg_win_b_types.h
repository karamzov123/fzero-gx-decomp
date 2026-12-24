#ifndef GAME_MAIN_REL_BG_WIN_B_TYPES_H
#define GAME_MAIN_REL_BG_WIN_B_TYPES_H

#include "types.h"

/* Button state of one controller (entries 0..3) or one recogniser input (16 entries). */
typedef struct {
    u8 press_gap_frames;
    u8 held_frames;
    u8 gap_frames;
    u8 wait_frames;
    u16 buttons;
    u16 prev_buttons;
} CmdCodePad;

#endif
