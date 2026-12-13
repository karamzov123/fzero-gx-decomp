/* Built with -fp_contract off (TU-wide build setting, MWCC's default; SMB1's game code from the same engine builds this way) */
#include "types.h"
#include "version.h"
#include "dolphin/types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/data/lbl_1_data_2A88.h"
#include "rel/main_rel/data/lbl_1_data_2B80.h"
#include "ppc_intrinsics.h"
#include "dolphin/hw_regs.h"
#include "rel/main_rel/task_manager.h"
#include "rel/main_rel/pad_analog.h"
#include "rel/main_rel/task.h"
#include "rel/main_rel/heap.h"

typedef struct {
    s8 x;
    s8 y;
} StickPoint;

typedef struct InputAxes {
    s8 stickX;
    s8 stickY;
    s8 substickX;
    s8 substickY;
    u8 triggerLeft;
    u8 triggerRight;
    u8 analogA;
    u8 analogB;
} InputAxes;

typedef struct InputPortAxes {
    InputAxes unk_0;
    InputAxes unk_8;
} InputPortAxes;

typedef struct InputPad {
    u16 button;
    s8 stickX;
    s8 stickY;
    s8 substickX;
    s8 substickY;
    u8 triggerLeft;
    u8 triggerRight;
    u8 analogA;
    u8 analogB;
    s8 err;
} InputPad;

typedef struct InputButtons {
    u16 button;
    u16 unk_2;
} InputButtons;

typedef struct InputPortButtons {
    InputButtons unk_0;
    InputButtons unk_4;
    InputButtons unk_8;
    InputButtons unk_C;
    InputButtons unk_10;
} InputPortButtons;

typedef struct InputControl {
    u8 unk_0;
    s8 unk_1;
    s8 unk_2;
    s8 unk_3;
    u8 unk_4;
    u8 unk_5;
} InputControl;

typedef struct Sig_fn_8001CF80_PADStatus {
    u16 button;
    s8 stickX;
    s8 stickY;
    s8 substickX;
    s8 substickY;
    u8 triggerLeft;
    u8 triggerRight;
    u8 analogA;
    u8 analogB;
    s8 err;
} Sig_fn_8001CF80_PADStatus;

struct fn_1_1FE8_Arg1 {
    s8 unk_0; s8 unk_1; s8 unk_2; s8 unk_3;
    u8 unk_4; u8 unk_5; u8 unk_6; u8 unk_7;
};

extern void fn_1_15665C(u32, s32);
extern void fn_1_156730(s32 index);
extern void fn_1_D332C(void *);
extern void fn_80008BA8(void *dst, void *src, u32 size);
extern void PADRead(void *);
extern u32 SIProbe(s32 chan);
extern s32 fn_8006B294(s32 index, u32 *out);
extern void fn_8006B470(void *);
extern u32 fn_80008BEC(void *, u32, u32);
extern BOOL PADRecalibrate(u32 mask);
extern int PADReset(u32 mask);
extern s32 fn_1_3EFA8(void);
extern u8 fn_1_3BB0(u32 arg0);
extern u32 fn_1_1DF0(u16 *state, s8 *values, u32 flags);
extern s8 fn_1_1FE8(u16 *arg0, struct fn_1_1FE8_Arg1 *arg1, u32 arg2, s8 arg3);
extern void fn_1_15659C();
extern void fn_1_1304(Sig_fn_8001CF80_PADStatus *pads);
extern void PADClamp(InputPad *pads);
extern void fn_1_1C00(const u8 *values, u32 flags, u16 *result);
extern s32 fn_1_3FC28(void);
extern void fn_1_21E4(InputAxes *axes);
extern void fn_1_F2820(InputControl *controls, u8 *newly, u8 *previous);
extern void fn_1_2F04(void);
extern s32 fn_1_D357C(void);


/* Owned .rodata, .data, .bss for _prolog_b.c */
typedef struct {
    u16 unk_0;
    u16 unk_2;
    u16 unk_4;
    u16 unk_6;
    u32 unk_8;
    u32 unk_C;
    u32 unk_10;
    u32 unk_14;
    u32 unk_18;
} InputConfig;

const StickPoint lbl_1_rodata_70[8] = {
    { 108, 0 }, { 108, 108 }, { 0, 108 }, { -108, 108 },
    { -108, 0 }, { -108, -108 }, { 0, -108 }, { 108, -108 },
};

const InputConfig lbl_1_rodata_80 = {
    0x0010, 0x0004, 0x0020, 0x8000, 0x00200000, 0x00100000, 0x80000000, 0x80000000, 0x00000800,
};

u8 lbl_1_data_2A40[12] __attribute__((aligned(8))) = {
    0x4FU, 0x56U, 0x45U, 0x52U, 0x54U, 0x41U, 0x4BU, 0x45U, 0x00U, 0x00U, 0x00U, 0x00U
};
char lbl_1_data_2A4C[5] __attribute__((aligned(4))) = "JUMP";
char lbl_1_data_2A54[9] __attribute__((aligned(4))) = "ENEMYHIT";
char lbl_1_data_2A60[8] __attribute__((aligned(8))) = "WALLHIT";
char lbl_1_data_2A68[11] __attribute__((aligned(8))) = "SIDEBYSIDE";
char lbl_1_data_2A74[6] __attribute__((aligned(4))) = "START";
char lbl_1_data_2A7C[5] __attribute__((aligned(4))) = "GOAL";
Data_lbl_1_data_2A88 lbl_1_data_2A88 __attribute__((aligned(8))) = {
    (u8 *)&lbl_1_data_2A40,
    (u8 *)&lbl_1_data_2A4C,
    (u8 *)&lbl_1_data_2A54,
    (u8 *)&lbl_1_data_2A60,
    (u8 *)&lbl_1_data_2A68,
    (u8 *)&lbl_1_data_2A74,
    (u8 *)&lbl_1_data_2A7C,
    (u8 *)"LAP",
    0x00000000U,
    0x00000000U,
    0x00000000U,
    0x00000000U,
    0x00000000U,
    0x00000000U
};

