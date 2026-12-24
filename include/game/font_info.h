#ifndef GAME_FONT_INFO_H
#define GAME_FONT_INFO_H

#include "types.h"

/* font table entry */
typedef struct FontInfo {
    s32 image;
    u8 width;
    u8 height;
    s32 first;
    s32 last;
    s8 columns;
    s8 rows;
    f32 cell_w;
    f32 cell_h;
    f32 texel_w;
    f32 texel_h;
    char *name;
    u16 tex_size;
    u16 *chars;
    s16 *char_slots;
    f32 scale;
} FontInfo;

extern FontInfo font_table[44];

#endif
