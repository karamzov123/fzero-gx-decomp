#include "types.h"
#include "msl/stdlib.h"
#include "sofdec/mpv_context.h"
extern void DCT_FsriIdctCbp(DctFsriParams *params);

s32 MPVCDEC_NintraBlocks(MPVContext *context) {
    u32 mask;
    s32 i;
    MPVCodingBlock *block;
    DctFsriParams *params;
    MPVContext *base;

    params = &context->dct_state;
    block = &context->coding.block;
    base = context;
    i = 0;
    block->quantizer_scale = context->quantizer_scale;
    block->quant_matrix = context->nonintra_quant_matrix;
    context->coding.non_intra_mode = 1;
    mask = context->cbp_mask << 2;
    params->coded_block_pattern = mask;
    for (i = 0; i < 6; i++) {
        if ((s32)mask < 0) {
            block->coefficients = base->transform.coefficients[i];
            params->scan_results[i] = context->decode_nonintra_block(context, block);
        }
        mask <<= 1;
    }
    DCT_FsriIdctCbp(params);
    return 0;
}


extern void DCT_FsriIdctAll(DctFsriParams *params);

static inline void MPVCDEC_ClearCoefficients(f64 **cursor) {
    *(*cursor)++ = 0.0;
    *(*cursor)++ = 0.0;
    *(*cursor)++ = 0.0;
    *(*cursor)++ = 0.0;
    *(*cursor)++ = 0.0;
    *(*cursor)++ = 0.0;
    *(*cursor)++ = 0.0;
    *(*cursor)++ = 0.0;
    *(*cursor)++ = 0.0;
    *(*cursor)++ = 0.0;
    *(*cursor)++ = 0.0;
    *(*cursor)++ = 0.0;
    *(*cursor)++ = 0.0;
    *(*cursor)++ = 0.0;
    *(*cursor)++ = 0.0;
    *(*cursor)++ = 0.0;
    *(*cursor)++ = 0.0;
    *(*cursor)++ = 0.0;
    *(*cursor)++ = 0.0;
    *(*cursor)++ = 0.0;
    *(*cursor)++ = 0.0;
    *(*cursor)++ = 0.0;
    *(*cursor)++ = 0.0;
    *(*cursor)++ = 0.0;
    *(*cursor)++ = 0.0;
    *(*cursor)++ = 0.0;
    *(*cursor)++ = 0.0;
    *(*cursor)++ = 0.0;
    *(*cursor)++ = 0.0;
    *(*cursor)++ = 0.0;
    *(*cursor)++ = 0.0;
    *(*cursor)++ = 0.0;
}

s32 MPVCDEC_IntraBlocks(MPVContext *context) {
    MPVCodingBlock *block;
    DctFsriParams *params;
    {
        f64 *cursor = (f64 *)context->transform.coefficients;
        MPVCDEC_ClearCoefficients(&cursor);
        MPVCDEC_ClearCoefficients(&cursor);
        MPVCDEC_ClearCoefficients(&cursor);
        MPVCDEC_ClearCoefficients(&cursor);
        MPVCDEC_ClearCoefficients(&cursor);
        MPVCDEC_ClearCoefficients(&cursor);
    }
    block = &context->coding.block;
    params = &context->dct_state;
    block->quantizer_scale = context->quantizer_scale;
    block->quant_matrix = context->intra_quant_matrix;
    context->coding.non_intra_mode = 0;
    block->dc_size_lut = context->y_dc_size;
    block->dc_predictor = &context->dc_predictor_y;
    block->coefficients = context->transform.coefficients[0];
    params->scan_results[0] = context->decode_intra_block(context, block);
    block->coefficients = context->transform.coefficients[1];
    params->scan_results[1] = context->decode_intra_block(context, block);
    block->coefficients = context->transform.coefficients[2];
    params->scan_results[2] = context->decode_intra_block(context, block);
    block->coefficients = context->transform.coefficients[3];
    params->scan_results[3] = context->decode_intra_block(context, block);
    block->dc_size_lut = context->chroma_dc_size;
    block->dc_predictor = &context->dc_predictor_cb;
    block->coefficients = context->transform.coefficients[4];
    params->scan_results[4] = context->decode_intra_block(context, block);
    block->dc_predictor = &context->dc_predictor_cr;
    block->coefficients = context->transform.coefficients[5];
    params->scan_results[5] = context->decode_intra_block(context, block);
    DCT_FsriIdctAll(params);
    return 0;
}

