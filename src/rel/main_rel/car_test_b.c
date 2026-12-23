#include "types.h"
#include "game/fog_channel.h"
#include "rel/main_rel/camera_view.h"
#include "dol/gxutil.h"

/* car_test_b.c: course fog state update (main.rel, one translation unit) */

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

struct CourseFile;
extern struct CourseFile *lbl_1_bss_3BE0;

#ifdef __MWERKS__
extern void fn_1_5634C(u32);
extern void fn_1_5635C(s32, f32, f32);
#else
extern void fn_1_5634C(u8);
extern void fn_1_5635C(u8, f32, f32);
#endif
extern void fn_1_56374(u8, u8, u8);
extern void fn_80071ED4(f32 arg0, f32 arg1, s32 arg2);
extern void fn_80072014(FogColor color);
void FogApply(void);

u8 lbl_1_bss_6D7F0;
FogState lbl_1_bss_6D7F4;

void FogInit(void) {
    lbl_1_bss_6D7F0 = 0;
    if (lbl_1_bss_3BE0 != 0) {
        lbl_1_bss_6D7F4.enabled = (lbl_1_bss_6D620[0].key.enabled != 0 || lbl_1_bss_6D620[0].key.unk_10 < 0x20) != 0;
        lbl_1_bss_6D7F4.type = lbl_1_bss_6D620[0].key.type;
        lbl_1_bss_6D7F4.start = lbl_1_bss_6D620[0].key.start;
        lbl_1_bss_6D7F4.end = lbl_1_bss_6D620[0].key.end;
        lbl_1_bss_6D7F4.r = lbl_1_bss_6D620[0].key.r;
        lbl_1_bss_6D7F4.g = lbl_1_bss_6D620[0].key.g;
        lbl_1_bss_6D7F4.b = lbl_1_bss_6D620[0].key.b;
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

void FogMain(void) {
    if (lbl_1_bss_3BE0 != 0 && (s8)lbl_1_bss_6D7F0 == 0) {
        u32 idx = fn_1_5910();

        lbl_1_bss_6D7F4.enabled = (lbl_1_bss_6D620[idx].key.enabled != 0 || lbl_1_bss_6D620[idx].key.unk_10 < 0x20) != 0;
        lbl_1_bss_6D7F4.type = lbl_1_bss_6D620[idx].key.type;
        lbl_1_bss_6D7F4.start = lbl_1_bss_6D620[idx].key.start;
        lbl_1_bss_6D7F4.end = lbl_1_bss_6D620[idx].key.end;
        lbl_1_bss_6D7F4.r = lbl_1_bss_6D620[idx].key.r;
        lbl_1_bss_6D7F4.g = lbl_1_bss_6D620[idx].key.g;
        lbl_1_bss_6D7F4.b = lbl_1_bss_6D620[idx].key.b;
    }

    fn_1_5634C(lbl_1_bss_6D7F4.enabled);
    if (lbl_1_bss_6D7F4.enabled != 0) {
        fn_1_5635C(lbl_1_bss_6D7F4.type, lbl_1_bss_6D7F4.start, lbl_1_bss_6D7F4.end);
        fn_1_56374(lbl_1_bss_6D7F4.r, lbl_1_bss_6D7F4.g, lbl_1_bss_6D7F4.b);
    }
    FogApply();
}

void FogOff(void) {
    fn_1_5634C(0);
}

void FogApply(void) {
    FogColor color;
    FogColor copy;

    color.r = lbl_1_bss_6D7F4.r;
    color.g = lbl_1_bss_6D7F4.g;
    color.b = lbl_1_bss_6D7F4.b;
    if (lbl_1_bss_6D7F4.enabled != 0) {
        fn_80071ED4(lbl_1_bss_6D7F4.start, lbl_1_bss_6D7F4.end, lbl_1_bss_6D7F4.type);
        copy = color;
        fn_80072014(copy);
        fn_800720B0(1);
    } else {
        fn_800720B0(0);
    }
}
