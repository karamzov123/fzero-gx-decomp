#ifndef GAME_MAIN_REL_FONT_TYPES_H
#define GAME_MAIN_REL_FONT_TYPES_H

#include "types.h"

/* font_print */
typedef struct FontBounds {
    s32 enabled;
    f32 left;
    f32 right;
    f32 top;
    f32 bottom;
} FontBounds;

/* font_test_draw */
typedef struct FontViewer {
    s8 font;
    s8 prev_font;
    s8 proportional;
    s8 style;
    s8 page;
    u8 pad_5[3];
    s32 cursor;
} FontViewer;

#endif
