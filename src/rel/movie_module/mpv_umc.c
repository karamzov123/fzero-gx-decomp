#include "types.h"
#include "ppc_intrinsics.h"
#include "sfxmc.h"
#include "psvec_quant.h"
#include "sofdec/mpv_context.h"

extern void MPVUMC_CopyMacroblock(MPVBlockOffsets *offsets, MPVPlaneSet *source, MPVPlaneSet *destination);
/* The (1, 0) pair MPVUMC_AverageAddResidualBlocks loads to bias its paired-single averages. */
const f32 mpv_umc_average_bias[2] = {1.0f, 0.0f};
MPVMCFunction mpv_umc_luma_funcs[2][2][2];
MPVMCFunction mpv_umc_chroma_funcs[2][2][2];
extern void MPVUMC_PredictMacroblock(MPVContext *context, u8 *destination, MPVBlockOffsets *offsets, MPVPlaneSet *planes, const MPVMotionInfo *motion);
extern void MPVUMC_AverageAddResidualBlocks(MPVMacroblockSources *sources, MPVOutputBlocks *out, s32 cbp);
extern uintptr_t MPVUMC_AddResidualBlocks(MPVMacroblockSources *sources, MPVOutputBlocks *out, s32 cbp);
extern void MPVUMC_StoreIntraBlocks(u8 *src, MPVOutputBlocks *out, void *unused);
extern void MPVMC08_OneRef1p(MPVMCContext *context);
extern void MPVMC16_OneRef1p(MPVMCContext *context);
extern void MPVMC08_OneRefH2(MPVMCContext *context);
extern void MPVMC08_OneRefV2(MPVMCContext *context);
extern void MPVMC08_OneRefHV2(MPVMCContext *context);
extern void MPVMC16_OneRefH2(MPVMCContext *context);
extern void MPVMC16_OneRefV2(MPVMCContext *context);
extern void MPVMC16_OneRefHV2(MPVMCContext *context);

/* fzgx:begin MPVUMC_CopyMacroblock */

/* One 8x8 block row pair: two 8-byte rows a stride apart, then advance two rows. */
#define ROW2_DCBZ(_n) \
    PPC_DCBZ(d, 0); \
    pixels_a = *(f64 *)s; \
    PPC_DCBZ(d, (_n) * 8); \
    pixels_b = *(f64 *)(s + (_n) * 8); \
    s += (_n) * 16; \
    *(f64 *)d = pixels_a; \
    *(f64 *)(d + (_n) * 8) = pixels_b; \
    d += (_n) * 16

#define ROW2(_n) \
    pixels_a = *(f64 *)s; \
    pixels_b = *(f64 *)(s + (_n) * 8); \
    s += (_n) * 16; \
    *(f64 *)d = pixels_a; \
    *(f64 *)(d + (_n) * 8) = pixels_b; \
    d += (_n) * 16

/* One 16-byte row, then advance one row. */
#define ROW16_DCBZ(_n) \
    PPC_DCBZ(d, 0); \
    pixels_a = *(f64 *)s; \
    pixels_b = ((f64 *)s)[1]; \
    s += (_n) * 8; \
    *(f64 *)d = pixels_a; \
    ((f64 *)d)[1] = pixels_b; \
    d += (_n) * 8

#define ROW16(_n) \
    pixels_a = *(f64 *)s; \
    pixels_b = ((f64 *)s)[1]; \
    s += (_n) * 8; \
    *(f64 *)d = pixels_a; \
    ((f64 *)d)[1] = pixels_b; \
    d += (_n) * 8

