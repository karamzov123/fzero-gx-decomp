/* GX helpers: fog, projection, vertex descriptors and matrix upload. */
#include "types.h"
#include "msl/string.h"
#include "dol/av_display.h"
#include "version.h"
#include "ppc_intrinsics.h"
#include "dolphin/base/PPCArch.h"
#include "dolphin/gx.h"
#include "dolphin/gx/GXPriv.h"
#include "dol/av_vertex_format.h"
#include "dol/gx_state_cache.h"

typedef struct AvDispEntry8 {
    s8 v[6];
    u8 pad[2];
} AvDispEntry8;

typedef struct AvDispState {
    u8 flags[4];
    f32 unk_4;
    f32 unk_8;
    u32 unk_C;
    f32 unk_10;
    f32 unk_14;
    f32 unk_18;
    f32 unk_1C;
    GXStateColor unk_20;
    u32 unk_24;
    u32 colorReg;
    u32 unk_2C;
    GXStateColor unk_30;
    GXStateColor unk_34;
} AvDispState;

typedef struct AvDispProj {
    f32 unk_0;
    f32 unk_4;
    f32 unk_8;
    f32 unk_c;
    f32 unk_10;
    f32 unk_14;
    f32 unk_18;
} AvDispProj;

AvDispState lbl_8019E250;
AvDispEntry8 lbl_8019E288[16];
AvVertexAttrFormat lbl_8019E308[8][26];

AvDisplay *lbl_801A6D30;
AvDispEntry8 *lbl_801A6D2C;
f32 lbl_8019F008[7];
f32 lbl_8019F024[7];
u32 lbl_801A6D28;
u32 lbl_8015AC68[21] __attribute__((aligned(8))) = {
    1, 1, 1, 1, 1, 1, 1, 1, 1, 12, 12, 4, 4, 8, 8, 8, 8, 8, 8, 8, 8
};
u32 lbl_8015ACBC[21] __attribute__((aligned(4))) = {
    1, 1, 1, 1, 1, 1, 1, 1, 1, 6, 6, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4
};

#if VERSION == VERSION_PAL
/* The PAL build waits for the write-gather pipe to drain around FIFO work. */
#define WAIT_GATHER_PIPE() \
    while (PPCMfwpar() & 1) { \
    }
#else
#define WAIT_GATHER_PIPE()
#endif

extern uintptr_t fn_800793D4(void *, u32, u32);
void fn_800725DC(GXStateColor color);
void fn_80072614(GXStateColor color);
extern void GXSetFog(s32, f32, f32, f32, f32, GXStateColor);
extern void C_MTXPerspective(void *, f32, f32, f32, f32);
extern void GXSetProjectionv(const f32 *projection);
extern void GXBeginDisplayList(void *list, u32 size);
extern u32 GXEndDisplayList(void);
extern void GXClearVtxDesc(u32 value);
extern void GXSetVtxDesc(u32 index, u32 value);
extern void GXSetVtxAttrFmt(u32 format, s32 attr, s32 count, s32 type, u8 fractionalBits);

void fn_80071ED4(f32 arg0, f32 arg1, s32 arg2);
void fn_800720B0(s32 arg0);
void fn_800721FC(f32 arg0, f32 arg1, f32 arg2, f32 arg3);

