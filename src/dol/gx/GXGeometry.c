#include "dolphin/gx/GXInternal.h"
#include <types.h>
#include "sdk_addresses.h"
#include "types.h"
#include <dolphin/gx.h>
#include <dolphin/gx/GXPriv.h>

void __GXSetGenMode(void);
void __GXSendFlushPrim(void);

/* The PAL library reads the dirty flags once, the USA and Japan one before every test. */
#define DIRTY_STATE VERSION_SELECT(gx->dirtyState, dState, gx->dirtyState)

void __GXSetDirtyState(void) {
#if VERSION == VERSION_PAL
    u32 dState = gx->dirtyState;
#endif

    if (DIRTY_STATE & GX_DIRTY_SU_TEX) {
        __GXSetSUTexRegs();
    }
    if (DIRTY_STATE & GX_DIRTY_BP_MASK) {
        __GXUpdateBPMask();
    }
    if (DIRTY_STATE & GX_DIRTY_GEN_MODE) {
        __GXSetGenMode();
    }
    if (DIRTY_STATE & GX_DIRTY_VCD) {
        __GXSetVCD();
    }
    if (DIRTY_STATE & GX_DIRTY_VAT) {
        __GXSetVAT();
    }
    if (DIRTY_STATE & GX_DIRTY_VLIM) {
        __GXCalculateVLim();
    }

    gx->dirtyState = 0;
}

void GXBegin(GXPrimitive type, GXVtxFmt vtxfmt, u16 nverts) {

    if (gx->dirtyState != 0) {
        __GXSetDirtyState();
    }

    if (*(u32*)&gx->vNumNot == 0) {  // checks both vNum and bpSentNot
        __GXSendFlushPrim();
    }
    GX_WRITE_U8(vtxfmt | type);
    GX_WRITE_U16(nverts);
}

void __GXSendFlushPrim(void) {
    u32 i;
    u32 sz = gx->vNum * gx->vLim;
    GX_WRITE_U8(0x98);
    GX_WRITE_U16(gx->vNum);
    for (i = 0; i < sz; i += 4) {
        GX_WRITE_U32(0);
    }
    gx->bpSentNot = 1;
}

void GXSetLineWidth(u8 width, GXTexOffset texOffsets) {
    SET_REG_FIELD(gx->lpSize, 8, 0, width);
    SET_REG_FIELD(gx->lpSize, 3, 16, texOffsets);
    GX_WRITE_RAS_REG(gx->lpSize);
    gx->bpSentNot = 0;
}

void GXSetPointSize(u8 pointSize, GXTexOffset texOffsets) {
    SET_REG_FIELD(gx->lpSize, 8, 8, pointSize);
    SET_REG_FIELD(gx->lpSize, 3, 19, texOffsets);
    GX_WRITE_RAS_REG(gx->lpSize);
    gx->bpSentNot = 0;
}

void GXEnableTexOffsets(GXTexCoordID coord, u8 line_enable, u8 point_enable) {

    SET_REG_FIELD(gx->suTs0[coord], 1, 18, line_enable);
    SET_REG_FIELD(gx->suTs0[coord], 1, 19, point_enable);
    GX_WRITE_RAS_REG(gx->suTs0[coord]);
    gx->bpSentNot = 0;
}


void GXSetCullMode(GXCullMode mode) {
    switch (mode) { /* the hardware numbers the two single-sided modes the other way round */
    case GX_CULL_FRONT:
        mode = GX_CULL_BACK;
        break;
    case GX_CULL_BACK:
        mode = GX_CULL_FRONT;
        break;
    }

    SET_REG_FIELD(gx->genMode, 2, 14, mode);
    gx->dirtyState |= GX_DIRTY_GEN_MODE;
}

void GXSetCoPlanar(GXBool enable) {
    u32 reg;

    SET_REG_FIELD(gx->genMode, 1, 19, enable);
    reg = 0xFE080000;
    GX_WRITE_RAS_REG(reg);
    GX_WRITE_RAS_REG(gx->genMode);
}

void __GXSetGenMode(void) {
    GX_WRITE_U8(0x61);
    GX_WRITE_U32(gx->genMode);
    gx->bpSentNot = 0;
}
