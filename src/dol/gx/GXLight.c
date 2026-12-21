#include <dolphin/gx.h>
#include <dolphin/gx/GXPriv.h>
#include "types.h"
#include "ppc_intrinsics.h"
#include "psvec_fifo.h"
#include "dolphin/hw_regs.h"
#include <types.h>

typedef struct _GXLightObj {
    u32 dummy[16];
} GXLightObj;

struct __GXLightObjInt_struct {
    u32 reserved[3];
    u32 Color;
    f32 a[3];
    f32 k[3];
    f32 lpos[3];
    f32 ldir[3];
};

extern f32 cosf(f32);

void GXInitLightSpot(GXLightObj *lt_obj, f32 cutoff, GXSpotFn spot_func) {
    f32 a0, a1, a2;
    f32 d, cr;
    struct __GXLightObjInt_struct *obj;

    if (cutoff <= 0.0f || cutoff > 90.0f)
        spot_func = GX_SP_OFF;

    cr = cosf((3.14159265358979323846f * cutoff) / 180.0f);

    obj = (struct __GXLightObjInt_struct *)lt_obj;

    switch (spot_func) {
    case GX_SP_FLAT:
        a0 = -1000.0f * cr;
        a1 = 1000.0f;
        a2 = 0.0f;
        break;
    case GX_SP_COS:
        a1 = 1.0f / (1.0f - cr);
        a0 = -cr * a1;
        a2 = 0.0f;
        break;
    case GX_SP_COS2:
        a2 = 1.0f / (1.0f - cr);
        a1 = -cr * a2;
        a0 = 0.0f;
        break;
    case GX_SP_SHARP:
        d = 1.0f / ((1.0f - cr) * (1.0f - cr));
        a0 = (cr * (cr - 2.0f)) * d;
        a1 = 2.0f * d;
        a2 = -d;
        break;
    case GX_SP_RING1:
        d = 1.0f / ((1.0f - cr) * (1.0f - cr));
        a2 = -4.0f * d;
        a0 = a2 * cr;
        a1 = (4.0f * (1.0f + cr)) * d;
        break;
    case GX_SP_RING2:
        d = 1.0f / ((1.0f - cr) * (1.0f - cr));
        a0 = (2.0f * cr * cr) * d;
        a0 = 1.0f - a0;
        a1 = (4.0f * cr) * d;
        a2 = -2.0f * d;
        break;
    case GX_SP_OFF:
    default:
        a0 = 1.0f;
        a1 = 0.0f;
        a2 = a1;
        break;
    }

    obj->a[0] = a0;
    obj->a[1] = a1;
    obj->a[2] = a2;
}

void (*DVDLowClearCallback())(u32);

void GXInitLightDistAttn(GXLightObj *lt_obj, f32 ref_dist, f32 ref_br, GXDistAttnFn dist_func) {
    f32 k0, k1, k2;
    struct __GXLightObjInt_struct *obj;
    obj = (struct __GXLightObjInt_struct *)lt_obj;
    if (ref_dist < 0.0f)
        dist_func = GX_DA_OFF;
    if (ref_br <= 0.0f || ref_br >= 1.0f)
        dist_func = GX_DA_OFF;
    switch (dist_func) {
    case GX_DA_GENTLE:
        k0 = 1.0f;
        k1 = (1.0f - ref_br) / (ref_br * ref_dist);
        k2 = 0.0f;
        break;
    case GX_DA_MEDIUM:
        k0 = 1.0f;
        k1 = (0.5f * (1.0f - ref_br)) / (ref_br * ref_dist);
        k2 = (0.5f * (1.0f - ref_br)) / (ref_br * ref_dist * ref_dist);
        break;
    case GX_DA_STEEP:
        k0 = 1.0f;
        k1 = 0.0f;
        k2 = (1.0f - ref_br) / (ref_br * ref_dist * ref_dist);
        break;
    case GX_DA_OFF:
    default:
        k0 = 1.0f;
        k1 = 0.0f;
        k2 = 0.0f;
        break;
    }
    obj->k[0] = k0;
    obj->k[1] = k1;
    obj->k[2] = k2;
}

struct fn_80035680_Arg1 {
    u8 pad_0[0x28];
    f32 unk_28;
    f32 unk_2C;
    f32 unk_30;
};

void GXInitLightPos(f32 arg0, struct fn_80035680_Arg1 *arg1, f32 arg2, f32 arg3) {
    arg1->unk_28 = arg0;
    arg1->unk_2C = arg2;
    arg1->unk_30 = arg3;
}

struct fn_80035690_Arg3 {
    u8 pad_0[0x34];
    f32 unk_34;
    f32 unk_38;
    f32 unk_3C;
};

f32 GXInitLightDir(f32 arg0, f32 arg1, f32 arg2, struct fn_80035690_Arg3 *arg3) {
    arg3->unk_34 = (-arg0);
    arg3->unk_38 = (-arg1);
    arg3->unk_3C = (-arg2);
    return (-arg1);
}

struct fn_800356AC_Arg0 {
    u8 pad_0[0xC];
    u32 unk_C;
};
struct fn_800356AC_Arg1 {
    u32 unk_0;
};

