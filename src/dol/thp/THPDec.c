#include "thp_decoder.h"

typedef THPDecoder ThpDec;

const u8 jpeg_dec_zigzag_order[80] __attribute__((aligned(16))) = {
    0, 1, 8, 16, 9, 2, 3, 10, 17, 24, 32, 25, 18, 11, 4, 5,
    12, 19, 26, 33, 40, 48, 41, 34, 27, 20, 13, 6, 7, 14, 21, 28,
    35, 42, 49, 56, 57, 50, 43, 36, 29, 22, 15, 23, 30, 37, 44, 51,
    58, 59, 52, 45, 38, 31, 39, 46, 53, 60, 61, 54, 47, 55, 62, 63,
    63, 63, 63, 63, 63, 63, 63, 63, 63, 63, 63, 63, 63, 63, 63, 63,
};
static const f64 quantScale[8] = {
    1.0, 1.3870398998260498, 1.3065630197525024, 1.1758755445480347,
    1.0, 0.78569495677948, 0.5411961078643799, 0.27589938044548035
};

u8 JpegDecBuildHuffSizes(ThpDec *d, u8 idx, u8 *counts);
u8 JpegDecBuildHuffCodes(ThpDec *decoder, u8 tabIndex);
s32 JpegDecBuildHuffLookup(ThpDec *decoder, u8 tabIndex);
s32 JpegDecSetupMcu(ThpDec *d);

/* Rounds a / b up, as a signed division. */
#define THPROUNDUP(a, b) (((s32)(a) + ((s32)(b) - 1)) / (s32)(b))

u8 JpegDecReadFrameHeader(ThpDec *d) {
    u8 i;
    u32 b;
    ThpComp *c;
    u8 bb;

    d->ptr += 2;
    if (*d->ptr++ != 8) {
        return 4;
    }
    d->height = (d->ptr[0] << 8) | d->ptr[1];
    d->ptr += 2;
    d->width = (d->ptr[0] << 8) | d->ptr[1];
    d->ptr += 2;
    d->numComp = *d->ptr++;
    if (((3) != d->numComp) && (((d->numComp) != ((1))))) {
        return 6;
    }
    for (i = 0; i < d->numComp; i++) {
        (d->comps)[i].id = *d->ptr++;
        bb = *d->ptr++;
        (d->comps)[i].h = bb >> 4;
        (d->comps)[i].v = bb & 0xf;
        (d->comps)[i].tq = *d->ptr++;
    }
    d->maxH = 1;
    d->maxV = 1;
    for (i = 0; i < d->numComp; i++) {
        c = &d->comps[i];
        d->maxH = (d->maxH > c->h) ? d->maxH : c->h;
        d->maxV = (d->maxV > c->v) ? d->maxV : c->v;
    }
    b = THPROUNDUP(d->height, d->maxV * 8);
    d->mcuHeight = THPROUNDUP(d->height, b);
    {
        u8 k;
        for (k = 0; k < d->numComp; k++) {
            (d->comps)[k].width = THPROUNDUP(d->width * (d->comps)[k].h, d->maxH);
            (d->comps)[k].height = THPROUNDUP(d->height * (d->comps)[k].v, d->maxV);
        }
    }
    return 0;
}

u8 JpegDecReadQuantTables(ThpDec *decoder) {
    u16 length;
    u8 id;
    u32 i;
    u16 k;
    u16 row;
    u16 col;
    union { f64 alignment; f32 values[64]; } quantBuffer;
    /* Preserve the existing MWCC stack layout; direct scale loads below match retail. */
    const f64 *scale;
    length = (decoder->ptr[0] << 8) | decoder->ptr[1];
    decoder->ptr += 2;
    scale = quantScale;
    length -= 2;
    do {
        id = *decoder->ptr++;
        for (i = 0; (u16)i < 64; i += 8) {
            quantBuffer.values[jpeg_dec_zigzag_order[i]] = (f32)(u32)*decoder->ptr++;
            quantBuffer.values[jpeg_dec_zigzag_order[(u16)(i + 1)]] = (f32)(u32)*decoder->ptr++;
            quantBuffer.values[jpeg_dec_zigzag_order[(u16)(i + 2)]] = (f32)(u32)*decoder->ptr++;
            quantBuffer.values[jpeg_dec_zigzag_order[(u16)(i + 3)]] = (f32)(u32)*decoder->ptr++;
            quantBuffer.values[jpeg_dec_zigzag_order[(u16)(i + 4)]] = (f32)(u32)*decoder->ptr++;
            quantBuffer.values[jpeg_dec_zigzag_order[(u16)(i + 5)]] = (f32)(u32)*decoder->ptr++;
            quantBuffer.values[jpeg_dec_zigzag_order[(u16)(i + 6)]] = (f32)(u32)*decoder->ptr++;
            quantBuffer.values[jpeg_dec_zigzag_order[(u16)(i + 7)]] = (f32)(u32)*decoder->ptr++;
        }
        decoder->validQuantTabs |= 1 << id;
        k = 0;
        for (row = 0; row < 8; row++) {
            for (col = 0; col < 8; col++) {
                decoder->quant[id][k] = quantScale[col] *
                    ((f64)quantBuffer.values[k] * quantScale[row]);
                k++;
            }
        }
        length -= 65;
    } while (length);
    return 0;
}

u8 JpegDecReadHuffTables(ThpDec *info) {
    u8 tabClass;
    u8 id;
    u8 i;
    u8 tabIndex;
    u8 err;
    u8 byte;
    u8 *bits;
    u16 length;
    u16 numVals;

    length = ((info->ptr[0] << 8) | info->ptr[1]);
    info->ptr += 2;
    length -= 2;

    do {
        byte = *info->ptr++;
        bits = info->ptr;
        tabClass = byte >> 4;
        id = byte & 0xF;
        if (tabClass > 1 || id >= 2) {
            return 7;
        }
        tabIndex = (id << 1) + tabClass;

        numVals = 0;
        for (i = 0; i < 16; i++) {
            numVals += *info->ptr++;
        }
        info->huff[tabIndex].bits = bits;
        info->huff[tabIndex].vals = info->ptr;
        info->huff[tabIndex].numVals = numVals;
        for (i = 0; i < numVals; i++) {
            info->ptr++;
        }

        if ((err = JpegDecBuildHuffSizes(info, tabIndex, bits)) != 0) {
            return err;
        }
        if ((err = JpegDecBuildHuffCodes(info, tabIndex)) != 0) {
            return err;
        }
        JpegDecBuildHuffLookup(info, tabIndex);
        length -= numVals + 17;
        info->validHuffmanTabs |= 1 << tabIndex;
    } while (length);

    return 0;
}

