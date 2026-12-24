#ifndef THP_DECODER_H
#define THP_DECODER_H

#include "types.h"

typedef struct ThpComp {
    u8 id;          /* 0x00 */
    u8 h;           /* 0x01 */
    u8 v;           /* 0x02 */
    u8 tq;          /* 0x03 */
    u8 dc;          /* 0x04 */
    u8 ac;          /* 0x05 */
    u16 pred;       /* 0x06 */
    s32 width;         /* 0x08 */
    s32 height;         /* 0x0C */
    u8 *base;        /* 0x10 */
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
    s32 maxcode[18];/* 0x14..0x5B by code length; [17] ends every search */
    s32 valptr[17]; /* 0x5C..0x9F by code length */
    u8 pad_A0[4];   /* 0xA0..0xA3 */
    u32 size_len;   /* 0xA4..0xA7 */
} ThpHuffTab;       /* size 0xA8 */

typedef struct THPDecoder {
    f32 quant[4][64];      /* 0x000 */
    u8 *ptr;               /* 0x400 */
    u8 *scan;              /* 0x404 */
    u16 width;             /* 0x408 */
    u16 height;            /* 0x40A */
    u16 cleared_half_a;           /* 0x40C */
    u16 cleared_half_b;           /* 0x40E */
    u32 bitBuffer;         /* 0x410 */
    s32 bitPos;            /* 0x414 */
    u8 validHuffmanTabs;   /* 0x418 */
    u8 validQuantTabs;     /* 0x419 */
    u8 maxH;               /* 0x41A */
    u8 maxV;               /* 0x41B */
    u8 numComp;            /* 0x41C */
    u8 cleared_byte;            /* 0x41D */
    u8 restartEnabled;            /* 0x41E */
    u8 format;             /* 0x41F */
    ThpHuffTab huff[4];    /* 0x420 */
    ThpComp comps[3];      /* 0x6C0 */
    u8 *blocks[16];        /* 0x750 */
    u8 mcu[0x10];          /* 0x790 */
    u16 mcux;              /* 0x7A0 */
    u16 nblocks;           /* 0x7A2 */
    u16 mcuy;              /* 0x7A4 */
    u16 mcuRow;           /* 0x7A6 */
    u16 mcuHeight;           /* 0x7A8 */
    u16 outputY;           /* 0x7AA */
    u16 linesDone;           /* 0x7AC */
    u16 restart;           /* 0x7AE */
    u16 restartLeft;       /* 0x7B0 */
    u8 pad_7B2[0x2];       /* 0x7B2 */
    u8 *heap;              /* 0x7B4 */
    u32 gqr2;              /* 0x7B8 */
    u32 gqr5;              /* 0x7BC */
    u32 gqr6;              /* 0x7C0 */
    u32 gqr7;              /* 0x7C4 */
} THPDecoder;

typedef struct JpegCtx {
    u8 *data;
    THPDecoder *dec;
} JpegCtx;

u32 JpegDecReadBit(THPDecoder *decoder);

#endif
