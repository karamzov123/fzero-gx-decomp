#include "types.h"

typedef struct ThpComp {
    u8 id;          /* 0x00 */
    u8 h;           /* 0x01 */
    u8 v;           /* 0x02 */
    u8 tq;          /* 0x03 */
    u8 dc;          /* 0x04 */
    u8 ac;          /* 0x05 */
    u16 pred;       /* 0x06 */
    s32 w8;         /* 0x08 */
    s32 hC;         /* 0x0C */
    u8 *buf;        /* 0x10 */
    u8 *dest;       /* 0x14 */
    s32 hs;         /* 0x18 */
    s32 vs;         /* 0x1C */
    s32 blocks;     /* 0x20 */
    s32 hpix;       /* 0x24 */
    s32 rows;       /* 0x28 */
    s32 cols;       /* 0x2C */
} ThpComp;          /* size 0x30 */

typedef struct ThpHuffTab {
    u8 *bits;       /* 0x00 */
    s8 *huffsize;   /* 0x04 */
    s32 *huffcode;  /* 0x08 */
    u16 numVals;    /* 0x0C */
    u8 pad_E[0x2];  /* 0x0E */
    u8 *vals;       /* 0x10 */
    u8 pad_14[0x4]; /* 0x14 */
    s32 maxcode[16];/* 0x18..0x57 */
    s32 sentinel;   /* 0x58 */
    s32 pad_5C;     /* 0x5C */
    s32 valptr[16]; /* 0x60..0x9F */
    u8 pad_A0[4];   /* 0xA0..0xA3 */
    u32 size_len;   /* 0xA4..0xA7 */
} ThpHuffTab;       /* size 0xA8 */

typedef struct THPDecoder {
    f32 quant[4][64];      /* 0x000 */
    u8 *ptr;               /* 0x400 */
    u8 *scan;              /* 0x404 */
    u16 width;             /* 0x408 */
    u16 height;            /* 0x40A */
    u16 unk_40C;           /* 0x40C */
    u16 unk_40E;           /* 0x40E */
    u32 bitBuffer;         /* 0x410 */
    s32 bitPos;            /* 0x414 */
    u8 validHuffmanTabs;   /* 0x418 */
    u8 validQuantTabs;     /* 0x419 */
    u8 maxH;               /* 0x41A */
    u8 maxV;               /* 0x41B */
    u8 numComp;            /* 0x41C */
    u8 unk_41D;            /* 0x41D */
    u8 unk_41E;            /* 0x41E */
    u8 format;             /* 0x41F */
    ThpHuffTab huff[4];    /* 0x420 */
    ThpComp comps[3];      /* 0x6C0 */
    u8 *blocks[16];        /* 0x750 */
    u8 mcu[0x10];          /* 0x790 */
    u16 mcux;              /* 0x7A0 */
    u16 nblocks;           /* 0x7A2 */
    u16 mcuy;              /* 0x7A4 */
    u16 unk_7A6;           /* 0x7A6 */
    u16 unk_7A8;           /* 0x7A8 */
    u16 unk_7AA;           /* 0x7AA */
    u16 unk_7AC;           /* 0x7AC */
    u16 restart;           /* 0x7AE */
    u16 restartLeft;       /* 0x7B0 */
    u8 pad_7B2[0x2];       /* 0x7B2 */
    u8 *heap;              /* 0x7B4 */
    u32 gqr2;              /* 0x7B8 */
    u32 gqr5;              /* 0x7BC */
    u32 gqr6;              /* 0x7C0 */
    u32 gqr7;              /* 0x7C4 */
} THPDecoder;

typedef THPDecoder ThpDec;

