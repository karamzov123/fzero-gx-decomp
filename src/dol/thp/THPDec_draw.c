#include "types.h"
#include "msl/string.h"
#include "gqr.h"

typedef struct JpegInfo {
    u16 width;
    u16 height;
    u32 format;
} JpegInfo;

typedef struct JpegInfoWH {
    u16 width;
    u16 height;
    u32 format;
} JpegInfoWH;

typedef struct ThpComp {
    u32 width;
    u32 height;
    u8 *base;
    u8 *dest;
    u32 hs;
    u32 vs;
    u8 pad_18[0x11];
    u8 nextHSamp;
    u8 nextVSamp;
    u8 pad_2B[0x5];
} ThpComp;

typedef struct THPDecoder {
    u8 pad_0[0x400];
    u8 *ptr;
    u8 *scan;
    u16 width;
    u16 height;
    u16 cleared_half_a;
    u16 cleared_half_b;
    u8 pad_410[0x4];
    u32 bitPos;
    u8 validHuffmanTabs;
    u8 validQuantTabs;
    u8 maxH;
    u8 maxV;
    u8 numComp;
    u8 cleared_byte;
    u8 restartEnabled;
    u8 format;
    u8 pad_420[0x330];
    u8 *blocks[16];
    u8 pad_790[0x10];
    u16 mcux;
    u8 pad_7A2[0x4];
    u16 mcuRow;
    u16 mcuHeight;
    u16 outputY;
    u16 linesDone;
    u16 restart;
    u16 restartLeft;
    u8 pad_7B2[0x2];
    u8 *heap;
    u32 gqr2;
    u32 gqr5;
    u32 gqr6;
    u32 gqr7;
} THPDecoder;

typedef struct JpegCtx {
    u8 *data;
    THPDecoder *dec;
} JpegCtx;

typedef struct ProfRec {
    u32 t0_start;
    u32 t0_end;
    u32 t2_start;
    u32 t2_end;
    u32 t1_start;
    u32 t1_end;
    u32 t3_start;
    u32 t3_end;
    u32 t0_total;
    u32 t2_total;
    u32 t1_total;
    u32 t3_total;
    u32 t0_max;
    u32 count;
} ProfRec;

extern ProfRec jpeg_dec_profile_records[];
extern void PPCMtmmcr0(u32 value);
extern void PPCMtmmcr1(u32 value);
extern u32 PPCMfpmc1(void);
extern u32 PPCMfpmc2(void);
extern u32 PPCMfpmc3(void);
extern u32 PPCMfpmc4(void);
extern void DCStoreRange(void *, u32);
extern u8 JpegDecReadHuffTables(THPDecoder *);
extern u8 JpegDecReadFrameHeader(THPDecoder *);
extern u8 JpegDecReadQuantTables(THPDecoder *);
extern u8 JpegDecReadScanHeader(THPDecoder *);
extern void JpegDecDecodeMcuRowLinear(THPDecoder *dec);
extern void JpegDecDecodeMcuRowTiled(THPDecoder *dec);
extern void JpegDecConvRow444ToYUY2(u8 *out, u8 *y, u8 *u, u8 *v, u32 width);
extern void JpegDecConvRow422ToYUY2(u8 *out, u8 *y, u8 *u, u8 *v, u32 width);
extern void JpegDecConvTileRow444ToRGBA8(u8 *out, u8 *y, u8 *u, u8 *v, u8 *alpha);
extern void JpegDecConvTileRow422ToRGBA8(u8 *out, u8 *y, u8 *u, u8 *v, u8 *alpha);
extern u32 GXGetTexBufferSize(u16 width, u16 height, u32 format, u8 mipmap, u8 max_lod);

#define DEC_COMP(dec) ((ThpComp *)((u8 *)(dec) + 0x6C8))