StickPoint lbl_1_data_2AC0[4][8] __attribute__((aligned(8))) = {
    { { 75, 0 }, { 53, 53 }, { 0, 75 }, { -53, 53 }, { -75, 0 }, { -53, -53 }, { 0, -75 }, { 53, -53 } },
    { { 75, 0 }, { 53, 53 }, { 0, 75 }, { -53, 53 }, { -75, 0 }, { -53, -53 }, { 0, -75 }, { 53, -53 } },
    { { 75, 0 }, { 53, 53 }, { 0, 75 }, { -53, 53 }, { -75, 0 }, { -53, -53 }, { 0, -75 }, { 53, -53 } },
    { { 75, 0 }, { 53, 53 }, { 0, 75 }, { -53, 53 }, { -75, 0 }, { -53, -53 }, { 0, -75 }, { 53, -53 } },
};
StickPoint lbl_1_data_2B00[4][8] = {
    { { 75, 0 }, { 53, 53 }, { 0, 75 }, { -53, 53 }, { -75, 0 }, { -53, -53 }, { 0, -75 }, { 53, -53 } },
    { { 75, 0 }, { 53, 53 }, { 0, 75 }, { -53, 53 }, { -75, 0 }, { -53, -53 }, { 0, -75 }, { 53, -53 } },
    { { 75, 0 }, { 53, 53 }, { 0, 75 }, { -53, 53 }, { -75, 0 }, { -53, -53 }, { 0, -75 }, { 53, -53 } },
    { { 75, 0 }, { 53, 53 }, { 0, 75 }, { -53, 53 }, { -75, 0 }, { -53, -53 }, { 0, -75 }, { 53, -53 } },
};
u8 lbl_1_data_2B40[4][2] __attribute__((aligned(8))) = { { 8, 8 }, { 8, 8 }, { 8, 8 }, { 8, 8 } };
u8 lbl_1_data_2B48[4][2] = { { 8, 8 }, { 8, 8 }, { 8, 8 }, { 8, 8 } };
u8 lbl_1_data_2B50[4][2] __attribute__((aligned(8))) = { { 0x78, 0x78 }, { 0x78, 0x78 }, { 0x78, 0x78 }, { 0x78, 0x78 } };
u8 lbl_1_data_2B58[4][2] __attribute__((aligned(8))) = { { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 } };
u8 lbl_1_data_2B60[4] __attribute__((aligned(8))) = { 1, 1, 1, 1 };
u8 lbl_1_data_2B64 __attribute__((aligned(4))) = 1;
u32 lbl_1_data_2B68[4] __attribute__((aligned(8))) = { 0xFFFFFFFFU, 0xFFFFFFFFU, 0xFFFFFFFFU, 0xFFFFFFFFU };
u8 lbl_1_data_2B78[8] __attribute__((aligned(8))) = { 1, 1, 1, 1, 0, 0, 0, 0 };


u32 lbl_1_bss_978 __attribute__((aligned(8))) = 0;
u32 lbl_1_bss_97C = 0;
u32 lbl_1_bss_980[4] __attribute__((aligned(8)));
u16 lbl_1_bss_990[4] __attribute__((aligned(8)));
InputPad lbl_1_bss_998[4];
InputPad lbl_1_bss_9C8[4] __attribute__((aligned(8)));
GamePad lbl_1_bss_9F8[4];
InputPortAxes lbl_1_bss_A48[4];
InputControl lbl_1_bss_A88[4];
u8 lbl_1_bss_AA0[0x150] __attribute__((aligned(8)));
f32 lbl_1_bss_BF0[32];
PadAnalog lbl_1_bss_C70[4];
u8 lbl_1_bss_CC0[4] __attribute__((aligned(8)));
static u8 lbl_1_bss_CC4[0x34];
static u8 lbl_1_bss_CF8[0x30];
static u8 lbl_1_bss_D28[0x30];
InputPortButtons lbl_1_bss_D58 __attribute__((aligned(8)));
static u8 lbl_1_bss_D6C;
u8 lbl_1_bss_D70[8] __attribute__((aligned(8)));


extern const struct fn_1_1304_lbl_1_rodata_9C_pool {
    f32 unk_0;
} lbl_1_rodata_9C;


typedef struct PadSrc {
    u16 button;
    u8 flags;
    u8 b3;
    u8 b4;
    u8 b5;
    u8 b6;
    u8 b7;
    u8 b8;
    s8 err;
} PadSrc;


#define resetBits lbl_1_bss_978
#define recalBits lbl_1_bss_97C
#define siType lbl_1_bss_980
#define heldButtons lbl_1_bss_990
#define padReady lbl_1_data_2B64
#define gbaIds lbl_1_data_2B68
#define gbaStates lbl_1_data_2B78

/* layout primer: touches the .bss objects in retail order */