void MPVUMC_CopyMacroblock(MPVBlockOffsets *offsets, MPVPlaneSet *source, MPVPlaneSet *destination) {
    s32 n;
    u8 *s;
    u8 *d;
    f64 pixels_a;
    f64 pixels_b;

    n = destination->chroma_stride / 8;
    if ((offsets->chroma & 0x1F) == 0) {
        s = source->planes[0] + offsets->chroma;
        d = destination->planes[0] + offsets->chroma;
        ROW2_DCBZ(n); ROW2_DCBZ(n); ROW2_DCBZ(n); ROW2_DCBZ(n);
        s = source->planes[1] + offsets->chroma;
        d = destination->planes[1] + offsets->chroma;
        ROW2_DCBZ(n); ROW2_DCBZ(n); ROW2_DCBZ(n); ROW2_DCBZ(n);
    } else {
        s = source->planes[0] + offsets->chroma;
        d = destination->planes[0] + offsets->chroma;
        ROW2(n); ROW2(n); ROW2(n); ROW2(n);
        s = source->planes[1] + offsets->chroma;
        d = destination->planes[1] + offsets->chroma;
        ROW2(n); ROW2(n); ROW2(n); ROW2(n);
    }

    n = destination->luma_stride / 8;
    if ((offsets->luma & 0x1F) == 0) {
        s = source->planes[2] + offsets->luma;
        d = destination->planes[2] + offsets->luma;
        ROW16_DCBZ(n); ROW16_DCBZ(n); ROW16_DCBZ(n); ROW16_DCBZ(n);
        ROW16_DCBZ(n); ROW16_DCBZ(n); ROW16_DCBZ(n); ROW16_DCBZ(n);
        ROW16_DCBZ(n); ROW16_DCBZ(n); ROW16_DCBZ(n); ROW16_DCBZ(n);
        ROW16_DCBZ(n); ROW16_DCBZ(n); ROW16_DCBZ(n); ROW16_DCBZ(n);
    } else {
        s = source->planes[2] + offsets->luma;
        d = destination->planes[2] + offsets->luma;
        ROW16(n); ROW16(n); ROW16(n); ROW16(n);
        ROW16(n); ROW16(n); ROW16(n); ROW16(n);
        ROW16(n); ROW16(n); ROW16(n); ROW16(n);
        ROW16(n); ROW16(n); ROW16(n); ROW16(n);
    }
}
/* fzgx:end MPVUMC_CopyMacroblock */

/* fzgx:begin MPVUMC_SkipPMacroblocks */
void MPVUMC_SkipPMacroblocks(MPVContext *context, s32 count) {
    MPVBlockOffsets offsets;
    MPVPlaneSet *forward = &context->frame_buffers.forward;
    MPVPlaneSet *backward = forward + 1;

    while (--count) {
        context->get_offsets(context, context->macroblock_index - count, &offsets, forward);
        MPVUMC_CopyMacroblock(&offsets, forward, backward);
    }
}
/* fzgx:end MPVUMC_SkipPMacroblocks */

/* fzgx:begin MPVUMC_AverageAddResidualBlocks */
void MPVUMC_AverageAddResidualBlocks(MPVMacroblockSources *src, MPVOutputBlocks *out, s32 cbp) {
    u8 *pred1;
    u8 *d;
    u32 stride;
    u8 *pred0;
    s16 *residual;
    MPVOutputBlock *blk;
    s32 i;
    s32 j;

    residual = src->residual;
    pred0 = src->prediction0;
    sfxmc_load_bias(mpv_umc_average_bias);
    blk = out->blocks;
    pred1 = src->prediction1;
    for (i = 0; i < 6; i++) {
        d = blk->destination;
        stride = blk->stride;
        blk++;
        if (cbp >= 0) {
            if (((uintptr_t)d & 0x1F) == 0) {
                residual += 64;
                for (j = 4; j != 0; j--) {
                    PPC_DCBZ(d, 0);
                    sfxmc_avg_row0(pred0, pred1, d);
                    d += stride;
                    PPC_DCBZ(d, 0);
                    sfxmc_avg_row1(pred0, pred1, d);
                    d += stride;
                    pred0 += 0x10;
                    pred1 += 0x10;
                }
            } else {
                residual += 64;
                for (j = 4; j != 0; j--) {
                    sfxmc_avg_row0(pred0, pred1, d);
                    d += stride;
                    sfxmc_avg_row1(pred0, pred1, d);
                    d += stride;
                    pred0 += 0x10;
                    pred1 += 0x10;
                }
            }
        } else if (((uintptr_t)d & 0x1F) == 0) {
            for (j = 4; j != 0; j--) {
                PPC_DCBZ(d, 0);
                sfxmc_avg_add_row0(residual, pred0, pred1, d);
                d += stride;
                PPC_DCBZ(d, 0);
                sfxmc_avg_add_row1(residual, pred0, pred1, d);
                d += stride;
                pred0 += 0x10;
                pred1 += 0x10;
                residual += 0x10;
            }
        } else {
            for (j = 4; j != 0; j--) {
                sfxmc_avg_add_row0(residual, pred0, pred1, d);
                d += stride;
                sfxmc_avg_add_row1(residual, pred0, pred1, d);
                d += stride;
                pred0 += 0x10;
                pred1 += 0x10;
                residual += 0x10;
            }
        }
        cbp <<= 1;
    }
}
/* fzgx:end MPVUMC_AverageAddResidualBlocks */