void fn_80071D30(void) {
    GXStateColor c1 = {0, 0, 0, 0};
    GXStateColor c0 = {255, 255, 255, 255};
    AvDispEntry8 *e;
    s32 i;

    lbl_8019E250.unk_2C = 0;
    lbl_8019E250.flags[0] = 0;
    lbl_8019E250.flags[1] = 0;
    lbl_8019E250.flags[2] = 0;
    lbl_8019E250.flags[3] = 0;
    e = lbl_8019E288;
    lbl_801A6D2C = e;
    for (i = 2; i != 0; i--, e += 8) {
        e[0].v[0] = -1;
        e[0].v[1] = -1;
        e[0].v[2] = -1;
        e[0].v[3] = -1;
        e[0].v[4] = -1;
        e[0].v[5] = -1;
        e[1].v[0] = -1;
        e[1].v[1] = -1;
        e[1].v[2] = -1;
        e[1].v[3] = -1;
        e[1].v[4] = -1;
        e[1].v[5] = -1;
        e[2].v[0] = -1;
        e[2].v[1] = -1;
        e[2].v[2] = -1;
        e[2].v[3] = -1;
        e[2].v[4] = -1;
        e[2].v[5] = -1;
        e[3].v[0] = -1;
        e[3].v[1] = -1;
        e[3].v[2] = -1;
        e[3].v[3] = -1;
        e[3].v[4] = -1;
        e[3].v[5] = -1;
        e[4].v[0] = -1;
        e[4].v[1] = -1;
        e[4].v[2] = -1;
        e[4].v[3] = -1;
        e[4].v[4] = -1;
        e[4].v[5] = -1;
        e[5].v[0] = -1;
        e[5].v[1] = -1;
        e[5].v[2] = -1;
        e[5].v[3] = -1;
        e[5].v[4] = -1;
        e[5].v[5] = -1;
        e[6].v[0] = -1;
        e[6].v[1] = -1;
        e[6].v[2] = -1;
        e[6].v[3] = -1;
        e[6].v[4] = -1;
        e[6].v[5] = -1;
        e[7].v[0] = -1;
        e[7].v[1] = -1;
        e[7].v[2] = -1;
        e[7].v[3] = -1;
        e[7].v[4] = -1;
        e[7].v[5] = -1;
    }
    fn_800793D4(lbl_8019E308, 0xFF, sizeof(lbl_8019E308));
    lbl_8019E250.unk_20 = c1;
    lbl_8019E250.unk_30 = c1;
    lbl_8019E250.unk_34 = c1;
    fn_800721FC(60.0f, (4.0f / 3.0f), 0.01f, 2000.0f);
    fn_80071ED4(0.0f, 0.0f, 4);
    fn_800720B0(0);
    fn_800725DC(c0);
    fn_80072614(c0);
}

void fn_80071ED4(f32 arg0, f32 arg1, s32 arg2) {
    f32 v0;
    f32 v1;
    f32 t;
    u32 x;
    u32 w;

    v0 = lbl_8019E250.unk_4;
    v1 = lbl_8019E250.unk_8;
    if (arg1 == lbl_8019E250.unk_14 && arg0 == lbl_8019E250.unk_10 && v1 == lbl_8019E250.unk_18 && v0 == lbl_8019E250.unk_1C && arg2 == (s32)lbl_8019E250.unk_C) {
        return;
    }
    if (arg2 == 0) {
        fn_800720B0(0);
        return;
    }
    lbl_8019E250.unk_C = arg2;
    lbl_8019E250.unk_10 = arg0;
    lbl_8019E250.unk_14 = arg1;
    lbl_8019E250.unk_18 = v1;
    lbl_8019E250.unk_1C = v0;
    lbl_8019E250.unk_2C = lbl_8019E250.unk_2C | 1;
    GXSetFog(arg2, arg0, arg1, v0, v1, lbl_8019E250.unk_20);
    if (arg0 == arg1) {
        t = 0.0f;
    } else {
        t = arg0 / (arg1 - arg0);
    }
    x = *(u32 *)&t;
    w = (lbl_8019E250.unk_24 & 0xFFFFF800) | ((x >> 12) & 0x7FF);
    lbl_8019E250.unk_24 = w;
    w = (w & 0xFFF807FF) | (((x >> 23) & 0xFF) << 11);
    lbl_8019E250.unk_24 = w;
    w = (w & 0xFFF7FFFF) | ((x >> 31) << 19);
    lbl_8019E250.unk_24 = w;
    w = w & 0xFFEFFFFF;
    lbl_8019E250.unk_24 = w;
    lbl_8019E250.unk_24 = (lbl_8019E250.unk_24 & 0xFFFFFF) | 0xF1000000;
}

/* Writes one BP register and records the write in the GX context, as the GX library does. */
static inline void WriteBPReg(u32 value) {
    GXFifoCmd command;

    gx->bpSentNot = 0;
    WAIT_GATHER_PIPE();
    command = GX_FIFO_CMD_LOAD_BP_REG;
    GXWGFifo.u8 = command;
    GXWGFifo.u32 = value;
    WAIT_GATHER_PIPE();
}

