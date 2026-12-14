#include <dolphin/gx.h>
#include <dolphin/gx/GXPriv.h>
#include <types.h>
#include "sdk_addresses.h"
#include "types.h"
#include "psvec_fifo.h"
#include "psvec_copy6.h"
#include "dolphin/hw_regs.h"

/* Built with -fp_contract off (extra_cflags in units.json): retail never fuses the viewport depth offset. */

#if VERSION != VERSION_PAL
/* Follows zeldaret/tp (CC0, dcb97bedc84a9a4be8a1475298f1816b09a7eb6e, libs/dolphin/src/gx/GXTransform.c), where it
 * opens the file. Nothing in this game calls it and the linker strips it. REVIEW NOTE: that this build's
 * GXTransform.c had it is inferred from the literal pool, which opens with its 0.5f ahead of GXGetProjectionv's
 * conversion constant. */
void GXProject(f32 x, f32 y, f32 z, const f32 mtx[3][4], const f32 *pm, const f32 *vp, f32 *sx, f32 *sy, f32 *sz) {
    f32 ex;
    f32 ey;
    f32 ez;
    f32 xc;
    f32 yc;
    f32 zc;
    f32 wc;

    ex = mtx[0][3] + ((mtx[0][2] * z) + ((mtx[0][0] * x) + (mtx[0][1] * y)));
    ey = mtx[1][3] + ((mtx[1][2] * z) + ((mtx[1][0] * x) + (mtx[1][1] * y)));
    ez = mtx[2][3] + ((mtx[2][2] * z) + ((mtx[2][0] * x) + (mtx[2][1] * y)));
    if (pm[0] == 0.0f) {
        xc = (ex * pm[1]) + (ez * pm[2]);
        yc = (ey * pm[3]) + (ez * pm[4]);
        zc = pm[6] + (ez * pm[5]);
        wc = 1.0f / -ez;
    } else {
        xc = pm[2] + (ex * pm[1]);
        yc = pm[4] + (ey * pm[3]);
        zc = pm[6] + (ez * pm[5]);
        wc = 1.0f;
    }
    *sx = (vp[2] / 2.0f) + (vp[0] + (wc * (xc * vp[2] / 2.0f)));
    *sy = (vp[3] / 2.0f) + (vp[1] + (wc * (-yc * vp[3] / 2.0f)));
    *sz = vp[5] + (wc * (zc * (vp[5] - vp[4])));
}
#endif

#if VERSION == VERSION_PAL
static void __GXSetProjection(void) {
    u32 reg = 0x00061020;

    GX_WRITE_U8(GX_LOAD_XF_REG);
    GX_WRITE_U32(reg);
    WriteProjPS(gx->projMtx, &GXWGFifo);
    GX_WRITE_U32(gx->projType);
}

void GXSetProjection(const Mtx44 proj, GXProjectionType type) {
    gx->projType = type;
    gx->projMtx[0] = proj[0][0];
    gx->projMtx[2] = proj[1][1];
    gx->projMtx[4] = proj[2][2];
    gx->projMtx[5] = proj[2][3];
    if (type == GX_ORTHOGRAPHIC) {
        gx->projMtx[1] = proj[0][3];
        gx->projMtx[3] = proj[1][3];
    } else {
        gx->projMtx[1] = proj[0][2];
        gx->projMtx[3] = proj[1][2];
    }

    __GXSetProjection();
    gx->bpSentNot = 1;
}
#else
void GXSetProjection(const Mtx44 proj, GXProjectionType type) {
// Hardware or OS state can change asynchronously.
    volatile void *fifo; // fzgx-allow: S2 SDK asynchronous state
    u32 reg;
    gx->projType = type;
    gx->projMtx[0] = proj[0][0];
    gx->projMtx[2] = proj[1][1];
    gx->projMtx[4] = proj[2][2];
    gx->projMtx[5] = proj[2][3];
    if (type == GX_ORTHOGRAPHIC) {
        gx->projMtx[1] = proj[0][3];
        gx->projMtx[3] = proj[1][3];
    } else {
        gx->projMtx[1] = proj[0][2];
        gx->projMtx[3] = proj[1][2];
    }
    reg = 0x00061020;
    GXWGFifo.u8 = (u8)(0x10);
    GXWGFifo.u32 = (u32)(reg);
    do {
        GXWGFifo.f32 = (f32)(gx->projMtx[0]);
        ;
    } while (0);
    do {
        GXWGFifo.f32 = (f32)(gx->projMtx[1]);
        ;
    } while (0);
    do {
        GXWGFifo.f32 = (f32)(gx->projMtx[2]);
        ;
    } while (0);
    do {
        GXWGFifo.f32 = (f32)(gx->projMtx[3]);
        ;
    } while (0);
    do {
        GXWGFifo.f32 = (f32)(gx->projMtx[4]);
        ;
    } while (0);
    do {
        GXWGFifo.f32 = (f32)(gx->projMtx[5]);
        ;
    } while (0);
    do {
        GXWGFifo.u32 = (u32)(gx->projType);
    } while (0);
    gx->bpSentNot = ((GXBool)1);
}
#endif