int JpegDecReadInfo(u8 *data, JpegInfo *info) {
    u8 hsamp[4];
    u8 vsamp[4];
    u8 quant[8];
    u8 count;
    u8 i;
    u8 c;
    u8 marker;
    u8 soi0;
    u8 soi1;
    u16 len;
    u32 j;

    memset(info, 0, 8);
    soi0 = *data++;
    soi1 = *data++;
    if (soi0 != 0xFF || soi1 != 0xD8) {
        return 0;
    }
    while (1) {
        if (*data++ != 0xFF) {
            return 0;
        }
        while (*data == 0xFF) {
            data++;
        }
        marker = *data++;
        if (marker == 0xC0) {
            info->height = data[4] | (data[3] << 8);
            info->width = data[6] | (data[5] << 8);
            count = data[7];
            data += 8;
            if (count != 3) {
                return 0;
            }
            for (i = 0; i < count; i++) {
                data++;
                c = *data++;
                data++;
                hsamp[i] = c >> 4;
                vsamp[i] = c & 0xF;
            }
            if (hsamp[0] / hsamp[1] == 2 && hsamp[0] / hsamp[2] == 2) {
                if (vsamp[0] / vsamp[1] == 2 && vsamp[0] / vsamp[2] == 2) {
                    info->format = 4;
                } else if (vsamp[0] == vsamp[1] && vsamp[0] == vsamp[2]) {
                    info->format = 2;
                }
            } else if (hsamp[0] == hsamp[1] && hsamp[0] == hsamp[2]) {
                if (vsamp[0] == vsamp[1] && vsamp[0] == vsamp[2]) {
                    info->format = 1;
                }
            } else {
                return 0;
            }
            break;
        } else if (marker >= 0xC0 && marker <= 0xFE) {
            len = data[1] | (data[0] << 8);
            data += 2;
            for (j = 0; j < (len - 2); j++) {
                data++;
            }
        } else {
            return 0;
        }
    }
    return 1;
}

static inline void JpegDecInit(THPDecoder *dec) {
    u8 i;
    u8 *buf;

    memset(dec, 0, sizeof(THPDecoder));
    dec->heap = (u8 *)dec;
    dec->heap += 0x7E0;
    dec->ptr = dec->scan;
    dec->bitPos = 0x21;
    dec->outputY = 0;
    dec->linesDone = 0;
    dec->mcuRow = 0;
    dec->cleared_byte = 0;
    dec->cleared_half_a = 0;
    dec->cleared_half_b = 0;
    dec->validHuffmanTabs = 0;
    dec->validQuantTabs = 0;
    buf = (u8 *)(((uintptr_t)dec->heap + 0x1F) & ~0x1F);
    dec->heap = buf + 0x800;
    for (i = 0; i < 16; i++) {
        dec->blocks[i] = buf + i * 0x80;
    }
}

int JpegDecReadHeader(JpegCtx *ctx, u8 *status, THPDecoder *work, u8 *data, JpegInfoWH *info) {
    struct { u16 value; } len;
    u8 found;
    u8 marker;
    u8 r;

    u32 bad;
    u32 seglen;
    u32 k;
    THPDecoder *dec = work;
    struct { u32 value; } j;

    bad = 0;
    switch (info->format) {
    case 1:
        bad = info->width % 8u;
        bad |= info->height % 8u;
        break;
    case 2:
        bad = info->width % 16u;
        bad |= info->height % 8u;
        break;
    case 4:
        bad = info->width % 16u;
        bad |= info->height % 16u;
        break;
    }
    if (bad != 0 || info->width > 0x400 || info->height > 0x400) {
        goto bad_size; /* shared error tail */
    }
    ctx->data = data;
    ctx->dec = dec;
    if (dec == NULL) {
        goto no_buffer; /* shared error tail */
    }
    JpegDecInit(dec);
    dec->ptr = ctx->data;
    found = 0;
    do {
        if (*dec->ptr++ != 0xFF) {
            goto bad_marker; /* shared error tail */
        }
        while (*dec->ptr == 0xFF) {
            dec->ptr++;
        }
        marker = *dec->ptr++;
        if (marker <= 0xD7) {
            if (marker == 0xC4) {
                r = JpegDecReadHuffTables(dec);
                if (r != 0) {
                    goto failed; /* shared error tail */
                }
            } else if (marker == 0xC0) {
                r = JpegDecReadFrameHeader(dec);
                dec->format = info->format;
                if (r != 0) {
                    goto failed; /* shared error tail */
                }
            } else {
                *status = 5;
                return 0;
            }
        } else if (marker >= 0xD8 && marker <= 0xDF) {
            if (marker == 0xDD) {
                dec->restartEnabled = 1;
                dec->ptr += 2;
                dec->restart = (dec->ptr[0] << 8) | dec->ptr[1];
                dec->ptr += 2;
                dec->restartLeft = dec->restart;
            } else if (marker == 0xDB) {
                r = JpegDecReadQuantTables(dec);
                if (r != 0) {
                    goto failed; /* shared error tail */
                }
            } else if (marker == 0xDA) {
                r = JpegDecReadScanHeader(dec);
                if (r != 0) {
                    goto failed; /* shared error tail */
                }
                found = 1;
                dec->scan = dec->ptr;
            } else if (marker != 0xD8) {
                *status = 5;
                return 0;
            }
        } else if (marker < 0xE0) {
        } else if (marker >= 0xE0 && marker <= 0xEF) {
            len.value = (dec->ptr[0] << 8) | dec->ptr[1];
            for (j.value = 0; j.value < len.value; j.value++) {
                dec->ptr++;
            }
        } else if (marker == 0xFE) {
            seglen = (dec->ptr[0] << 8) | dec->ptr[1];
            dec->ptr += 2;
            for (k = 0; k < seglen - 2; k++) {
                dec->ptr++;
            }
        } else {
            *status = 5;
            return 0;
        }
    } while (!found);
    *status = 0;
    return 1;

no_buffer:
    *status = 2;
    goto fail; /* Keep the verified branch to fail. */
bad_marker:
    *status = 1;
    goto fail; /* Keep the verified branch to fail. */
failed:
    *status = r;
    goto fail; /* Keep the verified branch to fail. */
bad_size:
    *status = 13;
fail:
    return 0;
}

