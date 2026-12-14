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
    u8 reserved_18[4];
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

void fn_12_3CB74(const CFTYcc420Planar *src, CFTArgb8888Output *dst, void *table);
void fn_12_3D144(const CFTYcc420Planar *src, CFTArgb8888Output *dst);

#endif