/* The block offsets of a macroblock in raster order: chroma planes 8 lines, luma 16 lines per row. */
void MPVCDEC_CalcMacroblockOffset(MPVContext *context, s32 index, MPVBlockOffsets *offsets, MPVPlaneSet *planes) {
    div_t result;
    s16 chroma_stride;
    s16 luma_stride;
    int row;
    int column;

    result = div(index, context->condition_state.picture.macroblocks_per_row);
    row = result.quot;
    column = result.rem;
    chroma_stride = planes->chroma_stride;
    luma_stride = planes->luma_stride;
    offsets->chroma = (row << 3) * chroma_stride + (column << 3);
    offsets->luma = (row << 4) * luma_stride + (column << 4);
}

/* MWCC lays out .bss objects defined after the code in reverse definition order. */

extern void MPVCDEC_StoreMacroblock(f64 *blocks, MPVBlockOffsets *offsets, MPVPlaneSet *planes);
extern void MPVCDEC_PredictMacroblock(MPVContext *context, u8 *destination, MPVBlockOffsets *offsets, MPVPlaneSet *planes,
                       const MPVMotionInfo *motion);
extern void MPVCDEC_AverageAddResidualBlocks(f64 *output, MPVMacroblockSources *sources, s32 mask);
extern void MPVCDEC_AddResidualBlocks(f64 *output, MPVMacroblockSources *sources, s32 mask);
extern void MPVCDEC_StoreIntraBlocks(s16 *source, f64 *output, MPVOutputBlocks *blocks, const u8 *table);

/* Gives the offset of a macroblock in a chroma plane (8 lines) and in the luma plane (16 lines). */
void MPVCDEC_GetMacroblockOffset(MPVContext *context, s32 index, MPVBlockOffsets *offset, MPVPlaneSet *planes) {
    MPVMacroblockPosition *position;
    s16 column;
    s32 chroma_line;
    s16 luma_stride;
    s16 chroma_stride;
    s32 luma_line;


    position = &context->macroblock_positions[index];
    column = position->column;
    chroma_stride = planes->chroma_stride;
    luma_stride = planes->luma_stride;
    chroma_line = position->row * 8;
    luma_line = chroma_line * 2;
    offset->chroma = chroma_line * chroma_stride + column * 8;
    offset->luma = luma_line * luma_stride + column * 16;
}


/* Skips `count` macroblocks, ending at the current one. */
void MPVCDEC_SkipBMacroblocks(MPVContext *context, s32 count) {
    s32 end;
    s32 current;
    void (*skip)(MPVContext *);

    end = context->macroblock_index;
    current = end - count + 1;
    context->cbp_mask = 0;
    skip = context->reconstruct_skipped;
    while (current < end) {
        context->macroblock_index = current;
        skip(context);
        current++;
    }
    context->macroblock_index = end;
}

/* Gathers an 8x8 block of 8-byte rows from the reference (row pitch block_stride). */
static inline void read_block(MPVContext *m, f64 *b) {
    const u8 *s;
    s32 st;
    st = m->mc.block_stride;
    st &= ~7;
    s = m->mc.reference0;

    b[0] = *(f64 *)s;
    s += st;
    b[1] = *(f64 *)s;
    s += st;
    b[2] = *(f64 *)s;
    s += st;
    b[3] = *(f64 *)s;
    s += st;
    b[4] = *(f64 *)s;
    s += st;
    b[5] = *(f64 *)s;
    s += st;
    b[6] = *(f64 *)s;
    s += st;
    b[7] = *(f64 *)s;
}

