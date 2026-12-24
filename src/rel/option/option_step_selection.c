#include "types.h"
#include "rel/main_rel/sound_se.h"
#include "game/pad.h"


extern GamePad pad_buttons[4];

s32 option_step_selection(u32 value, u32 min, u32 max, s32 port, u32 is_horizontal)
{
    u32 prev_pressed, next_pressed;
    s32 n;
    u32 res, mid;

    n = 0;
    res = value;
    if (port == -1) {
        if (is_horizontal == 0) {
            prev_pressed = PAD_BIT(pad_buttons[0].repeat.buttons, 3) || PAD_BIT(pad_buttons[0].repeat.analog, 3);
            next_pressed = PAD_BIT(pad_buttons[0].repeat.buttons, 2) || PAD_BIT(pad_buttons[0].repeat.analog, 2);
        } else {
            prev_pressed = PAD_BIT(pad_buttons[0].repeat.buttons, 0) || PAD_BIT(pad_buttons[0].repeat.analog, 0);
            next_pressed = PAD_BIT(pad_buttons[0].repeat.buttons, 1) || PAD_BIT(pad_buttons[0].repeat.analog, 1);
        }
    } else {
        if (is_horizontal == 0) {
            prev_pressed = PAD_BIT(pad_buttons[port].repeat.buttons, 3) || PAD_BIT(pad_buttons[port].repeat.analog, 3);
            next_pressed = PAD_BIT(pad_buttons[port].repeat.buttons, 2) || PAD_BIT(pad_buttons[port].repeat.analog, 2);
        } else {
            prev_pressed = PAD_BIT(pad_buttons[port].repeat.buttons, 0) || PAD_BIT(pad_buttons[port].repeat.analog, 0);
            next_pressed = PAD_BIT(pad_buttons[port].repeat.buttons, 1) || PAD_BIT(pad_buttons[port].repeat.analog, 1);
        }
    }
    if (prev_pressed) n = -1;
    if (next_pressed) n++;
    if ((max - min) == 1) {
        if (n == -1) res = min;
        else if (n == 1) res = max;
    } else {
        mid = value + n;
        if ((s32)mid < (s32)min) res = max;
        else if (mid > max) res = min;
        else res = mid;
    }
    if (value != res) sound_se_play(0xA9010000);
    return res;
}