void JpegDecDecodeYUY2(JpegCtx *handle, u8 *dst, u32 width, u32 height) {
    u32 stride;
    u8 vsub;
    u8 hsub;
    u32 h;
    s32 hraw;
    s32 vraw;
    u32 i;
    u32 ystride;
    u32 cstride;
    u32 w;
    u8 *out;
    u8 *y;
    u8 *u;
    u8 *v;
    THPDecoder *dec;

    out = dst - 2;
    dec = handle->dec;
    dec->ptr = dec->scan;
    dec->bitPos = 0x21;
    dec->outputY = 0;
    dec->linesDone = 0;
    dec->mcuRow = 0;
    dec->cleared_byte = 0;
    dec->cleared_half_a = 0;
    dec->cleared_half_b = 0;
    w = (dec->width > width) ? width : dec->width;
    h = dec->height;
    if (h > height) {
        h = height;
    }
    hraw = dec->maxH - DEC_COMP(dec)[0].nextHSamp;
    vraw = dec->maxV - DEC_COMP(dec)[0].nextVSamp;
    ystride = DEC_COMP(dec)[0].width;
    cstride = DEC_COMP(dec)[1].width;
    {
        u32 j;
        for (j = 0; j < dec->numComp; j++) {
            DEC_COMP(dec)[j].dest = DEC_COMP(dec)[j].base;
        }
    }
    dec->linesDone = 0;
    PPCMtmmcr1(0);
    PPCMtmmcr0(0);
    jpeg_dec_profile_records[5].t0_start = PPCMfpmc4();
    jpeg_dec_profile_records[5].t1_start = PPCMfpmc3();
    jpeg_dec_profile_records[5].t2_start = PPCMfpmc2();
    jpeg_dec_profile_records[5].t3_start = PPCMfpmc1();
    PPCMtmmcr0(0x8B);
    PPCMtmmcr1(0x78400000);
    dec->gqr2 = gqr_get2();
    gqr_set2_decode();
    dec->gqr5 = gqr_get5();
    gqr_set5_decode();
    dec->gqr6 = gqr_get6();
    gqr_set6_decode();
    dec->gqr7 = gqr_get7();
    gqr_set7_decode();
    stride = width * 2;
    vsub = vraw;
    hsub = hraw;
    while (dec->linesDone < h) {
        dec->outputY = 0;
        JpegDecDecodeMcuRowLinear(dec);
        dec->linesDone += dec->mcuHeight;
        y = DEC_COMP(dec)[0].dest - 2;
        u = DEC_COMP(dec)[1].dest - 2;
        v = DEC_COMP(dec)[2].dest - 2;
        if (hsub == 0) {
            for (i = 0; i < dec->mcuHeight; i++) {
                JpegDecConvRow444ToYUY2(out, y, u, v, w);
                out += stride;
                y += ystride;
                u += cstride;
                v += cstride;
            }
        } else if (vsub == 0) {
            for (i = 0; i < dec->mcuHeight; i++) {
                JpegDecConvRow422ToYUY2(out, y, u, v, w);
                out += stride;
                y += ystride;
                u += cstride;
                v += cstride;
            }
        } else {
            for (i = 0; i < dec->mcuHeight; i += 2) {
                JpegDecConvRow422ToYUY2(out, y, u, v, w);
                out += stride;
                y += ystride;
                JpegDecConvRow422ToYUY2(out, y, u, v, w);
                out += stride;
                y += ystride;
                u += cstride;
                v += cstride;
            }
        }
    }
    PPCMtmmcr1(0);
    PPCMtmmcr0(0);
    jpeg_dec_profile_records[5].count++;
    jpeg_dec_profile_records[5].t0_end = PPCMfpmc4();
    jpeg_dec_profile_records[5].t1_end = PPCMfpmc3();
    jpeg_dec_profile_records[5].t2_end = PPCMfpmc2();
    jpeg_dec_profile_records[5].t3_end = PPCMfpmc1();
    {
        u32 d = jpeg_dec_profile_records[5].t0_end - jpeg_dec_profile_records[5].t0_start;
        u32 max = jpeg_dec_profile_records[5].t0_max;
        if (d > max) {
            max = d;
        }
        jpeg_dec_profile_records[5].t0_max = max;
    }
    jpeg_dec_profile_records[5].t0_total += jpeg_dec_profile_records[5].t0_end - jpeg_dec_profile_records[5].t0_start;
    jpeg_dec_profile_records[5].t1_total += jpeg_dec_profile_records[5].t1_end - jpeg_dec_profile_records[5].t1_start;
    jpeg_dec_profile_records[5].t2_total += jpeg_dec_profile_records[5].t2_end - jpeg_dec_profile_records[5].t2_start;
    jpeg_dec_profile_records[5].t3_total += jpeg_dec_profile_records[5].t3_end - jpeg_dec_profile_records[5].t3_start;
    PPCMtmmcr0(0x8B);
    PPCMtmmcr1(0x78400000);
    PPCMtmmcr1(0);
    PPCMtmmcr0(0);
    jpeg_dec_profile_records[9].t0_start = PPCMfpmc4();
    jpeg_dec_profile_records[9].t1_start = PPCMfpmc3();
    jpeg_dec_profile_records[9].t2_start = PPCMfpmc2();
    jpeg_dec_profile_records[9].t3_start = PPCMfpmc1();
    PPCMtmmcr0(0x8B);
    PPCMtmmcr1(0x78400000);
    DCStoreRange(dst, width * height * 2);
    PPCMtmmcr1(0);
    PPCMtmmcr0(0);
    jpeg_dec_profile_records[9].count++;
    jpeg_dec_profile_records[9].t0_end = PPCMfpmc4();
    jpeg_dec_profile_records[9].t1_end = PPCMfpmc3();
    jpeg_dec_profile_records[9].t2_end = PPCMfpmc2();
    jpeg_dec_profile_records[9].t3_end = PPCMfpmc1();
    {
        u32 d = jpeg_dec_profile_records[9].t0_end - jpeg_dec_profile_records[9].t0_start;
        u32 max = jpeg_dec_profile_records[9].t0_max;
        if (d > max) {
            max = d;
        }
        jpeg_dec_profile_records[9].t0_max = max;
    }
    jpeg_dec_profile_records[9].t0_total += jpeg_dec_profile_records[9].t0_end - jpeg_dec_profile_records[9].t0_start;
    jpeg_dec_profile_records[9].t1_total += jpeg_dec_profile_records[9].t1_end - jpeg_dec_profile_records[9].t1_start;
    jpeg_dec_profile_records[9].t2_total += jpeg_dec_profile_records[9].t2_end - jpeg_dec_profile_records[9].t2_start;
    jpeg_dec_profile_records[9].t3_total += jpeg_dec_profile_records[9].t3_end - jpeg_dec_profile_records[9].t3_start;
    PPCMtmmcr0(0x8B);
    PPCMtmmcr1(0x78400000);
    gqr_put2(dec->gqr2);
    gqr_put5(dec->gqr5);
    gqr_put6(dec->gqr6);
    gqr_put7(dec->gqr7);
}