/* Appends the block to block_output and returns the advanced output pointer. */
static inline f64 *write_block(MPVContext *m, f64 *b) {
    f64 *d = m->mc.block_output;

    d[0] = b[0];
    d[1] = b[1];
    d[2] = b[2];
    d[3] = b[3];
    d[4] = b[4];
    d[5] = b[5];
    d[6] = b[6];
    d[7] = b[7];
    return d + 8;
}

void MPVCDEC_SkipPMacroblocks(MPVContext *m, s32 n) {
    s32 skip;
    f64 *blk;
    MPVPlaneSet *fb;
    MPVPlaneSet *fbout;
    s16 chroma_stride;
    s16 luma_stride;
    f64 *out;
    MPVBlockOffsets ofs;

    fb = &m->frame_buffers.forward;
    blk = (f64 *)m->prediction;
    fbout = fb + 1;
    out = m->frame_buffers.output_rfb;
    luma_stride = fb->luma_stride;
    chroma_stride = fb->chroma_stride;
    m->frame_buffers.output_rfb = out + n * 48 - 48;
    skip = (luma_stride - 1) * 8;
    while (--n != 0) {
        m->get_offsets(m, m->macroblock_index - n, &ofs, fb);
        m->mc.block_stride = chroma_stride;
        m->mc.block_output = out;
        m->mc.reference0 = fb->planes[0] + ofs.chroma;
        read_block(m, blk);
        m->mc.block_output = write_block(m, blk);
        m->mc.reference0 = fb->planes[1] + ofs.chroma;
        read_block(m, blk + 8);
        {
            f64 *d = m->mc.block_output;
            d[0] = blk[8];
            d[1] = blk[9];
            d[2] = blk[10];
            d[3] = blk[11];
            d[4] = blk[12];
            d[5] = blk[13];
            d[6] = blk[14];
            d[7] = blk[15];
            m->mc.block_stride = luma_stride;
            m->mc.block_output = d + 8;
        }
        m->mc.reference0 = fb->planes[2] + ofs.luma;
        read_block(m, blk + 16);
        m->mc.block_output = write_block(m, blk + 16);
        m->mc.reference0 += 8;
        read_block(m, blk + 24);
        m->mc.block_output = write_block(m, blk + 24);
        m->mc.reference0 += skip;
        read_block(m, blk + 32);
        m->mc.block_output = write_block(m, blk + 32);
        m->mc.reference0 += 8;
        read_block(m, blk + 40);
        out = write_block(m, blk + 40);
        blk = (f64 *)m->prediction;
        MPVCDEC_StoreMacroblock(blk, &ofs, fbout);
    }
}

/* Copies a decoded macroblock (six 8x8 blocks of 8-byte rows, read in order) to the frame: the two
 * 8-row chroma blocks, then the 16x16 luma area as left/right halves. */
void MPVCDEC_StoreMacroblock(f64 *blocks, MPVBlockOffsets *offsets, MPVPlaneSet *planes) {
    u32 stride;
    u8 *dst;
    u8 *dst_right;
    s32 i;
    const f64 *src;
    const f64 *src_right;

    stride = planes->chroma_stride & ~7;
    dst = planes->planes[0] + offsets->chroma;
    src = blocks;
    for (i = 0; i < 8; i++) {
        *(f64 *)dst = *src++;
        dst += stride;
    }
    dst = planes->planes[1] + offsets->chroma;
    for (i = 0; i < 8; i++) {
        *(f64 *)dst = *src++;
        dst += stride;
    }
    stride = planes->luma_stride & ~7;
    dst = planes->planes[2] + offsets->luma;
    dst_right = dst + 8;
    src_right = src + 8;
    for (i = 0; i < 8; i++) {
        *(f64 *)dst = *src++;
        *(f64 *)dst_right = *src_right++;
        dst += stride;
        dst_right += stride;
    }
    src += 8;
    src_right += 8;
    for (i = 0; i < 8; i++) {
        *(f64 *)dst = *src++;
        *(f64 *)dst_right = *src_right++;
        dst += stride;
        dst_right += stride;
    }
}