#if VERSION == VERSION_PAL
void GXSetProjectionv(f32 *values) {
    gx->projType = values[0] == 0.0f ? GX_PERSPECTIVE : GX_ORTHOGRAPHIC;
    Copy6Floats(&values[1], gx->projMtx);

    __GXSetProjection();
    gx->bpSentNot = 1;
}

void GXGetProjectionv(f32 *out) {
    out[0] = (u32)gx->projType != GX_PERSPECTIVE ? 1.0f : 0.0f;
    Copy6Floats(gx->projMtx, &out[1]);
}
#else
extern u32 __cvt_fp2unsigned(f32);

void GXSetProjectionv(f32* values) {
    u32 first = __cvt_fp2unsigned(values[0]);
    GXData * context = gx;

    context->projType = first;
    context->projMtx[0] = values[1];
    context->projMtx[1] = values[2];
    context->projMtx[2] = values[3];
    context->projMtx[3] = values[4];
    context->projMtx[4] = values[5];
    context->projMtx[5] = values[6];

    GXWGFifo.u8 = 0x10;
    GXWGFifo.u32 = 0x00061020;
    GXWGFifo.f32 = context->projMtx[0];
    GXWGFifo.f32 = context->projMtx[1];
    GXWGFifo.f32 = context->projMtx[2];
    GXWGFifo.f32 = context->projMtx[3];
    GXWGFifo.f32 = context->projMtx[4];
    GXWGFifo.f32 = context->projMtx[5];
    GXWGFifo.u32 = context->projType;
    context->bpSentNot = 1;
}

void GXGetProjectionv(f32* out) {
    GXData * context = gx;
    out[0] = (f32)context->projType;
    out[1] = context->projMtx[0];
    out[2] = context->projMtx[1];
    out[3] = context->projMtx[2];
    out[4] = context->projMtx[3];
    out[5] = context->projMtx[4];
    out[6] = context->projMtx[5];
}
#endif

void GXLoadPosMtxImm(const f32 mtx[3][4], u32 id) {
    u32 reg;
    u32 addr;

    addr = id * 4;
    reg = addr | 0xB0000;
    GXWGFifo.u8 = 0x10;
    GXWGFifo.u32 = reg;
    WriteMTXPS4x3(mtx, &GXWGFifo);
}

void GXLoadNrmMtxImm(const f32 mtx[3][4], u32 id) {
    u32 reg;
    u32 addr;

    addr = id * 3 + 0x400;
    reg = addr | 0x80000;
    GXWGFifo.u8 = 0x10;
    GXWGFifo.u32 = reg;
    WriteMTXPS3x3from3x4(mtx, &GXWGFifo);
}

extern void __GXSetMatrixIndex(GXAttr index);