/* fzgx:begin MPVUMC_AddResidualBlocks */
uintptr_t MPVUMC_AddResidualBlocks(MPVMacroblockSources *src, MPVOutputBlocks *out, s32 cbp) {
    s16 * residual_base;
    u8 *d;
    s16 *residual;
    s16 *next_residual;
    MPVOutputBlock *blk;
    u8 * lower_dst;
    u8 *pred;
    s32 i;
    s32 j;
    u32 stride;
    u8 *q;
    u32 n;
    f64 pred_dword0;
    f64 pred_dword1;
    f64 pred_dword2;
    f64 pred_dword3;

    residual_base = src->residual;
    residual = residual_base;
    blk = out->blocks;
    pred = src->prediction0;
    for (i = 0; i < 6; i++) {
        d = blk->destination;
        stride = blk->stride;
        blk++;
        if (cbp >= 0) {
            next_residual = residual + 64;
            n = stride / 8;
            if (((uintptr_t)d & 0x1F) == 0) {
                PPC_DCBZ(d, 0);
                pred_dword0 = ((f64 *)pred)[0];
                pred_dword1 = ((f64 *)pred)[1];
                pred_dword2 = ((f64 *)pred)[2];
                pred_dword3 = ((f64 *)pred)[3];
                *(f64 *)d = pred_dword0;
                q = d + n * 8;
                PPC_DCBZ(q, 0);
                *(f64 *)q = pred_dword1;
                q += n * 8;
                PPC_DCBZ(q, 0);
                *(f64 *)q = pred_dword2;
                q += n * 8;
                PPC_DCBZ(q, 0);
                *(f64 *)q = pred_dword3;
                q += n * 8;
                PPC_DCBZ(q, 0);
                pred_dword0 = ((f64 *)pred)[4];
                pred_dword1 = ((f64 *)pred)[5];
                pred_dword2 = ((f64 *)pred)[6];
                pred_dword3 = ((f64 *)pred)[7];
                *(f64 *)q = pred_dword0;
                q += n * 8;
                PPC_DCBZ(q, 0);
                *(f64 *)q = pred_dword1;
                q += n * 8;
                PPC_DCBZ(q, 0);
                *(f64 *)q = pred_dword2;
                q += n * 8;
                PPC_DCBZ(q, 0);
                *(f64 *)q = pred_dword3;
            } else {
                pred_dword0 = ((f64 *)pred)[0];
                pred_dword1 = ((f64 *)pred)[1];
                pred_dword2 = ((f64 *)pred)[2];
                pred_dword3 = ((f64 *)pred)[3];
                *(f64 *)d = pred_dword0;
                lower_dst = d + n * 8;
                *(f64 *)lower_dst = pred_dword1;
                lower_dst += n * 8;
                *(f64 *)lower_dst = pred_dword2;
                lower_dst += n * 8;
                *(f64 *)lower_dst = pred_dword3;
                lower_dst += n * 8;
                pred_dword0 = ((f64 *)pred)[4];
                pred_dword1 = ((f64 *)pred)[5];
                pred_dword2 = ((f64 *)pred)[6];
                pred_dword3 = ((f64 *)pred)[7];
                *(f64 *)lower_dst = pred_dword0;
                lower_dst += n * 8;
                *(f64 *)lower_dst = pred_dword1;
                lower_dst += n * 8;
                *(f64 *)lower_dst = pred_dword2;
                *(f64 *)(lower_dst + n * 8) = pred_dword3;
            }
            pred += 0x40;
        } else if (((uintptr_t)d & 0x1F) == 0) {
            for (j = 4; j != 0; j--) {
                PPC_DCBZ(d, 0);
                sfxmc_add_row0(residual, pred, d);
                d += stride;
                PPC_DCBZ(d, 0);
                sfxmc_add_row1(residual, pred, d);
                d += stride;
                pred += 0x10;
                residual += 0x10;
            }
            next_residual = residual;
        } else {
            for (j = 4; j != 0; j--) {
                sfxmc_add_row0(residual, pred, d);
                d += stride;
                sfxmc_add_row1(residual, pred, d);
                d += stride;
                pred += 0x10;
                residual += 0x10;
            }
            next_residual = residual;
        }
        residual = next_residual;
        cbp <<= 1;
    }
    return (uintptr_t)pred;
}
/* fzgx:end MPVUMC_AddResidualBlocks */

