#ifndef GAME_MAIN_REL_FONT_TYPES_H
#define GAME_MAIN_REL_FONT_TYPES_H

#include "types.h"
#include "font_color.h"
#include "font_callback.h"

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

/* The text drawing state (font_state); font_saved_state holds a copy. */
typedef struct FontState {
    f32 home_x;
    f32 x;
    f32 y;
    s16 font;
    s16 rotation;
    FontColor color;
    FontColor color_add;
    f32 z;
    f32 scale_x;
    f32 scale_y;
    f32 space_scale;
    f32 alpha;
    u32 flags;
    s16 width;
    s16 shadow_x;
    s16 shadow_y;
    u8 align;
    s8 style;
    f32 shadow_alpha;
    f32 spacing;
    f32 line_spacing;
    u8 buffered;
    u8 viewport_relative;
    u8 skip_draw_setup;
    u8 clip_enabled;
    s16 clip_x;
    s16 clip_y;
    s16 clip_width;
    s16 clip_height;
    f32 vertex_callback_param;
    FontVertexCallback vertex_callback;
    u32 anchor;
} FontState;

#endif
