#ifndef DOL_THP_H
#define DOL_THP_H

#include "types.h"
#include "thp_decoder.h"

typedef THPDecoder ThpDec;
typedef struct JpegInfo {
    u16 width;
    u16 height;
    u32 format;
} JpegInfo;

/* dol/thp/THPDec.c */
u8 JpegDecDecodeMcuRowLinear(THPDecoder *dec);
u8 JpegDecDecodeMcuRowTiled(THPDecoder *dec);
void JpegDecConvRow422ToYUY2(void *d, void *a, void *b, void *c, u32 n);
void JpegDecConvRow444ToYUY2(void *d, void *a, void *b, void *c, u32 n);
void JpegDecConvTileRow422ToRGBA8(u8 *out, u8 *y, u8 *u, u8 *v, u8 *alpha);
void JpegDecConvTileRow444ToRGBA8(u8 *out, u8 *y, u8 *u, u8 *v, u8 *alpha);
/* dol/thp/THPDec_draw.c */
void JpegDecDecodeYUY2(JpegCtx *handle, u8 *dst, u32 width, u32 height);
void JpegDecDecodeYUVPlanes(JpegCtx *handle, u8 *tileY, u8 *tileU, u8 *tileV);
void JpegDecDecodeRGBA8(JpegCtx *handle, u8 *dst, u8 alpha);

/* dol/thp/THPDec.c */
u8 JpegDecReadHuffTables(ThpDec *info);
u8 JpegDecReadFrameHeader(ThpDec *d);
u8 JpegDecReadQuantTables(ThpDec *decoder);

/* dol/thp/THPDec_draw.c */
int JpegDecReadInfo(u8 *data, JpegInfo *info);
int JpegDecReadHeader(JpegCtx *ctx, u8 *status, THPDecoder *work, u8 *data, JpegInfo *info);

#endif