const u8 lbl_8008FF50[80] __attribute__((aligned(16))) = {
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

u8 fn_8003A4E8(ThpDec *d, u8 idx, u8 *counts);
u8 fn_8003A680(ThpDec *arg0, u8 arg1);
s32 fn_8003A760(ThpDec *arg0, u8 arg1);
s32 fn_8003A91C(ThpDec *d);

static inline s32 divUp(s32 a, s32 b) {
    a = b + a;
    return (a - 1) / b;
}

s32 fn_80039C40(ThpDec *d) {
    u8 i;
    u32 b;
    ThpComp *c;
    /* WARNING: compiler-diff device, not original code: lab_t0/lab_t1 carriers for divUp arguments; d->height and d->maxV * 8 written directly 16 diff lines, lab_t1 alone dropped 8 (divUp operand order a+b vs (a-1)+b) */
    u32 lab_t0;
    u32 lab_t1;
    /* WARNING: compiler-diff device, not original code: lab_t1_ divisor carrier; d->maxH / d->maxV passed directly 34 diff lines */
    u32 lab_t1_;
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
    lab_t0 = d->height;
    lab_t1 = d->maxV * 8;
    b = divUp(lab_t0, lab_t1);
    d->unk_7A8 = divUp(lab_t0, b);
    {
        u8 k;
        for (k = 0; k < d->numComp; k++) {
            lab_t1_ = d->maxH;
            (d->comps)[k].w8 = divUp(d->width * (d->comps)[k].h, lab_t1_);
            lab_t1_ = d->maxV;
            (d->comps)[k].hC = divUp(d->height * (d->comps)[k].v, lab_t1_);
        }
    }
    return 0;
}

s32 fn_80039E48(ThpDec *arg0) {
    u16 v2;
    u8 v4;
    u32 v5;
    u16 v20;
    u16 v19;
    u16 v22;
    union { f64 alignment; f32 values[64]; } quantBuffer;
    /* Preserve the existing MWCC stack layout; direct scale loads below match retail. */
    const f64 *scale;
    v2 = (arg0->ptr[0] << 8) | arg0->ptr[1];
    arg0->ptr += 2;
    scale = quantScale;
    v2 -= 2;
    do {
        v4 = *arg0->ptr++;
        for (v5 = 0; (u16)v5 < 64; v5 += 8) {
            quantBuffer.values[lbl_8008FF50[v5]] = (f32)(u32)*arg0->ptr++;
            quantBuffer.values[lbl_8008FF50[(u16)(v5 + 1)]] = (f32)(u32)*arg0->ptr++;
            quantBuffer.values[lbl_8008FF50[(u16)(v5 + 2)]] = (f32)(u32)*arg0->ptr++;
            quantBuffer.values[lbl_8008FF50[(u16)(v5 + 3)]] = (f32)(u32)*arg0->ptr++;
            quantBuffer.values[lbl_8008FF50[(u16)(v5 + 4)]] = (f32)(u32)*arg0->ptr++;
            quantBuffer.values[lbl_8008FF50[(u16)(v5 + 5)]] = (f32)(u32)*arg0->ptr++;
            quantBuffer.values[lbl_8008FF50[(u16)(v5 + 6)]] = (f32)(u32)*arg0->ptr++;
            quantBuffer.values[lbl_8008FF50[(u16)(v5 + 7)]] = (f32)(u32)*arg0->ptr++;
        }
        arg0->validQuantTabs |= 1 << v4;
        v20 = 0;
        for (v19 = 0; v19 < 8; v19++) {
            for (v22 = 0; v22 < 8; v22++) {
                arg0->quant[v4][v20] = quantScale[v22] *
                    ((f64)quantBuffer.values[v20] * quantScale[v19]);
                v20++;
            }
        }
        v2 -= 65;
    } while (v2);
    return 0;
}

u8 fn_8003A1CC(ThpDec *info) {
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

        if ((err = fn_8003A4E8(info, tabIndex, bits)) != 0) {
            return err;
        }
        if ((err = fn_8003A680(info, tabIndex)) != 0) {
            return err;
        }
        fn_8003A760(info, tabIndex);
        length -= numVals + 17;
        info->validHuffmanTabs |= 1 << tabIndex;
    } while (length);

    return 0;
}