s32 JpegDecReadScanHeader(ThpDec *d) {
    u8 count;
    u8 i;

    d->ptr += 2;
    count = *d->ptr++;
    if (count != d->numComp) {
        return 6;
    }

    for (i = 0; i < count; i++) {
        s32 hi;
        u16 val;
        s32 lo;
        u16 comp_width;
        s16 lines;
        s32 diff;

        d->ptr++;
        val = *d->ptr++;
        hi = val >> 4;
        d->comps[i].dc = hi;
        lo = val & 0xF;
        d->comps[i].ac = lo;
        if (!(d->validHuffmanTabs & (1 << hi))) {
            return 9;
        }
        if (!(d->validHuffmanTabs & (1 << (lo + 1)))) {
            return 9;
        }

        diff = d->maxV - d->comps[i].v;
        comp_width = d->comps[i].width;
        lines = 16 >> diff;
        d->comps[i].base = d->heap;
        d->heap += ((u16)comp_width) * ((u16)lines);
    }

    d->ptr += 3;
    return JpegDecSetupMcu(d);
}
u8 JpegDecBuildHuffSizes(ThpDec *d, u8 idx, u8 *counts) {
    s32 j;
    s32 p;
    s32 l;
    s32 i;
    s32 n;

    n = 0;
    for (j = 1; j <= 16; j++) {
        n += counts[j - 1];
    }
    d->huff[idx].huffsize = (s8 *)d->heap;
    d->heap += n + 1;
    p = 0;
    for (l = 1; l <= 16; l++) {
        i = counts[l - 1];
        while (i--) {
            d->huff[idx].huffsize[p] = l;
            p++;
        }
    }
    d->huff[idx].huffsize[p] = 0;
    d->huff[idx].size_len = p;
    return 0;
}

u8 JpegDecBuildHuffCodes(ThpDec *decoder, u8 tabIndex) {
    s32 length;
    s32 k;
    s32 code;

    k = 0;
    length = decoder->huff[tabIndex].huffsize[0];
    while (decoder->huff[tabIndex].huffsize[k] != 0) {
        while (decoder->huff[tabIndex].huffsize[k] == length) {
            k++;
        }
        length++;
    }
    decoder->huff[tabIndex].huffcode = (s32 *)decoder->heap;
    decoder->heap += k * 4;
    k = 0;
    code = 0;
    length = decoder->huff[tabIndex].huffsize[0];
    while (decoder->huff[tabIndex].huffsize[k] != 0) {
        while (decoder->huff[tabIndex].huffsize[k] == length) {
            decoder->huff[tabIndex].huffcode[k++] = code;
            code++;
        }
        code <<= 1;
        length++;
    }
    return 0;
}

s32 JpegDecBuildHuffLookup(ThpDec *decoder, u8 tabIndex) {
    ThpHuffTab *p = &decoder->huff[tabIndex];
    s32 acc = 0;
    s32 i;

    for (i = 1; i <= 16; i++) {
        if (p->bits[i - 1] != 0) {
            p->valptr[i] = acc - p->huffcode[acc];
            acc += p->bits[i - 1];
            p->maxcode[i] = p->huffcode[acc - 1];
        } else {
            p->maxcode[i] = -1;
            p->valptr[i] = -1;
        }
    }
    p->maxcode[17] = 0xFFFFF;
    return 0;
}

#define CEIL_DIV(a, b) (((b) - 1 + (a)) / (b))

s32 JpegDecSetupMcu(ThpDec *d) {
    u32 i;
    s32 n;

    d->mcux = CEIL_DIV(d->width, d->maxH * 8);
    d->mcuy = CEIL_DIV(d->height, d->maxV * 8);
    d->nblocks = 0;
    for (i = 0; i < d->numComp; i++) {
        ThpComp *c = &d->comps[i];
        c->cols = CEIL_DIV(d->width * c->h, d->maxH * 8);
        c->rows = CEIL_DIV(d->height * c->v, d->maxV * 8);
        c->hs = c->h;
        c->vs = c->v;
        c->blocks = c->hs * c->vs;
        c->hpix = c->hs << 3;
        n = c->blocks;
        if (d->nblocks + n > 16) {
            return 11;
        }
        while (n-- > 0) {
            d->mcu[d->nblocks++] = i;
        }
        c->pred = 0;
    }
    return 0;
}

/* IDCT workspace: one 8x8 block of pass-1 results as paired singles */
f32 jpeg_dec_idct_workspace[64] __attribute__((aligned(32)));
void JpegDecDecodeBlock(THPDecoder *decoder, u8 idx, s16 *out);

#ifndef __MWERKS__
/* The inverse DCT of the two decoders below, for a compiler without paired singles: the AAN flow graph on rows,
   then on columns. `step` leads to the next line of pixels, `half` to the fifth one. */
static void host_idct8(f32 *s, s32 n) {
    f32 a = s[0] + s[4 * n];
    f32 b = s[0] - s[4 * n];
    f32 c = s[2 * n] + s[6 * n];
    f32 d = (s[2 * n] - s[6 * n]) * 1.4142135f - c;
    f32 even0 = a + c;
    f32 even1 = b + d;
    f32 even2 = b - d;
    f32 even3 = a - c;
    f32 z13 = s[5 * n] + s[3 * n];
    f32 z10 = s[5 * n] - s[3 * n];
    f32 z11 = s[n] + s[7 * n];
    f32 z12 = s[n] - s[7 * n];
    f32 z5 = (z10 + z12) * 1.847759f;
    f32 odd7 = z11 + z13;
    f32 odd6 = z10 * -2.613126f + z5 - odd7;
    f32 odd5 = (z11 - z13) * 1.4142135f - odd6;
    f32 odd4 = z12 * 1.0823922f - z5 + odd5;

    s[0] = even0 + odd7;
    s[7 * n] = even0 - odd7;
    s[n] = even1 + odd6;
    s[6 * n] = even1 - odd6;
    s[2 * n] = even2 + odd5;
    s[5 * n] = even2 - odd5;
    s[4 * n] = even3 + odd4;
    s[3 * n] = even3 - odd4;
}

