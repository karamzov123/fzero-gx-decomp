/* GX helpers: fog, projection, vertex descriptors and matrix upload. */
#include "dol/gxutil.h"
#include "dol/av.h"
#include "dol/mtx.h"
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
#include "dolphin/hw_regs.h"

typedef struct GxutilVtxFmt {
    s8 v[6];
    u8 pad[2];
} GxutilVtxFmt;

typedef struct GxutilState {
    u8 flags[4];
    f32 near_z;
    f32 far_z;
    u32 fog_type;
    f32 fog_start;
    f32 fog_end;
    f32 fog_far_z;
    f32 fog_near_z;
    GXStateColor fog_color;
    u32 fog_reg;
    u32 colorReg;
    u32 state_flags;
    GXStateColor mat_color0;
    GXStateColor amb_color0;
} GxutilState;

GxutilState gxutil_state;
GxutilVtxFmt gxutil_vtx_fmt_table[16];
AvVertexAttrFormat gxutil_vtx_attr_fmt_cache[8][26];

AvDisplay *av_system_display;
GxutilVtxFmt *gxutil_vtx_fmt_ptr;
f32 gxutil_projection[7];
f32 gxutil_saved_projection[7];
u32 gxutil_vtx_desc_cache;
u32 gxutil_vtx_attr_sizes[21] __attribute__((aligned(8))) = {
    1, 1, 1, 1, 1, 1, 1, 1, 1, 12, 12, 4, 4, 8, 8, 8, 8, 8, 8, 8, 8
};
u32 gxutil_vtx_attr_packed_sizes[21] __attribute__((aligned(4))) = {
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

extern void GXSetFog(GXFogType type, f32 startz, f32 endz, f32 nearz, f32 farz, GXStateColor color);
extern void GXSetProjectionv(const f32 *projection);
extern void GXBeginDisplayList(void *list, u32 size);
extern u32 GXEndDisplayList(void);
extern void GXClearVtxDesc(void);
extern void GXSetVtxDesc(GXAttr attr, GXAttrType type);
extern void GXSetVtxAttrFmt(u32 vtxfmt, u32 attr, u32 cnt, u32 type, u8 frac);

void gxutil_set_fog(s32 type, f32 start, f32 end);
void gxutil_set_fog_enable(s32 enable);
void gxutil_set_perspective(f32 fovy, f32 aspect, f32 near_z, f32 far_z);

void gxutil_init(void) {
    GXStateColor black = {0, 0, 0, 0};
    GXStateColor white = {255, 255, 255, 255};
    GxutilVtxFmt *format;
    s32 i;

    gxutil_state.state_flags = 0;
    gxutil_state.flags[0] = 0;
    gxutil_state.flags[1] = 0;
    gxutil_state.flags[2] = 0;
    gxutil_state.flags[3] = 0;
    format = gxutil_vtx_fmt_table;
    gxutil_vtx_fmt_ptr = format;
    for (i = 2; i != 0; i--, format += 8) {
        format[0].v[0] = -1;
        format[0].v[1] = -1;
        format[0].v[2] = -1;
        format[0].v[3] = -1;
        format[0].v[4] = -1;
        format[0].v[5] = -1;
        format[1].v[0] = -1;
        format[1].v[1] = -1;
        format[1].v[2] = -1;
        format[1].v[3] = -1;
        format[1].v[4] = -1;
        format[1].v[5] = -1;
        format[2].v[0] = -1;
        format[2].v[1] = -1;
        format[2].v[2] = -1;
        format[2].v[3] = -1;
        format[2].v[4] = -1;
        format[2].v[5] = -1;
        format[3].v[0] = -1;
        format[3].v[1] = -1;
        format[3].v[2] = -1;
        format[3].v[3] = -1;
        format[3].v[4] = -1;
        format[3].v[5] = -1;
        format[4].v[0] = -1;
        format[4].v[1] = -1;
        format[4].v[2] = -1;
        format[4].v[3] = -1;
        format[4].v[4] = -1;
        format[4].v[5] = -1;
        format[5].v[0] = -1;
        format[5].v[1] = -1;
        format[5].v[2] = -1;
        format[5].v[3] = -1;
        format[5].v[4] = -1;
        format[5].v[5] = -1;
        format[6].v[0] = -1;
        format[6].v[1] = -1;
        format[6].v[2] = -1;
        format[6].v[3] = -1;
        format[6].v[4] = -1;
        format[6].v[5] = -1;
        format[7].v[0] = -1;
        format[7].v[1] = -1;
        format[7].v[2] = -1;
        format[7].v[3] = -1;
        format[7].v[4] = -1;
        format[7].v[5] = -1;
    }
    av_copy_memset_lc(gxutil_vtx_attr_fmt_cache, 0xFF, sizeof(gxutil_vtx_attr_fmt_cache));
    gxutil_state.fog_color = black;
    gxutil_state.mat_color0 = black;
    gxutil_state.amb_color0 = black;
    gxutil_set_perspective(60.0f, (4.0f / 3.0f), 0.01f, 2000.0f);
    gxutil_set_fog(GX_FOG_PERSP_EXP, 0.0f, 0.0f);
    gxutil_set_fog_enable(0);
    gxutil_set_mat_color0(white);
    gxutil_set_amb_color0(white);
}

void gxutil_set_fog(s32 type, f32 start, f32 end) {
    f32 near_z;
    f32 far_z;
    f32 t;
    u32 x;
    u32 w;

    near_z = gxutil_state.near_z;
    far_z = gxutil_state.far_z;
    if (end == gxutil_state.fog_end && start == gxutil_state.fog_start && far_z == gxutil_state.fog_far_z && near_z == gxutil_state.fog_near_z && type == (s32)gxutil_state.fog_type) {
        return;
    }
    if (type == 0) {
        gxutil_set_fog_enable(0);
        return;
    }
    gxutil_state.fog_type = type;
    gxutil_state.fog_start = start;
    gxutil_state.fog_end = end;
    gxutil_state.fog_far_z = far_z;
    gxutil_state.fog_near_z = near_z;
    gxutil_state.state_flags |= 1;
    GXSetFog(type, start, end, near_z, far_z, gxutil_state.fog_color);
    if (start == end) {
        t = 0.0f;
    } else {
        t = start / (end - start);
    }
    x = *(u32 *)&t;
    w = (gxutil_state.fog_reg & 0xFFFFF800) | ((x >> 12) & 0x7FF);
    gxutil_state.fog_reg = w;
    w = (w & 0xFFF807FF) | (((x >> 23) & 0xFF) << 11);
    gxutil_state.fog_reg = w;
    w = (w & 0xFFF7FFFF) | ((x >> 31) << 19);
    gxutil_state.fog_reg = w;
    w &= 0xFFEFFFFF;
    gxutil_state.fog_reg = w;
    gxutil_state.fog_reg = (gxutil_state.fog_reg & 0xFFFFFF) | 0xF1000000;
}

/* Writes one BP register and records the write in the GX context, as the GX library does. */
static inline void WriteBPReg(u32 value) {
    GXFifoCmd command;

    gx->bpSentNot = 0;
    WAIT_GATHER_PIPE();
    command = GX_FIFO_CMD_LOAD_BP_REG;
    GX_WRITE_U8(command);
    GX_WRITE_U32(value);
    WAIT_GATHER_PIPE();
}

/* WARNING: compiler-diff device, not original code: the file is built with -opt nolifetimes (units.json) for this
 * function alone. Without it two register copies are missing (`mr r10, r0` after each field mask), in every compiler
 * from GC/1.3 to 2.7. No spelling of the field packing brings them back (52,000 forms: macros, helpers, unions,
 * __rlwimi, mixed signedness, separate locals; docs/BACKLOG.md has the cause). It was not the library's setting: 5 of the 17 files in dol/av change under it.
 * The C is plain: only the matching build has the option (docs/ASM_POLICY.md, 3b). */
void gxutil_set_fog_color(GXStateColor color) {
    u32 reg;

    if (gxutil_state.fog_color.r == color.r && gxutil_state.fog_color.g == color.g && gxutil_state.fog_color.b == color.b) {
        return;
    }
    gxutil_state.fog_color.r = color.r;
    gxutil_state.fog_color.g = color.g;
    gxutil_state.fog_color.b = color.b;
    reg = color.b;
    SET_REG_FIELD_MASK(reg, 8, 8, color.g);
    SET_REG_FIELD_MASK(reg, 8, 16, color.r);
    SET_REG_FIELD_MASK(reg, 8, 24, 0xF2);
    gxutil_state.colorReg = reg;
    WriteBPReg(reg);
}

void gxutil_set_fog_enable(s32 enable) {
    GxutilState *state;
    if (enable != 0) {
        u32 flags;
        u32 mode;
        u32 v;
        state = &gxutil_state;
        flags = state->state_flags;
        if (flags & 1) {
            return;
        }
        v = state->fog_reg;
        mode = state->fog_type;
        state->state_flags = flags | 1;
        if (((v >> 21) & 7) == mode) {
            return;
        }
        WriteBPReg(state->fog_reg = (v & 0xFF1FFFFF) | (mode << 21));
    } else {
        u32 v;
        state = &gxutil_state;
        if (!(state->state_flags & 1)) {
            return;
        }
        v = state->fog_reg;
        state->state_flags &= ~1;
        if (((v >> 21) & 7) == 0) {
            return;
        }
        WriteBPReg(state->fog_reg = v & 0xFF1FFFFF);
    }
}

void gxutil_set_material_fog_enable(s32 enable) {
    u32 mode;
    u32 v;
    GxutilState *state;
    state = &gxutil_state;
    if (!(state->state_flags & 1)) {
        return;
    }
    if (enable != 0) {
        v = state->fog_reg;
        mode = state->fog_type;
        if (((v >> 21) & 7) == mode) {
            return;
        }
        WriteBPReg(state->fog_reg = (v & 0xFF1FFFFF) | (mode << 21));
    } else {
        v = state->fog_reg;
        if (((v >> 21) & 7) == 0) {
            return;
        }
        WriteBPReg(state->fog_reg = v & 0xFF1FFFFF);
    }
}

void gxutil_set_perspective(f32 fovy, f32 aspect, f32 near_z, f32 far_z) {
    f32 m00;
    f32 m[4][4];

    gxutil_state.near_z = near_z;
    gxutil_state.far_z = far_z;
    C_MTXPerspective(m, fovy, aspect, near_z, far_z);
    m00 = m[0][0];
    gxutil_projection[0] = 0.0f;
    gxutil_projection[1] = m00;
    gxutil_projection[2] = m[0][2];
    gxutil_projection[3] = m[1][1];
    gxutil_projection[4] = m[1][2];
    gxutil_projection[5] = m[2][2];
    gxutil_projection[6] = m[2][3];
    GXSetProjectionv(gxutil_projection);
}

void gxutil_set_projectionv(GxutilProjection *proj) {
    f32 zero = 0.0f;
    if (zero == proj->type) {
        gxutil_state.near_z = PPC_FABS(proj->m23 / (proj->m22 - 1.0f));
    } else {
        gxutil_state.near_z = PPC_FABS((1.0f + proj->m23) / proj->m22);
    }

    gxutil_state.far_z = proj->m23 / proj->m22;
    gxutil_projection[0] = proj->type;
    gxutil_projection[1] = proj->m00;
    gxutil_projection[2] = proj->offset_x;
    gxutil_projection[3] = proj->m11;
    gxutil_projection[4] = proj->offset_y;
    gxutil_projection[5] = proj->m22;
    gxutil_projection[6] = proj->m23;
    GXSetProjectionv(gxutil_projection);
}

void gxutil_save_projection(void) {
    memcpy(&gxutil_saved_projection, &gxutil_projection, 28);
}

void gxutil_restore_projection(void) {
    memcpy(&gxutil_projection, &gxutil_saved_projection, 28);
    GXSetProjectionv(gxutil_projection);
}

void gxutil_begin_display_list(void *list, u32 size) {
    GXBeginDisplayList(list, size);
}

u32 gxutil_end_display_list(void) {
    return GXEndDisplayList();
}

void gxutil_reset_vtx_desc_cache(void) {
    gxutil_vtx_desc_cache = 0;
}

u32 gxutil_get_vertex_size(u32 mask, s32 packed) {
    u32 *a = gxutil_vtx_attr_packed_sizes;
    u32 *b = gxutil_vtx_attr_sizes;
    u32 total = 0;
    int i;

    for (i = 0; i < 17; i++) {
        if (mask & 1) {
            if (packed != 0) {
                total += *a;
            } else {
                total += *b;
            }
        }
        mask >>= 1;
        a += 1;
        b++;
    }
    return total;
}

void gxutil_set_vtx_desc_direct(u32 value) {
    u32 index;

    if (value != gxutil_vtx_desc_cache) {
        GXClearVtxDesc();
        gxutil_vtx_desc_cache = value;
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

void gxutil_draw_noop(void) {
}

/* Original assembly (this function and gxutil_load_pos_nrm_mtxA): paired-single copies to the FIFO, sync and mfspr. */
#ifdef __MWERKS__
asm void gxutil_load_pos_nrm_mtx(void *matrix, s32 id) {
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
/* Loads a 3x4 matrix as position matrix `id` and its 3x3 part as the normal matrix. */
void gxutil_load_pos_nrm_mtx(void *matrix, s32 id) {
    const f32 *m = matrix;
    s32 i;

    GX_WRITE_U8(0x10);
    GX_WRITE_U32(0xB0000 | (id * 12));
    for (i = 0; i < 12; i++) {
        GX_WRITE_F32(m[i]);
    }
    GX_WRITE_U8(0x10);
    GX_WRITE_U32(0x80400 + id * 9);
    for (i = 0; i < 12; i++) {
        if (i % 4 != 3) {
            GX_WRITE_F32(m[i]);
        }
    }
}
#endif

#ifdef __MWERKS__
asm void gxutil_load_pos_nrm_mtxA(void) {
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
void gxutil_load_pos_nrm_mtxA(void) { gxutil_load_pos_nrm_mtx((void *)LC_BASE, GX_PNMTX0); }
#endif

void gxutil_set_mat_color0(GXColor color) {
    u32 value = *(u32 *)&color;
#ifdef __MWERKS__
    volatile PPCWGPipe *fifo = &GXWGFifo; /* volatile: hardware port */
#endif

    if (*(u32 *)&gxutil_state.mat_color0 == value) {
        return;
    }
    *(u32 *)&gxutil_state.mat_color0 = value;
    WAIT_GATHER_PIPE();
#ifdef __MWERKS__
    fifo->u8 = 0x10;
    fifo->u32 = 0x100C;
    fifo->u32 = value;
#else
    GX_WRITE_U8(0x10);
    GX_WRITE_U32(0x100C);
    GX_WRITE_U32(GXCOLOR_AS_U32(color));
#endif
    WAIT_GATHER_PIPE();
}

void gxutil_set_amb_color0(GXColor color) {
    u32 value = *(u32 *)&color;
#ifdef __MWERKS__
    volatile PPCWGPipe *fifo = &GXWGFifo; /* volatile: hardware port */
#endif

    if (*(u32 *)&gxutil_state.amb_color0 == value) {
        return;
    }
    *(u32 *)&gxutil_state.amb_color0 = value;
    WAIT_GATHER_PIPE();
#ifdef __MWERKS__
    fifo->u8 = 0x10;
    fifo->u32 = 0x100A;
    fifo->u32 = value;
#else
    GX_WRITE_U8(0x10);
    GX_WRITE_U32(0x100A);
    GX_WRITE_U32(GXCOLOR_AS_U32(color));
#endif
    WAIT_GATHER_PIPE();
}

void gxutil_set_vtx_attr_fmt(u32 format, s32 attr, s32 count, s32 type, u8 fractionalBits) {
    AvVertexAttrFormat *entry = gxutil_vtx_attr_fmt_cache[format];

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

void gxutil_set_vtx_attr_fmt_list(u32 format, AvVertexAttrFormat *attrs) {
    AvVertexAttrFormat *entry = gxutil_vtx_attr_fmt_cache[format];

    while (attrs->attr < 26) {
        SetVertexFormat(format, entry, attrs->attr, attrs->componentCount, attrs->componentType, attrs->fractionalBits);
        attrs++;
    }
}