void fn_1_1304(Sig_fn_8001CF80_PADStatus *pads) {
    s32 i;
    u32 r;
    u32 chan;
    u32 bits;
    u32 t;
    Sig_fn_8001CF80_PADStatus old[4];
    PadSrc src[4];
    u32 lab_t2;

    fn_80008BA8(old, pads, sizeof(old));
    PADRead(pads);

    for (i = 0; i < 4; i++) {
        siType[i] = SIProbe(i);
        switch (siType[i]) {
        case 0x08000000:
            if (gbaIds[i] == -1) {
                fn_8006B294(i, &gbaIds[i]);
                fn_1_15665C(gbaIds[i], i);
                gbaStates[i] = 0;
            }
            break;
        case 0x09000000:
        case 0x88000000:
        case 0x8B100000:
            if (gbaStates[i] != 1) {
                gbaStates[i] = 1;
            }
            break;
        case 0x80:
        case 0x8:
        default:
            if (gbaStates[i] != 0) {
                if (gbaIds[i] != -1) {
                    fn_1_156730(i);
                    gbaIds[i] = -1;
                }
                gbaStates[i] = 0;
            }
            break;
        }
    }

    if (gbaIds[0] != -1 || gbaIds[1] != -1 || gbaIds[2] != -1 || gbaIds[3] != -1) {
        fn_8006B470(src);
        for (i = 0; i < 4; i++) {
            if (src[i].err != -1) {
                if (src[i].flags & 8) {
                    gbaStates[i] = 3;
                } else {
                    gbaStates[i] = 2;
                }
                pads[i].button = src[i].button;
                pads[i].stickX = src[i].b3;
                pads[i].stickY = 0;
                pads[i].substickX = 0;
                pads[i].substickY = 0;
                pads[i].triggerLeft = src[i].b7;
                pads[i].triggerRight = src[i].b8;
                if (src[i].flags & 8) {
                    pads[i].analogA = 0.392156869f * src[i].b4;
                    pads[i].analogB = 0.392156869f * src[i].b5;
                } else {
                    pads[i].analogA = 0;
                    pads[i].analogB = 0;
                }
                pads[i].err = 0;
            }
        }
    }

    for (i = 0; i < 4; i++) {
        if (pads[i].err == -3) {
            if (old[i].err) {
                fn_80008BEC(&pads[i], 0, 12);
            } else {
                lab_t2 = 12;
                fn_80008BA8(&pads[i], &old[i], lab_t2);
            }
        }
    }

    padReady = 1;
    for (i = 0; i < 4; i++) {
        pads[i].button |= heldButtons[i];
        heldButtons[i] = 0;
    }
    for (i = 0; i < 4; i++) {
        if (pads[i].err == -1) {
            resetBits |= 0x80000000 >> i;
        }
    }

    if (recalBits != 0) {
        bits = recalBits;
        while (bits != 0) {
            chan = PPC_CNTLZW(bits);
            if (pads[chan].err) {
                recalBits &= ~(0x80000000 >> chan);
            }
            bits &= ~(0x80000000 >> chan);
        }
        if (recalBits != 0) {
            r = PADRecalibrate(recalBits);
            t = (s32)(-r | r) >> 31;
            r = resetBits | recalBits;
            recalBits = 0;
            resetBits = r & ~t;
        }
    }

    if (resetBits != 0) {
        if (PADReset(resetBits)) {
            recalBits = resetBits;
        }
        resetBits = 0;
    }

    fn_1_D332C(pads);
}

/* Ideal octagonal gate of the control stick. */

void fn_1_17C8(s8 *outX, s8 *outY, StickPoint *gate, u8 *dz) {
    s32 i;
    for (i = 0; i < 8; i++) {
        f32 inv;
        f32 s;
        f32 t;
        s32 j = (i == 7) ? 0 : i + 1;
        f32 x0 = gate[i].x;
        f32 y0 = gate[i].y;
        f32 x1 = gate[j].x;
        f32 y1 = gate[j].y;
        f32 det = x0 * y1 - x1 * y0;
        s32 n;
        s32 neg;
        s32 q;
        s32 c;
        s32 sign;
        if (PPC_FABS(det) < 1.1920928955078125e-07) {
            continue;
        }
        inv = 1.0f / det;
        s = inv * (y1 * *outX - x1 * *outY);
        t = inv * (-y0 * *outX + x0 * *outY);
        if (s < 0.0f || t < 0.0f) {
            continue;
        }
        n = s * lbl_1_rodata_70[i].x + t * lbl_1_rodata_70[j].x;
        neg = (u32)n >> 31;
        q = ((PPC_ABS(n) - dz[0]) * 100) / (100 - dz[0]);
        c = q < 0 ? 0 : (q > 100 ? 100 : q);
        sign = neg ? -1 : 1;
        *outX = sign * c;
        n = s * lbl_1_rodata_70[i].y + t * lbl_1_rodata_70[j].y;
        neg = (u32)n >> 31;
        q = ((PPC_ABS(n) - dz[1]) * 100) / (100 - dz[1]);
        c = q < 0 ? 0 : (q > 100 ? 100 : q);
        sign = neg ? -1 : 1;
        *outY = sign * c;
        return;
    }
}

#define CLAMP(x, l, h) (((x) < (l)) ? (l) : (((x) > (h)) ? (h) : (x)))

s8 fn_1_1ACC(s8 arg0, u8 *arg1, u8 *arg2) {
    s32 val;
    s32 diff;
    BOOL is_neg;
    u32 total;
    s32 res;

    if (arg0 == 0) {
        return 0;
    }

    if (arg0 < 0) {
        val = CLAMP(arg0, -arg1[1], 0);
        if (val >= -arg2[1]) {
            return 0;
        }
        diff = PPC_ABS(val) - arg2[1];
        is_neg = TRUE;
        total = arg1[1] - arg2[1];
    } else {
        val = CLAMP(arg0, 0, arg1[0]);
        if (val <= arg2[0]) {
            return 0;
        }
        diff = val - arg2[0];
        is_neg = FALSE;
        total = arg1[0] - arg2[0];
    }

    res = (s8)((diff * 100.0f) / total);
    if (is_neg) {
        res = -res;
    }
    return res;
}

void fn_1_1C00(const u8 *values, u32 flags, u16 *result) {
    u8 value0;
    u8 value1;
    s32 value2;
    s32 value3;
    u32 mask;
    s32 limit;

    *result = 0;
    mask = flags & 0xffff;

    value0 = values[2];
    value1 = values[3];
    limit = (flags & 1) ? -15 : -20;
    if ((s8)value0 < limit) {
        *result |= 1;
    }

    limit = ((mask >> 1) & 1) ? 15 : 20;
    if ((s8)value0 > limit) {
        *result |= 2;
    }

    limit = ((mask >> 2) & 1) ? -15 : -20;
    if ((s8)value1 < limit) {
        *result |= 4;
    }

    limit = ((mask >> 3) & 1) ? 15 : 20;
    if ((s8)value1 > limit) {
        *result |= 8;
    }

    value0 = values[4];
    value1 = values[5];
    limit = ((mask >> 4) & 1) ? -15 : -20;
    if ((s8)value0 < limit) {
        *result |= 16;
    }

    limit = ((mask >> 5) & 1) ? 15 : 20;
    if ((s8)value0 > limit) {
        *result |= 32;
    }

    limit = ((mask >> 6) & 1) ? -15 : -20;
    if ((s8)value1 < limit) {
        *result |= 64;
    }

    limit = ((mask >> 7) & 1) ? 15 : 20;
    if ((s8)value1 > limit) {
        *result |= 128;
    }

    value2 = values[6];
    value3 = values[7];
    limit = ((mask >> 8) & 1) ? 40 : 80;
    if (value2 > limit) {
        *result |= 256;
    }

    limit = ((mask >> 9) & 1) ? 40 : 80;
    if (value3 > limit) {
        *result |= 512;
    }

    value2 = values[8];
    value3 = values[9];
    limit = ((mask >> 10) & 1) ? 70 : 90;
    if (value2 > limit) {
        *result |= 1024;
    }

    limit = ((mask >> 11) & 1) ? 70 : 90;
    if (value3 > limit) {
        *result |= 2048;
    }
}

