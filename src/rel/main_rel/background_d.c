#include "types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/background.h"

#include "dolphin/hw_regs.h"
#include "dolphin/hw_regs.h"

/* begin game/main_rel/background_types.h (deltawave784/fzgx, CC0) */
#ifndef GAME_MAIN_REL_BACKGROUND_TYPES_H
#define GAME_MAIN_REL_BACKGROUND_TYPES_H

// Types (and the externs that name them) of background.c, hoisted out of its prologue so that
// a block can compile standalone and under the prologue. Hand-owned (librarian).


typedef struct {
    s32 type;     /* 0: constant, 1: linear, else: hermite */
    f32 time;
    f32 value;
    f32 tanIn;
    f32 tanOut;
} CurveKey;


#endif  // GAME_MAIN_REL_BACKGROUND_TYPES_H

/* end game/main_rel/background_types.h */

typedef struct {
    u8 r, g, b, a;
} BgColor;

typedef struct {
    u8 unk_0[0xC];
    f32 size;
    s16 rotZ;
    u16 flags;
    BgColor color;
} BgSprite;

extern u32 lbl_801A6D00;
extern s32 fn_1_54E34(void *arg0, f32 arg1);
extern void fn_800724C8(void);
extern void fn_8007245C(u32 value);
extern void lbl_8006DAEC(void);
extern void lbl_8006D758(void);
extern u32 GXLoadPosMtxImm(u32, u32);
extern void lbl_8006DB30(void);
/* The color is passed by value: MWCC copies it to the stack and passes the copy's address. */
extern void fn_800736C0();
extern void fn_8003462C(u32 arg0, u32 arg1, u32 arg2);
extern void lbl_8006E1D8(void *, f32, f32, f32);
extern void mathutil_mtxA_rotate_z(s32);
extern void lbl_8006E0A4(void *);
extern u32 lbl_8006D7B0(void);

/* GX write-gather FIFO: every store is a hardware write, so it must not be merged or dropped. */
#define BG_FIFO (*(volatile f32 *)GX_FIFO_BASE)

void fn_1_9E608(s32 count, BgSprite *list) {
    BgSprite *sprites;
    s32 remaining;
    f32 v[4][3];
    BgColor col;
    s32 i;
    BgSprite *start;
    BgSprite *last;
    BgSprite *s;
    s32 visible;
    s32 n;
    f32 neg;
    f32 size;

    s = list;
    visible = 0;
    for (i = count; i > 0; i--, s++) {
        if (fn_1_54E34(s, s->size) != 0) {
            visible++;
            s->flags &= ~1;
        } else {
            s->flags |= 1;
        }
    }
    if (visible == 0) {
        return;
    }

    fn_800724C8();
    fn_8007245C(0x2200);
    lbl_8006DAEC();
    lbl_8006D758();
    GXLoadPosMtxImm(lbl_801A6D00, 0);
    lbl_8006DB30();

    sprites = list;
    remaining = count;
    while (remaining > 0) {
        while (remaining > 0) {
            if (!(sprites->flags & 1)) {
                break;
            }
            remaining--;
            sprites++;
        }
        if (remaining == 0) {
            return;
        }
        col = sprites->color;
        fn_800736C0(0, col);
        fn_8003462C(0x90, 0, 8);
        start = sprites;
        remaining--;
        sprites++;
        for (i = 0; i < 8; i++) {
            BG_FIFO = 0.0f;
            BG_FIFO = 0.0f;
            BG_FIFO = 0.0f;
            BG_FIFO = 0.0f;
            BG_FIFO = 0.0f;
        }
        n = 1;
        while (remaining > 0) {
            if (!(sprites->flags & 1)) {
                if (col.r != sprites->color.r || col.g != sprites->color.g ||
                    col.b != sprites->color.b || col.a != sprites->color.a) {
                    remaining++;
                    last = sprites - 1;
                    break;
                }
                n++;
            }
            remaining--;
            sprites++;
        }
        fn_8003462C(0x80, 0, (u16)(n * 4));
        sprites = start;
        while (n > 0) {
            if (!(sprites->flags & 1)) {
                size = sprites->size;
                neg = -size;
                lbl_8006DAEC();
                lbl_8006E0A4(sprites);
                lbl_8006D7B0();
                if (sprites->rotZ != 0) {
                    mathutil_mtxA_rotate_z(sprites->rotZ);
                }
                lbl_8006E1D8(v[0], neg, neg, 0.0f);
                lbl_8006E1D8(v[1], size, neg, 0.0f);
                lbl_8006E1D8(v[2], size, size, 0.0f);
                lbl_8006E1D8(v[3], neg, size, 0.0f);
                lbl_8006DB30();
                n--;
                BG_FIFO = v[0][0];
                BG_FIFO = v[0][1];
                BG_FIFO = v[0][2];
                BG_FIFO = 0.0f;
                BG_FIFO = 0.0f;
                BG_FIFO = v[1][0];
                BG_FIFO = v[1][1];
                BG_FIFO = v[1][2];
                BG_FIFO = 1.0f;
                BG_FIFO = 0.0f;
                BG_FIFO = v[2][0];
                BG_FIFO = v[2][1];
                BG_FIFO = v[2][2];
                BG_FIFO = 1.0f;
                BG_FIFO = 1.0f;
                BG_FIFO = v[3][0];
                BG_FIFO = v[3][1];
                BG_FIFO = v[3][2];
                BG_FIFO = 0.0f;
                BG_FIFO = 1.0f;
            }
            sprites++;
        }
        remaining--;
        sprites = last + 1;
    }
}