void MPVCDEC_AverageAddResidualBlocks(f64 *output, MPVMacroblockSources *sources, s32 mask) {
    u8 *data;
    u8 *ref;
    s16 *table;
    u8 *lookup;
    s32 count;
    s32 i;
    u8 last;

    table = sources->residual;
    data = sources->prediction0;
    ref = sources->prediction1;
    lookup = sources->clip;
    count = 0;
    do {
        if (mask >= 0) {
            table += 0x40;
            for (i = 0; i < 8; i++) {
                data[0] = (data[0] + ref[0] + 1) >> 1;
                data[1] = (data[1] + ref[1] + 1) >> 1;
                data[2] = (data[2] + ref[2] + 1) >> 1;
                data[3] = (data[3] + ref[3] + 1) >> 1;
                data[4] = (data[4] + ref[4] + 1) >> 1;
                data[5] = (data[5] + ref[5] + 1) >> 1;
                data[6] = (data[6] + ref[6] + 1) >> 1;
                last = ref[7];
                data[7] = (data[7] + last + 1) >> 1;
                ref += 8;
                data += 8;
            }
        } else {
            for (i = 0; i < 8; i++) {
                data[0] = lookup[((data[0] + ref[0] + 1) >> 1) + table[0]];
                data[1] = lookup[((data[1] + ref[1] + 1) >> 1) + table[1]];
                data[2] = lookup[((data[2] + ref[2] + 1) >> 1) + table[2]];
                data[3] = lookup[((data[3] + ref[3] + 1) >> 1) + table[3]];
                data[4] = lookup[((data[4] + ref[4] + 1) >> 1) + table[4]];
                data[5] = lookup[((data[5] + ref[5] + 1) >> 1) + table[5]];
                data[6] = lookup[((data[6] + ref[6] + 1) >> 1) + table[6]];
                last = ref[7];
                data[7] = lookup[((data[7] + last + 1) >> 1) + table[7]];
                ref += 8;
                data += 8;
                table += 8;
            }
        }
        {
            s32 j;
            for (j = 0; j < 8; j++) {
                output[j] = ((f64 *)data)[j - 8];
            }
        }
        output += 8;
        mask <<= 1;
        count++;
    } while (count < 6);
}

void MPVCDEC_AddResidualBlocks(f64 *output, MPVMacroblockSources *sources, s32 mask) {
    u8 *data;
    s16 *table;
    s32 i;
    u8 *lookup;
    s32 count;
    u8 *next;

    table = sources->residual;
    data = sources->prediction0;
    lookup = sources->clip;
    count = 0;
    do {
        if (mask >= 0) {
            table += 0x40;
        } else {
            for (i = 0; i < 8; i++) {
                data[0] = lookup[data[0] + table[0]];
                data[1] = lookup[data[1] + table[1]];
                data[2] = lookup[data[2] + table[2]];
                data[3] = lookup[data[3] + table[3]];
                data[4] = lookup[data[4] + table[4]];
                data[5] = lookup[data[5] + table[5]];
                data[6] = lookup[data[6] + table[6]];
                data[7] = lookup[data[7] + table[7]];
                data += 8;
                table += 8;
            }
            data -= 0x40;
        }
        next = data + 0x40;
        for (i = 0; i < 8; i++) {
            output[i] = ((f64 *)data)[i];
        }
        data = next;
        output += 8;
        mask <<= 1;
        count++;
    } while (count < 6);
}

/* Motion compensation functions by condition 3, then by the half-pel bits (vertical, horizontal). */
MPVMCFunction mpv_cdec_mc_funcs[2][4] __attribute__((aligned(32)));

