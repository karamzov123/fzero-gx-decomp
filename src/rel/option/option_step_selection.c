/* Moves a menu selection by one step. */
#include "game/sound_id.h"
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
            prev_pressed = PAD_BIT(pad_buttons[0].repeat.buttons, PAD_UP) || PAD_BIT(pad_buttons[0].repeat.analog, PAD_STICK_UP);
            next_pressed = PAD_BIT(pad_buttons[0].repeat.buttons, PAD_DOWN) || PAD_BIT(pad_buttons[0].repeat.analog, PAD_STICK_DOWN);
        } else {
            prev_pressed = PAD_BIT(pad_buttons[0].repeat.buttons, PAD_LEFT) || PAD_BIT(pad_buttons[0].repeat.analog, PAD_STICK_LEFT);
            next_pressed = PAD_BIT(pad_buttons[0].repeat.buttons, PAD_RIGHT) || PAD_BIT(pad_buttons[0].repeat.analog, PAD_STICK_RIGHT);
        }
    } else {
        if (is_horizontal == 0) {
            prev_pressed = PAD_BIT(pad_buttons[port].repeat.buttons, PAD_UP) || PAD_BIT(pad_buttons[port].repeat.analog, PAD_STICK_UP);
            next_pressed = PAD_BIT(pad_buttons[port].repeat.buttons, PAD_DOWN) || PAD_BIT(pad_buttons[port].repeat.analog, PAD_STICK_DOWN);
        } else {
            prev_pressed = PAD_BIT(pad_buttons[port].repeat.buttons, PAD_LEFT) || PAD_BIT(pad_buttons[port].repeat.analog, PAD_STICK_LEFT);
            next_pressed =
                PAD_BIT(pad_buttons[port].repeat.buttons, PAD_RIGHT) || PAD_BIT(pad_buttons[port].repeat.analog, PAD_STICK_RIGHT);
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
    if (value != res) sound_se_play(SE_MENU_MOVE);
    return res;
}