typedef struct {
    u8 pad_0[0xC];
    f32 unk_C;
    s16 unk_10;
    u16 unk_12;
    u32 unk_14;
} Obj_1_9EA94_Target;

extern s32 fn_1_54E34(void *, f32);
extern void fn_800724C8(void);
extern void fn_8007245C(u32);
extern void lbl_8006DAEC(void);
extern void lbl_8006D758(void);
extern u32 GXLoadPosMtxImm(u32, u32);
extern u32 lbl_801A6D00;
extern void lbl_8006DB30(void);
extern void fn_800736C0();
extern void fn_8003462C(u32, u32, u32);
extern void lbl_8006E0A4(void *);
extern void mathutil_mtxA_rotate_z(s32);
extern void lbl_8006E1D8(void *, f32, f32, f32);

#pragma opt_propagation off
void fn_1_9EA94(Obj_1_9EA94_Target *arg0) {
    u32 v0;
    f32 v3;
    f32 v2;
    void * lab_t0_2;
    f32 loc_30[3];
    f32 loc_24[3];
    f32 loc_18[3];
    f32 loc_C[3];
    u32 loc_8;
    void * lab_t0;

    if (fn_1_54E34(arg0, arg0->unk_C) == 0) {
        arg0->unk_12 |= 1;
        return;
    }
    arg0->unk_12 &= 0xFFFE;
    fn_800724C8();
    fn_8007245C(0x2200);
    lbl_8006DAEC();
    lbl_8006D758();
    GXLoadPosMtxImm(lbl_801A6D00, 0);
    lbl_8006DB30();
    loc_8 = arg0->unk_14;
    fn_800736C0(0, &loc_8);
    fn_8003462C(0x90, 0, 8);
    v0 = 0x80;
    *(volatile f32 *)((u8 *)0xCC010000 + -32768) = 0.0f;  /* fzgx-allow: A1,A2 unnamed OS/hardware memory */
    *(volatile f32 *)((u8 *)0xCC010000 + -32768) = 0.0f;  /* fzgx-allow: A1,A2 unnamed OS/hardware memory */
    *(volatile f32 *)((u8 *)0xCC010000 + -32768) = 0.0f;  /* fzgx-allow: A1,A2 unnamed OS/hardware memory */
    *(volatile f32 *)((u8 *)0xCC010000 + -32768) = 0.0f;  /* fzgx-allow: A1,A2 unnamed OS/hardware memory */
    *(volatile f32 *)((u8 *)0xCC010000 + -32768) = 0.0f;  /* fzgx-allow: A1,A2 unnamed OS/hardware memory */
    *(volatile f32 *)((u8 *)0xCC010000 + -32768) = 0.0f;  /* fzgx-allow: A1,A2 unnamed OS/hardware memory */
    *(volatile f32 *)((u8 *)0xCC010000 + -32768) = 0.0f;  /* fzgx-allow: A1,A2 unnamed OS/hardware memory */
    *(volatile f32 *)((u8 *)0xCC010000 + -32768) = 0.0f;  /* fzgx-allow: A1,A2 unnamed OS/hardware memory */
    *(volatile f32 *)((u8 *)0xCC010000 + -32768) = 0.0f;  /* fzgx-allow: A1,A2 unnamed OS/hardware memory */
    *(volatile f32 *)((u8 *)0xCC010000 + -32768) = 0.0f;  /* fzgx-allow: A1,A2 unnamed OS/hardware memory */
    *(volatile f32 *)((u8 *)0xCC010000 + -32768) = 0.0f;  /* fzgx-allow: A1,A2 unnamed OS/hardware memory */
    *(volatile f32 *)((u8 *)0xCC010000 + -32768) = 0.0f;  /* fzgx-allow: A1,A2 unnamed OS/hardware memory */
    *(volatile f32 *)((u8 *)0xCC010000 + -32768) = 0.0f;  /* fzgx-allow: A1,A2 unnamed OS/hardware memory */
    *(volatile f32 *)((u8 *)0xCC010000 + -32768) = 0.0f;  /* fzgx-allow: A1,A2 unnamed OS/hardware memory */
    *(volatile f32 *)((u8 *)0xCC010000 + -32768) = 0.0f;  /* fzgx-allow: A1,A2 unnamed OS/hardware memory */
    *(volatile f32 *)((u8 *)0xCC010000 + -32768) = 0.0f;  /* fzgx-allow: A1,A2 unnamed OS/hardware memory */
    *(volatile f32 *)((u8 *)0xCC010000 + -32768) = 0.0f;  /* fzgx-allow: A1,A2 unnamed OS/hardware memory */
    *(volatile f32 *)((u8 *)0xCC010000 + -32768) = 0.0f;  /* fzgx-allow: A1,A2 unnamed OS/hardware memory */
    *(volatile f32 *)((u8 *)0xCC010000 + -32768) = 0.0f;  /* fzgx-allow: A1,A2 unnamed OS/hardware memory */
    *(volatile f32 *)((u8 *)0xCC010000 + -32768) = 0.0f;  /* fzgx-allow: A1,A2 unnamed OS/hardware memory */
    *(volatile f32 *)((u8 *)0xCC010000 + -32768) = 0.0f;  /* fzgx-allow: A1,A2 unnamed OS/hardware memory */
    *(volatile f32 *)((u8 *)0xCC010000 + -32768) = 0.0f;  /* fzgx-allow: A1,A2 unnamed OS/hardware memory */
    *(volatile f32 *)((u8 *)0xCC010000 + -32768) = 0.0f;  /* fzgx-allow: A1,A2 unnamed OS/hardware memory */
    *(volatile f32 *)((u8 *)0xCC010000 + -32768) = 0.0f;  /* fzgx-allow: A1,A2 unnamed OS/hardware memory */
    *(volatile f32 *)((u8 *)0xCC010000 + -32768) = 0.0f;  /* fzgx-allow: A1,A2 unnamed OS/hardware memory */
    *(volatile f32 *)((u8 *)0xCC010000 + -32768) = 0.0f;  /* fzgx-allow: A1,A2 unnamed OS/hardware memory */
    *(volatile f32 *)((u8 *)0xCC010000 + -32768) = 0.0f;  /* fzgx-allow: A1,A2 unnamed OS/hardware memory */
    *(volatile f32 *)((u8 *)0xCC010000 + -32768) = 0.0f;  /* fzgx-allow: A1,A2 unnamed OS/hardware memory */
    *(volatile f32 *)((u8 *)0xCC010000 + -32768) = 0.0f;  /* fzgx-allow: A1,A2 unnamed OS/hardware memory */
    *(volatile f32 *)((u8 *)0xCC010000 + -32768) = 0.0f;  /* fzgx-allow: A1,A2 unnamed OS/hardware memory */
    *(volatile f32 *)((u8 *)0xCC010000 + -32768) = 0.0f;  /* fzgx-allow: A1,A2 unnamed OS/hardware memory */
    *(volatile f32 *)((u8 *)0xCC010000 + -32768) = 0.0f;  /* fzgx-allow: A1,A2 unnamed OS/hardware memory */
    *(volatile f32 *)((u8 *)0xCC010000 + -32768) = 0.0f;  /* fzgx-allow: A1,A2 unnamed OS/hardware memory */
    *(volatile f32 *)((u8 *)0xCC010000 + -32768) = 0.0f;  /* fzgx-allow: A1,A2 unnamed OS/hardware memory */
    *(volatile f32 *)((u8 *)0xCC010000 + -32768) = 0.0f;  /* fzgx-allow: A1,A2 unnamed OS/hardware memory */
    *(volatile f32 *)((u8 *)0xCC010000 + -32768) = 0.0f;  /* fzgx-allow: A1,A2 unnamed OS/hardware memory */
    *(volatile f32 *)((u8 *)0xCC010000 + -32768) = 0.0f;  /* fzgx-allow: A1,A2 unnamed OS/hardware memory */
    *(volatile f32 *)((u8 *)0xCC010000 + -32768) = 0.0f;  /* fzgx-allow: A1,A2 unnamed OS/hardware memory */
    *(volatile f32 *)((u8 *)0xCC010000 + -32768) = 0.0f;  /* fzgx-allow: A1,A2 unnamed OS/hardware memory */
    *(volatile f32 *)((u8 *)0xCC010000 + -32768) = 0.0f;  /* fzgx-allow: A1,A2 unnamed OS/hardware memory */
    fn_8003462C(v0, 0, 4);
    v2 = arg0->unk_C;
    v3 = -v2;
    lbl_8006DAEC();
    lbl_8006E0A4(arg0);
    if (arg0->unk_10 != 0) {
        mathutil_mtxA_rotate_z(arg0->unk_10);
    }
    lbl_8006E1D8((lab_t0 = loc_C), v3, v3, 0.0f);
    lab_t0 = loc_18;
    lbl_8006E1D8(lab_t0, v2, v3, 0.0f);
    lab_t0_2 = loc_24;
    lbl_8006E1D8(lab_t0_2, v2, v2, 0.0f);
    lab_t0_2 = loc_30;
    lbl_8006E1D8(lab_t0_2, v3, v2, 0.0f);
    lbl_8006DB30();
    *(volatile f32 *)((u8 *)0xCC010000 + -32768) = loc_C[0];  /* fzgx-allow: A1,A2 unnamed OS/hardware memory */
    *(volatile f32 *)((u8 *)0xCC010000 + -32768) = loc_C[1];  /* fzgx-allow: A1,A2 unnamed OS/hardware memory */
    *(volatile f32 *)((u8 *)0xCC010000 + -32768) = loc_C[2];  /* fzgx-allow: A1,A2 unnamed OS/hardware memory */
    *(volatile f32 *)((u8 *)0xCC010000 + -32768) = 0.0f;  /* fzgx-allow: A1,A2 unnamed OS/hardware memory */
    *(volatile f32 *)((u8 *)0xCC010000 + -32768) = 0.0f;  /* fzgx-allow: A1,A2 unnamed OS/hardware memory */
    *(volatile f32 *)((u8 *)0xCC010000 + -32768) = loc_18[0];  /* fzgx-allow: A1,A2 unnamed OS/hardware memory */
    *(volatile f32 *)((u8 *)0xCC010000 + -32768) = loc_18[1];  /* fzgx-allow: A1,A2 unnamed OS/hardware memory */
    *(volatile f32 *)((u8 *)0xCC010000 + -32768) = loc_18[2];  /* fzgx-allow: A1,A2 unnamed OS/hardware memory */
    *(volatile f32 *)((u8 *)0xCC010000 + -32768) = 1.0f;  /* fzgx-allow: A1,A2 unnamed OS/hardware memory */
    *(volatile f32 *)((u8 *)0xCC010000 + -32768) = 0.0f;  /* fzgx-allow: A1,A2 unnamed OS/hardware memory */
    *(volatile f32 *)((u8 *)0xCC010000 + -32768) = loc_24[0];  /* fzgx-allow: A1,A2 unnamed OS/hardware memory */
    *(volatile f32 *)((u8 *)0xCC010000 + -32768) = loc_24[1];  /* fzgx-allow: A1,A2 unnamed OS/hardware memory */
    *(volatile f32 *)((u8 *)0xCC010000 + -32768) = loc_24[2];  /* fzgx-allow: A1,A2 unnamed OS/hardware memory */
    *(volatile f32 *)((u8 *)0xCC010000 + -32768) = 1.0f;  /* fzgx-allow: A1,A2 unnamed OS/hardware memory */
    *(volatile f32 *)((u8 *)0xCC010000 + -32768) = 1.0f;  /* fzgx-allow: A1,A2 unnamed OS/hardware memory */
    *(volatile f32 *)((u8 *)0xCC010000 + -32768) = loc_30[0];  /* fzgx-allow: A1,A2 unnamed OS/hardware memory */
    *(volatile f32 *)((u8 *)0xCC010000 + -32768) = loc_30[1];  /* fzgx-allow: A1,A2 unnamed OS/hardware memory */
    *(volatile f32 *)((u8 *)0xCC010000 + -32768) = loc_30[2];  /* fzgx-allow: A1,A2 unnamed OS/hardware memory */
    *(volatile f32 *)((u8 *)0xCC010000 + -32768) = 0.0f;  /* fzgx-allow: A1,A2 unnamed OS/hardware memory */
    *(volatile f32 *)((u8 *)0xCC010000 + -32768) = 1.0f;  /* fzgx-allow: A1,A2 unnamed OS/hardware memory */
}
#pragma opt_propagation reset

