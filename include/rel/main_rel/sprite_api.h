#ifndef REL_MAIN_REL_SPRITE_API_H
#define REL_MAIN_REL_SPRITE_API_H

#include "dolphin/gx/GXStruct.h"
#include "game/main_rel/sprite_object.h"
#include "types.h"

struct FontDrawPacket;
struct FontVertex;

void sprite_init_objects(void);
void sprite_update_objects(void);
void sprite_draw_objects(void);
void sprite_exit_objects(void);
void sprite_setup_gx(void);
void sprite_begin_draw(void);
void sprite_set_projection(s32 perspective);
void sprite_end_draw(void);
void SprBufUnChg(void);
void sprite_clear_buffer(void);
void sprite_draw_buffer(void);
void sprite_draw_nine_slice_tiled(FontDrawPacket *sprite_packet, s32 border_width, s32 border_height, s32 width, s32 height);
void sprite_set_cell_grid(s16 origin_x, s16 origin_y, s16 width, s16 height, s16 columns, s16 rows);
f32 sprite_to_viewport_x(f32 x);
f32 sprite_to_viewport_y(f32 y);
f32 sprite_to_viewport_width(f32 w);
f32 sprite_to_viewport_height(f32 h);
void sprite_set_wide_anchor(u32 value);
void sprite_clear_wide_anchor(void);
void sprite_save_wide_anchor(void);
void sprite_restore_wide_anchor(void);
f32 sprite_get_wide_x(s32 value);
f32 sprite_get_wide_width(s32 value);
void sprite_gradient_callback(const struct FontDrawPacket *packet, struct FontVertex *vertices);
void sprite_draw_frame(GXColor *color, f32 x, f32 y, f32 width, f32 height, f32 z);
void sprite_draw_window(GXColor *color, f32 x, f32 y, f32 width, f32 height, f32 z);
void sprite_draw_text_in_frame(GXColor *color, f32 x, f32 y, f32 z, f32 margin, f32 scale, const char *text);
void sprite_draw_text_in_window(GXColor *color, f32 x, f32 y, f32 z, f32 padding, f32 scale, const char *name);
void sprite_draw_rank_icon(void *packet, u8 idx);
char *ordinal_get_suffix_for_language(s32 number, s32 column);
char *ordinal_get_suffix(u32 number);
void sprite_set_offset(s32 x, s32 y);
void sprite_set_alpha_scale(f32 value);
Sprite *sprite_alloc_object(void);
void sprite_draw_rect_outline(GXColor color, f32 x, f32 y, f32 z, f32 width, f32 height, f32 thickness);

void sprite_add_mask(const FontDrawPacket *src);
void sprite_use_mask(FontDrawPacket *packet);
void sprite_calc_pulse_colors(u32 period, f32 x, u8 val, GXColor *a, GXColor *b);
s32 sprite_add_pixels(const FontDrawPacket *obj, u32 format, u16 width, u16 height, void *pixels);
void sprite_set_cell(FontDrawPacket *packet, u32 image, s16 x, s16 y);
void sprite_object_to_viewport(Sprite *obj);
void sprite_draw_in_viewport(FontDrawPacket *src);
void sprite_draw_nine_slice(FontDrawPacket *packet, f32 width, f32 height, f32 a, f32 b);
void sprite_draw_nine_slice_margins(
    FontDrawPacket *packet, f32 width, f32 height, f32 margin_left, f32 margin_right, f32 margin_top, f32 margin_bottom);
void sprite_two_color_callback(const FontDrawPacket *packet, FontVertex *vertices);
s32 sprite_draw_now(FontDrawPacket *packet);
void sprite_draw_tiled(FontDrawPacket *obj, f32 dx, f32 dy);
void sprite_load_mask_stage(FontDrawPacket *mask, u32 tev_stage, u32 tex_coord, u32 tex_map, u32 tex_mtx);
void sprite_additive_callback(const FontDrawPacket *packet, FontVertex *vertices);
void sprite_skew_callback(const FontDrawPacket *packet, FontVertex *vertex);
void sprite_load_pixels_callback(const FontDrawPacket *packet, FontVertex *vertices);

Sprite *sprite_reset_objects(void);

s32 sprite_draw_pixels_now(const FontDrawPacket *src, u32 format, u16 width, u16 height, void *pixels);
void SprBufChg(FontDrawPacket *packets, u32 capacity);

#endif