u32 fn_1_1DF0(u16 *state, s8 *values, u32 flags) {
    u32 result;
    u32 selected;

    if (flags >> 31) {
        return 0;
    }
    if ((*state & flags & 0xf7f) != 0) {
        return 100;
    }
    selected = flags & 0x00fff000;
    if (selected == 0) {
        return 0;
    }

    result = 0;
    if ((selected >> 12) & 1) {
        if (values[0] < 0 && (u8)result < -values[0]) {
            result = (u8)-values[0];
        }
    }
    if ((selected >> 13) & 1) {
        if (values[0] > 0 && (u8)result < values[0]) {
            result = (u8)values[0];
        }
    }
    if ((selected >> 14) & 1) {
        if (values[1] < 0 && (u8)result < -values[1]) {
            result = (u8)-values[1];
        }
    }
    if ((selected >> 15) & 1) {
        if (values[1] > 0 && (u8)result < values[1]) {
            result = (u8)values[1];
        }
    }
    if ((selected >> 16) & 1) {
        if (values[2] < 0 && (u8)result < -values[2]) {
            result = (u8)-values[2];
        }
    }
    if ((selected >> 17) & 1) {
        if (values[2] > 0 && (u8)result < values[2]) {
            result = (u8)values[2];
        }
    }
    if ((selected >> 18) & 1) {
        if (values[3] < 0 && (u8)result < -values[3]) {
            result = (u8)-values[3];
        }
    }
    if ((selected >> 19) & 1) {
        if (values[3] > 0 && (u8)result < values[3]) {
            result = (u8)values[3];
        }
    }
    if ((selected >> 20) & 1) {
        u32 value = (u8)values[4];
        if ((u8)result < value) {
            result = value;
        }
    }
    if ((selected >> 21) & 1) {
        u32 value = (u8)values[5];
        if ((u8)result < value) {
            result = value;
        }
    }
    if ((selected >> 22) & 1) {
        u32 value = (u8)values[6];
        if ((u8)result < value) {
            result = value;
        }
    }
    if ((selected >> 23) & 1) {
        u32 value = (u8)values[7];
        if ((u8)result < value) {
            result = value;
        }
    }
    return result;
}

#ifndef GAME_MAIN_REL__PROLOG_TYPES_H
#define GAME_MAIN_REL__PROLOG_TYPES_H

#endif  // GAME_MAIN_REL__PROLOG_TYPES_H


const u8 lbl_1_rodata_C4[8] = { 0x1F, 0x1E, 0x1D, 0x1C, 0x16, 0x17, 0x14, 0x15 };

s8 fn_1_1FE8(u16 *arg0, struct fn_1_1FE8_Arg1 *arg1, u32 arg2, s8 arg3) {
    u32 v1 = (u16)arg2;
    s8 v5 = 0;
    u8 *v7;
    u16 v2;
    u32 v6;
    u32 v3;
    s32 v0;
    if ((arg2 >> 15) & 1) return 0;
    v6 = v1 & 15;
    if (v6) {
        v2 = *arg0;
        v3 = PPC_CNTLZW(v6);
        while (v6 != 0) {
            v7 = (u8 *)&lbl_1_rodata_C4[(31-v3)*2];
            if (PPC_RLWNM(v2, (v7[0]+1)&31, 31, 31)) v5 -= 25;
            if (PPC_RLWNM(v2, (v7[1]+1)&31, 31, 31)) v5 += 25;
            v6 &= ~(0x80000000U >> v3);
            v3 = PPC_CNTLZW(v6);
        }
    }
    if (v5 != 0) {
        v0 = arg3 + v5;
        v5 = (v0 < -100) ? -100 : ((v0 > 100) ? 100 : v0);
    }
    v1 = arg2 & 0x3f0;
    if (!v1) return v5;
    if ((v1 >> 4) & 1) { if (v5 < PPC_ABS(arg1->unk_0)) v5 = arg1->unk_0; }
    if ((v1 >> 5) & 1) { if (v5 < PPC_ABS(arg1->unk_1)) v5 = arg1->unk_1; }
    if ((v1 >> 6) & 1) { if (v5 < PPC_ABS(arg1->unk_2)) v5 = arg1->unk_2; }
    if ((v1 >> 7) & 1) { if (v5 < PPC_ABS(arg1->unk_3)) v5 = arg1->unk_3; }
    if ((v1 >> 8) & 1) { if (v5 < PPC_ABS(arg1->unk_5 - arg1->unk_4)) v5 = arg1->unk_5 - arg1->unk_4; }
    if ((v1 >> 9) & 1) { s32 v27 = arg1->unk_6 - arg1->unk_7; if (v5 < PPC_ABS(v27)) v5 = v27; }
    return v5;
}


#define CLAMP(x, l, h) (((x) < (l)) ? (l) : (((x) > (h)) ? (h) : (x)))

struct fn_1_1FE8_Arg1;

/* Ideal octagonal gate of the control stick. */

static const u8 lbl_1_rodata_CC[10][3] = {
    { 1, 0x1F, 0x1E }, { 1, 0x1D, 0x1C }, { 1, 0x16, 0x17 }, { 1, 0x14, 0x15 }, { 0, 0x1F, 0x1E },
    { 0, 0x1D, 0x1C }, { 0, 0x1B, 0x1A }, { 0, 0x19, 0x18 }, { 0, 0x17, 0x16 }, { 0, 0x14, 0x15 },
};


/* REVIEW NOTE: input_update_buttons, is_pressed, input_update_floats and input_update_replay are inferred. Retail inlines
   them, so only their code and the order in which they first use the .bss arrays and the 0.1 constant survive. */

