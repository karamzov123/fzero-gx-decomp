#ifndef REL_MAIN_REL_FONT_API_H
#define REL_MAIN_REL_FONT_API_H

#include "types.h"
#include "font.h"
#include "font_color.h"

/* rel/main_rel/font.c */
void font_init(void);
void TEXSprPut_Sub(const FontDrawPacket *sprite);
void font_set_add_color(FontColor value);
void font_make_pad_format(char *out, const char *format, const char *text, const char *prefix);
void font_load_file_to_aram(void);
void font_get_glyph_size(f32 *x, f32 *y);
void font_print_fit_width(f32 limit, const char *text);
void font_printf_fit_width(f32 limit, const char *format, ...);
void font_begin_text_bounds(void);
void font_draw_frame(FontColor color, f32 value);
void font_draw_frame_at_z(FontColor color, f32 z, f32 padding);
void font_draw_window(FontColor color, f32 value);
void font_draw_window_at_z(FontColor fill_color, f32 z, f32 padding);
void font_begin_highlight_bounds(void);
void font_draw_highlight(FontColor color, f32 z, f32 ofs);
u8 *font_wrap_text(s32 wordWrap, s32 hyphenate, s32 kinsoku, s32 width, u8 *out, const char *fmt, ...);
void font_save_state(void);
void font_restore_state(void);
u32 font_set_anchor(u32 value);
void decode_octal_escapes(const u8 *src, u8 *dst);

void font_apply_style(const FontDrawPacket *params, f32 out[4][3]);

#endif