void GXSetCurrentMtx(u32 value) {
    SET_REG_FIELD(gx->matIdxA, 6, 0, value);
    __GXSetMatrixIndex(0);
}

void GXLoadTexMtxImm(const f32 mtx[3][4], u32 id, s32 type) {
    u32 command;
    u32 count;
    u32 addr;

    if (id >= 64) {
        addr = (id - 64) * 4 + 0x500;
    } else {
        addr = id * 4;
    }
    if (type == 1) {
        count = 8;
    } else {
        count = 12;
    }
    command = (count - 1) << 16;
    GXWGFifo.u8 = 0x10;
    GXWGFifo.u32 = addr | command;
    if (type == 0) {
        WriteMTXPS4x3(mtx, &GXWGFifo);
    } else {
        WriteMTXPS4x2(mtx, &GXWGFifo);
    }
}

#if VERSION == VERSION_PAL
void __GXSetViewport(void) {
    f32 sx;
    f32 sy;
    f32 sz;
    f32 ox;
    f32 oy;
    f32 oz;
    f32 zmin;
    f32 zmax;
    u32 reg;

    sx = gx->vpWd / 2.0f;
    sy = -gx->vpHt / 2.0f;
    ox = 342.0f + (gx->vpLeft + (gx->vpWd / 2.0f));
    oy = 342.0f + (gx->vpTop + (gx->vpHt / 2.0f));

    zmin = gx->vpNearz * gx->zScale;
    zmax = gx->vpFarz * gx->zScale;

    sz = zmax - zmin;
    oz = zmax + gx->zOffset;

    reg = 0x5101A;
    GX_WRITE_U8(GX_LOAD_XF_REG);
    GX_WRITE_U32(reg);
    GX_WRITE_F32(sx);
    GX_WRITE_F32(sy);
    GX_WRITE_F32(sz);
    GX_WRITE_F32(ox);
    GX_WRITE_F32(oy);
    GX_WRITE_F32(oz);
}

void GXSetViewportJitter(f32 left, f32 top, f32 width, f32 height, f32 near_z, f32 far_z, u32 field) {
    if (field == 0) {
        top -= 0.5f;
    }

    gx->vpLeft = left;
    gx->vpTop = top;
    gx->vpWd = width;
    gx->vpHt = height;
    gx->vpNearz = near_z;
    gx->vpFarz = far_z;

    __GXSetViewport();
    gx->bpSentNot = 1;
}
#else
extern void __GXSetRange(f32 near_z, f32 side_x);

void GXSetViewportJitter(f32 left, f32 top, f32 width, f32 height, f32 near_z, f32 far_z, u32 field) {
    f32 sx;
    f32 sy;
    f32 sz;
    f32 ox;
    f32 oy;
    f32 oz;
    f32 zmin;
    f32 zmax;
    f32 half_height;

    if (field == 0) {
        top -= 0.5f;
    }
    sx = width / 2.0f;
    sy = -height / 2.0f;
    ox = 342.0f + (left + (width / 2.0f));
    half_height = height / 2.0f;
    oy = 342.0f + (top + half_height);
    zmin = 1.6777215e7f * near_z;
    zmax = 1.6777215e7f * far_z;
    sz = zmax - zmin;
    oz = zmax;
    gx->vpLeft = left;
    gx->vpTop = top;
    gx->vpWd = width;
    gx->vpHt = height;
    gx->vpNearz = near_z;
    gx->vpFarz = far_z;
    if (gx->fgRange != 0) {
        __GXSetRange(near_z, gx->fgSideX);
    }
    GXWGFifo.u8 = 0x10;
    GXWGFifo.u32 = 0x5101a;
    GXWGFifo.f32 = sx;
    GXWGFifo.f32 = sy;
    GXWGFifo.f32 = sz;
    GXWGFifo.f32 = ox;
    GXWGFifo.f32 = oy;
    GXWGFifo.f32 = oz;
    gx->bpSentNot = 1;
}
#endif

