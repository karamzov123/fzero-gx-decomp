#include "types.h"

/* car_test_b.c: course fog state update (main.rel, one translation unit) */

typedef struct FogEntry {
    s8 type;
    u8 pad_1[3];
    f32 start;
    f32 end;
    u8 r;
    u8 g;
    u8 b;
    s8 enabled;
    s32 unk_10;
    s32 unk_14;
} FogEntry;

typedef struct FogState {
    s8 type;
    u8 pad_1[3];
    f32 start;
    f32 end;
    u8 r;
    u8 g;
    u8 b;
    s8 enabled;
    u8 pad_10[0x1C];
} FogState;

typedef struct FogColor {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} FogColor;

extern u32 lbl_1_bss_3BE0;
extern FogEntry lbl_1_bss_6D620[13];

extern u32 fn_1_5910(void);
extern void fn_1_5634C(u32);
extern void fn_1_5635C(s32, f32, f32);
extern void fn_1_56374(u8, u8, u8);
extern void fn_80071ED4(s32, f32, f32);
extern void fn_80072014(void *);
extern void fn_800720B0(s32);

void fn_1_7EB0C(void);

u8 lbl_1_bss_6D7F0;
FogState lbl_1_bss_6D7F4;

void fn_1_7E8F4(void) {
    lbl_1_bss_6D7F0 = 0;
    if (lbl_1_bss_3BE0 != 0) {
        lbl_1_bss_6D7F4.enabled = (lbl_1_bss_6D620[0].enabled != 0 || lbl_1_bss_6D620[0].unk_10 < 0x20) != 0;
        lbl_1_bss_6D7F4.type = lbl_1_bss_6D620[0].type;
        lbl_1_bss_6D7F4.start = lbl_1_bss_6D620[0].start;
        lbl_1_bss_6D7F4.end = lbl_1_bss_6D620[0].end;
        lbl_1_bss_6D7F4.r = lbl_1_bss_6D620[0].r;
        lbl_1_bss_6D7F4.g = lbl_1_bss_6D620[0].g;
        lbl_1_bss_6D7F4.b = lbl_1_bss_6D620[0].b;
    } else {
        lbl_1_bss_6D7F4.enabled = 0;
        lbl_1_bss_6D7F4.type = 5;
        lbl_1_bss_6D7F4.start = 0.0f;
        lbl_1_bss_6D7F4.end = 100.0f;
        lbl_1_bss_6D7F4.r = 0;
        lbl_1_bss_6D7F4.g = 0;
        lbl_1_bss_6D7F4.b = 0;
    }
}

void fn_1_7E9C4(void) {
    if (lbl_1_bss_3BE0 != 0 && (s8)lbl_1_bss_6D7F0 == 0) {
        u32 idx = fn_1_5910();

        lbl_1_bss_6D7F4.enabled = (lbl_1_bss_6D620[idx].enabled != 0 || lbl_1_bss_6D620[idx].unk_10 < 0x20) != 0;
        lbl_1_bss_6D7F4.type = lbl_1_bss_6D620[idx].type;
        lbl_1_bss_6D7F4.start = lbl_1_bss_6D620[idx].start;
        lbl_1_bss_6D7F4.end = lbl_1_bss_6D620[idx].end;
        lbl_1_bss_6D7F4.r = lbl_1_bss_6D620[idx].r;
        lbl_1_bss_6D7F4.g = lbl_1_bss_6D620[idx].g;
        lbl_1_bss_6D7F4.b = lbl_1_bss_6D620[idx].b;
    }

    fn_1_5634C(lbl_1_bss_6D7F4.enabled);
    if (lbl_1_bss_6D7F4.enabled != 0) {
        fn_1_5635C(lbl_1_bss_6D7F4.type, lbl_1_bss_6D7F4.start, lbl_1_bss_6D7F4.end);
        fn_1_56374(lbl_1_bss_6D7F4.r, lbl_1_bss_6D7F4.g, lbl_1_bss_6D7F4.b);
    }
    fn_1_7EB0C();
}

void fn_1_7EAE8(void) {
    fn_1_5634C(0);
}

void fn_1_7EB0C(void) {
    FogColor color;
    FogColor copy;

    color.r = lbl_1_bss_6D7F4.r;
    color.g = lbl_1_bss_6D7F4.g;
    color.b = lbl_1_bss_6D7F4.b;
    if (lbl_1_bss_6D7F4.enabled != 0) {
        fn_80071ED4(lbl_1_bss_6D7F4.type, lbl_1_bss_6D7F4.start, lbl_1_bss_6D7F4.end);
        copy = color;
        fn_80072014(&copy);
        fn_800720B0(1);
    } else {
        fn_800720B0(0);
    }
}
