#ifndef FONT_H
#define FONT_H

#include "types.h"
#include "dolphin/gx/GXStruct.h"
#include "font_callback.h"

typedef struct FontDrawPacket FontDrawPacket;
typedef struct FontVertex {
    f32 x, y, z;
} FontVertex;

struct FontDrawPacket {
    u32 image;
    f32 x, y, z;
    f32 scale_x, scale_y;
    f32 u0, v0, u1, v1;
    s16 rotation_z, rotation_y;
    f32 alpha;
    u32 flags;
    f32 wide_anchor_x;
    GXColor color;
    GXColor color_add;
    u32 format;
    u16 width, height;
    void* pixels;
    FontDrawPacket* mask;
    FontVertexCallback vertex_callback;
    f32 vertex_callback_param;
};

/* The default packet (sprite.c .rodata): callers copy it, then set the fields they draw with. */
extern const FontDrawPacket sprite_default_packet;

void font_reset(void);
void font_set_buffered(u8 value);
void font_set_type(s16 index);
void font_set_rotation(int value);
void font_set_z(f32 value);
void font_set_scale(f32 scale_x, f32 scale_y);
void font_set_space_scale(f32 value);
void font_set_alpha(f32 value);
void font_enable_flags(u32 value);
void font_set_align(int value);
void font_set_shadow(u16 value1, u16 value2, f32 value3);
void font_enable_shadow(void);
void font_disable_shadow(void);
void font_enable_uppercase(void);
void font_disable_uppercase(void);
void font_set_style(u8 value);
void font_set_spacing(f32 spacing, f32 line_spacing);
void font_set_pos_in_cells(f32 value1, f32 value2);
void font_set_pos(f32 x, f32 y);
void font_set_pos_and_home_x(f32 x, f32 y, f32 home_x);
void font_set_viewport_relative(u8 value);
void font_set_vertex_callback(FontVertexCallback callback);
void font_set_vertex_callback_param(f32 value);
void font_set_skip_draw_setup(u8 value);
void font_set_clip_enabled(u8 value);
void font_set_clip_rect(s16 x, s16 y, s16 width, s16 height);
void font_print(const char* text);
void font_printf(const char* format, ...);
void font_set_furigana_offset_y(f32 value);
u32 font_set_furigana_markup(u32 value);
u32 font_set_furigana_visible(u32 value);
void font_print_furigana_markup(const char* text);
void font_printf_furigana_markup(const char* format, ...);
f32 font_get_width(const char* text);
f32 font_get_max_width(const char* text);
f32 font_get_height(const char* text);
s32 font_get_line_count(const char* text);
s32 font_get_char_count(const char* text);
int SprToBuf(FontDrawPacket* packet);
void sprite_draw_quad(FontDrawPacket* packet, f32 width, f32 height);
void sprite_set_image_rect(FontDrawPacket* packet, u32 image, s16 x, s16 y, s16 width, s16 height);
void sprite_set_rect(FontDrawPacket* packet, s16 x, s16 y, s16 width, s16 height,
               s16 texture_width, s16 texture_height);
void sprite_outline_callback(const FontDrawPacket* packet, FontVertex* vertex);

#endif
