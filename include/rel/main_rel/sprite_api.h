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
void sprite_draw_nine_slice_tiled(void *sprite_packet, s32 border_width, s32 border_height, s32 width, s32 height);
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
void sprite_draw_frame(GXColor *color, f32 a, f32 b, f32 c, f32 d, f32 e);
void sprite_draw_window(GXColor *color, f32 x, f32 y, f32 width, f32 height, f32 z);
void sprite_draw_text_in_frame(GXColor *color, f32 x, f32 y, f32 z, f32 s, f32 t, const char *text);
void sprite_draw_text_in_window(GXColor *color, f32 x, f32 y, f32 z, f32 padding, f32 scale, const char *name);
void sprite_draw_rank_icon(void *packet, u8 idx);
char *ordinal_get_suffix_for_language(s32 number, s32 column);
char *ordinal_get_suffix(u32 number);
void sprite_set_offset(s32 x, s32 y);
void sprite_set_alpha_scale(f32 value);
Sprite *sprite_alloc_object(void);
void sprite_draw_rect_outline(GXColor color, f32 x, f32 y, f32 z, f32 width, f32 height, f32 thickness);

#endif
