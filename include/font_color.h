#ifndef FONT_COLOR_H
#define FONT_COLOR_H

#include "types.h"
#include "dolphin/gx/GXStruct.h"

/* One RGBA record: the same object as the GX colour. */
typedef GXColor FontColor;

void fn_1_49514(const FontColor *color);

#endif