s32 fn_8003A3D4(ThpDec *d) {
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
        u16 unk8;
        s16 shift;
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
        unk8 = d->comps[i].w8;
        shift = 16 >> diff;
        d->comps[i].buf = d->heap;
        d->heap += ((u16)unk8) * ((u16)shift);
    }

    d->ptr += 3;
    return fn_8003A91C(d);
}
/* WARNING: compiler-diff device, not original code: opt_propagation off + opt_lifetimes off around this function (THP SDK source has no pragmas); without both 715 object diff lines, keeping only opt_lifetimes off 14 */
#pragma opt_propagation off
#pragma opt_lifetimes off
u8 fn_8003A4E8(ThpDec *d, u8 idx, u8 *counts) {
    /* WARNING: compiler-diff device, not original code: one-field carrier; plain s8 c 50 diff lines */
    struct { s8 value; } c;
    s32 j;
    u32 t;
    s32 k;
    s32 i;
    s32 n = 0;
    s32 base;

    for (j = 1; j <= 16; j++) {
        n += ((j - 1)[counts]);
    }
    ((idx & 0xFF)[d->huff]).huffsize = (s8 *)d->heap;
    base = n + (u32)d->heap;
    d->heap = (u8 *)(base + 1);
    t = 0;
    for (i = 1; i <= 16; i++) {
        n = ((i - 1)[counts]);
        c.value = i;
        for (k = 0; k != n; k++) {
            ((idx & 0xFF)[d->huff]).huffsize[t] = c.value;
            t++;
        }
    }
    ((idx & 0xFF)[d->huff]).huffsize[t] = 0;
    ((idx & 0xFF)[d->huff]).size_len = t;
    return 0;
}
#pragma opt_lifetimes reset
#pragma opt_propagation reset

u8 fn_8003A680(ThpDec *arg0, u8 arg1) {
    s32 length;
    s32 k;
    s32 code;

    k = 0;
    length = arg0->huff[arg1].huffsize[0];
    while (arg0->huff[arg1].huffsize[k] != 0) {
        while (arg0->huff[arg1].huffsize[k] == length) {
            k++;
        }
        length++;
    }
    arg0->huff[arg1].huffcode = (s32 *)arg0->heap;
    arg0->heap += k * 4;
    k = 0;
    code = 0;
    length = arg0->huff[arg1].huffsize[0];
    while (arg0->huff[arg1].huffsize[k] != 0) {
        while (arg0->huff[arg1].huffsize[k] == length) {
            arg0->huff[arg1].huffcode[k++] = code;
            code++;
        }
        code <<= 1;
        length++;
    }
    return 0;
}

s32 fn_8003A760(ThpDec *arg0, u8 arg1) {
    ThpHuffTab *p = &arg0->huff[arg1];
    s32 acc = 0;
    s32 i;

    for (i = 1; i <= 16; i++) {
        if (p->bits[i - 1] != 0) {
            p->valptr[i - 1] = acc - p->huffcode[acc];
            acc += p->bits[i - 1];
            p->maxcode[i - 1] = p->huffcode[acc - 1];
        } else {
            p->maxcode[i - 1] = -1;
            p->valptr[i - 1] = -1;
        }
    }
    p->sentinel = 0xFFFFF;
    return 0;
}

#define CEIL_DIV(a, b) (((b) - 1 + (a)) / (b))