void GXSetViewport(f32 left, f32 top, f32 width, f32 height, f32 near_z, f32 far_z) {
    GXSetViewportJitter(left, top, width, height, near_z, far_z, 1);
}

#if VERSION == VERSION_PAL
void GXGetViewportv(f32 *out) {
    Copy6Floats(&gx->vpLeft, out);
}
#else
void GXGetViewportv(f32* out) {
    GXData * context = gx;
    out[0] = context->vpLeft;
    out[1] = context->vpTop;
    out[2] = context->vpWd;
    out[3] = context->vpHt;
    out[4] = context->vpNearz;
    out[5] = context->vpFarz;
}
#endif

void GXSetScissor(u32 left, u32 top, u32 width, u32 height) {
    u32 y1, x1, y2, x2;

    y1 = top + 342;
    x1 = left + 342;
    y2 = y1 + height - 1;
    x2 = x1 + width - 1;

    SET_REG_FIELD(gx->suScis0, 11, 0, y1);
    SET_REG_FIELD(gx->suScis0, 11, 12, x1);
    SET_REG_FIELD(gx->suScis1, 11, 0, y2);
    SET_REG_FIELD(gx->suScis1, 11, 12, x2);

    GX_WRITE_RAS_REG(gx->suScis0);
    GX_WRITE_RAS_REG(gx->suScis1);
    gx->bpSentNot = 0;
}

void GXGetScissor(u32 *left, u32 *top, u32 *width, u32 *height) {
    u32 y0 = gx->suScis0 & 0x7ff;
    u32 x0 = (gx->suScis0 & 0x7ff000) >> 12;
    u32 y1 = gx->suScis1 & 0x7ff;
    u32 x1 = (gx->suScis1 & 0x7ff000) >> 12;

    *left = x0 - 342;
    *top = y0 - 342;
    *width = x1 - x0 + 1;
    *height = y1 - y0 + 1;
}

void GXSetScissorBoxOffset(s32 x, s32 y) {
    u32 reg = 0;
    u32 hx;
    u32 hy;

    hx = (u32)(x + 342) >> 1;
    hy = (u32)(y + 342) >> 1;

    SET_REG_FIELD(reg, 10, 0, hx);
    SET_REG_FIELD(reg, 10, 10, hy);
    SET_REG_FIELD(reg, 8, 24, 0x59);
    GX_WRITE_RAS_REG(reg);
    gx->bpSentNot = 0;
}

void GXSetClipMode(GXClipMode mode) {
    GXWGFifo.s8 = GX_FIFO_CMD_LOAD_XF_REG;
    GXWGFifo.s32 = (GX_XF_REG_CLIPDISABLE);
    ;
    GXWGFifo.s32 = (mode);
    ;
    gx->bpSentNot = ((GXBool)1);
}

// Hardware or OS state can change asynchronously.

void __GXSetMatrixIndex(GXAttr index) {
    if (index < GX_VA_TEX4MTXIDX) {
        GXWGFifo.s8 = GX_FIFO_CMD_LOAD_CP_REG;
        GXWGFifo.s8 = (GX_CP_REG_MTXIDXA);
        GXWGFifo.s32 = (gx->matIdxA);
        ;
        GXWGFifo.s8 = GX_FIFO_CMD_LOAD_XF_REG;
        GXWGFifo.s32 = (GX_XF_REG_MATRIXINDEX0);
        ;
        GXWGFifo.s32 = (gx->matIdxA);
        ;
    } else {
        GXWGFifo.s8 = GX_FIFO_CMD_LOAD_CP_REG;
        GXWGFifo.s8 = (GX_CP_REG_MTXIDXB);
        GXWGFifo.s32 = (gx->matIdxB);
        ;
        GXWGFifo.s8 = GX_FIFO_CMD_LOAD_XF_REG;
        GXWGFifo.s32 = (GX_XF_REG_MATRIXINDEX1);
        ;
        GXWGFifo.s32 = (gx->matIdxB);
        ;
    }
    gx->bpSentNot = ((GXBool)1);
}
