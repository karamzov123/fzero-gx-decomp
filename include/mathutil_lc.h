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
    /* 0x060 */ f32 scratchMtx[3][4];    /* a scratch matrix; toolkit_b.c builds a texture matrix in it */
    /* 0x090 */ uintptr_t mtx_stack_base;          /* matrix stack base (count * 0x30 bytes), set by avsystem.c */
    /* 0x094 */ uintptr_t mtx_stack_ptr;          /* matrix stack pointer, moved by the mathutil.c push/pop kernels */
    /* 0x098 */ u8 quadCorners[0x30];
    /* 0x0C8 */ f32 projection[4][4];    /* projection matrix: C_MTXPerspective / C_MTXOrtho output (sprite.c) */
    /* 0x108 */ u8 unused_after_projection[0x8F];
    /* 0x197 */ u8 projectionKind;          /* projection kind set beside projection (sprite.c) */
    /* 0x198 */ f32 const_zero;
    /* 0x19C */ f32 const_one;
    /* 0x1A0 */ f32 const_half;
    /* 0x1A4 */ f32 const_three_halves;
    /* 0x1A8 */ s32 unread_word;
    /* 0x1AC */ u8 pair_zero_one_x;
    /* 0x1AD */ u8 pair_zero_one_y;
    /* 0x1AE */ u8 pair_one_zero_x;
    /* 0x1AF */ u8 pair_one_zero_y;
    /* 0x1B0 */ u8 unused_tail[0x10];
} MathutilData;                     /* 0x1C0 bytes, LCAlloc'd by avsystem.c */

#define mathutilData ((MathutilData *)LC_BASE)
/* Some callers read or write matrix A in a fixed order; retail keeps that order. */
#define mathutilDataV ((volatile MathutilData *)LC_BASE)  /* volatile: retail access order */

#endif