static void host_idct(u8 *out, const s16 *in, const f32 *q, u32 step, u32 half) {
    f32 block[64];
    s32 i;

    for (i = 0; i < 64; i++) {
        block[i] = in[i] * q[i];
    }
    for (i = 0; i < 8; i++) {
        host_idct8(&block[i * 8], 1);
    }
    for (i = 0; i < 8; i++) {
        host_idct8(&block[i], 8);
    }
    for (i = 0; i < 64; i++) {
        f32 pixel = (block[i] + 1024.0f) * 0.125f;

        out[(i >> 5) * half + (i >> 3) % 4 * step + i % 8] = pixel <= 0.0f ? 0 : pixel >= 255.0f ? 255 : (u8)pixel;
    }
}
#endif

u8 JpegDecDecodeMcuRowLinear(THPDecoder *dec) {
    register f32 kBias;
    register f32 kC8;
    register f32 kC6;
    register f32 kC2;
    register f32 kSqrt2;
    u32 i;
    register f32 *ws;
    register u32 stride;
    register u32 coef_word;
    u8 c;
    u8 x;
    register f32 *q;
    u8 blk;
    register u8 *obase;
    u8 b;

    kSqrt2 = 1.4142135f;
    kC2 = 1.847759f;
    kC6 = 1.0823922f;
    kC8 = -2.613126f;
    kBias = 1024.0f;

    for (x = 0; x < dec->mcux; x++) {
        for (b = 0; b < dec->nblocks; b++) {
            JpegDecDecodeBlock(dec, dec->mcu[b], (s16 *)dec->blocks[b]);
        }
        blk = 0;
        for (c = 0; c < dec->numComp; c++) {
            u8 col;
            u8 row;
            u32 xoff;
            register u32 off;
            s32 y;
            ThpComp *comp;
            register u8 *out;
            comp = &dec->comps[c];
            y = (s32)dec->outputY >> (dec->maxV - comp->v);
            for (row = 0; row < comp->vs; row++, y += 8) {
                register s16 *in;
                xoff = x * comp->hpix;
                for (col = 0; col < comp->hs; col++) {
                    in = (s16 *)dec->blocks[blk + col];
                    q = dec->quant[dec->comps[c].tq];
                    ws = jpeg_dec_idct_workspace - 2;
#ifdef __MWERKS__
                    for (i = 0; i < 8; i++) {
                        asm {
                            lwz coef_word, 0xc(in)
                            cmpwi coef_word, 0x0
                            bne pass1_full
                            lwz coef_word, 0x8(in)
                            cmpwi coef_word, 0x0
                            bne pass1_full
                            lwz coef_word, 0x4(in)
                            cmpwi coef_word, 0x0
                            bne pass1_half
                            lhz coef_word, 0x2(in)
                            cmpwi coef_word, 0x0
                            bne pass1_quarter
                            psq_l f9, 0x0(in), 1, 5
                            lfs f8, 0x0(q)
                            addi in, in, 0x10
                            ps_muls0 f9, f8, f9
                            addi q, q, 0x20
                            psq_stu f9, 0x8(ws), 0, 0
                            psq_stu f9, 0x8(ws), 0, 0
                            psq_stu f9, 0x8(ws), 0, 0
                            psq_stu f9, 0x8(ws), 0, 0
                            b pass1_next
                        pass1_quarter:
                            psq_l f9, 0x0(in), 0, 5
                            psq_l f1, 0x0(q), 0, 0
                            ps_sub f8, kC2, kC6
                            ps_mul f9, f9, f1
                            addi in, in, 0x10
                            ps_msub f7, f9, kC2, f9
                            ps_merge00 f0, f9, f9
                            ps_msub f6, f9, kSqrt2, f7
                            ps_merge11 f4, f9, f7
                            ps_nmsub f5, f9, f8, f6
                            ps_add f2, f0, f4
                            ps_sub f4, f0, f4
                            ps_merge11 f3, f6, f5
                            psq_stu f2, 0x8(ws), 0, 0
                            ps_add f1, f0, f3
                            ps_sub f3, f0, f3
                            psq_stu f1, 0x8(ws), 0, 0
                            ps_merge10 f3, f3, f3
                            ps_merge10 f4, f4, f4
                            psq_stu f3, 0x8(ws), 0, 0
                            addi q, q, 0x20
                            psq_stu f4, 0x8(ws), 0, 0
                            b pass1_next
                        pass1_half:
                            psq_l f9, 0x0(in), 0, 5
                            psq_l f1, 0x0(q), 0, 0
                            ps_mul f9, f9, f1
                            psq_l f8, 0x4(in), 0, 5
                            psq_l f0, 0x8(q), 0, 0
                            ps_mul f8, f8, f0
                            addi in, in, 0x10
                            ps_sub f6, f9, f8
                            ps_add f7, f9, f8
                            ps_madd f5, f8, kSqrt2, f6
                            ps_nmsub f4, f8, kSqrt2, f7
                            ps_mul f1, f6, kC2
                            ps_merge00 f5, f7, f5
                            ps_nmsub f3, f8, kC8, f1
                            ps_merge00 f4, f4, f6
                            ps_sub f3, f3, f7
                            ps_nmsub f2, f9, kC6, f1
                            ps_merge11 f7, f7, f3
                            ps_msub f1, f6, kSqrt2, f3
                            ps_add f0, f5, f7
                            ps_sub f2, f2, f1
                            psq_stu f0, 0x8(ws), 0, 0
                            ps_merge11 f6, f1, f2
                            ps_sub f5, f5, f7
                            ps_add f9, f4, f6
                            ps_sub f8, f4, f6
                            psq_stu f9, 0x8(ws), 0, 0
                            ps_merge10 f8, f8, f8
                            ps_merge10 f5, f5, f5
                            psq_stu f8, 0x8(ws), 0, 0
                            addi q, q, 0x20
                            psq_stu f5, 0x8(ws), 0, 0
                            b pass1_next
                        pass1_full:
                            psq_l f1, 0x0(in), 0, 5
                            psq_l f5, 0x0(q), 0, 0
                            ps_mul f1, f1, f5
                            psq_l f0, 0x4(in), 0, 5
                            psq_l f4, 0x8(q), 0, 0
                            ps_mul f0, f0, f4
                            psq_l f7, 0x8(in), 0, 5
                            psq_l f3, 0x10(q), 0, 0
                            ps_merge01 f9, f1, f0
                            psq_l f6, 0xc(in), 0, 5
                            ps_merge01 f8, f0, f1
                            psq_l f2, 0x18(q), 0, 0
                            ps_madd f5, f7, f3, f9
                            ps_nmsub f4, f7, f3, f9
                            ps_madd f3, f6, f2, f8
                            ps_nmsub f2, f6, f2, f8
                            ps_add f9, f5, f3
                            ps_sub f6, f5, f3
                            ps_msub f7, f2, kSqrt2, f3
                            ps_sub f1, f2, f4
                            ps_add f8, f4, f7
                            ps_sub f7, f4, f7
                            ps_mul f1, f1, kC2
                            ps_merge00 f8, f9, f8
                            ps_nmsub f3, f4, kC8, f1
                            ps_msub f5, f2, kC6, f1
                            ps_merge00 f7, f7, f6
                            ps_sub f3, f3, f9
                            addi in, in, 0x10
                            ps_madd f4, f6, kSqrt2, f3
                            ps_merge11 f2, f9, f3
                            ps_sub f5, f5, f4
                            ps_add f6, f8, f2
                            ps_merge11 f5, f4, f5
                            ps_sub f9, f8, f2
                            psq_stu f6, 0x8(ws), 0, 0
                            ps_add f4, f7, f5
                            ps_sub f3, f7, f5
                            ps_merge10 f4, f4, f4
                            psq_stu f3, 0x8(ws), 0, 0
                            ps_merge10 f9, f9, f9
                            psq_stu f4, 0x8(ws), 0, 0
                            addi q, q, 0x20
                            psq_stu f9, 0x8(ws), 0, 0
                        pass1_next:
                        }
                    }
#endif
                    stride = dec->comps[c].width;
                    obase = dec->comps[c].dest;
                    off = xoff + y * stride;
                    ws = jpeg_dec_idct_workspace;
#ifdef __MWERKS__
                    for (i = 0; i < 4; i++) {
                        asm {
                            psq_l f9, 0x0(ws), 0, 0
                            psq_l f8, 0x80(ws), 0, 0
                            add out, obase, off
                            ps_add f3, f9, f8
                            psq_l f7, 0x40(ws), 0, 0
                            ps_sub f1, f9, f8
                            ps_add f3, f3, kBias
                            psq_l f6, 0xc0(ws), 0, 0
                            ps_add f2, f7, f6
                            ps_sub f0, f7, f6
                            psq_l f5, 0x20(ws), 0, 0
                            ps_add f9, f3, f2
                            ps_add f1, f1, kBias
                            psq_l f4, 0x60(ws), 0, 0
                            ps_msub f0, f0, kSqrt2, f2
                            ps_sub f6, f3, f2
                            psq_l f3, 0xa0(ws), 0, 0
                            ps_add f8, f1, f0
                            psq_l f2, 0xe0(ws), 0, 0
                            ps_sub f7, f1, f0
                            ps_add f1, f3, f4
                            ps_sub f3, f3, f4
                            ps_add f0, f5, f2
                            ps_sub f5, f5, f2
                            ps_add f2, f0, f1
                            ps_sub f4, f0, f1
                            ps_add f1, f3, f5
                            ps_add f0, f9, f2
                            ps_mul f1, f1, kC2
                            ps_sub f9, f9, f2
                            ps_madd f3, f3, kC8, f1
                            psq_st f0, 0x0(out), 0, 6
                            ps_sub f3, f3, f2
                            ps_msub f5, f5, kC6, f1
                            ps_add f0, f8, f3
                            ps_msub f4, f4, kSqrt2, f3
                            ps_sub f8, f8, f3
                            psq_stux f0, out, stride, 0, 6
                            ps_add f1, f7, f4
                            ps_add f5, f5, f4
                            psq_stux f1, out, stride, 0, 6
                            ps_sub f0, f6, f5
                            ps_add f6, f6, f5
                            psq_stux f0, out, stride, 0, 6
                            ps_sub f1, f7, f4
                            psq_stux f6, out, stride, 0, 6
                            addi ws, ws, 0x8
                            psq_stux f1, out, stride, 0, 6
                            addi off, off, 0x2
                            psq_stux f8, out, stride, 0, 6
                            psq_stux f9, out, stride, 0, 6
                        }
                    }
#else
                    host_idct(obase + off, in, q, stride, stride * 4);
#endif
                    xoff += 8;
                }
                blk += (u8)comp->hs;
            }
        }
        if (dec->restartEnabled) {
            dec->restartLeft--;
            if (dec->restartLeft == 0) {
                dec->restartLeft = dec->restart;
                dec->bitPos = 33;
                for (c = 0; c < dec->numComp; c++) {
                    dec->comps[c].pred = 0;
                }
            }
        }
    }
    dec->mcuRow++;
    dec->outputY += dec->mcuHeight;
    return dec->mcuRow < dec->mcuy ? 0 : 1;
}

