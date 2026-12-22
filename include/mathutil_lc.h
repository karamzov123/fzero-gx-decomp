#ifndef MATHUTIL_LC_H
#define MATHUTIL_LC_H

#include "types.h"
#include "dolphin/hw_regs.h"

/* The engine math library keeps its working matrix A at the start of the Gekko locked cache
   (LC_BASE), with matrix B after it: the layout of SMB1's struct MathutilData. A port points
   these at an ordinary buffer. */
typedef struct MathutilData {
    /* 0x000 */ f32 mtxA[3][4];
    /* 0x030 */ f32 mtxB[3][4];
    /* 0x060 */ f32 unk_60[3][4];    /* a third matrix: loaded by lbl_8006DB74, stored by lbl_8006DFC4 */
    /* 0x090 */ uintptr_t unk_90;          /* matrix stack base (count * 0x30 bytes), set by avsystem.c */
    /* 0x094 */ uintptr_t unk_94;          /* matrix stack pointer, moved by the mathutil.c push/pop kernels */
    /* 0x098 */ u8 unk_98[0x30];
    /* 0x0C8 */ f32 unk_c8[4][4];    /* projection matrix: C_MTXPerspective / C_MTXOrtho output (sprite.c) */
    /* 0x108 */ u8 unk_108[0x8F];
    /* 0x197 */ u8 unk_197;          /* projection kind set beside unk_c8 (sprite.c) */
    /* 0x198 */ f32 unk_198;
    /* 0x19C */ f32 unk_19c;
    /* 0x1A0 */ f32 unk_1a0;
    /* 0x1A4 */ f32 unk_1a4;
    /* 0x1A8 */ s32 unk_1a8;
    /* 0x1AC */ u8 unk_1ac;
    /* 0x1AD */ u8 unk_1ad;
    /* 0x1AE */ u8 unk_1ae;
    /* 0x1AF */ u8 unk_1af;
    /* 0x1B0 */ u8 unk_1b0[0x10];
} MathutilData;                     /* 0x1C0 bytes, LCAlloc'd by avsystem.c */

#define mathutilData ((MathutilData *)LC_BASE)
/* Some callers read or write matrix A in a fixed order; retail keeps that order. */
#define mathutilDataV ((volatile MathutilData *)LC_BASE)  /* volatile: retail access order */

#endif