typedef volatile const f32 OrderedFifoConst; /* Reload before each ordered FIFO write. */
#include "dolphin/hw_regs.h"
#include "types.h"
#include "dolphin/types.h"

extern u32 lbl_801A6D00;
extern s32 fn_1_54E34(void *, f32);
extern void fn_800724C8(void);
extern void fn_8007245C(u32);
extern void lbl_8006DAEC(void);
extern void lbl_8006D758(void);
extern u32 GXLoadPosMtxImm(u32, u32);
extern void lbl_8006DB30(void);
extern void fn_800736C0();
extern void fn_8003462C(u32, u32, u32);
extern void lbl_8006DFC4(void *);
extern void lbl_8006E1D8(void *, f32, f32, f32);

extern vu32 __DIRegs[];

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

#include "rel/main_rel/background.h"

/* fzgx-allow: A1 GX FIFO write port; retail materialises it as lis 0xcc01/stfs -0x8000 */
#define FIFO(v) (*(volatile f32 *)(GX_FIFO_BASE + 0x0) = (v)) /* Hardware access must remain ordered. */

void fn_1_9EDE8(BackgroundQuad *arg0) {
    Vec3 pos;
    u32 z;
    Vec3 vtx[4];
    f32 radius;
    struct { f32 value; } neg;

    pos.x = arg0->mtx[0][3];
    pos.y = arg0->mtx[1][3];
    pos.z = arg0->mtx[2][3];
    if (arg0->flags & 2) {
        radius = arg0->height;
    } else {
        radius = arg0->width;
    }
    if (!(arg0->flags & 4) && fn_1_54E34(&pos, radius) == 0) {
        arg0->flags |= 1;
        return;
    }
    arg0->flags &= ~1;
    fn_800724C8();
    fn_8007245C(0x2200);
    lbl_8006DAEC();
    lbl_8006D758();
    GXLoadPosMtxImm(lbl_801A6D00, 0);
    lbl_8006DB30();
    z = arg0->color.word;
    fn_800736C0(0, &z);
    fn_8003462C(0x90, 0, 8);
    FIFO(0.0f);
    FIFO(0.0f);
    FIFO(0.0f);
    FIFO(0.0f);
    FIFO(0.0f);
    FIFO(0.0f);
    FIFO(0.0f);
    FIFO(0.0f);
    FIFO(0.0f);
    FIFO(0.0f);
    FIFO(0.0f);
    FIFO(0.0f);
    FIFO(0.0f);
    FIFO(0.0f);
    FIFO(0.0f);
    FIFO(0.0f);
    FIFO(0.0f);
    FIFO(0.0f);
    FIFO(0.0f);
    FIFO(0.0f);
    FIFO(0.0f);
    FIFO(0.0f);
    FIFO(0.0f);
    FIFO(0.0f);
    FIFO(0.0f);
    FIFO(0.0f);
    FIFO(0.0f);
    FIFO(0.0f);
    FIFO(0.0f);
    FIFO(0.0f);
    FIFO(0.0f);
    FIFO(0.0f);
    FIFO(0.0f);
    FIFO(0.0f);
    FIFO(0.0f);
    FIFO(0.0f);
    FIFO(0.0f);
    FIFO(0.0f);
    FIFO(0.0f);
    FIFO(0.0f);
    fn_8003462C(0x80, 0, 4);
    radius = *(f32 *)arg0;
    neg.value = -radius;
    lbl_8006DAEC();
    lbl_8006DFC4((void *)((u8 *)arg0 + 8));
    lbl_8006E1D8((void *)&vtx[0], neg.value, neg.value, 0.0f);
    lbl_8006E1D8((void *)&vtx[1], radius, neg.value, 0.0f);
    lbl_8006E1D8((void *)&vtx[2], radius, radius, 0.0f);
    lbl_8006E1D8((void *)&vtx[3], neg.value, radius, 0.0f);
    lbl_8006DB30();
    FIFO(vtx[0].x);
    FIFO(vtx[0].y);
    FIFO(vtx[0].z);
    FIFO(0.0f);
    FIFO(0.0f);
    FIFO(vtx[1].x);
    FIFO(vtx[1].y);
    FIFO(vtx[1].z);
    FIFO(1.0f);
    FIFO(0.0f);
    FIFO(vtx[2].x);
    FIFO(vtx[2].y);
    FIFO(vtx[2].z);
    FIFO(1.0f);
    FIFO(1.0f);
    FIFO(vtx[3].x);
    FIFO(vtx[3].y);
    FIFO(vtx[3].z);
    FIFO(0.0f);
    FIFO(1.0f);
}