u8 JpegDecDecodeMcuRowTiled(THPDecoder *dec) {
    register f32 ft10;
    register f32 ft11;
    register f32 ft12;
    register f32 ft13;
    register f32 kBias;
    register f32 kC8;
    register f32 kC6;
    register f32 kC2;
    register f32 kSqrt2;
    register u32 coefs_4_5;
    register u8 *lower_half_out;
    register u32 stride;
    register f32 *q;
    u8 c;
    u8 x;
    register u32 high_coef_bits;
    register f32 *wsbase;
    register u32 coefs_2_3;
    register f32 *ws;
    register s16 *in;
    register u8 *out;
    u8 col;
    u8 row;
    u8 b;
    register s32 y;
    register u32 cnt;
    register u32 off;
    ThpComp *comp;
    register u32 xoff;
    u8 blk;
    register u32 lower_half_off;

    wsbase = jpeg_dec_idct_workspace;
    kSqrt2 = 1.4142135f;
    kC2 = 1.847759f;
    kC6 = 1.0823922f;
    kC8 = -2.613126f;
    kBias = 1024.0f;

    for (x = 0; x < dec->mcux; x++) {
        for (b = 0; b < dec->nblocks; b++) {
            JpegDecDecodeBlock(dec, dec->mcu[b], (s16 *)dec->blocks[b]);
        }
        blk = 0;
        for (c = 0; c < dec->numComp; c++) {
            comp = &dec->comps[c];
            y = (s32)dec->outputY >> (dec->maxV - comp->v);
            for (row = 0; row < comp->vs; row++, y += 8) {
                xoff = x * comp->hpix * 4;
                for (col = 0; col < comp->hs; col++) {
                    in = (s16 *)dec->blocks[blk + col];
                    q = dec->quant[dec->comps[c].tq];
                    ws = jpeg_dec_idct_workspace - 2;
#ifdef __MWERKS__
                    asm {
                        li stride, 0x8
                        mtctr stride
                    p1_0:
                        psq_l f7, 0x0(in), 0, 5
                        psq_l f6, 0x0(q), 0, 0
                        ps_mul f7, f7, f6
                        lwz high_coef_bits, 0xc(in)
                        lwz coefs_4_5, 0x8(in)
                        or high_coef_bits, high_coef_bits, coefs_4_5
                        lwz coefs_2_3, 0x4(in)
                        lhz stride, 0x2(in)
                    p1_1:
                        cmpwi high_coef_bits, 0x0
                        bne p1_4
                        cmpwi coefs_2_3, 0x0
                        bne p1_3
                        cmpwi stride, 0x0
                        bne p1_2
                        ps_merge00 f4, f7, f7
                        addi q, q, 0x20
                        psq_stu f4, 0x8(ws), 0, 0
                        psq_stu f4, 0x8(ws), 0, 0
                        addi in, in, 0x10
                        psq_stu f4, 0x8(ws), 0, 0
                        psq_stu f4, 0x8(ws), 0, 0
                        bdnz p1_0
                        b p1_done
                    p1_2:
                        ps_msub ft13, f7, kC2, f7
                        addi in, in, 0x10
                        ps_merge00 f2, f7, f7
                        addi q, q, 0x20
                        ps_sub f1, kC2, kC6
                        lwz coefs_2_3, 0x4(in)
                        ps_msub ft12, f7, kSqrt2, ft13
                        lhz stride, 0x2(in)
                        ps_merge11 ft10, f7, ft13
                        psq_l f6, 0x0(q), 0, 0
                        ps_nmsub ft11, f7, f1, ft12
                        ps_add f8, f2, ft10
                        psq_l f7, 0x0(in), 0, 5
                        ps_merge11 f9, ft12, ft11
                        ps_sub ft10, f2, ft10
                        lwz high_coef_bits, 0xc(in)
                        ps_add f3, f2, f9
                        lwz coefs_4_5, 0x8(in)
                        ps_sub f9, f2, f9
                        psq_stu f8, 0x8(ws), 0, 0
                        ps_merge10 f9, f9, f9
                        psq_stu f3, 0x8(ws), 0, 0
                        ps_merge10 ft10, ft10, ft10
                        or high_coef_bits, high_coef_bits, coefs_4_5
                        psq_stu f9, 0x8(ws), 0, 0
                        ps_mul f7, f7, f6
                        psq_stu ft10, 0x8(ws), 0, 0
                        bdnz p1_1
                        b p1_done
                    p1_3:
                        psq_l f1, 0x4(in), 0, 5
                        psq_l f2, 0x8(q), 0, 0
                        addi in, in, 0x10
                        ps_mul f1, f1, f2
                        addi q, q, 0x20
                        ps_sub ft12, f7, f1
                        ps_add ft13, f7, f1
                        lwz high_coef_bits, 0xc(in)
                        ps_madd ft11, f1, kSqrt2, ft12
                        ps_nmsub ft10, f1, kSqrt2, ft13
                        ps_mul f3, ft12, kC2
                        ps_merge00 ft11, ft13, ft11
                        lwz coefs_4_5, 0x8(in)
                        ps_nmsub f9, f1, kC8, f3
                        ps_merge00 ft10, ft10, ft12
                        lwz coefs_2_3, 0x4(in)
                        ps_sub f9, f9, ft13
                        ps_nmsub f8, f7, kC6, f3
                        lhz stride, 0x2(in)
                        ps_merge11 ft13, ft13, f9
                        ps_msub f3, ft12, kSqrt2, f9
                        psq_l f7, 0x0(in), 0, 5
                        ps_add f2, ft11, ft13
                        ps_sub f8, f8, f3
                        psq_l f6, 0x0(q), 0, 0
                        ps_merge11 ft12, f3, f8
                        ps_sub ft11, ft11, ft13
                        psq_stu f2, 0x8(ws), 0, 0
                        ps_add f4, ft10, ft12
                        ps_sub f1, ft10, ft12
                        or high_coef_bits, high_coef_bits, coefs_4_5
                        psq_stu f4, 0x8(ws), 0, 0
                        ps_merge10 f1, f1, f1
                        ps_merge10 ft11, ft11, ft11
                        psq_stu f1, 0x8(ws), 0, 0
                        ps_mul f7, f7, f6
                        psq_stu ft11, 0x8(ws), 0, 0
                        bdnz p1_1
                        b p1_done
                    p1_4:
                        psq_l f2, 0x4(in), 0, 5
                        psq_l ft10, 0x8(q), 0, 0
                        ps_mul f2, f2, ft10
                        psq_l ft13, 0x8(in), 0, 5
                        psq_l f9, 0x10(q), 0, 0
                        ps_merge01 f4, f7, f2
                        psq_l ft12, 0xc(in), 0, 5
                        ps_merge01 f1, f2, f7
                        psq_l f8, 0x18(q), 0, 0
                        addi in, in, 0x10
                        ps_madd ft11, ft13, f9, f4
                        ps_nmsub ft10, ft13, f9, f4
                        ps_madd f9, ft12, f8, f1
                        ps_nmsub f8, ft12, f8, f1
                        addi q, q, 0x20
                        ps_add f4, ft11, f9
                        ps_sub ft12, ft11, f9
                        ps_msub ft13, f8, kSqrt2, f9
                        lwz high_coef_bits, 0xc(in)
                        ps_sub f3, f8, ft10
                        ps_add f1, ft10, ft13
                        ps_sub ft13, ft10, ft13
                        ps_mul f3, f3, kC2
                        lwz coefs_4_5, 0x8(in)
                        ps_merge00 f1, f4, f1
                        ps_nmsub f9, ft10, kC8, f3
                        ps_msub ft11, f8, kC6, f3
                        lwz coefs_2_3, 0x4(in)
                        ps_sub f9, f9, f4
                        ps_merge00 ft13, ft13, ft12
                        lhz stride, 0x2(in)
                        ps_madd ft10, ft12, kSqrt2, f9
                        ps_merge11 f8, f4, f9
                        psq_l f7, 0x0(in), 0, 5
                        ps_sub ft11, ft11, ft10
                        ps_add ft12, f1, f8
                        psq_l f6, 0x0(q), 0, 0
                        ps_merge11 ft11, ft10, ft11
                        ps_sub f4, f1, f8
                        ps_mul f7, f7, f6
                        ps_add ft10, ft13, ft11
                        ps_sub f9, ft13, ft11
                        psq_stu ft12, 0x8(ws), 0, 0
                        ps_merge10 ft10, ft10, ft10
                        psq_stu f9, 0x8(ws), 0, 0
                        ps_merge10 f4, f4, f4
                        psq_stu ft10, 0x8(ws), 0, 0
                        or high_coef_bits, high_coef_bits, coefs_4_5
                        psq_stu f4, 0x8(ws), 0, 0
                        bdnz p1_1
                    p1_done:
                    }
#endif
                    stride = dec->comps[c].width;
                    ws = wsbase;
                    in = (void *)dec->comps[c].dest;
#ifdef __MWERKS__
                    asm {
                        psq_l f7, 0x0(ws), 0, 0
                        mullw off, stride, y
                        psq_l f6, 0x80(ws), 0, 0
                        psq_l f5, 0x40(ws), 0, 0
                        slwi lower_half_off, stride, 2
                        ps_add f9, f7, f6
                        add off, off, xoff
                        psq_l f4, 0xc0(ws), 0, 0
                        ps_sub f3, f7, f6
                        add lower_half_off, off, lower_half_off
                        ps_add f9, f9, kBias
                        li cnt, 0x3
                        ps_add f8, f5, f4
                        add out, in, off
                        ps_sub f2, f5, f4
                        add lower_half_out, in, lower_half_off
                        ps_add f4, f9, f8
                        mtctr cnt
                        ps_add f3, f3, kBias
                    p2_0:
                        psq_l ft11, 0x20(ws), 0, 0
                        ps_msub f2, f2, kSqrt2, f8
                        psq_l ft10, 0x60(ws), 0, 0
                        ps_sub ft12, f9, f8
                        ps_add f1, f3, f2
                        psq_l f9, 0xa0(ws), 0, 0
                        ps_sub ft13, f3, f2
                        psq_l f8, 0xe0(ws), 0, 0
                        ps_add f3, f9, ft10
                        ps_sub f9, f9, ft10
                        ps_add f2, ft11, f8
                        ps_sub ft11, ft11, f8
                        addi ws, ws, 0x8
                        ps_add f8, f2, f3
                        ps_sub ft10, f2, f3
                        psq_l f7, 0x0(ws), 0, 0
                        ps_add f3, f9, ft11
                        psq_l f6, 0x80(ws), 0, 0
                        ps_add f2, f4, f8
                        ps_mul f3, f3, kC2
                        psq_l f5, 0x40(ws), 0, 0
                        ps_sub f0, f4, f8
                        ps_madd f9, f9, kC8, f3
                        psq_l f4, 0xc0(ws), 0, 0
                        ps_sub f9, f9, f8
                        addi off, off, 0x2
                        psq_st f2, 0x0(out), 0, 6
                        ps_msub ft11, ft11, kC6, f3
                        ps_add f2, f1, f9
                        ps_msub ft10, ft10, kSqrt2, f9
                        ps_sub f1, f1, f9
                        psq_stu f2, 0x8(out), 0, 6
                        ps_add f3, ft13, ft10
                        ps_add ft11, ft11, ft10
                        psq_stu f3, 0x8(out), 0, 6
                        addi lower_half_off, lower_half_off, 0x2
                        ps_sub f2, ft12, ft11
                        ps_add f3, ft12, ft11
                        psq_stu f2, 0x8(out), 0, 6
                        ps_sub f2, ft13, ft10
                        ps_add f9, f7, f6
                        psq_st f3, 0x0(lower_half_out), 0, 6
                        ps_sub f3, f7, f6
                        ps_add f9, f9, kBias
                        psq_stu f2, 0x8(lower_half_out), 0, 6
                        ps_add f8, f5, f4
                        ps_sub f2, f5, f4
                        psq_stu f1, 0x8(lower_half_out), 0, 6
                        add out, in, off
                        ps_add f4, f9, f8
                        psq_stu f0, 0x8(lower_half_out), 0, 6
                        ps_add f3, f3, kBias
                        add lower_half_out, in, lower_half_off
                        bdnz p2_0
                        psq_l ft11, 0x20(ws), 0, 0
                        ps_msub f2, f2, kSqrt2, f8
                        psq_l ft10, 0x60(ws), 0, 0
                        ps_sub ft12, f9, f8
                        ps_add f1, f3, f2
                        psq_l f9, 0xa0(ws), 0, 0
                        ps_sub ft13, f3, f2
                        psq_l f8, 0xe0(ws), 0, 0
                        ps_add f3, f9, ft10
                        ps_sub f9, f9, ft10
                        ps_add f2, ft11, f8
                        ps_sub ft11, ft11, f8
                        ps_add f8, f2, f3
                        ps_sub ft10, f2, f3
                        ps_add f3, f9, ft11
                        ps_add f2, f4, f8
                        ps_mul f3, f3, kC2
                        ps_sub f0, f4, f8
                        ps_madd f9, f9, kC8, f3
                        psq_st f2, 0x0(out), 0, 6
                        ps_sub f9, f9, f8
                        ps_msub ft11, ft11, kC6, f3
                        psq_st f0, 0x18(lower_half_out), 0, 6
                        ps_add f2, f1, f9
                        ps_msub ft10, ft10, kSqrt2, f9
                        ps_sub f1, f1, f9
                        psq_st f2, 0x8(out), 0, 6
                        ps_add f3, ft13, ft10
                        ps_add ft11, ft11, ft10
                        psq_st f3, 0x10(out), 0, 6
                        ps_sub f2, ft12, ft11
                        psq_st f1, 0x10(lower_half_out), 0, 6
                        ps_add f3, ft12, ft11
                        psq_st f2, 0x18(out), 0, 6
                        ps_sub f2, ft13, ft10
                        psq_st f3, 0x0(lower_half_out), 0, 6
                        psq_st f2, 0x8(lower_half_out), 0, 6
                    }
#else
                    host_idct((u8 *)in + stride * y + xoff, (s16 *)dec->blocks[blk + col], q, 8, stride * 4);
#endif
                    xoff += 32;
                }
                blk += (u8)comp->hs;
            }
        }
        if (dec->restartEnabled) {
            dec->restartLeft--;
            if (dec->restartLeft == 0) {
                dec->restartLeft = dec->restart;
                dec->bitPos = 33;
                for (c = 0; c < dec->numComp; c++) {
                    dec->comps[c].pred = 0;
                }
            }
        }
    }
    dec->mcuRow++;
    dec->outputY += dec->mcuHeight;
    return dec->mcuRow < dec->mcuy ? 0 : 1;
}