/* WARNING: compiler-diff device, not original code: without opt_lifetimes off fn_80072014 differs by 24 instructions.
 * Retail keeps `reg` in one register through every field insert (two `mr r10, r0`), as MWCC does for a variable it
 * does not split into separate lifetimes. GXSetChanAmbColor has the same chain from plain C because a switch joins
 * its `reg`; nothing joins here. Tried: about 1,150 spellings (best 17 rows), every compiler from 1.0 to 3.0a5.2, and
 * the pragma over the whole file (fn_800720B0 then breaks). F-Zero AX (GFZJ8P Rev C, main.dol, 801fd02c) has the same
 * chain and the same order of stores as the source below; it does not show the cause.
 * Measured later: PAL (GFZP01) and Japan (GFZJ01) retail have the same chain (PAL keeps reg in r31 across its two
 * PPCMfwpar calls), so no region's SDK macro differs and the pragma is needed in all three. The cause is the
 * optimizer's lifetime splitting: `register u32 reg;` plus an asm statement that names reg (`asm { mr reg, reg }`)
 * exempts reg and gives 0 rows in all three regions without the pragma. Any asm statement that emits an instruction
 * also stops the splitting of the whole function, but moves the allocation (47 rows); an empty `asm { }` has no
 * effect. An asm FIFO store or asm rlwimi inserts give 42-47 rows. No asm that retail could have contained leaves no
 * instruction, so the pragma stays.
 * From the CC0 MWCC source (IROUseDef.c, IRO_SplitLifetimes): a variable is never split if is_volatile_object()
 * holds for it, or it is not a register candidate, a bit-field replacement, defined or used by asm, or (C++ only)
 * live at a call with exception actions. Compound assignments (`reg &= ~m; reg |= v << s;`) tie each definition
 * to the previous one and keep one range, but the inserts become `or` instead of rlwimi (4 bytes shorter).
 * `-opt nolifetimes` for every file of av/ changes 13 functions in 6 files, so it is not the library's build flag
 * (measured 2026-12-16). */
#pragma opt_lifetimes off
void fn_80072014(GXStateColor color) {
    u32 reg;

    if (lbl_8019E250.unk_20.r == color.r && lbl_8019E250.unk_20.g == color.g && lbl_8019E250.unk_20.b == color.b) {
        return;
    }
    lbl_8019E250.unk_20.r = color.r;
    lbl_8019E250.unk_20.g = color.g;
    lbl_8019E250.unk_20.b = color.b;
    reg = color.b;
    SET_REG_FIELD_MASK(reg, 8, 8, color.g);
    SET_REG_FIELD_MASK(reg, 8, 16, color.r);
    SET_REG_FIELD_MASK(reg, 8, 24, 0xF2);
    lbl_8019E250.colorReg = reg;
    WriteBPReg(reg);
}
#pragma opt_lifetimes reset

void fn_800720B0(s32 arg0) {
    u32 flags;
    u32 mode;
    u32 v;
    AvDispState *p;
    if (arg0 != 0) {
        p = &lbl_8019E250;
        flags = p->unk_2C;
        if (flags & 1) {
            return;
        }
        v = p->unk_24;
        mode = p->unk_C;
        p->unk_2C = flags | 1;
        if (((v >> 21) & 7) == mode) {
            return;
        }
        WriteBPReg(p->unk_24 = (v & 0xFF1FFFFF) | (mode << 21));
    } else {
        p = &lbl_8019E250;
        if (!(p->unk_2C & 1)) {
            return;
        }
        v = p->unk_24;
        p->unk_2C = p->unk_2C & ~1;
        if (((v >> 21) & 7) == 0) {
            return;
        }
        WriteBPReg(p->unk_24 = v & 0xFF1FFFFF);
    }
}

void fn_80072168(s32 arg0) {
    u32 mode;
    u32 v;
    AvDispState *p;
    p = &lbl_8019E250;
    if (!(p->unk_2C & 1)) {
        return;
    }
    if (arg0 != 0) {
        v = p->unk_24;
        mode = p->unk_C;
        if (((v >> 21) & 7) == mode) {
            return;
        }
        WriteBPReg(p->unk_24 = (v & 0xFF1FFFFF) | (mode << 21));
    } else {
        v = p->unk_24;
        if (((v >> 21) & 7) == 0) {
            return;
        }
        WriteBPReg(p->unk_24 = v & 0xFF1FFFFF);
    }
}

void fn_800721FC(f32 arg0, f32 arg1, f32 arg2, f32 arg3) {
    f32 v0;
    f32 m[4][4];

    lbl_8019E250.unk_4 = arg2;
    lbl_8019E250.unk_8 = arg3;
    C_MTXPerspective(m, arg0, arg1, arg2, arg3);
    v0 = m[0][0];
    lbl_8019F008[0] = 0.0f;
    lbl_8019F008[1] = v0;
    lbl_8019F008[2] = m[0][2];
    lbl_8019F008[3] = m[1][1];
    lbl_8019F008[4] = m[1][2];
    lbl_8019F008[5] = m[2][2];
    lbl_8019F008[6] = m[2][3];
    GXSetProjectionv(lbl_8019F008);
}

