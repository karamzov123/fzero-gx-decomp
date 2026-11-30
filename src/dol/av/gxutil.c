/* GX helpers: fog, projection, vertex descriptors and matrix upload. */
#include "types.h"
#include "ppc_intrinsics.h"
#include "dolphin/gx.h"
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

typedef struct AvDispGXData {
    u16 vNumNot;
    u16 bpSentNot;
} AvDispGXData;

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

extern AvDispGXData *gx;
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

extern u32 fn_800793D4(void *, u32, u32);
void fn_800725DC(GXStateColor color);
void fn_80072614(GXStateColor color);
extern u32 fn_800377F8(u32, void *, f32, f32);
extern void C_MTXPerspective(void *, f32, f32, f32, f32);
extern void GXSetProjectionv();
extern void *memcpy(void *, const void *, u32);
extern u32 fn_8003887C(void);
extern u32 fn_80038944(void);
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
    u32 c;
    u32 b;
    f32 t;
    u32 x;
    u32 w;
    /* WARNING: compiler-diff device, not original code: loc_8 holds the fog colour word at 8(r1) and the float-to-bits pun at 12(r1); an GXStateColor local plus a union gives 13 instructions of diff (r4/r5 swap in the unk_24 updates) */
    struct { u32 a[2]; } loc_8;

    v0 = lbl_8019E250.unk_4;
    v1 = lbl_8019E250.unk_8;
    if (arg1 == lbl_8019E250.unk_14 && arg0 == lbl_8019E250.unk_10 && v1 == lbl_8019E250.unk_18 && v0 == lbl_8019E250.unk_1C && arg2 == (s32)lbl_8019E250.unk_C) {
        return;
    }
    if (arg2 == 0) {
        fn_800720B0(0);
        return;
    }
    c = lbl_8019E250.unk_2C | 1;
    lbl_8019E250.unk_C = arg2;
    lbl_8019E250.unk_10 = arg0;
    lbl_8019E250.unk_14 = arg1;
    lbl_8019E250.unk_18 = v1;
    lbl_8019E250.unk_1C = v0;
    lbl_8019E250.unk_2C = lbl_8019E250.unk_2C | 1;
    b = *(u32 *)&lbl_8019E250.unk_20;
    loc_8.a[0] = b;
    fn_800377F8(arg2, &loc_8, arg0, arg1);
    if (arg0 == arg1) {
        t = 0.0f;
    } else {
        t = arg0 / (arg1 - arg0);
    }
    *(f32 *)&loc_8.a[1] = t;
    x = loc_8.a[1];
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

#define SET_REG_FIELD(reg, size, shift, val) ((reg) = ((u32)(val) << (shift)) | ((reg) & ~(((1 << (size)) - 1) << (shift))))

/* WARNING: compiler-diff device, not original code: without opt_lifetimes off / opt_propagation off fn_80072014 differs by 20 / 14 instructions */
#pragma opt_lifetimes off
#pragma opt_propagation off
static inline void WriteBPReg(u32 value) {
    u8 command = 0x61; /* GX_LOAD_BP_REG */
    gx->bpSentNot = 0;
    GXWGFifo.u8 = command;
    GXWGFifo.u32 = value;
}

void fn_80072014(GXStateColor color) {
    u32 reg;

    if (lbl_8019E250.unk_20.r == color.r && lbl_8019E250.unk_20.g == color.g && lbl_8019E250.unk_20.b == color.b) {
        return;
    }
    lbl_8019E250.unk_20.r = color.r;
    lbl_8019E250.unk_20.g = color.g;
    lbl_8019E250.unk_20.b = color.b;
    reg = color.b;
    SET_REG_FIELD(reg, 8, 8, color.g);
    SET_REG_FIELD(reg, 8, 16, color.r);
    SET_REG_FIELD(reg, 8, 24, 0xF2);
    lbl_8019E250.colorReg = reg;
    WriteBPReg(reg);
}
#pragma opt_propagation reset
#pragma opt_lifetimes reset

/* WARNING: compiler-diff device, not original code: without opt_common_subs off / opt_propagation off fn_800720B0 differs by 9 / 25 and fn_80072168 by 19 instructions */
#pragma opt_common_subs off
#pragma opt_propagation off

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
#pragma opt_common_subs reset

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
#pragma opt_propagation reset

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
    GXSetProjectionv();
}

void fn_80072270(AvDispProj *arg0, u32 arg1, f32 arg2, f32 arg3) {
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
    GXSetProjectionv(&lbl_8019F008);
}

void fn_800723B8(void) {
    fn_8003887C();
}

void fn_800723D8(void) {
    fn_80038944();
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
    psq_st f0, 0x0(r6), 0, 0
    psq_st f1, 0x0(r6), 0, 0
    psq_st f2, 0x0(r6), 0, 0
    psq_st f3, 0x0(r6), 0, 0
    psq_st f4, 0x0(r6), 0, 0
    psq_st f5, 0x0(r6), 0, 0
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
    blr
}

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
    psq_st f0, 0x0(r6), 0, 0
    psq_st f1, 0x0(r6), 0, 0
    psq_st f2, 0x0(r6), 0, 0
    psq_st f3, 0x0(r6), 0, 0
    psq_st f4, 0x0(r6), 0, 0
    psq_st f5, 0x0(r6), 0, 0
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
    blr
}

/* WARNING: compiler-diff device, not original code: without opt_dead_assignments off fn_800725DC and fn_80072614 differ by 5 instructions (lis of the FIFO is hoisted above the early return in retail); GXWGFifo stores, fifo assigned first or at its declaration all give 5 */
#pragma opt_dead_assignments off
void fn_800725DC(GXStateColor color) {
    u32 value;
    u32 fifo;
    AvDispState *p;

    p = &lbl_8019E250;
    value = *(u32 *)&color;
    fifo = GX_FIFO_BASE;
    if (*(u32 *)&p->unk_30 == value) {
        return;
    }
    *(u32 *)&p->unk_30 = value;
    *(volatile u8 *)fifo = 16; /* Hardware access must remain ordered. */
    *(volatile u32 *)fifo = 0x100C; /* Hardware access must remain ordered. */
    *(volatile u32 *)fifo = value; /* Hardware access must remain ordered. */
}

void fn_80072614(GXStateColor color) {
    u32 value;
    u32 fifo;
    AvDispState *p;

    p = &lbl_8019E250;
    value = *(u32 *)&color;
    fifo = GX_FIFO_BASE;
    if (*(u32 *)&p->unk_34 == value) {
        return;
    }
    *(u32 *)&p->unk_34 = value;
    *(volatile u8 *)fifo = 16; /* Hardware access must remain ordered. */
    *(volatile u32 *)fifo = 0x100A; /* Hardware access must remain ordered. */
    *(volatile u32 *)fifo = value; /* Hardware access must remain ordered. */
}
#pragma opt_dead_assignments reset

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