#include "ppc_intrinsics.h"
#include "psvec_quant.h"

extern const u8 jpeg_dec_zigzag_order[80];

u32 JpegDecReadBits(THPDecoder *decoder, u32 count);
s32 JpegDecDecodeHuffDc(THPDecoder *decoder, u8 index);
s32 JpegDecDecodeHuffAc(THPDecoder *decoder, ThpHuffTab *table);

void JpegDecDecodeBlock(THPDecoder *decoder, u8 idx, s16 *out) {
    ThpHuffTab *table;
    s32 n;
    s16 v;
    s32 i;
    s32 r;
    s32 m;
    s32 w;
    s32 t;
    u8 selector;

    PPC_DCBZ(out, 0);
    selector = (decoder->comps[idx].dc & 0x7F) << 1;
    PPC_DCBZ(out, 0x20);
    n = JpegDecDecodeHuffDc(decoder, selector);
    PPC_DCBZ(out, 0x40);
    v = 0;
    PPC_DCBZ(out, 0x60);
    table = &decoder->huff[(u8)((decoder->comps[idx].ac << 1) + 1)];
    if (n != 0) {
        v = JpegDecReadBits(decoder, n & 0xFF);
        if (PPC_CNTLZW(v) > (32 - n)) {
            v = (-1 << n) + v;
            v++;
        }
    }
    v = (s16)decoder->comps[idx].pred + v;
    decoder->comps[idx].pred = v;
    out[0] = v;
    i = 1;
    while (i < 64) {
        r = JpegDecDecodeHuffAc(decoder, table);
        m = r & 0xF;
        t = r >> 4;
        if (m != 0) {
            i += t;
            w = JpegDecReadBits(decoder, m);
            if (PPC_CNTLZW(w) > (32 - m)) {
                w = (-1 << m) + w;
                w++;
            }
            out[(jpeg_dec_zigzag_order)[i]] = w;
        } else {
            if (t == 15) {
                i += 15;
            } else {
                break;
            }
        }
        i++;
    }
}

