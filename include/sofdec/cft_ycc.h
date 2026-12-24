#ifndef SOFDEC_CFT_YCC_H
#define SOFDEC_CFT_YCC_H

#include "types.h"
#include "sofdec/cft_argb.h"

/* CRI CFT/GC: the frame converters of cftfx.c and cftyp422_ppc.c. */

/* The planes of a YCbCr 4:2:0 frame buffer. */
typedef struct MwsYccPlane {
    void *y;
    void *cb;
    void *cr;
    int y_pitch;
    int cb_pitch;
    int cr_pitch;
} MwsYccPlane;

typedef struct CFTYcc422Output {
    u8 *pixels;
    u32 width;
    u32 height;
    u32 buffer_width;
    u32 line_step;
    s32 reserved_14;
    u32 buffer_height;
} CFTYcc422Output;

/* A depth picture: 1, 2 or 3 for 16, 24 or 32 bits. */
typedef struct CFTZOutput {
    u32 z_format;
    u8 *pixels;
    s32 pitch;
    s32 height;
    s32 image_width;
    s32 image_height;
} CFTZOutput;

typedef struct CFTTiledFrame {
    void *pixels;
    s32 width;
    s32 height;
    s32 block_size;
    s32 reserved_10[2];
} CFTTiledFrame;

void mwPlyCalcYccPlaneFromBuf(void *buffer, int width, int height, MwsYccPlane *plane);  /* mwPlyCalcYccPlane */
void CFTFX_Ycc420plnToAcbycr8888(const void *source, void *destination, s32 width, s32 height);
void CFTFX_YToArgb8888Alpha(CFTYcc420Planar *source, CFTArgb8888Output *destination);
u32 CFTFX_YToArgb8888AlphaTbl(CFTYcc420Planar *source, CFTArgb8888Output *destination, u8 *table);
void CFTFX_Ycc420plnToZ32(CFTYcc420Planar *source, CFTZOutput *destination, u32 *table);
void CFT_MakeYcc422ColAdjTbl(void *table);
void CFT_MakeArgb8888ColAdjTbl(void *buffer);
/* Empty in this build: the macroblock converters and the 16-bit depth converters. */
void CFTFX_NoopA();
void CFTFX_NoopB();
void CFTFX_NoopC();
void CFTFX_NoopD();
void CFTFX_NoopE();
void CFTFX_NoopF();

void CFT_Ycc420plnToY84C44(CFTYcc420Planar *source, u8 *luma, u32 *chroma, s32 width, s32 height);
void CFT_Ycc420plnToYcc422Tbl(CFTYcc420Planar *source, CFTYcc422Output *destination, u32 *table);
void CFT_Ycc420plnToYcc422(CFTYcc420Planar *source, CFTYcc422Output *destination);

#endif