s32 fn_8003A91C(ThpDec *d) {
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
extern f32 lbl_801788C0[64];
void fn_8003B63C(u8 *self, u8 idx, s16 *out);

u8 fn_8003AB08(THPDecoder *dec) {
    register f32 kBias;
    register f32 kC8;
    register f32 kC6;
    register f32 kC2;
    register f32 kSqrt2;
    u32 i;
    register f32 *ws;
    register u32 stride;
    register u32 tmp;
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
            fn_8003B63C((u8 *)dec, dec->mcu[b], (s16 *)dec->blocks[b]);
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
            y = (s32)dec->unk_7AA >> (dec->maxV - comp->v);
            for (row = 0; row < comp->vs; row++, y += 8) {
                register s16 *in;
                xoff = x * comp->hpix;
                for (col = 0; col < comp->hs; col++) {
                    in = (s16 *)dec->blocks[blk + col];
                    q = dec->quant[dec->comps[c].tq];
                    ws = lbl_801788C0 - 2;
                    for (i = 0; i < 8; i++) {
                        asm {
                            lwz tmp, 0xc(in)
                            cmpwi tmp, 0x0
                            bne pass1_full
                            lwz tmp, 0x8(in)
                            cmpwi tmp, 0x0
                            bne pass1_full
                            lwz tmp, 0x4(in)
                            cmpwi tmp, 0x0
                            bne pass1_half
                            lhz tmp, 0x2(in)
                            cmpwi tmp, 0x0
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
                    stride = dec->comps[c].w8;
                    obase = dec->comps[c].dest;
                    off = xoff + y * stride;
                    ws = lbl_801788C0;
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
                    xoff += 8;
                }
                blk += (u8)comp->hs;
            }
        }
        if (dec->unk_41E) {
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
    dec->unk_7A6++;
    dec->unk_7AA += dec->unk_7A8;
    return dec->unk_7A6 < dec->mcuy ? 0 : 1;
}

u8 fn_8003B010(THPDecoder *dec) {
    register f32 ft10;
    register f32 ft11;
    register f32 ft12;
    register f32 ft13;
    register f32 kBias;
    register f32 kC8;
    register f32 kC6;
    register f32 kC2;
    register f32 kSqrt2;
    register u32 t1;
    register u8 *out2;
    register u32 stride;
    register f32 *q;
    u8 c;
    u8 x;
    register u32 t0;
    register f32 *wsbase;
    register u32 t2;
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
    register u32 off2;

    wsbase = lbl_801788C0;
    kSqrt2 = 1.4142135f;
    kC2 = 1.847759f;
    kC6 = 1.0823922f;
    kC8 = -2.613126f;
    kBias = 1024.0f;

    for (x = 0; x < dec->mcux; x++) {
        for (b = 0; b < dec->nblocks; b++) {
            fn_8003B63C((u8 *)dec, dec->mcu[b], (s16 *)dec->blocks[b]);
        }
        blk = 0;
        for (c = 0; c < dec->numComp; c++) {
            comp = &dec->comps[c];
            y = (s32)dec->unk_7AA >> (dec->maxV - comp->v);
            for (row = 0; row < comp->vs; row++, y += 8) {
                xoff = x * comp->hpix * 4;
                for (col = 0; col < comp->hs; col++) {
                    in = (s16 *)dec->blocks[blk + col];
                    q = dec->quant[dec->comps[c].tq];
                    ws = lbl_801788C0 - 2;
                    asm {
                        li stride, 0x8
                        mtctr stride
                    p1_0:
                        psq_l f7, 0x0(in), 0, 5
                        psq_l f6, 0x0(q), 0, 0
                        ps_mul f7, f7, f6
                        lwz t0, 0xc(in)
                        lwz t1, 0x8(in)
                        or t0, t0, t1
                        lwz t2, 0x4(in)
                        lhz stride, 0x2(in)
                    p1_1:
                        cmpwi t0, 0x0
                        bne p1_4
                        cmpwi t2, 0x0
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
                        lwz t2, 0x4(in)
                        ps_msub ft12, f7, kSqrt2, ft13
                        lhz stride, 0x2(in)
                        ps_merge11 ft10, f7, ft13
                        psq_l f6, 0x0(q), 0, 0
                        ps_nmsub ft11, f7, f1, ft12
                        ps_add f8, f2, ft10
                        psq_l f7, 0x0(in), 0, 5
                        ps_merge11 f9, ft12, ft11
                        ps_sub ft10, f2, ft10
                        lwz t0, 0xc(in)
                        ps_add f3, f2, f9
                        lwz t1, 0x8(in)
                        ps_sub f9, f2, f9
                        psq_stu f8, 0x8(ws), 0, 0
                        ps_merge10 f9, f9, f9
                        psq_stu f3, 0x8(ws), 0, 0
                        ps_merge10 ft10, ft10, ft10
                        or t0, t0, t1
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
                        lwz t0, 0xc(in)
                        ps_madd ft11, f1, kSqrt2, ft12
                        ps_nmsub ft10, f1, kSqrt2, ft13
                        ps_mul f3, ft12, kC2
                        ps_merge00 ft11, ft13, ft11
                        lwz t1, 0x8(in)
                        ps_nmsub f9, f1, kC8, f3
                        ps_merge00 ft10, ft10, ft12
                        lwz t2, 0x4(in)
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
                        or t0, t0, t1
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
                        lwz t0, 0xc(in)
                        ps_sub f3, f8, ft10
                        ps_add f1, ft10, ft13
                        ps_sub ft13, ft10, ft13
                        ps_mul f3, f3, kC2
                        lwz t1, 0x8(in)
                        ps_merge00 f1, f4, f1
                        ps_nmsub f9, ft10, kC8, f3
                        ps_msub ft11, f8, kC6, f3
                        lwz t2, 0x4(in)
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
                        or t0, t0, t1
                        psq_stu f4, 0x8(ws), 0, 0
                        bdnz p1_1
                    p1_done:
                    }
                    stride = dec->comps[c].w8;
                    ws = wsbase;
                    in = (void *)dec->comps[c].dest;
                    asm {
                        psq_l f7, 0x0(ws), 0, 0
                        mullw off, stride, y
                        psq_l f6, 0x80(ws), 0, 0
                        psq_l f5, 0x40(ws), 0, 0
                        slwi off2, stride, 2
                        ps_add f9, f7, f6
                        add off, off, xoff
                        psq_l f4, 0xc0(ws), 0, 0
                        ps_sub f3, f7, f6
                        add off2, off, off2
                        ps_add f9, f9, kBias
                        li cnt, 0x3
                        ps_add f8, f5, f4
                        add out, in, off
                        ps_sub f2, f5, f4
                        add out2, in, off2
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
                        addi off2, off2, 0x2
                        ps_sub f2, ft12, ft11
                        ps_add f3, ft12, ft11
                        psq_stu f2, 0x8(out), 0, 6
                        ps_sub f2, ft13, ft10
                        ps_add f9, f7, f6
                        psq_st f3, 0x0(out2), 0, 6
                        ps_sub f3, f7, f6
                        ps_add f9, f9, kBias
                        psq_stu f2, 0x8(out2), 0, 6
                        ps_add f8, f5, f4
                        ps_sub f2, f5, f4
                        psq_stu f1, 0x8(out2), 0, 6
                        add out, in, off
                        ps_add f4, f9, f8
                        psq_stu f0, 0x8(out2), 0, 6
                        ps_add f3, f3, kBias
                        add out2, in, off2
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
                        psq_st f0, 0x18(out2), 0, 6
                        ps_add f2, f1, f9
                        ps_msub ft10, ft10, kSqrt2, f9
                        ps_sub f1, f1, f9
                        psq_st f2, 0x8(out), 0, 6
                        ps_add f3, ft13, ft10
                        ps_add ft11, ft11, ft10
                        psq_st f3, 0x10(out), 0, 6
                        ps_sub f2, ft12, ft11
                        psq_st f1, 0x10(out2), 0, 6
                        ps_add f3, ft12, ft11
                        psq_st f2, 0x18(out), 0, 6
                        ps_sub f2, ft13, ft10
                        psq_st f3, 0x0(out2), 0, 6
                        psq_st f2, 0x8(out2), 0, 6
                    }
                    xoff += 32;
                }
                blk += (u8)comp->hs;
            }
        }
        if (dec->unk_41E) {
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
    dec->unk_7A6++;
    dec->unk_7AA += dec->unk_7A8;
    return dec->unk_7A6 < dec->mcuy ? 0 : 1;
}

#include "ppc_intrinsics.h"
#include "psvec_quant.h"

struct ThpTable {
    u8 pad_0[0x10];
    u32 unk_10;
    s32 unk_14[0x12];
    u32 unk_5c[0x13];
};

struct ThpRoot {
    u8 pad_0[0x420];
    struct ThpTable table[0x100];
};

struct BlockState {
    u8 dc_table;
    u8 ac_table;
    s16 predictor;
    u8 pad_4[0x2c];
};

struct BlockStates {
    u8 pad_0[0x6c4];
    struct BlockState block[0x100];
};

extern const u8 lbl_8008FF50[80];
extern u32 fn_8003D42C();  /* THPBits.c */

u32 fn_8003B798(u32 arg0, u32 arg1);
s32 fn_8003B8A8(struct ThpRoot *self, u8 index);
s32 fn_8003B930(int value, struct ThpTable *data);

void fn_8003B63C(u8 *self, u8 idx, s16 *out) {
    u8 *tab;
    struct ThpTable *d;
    s32 off;
    s32 n;
    struct BlockStates *state;
    s16 v;
    s32 i;
    s32 r;
    s32 m;
    s32 w;
    s32 t;
    u8 selector;

    PPC_DCBZ(out, 0);
    off = idx * 0x30;
    tab = self + off;
    selector = (tab[0x6c4] & 0x7F) << 1;
    PPC_DCBZ(out, 0x20);
    n = fn_8003B8A8((struct ThpRoot *)self, selector);
    PPC_DCBZ(out, 0x40);
    v = 0;
    PPC_DCBZ(out, 0x60);
    d = (struct ThpTable *)(self + (u8)((tab[0x6c5] << 1) + 1) * 0xa8 + 0x420);
    if (n != 0) {
        v = fn_8003B798((u32)self, n & 0xFF);
        if (PPC_CNTLZW(v) > (32 - n)) {
            v = (-1 << n) + v;
            v++;
        }
    }
    {
        state = (struct BlockStates *)(self + off);
        v = state->block[0].predictor + v;
        state->block[0].predictor = v;
        out[0] = v;
    }
    i = 1;
    while (i < 64) {
        r = fn_8003B930((int)self, d);
        m = r & 0xF;
        t = r >> 4;
        if (m != 0) {
            i += t;
            w = fn_8003B798((u32)self, m);
            if (PPC_CNTLZW(w) > (32 - m)) {
                w = (-1 << m) + w;
                w++;
            }
            out[(lbl_8008FF50)[i]] = w;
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

u32 fn_8003B798(u32 arg0, u32 arg1) {
    u32 v;
    u32 n;
    s32 i;

    v = fn_8003D42C(arg0, arg1);
    n = arg1 & 0xFF;
    if (n == 1) {
        return v;
    }
    if (n == 2) {
        return (v << 1) + fn_8003D42C(arg0);
    }
    if (n == 3) {
        v = (v << 1) + fn_8003D42C(arg0);
        return (v << 1) + fn_8003D42C(arg0);
    }
    v = (v << 1) + fn_8003D42C(arg0);
    v = (v << 1) + fn_8003D42C(arg0);
    v = (v << 1) + fn_8003D42C(arg0);
    if (n == 4) {
        return v;
    }
    for (i = 4; i < (s32)n; i++) {
        v = (v << 1) + fn_8003D42C(arg0);
    }
    return v;
}

s32 fn_8003B8A8(struct ThpRoot *self, u8 index) {
    struct ThpTable *table;
    s32 value;
    u32 i;

    table = &self->table[index];
    i = 1;
    value = fn_8003D42C(self);
    while (value > table->unk_14[i]) {
        value <<= 1;
        value |= fn_8003D42C(self);
        i++;
    }
    return ((u8 *)(value + table->unk_5c[i]))[table->unk_10];
}

s32 fn_8003B930(int value, struct ThpTable *data) {
    u8 *cursor;
    int result;
    int index;
    index = 1;
    result = fn_8003D42C(value);
    cursor = (u8 *)data + 4;

    while (result > *(int *)(cursor + 0x14)) {
        result <<= 1;
        result |= fn_8003D42C(value);
        cursor += 4;
        index += 1;
    }
    return *(u8 *)((((result) + (data->unk_5c[index])) + data->unk_10));
}

void fn_8003B9AC(register void *d, register void *a, register void *b, register void *c, u32 n) {
    register f32 k0 = 16.5f;
    register f32 k1 = 0.8595f;
    register f32 k2 = 0.8757f;
    register f32 k3 = 0.878f;
    u32 i;

    for (i = 0; i < n; i += 4) {
        psq2_merge4(d, a, b, c, k0, k1, k2, k3)
    }
}

void fn_8003BB30(register void *d, register void *a, register void *b, register void *c, u32 n) {
    register f32 k0 = 16.5f;
    register f32 k1 = 0.8595f;
    register f32 k2 = 0.8757f;
    register f32 k3 = 0.878f;
    register f32 t1, t2, t3;
    u32 i;

    psq27_merge2_setup(k1, k2, k3)
    for (i = 0; i < n; i += 2) {
        psq27_merge2(d, a, b, c, k0, t1, t2, t3)
    }
}

/* YCbCr -> RGB constants read by the two colour-conversion leaves below. */
static const f32 sYCbCrBias = 128.0f;
static const f32 sCrToR = 1.4026f;
static const f32 sCrToG = -0.71414f;
static const f32 sCbToG = -0.34414f;
static const f32 sCbToB = 1.772f;

asm void fn_8003BCE4(register u8 *out, register u8 *y, register u8 *u, register u8 *v, register u8 *alpha) {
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

asm void fn_8003BD78(register u8 *out, register u8 *y, register u8 *u, register u8 *v, register u8 *alpha) {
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