void fn_80072270(AvDispProj *arg0) {
    f32 zero = 0.0f;
    if (zero == arg0->unk_0) {
        lbl_8019E250.unk_4 = PPC_FABS(arg0->unk_18 / (arg0->unk_14 - 1.0f));
    } else {
        lbl_8019E250.unk_4 = PPC_FABS((1.0f + arg0->unk_18) / arg0->unk_14);
    }

    lbl_8019E250.unk_8 = arg0->unk_18 / arg0->unk_14;
    lbl_8019F008[0] = arg0->unk_0;
    lbl_8019F008[1] = arg0->unk_4;
    lbl_8019F008[2] = arg0->unk_8;
    lbl_8019F008[3] = arg0->unk_c;
    lbl_8019F008[4] = arg0->unk_10;
    lbl_8019F008[5] = arg0->unk_14;
    lbl_8019F008[6] = arg0->unk_18;
    GXSetProjectionv(lbl_8019F008);
}

void fn_80072344(void) {
    memcpy(&lbl_8019F024, &lbl_8019F008, 28);
}

void fn_80072378(void) {
    memcpy(&lbl_8019F008, &lbl_8019F024, 28);
    GXSetProjectionv(lbl_8019F008);
}

void fn_800723B8(void *list, u32 size) {
    GXBeginDisplayList(list, size);
}

u32 fn_800723D8(void) {
    return GXEndDisplayList();
}

void fn_800723F8(void) {
    lbl_801A6D28 = 0;
}

u32 fn_80072404(u32 mask, s32 select) {
    u32 *a = lbl_8015ACBC;
    u32 *b = lbl_8015AC68;
    u32 total = 0;
    int i;

    for (i = 0; i < 17; i++) {
        if (mask & 1) {
            if (select != 0) {
                total += *a;
            } else {
                total += *b;
            }
        }
        mask >>= 1;
        a = a + 1;
        b++;
    }
    return total;
}

void fn_8007245C(u32 value) {
    u32 index;

    if (value != lbl_801A6D28) {
        GXClearVtxDesc(value);
        lbl_801A6D28 = value;
        index = 0;
        while (index < 0x1a) {
            if (value & 1) {
                GXSetVtxDesc(index, 1);
            }
            index++;
            value >>= 1;
        }
    }
}

void fn_800724C8(void) {
}

#ifdef __MWERKS__
asm void u_gxutil_upload_some_mtx(void *matrix, s32 id) {
    nofralloc
    mr r5, r4
    add r4, r4, r4
    add r4, r4, r5
    li r7, 0x10
    add r5, r4, r4
    lis r6, 0xcc00
    add r4, r5, r4
    ori r6, r6, 0x8000
    add r5, r5, r5
    addis r5, r5, 0xb
    stb r7, 0x0(r6)
    stw r5, 0x0(r6)
    psq_l f0, 0x0(r3), 0, 0
    psq_l f1, 0x8(r3), 0, 0
    psq_l f2, 0x10(r3), 0, 0
    psq_l f3, 0x18(r3), 0, 0
    psq_l f4, 0x20(r3), 0, 0
    psq_l f5, 0x28(r3), 0, 0
#if VERSION == VERSION_PAL
wait1:
    sync
    mfspr r8, WPAR
    clrlwi. r9, r8, 31
    bne wait1
#endif
    psq_st f0, 0x0(r6), 0, 0
    psq_st f1, 0x0(r6), 0, 0
    psq_st f2, 0x0(r6), 0, 0
    psq_st f3, 0x0(r6), 0, 0
    psq_st f4, 0x0(r6), 0, 0
    psq_st f5, 0x0(r6), 0, 0
#if VERSION == VERSION_PAL
wait2:
    sync
    mfspr r8, WPAR
    clrlwi. r9, r8, 31
    bne wait2
#endif
    addis r4, r4, 0x8
    addi r4, r4, 0x400
    stb r7, 0x0(r6)
    stw r4, 0x0(r6)
    psq_st f0, 0x0(r6), 0, 0
    psq_st f1, 0x0(r6), 1, 0
    psq_st f2, 0x0(r6), 0, 0
    psq_st f3, 0x0(r6), 1, 0
    psq_st f4, 0x0(r6), 0, 0
    psq_st f5, 0x0(r6), 1, 0
#if VERSION == VERSION_PAL
wait3:
    sync
    mfspr r8, WPAR
    clrlwi. r9, r8, 31
    bne wait3
#endif
    blr
}
#else
void u_gxutil_upload_some_mtx(void *matrix, s32 id) { (void)matrix; (void)id; }
#endif

