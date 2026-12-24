#include <dolphin/gx.h>
#include <dolphin/gx/GXPriv.h>
#include <types.h>
#include "sdk_addresses.h"
#include "types.h"
#include "dolphin/hw_regs.h"

static struct GXTevData gx_tev_op_table = {
    {0xC008F8AFU, 0xC008A89FU, 0xC008AC8FU, 0xC008FFF8U, 0xC008FFFAU},
    {0xC008F80FU, 0xC008089FU, 0xC0080C8FU, 0xC008FFF8U, 0xC008FFF0U},
    {0xC108F2F0U, 0xC108FFD0U, 0xC108F2F0U, 0xC108FFC0U, 0xC108FFD0U},
    {0xC108F070U, 0xC108FF80U, 0xC108F070U, 0xC108FFC0U, 0xC108FF80U}
};

void GXSetTevOp(GXTevStageID stage, GXTevMode mode) {
    struct GXTevData *data = &gx_tev_op_table;

    u32 *color;
    u32 *alpha;
    u32 tevReg;
    if (stage == GX_TEVSTAGE0) {
        color = ((u32 *)((u8 *)data + (uintptr_t) & ((struct GXTevData *)0)->TEVCOpTableST0) + mode);
        alpha = ((u32 *)((u8 *)data + (uintptr_t) & ((struct GXTevData *)0)->TEVAOpTableST0) + mode);
    } else {
        color = ((u32 *)((u8 *)data + (uintptr_t) & ((struct GXTevData *)0)->TEVCOpTableST1) + mode);
        alpha = ((u32 *)((u8 *)data + (uintptr_t) & ((struct GXTevData *)0)->TEVAOpTableST1) + mode);
    }
    tevReg = gx->tevc[stage];
    tevReg = (*color & ~0xFF000000) | (tevReg & 0xFF000000);
    do {
        GXWGFifo.u8 = (u8)(0x61);
        GXWGFifo.u32 = (u32)(tevReg);
        ;
    } while (0);
    gx->tevc[stage] = tevReg;
    tevReg = gx->teva[stage];
    tevReg = (*alpha & ~0xFF00000F) | (tevReg & 0xFF00000F);
    do {
        GXWGFifo.u8 = (u8)(0x61);
        GXWGFifo.u32 = (u32)(tevReg);
        ;
    } while (0);
    gx->teva[stage] = tevReg;
    gx->bpSentNot = ((GXBool)0);
}


void GXSetTevColorIn(s32 stage, s32 a, s32 b, s32 c, s32 d) {
    u32 reg = gx->tevc[stage];

    SET_REG_FIELD_RLWIMI(reg, 4, 12, a);
    *(volatile u8 *)GX_FIFO_BASE = 0x61;  /* fzgx-allow: A2,S2 GX write-gather FIFO (hw_regs.h) */
    SET_REG_FIELD_RLWIMI(reg, 4, 8, b);
    SET_REG_FIELD_RLWIMI(reg, 4, 4, c);
    SET_REG_FIELD_RLWIMI(reg, 4, 0, d);
    *(volatile u32 *)GX_FIFO_BASE = reg;  /* fzgx-allow: A2,S2 GX write-gather FIFO (hw_regs.h) */
    gx->tevc[stage] = reg;
    gx->bpSentNot = 0;
}

void GXSetTevAlphaIn(s32 stage, s32 a, s32 b, s32 c, s32 d) {
    u32 reg = gx->teva[stage];

    SET_REG_FIELD_RLWIMI(reg, 3, 13, a);
    SET_REG_FIELD_RLWIMI(reg, 3, 10, b);
    SET_REG_FIELD_RLWIMI(reg, 3, 7, c);
    SET_REG_FIELD_RLWIMI(reg, 3, 4, d);
    GX_WRITE_RAS_REG(reg);
    gx->teva[stage] = reg;
    gx->bpSentNot = 0;
}

void GXSetTevColorOp(s32 stage, s32 op, s32 bias, s32 scale, u8 clamp, s32 out_reg) {
    u32 reg = gx->tevc[stage];

    SET_REG_FIELD_RLWIMI(reg, 1, 18, op & 1);
    if (op <= 1) {
        SET_REG_FIELD_RLWIMI(reg, 2, 20, scale);
        SET_REG_FIELD_RLWIMI(reg, 2, 16, bias);
    } else {
        SET_REG_FIELD_RLWIMI(reg, 2, 20, (op >> 1) & 3);
        SET_REG_FIELD_RLWIMI(reg, 2, 16, 3);
    }
    SET_REG_FIELD_RLWIMI(reg, 1, 19, clamp);
    SET_REG_FIELD_RLWIMI(reg, 2, 22, out_reg);
    GX_WRITE_RAS_REG(reg);
    gx->tevc[stage] = reg;
    gx->bpSentNot = 0;
}