/* fzgx:begin MPVUMC_PredictMacroblock */
static inline MPVMCFunction *mpvumc_ChromaRow(u32 mc_table, u32 vertical) {
    return mpv_umc_chroma_funcs[mc_table][vertical & 1];
}

void MPVUMC_PredictMacroblock(MPVContext *context, u8 *destination, MPVBlockOffsets *offsets,
                 MPVPlaneSet *planes, const MPVMotionInfo *motion) {
    s32 horizontal;
    s32 vertical;
    s32 chroma_stride;
    s32 luma_stride;
    s32 chroma_offset;
    s32 luma_offset;
    MPVMCContext *mc;
    MPVMCFunction chroma_function;
    MPVMCFunction luma_function;
    s32 mc_table;
    s32 luma_extra;
    s32 chroma_extra;
    const u8 *reference;

    mc_table = context->condition_state.conditions[3];
    luma_stride = planes->luma_stride;
    chroma_stride = planes->chroma_stride;
    context->get_offsets(context, context->macroblock_index, offsets, planes);
    mc = &context->mc;
    horizontal = motion->horizontal;
    vertical = motion->vertical;
    luma_offset = offsets->luma + (horizontal >> 1) + (vertical >> 1) * luma_stride;
    luma_extra = horizontal & 1;
    luma_function = mpv_umc_luma_funcs[mc_table][vertical & 1][luma_extra];
    luma_extra &= mc_table;
    chroma_offset = offsets->chroma + ((horizontal / 2) >> 1) + ((vertical / 2) >> 1) * chroma_stride;
    chroma_extra = (horizontal / 2) & 1;
    chroma_function = mpvumc_ChromaRow(mc_table, vertical / 2)[chroma_extra];
    chroma_extra &= mc_table;
    mc->reference_stride = chroma_stride;
    mc->destination = destination;
    reference = planes->planes[0] + chroma_offset;
    mc->reference0 = reference;
    mc->reference1 = reference + chroma_stride + chroma_extra;
    chroma_function(mc);
    mc->destination = destination + 0x40;
    reference = planes->planes[1] + chroma_offset;
    mc->reference0 = reference;
    mc->reference1 = reference + chroma_stride + chroma_extra;
    chroma_function(mc);
    mc->reference_stride = luma_stride;
    mc->destination = destination + 0x80;
    reference = planes->planes[2] + luma_offset;
    mc->reference0 = reference;
    mc->reference1 = luma_stride + luma_extra + reference;
    luma_function(mc);
}
/* fzgx:end MPVUMC_PredictMacroblock */

/* fzgx:begin MPVUMC_ReconstructBidirect */
void MPVUMC_ReconstructBidirect(MPVContext *context) {
    MPVBlockOffsets offsets;
    MPVPlaneSet *data = &context->frame_buffers.forward;
    MPVMacroblockSources *sources = &context->sources;
    MPVMotionInfo *motion = &context->forward_motion;
    MPVUMC_PredictMacroblock(context, context->sources.prediction0, &offsets, data, motion);
    MPVUMC_PredictMacroblock(context, sources->prediction1, &offsets, data + 1, &context->backward_motion);
    {
        MPVOutputBlocks *dst = &context->output_blocks;
        dst->blocks[0].destination = context->output.chroma0 + offsets.chroma;
        dst->blocks[1].destination = context->output.chroma1 + offsets.chroma;
        dst->blocks[2].destination = context->output.luma + offsets.luma;
        dst->blocks[3].destination = dst->blocks[2].destination + 8;
        dst->blocks[4].destination = dst->blocks[2].destination + ((s32)context->output.luma_stride << 3);
        dst->blocks[5].destination = dst->blocks[4].destination + 8;
        MPVUMC_AverageAddResidualBlocks(sources, dst, context->cbp_mask);
    }
}
/* fzgx:end MPVUMC_ReconstructBidirect */

