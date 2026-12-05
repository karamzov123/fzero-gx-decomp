#ifndef DOLPHIN_GX_GXSTRUCT_H
#define DOLPHIN_GX_GXSTRUCT_H
/* Public GX structure types (Dolphin SDK GXStruct.h). */
#include "types.h"

typedef struct _GXColor {
    u8 r, g, b, a;
} GXColor;

typedef struct _GXColorS10 {
    s16 r, g, b, a;
} GXColorS10;

#endif