void GXSetTevAlphaOp(s32 stage, s32 op, s32 bias, s32 scale, u8 clamp, s32 out_reg) {
    u32 reg = gx->teva[stage];

    SET_REG_FIELD_RLWIMI(reg, 1, 18, op & 1);
    if (op <= 1) {
        SET_REG_FIELD_RLWIMI(reg, 2, 20, scale);
        SET_REG_FIELD_RLWIMI(reg, 2, 16, bias);
    } else {
        SET_REG_FIELD_RLWIMI(reg, 2, 20, (op >> 1) & 3);
        SET_REG_FIELD_RLWIMI(reg, 2, 16, 3);
    }
    SET_REG_FIELD_RLWIMI(reg, 1, 19, clamp);
    SET_REG_FIELD_RLWIMI(reg, 2, 22, out_reg);
    GX_WRITE_RAS_REG(reg);
    gx->teva[stage] = reg;
    gx->bpSentNot = 0;
}


void GXSetTevColor(s32 id, GXColor color) {
    u32 reg_ra = 0;
    u32 reg_bg = 0;

    SET_REG_FIELD(reg_ra, 11, 0, color.r);
    SET_REG_FIELD(reg_ra, 11, 12, color.a);
    SET_REG_FIELD(reg_ra, 8, 24, 0xe0 + id * 2);
    SET_REG_FIELD(reg_bg, 11, 0, color.b);
    SET_REG_FIELD(reg_bg, 11, 12, color.g);
    SET_REG_FIELD(reg_bg, 8, 24, 0xe1 + id * 2);
    GX_WRITE_RAS_REG(reg_ra);
    GX_WRITE_RAS_REG(reg_bg);
    GX_WRITE_RAS_REG(reg_bg);
    GX_WRITE_RAS_REG(reg_bg);
    gx->bpSentNot = 0;
}

void GXSetTevColorS10(s32 id, GXColorS10 color) {
    u32 reg_ra = 0;
    u32 reg_bg = 0;

    SET_REG_FIELD(reg_ra, 11, 0, color.r & 0x7ff);
    SET_REG_FIELD(reg_ra, 11, 12, color.a & 0x7ff);
    SET_REG_FIELD(reg_ra, 8, 24, 0xe0 + id * 2);
    SET_REG_FIELD(reg_bg, 11, 0, color.b & 0x7ff);
    SET_REG_FIELD(reg_bg, 11, 12, color.g & 0x7ff);
    SET_REG_FIELD(reg_bg, 8, 24, 0xe1 + id * 2);
    GX_WRITE_RAS_REG(reg_ra);
    GX_WRITE_RAS_REG(reg_bg);
    GX_WRITE_RAS_REG(reg_bg);
    GX_WRITE_RAS_REG(reg_bg);
    gx->bpSentNot = 0;
}

void GXSetTevKColor(s32 id, GXColor color) {
    u32 reg_ra = 0;
    u32 reg_bg = 0;

    SET_REG_FIELD(reg_ra, 8, 0, color.r);
    SET_REG_FIELD(reg_ra, 8, 12, color.a);
    SET_REG_FIELD(reg_ra, 4, 20, 8);
    SET_REG_FIELD(reg_ra, 8, 24, 0xe0 + id * 2);
    SET_REG_FIELD(reg_bg, 8, 0, color.b);
    SET_REG_FIELD(reg_bg, 8, 12, color.g);
    SET_REG_FIELD(reg_bg, 4, 20, 8);
    SET_REG_FIELD(reg_bg, 8, 24, 0xe1 + id * 2);
    GX_WRITE_RAS_REG(reg_ra);
    GX_WRITE_RAS_REG(reg_bg);
    gx->bpSentNot = 0;
}

void GXSetTevKColorSel(GXTevStageID stage, GXTevKColorSel sel) {
    u32* Kreg;

    Kreg = &gx->tevKsel[stage >> 1];
    if (stage & 1) {
        SET_REG_FIELD(*Kreg, 5, 14, sel);
    } else {
        SET_REG_FIELD(*Kreg, 5, 4, sel);
    }

    GX_WRITE_RAS_REG(*Kreg);
    gx->bpSentNot = 0;
}

void GXSetTevKAlphaSel(GXTevStageID stage, GXTevKAlphaSel sel) {
    u32* Kreg;

    Kreg = &gx->tevKsel[stage >> 1];
    if (stage & 1) {
        SET_REG_FIELD(*Kreg, 5, 19, sel);
    } else {
        SET_REG_FIELD(*Kreg, 5, 9, sel);
    }

    GX_WRITE_RAS_REG(*Kreg);
    gx->bpSentNot = 0;
}

