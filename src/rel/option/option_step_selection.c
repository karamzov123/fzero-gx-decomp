#include "types.h"
#include "rel/main_rel/sound_se.h"
#include "game/pad.h"


extern GamePad lbl_1_bss_9F8[4];

s32 option_step_selection(u32 out0, u32 a, u32 b, s32 index, u32 select)
{
    u32 x, y;
    s32 n;
    u32 res, mid;

    n = 0;
    res = out0;
    if (index == -1) {
        if (select == 0) {
            x = PAD_BIT(lbl_1_bss_9F8[0].repeat.buttons, 3) || PAD_BIT(lbl_1_bss_9F8[0].repeat.analog, 3);
            y = PAD_BIT(lbl_1_bss_9F8[0].repeat.buttons, 2) || PAD_BIT(lbl_1_bss_9F8[0].repeat.analog, 2);
        } else {
            x = PAD_BIT(lbl_1_bss_9F8[0].repeat.buttons, 0) || PAD_BIT(lbl_1_bss_9F8[0].repeat.analog, 0);
            y = PAD_BIT(lbl_1_bss_9F8[0].repeat.buttons, 1) || PAD_BIT(lbl_1_bss_9F8[0].repeat.analog, 1);
        }
    } else {
        if (select == 0) {
            x = PAD_BIT(lbl_1_bss_9F8[index].repeat.buttons, 3) || PAD_BIT(lbl_1_bss_9F8[index].repeat.analog, 3);
            y = PAD_BIT(lbl_1_bss_9F8[index].repeat.buttons, 2) || PAD_BIT(lbl_1_bss_9F8[index].repeat.analog, 2);
        } else {
            x = PAD_BIT(lbl_1_bss_9F8[index].repeat.buttons, 0) || PAD_BIT(lbl_1_bss_9F8[index].repeat.analog, 0);
            y = PAD_BIT(lbl_1_bss_9F8[index].repeat.buttons, 1) || PAD_BIT(lbl_1_bss_9F8[index].repeat.analog, 1);
        }
    }
    if (x) n = -1;
    if (y) n++;
    if ((b - a) == 1) {
        if (n == -1) res = a;
        else if (n == 1) res = b;
    } else {
        mid = out0 + n;
        if ((s32)mid < (s32)a) res = b;
        else if (mid > b) res = a;
        else res = mid;
    }
    if (out0 != res) sound_se_play(0xA9010000);
    return res;
}