/* per port: the button words and the stick bytes */
static void input_update_buttons(void) {
    InputPad *pad;
    InputPortButtons *buttons;
    InputPortAxes *stick;
    u32 port;

    fn_1_1304((Sig_fn_8001CF80_PADStatus *)lbl_1_bss_998);
    fn_80008BA8(lbl_1_bss_9C8, lbl_1_bss_998, sizeof(lbl_1_bss_9C8));
    PADClamp(lbl_1_bss_998);

    pad = lbl_1_bss_998;
    buttons = ((InputPortButtons *)lbl_1_bss_9F8);
    stick = ((InputPortAxes *)&lbl_1_bss_A48);
    for (port = 0; port < 4; port++) {
        buttons->unk_4 = buttons->unk_0;
        buttons->unk_0.button = pad->button;
        buttons->unk_8.button = buttons->unk_0.button & ~buttons->unk_4.button;
        buttons->unk_C.button = buttons->unk_4.button & ~buttons->unk_0.button;
        fn_1_1C00((const u8 *)pad, buttons->unk_4.unk_2, &buttons->unk_0.unk_2);
        stick->unk_8 = stick->unk_0;
        buttons->unk_8.unk_2 = buttons->unk_0.unk_2 & ~buttons->unk_4.unk_2;
        buttons->unk_C.unk_2 = buttons->unk_4.unk_2 & ~buttons->unk_0.unk_2;
        stick->unk_0.stickX = pad->stickX;
        stick->unk_0.stickY = pad->stickY;
        stick->unk_0.substickX = pad->substickX;
        stick->unk_0.substickY = pad->substickY;
        stick->unk_0.triggerLeft = pad->triggerLeft;
        stick->unk_0.triggerRight = pad->triggerRight;
        stick->unk_0.analogA = pad->analogA;
        stick->unk_0.analogB = pad->analogB;
        pad++;
        buttons++;
        stick++;
    }
}

static inline s8 axis_from_digital(s8 arg0, u8 *arg1, u8 *arg2) {
    s32 val;
    s32 diff;
    BOOL is_neg;
    u32 total;
    s32 res;

    if (arg0 == 0) {
        return 0;
    }

    if (arg0 < 0) {
        val = CLAMP(arg0, -arg1[1], 0);
        if (val >= -arg2[1]) {
            return 0;
        }
        diff = PPC_ABS(val) - arg2[1];
        is_neg = TRUE;
        total = arg1[1] - arg2[1];
    } else {
        val = CLAMP(arg0, 0, arg1[0]);
        if (val <= arg2[0]) {
            return 0;
        }
        diff = val - arg2[0];
        is_neg = FALSE;
        total = arg1[0] - arg2[0];
    }

    res = (s8)((diff * 100.0f) / total);
    if (is_neg) {
        res = -res;
    }
    return res;
}

static inline void stick_to_gate(s8 *outX, s8 *outY, StickPoint *gate, u8 *dz) {
    s32 i;
    for (i = 0; i < 8; i++) {
        f32 inv;
        f32 s;
        f32 t;
        s32 j = (i == 7) ? 0 : i + 1;
        f32 x0 = gate[i].x;
        f32 y0 = gate[i].y;
        f32 x1 = gate[j].x;
        f32 y1 = gate[j].y;
        f32 det = x0 * y1 - x1 * y0;
        s32 n;
        s32 neg;
        s32 q;
        s32 c;
        s32 sign;
        if (PPC_FABS(det) < 1.1920928955078125e-07) {
            continue;
        }
        inv = 1.0f / det;
        s = inv * (y1 * *outX - x1 * *outY);
        t = inv * (-y0 * *outX + x0 * *outY);
        if (s < 0.0f || t < 0.0f) {
            continue;
        }
        n = s * lbl_1_rodata_70[i].x + t * lbl_1_rodata_70[j].x;
        neg = (u32)n >> 31;
        q = ((PPC_ABS(n) - dz[0]) * 100) / (100 - dz[0]);
        c = q < 0 ? 0 : (q > 100 ? 100 : q);
        sign = neg ? -1 : 1;
        *outX = sign * c;
        n = s * lbl_1_rodata_70[i].y + t * lbl_1_rodata_70[j].y;
        neg = (u32)n >> 31;
        q = ((PPC_ABS(n) - dz[1]) * 100) / (100 - dz[1]);
        c = q < 0 ? 0 : (q > 100 ? 100 : q);
        sign = neg ? -1 : 1;
        *outY = sign * c;
        return;
    }
}

static inline BOOL button_held(u16 *state, u32 flags) {
    u32 selected;
    u16 analog;
    BOOL held;

    if (flags >> 31) {
        return FALSE;
    }
    if ((state[0] & flags & 0xf7f) != 0) {
        held = TRUE;
    } else {
        selected = flags & 0x00fff000;
        analog = state[1];
        if (selected == 0) {
            held = FALSE;
        } else if (analog & (selected >> 12)) {
            held = TRUE;
        } else {
            held = FALSE;
        }
    }
    return held;
}

static inline s32 button_direction(u16 *state, u16 flags) {
    const u8 *e;
    u16 v;
    u32 bits;
    u32 n;
    s32 dir = 0;

    if ((flags >> 15) & 1) {
        return 0;
    }
    bits = flags;
    n = PPC_CNTLZW(bits);
    while (bits != 0) {
        e = lbl_1_rodata_CC[31 - n];
        if (e[0] == 0) {
            v = state[1];
        } else {
            v = state[0];
        }
        if (PPC_RLWNM(v, (e[1] + 1) & 31, 31, 31)) {
            dir--;
        }
        if (PPC_RLWNM(v, (e[2] + 1) & 31, 31, 31)) {
            dir++;
        }
        bits &= ~(0x80000000 >> n);
        n = PPC_CNTLZW(bits);
    }
    if (dir < 0) {
        return -1;
    }
    if (dir > 0) {
        return 1;
    }
    return 0;
}

static BOOL is_pressed(u8 a) {
    return a > 0.1;
}