void JpegDecDecodeYUVPlanes(JpegCtx *handle, u8 *tileY, u8 *tileU, u8 *tileV) {
    THPDecoder *dec;
    u32 i;
    u32 csize;
    u32 ysize;

    dec = handle->dec;
    dec->ptr = dec->scan;
    dec->bitPos = 0x21;
    dec->outputY = 0;
    dec->linesDone = 0;
    dec->mcuRow = 0;
    dec->cleared_byte = 0;
    dec->cleared_half_a = 0;
    dec->cleared_half_b = 0;
    dec->linesDone = 0;
    DEC_COMP(dec)[0].dest = tileY;
    if (dec->numComp >= 2) {
        DEC_COMP(dec)[1].dest = tileU;
    }
    if (dec->numComp >= 3) {
        DEC_COMP(dec)[2].dest = tileV;
    }
    dec->gqr2 = gqr_get2();
    gqr_set2_decode();
    dec->gqr5 = gqr_get5();
    gqr_set5_decode();
    dec->gqr6 = gqr_get6();
    gqr_set6_decode();
    dec->gqr7 = gqr_get7();
    gqr_set7_decode();
    while (dec->linesDone < dec->height) {
        dec->outputY = 0;
        JpegDecDecodeMcuRowTiled(dec);
        dec->linesDone += dec->mcuHeight;
        for (i = 0; i < dec->numComp; i++) {
            DEC_COMP(dec)[i].dest += (DEC_COMP(dec)[i].hs * (dec->mcux * DEC_COMP(dec)[i].vs)) << 6;
        }
    }
    PPCMtmmcr1(0);
    PPCMtmmcr0(0);
    jpeg_dec_profile_records[2].t0_start = PPCMfpmc4();
    jpeg_dec_profile_records[2].t1_start = PPCMfpmc3();
    jpeg_dec_profile_records[2].t2_start = PPCMfpmc2();
    jpeg_dec_profile_records[2].t3_start = PPCMfpmc1();
    PPCMtmmcr0(0x8B);
    PPCMtmmcr1(0x78400000);
    ysize = DEC_COMP(dec)[0].width * DEC_COMP(dec)[0].height;
    csize = DEC_COMP(dec)[1].width * DEC_COMP(dec)[1].height;
    DCStoreRange(tileY, ysize);
    DCStoreRange(tileU, csize);
    DCStoreRange(tileV, csize);
    PPCMtmmcr1(0);
    PPCMtmmcr0(0);
    jpeg_dec_profile_records[2].count++;
    jpeg_dec_profile_records[2].t0_end = PPCMfpmc4();
    jpeg_dec_profile_records[2].t1_end = PPCMfpmc3();
    jpeg_dec_profile_records[2].t2_end = PPCMfpmc2();
    jpeg_dec_profile_records[2].t3_end = PPCMfpmc1();
    {
        u32 d = jpeg_dec_profile_records[2].t0_end - jpeg_dec_profile_records[2].t0_start;
        u32 max = jpeg_dec_profile_records[2].t0_max;
        if (d > max) {
            max = d;
        }
        jpeg_dec_profile_records[2].t0_max = max;
    }
    jpeg_dec_profile_records[2].t0_total += jpeg_dec_profile_records[2].t0_end - jpeg_dec_profile_records[2].t0_start;
    jpeg_dec_profile_records[2].t1_total += jpeg_dec_profile_records[2].t1_end - jpeg_dec_profile_records[2].t1_start;
    jpeg_dec_profile_records[2].t2_total += jpeg_dec_profile_records[2].t2_end - jpeg_dec_profile_records[2].t2_start;
    jpeg_dec_profile_records[2].t3_total += jpeg_dec_profile_records[2].t3_end - jpeg_dec_profile_records[2].t3_start;
    PPCMtmmcr0(0x8B);
    PPCMtmmcr1(0x78400000);
    gqr_put2(dec->gqr2);
    gqr_put5(dec->gqr5);
    gqr_put6(dec->gqr6);
    gqr_put7(dec->gqr7);
}