/* Motion-compensates one macroblock from a reference frame into `destination` (six 0x40-byte blocks). */
void MPVCDEC_PredictMacroblock(MPVContext *context, u8 *destination, MPVBlockOffsets *offsets, MPVPlaneSet *planes,
                const MPVMotionInfo *motion) {
    s32 ah;
    s32 al;
    s32 chroma_stride;
    s32 luma_stride;
    s32 chroma_offset;
    s32 luma_offset;
    MPVMCContext *d;
    MPVMCFunction f;
    MPVMCFunction g;
    s32 sel;
    s32 a;
    s32 b;
    const u8 *v;

    sel = context->condition_state.conditions[3];
    luma_stride = planes->luma_stride;
    chroma_stride = planes->chroma_stride;
    context->get_offsets(context, context->macroblock_index, offsets, planes);
    a = motion->horizontal;
    b = motion->vertical;
    ah = (a / 2) & 1;
    al = a & 1;
    chroma_offset = ((((b / 2) >> 1) * chroma_stride) + ((offsets->chroma) + (((a / 2) >> 1))));
    luma_offset = (((b >> 1) * luma_stride) + ((offsets->luma) + ((a >> 1))));
    f = mpv_cdec_mc_funcs[sel][(((b / 2) & 1) << 1) + ah];
    g = mpv_cdec_mc_funcs[sel][((b & 1) << 1) + al];
    d = &context->mc;
    d->reference_stride = chroma_stride;
    d->destination = destination;
    v = planes->planes[0] + chroma_offset;
    d->reference0 = v;
    d->reference1 = (chroma_stride + (ah & (sel != 0 ? -1 : 0))) + v;
    f(d);
    d->destination = destination + 0x40;
    v = planes->planes[1] + chroma_offset;
    d->reference0 = v;
    d->reference1 = (chroma_stride + (ah & (sel != 0 ? -1 : 0))) + v;
    f(d);
    d->reference_stride = luma_stride;
    d->destination = destination + 0x80;
    v = planes->planes[2] + luma_offset;
    d->reference0 = v;
    d->reference1 = (luma_stride + (al & (sel != 0 ? -1 : 0))) + v;
    g(d);
    d->destination = destination + 0xC0;
    d->reference0 = d->reference0 + 8;
    d->reference1 = d->reference1 + 8;
    g(d);
    d->destination = destination + 0x100;
    d->reference0 = d->reference0 + (luma_stride - 1) * 8;
    d->reference1 = d->reference1 + (luma_stride - 1) * 8;
    g(d);
    d->destination = destination + 0x140;
    d->reference0 = d->reference0 + 8;
    d->reference1 = d->reference1 + 8;
    g(d);
}

/* Bidirectional macroblock: forward and backward predictions averaged, then the residual. */
void MPVCDEC_ReconstructBidirect(MPVContext *context) {
    MPVBlockOffsets block;
    MPVPlaneSet *references = &context->frame_buffers.forward;
    MPVMacroblockSources *sources = &context->sources;

    MPVCDEC_PredictMacroblock(context, sources->prediction0, &block, &references[0], &context->forward_motion);
    MPVCDEC_PredictMacroblock(context, sources->prediction1, &block, &references[1], &context->backward_motion);
    {
        f64 *output = context->frame_buffers.output_rfb;
        context->frame_buffers.output_rfb = output + 48;
        MPVCDEC_AverageAddResidualBlocks(output, sources, context->cbp_mask);
    }
}

/* Backward-predicted macroblock. */
void MPVCDEC_ReconstructBackward(MPVContext *context) {
    MPVMacroblockSources *sources = &context->sources;
    MPVBlockOffsets block;

    MPVCDEC_PredictMacroblock(context, sources->prediction0, &block, &context->frame_buffers.backward, &context->backward_motion);
    {
        f64 *output = context->frame_buffers.output_rfb;
        context->frame_buffers.output_rfb = output + 48;
        MPVCDEC_AddResidualBlocks(output, sources, context->cbp_mask);
    }
}