static inline BOOL button_combo(u16 *state, InputAxes *axes, u16 flags) {
    u16 v;
    u32 bits;
    u32 n;
    const u8 *e;

    if ((flags >> 15) & 1) {
        return FALSE;
    }
    bits = flags & 0xf;
    if (bits != 0) {
        v = state[0];
        n = PPC_CNTLZW(bits);
        while (bits != 0) {
            e = &lbl_1_rodata_C4[(31 - n) * 2];
            if (PPC_RLWNM(v, (e[0] + 1) & 31, 31, 31) && PPC_RLWNM(v, (e[1] + 1) & 31, 31, 31)) {
                return TRUE;
            }
            bits &= ~(0x80000000 >> n);
            n = PPC_CNTLZW(bits);
        }
    }
    bits = flags & 0x3f0;
    if (bits == 0) {
        return FALSE;
    }
    if (((bits >> 4) & 1) || ((bits >> 5) & 1) || ((bits >> 6) & 1) || ((bits >> 7) & 1)) {
        return FALSE;
    }
    if ((bits >> 8) & 1) {
        if (is_pressed(axes->triggerRight) && is_pressed(axes->triggerLeft)) {
            return TRUE;
        }
    }
    if ((bits >> 9) & 1) {
        if (is_pressed(axes->analogA) && is_pressed(axes->analogB)) {
            return TRUE;
        }
    }
    return FALSE;
}

/* WARNING: compiler-diff device, not original code: retail .rodata 0xF0 holds 0.1 (f64), which no
   surviving function loads; the original most likely had a helper here that mwld stripped. */

void fn_1_21E4(InputAxes *axes) {
    u32 i;
    InputPortButtons *buttons;
    InputAxes *out;
    InputControl *control;
    InputPad *pad;
    const InputConfig *cfg;
    s32 dir;

    if (fn_1_3EFA8() != 0) {
        return;
    }
    out = axes;
    pad = lbl_1_bss_9C8;
    buttons = ((InputPortButtons *)lbl_1_bss_9F8);
    control = ((InputControl *)&lbl_1_bss_A88);
    for (i = 0; i < 4; i++, pad++, buttons++, control++, out++) {
        if (pad->err == -1) {
            fn_80008BEC(control, 0, sizeof(InputControl));
            fn_80008BEC(out, 0, sizeof(InputAxes));
            continue;
        }
        out->triggerLeft = CLAMP(pad->triggerLeft - 16, 0, 184) * 0.54347825f;
        out->triggerRight = CLAMP(pad->triggerRight - 16, 0, 184) * 0.54347825f;
        if (lbl_1_data_2B78[i] == 2 || lbl_1_data_2B78[i] == 3) {
            out->stickX = axis_from_digital(pad->stickX, lbl_1_data_2B50[i], lbl_1_data_2B58[i]);
            out->stickY = 0;
            out->substickX = 0;
            out->substickY = 0;
        } else {
            out->stickX = pad->stickX;
            out->stickY = pad->stickY;
            out->substickX = pad->substickX;
            out->substickY = pad->substickY;
            stick_to_gate(&out->stickX, &out->stickY, lbl_1_data_2AC0[i], lbl_1_data_2B40[i]);
            stick_to_gate(&out->substickX, &out->substickY, lbl_1_data_2B00[i], lbl_1_data_2B48[i]);
        }
        out->analogA = pad->analogA;
        out->analogB = pad->analogB;
        switch (fn_1_3BB0(i)) {
        default:
            cfg = &((InputConfig (*)[3])lbl_1_bss_AA0)[i][0];
            break;
        case 2:
            cfg = &((InputConfig (*)[3])lbl_1_bss_AA0)[i][1];
            break;
        case 3:
            cfg = &((InputConfig (*)[3])lbl_1_bss_AA0)[i][2];
            break;
        case 4:
            cfg = &lbl_1_rodata_80;
            break;
        }
        control->unk_4 = fn_1_1DF0(&buttons->unk_0.button, (s8 *)out, cfg->unk_8);
        control->unk_5 = fn_1_1DF0(&buttons->unk_0.button, (s8 *)out, cfg->unk_C);
        control->unk_1 = fn_1_1FE8(&buttons->unk_0.button, (struct fn_1_1FE8_Arg1 *)out, cfg->unk_0, control->unk_1);
        control->unk_3 = fn_1_1FE8(&buttons->unk_0.button, (struct fn_1_1FE8_Arg1 *)out, cfg->unk_2, control->unk_3);
        control->unk_2 = fn_1_1FE8(&buttons->unk_0.button, (struct fn_1_1FE8_Arg1 *)out, cfg->unk_4, control->unk_2);
        control->unk_0 = 0;
        if (button_held(&buttons->unk_0.button, cfg->unk_10)) {
            control->unk_0 |= 0x80;
        }
        if (button_held(&buttons->unk_0.button, cfg->unk_14)) {
            control->unk_0 |= 0x20;
        }
        if (button_held(&buttons->unk_0.button, cfg->unk_18)) {
            control->unk_0 |= 0x40;
        }
        dir = button_direction(&buttons->unk_0.button, cfg->unk_6);
        if (dir > 0) {
            control->unk_0 |= 0x01;
        }
        if (dir < 0) {
            control->unk_0 |= 0x02;
        }
        if (button_combo(&buttons->unk_0.button, out, cfg->unk_2)) {
            control->unk_0 |= 0x10;
        }
    }
}

typedef signed char s8;


typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
u8 pad0[10];
s8 state;
u8 padB;
} Fn1_2F04_Slot;
typedef struct {
u16 enable0;
u16 enable1;
u16 pad4;
u16 pad6;
u16 held0;
u16 held1;
u16 padC;
u16 padE;
u16 out0;
u16 out1;
} Fn1_2F04_Bits;
typedef struct InputAxisFloats {
    f32 value[8];
} InputAxisFloats;

/* per port: the record bytes and the stick values as floats */
static void input_update_floats(InputAxes *src, InputPad *pad) {
    InputControl *control;
    InputAxisFloats *axis;
    PadAnalog *value;
    u32 port;

    control = ((InputControl *)&lbl_1_bss_A88);
    axis = (InputAxisFloats *)lbl_1_bss_BF0;
    value = lbl_1_bss_C70;
    for (port = 0; port < 4; port++) {
        value->steer = control->unk_1 / 100.0f;
        value->accel = control->unk_2 / 100.0f;
        value->brake = control->unk_3 / 100.0f;
        value->pitch = control->unk_4 / 100.0f;
        value->side = control->unk_5 / 100.0f;
        if (pad->err == -1) {
            fn_80008BEC(axis, 0, sizeof(InputAxisFloats));
        } else {
            axis->value[0] = src->stickX / 100.0f;
            axis->value[1] = src->stickY / 100.0f;
            axis->value[2] = src->substickX / 100.0f;
            axis->value[3] = src->substickY / 100.0f;
            axis->value[4] = src->triggerLeft / 100.0f;
            axis->value[5] = src->triggerRight / 100.0f;
            axis->value[6] = src->analogA / 100.0f;
            axis->value[7] = src->analogB / 100.0f;
        }
        pad++;
        src++;
        control++;
        axis++;
        value++;
    }
}

