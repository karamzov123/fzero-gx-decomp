#include "dolphin/os_address.h"
#include "types.h"
#include "msl/string.h"
#include "gqr.h"
#include "thp_decoder.h"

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
#ifdef __MWERKS__
extern u8 JpegDecReadScanHeader(THPDecoder *);
#else
extern s32 JpegDecReadScanHeader(THPDecoder *);
#endif
extern void JpegDecDecodeMcuRowLinear(THPDecoder *dec);
extern void JpegDecDecodeMcuRowTiled(THPDecoder *dec);
extern void JpegDecConvRow444ToYUY2(u8 *out, u8 *y, u8 *u, u8 *v, u32 width);
extern void JpegDecConvRow422ToYUY2(u8 *out, u8 *y, u8 *u, u8 *v, u32 width);
extern void JpegDecConvTileRow444ToRGBA8(u8 *out, u8 *y, u8 *u, u8 *v, u8 *alpha);
extern void JpegDecConvTileRow422ToRGBA8(u8 *out, u8 *y, u8 *u, u8 *v, u8 *alpha);
extern u32 GXGetTexBufferSize(u16 width, u16 height, u32 format, u8 mipmap, u8 max_lod);

int JpegDecReadInfo(u8 *data, JpegInfo *info) {
    u8 hsamp[4];
    u8 vsamp[4];
    u8 compId[4];
    u8 quantTab[4]; /* not read, like compId; their 8 bytes are in the frame of retail */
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
                compId[i] = *data++;
                c = *data++;
                quantTab[i] = *data++;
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
    dec->heap += OSRoundUp32B(sizeof(THPDecoder));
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
    buf = (u8 *)OSRoundUp32B(dec->heap);
    dec->heap = buf + 0x800;
    for (i = 0; i < 16; i++) {
        dec->blocks[i] = buf + i * 0x80;
    }
}

static inline void JpegDecSkipApp(THPDecoder *dec) {
    u32 i;
    u16 length;

    length = (dec->ptr[0] << 8) | dec->ptr[1];
    for (i = 0; i < length; i++) {
        dec->ptr++;
    }
}

int JpegDecReadHeader(JpegCtx *ctx, u8 *status, THPDecoder *work, u8 *data, JpegInfoWH *info) {
    u8 found;
    u8 marker;
    u8 r;

    u32 bad;
    u32 seglen;
    u32 k;
    THPDecoder *dec = work;
    u16 length; /* never read: retail's frame has its slot */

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
    if (!(bad != 0 || info->width > 0x400 || info->height > 0x400)) {
        ctx->data = data;
        ctx->dec = dec;
        if (dec != NULL) {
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
                    JpegDecSkipApp(dec);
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

        }
        *status = 2;
        goto fail; /* Keep the verified branch to fail. */
    bad_marker:
        *status = 1;
        goto fail; /* Keep the verified branch to fail. */
    failed:
        *status = r;
        goto fail; /* Keep the verified branch to fail. */
    }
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
    hraw = dec->maxH - dec->comps[1].h;
    vraw = dec->maxV - dec->comps[1].v;
    ystride = dec->comps[0].width;
    cstride = dec->comps[1].width;
    {
        u32 j;
        for (j = 0; j < dec->numComp; j++) {
            dec->comps[j].dest = dec->comps[j].base;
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
        y = dec->comps[0].dest - 2;
        u = dec->comps[1].dest - 2;
        v = dec->comps[2].dest - 2;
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
    dec->comps[0].dest = tileY;
    if (dec->numComp >= 2) {
        dec->comps[1].dest = tileU;
    }
    if (dec->numComp >= 3) {
        dec->comps[2].dest = tileV;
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
            dec->comps[i].dest += (dec->comps[i].hs * (dec->mcux * dec->comps[i].vs)) << 6;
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
    ysize = dec->comps[0].width * dec->comps[0].height;
    csize = dec->comps[1].width * dec->comps[1].height;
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
    hsub = dec->maxH - dec->comps[1].h;
    vsub = dec->maxV - dec->comps[1].v;
    ystride = dec->comps[0].width;
    cstride = dec->comps[1].width;
    for (k = 0; k < dec->numComp; k++) {
        dec->comps[k].dest = dec->comps[k].base;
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
        y = dec->comps[0].dest;
        u = dec->comps[1].dest;
        v = dec->comps[2].dest;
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