void GXInitLightColor(struct fn_800356AC_Arg0 *arg0, struct fn_800356AC_Arg1 *arg1) {
    arg0->unk_C = arg1->unk_0;
}

void GXLoadLightObjImm(void *light_obj, u32 light_id) {
    u32 index;
    u32 addr;

    index = 31 - PPC_CNTLZW(light_id);
    addr = (index & 7) * 16 + 0x600;
    GXWGFifo.u8 = 0x10;
    GXWGFifo.u32 = addr | 0xF0000;
    WriteLightObjPS(light_obj, &GXWGFifo);
    gx->bpSentNot = 1;
}


void GXSetChanAmbColor(GXChannelID chan, GXColor amb_color) {
    u32 reg;
    u32 colIdx;

    switch (chan) {
    case GX_COLOR0:
        reg = gx->ambColor[GX_COLOR0];
        SET_REG_FIELD_MASK(reg, 24, 8, GXCOLOR_AS_U32(amb_color) >> 8);
        colIdx = 0;
        break;
    case GX_COLOR1:
        reg = gx->ambColor[GX_COLOR1];
        SET_REG_FIELD_MASK(reg, 24, 8, GXCOLOR_AS_U32(amb_color) >> 8);
        colIdx = 1;
        break;
    case GX_ALPHA0:
        reg = gx->ambColor[GX_COLOR0];
        SET_REG_FIELD(reg, 8, 0, amb_color.a);
        colIdx = 0;
        break;
    case GX_ALPHA1:
        reg = gx->ambColor[GX_COLOR1];
        SET_REG_FIELD(reg, 8, 0, amb_color.a);
        colIdx = 1;
        break;
    case GX_COLOR0A0:
        reg = GXCOLOR_AS_U32(amb_color);
        colIdx = 0;
        break;
    case GX_COLOR1A1:
        reg = GXCOLOR_AS_U32(amb_color);
        colIdx = 1;
        break;
    default:
        return;
    }

    GX_WRITE_XF_REG(colIdx + 10, reg);
    gx->bpSentNot = 1;
    gx->ambColor[colIdx] = reg;
}

void GXSetChanMatColor(GXChannelID chan, GXColor mat_color) {
    u32 reg;
    u32 colIdx;

    switch (chan) {
    case GX_COLOR0:
        reg = gx->matColor[GX_COLOR0];
        SET_REG_FIELD_MASK(reg, 24, 8, GXCOLOR_AS_U32(mat_color) >> 8);
        colIdx = 0;
        break;
    case GX_COLOR1:
        reg = gx->matColor[GX_COLOR1];
        SET_REG_FIELD_MASK(reg, 24, 8, GXCOLOR_AS_U32(mat_color) >> 8);
        colIdx = 1;
        break;
    case GX_ALPHA0:
        reg = gx->matColor[GX_COLOR0];
        SET_REG_FIELD(reg, 8, 0, mat_color.a);
        colIdx = 0;
        break;
    case GX_ALPHA1:
        reg = gx->matColor[GX_COLOR1];
        SET_REG_FIELD(reg, 8, 0, mat_color.a);
        colIdx = 1;
        break;
    case GX_COLOR0A0:
        reg = GXCOLOR_AS_U32(mat_color);
        colIdx = 0;
        break;
    case GX_COLOR1A1:
        reg = GXCOLOR_AS_U32(mat_color);
        colIdx = 1;
        break;
    default:
        return;
    }

    GX_WRITE_XF_REG(colIdx + 12, reg);
    gx->bpSentNot = 1;
    gx->matColor[colIdx] = reg;
}


void GXSetNumChans(u8 nChans) {

    SET_REG_FIELD(gx->genMode, 3, 4, nChans);
    GX_WRITE_XF_REG(9, nChans);
    gx->dirtyState |= 4;
}


void GXSetChanCtrl(GXChannelID chan, GXBool enable, GXColorSrc amb_src, GXColorSrc mat_src, u32 light_mask, GXDiffuseFn diff_fn, GXAttnFn attn_fn) {
    u32 reg;
    u32 idx;

    idx = chan & 0x3;

    reg = 0;
    SET_REG_FIELD(reg, 1, 1, enable);
    SET_REG_FIELD(reg, 1, 0, mat_src);
    SET_REG_FIELD(reg, 1, 6, amb_src);
    
    SET_REG_FIELD(reg, 2, 7, (attn_fn == 0) ? 0 : diff_fn);
    SET_REG_FIELD(reg, 1, 9, (attn_fn != 2));
    SET_REG_FIELD(reg, 1, 10, (attn_fn != 0));

    SET_REG_FIELD_MASK(reg, 4, 2, light_mask & 0xF);
    SET_REG_FIELD_MASK(reg, 4, 11, (light_mask >> 4) & 0xF);

    GX_WRITE_XF_REG(idx + 14, reg);
    
    if (chan == GX_COLOR0A0) {
        GX_WRITE_XF_REG(16, reg);
    } else if (chan == GX_COLOR1A1) {
        GX_WRITE_XF_REG(17, reg);
    }

    gx->bpSentNot = 1;
}