/* the replay hook records the records or, during playback, overwrites them */
static void input_update_replay(void) {
    if (fn_1_3FC28()) {
        fn_1_F2820(((InputControl *)&lbl_1_bss_A88), lbl_1_bss_CC0, &lbl_1_bss_7EFD8.unk_20);
    }
}

/* bit n of a mask word, as a rotate-and-mask */
/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */


void fn_1_2F04(void) {
/* one-member carriers: each address is a single CSE'd materialisation */
struct { Fn1_2F04_Slot *value; } slot;
struct { u8 *value; } timer0;
struct { u8 *value; } timer1;
struct { u8 *value; } level_p;
struct { u8 *value; } mode;
Fn1_2F04_Bits *bits;
s8 *axes;
u32 i;
u8 *t;
s32 j;
u32 sh;
s32 held;
u8 *t2;
u8 *lv;
u32 mask;
s32 k;
s32 held2;
u8 cur;
s32 sh2;
u8 old;
u8 level;
bits = (Fn1_2F04_Bits *)(lbl_1_bss_9F8);
axes = (s8 *)(&lbl_1_bss_A48);
slot.value = (Fn1_2F04_Slot *)(&lbl_1_bss_9C8);
timer0.value = ((void *)lbl_1_bss_CC4);
timer1.value = ((void *)lbl_1_bss_CF8);
level_p.value = ((void *)lbl_1_bss_D28);
mode.value = lbl_1_data_2B78;
for (i = 0; i < 4; i++) {
if (slot.value->state == -1) {
fn_80008BEC(bits, 0, 20);
} else {
t = timer0.value;
for (j = 0; j < 13; t++, j++) {
sh = 31 - j;
if (sh == 24) {
continue;
}
if (PPC_RLWNM(bits->held0, (32 - j) & 31, 31, 31) ) {
*t = 0;
held = 1;
} else {
held = 0;
if (*t != 0) {
(*t)--;
}
}
if (*t != 0 || !PPC_RLWNM(bits->enable0, (32 - j) & 31, 31, 31) ) {
bits->out0 &= ~(0x80000000 >> sh);
} else {
if (held) {
*t = 20;
} else {
*t = 4;
}
bits->out0 |= 0x80000000 >> sh;
}
}
t2 = timer1.value;
lv = level_p.value;
for (k = 0; k < 12; t2++, lv++, k++) {
if (PPC_RLWNM(bits->held1, (32 - k) & 31, 31, 31) ) {
*t2 = 0;
held2 = 1;
} else {
held2 = 0;
if (*t2 != 0) {
(*t2)--;
}
}
sh2 = 31 - k;
mask = 0x80000000 >> sh2;
bits->out1 &= ~mask;
cur = *t2;
if (cur == 0 && PPC_RLWNM(bits->enable1, (32 - k) & 31, 31, 31) ) {
old = *lv;
switch (sh2) {
case 31:
case 30:
level = PPC_ABS(axes[0]);
break;
case 29:
case 28:
level = PPC_ABS(axes[1]);
break;
case 27:
case 26:
level = PPC_ABS(axes[2]);
break;
case 25:
case 24:
level = PPC_ABS(axes[3]);
break;
default:
level = 72;
break;
}
*lv = level;
if (held2) {
*t2 = 20;
} else if (level >= 30 && level >= old) {
if (*mode.value == 1) {
*t2 = (level * -4 + 340) / 13;
} else {
*t2 = (level * -17 + 1350) / 42;
}
} else {
continue;
}
bits->out1 |= mask;
}
}
}
slot.value++;
timer0.value += 13;
timer1.value += 12;
level_p.value += 12;
mode.value++;
bits++;
axes += 16;
}
}


void fn_1_3238(void) {
    u8 *p_lbl_1_bss_978;
    u32 t9;
    p_lbl_1_bss_978 = (u8 *)&lbl_1_bss_978;
    fn_80008BEC((p_lbl_1_bss_978 + 80), 0, 48);
    fn_80008BEC((p_lbl_1_bss_978 + 32), 0, 48);
    fn_80008BEC((p_lbl_1_bss_978 + 128), 0, 80);
    fn_80008BEC((p_lbl_1_bss_978 + 208), 0, 64);
    fn_80008BEC((p_lbl_1_bss_978 + 272), 0, 24);
    fn_80008BEC((p_lbl_1_bss_978 + 840), 0, 4);
    fn_80008BEC((p_lbl_1_bss_978 + 844), 0, 52);
    fn_80008BEC((p_lbl_1_bss_978 + 896), 0, 48);
    fn_80008BEC((p_lbl_1_bss_978 + 944), 0, 48);
    t9 = fn_80008BEC((p_lbl_1_bss_978 + 24), 0, 8);
    fn_1_15659C(t9);
}


/* one pad as PADRead returns it (PADStatus) */

/* one button word pair: the pad's buttons and the word fn_1_1C00 derives from the pad */

/* .bss 0x9F8[port]: held, previous, pressed (held & ~previous), released (previous & ~held) */

/* the pad's stick, trigger and analog bytes */

/* .bss 0xA48[port] */

/* .bss 0xA88[port]: the 6-byte control record */

/* .bss 0xBF0[port]: the eight stick and trigger values as floats */


/* the retail TU's .bss objects this function uses, at their retail offsets, so MWCC addresses them off one section base */