#ifdef __MWERKS__
asm void fn_80072558(void) {
    nofralloc
    lis r4, 0xe000
    xor r3, r3, r3
    mr r5, r3
    li r7, 0x10
    lis r6, 0xcc00
    ori r6, r6, 0x8000
    add r5, r5, r5
    addis r5, r5, 0xb
    stb r7, 0x0(r6)
    stw r5, 0x0(r6)
    psq_l f0, 0x0(r4), 0, 0
    psq_l f1, 0x8(r4), 0, 0
    psq_l f2, 0x10(r4), 0, 0
    psq_l f3, 0x18(r4), 0, 0
    psq_l f4, 0x20(r4), 0, 0
    psq_l f5, 0x28(r4), 0, 0
#if VERSION == VERSION_PAL
wait1:
    sync
    mfspr r8, WPAR
    clrlwi. r9, r8, 31
    bne wait1
#endif
    psq_st f0, 0x0(r6), 0, 0
    psq_st f1, 0x0(r6), 0, 0
    psq_st f2, 0x0(r6), 0, 0
    psq_st f3, 0x0(r6), 0, 0
    psq_st f4, 0x0(r6), 0, 0
    psq_st f5, 0x0(r6), 0, 0
#if VERSION == VERSION_PAL
wait2:
    sync
    mfspr r8, WPAR
    clrlwi. r9, r8, 31
    bne wait2
#endif
    addis r3, r3, 0x8
    addi r3, r3, 0x400
    stb r7, 0x0(r6)
    stw r3, 0x0(r6)
    psq_st f0, 0x0(r6), 0, 0
    psq_st f1, 0x0(r6), 1, 0
    psq_st f2, 0x0(r6), 0, 0
    psq_st f3, 0x0(r6), 1, 0
    psq_st f4, 0x0(r6), 0, 0
    psq_st f5, 0x0(r6), 1, 0
#if VERSION == VERSION_PAL
wait3:
    sync
    mfspr r8, WPAR
    clrlwi. r9, r8, 31
    bne wait3
#endif
    blr
}
#else
void fn_80072558(void) {}
#endif

void fn_800725DC(GXStateColor color) {
    u32 value = *(u32 *)&color;
    volatile PPCWGPipe *fifo = &GXWGFifo; /* volatile: hardware port */

    if (*(u32 *)&lbl_8019E250.unk_30 == value) {
        return;
    }
    *(u32 *)&lbl_8019E250.unk_30 = value;
    WAIT_GATHER_PIPE();
    fifo->u8 = 0x10;
    fifo->u32 = 0x100C;
    fifo->u32 = value;
    WAIT_GATHER_PIPE();
}

void fn_80072614(GXStateColor color) {
    u32 value = *(u32 *)&color;
    volatile PPCWGPipe *fifo = &GXWGFifo; /* volatile: hardware port */

    if (*(u32 *)&lbl_8019E250.unk_34 == value) {
        return;
    }
    *(u32 *)&lbl_8019E250.unk_34 = value;
    WAIT_GATHER_PIPE();
    fifo->u8 = 0x10;
    fifo->u32 = 0x100A;
    fifo->u32 = value;
    WAIT_GATHER_PIPE();
}

void fn_8007264C(u32 format, s32 attr, s32 count, s32 type, u8 fractionalBits) {
    AvVertexAttrFormat *entry = lbl_8019E308[format];

    if (entry->attr != attr || entry->componentCount != count || entry->componentType != type ||
        entry->fractionalBits != fractionalBits) {
        entry->attr = attr;
        entry->componentCount = count;
        entry->componentType = type;
        entry->fractionalBits = fractionalBits;
        GXSetVtxAttrFmt(format, attr, count, type, fractionalBits);
    }
}

static inline void SetVertexFormat(u32 format, AvVertexAttrFormat *entry, s32 attr, s32 count, s32 type, u8 fractionalBits) {
    if (entry->attr != attr || entry->componentCount != count || entry->componentType != type ||
        entry->fractionalBits != fractionalBits) {
        entry->attr = attr;
        entry->componentCount = count;
        entry->componentType = type;
        entry->fractionalBits = fractionalBits;
        GXSetVtxAttrFmt(format, attr, count, type, fractionalBits);
    }
}

void fn_800726C0(u32 format, AvVertexAttrFormat *attrs) {
    AvVertexAttrFormat *entry = lbl_8019E308[format];

    while (attrs->attr < 26) {
        SetVertexFormat(format, entry, attrs->attr, attrs->componentCount, attrs->componentType, attrs->fractionalBits);
        attrs++;
    }
}