void GXSetTevSwapMode(GXTevStageID stage, GXTevSwapSel ras_sel, GXTevSwapSel tex_sel) {
    u32* pTevReg;

    pTevReg = &gx->teva[stage];
    SET_REG_FIELD(*pTevReg, 2, 0, ras_sel);
    SET_REG_FIELD(*pTevReg, 2, 2, tex_sel);

    GX_WRITE_RAS_REG(*pTevReg);
    gx->bpSentNot = 0;
}

void GXSetTevSwapModeTable(GXTevSwapSel table, GXTevColorChan red, GXTevColorChan green, GXTevColorChan blue, GXTevColorChan alpha) {
    u32* Kreg;
    int index = table * 2;

    Kreg = &gx->tevKsel[index];
    SET_REG_FIELD(*Kreg, 2, 0, red);
    SET_REG_FIELD(*Kreg, 2, 2, green);

    GX_WRITE_RAS_REG(*Kreg);

    Kreg = &gx->tevKsel[table * 2 + 1];
    SET_REG_FIELD(*Kreg, 2, 0, blue);
    SET_REG_FIELD(*Kreg, 2, 2, alpha);

    GX_WRITE_RAS_REG(*Kreg);
    gx->bpSentNot = 0;
}

void GXSetAlphaCompare(GXCompare comp0, u8 ref0, GXAlphaOp op, GXCompare comp1, u8 ref1) {
    u32 reg;

    reg = 0xF3000000;

    SET_REG_FIELD(reg, 8, 0, ref0);
    SET_REG_FIELD(reg, 8, 8, ref1);
    SET_REG_FIELD(reg, 3, 16, comp0);
    SET_REG_FIELD(reg, 3, 19, comp1);
    SET_REG_FIELD(reg, 2, 22, op);

    GX_WRITE_RAS_REG(reg);
    gx->bpSentNot = 0;
}

void GXSetZTexture(GXZTexOp op, GXTexFmt fmt, u32 bias) {
    u32 zenv0;
    u32 zenv1;
    u32 type;

    zenv0 = 0;
    SET_REG_FIELD(zenv0, 24, 0, bias);
    SET_REG_FIELD(zenv0, 8, 24, 0xF4);

    zenv1 = 0;
    switch (fmt) {
    case GX_TF_Z8:
        type = 0;
        break;
    case GX_TF_Z16:
        type = 1;
        break;
    case GX_TF_Z24X8:
        type = 2;
        break;
    default:
        type = 2;
        break;
    }

    SET_REG_FIELD(zenv1, 2, 0, type);
    SET_REG_FIELD(zenv1, 2, 2, op);
    SET_REG_FIELD(zenv1, 8, 24, 0xF5);

    GX_WRITE_RAS_REG(zenv0);
    GX_WRITE_RAS_REG(zenv1);
    gx->bpSentNot = 0;
}

static int gx_tev_order_color_table[10] = {
    0, 1, 0, 1, 0, 1, 7, 5, 6, 0
};

void GXSetTevOrder(GXTevStageID stage, GXTexCoordID coord, GXTexMapID map, GXChannelID color) {
    u32* ptref;
    u32 tmap;
    u32 tcoord;

    ptref = &gx->tref[stage / 2];
    gx->texmapId[stage] = map;

    tmap = map & ~GX_TEX_DISABLE;
    tmap = (tmap >= GX_MAX_TEXMAP) ? GX_TEXMAP0 : tmap;

    if (coord >= GX_MAX_TEXCOORD) {
        tcoord = GX_TEXCOORD0;
        gx->tevTcEnab = gx->tevTcEnab & ~(1 << stage);
    } else {
        tcoord = coord;
        gx->tevTcEnab = gx->tevTcEnab | (1 << stage);
    }

    if (stage & 1) {
        SET_REG_FIELD(*ptref, 3, 12, tmap);
        SET_REG_FIELD(*ptref, 3, 15, tcoord);
        SET_REG_FIELD(*ptref, 3, 19, (color == GX_COLOR_NULL) ? 7 : gx_tev_order_color_table[color]);
        SET_REG_FIELD(*ptref, 1, 18, (map != GX_TEXMAP_NULL && !(map & GX_TEX_DISABLE)));
    } else {
        SET_REG_FIELD(*ptref, 3, 0, tmap);
        SET_REG_FIELD(*ptref, 3, 3, tcoord);
        SET_REG_FIELD(*ptref, 3, 7, (color == GX_COLOR_NULL) ? 7 : gx_tev_order_color_table[color]);
        SET_REG_FIELD(*ptref, 1, 6, (map != GX_TEXMAP_NULL && !(map & GX_TEX_DISABLE)));
    }

    GX_WRITE_RAS_REG(*ptref);
    gx->bpSentNot = 0;
    gx->dirtyState |= 1;
}

void GXSetNumTevStages(u8 nStages) {

    SET_REG_FIELD(gx->genMode, 4, 10, nStages - 1);
    gx->dirtyState |= 4;
}