/* fzgx:begin MPVUMC_ReconstructBackward */
void MPVUMC_ReconstructBackward(MPVContext *context) {
    MPVBlockOffsets offsets;
    MPVMacroblockSources *sources = &context->sources;
    MPVOutputBlocks *dst;
    MPVUMC_PredictMacroblock(context, sources->prediction0, &offsets, &context->frame_buffers.backward, &context->backward_motion);
    dst = &context->output_blocks;
    dst->blocks[0].destination = context->output.chroma0 + offsets.chroma;
    dst->blocks[1].destination = context->output.chroma1 + offsets.chroma;
    dst->blocks[2].destination = context->output.luma + offsets.luma;
    dst->blocks[3].destination = dst->blocks[2].destination + 8;
    dst->blocks[4].destination = dst->blocks[2].destination + ((s32)context->output.luma_stride << 3);
    dst->blocks[5].destination = dst->blocks[4].destination + 8;
    MPVUMC_AddResidualBlocks(sources, dst, context->cbp_mask);
}
/* fzgx:end MPVUMC_ReconstructBackward */

/* fzgx:begin MPVUMC_ReconstructForward */
void MPVUMC_ReconstructForward(MPVContext *context) {
    MPVBlockOffsets offsets;
    MPVMacroblockSources *sources = &context->sources;
    MPVOutputBlocks *dst;
    MPVUMC_PredictMacroblock(context, sources->prediction0, &offsets, &context->frame_buffers.forward, &context->forward_motion);
    dst = &context->output_blocks;
    dst->blocks[0].destination = context->output.chroma0 + offsets.chroma;
    dst->blocks[1].destination = context->output.chroma1 + offsets.chroma;
    dst->blocks[2].destination = context->output.luma + offsets.luma;
    dst->blocks[3].destination = dst->blocks[2].destination + 8;
    dst->blocks[4].destination = dst->blocks[2].destination + ((s32)context->output.luma_stride << 3);
    dst->blocks[5].destination = dst->blocks[4].destination + 8;
    MPVUMC_AddResidualBlocks(sources, dst, context->cbp_mask);
}
/* fzgx:end MPVUMC_ReconstructForward */

/* fzgx:begin MPVUMC_StoreIntraBlocks */

void MPVUMC_StoreIntraBlocks(u8 *src, MPVOutputBlocks *out, void *unused) {
    MPVOutputBlock *q;
    s32 count;
    u32 stride;
    u8 *p;
    s32 i;

    q = out->blocks;
    count = 6;
    do {
        p = q->destination;
        stride = q->stride;
        q++;
        if (((uintptr_t)p & 0x1F) == 0) {
            for (i = 2; i != 0; i--) {
                PPC_DCBZ(p, 0);
                psq3_row(src, p);
                p += stride;
                PPC_DCBZ(p, 0);
                psq3_row(src + 0x10, p);
                p += stride;
                PPC_DCBZ(p, 0);
                psq3_row(src + 0x20, p);
                p += stride;
                PPC_DCBZ(p, 0);
                psq3_row(src + 0x30, p);
                p += stride;
                src += 0x40;
            }
        } else {
            for (i = 2; i != 0; i--) {
                psq3_row(src, p);
                p += stride;
                psq3_row(src + 0x10, p);
                p += stride;
                psq3_row(src + 0x20, p);
                p += stride;
                psq3_row(src + 0x30, p);
                p += stride;
                src += 0x40;
            }
        }
    } while (--count > 0);
}
/* fzgx:end MPVUMC_StoreIntraBlocks */

/* fzgx:begin MPVUMC_ReconstructIntra */
void MPVUMC_ReconstructIntra(MPVContext *context) {
    MPVBlockOffsets offsets;
    MPVOutputBlocks *output = &context->output_blocks;
    MPVYccPlane *data = &context->output;
    s32 offset;
    context->get_offsets(context, context->macroblock_index, &offsets, (MPVPlaneSet *)data);
    offset = data->luma_stride;
    offset = offset << 3;
    output->blocks[0].destination = data->chroma0 + offsets.chroma;
    output->blocks[1].destination = data->chroma1 + offsets.chroma;
    output->blocks[2].destination = data->luma + offsets.luma;
    output->blocks[3].destination = output->blocks[2].destination + 8;
    output->blocks[4].destination = output->blocks[2].destination + offset;
    output->blocks[5].destination = output->blocks[4].destination + 8;
    MPVUMC_StoreIntraBlocks((u8 *)context->transform.blocks, output, context->clip_base);
}
/* fzgx:end MPVUMC_ReconstructIntra */