/* Forward-predicted macroblock. */
void MPVCDEC_ReconstructForward(MPVContext *context) {
    MPVMacroblockSources *sources = &context->sources;
    MPVBlockOffsets block;

    MPVCDEC_PredictMacroblock(context, sources->prediction0, &block, &context->frame_buffers.forward, &context->forward_motion);
    {
        f64 *output = context->frame_buffers.output_rfb;
        context->frame_buffers.output_rfb = output + 48;
        MPVCDEC_AddResidualBlocks(output, sources, context->cbp_mask);
    }
}

/* Forward-predicted macroblock, also written to the backward frame. */
void MPVCDEC_ReconstructForwardRef(MPVContext *context) {
    MPVBlockOffsets block;
    MPVPlaneSet *forward = &context->frame_buffers.forward;
    MPVMacroblockSources *sources = &context->sources;

    MPVCDEC_PredictMacroblock(context, sources->prediction0, &block, forward, &context->forward_motion);
    {
        f64 *output = context->frame_buffers.output_rfb;
        context->frame_buffers.output_rfb = output + 48;
        MPVCDEC_AddResidualBlocks(output, sources, context->cbp_mask);
    }
    MPVCDEC_StoreMacroblock((f64 *)sources->prediction0, &block, forward + 1);
}

/* Clips the six IDCT blocks into their output blocks and copies each to `output`. The eight clipped
 * stores are written in the row loop: with them the function has 31 statements, one over MWCC's automatic-
 * inlining limit, so MPVCDEC_ReconstructIntra and MPVCDEC_ReconstructIntraRef call it as in retail (a one-line helper for them leaves 24). */
void MPVCDEC_StoreIntraBlocks(s16 *source, f64 *output, MPVOutputBlocks *blocks, const u8 *table) {
    MPVOutputBlock *p;
    s32 groups;
    u8 *base;
    s32 stride;
    u8 *dst;
    s32 rows;

    p = blocks->blocks;
    for (groups = 6; groups > 0; groups--) {
        dst = p->destination;
        stride = p->stride;
        p++;
        base = dst;
        for (rows = 8; rows != 0; rows--) {
            dst[0] = table[source[0]];
            dst[1] = table[source[1]];
            dst[2] = table[source[2]];
            dst[3] = table[source[3]];
            dst[4] = table[source[4]];
            dst[5] = table[source[5]];
            dst[6] = table[source[6]];
            dst[7] = table[source[7]];
            dst += stride;
            source += 8;
        }
        stride &= ~7;
        for (rows = 0; rows < 8; rows++) {
            *output++ = *(f64 *)base;
            base += stride;
        }
    }
}

/* Intra macroblock into the secondary output blocks. */
void MPVCDEC_ReconstructIntra(MPVContext *context) {
    f64 *output = context->frame_buffers.output_rfb;

    context->frame_buffers.output_rfb = output + 48;
    MPVCDEC_StoreIntraBlocks(context->transform.blocks[0].samples, output, &context->secondary_output_blocks, context->clip_base);
}

/* Intra macroblock written straight to the backward frame. */
void MPVCDEC_ReconstructIntraRef(MPVContext *context) {
    MPVOutputBlocks *output;
    MPVPlaneSet *planes;
    f64 *rfb;
    s16 luma_stride;
    u8 *luma;
    MPVBlockOffsets offsets;

    output = &context->output_blocks;
    planes = &context->frame_buffers.backward;
    rfb = context->frame_buffers.output_rfb;
    context->frame_buffers.output_rfb = rfb + 48;
    context->get_offsets(context, context->macroblock_index, &offsets, planes);
    luma_stride = planes->luma_stride;
    output->blocks[0].destination = planes->planes[0] + offsets.chroma;
    output->blocks[1].destination = planes->planes[1] + offsets.chroma;
    luma = planes->planes[2];
    output->blocks[2].destination = luma + offsets.luma;
    output->blocks[3].destination = output->blocks[2].destination + 8;
    output->blocks[4].destination = output->blocks[2].destination + (luma_stride << 3);
    output->blocks[5].destination = output->blocks[4].destination + 8;
    MPVCDEC_StoreIntraBlocks(context->transform.blocks[0].samples, rfb, output, context->clip_base);
}