void JpegDecDecodeRGBA8(JpegCtx *handle, u8 *dst, u8 alpha) {
    THPDecoder *dec;
    u8 *out;
    u8 *y;
    u8 *u;
    u8 *v;
    u8 *yy;
    u8 *uu;
    u8 *vv;
    u32 row;
    u32 tile;
    u32 k;
    u32 tiles;
    u32 ystride;
    u32 cstride;
    u32 ystride3;
    u32 cstride3;
    u8 hsub;
    u8 vsub;

    out = dst;
    dec = handle->dec;
    dec->ptr = dec->scan;
    dec->bitPos = 0x21;
    dec->outputY = 0;
    dec->linesDone = 0;
    dec->mcuRow = 0;
    dec->cleared_byte = 0;
    dec->cleared_half_a = 0;
    dec->cleared_half_b = 0;
    hsub = dec->maxH - DEC_COMP(dec)[0].nextHSamp;
    vsub = dec->maxV - DEC_COMP(dec)[0].nextVSamp;
    ystride = DEC_COMP(dec)[0].width;
    cstride = DEC_COMP(dec)[1].width;
    for (k = 0; k < dec->numComp; k++) {
        DEC_COMP(dec)[k].dest = DEC_COMP(dec)[k].base;
    }
    dec->linesDone = 0;
    PPCMtmmcr1(0);
    PPCMtmmcr0(0);
    jpeg_dec_profile_records[5].t0_start = PPCMfpmc4();
    jpeg_dec_profile_records[5].t1_start = PPCMfpmc3();
    jpeg_dec_profile_records[5].t2_start = PPCMfpmc2();
    jpeg_dec_profile_records[5].t3_start = PPCMfpmc1();
    PPCMtmmcr0(0x8B);
    PPCMtmmcr1(0x78400000);
    dec->gqr2 = gqr_get2();
    gqr_set2_decode();
    dec->gqr5 = gqr_get5();
    gqr_set5_decode();
    dec->gqr6 = gqr_get6();
    gqr_set6_decode();
    dec->gqr7 = gqr_get7();
    gqr_set7_decode();
    ystride3 = ystride * 3;
    cstride3 = cstride * 3;
    tiles = ystride >> 2;
    while (dec->linesDone < dec->height) {
        dec->outputY = 0;
        JpegDecDecodeMcuRowLinear(dec);
        dec->linesDone += dec->mcuHeight;
        y = DEC_COMP(dec)[0].dest;
        u = DEC_COMP(dec)[1].dest;
        v = DEC_COMP(dec)[2].dest;
        if (hsub == 0) {
            for (row = 0; row < (dec->mcuHeight >> 2); row++) {
                for (tile = 0; tile < tiles; tile++) {
                    yy = y;
                    uu = u;
                    vv = v;
                    for (k = 0; k < 4; k++) {
                        JpegDecConvTileRow444ToRGBA8(out, yy, uu, vv, &alpha);
                        yy += ystride;
                        uu += cstride;
                        vv += cstride;
                        out += 8;
                    }
                    out += 0x20;
                    y += 4;
                    u += 4;
                    v += 4;
                }
                y += ystride3;
                u += cstride3;
                v += cstride3;
            }
        } else if (vsub == 0) {
            for (row = 0; row < (dec->mcuHeight >> 2); row++) {
                for (tile = 0; tile < tiles; tile++) {
                    yy = y;
                    uu = u;
                    vv = v;
                    for (k = 0; k < 4; k++) {
                        JpegDecConvTileRow422ToRGBA8(out, yy, uu, vv, &alpha);
                        yy += ystride;
                        uu += cstride;
                        vv += cstride;
                        out += 8;
                    }
                    out += 0x20;
                    y += 4;
                    u += 2;
                    v += 2;
                }
                y += ystride3;
                u += cstride3;
                v += cstride3;
            }
        } else {
            for (row = 0; row < (dec->mcuHeight >> 2); row++) {
                for (tile = 0; tile < tiles; tile++) {
                    yy = y;
                    uu = u;
                    vv = v;
                    for (k = 0; k < 2; k++) {
                        JpegDecConvTileRow422ToRGBA8(out, yy, uu, vv, &alpha);
                        yy += ystride;
                        out += 8;
                        JpegDecConvTileRow422ToRGBA8(out, yy, uu, vv, &alpha);
                        yy += ystride;
                        uu += cstride;
                        vv += cstride;
                        out += 8;
                    }
                    out += 0x20;
                    y += 4;
                    u += 2;
                    v += 2;
                }
                y += ystride3;
                u += cstride;
                v += cstride;
            }
        }
    }
    PPCMtmmcr1(0);
    PPCMtmmcr0(0);
    jpeg_dec_profile_records[5].count++;
    jpeg_dec_profile_records[5].t0_end = PPCMfpmc4();
    jpeg_dec_profile_records[5].t1_end = PPCMfpmc3();
    jpeg_dec_profile_records[5].t2_end = PPCMfpmc2();
    jpeg_dec_profile_records[5].t3_end = PPCMfpmc1();
    {
        u32 d = jpeg_dec_profile_records[5].t0_end - jpeg_dec_profile_records[5].t0_start;
        u32 max = jpeg_dec_profile_records[5].t0_max;
        if (d > max) {
            max = d;
        }
        jpeg_dec_profile_records[5].t0_max = max;
    }
    jpeg_dec_profile_records[5].t0_total += jpeg_dec_profile_records[5].t0_end - jpeg_dec_profile_records[5].t0_start;
    jpeg_dec_profile_records[5].t1_total += jpeg_dec_profile_records[5].t1_end - jpeg_dec_profile_records[5].t1_start;
    jpeg_dec_profile_records[5].t2_total += jpeg_dec_profile_records[5].t2_end - jpeg_dec_profile_records[5].t2_start;
    jpeg_dec_profile_records[5].t3_total += jpeg_dec_profile_records[5].t3_end - jpeg_dec_profile_records[5].t3_start;
    PPCMtmmcr0(0x8B);
    PPCMtmmcr1(0x78400000);
    PPCMtmmcr1(0);
    PPCMtmmcr0(0);
    jpeg_dec_profile_records[2].t0_start = PPCMfpmc4();
    jpeg_dec_profile_records[2].t1_start = PPCMfpmc3();
    jpeg_dec_profile_records[2].t2_start = PPCMfpmc2();
    jpeg_dec_profile_records[2].t3_start = PPCMfpmc1();
    PPCMtmmcr0(0x8B);
    PPCMtmmcr1(0x78400000);
    DCStoreRange(dst, GXGetTexBufferSize(dec->width, dec->height, 6, 0, 0));
    PPCMtmmcr1(0);
    PPCMtmmcr0(0);
    jpeg_dec_profile_records[2].count++;
    jpeg_dec_profile_records[2].t0_end = PPCMfpmc4();
    jpeg_dec_profile_records[2].t1_end = PPCMfpmc3();
    jpeg_dec_profile_records[2].t2_end = PPCMfpmc2();
    jpeg_dec_profile_records[2].t3_end = PPCMfpmc1();
    {
        u32 d = jpeg_dec_profile_records[2].t0_end - jpeg_dec_profile_records[2].t0_start;
        u32 max = jpeg_dec_profile_records[2].t0_max;
        if (d > max) {
            max = d;
        }
        jpeg_dec_profile_records[2].t0_max = max;
    }
    jpeg_dec_profile_records[2].t0_total += jpeg_dec_profile_records[2].t0_end - jpeg_dec_profile_records[2].t0_start;
    jpeg_dec_profile_records[2].t1_total += jpeg_dec_profile_records[2].t1_end - jpeg_dec_profile_records[2].t1_start;
    jpeg_dec_profile_records[2].t2_total += jpeg_dec_profile_records[2].t2_end - jpeg_dec_profile_records[2].t2_start;
    jpeg_dec_profile_records[2].t3_total += jpeg_dec_profile_records[2].t3_end - jpeg_dec_profile_records[2].t3_start;
    PPCMtmmcr0(0x8B);
    PPCMtmmcr1(0x78400000);
    gqr_put2(dec->gqr2);
    gqr_put5(dec->gqr5);
    gqr_put6(dec->gqr6);
    gqr_put7(dec->gqr7);
}

ProfRec jpeg_dec_profile_records[10];