void fn_1_3308(void) {
    u8 previous[4];
    InputAxes axes[4];
    u8 *prev;
    InputPad *raw;

    input_update_buttons();

    /* replay mode (rule flag 0x00800000), not paused: the replay keeps last frame's request bits */
    if (fn_1_3FC28() && !fn_1_3EFA8()) {
        InputControl *control;
        u32 port;

        control = ((InputControl *)&lbl_1_bss_A88);
        for (port = 0; port < 4; port++) {
            (&lbl_1_bss_7EFD8.unk_20)[port] = control->unk_0;
            control++;
        }
    }
    /* each record's request bits before fn_1_21E4 rebuilds the records */
    prev = previous;
    previous[0] = ((InputControl *)&lbl_1_bss_A88)[0].unk_0;
    previous[1] = ((InputControl *)&lbl_1_bss_A88)[1].unk_0;
    previous[2] = ((InputControl *)&lbl_1_bss_A88)[2].unk_0;
    previous[3] = ((InputControl *)&lbl_1_bss_A88)[3].unk_0;
    fn_1_21E4(axes);
    input_update_replay();

    raw = lbl_1_bss_9C8;
    input_update_floats(axes, raw);

    /* request bits 0x04/0x08: final two control channels past 0.97; .bss 0xCC0[port]: bits newly set */
    {
        u32 port;
        u8 *newly;
        InputControl *control;
        PadAnalog *value;

        control = ((InputControl *)&lbl_1_bss_A88);
        newly = lbl_1_bss_CC0;
        value = lbl_1_bss_C70;
        for (port = 0; port < 4; port++, control++) {
            if (value->pitch > 0.97) {
                control->unk_0 |= 0x04;
            } else {
                control->unk_0 &= ~0x04;
            }
            if (value->side > 0.97) {
                control->unk_0 |= 0x08;
            } else {
                control->unk_0 &= ~0x08;
            }
            *newly = control->unk_0 & ~*prev;
            value++;
            prev++;
            newly++;
        }
    }

    fn_1_2F04();

    /* .bss 0xD58: every connected port's button words ORed */
    fn_80008BEC((&lbl_1_bss_D58), 0, sizeof(InputPortButtons));
    {
        InputPortButtons *buttons;
        u32 port;
        u32 k;

        buttons = ((InputPortButtons *)lbl_1_bss_9F8);
        for (port = 0; port < 4; port++) {
            if (raw->err != -1) {
                /* held, previous, pressed, released, unk_10 */
                for (k = 0; k < 5; k++) {
                    ((&lbl_1_bss_D58.unk_0))[k].button |= (&buttons->unk_0)[k].button;
                    ((&lbl_1_bss_D58.unk_0))[k].unk_2 |= (&buttons->unk_0)[k].unk_2;
                }
            }
            raw++;
            buttons++;
        }
    }
}


struct fn_1_3920_lbl_1_bss_978 {
    u8 pad_0[8];
    u32 probe[4];
    u16 merged[4];
    u8 pad_20[0x3F4 - 0x20];
    u8 unk_3F4;
};

struct fn_1_3920_In {
    u16 val;
    u8 pad[7];
    u8 flag;
};

struct fn_1_3920_Out {
    u16 val;
    u8 pad[8];
    u8 flag;
};


/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */


void fn_1_3920(void) {
    u8 flag;
    u32 *q;
    u32 i;
    struct fn_1_3920_Out out[4];
    struct fn_1_3920_In in[4];

    
    flag = lbl_1_data_2B64;
    if (fn_1_D357C() == 0) {
        lbl_1_data_2B64 = 0;
        if (flag != 0) {
            lbl_1_bss_D6C = 0;
        } else if (lbl_1_bss_D6C < 4) {
            lbl_1_bss_D6C = lbl_1_bss_D6C + 1;
        } else {
            PADRead(out);
            i = 0;
            q = lbl_1_bss_980;
            do {
                *q = SIProbe(i);
                i++;
                q++;
            } while (i < 4);
            if (lbl_1_data_2B68[0] + 0x10000 != 0xffff
                    || lbl_1_data_2B68[1] + 0x10000 != 0xffff
                    || lbl_1_data_2B68[2] + 0x10000 != 0xffff
                    || lbl_1_data_2B68[3] + 0x10000 != 0xffff) {
                fn_8006B470(in);
                for (i = 0; i < 4; i++) {
                    if ((s8)in[i].flag != -1) {
                        out[i].val = in[i].val;
                        out[i].flag = 0;
                    }
                }
            }
            for (i = 0; i < 4; i++) {
                if ((s8)out[i].flag == -3) {
                    out[i].val = 0;
                }
            }
            {
                u16 *m = lbl_1_bss_990;
                m[0] |= out[0].val;
                m[1] |= out[1].val;
                m[2] |= out[2].val;
                m[3] |= out[3].val;
            }
            fn_1_D332C((u16 *)out);
        }
    }
}

const u8 lbl_1_rodata_108[88] __attribute__((aligned(8))) = {
    0x00, 0x10, 0x01, 0x00, 0x00, 0x20, 0x00, 0x02,
    0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x02, 0x00,
    0x00, 0x00, 0x04, 0x00, 0x00, 0x00, 0x00, 0x10,
    0x00, 0x00, 0x08, 0x00, 0x00, 0x10, 0x01, 0x00,
    0x00, 0x02, 0x00,
#if VERSION == VERSION_JPN
    0x08,
#else
    0x01,
#endif
    0x00, 0x00, 0x01, 0x00,
    0x00, 0x00, 0x02, 0x00, 0x80, 0x00, 0x00, 0x00,
    0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0x00,
    0x00, 0x10, 0x01, 0x00, 0x00, 0x02, 0x00, 0x08,
    0x00, 0x40, 0x00, 0x00, 0x00, 0x80, 0x00, 0x00,
    0x80, 0x00, 0x00, 0x00, 0x80, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00,
};

void fn_1_3B34(void) {
    u32 i;

    fn_80008BEC(lbl_1_bss_AA0, 0, 0x150);
    i = 0;
    do {
        fn_80008BA8(lbl_1_bss_AA0 + i * 0x54, (void *)lbl_1_rodata_108, 0x54);
        i++;
    } while (i < 4);
}

u8 fn_1_3BB0(u32 arg0) {
    return *((u8 *)&lbl_1_data_2B78 + arg0);
}

void fn_1_3BC0(void) {
    lbl_1_bss_990[0] = 0;
    lbl_1_bss_990[1] = 0;
    lbl_1_bss_990[2] = 0;
    lbl_1_bss_990[3] = 0;
}
