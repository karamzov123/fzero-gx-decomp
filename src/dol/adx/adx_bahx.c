#include "types.h"


/* --- dol/ADXB_ExecOneAhx.c --- */
typedef u32 (*fn_800433A4_Fn0)(u32);

fn_800433A4_Fn0 lbl_8017A280;

void ADXB_ExecOneAhx(uintptr_t arg0) {
    lbl_8017A280(arg0);
}

/* --- dol/ADXB_SetAhxDecSmpl.c --- */
struct fn_800433D0_Arg0 {
    u8 pad_0[0xB4];
    s32 unk_B4;
    s32 unk_B8;
};

void ADXB_SetAhxDecSmpl(struct fn_800433D0_Arg0 *arg0, s32 value) {
    arg0->unk_B4 = value;
    arg0->unk_B8 = value / 96;
}

/* --- dol/ADXB_SetAhxInSj.c --- */
/* --- dol/ADXB_SetAhxInSj.c --- */
typedef u32 (*fn_800433F4_Fn0)(u32, u32);

fn_800433F4_Fn0 lbl_8017A284;

struct fn_800433F4_Arg0 {
    u8 pad_0[0xB0];
    u32 unk_B0;
};

void ADXB_SetAhxInSj(struct fn_800433F4_Arg0 *arg0, u32 arg1) {
    u32 unk_1;

    unk_1 = arg0->unk_B0;
    if (unk_1 != 0) {
        lbl_8017A284(unk_1, arg1);
    }
}
