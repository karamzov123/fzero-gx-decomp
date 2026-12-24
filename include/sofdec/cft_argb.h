#ifndef SOFDEC_CFT_ARGB_H
#define SOFDEC_CFT_ARGB_H

#include "types.h"

typedef struct CFTYcc420Planar {
    const u8 *y;
    const u8 *cb;
    const u8 *cr;
    s32 y_stride;
    s32 cb_stride;
    s32 cr_stride;
    s32 reserved_18;
} CFTYcc420Planar;

typedef struct SFXPlaneBuffer {
    void *pixels;
    s32 width;
    s32 height;
    s32 pitch;
} SFXPlaneBuffer;

typedef struct CFTArgb8888Output {
    SFXPlaneBuffer plane;
    u8 reserved_10[8];
} CFTArgb8888Output;

/* The converter indexes three consecutive sets of 256 entries by Y,
 * Cb and Cr. Only the Y entry supplies alpha. */
enum { CFT_ALPHA, CFT_RED, CFT_GREEN, CFT_BLUE, CFT_CHANNELS };
typedef f32 CFTArgbEntry[CFT_CHANNELS];
typedef union CFTArgbTable {
    CFTArgbEntry entries[768];
    struct {
        f32 y[256 * CFT_CHANNELS];
        f32 cb[256 * CFT_CHANNELS];
        f32 cr[256 * CFT_CHANNELS];
    } planes;
} CFTArgbTable;

void CFT_InitSplitLumaArgbTable(CFTArgbTable *table);
void CFT_InitAlphaRampArgbTable(s32 reverse, s32 low, s32 high, CFTArgbTable *table);
void CFT_Ycc420plnToArgb8888Tbl(const CFTYcc420Planar *src, CFTArgb8888Output *dst, const CFTArgbTable *table);
void CFT_Ycc420plnToArgb8888(const CFTYcc420Planar *src, CFTArgb8888Output *dst);

#endif