/* fzgx:begin MPVUMC_SetGqr */
/* GQR4/GQR3/GQR5 = the motion-compensation quantization formats: frameless li/oris/mtspr leaf
 * (docs/findings/gfze01-assembly-origin-audit.md#movie-gqr). */
#ifdef __MWERKS__
asm void MPVUMC_SetGqr(void) {
    nofralloc
    li r0, 0x4
    oris r0, r0, 0x4
    mtspr GQR4, r0
    li r0, 0x4
    oris r0, r0, 0x7
    mtspr GQR3, r0
    li r0, 0x3f04
    oris r0, r0, 0x3f07
    mtspr GQR5, r0
    blr
}
#else
void MPVUMC_SetGqr(void) {
}
#endif
/* fzgx:end MPVUMC_SetGqr */

/* fzgx:begin MPVUMC_Noop */
// MPVUMC_Noop: empty in retail (single blr).
void MPVUMC_Noop(MPVContext *context) {
}
/* fzgx:end MPVUMC_Noop */

/* fzgx:begin MPVUMC_InitOutRfb */

void MPVUMC_InitOutRfb(MPVContext *m) {
    s32 width = m->condition_state.picture.width;
    s32 height = m->condition_state.picture.height;
    s32 macroblocks_wide;
    s32 macroblocks_high;
    s32 rounded_width;
    s32 luma_stride;
    s32 chroma_stride;
    s32 rounded_height;
    u8 *output_rfb = (u8 *)m->frame_buffers.output_rfb;

    macroblocks_wide = (width + 15) / 16;
    rounded_width = macroblocks_wide * 16;
    luma_stride = (rounded_width + 31) / 32 * 32;
    chroma_stride = (rounded_width / 2 + 31) / 32 * 32;
    m->output.luma_stride = luma_stride;
    m->output.chroma_stride = chroma_stride;
    macroblocks_high = (height + 15) / 16;
    rounded_height = macroblocks_high * 16;
    m->output.luma = output_rfb;
    m->output.chroma0 = m->output.luma + rounded_height * luma_stride;
    m->output.chroma1 = m->output.chroma0 + (rounded_height / 2) * chroma_stride;
}
/* fzgx:end MPVUMC_InitOutRfb */

/* fzgx:begin MPVUMC_InitFuncTables */

void MPVUMC_InitFuncTables(void) {
    mpv_umc_chroma_funcs[0][0][0] = MPVMC08_OneRef1p;
    mpv_umc_chroma_funcs[0][0][1] = MPVMC08_OneRefH2;
    mpv_umc_chroma_funcs[0][1][0] = MPVMC08_OneRefV2;
    mpv_umc_chroma_funcs[0][1][1] = MPVMC08_OneRefHV2;
    mpv_umc_chroma_funcs[1][0][0] = MPVMC08_OneRef1p;
    mpv_umc_chroma_funcs[1][0][1] = MPVMC08_OneRefH2;
    mpv_umc_chroma_funcs[1][1][0] = MPVMC08_OneRefV2;
    mpv_umc_chroma_funcs[1][1][1] = MPVMC08_OneRefV2;
    mpv_umc_luma_funcs[0][0][0] = MPVMC16_OneRef1p;
    mpv_umc_luma_funcs[0][0][1] = MPVMC16_OneRefH2;
    mpv_umc_luma_funcs[0][1][0] = MPVMC16_OneRefV2;
    mpv_umc_luma_funcs[0][1][1] = MPVMC16_OneRefHV2;
    mpv_umc_luma_funcs[1][0][0] = MPVMC16_OneRef1p;
    mpv_umc_luma_funcs[1][0][1] = MPVMC16_OneRefH2;
    mpv_umc_luma_funcs[1][1][0] = MPVMC16_OneRefV2;
    mpv_umc_luma_funcs[1][1][1] = MPVMC16_OneRefV2;
}
/* fzgx:end MPVUMC_InitFuncTables */
