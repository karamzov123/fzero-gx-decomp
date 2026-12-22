/* Built with -fp_contract off (TU-wide build setting, MWCC's default; SMB1's game code from the same engine builds this way). */
#include "types.h"
#include "rel/main_rel/bitmap_api.h"
#include "rel/main_rel/sound_se.h"
#include "font.h"

typedef struct { u8 r, g, b, a; } Color8;

/* The work object title_operation_setup_task sets up. */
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

#include "game/mode.h"
#include "game/pad.h"
extern GamePad lbl_1_bss_9F8[4];
extern u8 lbl_1_bss_8E51D;
#include "game/game_main.h"

extern u32 fn_1_D0790(void);
extern u32 fn_1_5370(u32, u32);
extern u32 fn_1_3EB78(u32, uintptr_t, uintptr_t, u32);
extern void fn_1_3ED8C(void *, u8, u8, u8, u8, u8, u32);
extern void fn_1_3EF08(u8);
extern void fn_1_3EF8C(u8);
extern void fn_1_3EFF0(uintptr_t, u8);
extern void fn_1_3F02C(uintptr_t);
extern s32 fn_1_1555B0(s32);
extern void fn_1_14A1AC(u8);
extern void fn_1_14BC40(void);
extern void fn_1_1554D0(void);
extern void fn_1_14BCBC(void *, u32);
extern u32 fn_1_144F40(u32, void *);
extern void fn_1_4D0A0(void);
extern void fn_1_4D0D4(Color8 *, f32);
extern int fn_1_3F038(void);
extern void fn_8006CE1C(f32);
extern void fn_1_3F894(void);
extern void fn_1_15555C(void);
extern void fn_1_14BD74(void);

u8 lbl_8_data_A0C0 = 36;

u8 lbl_8_bss_540 = 0;
s32 lbl_8_bss_544 = 0;
s32 lbl_8_bss_548 = 0;
s32 lbl_8_bss_54C = 0;

int title_operation_task_a8_cb(void) {
    return 0;
}

int title_operation_task_cc_cb(void) {
    return 0;
}

int title_operation_task_c4_cb(void) {
    return 2;
}

s32 title_operation_task_ac_cb(void) {
    fn_1_D0790();
    return 0;
}

void title_operation_setup_task(ScreenTask *task) {
    task->handler_A8 = (u32)title_operation_task_a8_cb;
    task->handler_C4 = (u32)title_operation_task_c4_cb;
    task->handler_CC = (u32)title_operation_task_cc_cb;
    task->handler_AC = (u32)title_operation_task_ac_cb;
    task->flags = task->flags | 513;
    task->flags = (task->flags | 0x200000) | 256;
    task->flags = task->flags | 32768;
    task->flags = task->flags | 0x1000000;
    fn_1_5370(1, 0);
}

void title_operation_task_noop(void) {
}

void title_operation_init(void) {
    lbl_8_bss_544 = 4;
}

void title_operation_update(void) {
    const char *msgs[6] = {
        "By inputting data with the Paddle lever, view\nchange button and/or start button during the\nran"    "king display, you can sort by best laps,\nmaximum speed and machine type ranking. ",
        "GER", "FRA", "SPA", "ITA",
        "\203u\201[\203X\203g\203{\203^\203\223\202\342\203r\203\205\201[\203`\203F\203\223\203W\203{\203^\203\223\202\310\202\307\202\360\211\237\202\267\202\306\n\203\211\203\223\203L\203\223\203O\202\314\225\134\216\246\202\360\220\330\202\350\221\326\202\246\202\351\202\261\202\306\202\252\202\305\202\253\202\334\202\267\201B",
    };
    s32 n;
    s32 m;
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
        fn_1_3EFF0((uintptr_t)title_operation_setup_task, 1);
        fn_1_3F02C((uintptr_t)title_operation_task_noop);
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
        sound_se_play(0xA9121C00);
    }
    if (lbl_8_bss_54C == 0) {
        curve = lbl_8_bss_548 < 795.0 ? (f32)(lbl_8_bss_548 - 795.0) / 15.0
              : (lbl_8_bss_548 > 975.0 ? (f32)(lbl_8_bss_548 - 975.0) / 15.0 : 0.0);
        x = 320.0 + (640.0 * curve);
        t = (lbl_8_bss_548 < 780.0 || 990.0 < lbl_8_bss_548) ? 0.0
          : ((795.0 < lbl_8_bss_548 && lbl_8_bss_548 < 975.0) ? 1.0
          : ((780.0 <= lbl_8_bss_548 && lbl_8_bss_548 <= 795.0) ? (f32)(lbl_8_bss_548 - 780.0) / 15.0
          : (f32)(990.0 - lbl_8_bss_548) / 15.0));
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
        fn_1_49738(fn_1_5233C);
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
    if (PAD_BIT(lbl_1_bss_9F8[1].pressed.buttons, 3) || PAD_BIT(lbl_1_bss_9F8[1].pressed.buttons, 2) || PAD_BIT(lbl_1_bss_9F8[1].pressed.buttons, 0)
        || PAD_BIT(lbl_1_bss_9F8[1].pressed.buttons, 1) || PAD_BIT(lbl_1_bss_9F8[0].pressed.buttons, 11) || PAD_BIT(lbl_1_bss_9F8[0].pressed.buttons, 9)
        || PAD_BIT(lbl_1_bss_9F8[0].pressed.buttons, 8)) {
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

void title_operation_cleanup(void) {
    fn_1_48140(149);
    fn_1_48140(152);
    fn_1_48140(151);
    fn_1_15555C();
    fn_1_14BD74();
}
