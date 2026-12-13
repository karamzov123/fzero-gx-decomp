/* Built with -fp_contract off (TU-wide build setting, MWCC's default; SMB1's game code from the same engine builds this way). */
#include "types.h"

typedef struct { u8 r, g, b, a; } Color8;
typedef union { struct { u16 pad : 7; u16 value : 9; } a; } Bits;

/* The work object fn_8_CF94 sets up. */
typedef struct ScreenTask {
    u32 flags;
    u8 pad_4[0xA4];
    u32 handler_A8;
    u32 handler_AC;
    u8 pad_B0[0x14];
    u32 handler_C4;
    u8 pad_C8[0x4];
    u32 handler_CC;
} ScreenTask;

extern s16 lbl_1_bss_96A;
#include "game/pad.h"
extern GamePad lbl_1_bss_9F8[4];
extern u8 lbl_1_bss_8E51D;
extern s32 lbl_801A66B4;

extern u32 fn_1_D0790(void);
extern u32 fn_1_5370(u32, u32);
extern u32 fn_1_3EB78(u32, u32, u32, u32);
extern u32 fn_1_3ED8C(u32, u32, u32, u32, u32, u32, u32);
extern void fn_1_3EF08(u8);
extern void fn_1_3EF8C(u8);
extern void fn_1_3EFF0(u32, u8);
extern void fn_1_3F02C(u32);
extern s32 fn_1_1555B0(s32);
extern void fn_1_14A1AC(u8);
extern void fn_1_14BC40(void);
extern void fn_1_1554D0(void);
extern void fn_1_14BCBC(void *, u32);
extern u32 fn_1_144F40(u32, void *);
extern void fn_1_47F74(s32);
extern void fn_1_A2D84(u32);
extern void fn_1_49410(void);
extern void fn_1_495B0(u32);
extern void fn_1_49590(f32);
extern void fn_1_495C8(u8);
extern void fn_1_496FC(f64, f32);
extern void fn_1_4954C(f32);
extern void fn_1_4955C(f32, f32);
extern void fn_1_495A0(f32);
extern void fn_1_4D0A0(void);
extern void fn_1_5233C(void);
extern void fn_1_49738(u32);
extern void fn_1_49748(f32);
extern void fn_1_4A0D8(const char *);
extern void fn_1_4D0D4(Color8 *, f32);
extern int fn_1_3F038(void);
extern void fn_8006CE1C(f32);
extern void fn_1_3F894(void);
extern u32 fn_1_48140(u32);
extern u32 fn_1_15555C(u32);
extern u32 fn_1_14BD74(u32);

u8 lbl_8_data_A0C0 = 36;

u8 lbl_8_bss_540 = 0;
s32 lbl_8_bss_544 = 0;
s32 lbl_8_bss_548 = 0;
s32 lbl_8_bss_54C = 0;

int fn_8_CF58(void) {
    return 0;
}

int fn_8_CF60(void) {
    return 0;
}

int fn_8_CF68(void) {
    return 2;
}

s32 fn_8_CF70(void) {
    fn_1_D0790();
    return 0;
}

void fn_8_CF94(ScreenTask *__AXDSPTask) {
    __AXDSPTask->handler_A8 = (u32)fn_8_CF58;
    __AXDSPTask->handler_C4 = (u32)fn_8_CF68;
    __AXDSPTask->handler_CC = (u32)fn_8_CF60;
    __AXDSPTask->handler_AC = (u32)fn_8_CF70;
    __AXDSPTask->flags = __AXDSPTask->flags | 513;
    __AXDSPTask->flags = (__AXDSPTask->flags | 0x200000) | 256;
    __AXDSPTask->flags = __AXDSPTask->flags | 32768;
    __AXDSPTask->flags = __AXDSPTask->flags | 0x1000000;
    fn_1_5370(1, 0);
}

void fn_8_D020(void) {
}

void fn_8_D024(void) {
    lbl_8_bss_544 = 4;
}

