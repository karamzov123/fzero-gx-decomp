#include "types.h"
#include "game/pad.h"

/* A pad state (0x14 bytes); lbl_1_bss_9F8 holds one per port. */
typedef struct {
    u16 unk_0;
    u16 unk_2;
    u8 pad_4[0x4];
    u16 unk_8;
    u16 unk_A;
    u8 pad_C[0x4];
    u16 unk_10;
    u16 unk_12;
} fn_4_0_Pad;

extern fn_4_0_Pad lbl_1_bss_9F8[4];

extern void fn_1_A2D84(u32);

s32 fn_4_0(u32 out0, u32 a, u32 b, s32 index, u32 select)
{
    u32 x, y;
    s32 n;
    u32 res, mid;

    n = 0;
    res = out0;
    if (index == -1) {
        if (select == 0) {
            x = PAD_BIT(lbl_1_bss_9F8[0].unk_10, 3) || PAD_BIT(lbl_1_bss_9F8[0].unk_12, 3);
            y = PAD_BIT(lbl_1_bss_9F8[0].unk_10, 2) || PAD_BIT(lbl_1_bss_9F8[0].unk_12, 2);
        } else {
            x = PAD_BIT(lbl_1_bss_9F8[0].unk_10, 0) || PAD_BIT(lbl_1_bss_9F8[0].unk_12, 0);
            y = PAD_BIT(lbl_1_bss_9F8[0].unk_10, 1) || PAD_BIT(lbl_1_bss_9F8[0].unk_12, 1);
        }
    } else {
        if (select == 0) {
            x = PAD_BIT(lbl_1_bss_9F8[index].unk_10, 3) || PAD_BIT(lbl_1_bss_9F8[index].unk_12, 3);
            y = PAD_BIT(lbl_1_bss_9F8[index].unk_10, 2) || PAD_BIT(lbl_1_bss_9F8[index].unk_12, 2);
        } else {
            x = PAD_BIT(lbl_1_bss_9F8[index].unk_10, 0) || PAD_BIT(lbl_1_bss_9F8[index].unk_12, 0);
            y = PAD_BIT(lbl_1_bss_9F8[index].unk_10, 1) || PAD_BIT(lbl_1_bss_9F8[index].unk_12, 1);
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
    if (out0 != res) fn_1_A2D84(0xA9010000);
    return res;
}