typedef struct { f32 x, y, z, w; } Vec4;

struct fn_1_9F164_Arg0 {
    f32 unk_0;
    f32 unk_4;
    Vec4 unk_8[3];
    u32 unk_38;
    u32 unk_3C;
};

#include "dolphin/hw_regs.h"
#define XF_PUT(v) (*(volatile f32 *)GX_FIFO_BASE = (f32)(v))  /* volatile: hardware port */

extern s32 fn_1_54E34(void *, f32);
extern void fn_800736C0();
extern void fn_8003462C(u32, u32, u32);
extern void lbl_8006DAEC(void);
extern void lbl_8006DFC4(void *);
extern void lbl_8006E1D8(void *, f32, f32, f32);
extern void lbl_8006DB30(void);

#pragma opt_propagation off
void fn_1_9F164(struct fn_1_9F164_Arg0 *arg0, f32 arg1) {
    u32 v0;
    f32 v1;
    f32 v5;
    f32 v4;
    f32 loc_3C[3];
    f32 loc_30[3];
    f32 loc_24[3];
    f32 loc_18[3];
    f32 loc_C[3];
    u32 loc_8;
    void * lab_t0;
    loc_C[0] = arg0->unk_8[0].w;
    loc_C[1] = arg0->unk_8[1].w;
    loc_C[2] = arg0->unk_8[2].w;
    v0 = arg0->unk_38;
    if ((v0 & 0x2) != 0) {
        v1 = arg0->unk_4;
    } else {
        v1 = arg0->unk_0;
    }
    if ((v0 & 0x4) == 0 && fn_1_54E34(loc_C, v1) == 0) {
        arg0->unk_38 |= 1;
    } else {
        arg0->unk_38 &= ~1;
        loc_8 = arg0->unk_3C;
        fn_800736C0(0, &loc_8);
        fn_8003462C(0x90, 0, 8);
        XF_PUT(0.0f); XF_PUT(0.0f); XF_PUT(0.0f); XF_PUT(0.0f);
        XF_PUT(0.0f); XF_PUT(0.0f); XF_PUT(0.0f); XF_PUT(0.0f);
        XF_PUT(0.0f); XF_PUT(0.0f); XF_PUT(0.0f); XF_PUT(0.0f);
        XF_PUT(0.0f); XF_PUT(0.0f); XF_PUT(0.0f); XF_PUT(0.0f);
        XF_PUT(0.0f); XF_PUT(0.0f); XF_PUT(0.0f); XF_PUT(0.0f);
        XF_PUT(0.0f); XF_PUT(0.0f); XF_PUT(0.0f); XF_PUT(0.0f);
        XF_PUT(0.0f); XF_PUT(0.0f); XF_PUT(0.0f); XF_PUT(0.0f);
        XF_PUT(0.0f); XF_PUT(0.0f); XF_PUT(0.0f); XF_PUT(0.0f);
        XF_PUT(0.0f); XF_PUT(0.0f); XF_PUT(0.0f); XF_PUT(0.0f);
        XF_PUT(0.0f); XF_PUT(0.0f); XF_PUT(0.0f); XF_PUT(0.0f);
        fn_8003462C(0x80, 0, 4);
        v4 = arg0->unk_0;
        v5 = -v4;
        lbl_8006DAEC();
        lbl_8006DFC4(&arg0->unk_8[0]);
        lbl_8006E1D8((lab_t0 = loc_18), v5, v5, 0.0f);
        lab_t0 = loc_24;
        lbl_8006E1D8(lab_t0, v4, v5, 0.0f);
        lab_t0 = loc_30;
        lbl_8006E1D8(lab_t0, v4, v4, 0.0f);
        lab_t0 = loc_3C;
        lbl_8006E1D8(lab_t0, v5, v4, 0.0f);
        lbl_8006DB30();
        XF_PUT(loc_18[0]);
        XF_PUT(loc_18[1]);
        XF_PUT(loc_18[2]);
        XF_PUT(0.0f);
        XF_PUT(0.0f);
        XF_PUT(loc_24[0]);
        XF_PUT(loc_24[1]);
        XF_PUT(loc_24[2]);
        XF_PUT(1.0f);
        XF_PUT(0.0f);
        XF_PUT(loc_30[0]);
        XF_PUT(loc_30[1]);
        XF_PUT(loc_30[2]);
        XF_PUT(1.0f);
        XF_PUT(1.0f);
        XF_PUT(loc_3C[0]);
        XF_PUT(loc_3C[1]);
        XF_PUT(loc_3C[2]);
        XF_PUT(0.0f);
        XF_PUT(1.0f);
    }
}
#pragma opt_propagation reset