#pragma opt_propagation off
void fn_8_D034(void) {
    const char *msgs[6] = {
        "By inputting data with the Paddle lever, view\nchange button and/or start button during the\nran"    "king display, you can sort by best laps,\nmaximum speed and machine type ranking. ",
        "GER", "FRA", "SPA", "ITA",
        "\203u\201[\203X\203g\203{\203^\203\223\202\342\203r\203\205\201[\203`\203F\203\223\203W\203{\203^\203\223\202\310\202\307\202\360\211\237\202\267\202\306\n\203\211\203\223\203L\203\223\203O\202\314\225\134\216\246\202\360\220\330\202\350\221\326\202\246\202\351\202\261\202\306\202\252\202\305\202\253\202\334\202\267\201B",
    };
    s32 n;
    s32 m;
    s32 idx;
    f32 x;
    f64 curve;
    f32 alpha;
    f64 t;
    Color8 c2;

    if (lbl_8_bss_544 == 1) {
        n = lbl_8_data_A0C0 + 1;
        m = n > 36 ? 31 : (n < 31 ? 36 : n);
        lbl_8_bss_540 = m;
        lbl_8_data_A0C0 = m;
        fn_1_3EF8C(6);
        fn_1_3ED8C(0, 3, 1, lbl_8_data_A0C0, 10, 10, 0);
        fn_1_3EB78(0, 0, 0, 0);
        fn_1_3EFF0((u32)fn_8_CF94, 1);
        fn_1_3F02C((u32)fn_8_D020);
        fn_1_3EF08(0);
        fn_1_14A1AC(lbl_1_bss_8E51D);
        fn_1_14BC40();
        fn_1_1554D0();
        fn_1_1555B0(lbl_8_bss_540);
        lbl_8_bss_548 = 1020;
        lbl_8_bss_54C = 0;
        fn_1_47F74(149);
        fn_1_47F74(151);
        fn_1_47F74(152);
    }
    if (lbl_8_bss_544-- > 0) {
        return;
    }
    if (lbl_8_bss_54C == 0 && lbl_8_bss_548 == 989.0) {
        fn_1_A2D84(0xA9121C00);
    }
    if (lbl_8_bss_54C == 0) {
        idx = lbl_8_bss_548;
        curve = idx < 795.0 ? (f32)(idx - 795.0) / 15.0
              : (idx > 975.0 ? (f32)(idx - 975.0) / 15.0 : 0.0);
        x = 320.0 + (640.0 * curve);
        t = (idx < 780.0 || 990.0 < idx) ? 0.0
          : ((795.0 < idx && idx < 975.0) ? 1.0
          : ((780.0 <= idx && idx <= 795.0) ? (f32)(idx - 780.0) / 15.0
          : (f32)(990.0 - idx) / 15.0));
        alpha = t;
        alpha *= alpha;
        fn_1_49410();
        fn_1_495B0(0x80000000);
        fn_1_49590(0.5f);
        fn_1_495C8(9);
        fn_1_496FC(x, 240.0f);
        fn_1_4954C(0.0f);
        if (lbl_801A66B4 == 5) {
            fn_1_4955C(1.0f, 1.0f);
        } else {
            fn_1_4955C(0.8333333f, 0.8333333f);
        }
        fn_1_495A0(alpha);
        fn_1_4D0A0();
        fn_1_49738((u32)fn_1_5233C);
        fn_1_49748(5.0f);
        fn_1_4A0D8(msgs[lbl_801A66B4]);
        {
            Color8 c = { 0xFF, 0xFF, 0xFF, 0x00 };
            c.a = 255.0f * alpha;
            c2 = c;
            fn_1_4D0D4(&c2, 20.0f);
        }
    }
    fn_1_14BCBC(&lbl_8_bss_540, 0);
    /* WARNING: compiler-diff device, not original code (9-bit field view of the pad word: retail keeps the word in r3 and
     * the base in r4; plain shifts, masks, a pointer local and an s16 view all swap them) */
    if (((((Bits *)&lbl_1_bss_9F8[1].pressed.buttons)->a.value >> 3) & 1) || ((lbl_1_bss_9F8[1].pressed.buttons >> 2) & 1) || (lbl_1_bss_9F8[1].pressed.buttons & 1)
        || ((lbl_1_bss_9F8[1].pressed.buttons >> 1) & 1) || ((lbl_1_bss_9F8[0].pressed.buttons >> 11) & 1) || ((lbl_1_bss_9F8[0].pressed.buttons >> 9) & 1)
        || ((lbl_1_bss_9F8[0].pressed.buttons >> 8) & 1)) {
        if (0 == lbl_8_bss_54C) {
            lbl_8_bss_548 += 1800.0;
            lbl_8_bss_54C = 1;
        }
    }
    fn_1_144F40(10, &lbl_8_bss_540);
    if (fn_1_3F038()) {
        lbl_1_bss_96A = 0x9e;
    } else if (lbl_8_bss_548-- < 0) {
        fn_8006CE1C(1.0f);
        fn_1_3F894();
    }
}
#pragma opt_propagation reset

void fn_8_D5F4(void) {
    u32 t2, t3;
    fn_1_48140(149);
    fn_1_48140(152);
    t2 = fn_1_48140(151);
    t3 = fn_1_15555C(t2);
    fn_1_14BD74(t3);
}