u32 JpegDecReadBits(THPDecoder *decoder, u32 count) {
    u32 v;
    u32 n;
    s32 i;

    v = JpegDecReadBit(decoder);
    n = count & 0xFF;
    if (n == 1) {
        return v;
    }
    if (n == 2) {
        return (v << 1) + JpegDecReadBit(decoder);
    }
    if (n == 3) {
        v = (v << 1) + JpegDecReadBit(decoder);
        return (v << 1) + JpegDecReadBit(decoder);
    }
    v = (v << 1) + JpegDecReadBit(decoder);
    v = (v << 1) + JpegDecReadBit(decoder);
    v = (v << 1) + JpegDecReadBit(decoder);
    if (n == 4) {
        return v;
    }
    for (i = 4; i < (s32)n; i++) {
        v = (v << 1) + JpegDecReadBit(decoder);
    }
    return v;
}

s32 JpegDecDecodeHuffDc(THPDecoder *decoder, u8 index) {
    ThpHuffTab *table;
    s32 value;
    u32 i;

    table = &decoder->huff[index];
    i = 1;
    value = JpegDecReadBit(decoder);
    while (value > table->maxcode[i]) {
        value <<= 1;
        value |= JpegDecReadBit(decoder);
        i++;
    }
    return *(u8 *)(value + table->valptr[i] + (uintptr_t)table->vals);
}