#include "dolphin/gx.h"

/* Game code writes the pipe through a pointer, which can alias other memory (as in title's
   fn_8_C7B0): the named GXWGFifo object would let the compiler keep reloaded values in registers. */
#define GX_PIPE (*(volatile PPCWGPipe *)GX_FIFO_BASE)  /* volatile: hardware port */
#define GXPosition3f32(x, y, z) (GX_PIPE.f32 = (x), GX_PIPE.f32 = (y), GX_PIPE.f32 = (z))
#define GXTexCoord2f32(s, t) (GX_PIPE.f32 = (s), GX_PIPE.f32 = (t))

struct fn_1_9F4B4_Arg0 {
    u8 pad_0[0xC];
    f32 unk_C;
    s16 unk_10;
    u16 unk_12;
    u32 unk_14;
};

extern s32 fn_1_54E34(void *, f32);
extern void mathutil_mtxA_rotate_z(s32);
extern void fn_8003462C(u32, u32, u32);
extern void fn_800736C0();
extern void lbl_8006DAEC(void);
extern void lbl_8006DB30(void);
extern void lbl_8006E0A4(void *);
extern void lbl_8006E1D8(void *, f32, f32, f32);

#pragma opt_propagation off
void fn_1_9F4B4(struct fn_1_9F4B4_Arg0 *arg0) {
    f32 loc_30[3];
    f32 loc_24[3];
    f32 loc_18[3];
    f32 loc_C[3];
    u32 loc_8;
    struct { f32 value; } f31;
    struct { f32 value; } f30;
    void *lab_t0;
    void *lab_t0_;
    void *lab_t0__;

    if (fn_1_54E34(arg0, arg0->unk_C) == 0) {
        arg0->unk_12 |= 1;
    } else {
        arg0->unk_12 &= 0xFFFE;
        loc_8 = arg0->unk_14;
        fn_800736C0(0, &loc_8);
        fn_8003462C(0x90, 0, 8);
        *(volatile f32 *)((u8 *)0xCC010000 + -32768) = 0.0f;  /* fzgx-allow: A1,A2 unnamed OS/hardware memory */
        *(volatile f32 *)((u8 *)0xCC010000 + -32768) = 0.0f;  /* fzgx-allow: A1,A2 unnamed OS/hardware memory */
        *(volatile f32 *)((u8 *)0xCC010000 + -32768) = 0.0f;  /* fzgx-allow: A1,A2 unnamed OS/hardware memory */
        *(volatile f32 *)((u8 *)0xCC010000 + -32768) = 0.0f;  /* fzgx-allow: A1,A2 unnamed OS/hardware memory */
        *(volatile f32 *)((u8 *)0xCC010000 + -32768) = 0.0f;  /* fzgx-allow: A1,A2 unnamed OS/hardware memory */
        *(volatile f32 *)((u8 *)0xCC010000 + -32768) = 0.0f;  /* fzgx-allow: A1,A2 unnamed OS/hardware memory */
        *(volatile f32 *)((u8 *)0xCC010000 + -32768) = 0.0f;  /* fzgx-allow: A1,A2 unnamed OS/hardware memory */
        *(volatile f32 *)((u8 *)0xCC010000 + -32768) = 0.0f;  /* fzgx-allow: A1,A2 unnamed OS/hardware memory */
        *(volatile f32 *)((u8 *)0xCC010000 + -32768) = 0.0f;  /* fzgx-allow: A1,A2 unnamed OS/hardware memory */
        *(volatile f32 *)((u8 *)0xCC010000 + -32768) = 0.0f;  /* fzgx-allow: A1,A2 unnamed OS/hardware memory */
        *(volatile f32 *)((u8 *)0xCC010000 + -32768) = (0.0f);  /* fzgx-allow: A1,A2 unnamed OS/hardware memory */
        *(volatile f32 *)((u8 *)0xCC010000 + -32768) = 0.0f;  /* fzgx-allow: A1,A2 unnamed OS/hardware memory */
        *(volatile f32 *)((u8 *)0xCC010000 + -32768) = 0.0f;  /* fzgx-allow: A1,A2 unnamed OS/hardware memory */
        *(volatile f32 *)((u8 *)0xCC010000 + -32768) = 0.0f;  /* fzgx-allow: A1,A2 unnamed OS/hardware memory */
        *(volatile f32 *)((u8 *)0xCC010000 + -32768) = 0.0f;  /* fzgx-allow: A1,A2 unnamed OS/hardware memory */
        *(volatile f32 *)((u8 *)0xCC010000 + -32768) = 0.0f;  /* fzgx-allow: A1,A2 unnamed OS/hardware memory */
        *(volatile f32 *)((u8 *)0xCC010000 + -32768) = 0.0f;  /* fzgx-allow: A1,A2 unnamed OS/hardware memory */
        *(volatile f32 *)((u8 *)0xCC010000 + -32768) = 0.0f;  /* fzgx-allow: A1,A2 unnamed OS/hardware memory */
        *(volatile f32 *)((u8 *)0xCC010000 + -32768) = 0.0f;  /* fzgx-allow: A1,A2 unnamed OS/hardware memory */
        *(volatile f32 *)((u8 *)0xCC010000 + -32768) = 0.0f;  /* fzgx-allow: A1,A2 unnamed OS/hardware memory */
        *(volatile f32 *)((u8 *)0xCC010000 + -32768) = 0.0f;  /* fzgx-allow: A1,A2 unnamed OS/hardware memory */
        *(volatile f32 *)((u8 *)0xCC010000 + -32768) = 0.0f;  /* fzgx-allow: A1,A2 unnamed OS/hardware memory */
        *(volatile f32 *)((u8 *)0xCC010000 + -32768) = 0.0f;  /* fzgx-allow: A1,A2 unnamed OS/hardware memory */
        *(volatile f32 *)((u8 *)0xCC010000 + -32768) = 0.0f;  /* fzgx-allow: A1,A2 unnamed OS/hardware memory */
        *(volatile f32 *)((u8 *)0xCC010000 + -32768) = 0.0f;  /* fzgx-allow: A1,A2 unnamed OS/hardware memory */
        *(volatile f32 *)((u8 *)0xCC010000 + -32768) = 0.0f;  /* fzgx-allow: A1,A2 unnamed OS/hardware memory */
        *(volatile f32 *)((u8 *)0xCC010000 + -32768) = 0.0f;  /* fzgx-allow: A1,A2 unnamed OS/hardware memory */
        *(volatile f32 *)((u8 *)0xCC010000 + -32768) = 0.0f;  /* fzgx-allow: A1,A2 unnamed OS/hardware memory */
        *(volatile f32 *)((u8 *)0xCC010000 + -32768) = 0.0f;  /* fzgx-allow: A1,A2 unnamed OS/hardware memory */
        *(volatile f32 *)((u8 *)0xCC010000 + -32768) = 0.0f;  /* fzgx-allow: A1,A2 unnamed OS/hardware memory */
        *(volatile f32 *)((u8 *)0xCC010000 + -32768) = 0.0f;  /* fzgx-allow: A1,A2 unnamed OS/hardware memory */
        *(volatile f32 *)((u8 *)0xCC010000 + -32768) = 0.0f;  /* fzgx-allow: A1,A2 unnamed OS/hardware memory */
        *(volatile f32 *)((u8 *)0xCC010000 + -32768) = 0.0f;  /* fzgx-allow: A1,A2 unnamed OS/hardware memory */
        *(volatile f32 *)((u8 *)0xCC010000 + -32768) = 0.0f;  /* fzgx-allow: A1,A2 unnamed OS/hardware memory */
        *(volatile f32 *)((u8 *)0xCC010000 + -32768) = 0.0f;  /* fzgx-allow: A1,A2 unnamed OS/hardware memory */
        *(volatile f32 *)((u8 *)0xCC010000 + -32768) = 0.0f;  /* fzgx-allow: A1,A2 unnamed OS/hardware memory */
        *(volatile f32 *)((u8 *)0xCC010000 + -32768) = 0.0f;  /* fzgx-allow: A1,A2 unnamed OS/hardware memory */
        *(volatile f32 *)((u8 *)0xCC010000 + -32768) = 0.0f;  /* fzgx-allow: A1,A2 unnamed OS/hardware memory */
        *(volatile f32 *)((u8 *)0xCC010000 + -32768) = 0.0f;  /* fzgx-allow: A1,A2 unnamed OS/hardware memory */
        *(volatile f32 *)((u8 *)0xCC010000 + -32768) = 0.0f;  /* fzgx-allow: A1,A2 unnamed OS/hardware memory */
        fn_8003462C(0x80, 0, 4);
        {
            f31.value = (-arg0->unk_C);
            f30.value = arg0->unk_C;
            lbl_8006DAEC();
            lbl_8006E0A4(arg0);
            if (arg0->unk_10 != 0) {
                mathutil_mtxA_rotate_z(arg0->unk_10);
            }
            lbl_8006E1D8((void *)loc_C, f31.value, f31.value, 0.0f);
            lab_t0_ = (void *)loc_18;
            lbl_8006E1D8(lab_t0_, f30.value, f31.value, 0.0f);
            lab_t0 = (void *)loc_24;
            lbl_8006E1D8(lab_t0, f30.value, f30.value, 0.0f);
            lab_t0__ = (void *)&loc_30;
            lbl_8006E1D8(lab_t0__, f31.value, f30.value, 0.0f);
        }
        lbl_8006DB30();
        GXPosition3f32(loc_C[0], loc_C[1], loc_C[2]);
        GXTexCoord2f32(0.0f, 0.0f);
        GXPosition3f32(loc_18[0], loc_18[1], loc_18[2]);
        GXTexCoord2f32((1.0f), 0.0f);
        GXPosition3f32(loc_24[0], loc_24[1], loc_24[2]);
        GXTexCoord2f32((1.0f), (1.0f));
        GXPosition3f32(loc_30[0], loc_30[1], loc_30[2]);
        GXTexCoord2f32(0.0f, (1.0f));
    }
}

#pragma opt_propagation reset