s32 JpegDecDecodeHuffAc(THPDecoder *decoder, ThpHuffTab *table) {
    s32 value;
    s32 i;

    i = 1;
    value = JpegDecReadBit(decoder);
    while (value > table->maxcode[i]) {
        value <<= 1;
        value |= JpegDecReadBit(decoder);
        i++;
    }
    return *(u8 *)(value + table->valptr[i] + (uintptr_t)table->vals);
}

void JpegDecConvRow422ToYUY2(register void *d, register void *a, register void *b, register void *c, u32 n) {
    register f32 level_offset = 16.5f;
    register f32 y_scale = 0.8595f;
    register f32 cb_scale = 0.8757f;
    register f32 cr_scale = 0.878f;
    u32 i;

    for (i = 0; i < n; i += 4) {
        psq2_merge4(d, a, b, c, level_offset, y_scale, cb_scale, cr_scale)
    }
}

void JpegDecConvRow444ToYUY2(register void *d, register void *a, register void *b, register void *c, u32 n) {
    register f32 level_offset = 16.5f;
    register f32 y_scale = 0.8595f;
    register f32 cb_scale = 0.8757f;
    register f32 cr_scale = 0.878f;
    register f32 pair_a, pair_b, pair_c;
    u32 i;

    psq27_merge2_setup(y_scale, cb_scale, cr_scale)
    for (i = 0; i < n; i += 2) {
        psq27_merge2(d, a, b, c, level_offset, pair_a, pair_b, pair_c)
    }
}

/* YCbCr -> RGB constants read by the two colour-conversion leaves below. */
static const f32 sYCbCrBias = 128.0f;
static const f32 sCrToR = 1.4026f;
static const f32 sCrToG = -0.71414f;
static const f32 sCbToG = -0.34414f;
static const f32 sCbToB = 1.772f;

#ifdef __MWERKS__
asm void JpegDecConvTileRow422ToRGBA8(register u8 *out, register u8 *y, register u8 *u, register u8 *v, register u8 *alpha) {
    nofralloc
    lfs f0, sYCbCrBias
    lfs f1, sCrToR
    lfs f2, sCrToG
    lfs f3, sCbToG
    lfs f4, sCbToB
    psq_l f5, 0x0(r5), 0, 2
    psq_l f6, 0x0(r6), 0, 2
    ps_sub f5, f5, f0
    ps_sub f6, f6, f0
    psq_l f0, 0x0(r4), 0, 2
    psq_l f9, 0x0(r7), 1, 2
    ps_madds0 f8, f4, f5, f0
    ps_madds0 f7, f2, f6, f0
    ps_madds0 f0, f1, f6, f0
    ps_madds0 f7, f3, f5, f7
    ps_merge00 f10, f9, f0
    ps_merge00 f11, f7, f8
    psq_st f10, 0x0(r3), 0, 2
    psq_st f11, 0x20(r3), 0, 2
    ps_merge01 f10, f9, f0
    ps_merge11 f11, f7, f8
    psq_st f10, 0x2(r3), 0, 2
    psq_st f11, 0x22(r3), 0, 2
    psq_l f0, 0x2(r4), 0, 2
    ps_madds1 f8, f4, f5, f0
    ps_madds1 f7, f2, f6, f0
    ps_madds1 f0, f1, f6, f0
    ps_madds1 f7, f3, f5, f7
    ps_merge00 f10, f9, f0
    ps_merge00 f11, f7, f8
    psq_st f10, 0x4(r3), 0, 2
    psq_st f11, 0x24(r3), 0, 2
    ps_merge01 f10, f9, f0
    ps_merge11 f11, f7, f8
    psq_st f10, 0x6(r3), 0, 2
    psq_st f11, 0x26(r3), 0, 2
    blr
}
#else
/* YCbCr to RGBA for a row of four pixels in a GX RGBA8 tile (alpha and red, then green and blue
   0x20 bytes later). One chroma sample covers `share` pixels. */
static u8 host_u8(f32 x) {
    return x <= 0.0f ? 0 : x >= 255.0f ? 255 : (u8)x;
}

static void host_yuv_row(u8 *out, const u8 *y, const u8 *u, const u8 *v, const u8 *alpha, s32 share) {
    s32 i;

    for (i = 0; i < 4; i++) {
        f32 cb = u[i / share] - sYCbCrBias;
        f32 cr = v[i / share] - sYCbCrBias;

        out[2 * i] = *alpha;
        out[2 * i + 1] = host_u8(__builtin_fmaf(sCrToR, cr, y[i]));
        out[2 * i + 0x20] = host_u8(__builtin_fmaf(sCbToG, cb, __builtin_fmaf(sCrToG, cr, y[i])));
        out[2 * i + 0x21] = host_u8(__builtin_fmaf(sCbToB, cb, y[i]));
    }
}

void JpegDecConvTileRow422ToRGBA8(u8 *out, u8 *y, u8 *u, u8 *v, u8 *alpha) { host_yuv_row(out, y, u, v, alpha, 2); }
#endif

#ifdef __MWERKS__
asm void JpegDecConvTileRow444ToRGBA8(register u8 *out, register u8 *y, register u8 *u, register u8 *v, register u8 *alpha) {
    nofralloc
    lfs f0, sYCbCrBias
    lfs f1, sCrToR
    lfs f2, sCrToG
    lfs f3, sCbToG
    lfs f4, sCbToB
    psq_l f6, 0x0(r5), 0, 2
    psq_l f7, 0x0(r6), 0, 2
    ps_sub f6, f6, f0
    ps_sub f7, f7, f0
    psq_l f5, 0x0(r4), 0, 2
    psq_l f10, 0x0(r7), 1, 2
    ps_madd f9, f6, f4, f5
    ps_madd f8, f7, f2, f5
    ps_madd f5, f7, f1, f5
    ps_madd f8, f6, f3, f8
    ps_merge00 f6, f10, f5
    ps_merge00 f7, f8, f9
    psq_st f6, 0x0(r3), 0, 2
    psq_st f7, 0x20(r3), 0, 2
    ps_merge01 f6, f10, f5
    ps_merge11 f7, f8, f9
    psq_st f6, 0x2(r3), 0, 2
    psq_st f7, 0x22(r3), 0, 2
    psq_l f6, 0x2(r5), 0, 2
    psq_l f7, 0x2(r6), 0, 2
    ps_sub f6, f6, f0
    ps_sub f7, f7, f0
    psq_l f5, 0x2(r4), 0, 2
    ps_madd f9, f6, f4, f5
    ps_madd f8, f7, f2, f5
    ps_madd f5, f7, f1, f5
    ps_madd f8, f6, f3, f8
    ps_merge00 f6, f10, f5
    ps_merge00 f7, f8, f9
    psq_st f6, 0x4(r3), 0, 2
    psq_st f7, 0x24(r3), 0, 2
    ps_merge01 f6, f10, f5
    ps_merge11 f7, f8, f9
    psq_st f6, 0x6(r3), 0, 2
    psq_st f7, 0x26(r3), 0, 2
    blr
}
#else
void JpegDecConvTileRow444ToRGBA8(u8 *out, u8 *y, u8 *u, u8 *v, u8 *alpha) { host_yuv_row(out, y, u, v, alpha, 1); }
#endif
