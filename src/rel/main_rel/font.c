/* Text: fonts, layout, furigana and windows. */
#include "game/pad.h"
#include "dolphin/gx/GXEnum.h"
#include "game/sprite_flags.h"
#include "game/image_id.h"
#include "rel/main_rel/sprite_api.h"
#include "rel/main_rel/screen.h"
#include "dolphin/gx/GXInternal.h"
#include "dol/mathutil_angle.h"
#include "dol/av.h"
#include "dolphin/ar.h"
#include "minmax.h"
#include "dolphin/os_address.h"
#include "dol/avfile.h"
#include "types.h"
#include "rel/main_rel/bitmap_api.h"
#include "dolphin/gx/GXFunc.h"
#include "dolphin/os/OSArena.h"
#include "dol/gxutil.h"
#include "dolphin/os/OSCache.h"
#include "dol/mathutil.h"
#include "dol/mem_util.h"
#include "msl/string.h"
#include "msl/stdio.h"
#include "dolphin/os/OSError.h"
#include "rel/main_rel/heap.h"
#include "ppc_intrinsics.h"
#include "dolphin/types.h"
#include "rel/main_rel/globals.h"
#include "runtime/va_list.h"
#include "font.h"
#include "game/vec3.h"
#include "mathutil.h"

#include "font_color.h"
#include "version.h"
#include "rel/main_rel/driver_api.h"

/* Debug switches, named after the table in alloc.c. The release build tests none of them. */
#define DIP_DISP (1 << 1)
#define DIP_SWITCH(dip) 0

#if VERSION == VERSION_PAL
#define FONT_SLOT_COUNT 394
#define FONT_TABLE_COUNT 394
#else
#define FONT_SLOT_COUNT 0x56B
#define FONT_TABLE_COUNT 0x56C
#endif

/* GFZJ01 differs from GFZE01 in a few constants of font.c: assert line numbers, font ids and two kerning entries. */
#if VERSION == VERSION_JPN
#define FONT_J(usa, jpn) (jpn)
#else
#define FONT_J(usa, jpn) (usa)
#endif

/* GFZP01 differs in a few kerning entries of font.c's tables. */
#if VERSION == VERSION_PAL
#define FONT_P(other, pal) (pal)
#else
#define FONT_P(other, pal) (other)
#endif

/* font.c's assert line numbers in each release. */
#if VERSION == VERSION_JPN
#define FONT_LINE(usa, jpn, pal) (jpn)
#elif VERSION == VERSION_PAL
#define FONT_LINE(usa, jpn, pal) (pal)
#else
#define FONT_LINE(usa, jpn, pal) (usa)
#endif

#include "game/font_info.h"
#include "dol/printf.h"

/* character spacing table entry (.rodata 1100..2668) */
typedef struct FontKern {
    const char *glyph;
    s8 x;
    s8 width;
} FontKern;

#if VERSION == VERSION_PAL
/* GFZP01 composes accented Latin-1 letters from a base letter plus an accent sprite: one row per accent class. */
typedef struct FontAccent {
    s16 box[4];
    f32 offset_x;
    f32 offset_y;
    f32 capital_offset_y;
    f32 scale_x;
    f32 scale_y;
    u32 flags;
} FontAccent;
#endif

#include "game/main_rel/font_types.h"

void font_grow_text_bounds(const FontDrawPacket *pkt, const FontState *state, const FontInfo *font, f32 advance);
void font_grow_highlight_bounds(const FontDrawPacket *pkt, const FontState *state, const FontInfo *font, f32 advance);
#include "game/mode.h"
#include "game/pad_state.h"
extern u8 __ctype_map[];
#include "msl/stdlib.h"
#include "dolphin/GXVert.h"
void font_init(void);
int font_load_glyph(int glyph_index, s32 idx, FontInfo *font, int from_arena);
void font_free_glyphs(int index);
void TEXSprPut_Sub(const FontDrawPacket *sprite);
void font_apply_style(const FontDrawPacket *params, f32 out[4][3]);
void font_reset(void);
void font_set_buffered(u8 value);
void font_set_type(s16 index);
void font_set_add_color(FontColor value);
void font_set_rotation(int value);
void font_set_z(f32 value);
void font_set_scale(f32 scale_x, f32 scale_y);
void font_set_space_scale(f32 value);
void font_set_alpha(f32 value);
void font_enable_flags(u32 value);
void font_set_align(int value);
void font_set_shadow(u16 offset_x, u16 offset_y, f32 alpha);
void font_enable_shadow(void);
void font_disable_shadow(void);
void font_enable_uppercase(void);
void font_disable_uppercase(void);
void font_set_style(u8 value);
void font_set_spacing(f32 spacing, f32 line_spacing);
void font_set_pos_in_cells(f32 column, f32 row);
void font_set_pos(f32 x, f32 y);
void font_set_pos_and_home_x(f32 x, f32 y, f32 home_x);
void font_set_viewport_relative(u8 value);
void font_set_vertex_callback(FontVertexCallback callback);
void font_set_vertex_callback_param(f32 value);
void font_set_skip_draw_setup(u8 value);
void font_set_clip_enabled(u8 value);
void font_set_clip_rect(s16 x, s16 y, s16 width, s16 height);
u32 font_ascii_to_sjis(u32 code);
s32 font_parse_char_code(const u8 *value);
s32 font_parse_tag(u8 *text, FontState *state);
u32 font_get_char_advance(u32 c, FontState *state, const FontInfo *font);
void font_draw_packet(FontDrawPacket *value);
void font_set_furigana_offset_y(f32 value);
u32 font_set_furigana_markup(u32 value);
u32 font_set_furigana_visible(u32 value);
void font_print_furigana_markup(const char *text);
void font_printf_furigana_markup(const char *format, ...);
f32 font_get_width(const char *text);
f32 font_get_max_width(const char *text);
f32 font_get_height(const char *text);
s32 font_get_line_count(const char *text);
s32 font_get_char_count(const char *text);
/* font_measure() */
enum {
    MEASURE_WIDTH,
    MEASURE_WIDEST_LINE,
    MEASURE_LINES,
    MEASURE_CHARS,
    MEASURE_MOST_CHARS /* of a line */
};
f32 font_measure(s32 mode, const char *str);
void font_make_pad_format(char *out, const char *format, const char *text, const char *prefix);
void font_file_dma_done_callback(uintptr_t request);
void font_glyph_dma_done_callback(uintptr_t request);
void font_load_file_to_aram(void);
void font_read_glyph_from_aram(u8 font_type, s32 glyph_index, void *buffer);
void font_test_init(void);
void font_unused_noop(void);
void font_test_main(u32 unused0, u32 unused1, u32 unused2);
void font_test_draw(void);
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
#if VERSION == VERSION_JPN
u8 *font_wrap_text(s32 hyphenate, s32 kinsoku, s32 width, u8 *out, const char *fmt, ...);
#else
u8 *font_wrap_text(s32 wordWrap, s32 hyphenate, s32 kinsoku, s32 width, u8 *out, const char *fmt, ...);
#endif
#if VERSION == VERSION_PAL
u8 font_to_upper(u8 c);
u32 font_get_accent_index(const u8 *s);
u32 font_get_base_code(const u8 *s, s32 font);
FontAccent *font_get_accent(u32 c, s32 font, s32 accent);
void font_find_glyph(const FontInfo *font, FontState *state, FontDrawPacket *pkt, u16 *c, u32 *adv, u16 **p);
void decode_octal_escapes(const u8 *src, u8 *dst);
#endif
void font_save_state(void);
void font_restore_state(void);
u32 font_set_anchor(u32 value);

/* TU A .bss (tentative definitions: MWCC places them in first-access order) */
s32 font_furigana_markup = 0;
f32 font_furigana_offset_y = 0.0f;
uintptr_t font_glyph_buffers[FONT_SLOT_COUNT];
s32 font_glyph_heaps[FONT_SLOT_COUNT];
s32 font_loaded_glyph_count;
s32 font_char_counts[0x2C];
GXTexObj font_glyph_tex_objs[FONT_SLOT_COUNT];
FontState font_state;
s32 font_null_text_seen[2];
FontBounds font_text_bounds;
FontBounds font_highlight_bounds;
volatile s32 font_file_dma_busy; /* busy flag of the ARAM transfer: 1 from the start, cleared by the ARQ callback */
volatile s32 font_glyph_dma_busy; /* busy flag of the ARAM transfer: 1 from the start, cleared by the ARQ callback */
ARQRequest font_aram_request;
u32 font_aram_offsets[0x2C];
FontViewer font_test_state;
u8 font_state_saved;
FontState font_saved_state;
/* only reached through font_table; MWCC emits these last, in reverse definition order */
s16 font_char_slots[FONT_TABLE_COUNT];
s16 font_empty_char_slots[2];

/* TU A .data, retail order (base 1A3B8) */
#if VERSION == VERSION_PAL
/* GFZP01 keeps only the Latin/Cyrillic-range characters of the table: 394 entries, no trailing zero. */
u16 font_chars[FONT_TABLE_COUNT] = {
    0x8140, 0x8141, 0x8142, 0x8143, 0x8144, 0x8145, 0x8146, 0x8147, 0x8148, 0x8149, 0x814A, 0x814B,
    0x814C, 0x814D, 0x814F, 0x8151, 0x8158, 0x815B, 0x815E, 0x815F, 0x8160, 0x8162, 0x8163, 0x8165,
    0x8166, 0x8167, 0x8168, 0x8169, 0x816A, 0x816D, 0x816E, 0x816F, 0x8170, 0x8171, 0x8172, 0x8175,
    0x8176, 0x8177, 0x8178, 0x817B, 0x817C, 0x817E, 0x8181, 0x8183, 0x8184, 0x818F, 0x8190, 0x8193,
    0x8194, 0x8195, 0x8196, 0x8197, 0x819A, 0x81A0, 0x81A3, 0x81E7, 0x81E8, 0x81F4, 0x824F, 0x8250,
    0x8251, 0x8252, 0x8253, 0x8254, 0x8255, 0x8256, 0x8257, 0x8258, 0x8260, 0x8261, 0x8262, 0x8263,
    0x8264, 0x8265, 0x8266, 0x8267, 0x8268, 0x8269, 0x826A, 0x826B, 0x826C, 0x826D, 0x826E, 0x826F,
    0x8270, 0x8271, 0x8272, 0x8273, 0x8274, 0x8275, 0x8276, 0x8277, 0x8278, 0x8279, 0x8281, 0x8282,
    0x8283, 0x8284, 0x8285, 0x8286, 0x8287, 0x8288, 0x8289, 0x828A, 0x828B, 0x828C, 0x828D, 0x828E,
    0x828F, 0x8290, 0x8291, 0x8292, 0x8293, 0x8294, 0x8295, 0x8296, 0x8297, 0x8298, 0x8299, 0x829A,
    0x829F, 0x82A0, 0x82A1, 0x82A2, 0x82A3, 0x82A4, 0x82A5, 0x82A6, 0x82A7, 0x82A8, 0x82A9, 0x82AA,
    0x82AB, 0x82AC, 0x82AD, 0x82AE, 0x82AF, 0x82B0, 0x82B1, 0x82B2, 0x82B3, 0x82B4, 0x82B5, 0x82B6,
    0x82B7, 0x82B8, 0x82B9, 0x82BA, 0x82BB, 0x82BC, 0x82BD, 0x82BE, 0x82BF, 0x82C0, 0x82C1, 0x82C2,
    0x82C3, 0x82C4, 0x82C5, 0x82C6, 0x82C7, 0x82C8, 0x82C9, 0x82CA, 0x82CB, 0x82CC, 0x82CD, 0x82CE,
    0x82CF, 0x82D0, 0x82D1, 0x82D2, 0x82D3, 0x82D4, 0x82D5, 0x82D6, 0x82D7, 0x82D8, 0x82D9, 0x82DA,
    0x82DB, 0x82DC, 0x82DD, 0x82DE, 0x82DF, 0x82E0, 0x82E1, 0x82E2, 0x82E3, 0x82E4, 0x82E5, 0x82E6,
    0x82E7, 0x82E8, 0x82E9, 0x82EA, 0x82EB, 0x82EC, 0x82ED, 0x82EE, 0x82EF, 0x82F0, 0x82F1, 0x8340,
    0x8341, 0x8342, 0x8343, 0x8344, 0x8345, 0x8346, 0x8347, 0x8348, 0x8349, 0x834A, 0x834B, 0x834C,
    0x834D, 0x834E, 0x834F, 0x8350, 0x8351, 0x8352, 0x8353, 0x8354, 0x8355, 0x8356, 0x8357, 0x8358,
    0x8359, 0x835A, 0x835B, 0x835C, 0x835D, 0x835E, 0x835F, 0x8360, 0x8361, 0x8362, 0x8363, 0x8364,
    0x8365, 0x8366, 0x8367, 0x8368, 0x8369, 0x836A, 0x836B, 0x836C, 0x836D, 0x836E, 0x836F, 0x8370,
    0x8371, 0x8372, 0x8373, 0x8374, 0x8375, 0x8376, 0x8377, 0x8378, 0x8379, 0x837A, 0x837B, 0x837C,
    0x837D, 0x837E, 0x8380, 0x8381, 0x8382, 0x8383, 0x8384, 0x8385, 0x8386, 0x8387, 0x8388, 0x8389,
    0x838A, 0x838B, 0x838C, 0x838D, 0x838E, 0x838F, 0x8390, 0x8391, 0x8392, 0x8393, 0x8394, 0x8395,
    0x8396, 0x839F, 0x83A0, 0x83A1, 0x83A4, 0x83A6, 0x83AD, 0x83AF, 0x83B0, 0x83B2, 0x83B4, 0x83B5,
    0x83BF, 0x83D0, 0x86A1, 0x86A2, 0x86A3, 0x86A4, 0x86A5, 0x86A6, 0x86A9, 0x86AA, 0x86AB, 0x86AC,
    0x86AD, 0x86AE, 0x86AF, 0x86B2, 0x86B3, 0x86B5, 0x86B7, 0x86B8, 0x86B9, 0x86BA, 0x86BB, 0x86BC,
    0x86BD, 0x86BE, 0x86BF, 0x86C0, 0x86C1, 0x86C2, 0x86C3, 0x86C4, 0x86C5, 0x86C6, 0x86C7, 0x86C8,
    0x86C9, 0x86CA, 0x86CB, 0x86CC, 0x86CD, 0x86CE, 0x86CF, 0x86D0, 0x86D1, 0x86D2, 0x86D3, 0x86D4,
    0x86D5, 0x86D6, 0x86D8, 0x86D9, 0x86DA, 0x86DB, 0x86DC, 0x86DD, 0x86DE, 0x86DF, 0x86E0, 0x86E1,
    0x86E2, 0x86E3, 0x86E4, 0x86E5, 0x86E6, 0x86E7, 0x86E8, 0x86E9, 0x86EA, 0x86EB, 0x86EC, 0x86ED,
    0x86EE, 0x86EF, 0x86F0, 0x86F1, 0x86F2, 0x86F3, 0x86F4, 0x86F5, 0x86F6, 0x86F8, 0x86F9, 0x86FA,
    0x86FB, 0x86FC, 0x86FD, 0x86FE, 0x86FF, 0xE0A3, 0xE0F8, 0xE3A9, 0xE690, 0xE8A6,
};
#else
u16 font_chars[FONT_TABLE_COUNT] = {
    0x8140, 0x8141, 0x8142, 0x8143, 0x8144, 0x8145, 0x8146, 0x8147, 0x8148, 0x8149, 0x814A, 0x814B,
    0x814C, 0x814D, 0x814F, 0x8151, 0x8158, 0x815B, 0x815E, 0x815F, 0x8160, 0x8162, 0x8163, 0x8165,
    0x8166, 0x8167, 0x8168, 0x8169, 0x816A, 0x816D, 0x816E, 0x816F, 0x8170, 0x8171, 0x8172, 0x8175,
    0x8176, 0x8177, 0x8178, 0x817B, 0x817C, 0x817E, 0x8181, 0x8183, 0x8184, 0x818F, 0x8190, 0x8193,
    0x8194, 0x8195, 0x8196, 0x8197, 0x819A, 0x81A0, 0x81A3, 0x81E7, 0x81E8, 0x81F4, 0x824F, 0x8250,
    0x8251, 0x8252, 0x8253, 0x8254, 0x8255, 0x8256, 0x8257, 0x8258, 0x8260, 0x8261, 0x8262, 0x8263,
    0x8264, 0x8265, 0x8266, 0x8267, 0x8268, 0x8269, 0x826A, 0x826B, 0x826C, 0x826D, 0x826E, 0x826F,
    0x8270, 0x8271, 0x8272, 0x8273, 0x8274, 0x8275, 0x8276, 0x8277, 0x8278, 0x8279, 0x8281, 0x8282,
    0x8283, 0x8284, 0x8285, 0x8286, 0x8287, 0x8288, 0x8289, 0x828A, 0x828B, 0x828C, 0x828D, 0x828E,
    0x828F, 0x8290, 0x8291, 0x8292, 0x8293, 0x8294, 0x8295, 0x8296, 0x8297, 0x8298, 0x8299, 0x829A,
    0x829F, 0x82A0, 0x82A1, 0x82A2, 0x82A3, 0x82A4, 0x82A5, 0x82A6, 0x82A7, 0x82A8, 0x82A9, 0x82AA,
    0x82AB, 0x82AC, 0x82AD, 0x82AE, 0x82AF, 0x82B0, 0x82B1, 0x82B2, 0x82B3, 0x82B4, 0x82B5, 0x82B6,
    0x82B7, 0x82B8, 0x82B9, 0x82BA, 0x82BB, 0x82BC, 0x82BD, 0x82BE, 0x82BF, 0x82C0, 0x82C1, 0x82C2,
    0x82C3, 0x82C4, 0x82C5, 0x82C6, 0x82C7, 0x82C8, 0x82C9, 0x82CA, 0x82CB, 0x82CC, 0x82CD, 0x82CE,
    0x82CF, 0x82D0, 0x82D1, 0x82D2, 0x82D3, 0x82D4, 0x82D5, 0x82D6, 0x82D7, 0x82D8, 0x82D9, 0x82DA,
    0x82DB, 0x82DC, 0x82DD, 0x82DE, 0x82DF, 0x82E0, 0x82E1, 0x82E2, 0x82E3, 0x82E4, 0x82E5, 0x82E6,
    0x82E7, 0x82E8, 0x82E9, 0x82EA, 0x82EB, 0x82EC, 0x82ED, 0x82EE, 0x82EF, 0x82F0, 0x82F1, 0x8340,
    0x8341, 0x8342, 0x8343, 0x8344, 0x8345, 0x8346, 0x8347, 0x8348, 0x8349, 0x834A, 0x834B, 0x834C,
    0x834D, 0x834E, 0x834F, 0x8350, 0x8351, 0x8352, 0x8353, 0x8354, 0x8355, 0x8356, 0x8357, 0x8358,
    0x8359, 0x835A, 0x835B, 0x835C, 0x835D, 0x835E, 0x835F, 0x8360, 0x8361, 0x8362, 0x8363, 0x8364,
    0x8365, 0x8366, 0x8367, 0x8368, 0x8369, 0x836A, 0x836B, 0x836C, 0x836D, 0x836E, 0x836F, 0x8370,
    0x8371, 0x8372, 0x8373, 0x8374, 0x8375, 0x8376, 0x8377, 0x8378, 0x8379, 0x837A, 0x837B, 0x837C,
    0x837D, 0x837E, 0x8380, 0x8381, 0x8382, 0x8383, 0x8384, 0x8385, 0x8386, 0x8387, 0x8388, 0x8389,
    0x838A, 0x838B, 0x838C, 0x838D, 0x838E, 0x838F, 0x8390, 0x8391, 0x8392, 0x8393, 0x8394, 0x8395,
    0x8396, 0x839F, 0x83A0, 0x83A1, 0x83A4, 0x83A6, 0x83AD, 0x83AF, 0x83B0, 0x83B2, 0x83B4, 0x83B5,
    0x83BF, 0x83D0, 0x88A4, 0x88AB, 0x88AC, 0x88B3, 0x88B5, 0x88B6, 0x88C0, 0x88C3, 0x88C8, 0x88CA,
    0x88CB, 0x88CC, 0x88CD, 0x88CF, 0x88D3, 0x88D5, 0x88D9, 0x88DA, 0x88DB, 0x88E1, 0x88E3, 0x88E6,
    0x88E7, 0x88EA, 0x88F3, 0x88F5, 0x88F6, 0x88F8, 0x88F9, 0x8940, 0x8941, 0x8945, 0x8946, 0x894A,
    0x895C, 0x895E, 0x8963, 0x8965, 0x8966, 0x8968, 0x8969, 0x8970, 0x897A, 0x897E, 0x8980, 0x8983,
    0x8984, 0x8985, 0x8987, 0x8989, 0x898A, 0x898E, 0x898F, 0x8993, 0x899C, 0x899E, 0x899F, 0x89A1,
    0x89A3, 0x89A4, 0x89AD, 0x89AE, 0x89AF, 0x89B1, 0x89B4, 0x89B7, 0x89B8, 0x89B9, 0x89BA, 0x89BB,
    0x89BC, 0x89BD, 0x89BF, 0x89C1, 0x89C2, 0x89C5, 0x89C6, 0x89C8, 0x89C9, 0x89CA, 0x89CC, 0x89CD,
    0x89D2, 0x89D4, 0x89D7, 0x89D8, 0x89DC, 0x89DD, 0x89DF, 0x89E4, 0x89E5, 0x89E6, 0x89EE, 0x89EF,
    0x89F0, 0x89F1, 0x89F3, 0x89F5, 0x89F6, 0x89F7, 0x89F9, 0x89FC, 0x8A42, 0x8A43, 0x8A44, 0x8A45,
    0x8A4A, 0x8A4D, 0x8A4F, 0x8A51, 0x8A58, 0x8A65, 0x8A67, 0x8A69, 0x8A6C, 0x8A6D, 0x8A6F, 0x8A70,
    0x8A77, 0x8A79, 0x8A7A, 0x8A7C, 0x8A84, 0x8A87, 0x8A88, 0x8AA3, 0x8AA8, 0x8AA9, 0x8AAA, 0x8AAC,
    0x8AAE, 0x8AAF, 0x8AB1, 0x8AB4, 0x8AB5, 0x8AB7, 0x8ABB, 0x8ABD, 0x8AC2, 0x8AC7, 0x8AC8, 0x8ACD,
    0x8ACF, 0x8AD3, 0x8AD4, 0x8AD6, 0x8AD7, 0x8AD9, 0x8ADB, 0x8ADC, 0x8AE2, 0x8AE6, 0x8AE7, 0x8AE8,
    0x8AE9, 0x8AEB, 0x8AEC, 0x8AED, 0x8AEE, 0x8AEF, 0x8AF0, 0x8AF1, 0x8AF3, 0x8AF6, 0x8AFA, 0x8AFC,
    0x8B40, 0x8B41, 0x8B43, 0x8B49, 0x8B4B, 0x8B4C, 0x8B4D, 0x8B4E, 0x8B51, 0x8B53, 0x8B56, 0x8B5A,
    0x8B5E, 0x8B60, 0x8B63, 0x8B6C, 0x8B71, 0x8B74, 0x8B78, 0x8B79, 0x8B7B, 0x8B7D, 0x8B7E, 0x8B81,
    0x8B85, 0x8B86, 0x8B89, 0x8B8B, 0x8B8C, 0x8B8E, 0x8B90, 0x8B91, 0x8B93, 0x8B96, 0x8B97, 0x8B9F,
    0x8BA3, 0x8BA4, 0x8BA5, 0x8BA6, 0x8BAD, 0x8BAF, 0x8BB0, 0x8BB3, 0x8BB5, 0x8BB6, 0x8BB9, 0x8BBB,
    0x8BBD, 0x8BBE, 0x8BBF, 0x8BC1, 0x8BC3, 0x8BC6, 0x8BC7, 0x8BC8, 0x8BC9, 0x8BCF, 0x8BD8, 0x8BD9,
    0x8BDE, 0x8BDF, 0x8BE0, 0x8BE2, 0x8BE3, 0x8BE5, 0x8BE6, 0x8BEA, 0x8BEC, 0x8BEF, 0x8BF0, 0x8BF2,
    0x8BF3, 0x8BF4, 0x8BF6, 0x8BFC, 0x8C4A, 0x8C4D, 0x8C4E, 0x8C50, 0x8C51, 0x8C52, 0x8C57, 0x8C59,
    0x8C5A, 0x8C5E, 0x8C5F, 0x8C60, 0x8C62, 0x8C68, 0x8C69, 0x8C6E, 0x8C6F, 0x8C70, 0x8C76, 0x8C78,
    0x8C79, 0x8C7C, 0x8C7D, 0x8C82, 0x8C83, 0x8C86, 0x8C87, 0x8C88, 0x8C8B, 0x8C8C, 0x8C8D, 0x8C8F,
    0x8C92, 0x8C95, 0x8C96, 0x8C99, 0x8C9A, 0x8CA0, 0x8CA4, 0x8CA8, 0x8CA9, 0x8CAB, 0x8CAD, 0x8CAF,
    0x8CB0, 0x8CB1, 0x8CB3, 0x8CB4, 0x8CB5, 0x8CB6, 0x8CB8, 0x8CB9, 0x8CBB, 0x8CBE, 0x8CC0, 0x8CC2,
    0x8CC3, 0x8CC4, 0x8CC5, 0x8CC7, 0x8CC8, 0x8CCB, 0x8CCC, 0x8CD6, 0x8CD9, 0x8CDD, 0x8CE2, 0x8CE3,
    0x8CE5, 0x8CEB, 0x8CF0, 0x8CF3, 0x8CF5, 0x8CF6, 0x8CF7, 0x8CF8, 0x8CFB, 0x8CFC, 0x8D44, 0x8D48,
    0x8D49, 0x8D4B, 0x8D4C, 0x8D4E, 0x8D52, 0x8D55, 0x8D58, 0x8D5A, 0x8D5C, 0x8D62, 0x8D6C, 0x8D72,
    0x8D73, 0x8D75, 0x8D77, 0x8D7E, 0x8D80, 0x8D82, 0x8D86, 0x8D87, 0x8D8B, 0x8D8F, 0x8D90, 0x8D91,
    0x8D93, 0x8D95, 0x8D96, 0x8D9C, 0x8D9E, 0x8DA0, 0x8DA1, 0x8DA2, 0x8DA5, 0x8DA6, 0x8DAA, 0x8DB0,
    0x8DB6, 0x8DB7, 0x8DB8, 0x8DC3, 0x8DC4, 0x8DC5, 0x8DC8, 0x8DCB, 0x8DCE, 0x8DCF, 0x8DD0, 0x8DD3,
    0x8DD5, 0x8DD7, 0x8DDA, 0x8DDB, 0x8DDD, 0x8DDE, 0x8DDF, 0x8DE0, 0x8DEC, 0x8DED, 0x8E40, 0x8E42,
    0x8E45, 0x8E4F, 0x8E51, 0x8E52, 0x8E59, 0x8E5A, 0x8E5D, 0x8E5E, 0x8E63, 0x8E64, 0x8E67, 0x8E68,
    0x8E69, 0x8E6A, 0x8E6C, 0x8E6D, 0x8E6E, 0x8E70, 0x8E71, 0x8E74, 0x8E75, 0x8E76, 0x8E77, 0x8E78,
    0x8E7B, 0x8E7E, 0x8E80, 0x8E84, 0x8E8A, 0x8E8B, 0x8E8E, 0x8E91, 0x8E95, 0x8E96, 0x8E97, 0x8E99,
    0x8E9A, 0x8E9D, 0x8E9E, 0x8E9F, 0x8EA1, 0x8EA6, 0x8EA9, 0x8EAB, 0x8EAE, 0x8EAF, 0x8EB8, 0x8EBA,
    0x8EBF, 0x8EC0, 0x8ECA, 0x8ECB, 0x8ECC, 0x8ECD, 0x8ED0, 0x8ED2, 0x8ED3, 0x8ED4, 0x8ED7, 0x8EDF,
    0x8EE1, 0x8EE3, 0x8EE5, 0x8EE6, 0x8EE7, 0x8EE8, 0x8EEA, 0x8EEB, 0x8EED, 0x8EEF, 0x8EF1, 0x8EF3,
    0x8EF5, 0x8EF6, 0x8EFB, 0x8EFC, 0x8F43, 0x8F45, 0x8F47, 0x8F49, 0x8F4B, 0x8F50, 0x8F51, 0x8F57,
    0x8F5A, 0x8F5B, 0x8F5C, 0x8F5D, 0x8F5F, 0x8F61, 0x8F62, 0x8F63, 0x8F64, 0x8F68, 0x8F6A, 0x8F6B,
    0x8F6E, 0x8F6F, 0x8F70, 0x8F74, 0x8F75, 0x8F80, 0x8F84, 0x8F87, 0x8F88, 0x8F89, 0x8F8A, 0x8F8F,
    0x8F91, 0x8F94, 0x8F95, 0x8F97, 0x8F98, 0x8F9C, 0x8F9D, 0x8F9E, 0x8F9F, 0x8FA4, 0x8FA7, 0x8FAA,
    0x8FAB, 0x8FAC, 0x8FAD, 0x8FB2, 0x8FB3, 0x8FB8, 0x8FBB, 0x8FC1, 0x8FC4, 0x8FC6, 0x8FC8, 0x8FCC,
    0x8FCD, 0x8FCE, 0x8FD0, 0x8FD5, 0x8FD8, 0x8FDA, 0x8FDC, 0x8FE1, 0x8FE3, 0x8FE4, 0x8FE6, 0x8FE8,
    0x8FEA, 0x8FED, 0x8FEE, 0x8FF3, 0x8FFC, 0x9041, 0x9044, 0x9045, 0x9046, 0x9047, 0x9048, 0x904A,
    0x904B, 0x904D, 0x9053, 0x9054, 0x9055, 0x9056, 0x905B, 0x905E, 0x905F, 0x9065, 0x9067, 0x9069,
    0x906C, 0x906E, 0x9073, 0x907D, 0x9084, 0x9085, 0x9087, 0x9088, 0x908B, 0x908C, 0x9094, 0x909D,
    0x90A2, 0x90A3, 0x90A6, 0x90A7, 0x90A8, 0x90AA, 0x90AB, 0x90AC, 0x90AD, 0x90AE, 0x90AF, 0x90B3,
    0x90B6, 0x90B7, 0x90B8, 0x90BA, 0x90BB, 0x90C0, 0x90C2, 0x90C3, 0x90C8, 0x90C9, 0x90CC, 0x90CD,
    0x90CE, 0x90CF, 0x90D1, 0x90D4, 0x90D5, 0x90D8, 0x90DA, 0x90DC, 0x90DD, 0x90E0, 0x90E1, 0x90E2,
    0x90E6, 0x90E7, 0x90E8, 0x90E9, 0x90EA, 0x90ED, 0x90F2, 0x90F3, 0x90F4, 0x90F5, 0x90F9, 0x90FC,
    0x9144, 0x9149, 0x914F, 0x9150, 0x9152, 0x9153, 0x915E, 0x915F, 0x9161, 0x9163, 0x9166, 0x9167,
    0x9168, 0x916E, 0x9172, 0x9177, 0x917A, 0x917B, 0x917D, 0x9180, 0x9181, 0x9188, 0x918A, 0x918D,
    0x9190, 0x9193, 0x9195, 0x9196, 0x9197, 0x9198, 0x919C, 0x919D, 0x91A0, 0x91A2, 0x91A4, 0x91A5,
    0x91A6, 0x91A7, 0x91A9, 0x91AA, 0x91AB, 0x91AC, 0x91AE, 0x91AF, 0x91B0, 0x91B1, 0x91B6, 0x91B8,
    0x91B9, 0x91BC, 0x91BD, 0x91C5, 0x91CA, 0x91CC, 0x91CE, 0x91D2, 0x91D4, 0x91D6, 0x91D8, 0x91DC,
    0x91DD, 0x91DE, 0x91DF, 0x91E0, 0x91E3, 0x91E4, 0x91E5, 0x91E6, 0x91E8, 0x91EC, 0x91F0, 0x91F5,
    0x9240, 0x9242, 0x9244, 0x9245, 0x924E, 0x9250, 0x9253, 0x9254, 0x9255, 0x9261, 0x9262, 0x9263,
    0x9265, 0x9266, 0x9269, 0x926A, 0x926B, 0x926D, 0x926E, 0x9270, 0x9275, 0x9276, 0x927A, 0x9281,
    0x9285, 0x9286, 0x9287, 0x9288, 0x9289, 0x928D, 0x9298, 0x9299, 0x92A1, 0x92A3, 0x92A6, 0x92A7,
    0x92AD, 0x92AE, 0x92B2, 0x92B4, 0x92B7, 0x92B8, 0x92BC, 0x92C0, 0x92C7, 0x92C9, 0x92CA, 0x92CD,
    0x92D7, 0x92E1, 0x92E8, 0x92E9, 0x92EA, 0x92ED, 0x92EF, 0x92F6, 0x9340, 0x9347, 0x9349, 0x934B,
    0x9353, 0x9354, 0x9356, 0x9357, 0x9358, 0x9359, 0x935C, 0x935D, 0x935F, 0x9360, 0x9364, 0x936E,
    0x936F, 0x9371, 0x9372, 0x9373, 0x9377, 0x9378, 0x937A, 0x937C, 0x9380, 0x9381, 0x938B, 0x9390,
    0x9396, 0x9399, 0x939A, 0x939D, 0x939E, 0x93A5, 0x93A6, 0x93AA, 0x93AC, 0x93AD, 0x93AE, 0x93AF,
    0x93B0, 0x93B7, 0x93B9, 0x93BA, 0x93BE, 0x93BF, 0x93C1, 0x93C6, 0x93C7, 0x93CB, 0x93CD, 0x93DD,
    0x93DF, 0x93E0, 0x93E4, 0x93EE, 0x93EF, 0x93F1, 0x93F7, 0x93FA, 0x93FC, 0x9440, 0x9443, 0x9445,
    0x9446, 0x944D, 0x944E, 0x944F, 0x9452, 0x9459, 0x945C, 0x945D, 0x9465, 0x9468, 0x946A, 0x9470,
    0x9472, 0x9473, 0x9474, 0x9477, 0x9479, 0x947A, 0x947B, 0x947C, 0x9483, 0x9484, 0x948E, 0x9492,
    0x9497, 0x949A, 0x94A0, 0x94AD, 0x94AF, 0x94B1, 0x94B2, 0x94B4, 0x94BA, 0x94BB, 0x94BC, 0x94BD,
    0x94C4, 0x94C5, 0x94C6, 0x94CC, 0x94D4, 0x94DA, 0x94DB, 0x94DE, 0x94DF, 0x94E2, 0x94E3, 0x94E4,
    0x94E5, 0x94E6, 0x94E9, 0x94ED, 0x94EF, 0x94F0, 0x94F1, 0x94F2, 0x94F5, 0x94F6, 0x94FC, 0x9543,
    0x954B, 0x9550, 0x9557, 0x9559, 0x955C, 0x955D, 0x9561, 0x9562, 0x9569, 0x956E, 0x9571, 0x9573,
    0x9574, 0x9576, 0x9577, 0x9578, 0x957A, 0x957B, 0x957C, 0x9581, 0x9582, 0x9583, 0x9584, 0x9589,
    0x958B, 0x9590, 0x9591, 0x9594, 0x9595, 0x9597, 0x959C, 0x959D, 0x959E, 0x95A0, 0x95A1, 0x95A5,
    0x95A8, 0x95AA, 0x95B1, 0x95B6, 0x95B7, 0x95BA, 0x95BD, 0x95BF, 0x95C0, 0x95C2, 0x95C7, 0x95CA,
    0x95CF, 0x95D0, 0x95D4, 0x95D9, 0x95DB, 0x95DF, 0x95E0, 0x95E2, 0x95E5, 0x95E6, 0x95EF, 0x95F1,
    0x95F3, 0x95F6, 0x95F8, 0x95F9, 0x95FA, 0x95FB, 0x9640, 0x964A, 0x964B, 0x964D, 0x964F, 0x9652,
    0x9653, 0x9656, 0x9657, 0x9659, 0x965C, 0x965D, 0x965F, 0x9660, 0x9666, 0x9668, 0x966C, 0x966E,
    0x9676, 0x967A, 0x967B, 0x9681, 0x9682, 0x9683, 0x9684, 0x9687, 0x9688, 0x9695, 0x9696, 0x969C,
    0x969D, 0x969E, 0x969F, 0x96A1, 0x96A2, 0x96A3, 0x96A7, 0x96AD, 0x96AF, 0x96B0, 0x96B1, 0x96B2,
    0x96B3, 0x96B6, 0x96BC, 0x96BD, 0x96BE, 0x96C5, 0x96CA, 0x96CD, 0x96D2, 0x96D7, 0x96D8, 0x96D9,
    0x96DA, 0x96DF, 0x96E2, 0x96E5, 0x96E9, 0x96EC, 0x96F0, 0x96F1, 0x96F3, 0x96F4, 0x96FC, 0x9741,
    0x9744, 0x9745, 0x9746, 0x974C, 0x9752, 0x9754, 0x9756, 0x9759, 0x975C, 0x975D, 0x975E, 0x975F,
    0x9761, 0x9763, 0x9765, 0x976C, 0x9770, 0x9774, 0x9776, 0x9778, 0x977A, 0x977B, 0x977D, 0x977E,
    0x9781, 0x9783, 0x9788, 0x978A, 0x978B, 0x978D, 0x978E, 0x9791, 0x9797, 0x9798, 0x979D, 0x97A0,
    0x97A3, 0x97A5, 0x97A6, 0x97A7, 0x97AC, 0x97AF, 0x97B3, 0x97B7, 0x97B9, 0x97BC, 0x97BF, 0x97C3,
    0x97C7, 0x97CA, 0x97CC, 0x97CD, 0x97CE, 0x97D6, 0x97DC, 0x97DE, 0x97DF, 0x97E1, 0x97E2, 0x97E7,
    0x97ED, 0x97EE, 0x97F0, 0x97F1, 0x97F3, 0x97F6, 0x97FB, 0x9841, 0x9843, 0x9849, 0x984A, 0x9851,
    0x9854, 0x9856, 0x9859, 0x985E, 0x985F, 0x9861, 0x9862, 0x9863, 0x9865, 0x9866, 0x9872, 0x9C66,
    0x9C72, 0x9D7C, 0xE0A3, 0xE0F8, 0xE3A9, 0xE690, 0xE8A6, 0x0000,
};
#endif
u16 font_empty_char_list[2] = {0, 0};
FontInfo font_table[44] = {
    {BMP_ADVAC_CREDIT_NUM, 28, 24, 0x30, 0x3A, 11, 1, 0.09090909f, 1.0f, 0.0032467532f, 0.041666668f, "NULL", 0x0,
        font_empty_char_list, font_empty_char_slots, 1.0f},
    {BMP_ADVAC_START_NUM, 28, 24, 0x30, 0x39, 5, 2, 0.2f, 0.5f, 0.007142857f, 0.020833334f, "NULL", 0x0,
        font_empty_char_list, font_empty_char_slots, 1.0f},
    {BMP_ASC_BALL8X16_02, 8, 16, 0x20, 0x7A, 16, 6, 0.0625f, 0.125f, 0.0078125f, 0.0078125f, "NULL", 0x0,
        font_empty_char_list, font_empty_char_slots, 1.0f},
    {BMP_ASC12X12, 12, 12, 0x0, 0x7F, 16, 8, 0.0625f, 0.125f, 0.0052083335f, 0.010416667f, "NULL", 0x0,
        font_empty_char_list, font_empty_char_slots, 1.0f},
    {BMP_ASC_14X16, 12, 14, 0x41, 0x5A, 8, 4, 0.125f, 0.25f, 0.010416667f, 0.017857144f, "NULL", 0x0,
        font_empty_char_list, font_empty_char_slots, 1.0f},
    {BMP_ASC_18X18, 18, 18, 0x20, FONT_P(0x73, 0x7A), 12, 7, 0.083333336f, 0.140625f, 0.0046296297f, 0.0078125f, "NULL",
        0x0, font_empty_char_list, font_empty_char_slots, 1.0f},
    {BMP_ASC_18X18, 18, 18, 0x20, FONT_P(0x73, 0x7A), 12, 7, 0.083333336f, 0.140625f, 0.0046296297f, 0.0078125f, "NULL",
        0x0, font_empty_char_list, font_empty_char_slots, 1.0f},
    {BMP_ASC_SEL12X16, 12, 16, 0x20, 0x7A, 12, 8, 0.083333336f, 0.125f, 0.0069444445f, 0.0078125f, "NULL", 0x0,
        font_empty_char_list, font_empty_char_slots, 1.0f},
    {BMP_ASC_SEL24X24, 24, 24, 0x20, FONT_P(0x7A, 0x7C), 12, 8, 0.083333336f, 0.125f, 0.0034722222f, 0.0052083335f,
        "NULL", 0x0, font_empty_char_list, font_empty_char_slots, 1.0f},
    {BMP_GAR_ASC_8X10, 8, 10, 0x41, 0x5A, 8, 4, 0.125f, 0.25f, 0.015625f, 0.025f, "NULL", 0x0, font_empty_char_list,
        font_empty_char_slots, 1.0f},
    {BMP_RAC_ASC_TIME_NUM, 24, 32, 0x30, 0x3D, 5, 3, 0.2f, 0.33333334f, 0.008333334f, 0.010416667f, "NULL", 0x0,
        font_empty_char_list, font_empty_char_slots, 1.0f},
    {BMP_RAC_FACE_NUM, 24, 24, 0x31, 0x36, 3, 2, 0.33333334f, 0.5f, 0.013888889f, 0.020833334f, "NULL", 0x0,
        font_empty_char_list, font_empty_char_slots, 1.0f},
    {BMP_RAC_RANK_NUM, 44, 56, 0x30, 0x39, 5, 2, 0.2f, 0.5f, 0.0045454544f, 0.008928572f, "NULL", 0x0,
        font_empty_char_list, font_empty_char_slots, 1.0f},
    {BMP_RAC_RANK_NUM_S, 16, 20, 0x30, 0x39, 5, 2, 0.2f, 0.5f, 0.0125f, 0.025f, "NULL", 0x0, font_empty_char_list,
        font_empty_char_slots, 1.0f},
    {BMP_RAC_VS_RANK_NUM, 20, 20, 0x30, 0x3D, 5, 3, 0.2f, 0.33333334f, 0.01f, 0.016666668f, "NULL", 0x0,
        font_empty_char_list, font_empty_char_slots, 1.0f},
    {BMP_RAC_SPEED_NUM, 24, 32, 0x30, 0x39, 5, 2, 0.2f, 0.5f, 0.008333334f, 0.015625f, "NULL", 0x0,
        font_empty_char_list, font_empty_char_slots, 1.0f},
    {BMP_RAC_TIME_AC, 60, 52, 0x30, 0x39, 5, 2, 0.2f, 0.5f, 0.0033333334f, 0.009615385f, "NULL", 0x0,
        font_empty_char_list, font_empty_char_slots, 1.0f},
    {BMP_RAC_TIME_AC_S, 72, 64, 0x30, 0x39, 5, 2, 0.2f, 0.5f, 0.0027777778f, 0.0078125f, "NULL", 0x0,
        font_empty_char_list, font_empty_char_slots, 1.0f},
    {BMP_RES_ASC, 16, 20, 0x30, 0x3B, 12, 1, 0.083333336f, 1.0f, 0.0052083335f, 0.05f, "NULL", 0x0,
        font_empty_char_list, font_empty_char_slots, 1.0f},
    {BMP_RES_ASC_TIME_NUM, 24, 32, 0x30, 0x3D, 5, 3, 0.2f, 0.33333334f, 0.008333334f, 0.010416667f, "NULL", 0x0,
        font_empty_char_list, font_empty_char_slots, 1.0f},
    {BMP_RES_FACE_NUM, 24, 24, 0x31, 0x36, 3, 2, 0.33333334f, 0.5f, 0.013888889f, 0.020833334f, "NULL", 0x0,
        font_empty_char_list, font_empty_char_slots, 1.0f},
    {BMP_RES_NAME_ASC, 18, 20, 0x2C, 0x5A, 12, 4, 0.083333336f, 0.25f, 0.0046296297f, 0.0125f, "NULL", 0x0,
        font_empty_char_list, font_empty_char_slots, 1.0f},
    {BMP_RES_NAME_ASC_S, 12, 12, 0x2C, 0x5A, 12, 4, 0.083333336f, 0.25f, 0.0069444445f, 0.020833334f, "NULL", 0x0,
        font_empty_char_list, font_empty_char_slots, 1.0f},
    {BMP_RES_TIME_NUM, 32, 36, 0x30, 0x39, 5, 2, 0.2f, 0.5f, 0.00625f, 0.013888889f, "NULL", 0x0, font_empty_char_list,
        font_empty_char_slots, 1.0f},
    {BMP_RES_TIME_NUM_S, 40, 44, 0x30, 0x39, 5, 2, 0.2f, 0.5f, 0.005f, 0.011363637f, "NULL", 0x0, font_empty_char_list,
        font_empty_char_slots, 1.0f},
    {BMP_RESAC_NUM, 32, 24, 0x30, 0x3C, 5, 3, 0.2f, 0.33333334f, 0.00625f, 0.013888889f, "NULL", 0x0,
        font_empty_char_list, font_empty_char_slots, 1.0f},
    {BMP_RESGC_ASC_SS, 8, 12, 0x30, 0x39, 10, 1, 0.1f, 1.0f, 0.0125f, 0.083333336f, "NULL", 0x0, font_empty_char_list,
        font_empty_char_slots, 1.0f},
    {BMP_RESGC_ASC_Y, 10, 16, 0x30, 0x39, 10, 1, 0.08928572f, 1.0f, 0.008928572f, 0.0625f, "NULL", 0x0,
        font_empty_char_list, font_empty_char_slots, 1.0f},
    {BMP_RESGC_CUSTOM_FONT, 12, 26, 0x2C, 0x5A, 12, 4, 0.083333336f, 0.25f, 0.0069444445f, 0.009615385f, "NULL", 0x0,
        font_empty_char_list, font_empty_char_slots, 1.0f},
    {BMP_RESGC_PLATE_ASC, 24, 32, 0x41, 0x5A, 10, 3, 0.1f, 0.33333334f, 0.004166667f, 0.010416667f, "NULL", 0x0,
        font_empty_char_list, font_empty_char_slots, 1.0f},
    {BMP_RESGC_PLATE_ASC_S, 12, 16, 0x41, 0x5A, 10, 4, 0.1f, 0.25f, 0.008333334f, 0.015625f, "NULL", 0x0,
        font_empty_char_list, font_empty_char_slots, 1.0f},
    {BMP_RESGC_V_ASC, 8, 12, 0x30, 0x39, 10, 1, 0.1f, 1.0f, 0.0125f, 0.083333336f, "NULL", 0x0, font_empty_char_list,
        font_empty_char_slots, 1.0f},
    {BMP_RES_VS_RANK_NUM, 20, 20, 0x30, 0x3D, 5, 3, 0.2f, 0.33333334f, 0.01f, 0.016666668f, "NULL", 0x0,
        font_empty_char_list, font_empty_char_slots, 1.0f},
    {BMP_SEL_NAME_ASC, 16, 16, 0x41, 0x5A, 8, 4, 0.125f, 0.25f, 0.0078125f, 0.015625f, "NULL", 0x0,
        font_empty_char_list, font_empty_char_slots, 1.0f},
    {BMP_SEL_WEIGHT_NUM, 16, 16, 0x30, 0x39, 5, 2, 0.2f, 0.5f, 0.0125f, 0.03125f, "NULL", 0x0, font_empty_char_list,
        font_empty_char_slots, 1.0f},
    {BMP_SEL_CUSTOM_FONT, 12, 26, 0x2C, 0x5A, 12, 4, 0.083333336f, 0.25f, 0.0069444445f, 0.009615385f, "NULL", 0x0,
        font_empty_char_list, font_empty_char_slots, 1.0f},
    {BMP_SELAC_DATA_NUM, 24, 16, 0x30, 0x3C, 5, 3, 0.2f, 0.33333334f, 0.008333334f, 0.020833334f, "NULL", 0x0,
        font_empty_char_list, font_empty_char_slots, 1.0f},
    {BMP_SELAC_TIME_NUM, 40, 52, 0x30, 0x39, 5, 2, 0.2f, 0.5f, 0.005f, 0.009615385f, "NULL", 0x0, font_empty_char_list,
        font_empty_char_slots, 1.0f},
    {BMP_SELAC_TIME_NUM_S, 56, 68, 0x30, 0x39, 5, 2, 0.2f, 0.5f, 0.0035714286f, 0.007352941f, "NULL", 0x0,
        font_empty_char_list, font_empty_char_slots, 1.0f},
    {BMP_SELAF_COIN_NUM, 32, 24, 0x30, 0x39, 5, 2, 0.2f, 0.5f, 0.00625f, 0.020833334f, "NULL", 0x0,
        font_empty_char_list, font_empty_char_slots, 1.0f},
    {BMP_VIEW_LAP_NUM, 48, 36, 0x30, 0x39, 5, 2, 0.2f, 0.5f, 0.004166667f, 0.013888889f, "NULL", 0x0,
        font_empty_char_list, font_empty_char_slots, 1.0f},
    {BMP_VIEW_NUM, 32, 24, 0x30, 0x3C, 5, 3, 0.2f, 0.33333334f, 0.00625f, 0.013888889f, "NULL", 0x0,
        font_empty_char_list, font_empty_char_slots, 1.0f},
    {0xFFFFFFFF, 24, 24, 0x0, 0x0, 1, 1, 1.0f, 1.0f, 0.041666668f, 0.041666668f, "asc_24x24", 0x120, font_chars, font_char_slots, 1.0f},
    {BMP_REP_SPEED_NUM, 24, 32, 0x30, 0x39, 5, 2, 0.2f, 0.5f, 0.008333334f, 0.015625f, "NULL", 0x0,
        font_empty_char_list, font_empty_char_slots, 1.0f},
};
char *font_type_names[44] = {
    "FONT_ADVAC_CREDIT_NUM",
    "FONT_ADVAC_START_NUM",
    "FONT_ASC_8x16",
    "FONT_ASC_12x12",
    "FONT_ASC_14x16",
    "FONT_ASC_18x18",
    "FONT_ASC_18x18_TIME",
    "FONT_ASC_SEL_12x16",
    "FONT_ASC_SEL_24x24",
    "FONT_GAR_ASC_8x10",
    "FONT_RAC_ASC_TIME_NUM",
    "FONT_RAC_FACE_NUM",
    "FONT_RAC_RANK_NUM",
    "FONT_RAC_RANK_NUM_S",
    "FONT_RAC_VS_RANK_NUM",
    "FONT_RAC_SPEED_NUM",
    "FONT_RAC_TIME_AC",
    "FONT_RAC_TIME_AC_S",
    "FONT_RES_ASC",
    "FONT_RES_ASC_TIME_NUM",
    "FONT_RES_FACE_NUM",
    "FONT_RES_NAME_ASC",
    "FONT_RES_NAME_ASC_S",
    "FONT_RES_TIME_NUM",
    "FONT_RES_TIME_NUM_S",
    "FONT_RESAC_NUM",
    "FONT_RESGC_ASC_SS",
    "FONT_RESGC_ASC_Y",
    "FONT_RESGC_CUSTOM_FONT",
    "FONT_RESGC_PLATE_ASC",
    "FONT_RESGC_PLATE_ASC_S",
    "FONT_RESGC_V_ASC",
    "FONT_RES_VS_RANK_NUM",
    "FONT_SEL_NAME_ASC",
    "FONT_SEL_WEIGHT_NUM",
    "FONT_SEL_CUSTOM_FONT",
    "FONT_SELAC_DATA_NUM",
    "FONT_SELAC_TIME_NUM",
    "FONT_SELAC_TIME_NUM_S",
    "FONT_SELAF_COIN_NUM",
    "FONT_VIEW_LAP_NUM",
    "FONT_VIEW_NUM",
    "FONT_ASC_24x24",
    "FONT_REP_SPEED_NUM",
};
char *font_style_names[6] = {
    "ORIGINAL",
    "REGULAR",
    "BOLD",
    "ITALIC",
    "BOLD ITALIC",
    "TEGAKI",
};
s32 font_furigana_visible = 1;

/* sprite corner offsets per shape (row 0 and 1: none), .rodata FD0 */
static const f32 font_style_shapes[6][8] = {
    {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
    {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
    {-1.0f, -1.0f, 1.0f, -1.0f, -1.0f, 1.0f, 1.0f, 1.0f},
    {2.6f, 0.0f, 2.6f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
    {1.6f, -1.0f, 3.6f, -1.0f, -1.0f, 1.0f, 1.0f, 1.0f},
    {-1.4f, 3.7f, 1.3f, 0.0f, 1.6f, 0.5f, -0.9f, -0.8f},
};

void font_init(void) {
    FontInfo *group;
    s32 i;
    FontInfo *target;
    s32 n;
    u16 key;
    u16 *q;
    u16 *p;
    s32 k;

    for (i = 0; i < FONT_SLOT_COUNT; i++) {
        font_glyph_buffers[i] = 0;
        font_glyph_heaps[i] = -1;
    }

    /* count the entries of every terminator-marked group and reset their slots */
    font_loaded_glyph_count = 0;
    group = font_table;
    for (i = 0; i < 0x2C; i++, group++) {
        font_char_counts[i] = 0;
        if (group->image == -1) {
            p = group->chars;
            k = 0;
            while (*p != 0) {
                group->char_slots[k] = -1;
                p++;
                k++;
                font_char_counts[i]++;
            }
        }
    }

    target = &font_table[42];
    for (i = 0; i < FONT_SLOT_COUNT; i++) {
        key = font_chars[i];
        n = 0;
        for (q = target->chars; *q != 0; n++, q++) {
            if (*q == key && font_load_glyph(n, 0x2A, target, 1) != 0) {
                font_loaded_glyph_count++;
                break;
            }
        }
    }
}

int font_load_glyph(int glyph_index, s32 idx, FontInfo *font, int from_arena) {
    s16 *slots;
    FontInfo *table;
    int tex;
    int i;
    u16 code;
    int fmt;

    slots = font->char_slots;
    if (slots[glyph_index] != -1) {
        return 0;
    }
    table = font_table;
    for (i = 1; i < 44; i++) {
        FontInfo *other = &table[i];
        if (i != idx && other->image == -1 && other->char_slots[glyph_index] != -1) {
            slots[glyph_index] = other->char_slots[glyph_index];
            return 0;
        }
    }

    tex = -1;
    for (i = 0; i < FONT_SLOT_COUNT; i++) {
        if (font_glyph_buffers[i] == 0) {
            tex = i;
            break;
        }
    }
    if (tex == -1) {
        return 0;
    }

    if (from_arena) {
        font_glyph_buffers[tex] = (uintptr_t)OSAllocFromArenaLo(font->tex_size, 0x20);
    } else {
        font_glyph_buffers[tex] = (uintptr_t)alloc_from_heap(__OSCurrHeap, font->tex_size, "font.c", FONT_LINE(0x14E, 0x14D, 409));
    }
    if (font_glyph_buffers[tex] == 0) {
        OSPanic("font.c", FONT_LINE(0x150, 0x14F, 411), "cannot OSAlloc at font_test_init\n");
    }
    font_read_glyph_from_aram(idx, glyph_index, (void *)font_glyph_buffers[tex]);

    fmt = 0;
    code = font->chars[glyph_index];
    if ((code >= 0x839F && code <= 0x83BE) || code == 0x8452) {
        fmt = 0xE;
    }
    GXInitTexObj(&font_glyph_tex_objs[tex], (void *)font_glyph_buffers[tex], font->width, font->height, fmt, GX_CLAMP, GX_CLAMP, 0);
    font->char_slots[glyph_index] = tex;
    if (from_arena) {
        font_glyph_heaps[tex] = -1;
    } else {
        font_glyph_heaps[tex] = __OSCurrHeap;
    }
    return 1;
}

void font_free_glyphs(int index) {
    s32 j;
    u16 *scan;
    FontInfo *entry;
    int i;

    entry = &font_table[index];
    if (entry->image != -1) {
        return;
    }

    scan = entry->chars;
    j = 0;
    while (*scan) {
        int found = 0;
        int id = entry->char_slots[j];
        if (id != -1 && font_glyph_heaps[id] != -1) {
            for (i = 1; i != 0x2c; i++) {
                FontInfo *other = &font_table[i];
                if (i == index) {
                    continue;
                }
                if (other->image == -1 && other->char_slots[j] != -1) {
                    found = 1;
                    break;
                }
            }
            if (found != 0) {
                entry->char_slots[j] = -1;
            } else {
                alloc_free_to_heap(__OSCurrHeap, (void *)font_glyph_buffers[id], "font.c", FONT_LINE(0x217, 0x216, 610));
                id = entry->char_slots[j];
                font_glyph_buffers[id] = 0;
                entry->char_slots[j] = -1;
            }
        }
        j++;
        scan += 1;
    }
}

/* Unreferenced in retail (no relocation reaches it): the printable ASCII set, .data 1BCF4 */
char font_str_ascii_chars[] = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz!\"#$%&'()*+,-./:;<=>?@[\\]^_`{|}~";

/* F-Zero AX (GFZJ8P Rev C, main.dol, 80051cc8) reads the flags again after the last vertex. Retail reads them during
 * the vertices because `sprite` points to const: the scheduler moves a load from a const object past volatile stores. */
void TEXSprPut_Sub(const FontDrawPacket *sprite) {
    /* the font data block also holds the texture table and the assert strings */
    u32 texId;
    u32 flags = sprite->flags;
    Vec3 v[4];
    static const Vec3 initialV0 = {0.0f, 0.0f, 0.0f};
    static const Vec3 initialV1 = {0.0f, 0.0f, 0.0f};
    static const Vec3 initialV2 = {0.0f, 0.0f, 0.0f};
    static const Vec3 initialV3 = {0.0f, 0.0f, 0.0f};
    FontColor addColor;
    FontColor color;
    u32 image;
    f32 x;
    f32 y;
    f32 z;
    f32 width;
    f32 height;
    f32 u0;
    f32 u1;
    f32 v0;
    f32 v1;
    f64 half;

    v[0] = initialV0;
    v[1] = initialV1;
    v[2] = initialV2;
    v[3] = initialV3;
    sprite_set_projection(flags & SPRITE_PERSPECTIVE);
    image = sprite->image;
    z = -sprite->z;
{
    FontInfo *font;
    font = &font_table[(image >> 16) & 0xFF];
    texId = image & 0xFFFF;
    x = sprite->x;
    width = font->width;
    y = sprite->y;
    height = font->height;
}

    switch (sprite->flags & 3) {
    case 1:
    default:
        v[0].x = v[2].x = 0.0f;
        v[1].x = v[3].x = width;
        break;
    case 2:
        half = 0.5;
        v[0].x = v[2].x = -width * half;
        v[1].x = v[3].x = width * half;
        break;
    case 3:
        v[0].x = v[2].x = -width;
        v[1].x = v[3].x = 0.0f;
        break;
    }

    switch ((sprite->flags >> 2) & 3) {
    case 1:
    default:
        v[0].y = v[1].y = 0.0f;
        v[2].y = v[3].y = height;
        break;
    case 2:
        half = 0.5;
        v[0].y = v[1].y = -height * half;
        v[2].y = v[3].y = height * half;
        break;
    case 3:
        v[0].y = v[1].y = -height;
        v[2].y = v[3].y = 0.0f;
        break;
    }

    SPRITE_PLACE(sprite, width)
    if ((sprite->flags & SPRITE_WIDE_ANCHOR) && (screen_get_mode() == SCREEN_WIDE || screen_get_mode() == SCREEN_LETTERBOX)) {
        mathutil_mtxA_from_translate_xyz(sprite->wide_anchor_x, 0.0f, 0.0f);
        mathutil_mtxA_scale_xyz(SPRITE_WIDE_SCALE, 1.0f, 1.0f);
        mathutil_mtxA_translate_x(-sprite->wide_anchor_x);
        mathutil_mtxA_translate_xyz(x, y, 0.0f);
    } else {
        mathutil_mtxA_from_translate_xyz(x, y, 0.0f);
    }
    mathutil_mtxA_rotate_z((s16)-sprite->rotation_z);
    mathutil_mtxA_scale_xyz(sprite->scale_x, sprite->scale_y, 1.0f);
    mathutil_mtxA_tf_point(&v[0], &v[0]);
    mathutil_mtxA_tf_point(&v[1], &v[1]);
    mathutil_mtxA_tf_point(&v[2], &v[2]);
    mathutil_mtxA_tf_point(&v[3], &v[3]);
    font_apply_style(sprite, (void *)v);
    gx_cache_load_tex_obj(&font_glyph_tex_objs[texId], GX_TEXMAP0);

    if (sprite->flags & SPRITE_FULL_COLOR) {
        color.r = sprite->color.r;
        color.g = sprite->color.g;
        color.b = sprite->color.b;
        color.a = 255.0f * sprite->alpha;
        GXSetTevColor(GX_TEVREG0, color);
        GXSetTevColor(GX_TEVREG1, sprite->color_add);
    } else {
        color.r = 0;
        color.g = 0;
        color.b = 0;
        color.a = 255.0f * sprite->alpha;
        addColor.r = sprite->color.r + sprite->color_add.r;
        addColor.g = sprite->color.g + sprite->color_add.g;
        addColor.b = sprite->color.b + sprite->color_add.b;
        addColor.a = 0;
        GXSetTevColor(GX_TEVREG0, color);
        GXSetTevColor(GX_TEVREG1, addColor);
    }

    u0 = sprite->u0;
    u1 = sprite->u1;
    v0 = sprite->v0;
    v1 = sprite->v1;
    if (sprite->flags & SPRITE_CALLBACK) {
        if (sprite->vertex_callback != NULL) {
            sprite->vertex_callback(sprite, (FontVertex *)v);
        } else {
            OSPanic("font.c", FONT_LINE(740, 739, 815), "TEXSprPut_Sub : No registration of CALL_BACK.\n");
        }
    }

    GXBegin(GX_QUADS, GX_VTXFMT7, 4);
    GXPosition3f32(v[0].x, v[0].y, z);
    GXTexCoord2f32(u0, v0);
    GXPosition3f32(v[1].x, v[1].y, z);
    GXTexCoord2f32(u1, v0);
    GXPosition3f32(v[3].x, v[3].y, z);
    GXTexCoord2f32(u1, v1);
    GXPosition3f32(v[2].x, v[2].y, z);
    GXTexCoord2f32(u0, v1);

    if (sprite->flags & SPRITE_CALLBACK) {
        sprite_setup_gx();
        gx_cache_set_scissor(0, 0, screen_get_fb_width(), screen_get_xfb_height());
    }
}

void font_apply_style(const FontDrawPacket *params, f32 out[4][3])
{
    f32 gain_x = 1.0f + params->scale_x;
    f32 gain_y = 1.0f + params->scale_y;
    s32 index = (s8)(params->image >> 24);
    if (index) {
        const f32 *row = font_style_shapes[index];
        out[0][0] += 0.5 * row[0] * gain_x;
        out[0][1] += 0.5 * row[1] * gain_y;
        out[1][0] += 0.5 * row[2] * gain_x;
        out[1][1] += 0.5 * row[3] * gain_y;
        out[2][0] += 0.5 * row[4] * gain_x;
        out[2][1] += 0.5 * row[5] * gain_y;
        out[3][0] += 0.5 * row[6] * gain_x;
        out[3][1] += 0.5 * row[7] * gain_y;
    }
}

static const FontColor font_color_white = {0xFF, 0xFF, 0xFF, 0xFF};
static const FontColor font_color_clear = {0x00, 0x00, 0x00, 0x00};

void font_reset(void) {
    font_state.font = FONT_ASC_24x24;
    font_state.color = font_color_white;
    font_state.color_add = font_color_clear;
    font_state.rotation = 0;
    font_state.z = 0.05f;
    font_state.scale_x = 1.0f;
    font_state.scale_y = 1.0f;
    font_state.space_scale = 1.0f;
    font_state.alpha = 1.0f;
    font_state.flags = 0;
    font_state.align = TEXT_LEFT;
    font_state.width = 0;
    font_state.shadow_x = 2;
    font_state.shadow_y = 2;
    font_state.shadow_alpha = 0.75f;
    font_state.style = 0;
    font_state.spacing = 0.0f;
    font_state.line_spacing = 0.0f;
    font_state.buffered = 1;
    font_state.viewport_relative = 0;
    font_state.vertex_callback = 0;
    font_state.vertex_callback_param = 0.0f;
    font_state.skip_draw_setup = 0;
    font_state.clip_enabled = 0;
    font_state.clip_x = 0;
    font_state.clip_y = 0;
    font_state.clip_width = 640;
    font_state.clip_height = 480;
    font_state.anchor = 5;
}

void font_set_buffered(u8 value) {
    font_state.buffered = value;
}

void font_set_type(s16 index) {
    font_state.font = index;
    font_set_scale(1.0f, 1.0f);
}

void font_set_color(FontColor value) {
    font_state.color = value;
}

void font_set_add_color(FontColor value) {
    font_state.color_add = value;
}

void font_set_rotation(int value) {
    font_state.rotation = value;
}

void font_set_z(f32 value) {
    font_state.z = value;
}

void font_set_scale(f32 scale_x, f32 scale_y) {
    FontInfo *font = &font_table[font_state.font];

    // Scale both font dimensions using the active font's metrics.
    font_state.scale_x = scale_x * font->scale;
    font_state.scale_y = scale_y * font->scale;
}

void font_set_space_scale(f32 value) {
    font_state.space_scale = value;
}

void font_set_alpha(f32 value) {
    font_state.alpha = value;
}

void font_enable_flags(u32 value) {
    font_state.flags |= value;
}

void font_set_align(int value) {
    font_state.align = value;
}

void font_set_shadow(u16 offset_x, u16 offset_y, f32 alpha) {
    font_state.shadow_x = offset_x;
    font_state.flags |= FONT_SHADOW;
    font_state.shadow_y = offset_y;
    font_state.shadow_alpha = alpha;
}

void font_enable_shadow(void) {
    font_state.flags |= FONT_SHADOW;
}

void font_disable_shadow(void) {
    font_state.flags &= ~FONT_SHADOW;
}

void font_enable_uppercase(void) {
    font_state.flags |= FONT_UPPERCASE;
}

void font_disable_uppercase(void) {
    font_state.flags &= ~FONT_UPPERCASE;
}

void font_set_style(u8 value) {
    font_state.style = value;
}

void font_set_spacing(f32 spacing, f32 line_spacing) {
    font_state.spacing = spacing;
    font_state.line_spacing = line_spacing;
}

// Set the position in units of the glyph cell.

void font_set_pos_in_cells(f32 column, f32 row) {
    FontInfo *entry;
    s16 index;
    f32 pos_x;
    f32 pos_y;

    index = font_state.font;
    entry = &font_table[index];
    pos_x = entry->scale * (column * entry->width);
    pos_y = entry->scale * (row * entry->height);
    font_state.x = pos_x;
    font_state.home_x = pos_x;
    font_state.y = pos_y;
}

// Store the two font coordinates in the shared state.

void font_set_pos(f32 x, f32 y) {
    font_state.x = x;
    font_state.home_x = x;
    font_state.y = y;
}

void font_set_pos_and_home_x(f32 x, f32 y, f32 home_x) {
    font_state.home_x = home_x;
    font_state.x = x;
    font_state.y = y;
}

void font_set_viewport_relative(u8 value) {
    font_state.viewport_relative = value;
}

// Store the supplied value in the font state used by subsequent rendering.

void font_set_vertex_callback(FontVertexCallback callback) {
    font_state.vertex_callback = callback;
}

void font_set_vertex_callback_param(f32 value) {
    font_state.vertex_callback_param = value;
}

void font_set_skip_draw_setup(u8 value) {
    font_state.skip_draw_setup = value;
}

void font_set_clip_enabled(u8 value) {
    font_state.clip_enabled = value;
}

void font_set_clip_rect(s16 x, s16 y, s16 width, s16 height) {
    font_state.clip_x = x;
    font_state.clip_y = y;
    font_state.clip_width = width;
    font_state.clip_height = height;
}

u32 font_ascii_to_sjis(u32 code) {
    if ((u16)code >= 'A' && (u16)code <= 'Z') {
        return code + 0x821F;
    }
    if ((u16)code >= 'a' && (u16)code <= 'z') {
        return code + 0x8220;
    }
    if ((u16)code >= '0' && (u16)code <= '9') {
        return code + 0x821F;
    }

    switch ((u8)code) {
    case '!':
        return 0x8149;
    case '"':
        return 0x8168;
    case '#':
        return 0x8194;
    case '$':
        return 0x8190;
    case '%':
        return 0x8193;
    case '&':
        return 0x8195;
    case '\'':
        return 0x8166;
    case '(':
        return 0x8169;
    case ')':
        return 0x816A;
    case '*':
        return 0x8196;
    case '+':
        return 0x817B;
    case ',':
        return 0x8143;
    case '-':
        return 0x817C;
    case '.':
        return 0x8144;
    case '/':
        return 0x815E;
    case ':':
        return 0x8146;
    case ';':
        return 0x8147;
    case '<':
        return 0x8171;
    case '=':
        return 0x8181;
    case '>':
        return 0x8172;
    case '?':
        return 0x8148;
    case '@':
        return 0x8197;
    case '[':
        if (font_furigana_markup == 0) {
            return 0x816D;
        }
        break;
    case '\\':
        return 0x815F;
    case ']':
        if (font_furigana_markup == 0) {
            return 0x816E;
        }
        break;
    case '^':
        return 0x814F;
    case '_':
        return 0x8151;
    case '`':
        return 0x8165;
    case '{':
        return 0x816F;
    case '|':
        return 0x8162;
    case '}':
        return 0x8170;
    case '~':
        return 0x8160;
    }

    return code;
}

s32 font_parse_char_code(const u8 *value) {
    s32 result;
    s32 i;
    s32 shift;
    const u8 *p;

    if (value[0] != 'c') {
        return value[0];
    }
    if (value[1] != '0') {
        return value[0];
    }
    p = value + 2;
    if (value[2] != 'x') {
        return value[0];
    }
    result = 0;
    shift = 12;
    for (i = 0; i < 4; i++) {
        switch (p[i + 1]) {
        case '0':
            break;
        case '1':
            result = (result | (1 << shift)) & 0xFFFF;
            break;
        case '2':
            result = (result | (2 << shift)) & 0xFFFF;
            break;
        case '3':
            result = (result | (3 << shift)) & 0xFFFF;
            break;
        case '4':
            result = (result | (4 << shift)) & 0xFFFF;
            break;
        case '5':
            result = (result | (5 << shift)) & 0xFFFF;
            break;
        case '6':
            result = (result | (6 << shift)) & 0xFFFF;
            break;
        case '7':
            result = (result | (7 << shift)) & 0xFFFF;
            break;
        case '8':
            result = (result | (8 << shift)) & 0xFFFF;
            break;
        case '9':
            result = (result | (9 << shift)) & 0xFFFF;
            break;
        case 'a':
            result = (result | (10 << shift)) & 0xFFFF;
            break;
        case 'b':
            result = (result | (11 << shift)) & 0xFFFF;
            break;
        case 'c':
            result = (result | (12 << shift)) & 0xFFFF;
            break;
        case 'd':
            result = (result | (13 << shift)) & 0xFFFF;
            break;
        case 'e':
            result = (result | (14 << shift)) & 0xFFFF;
            break;
        case 'f':
            result = (result | (15 << shift)) & 0xFFFF;
            break;
        default:
            break;
        }
        shift -= 4;
    }
    return result;
}

/* The tag's digits are 0xRRGGBBAA in a word; FontColor has the four as bytes in that order. */
#ifdef __MWERKS__
#define FONT_TAG_COLOR(word) (*(FontColor *)&(word))
#else
#define FONT_TAG_COLOR(word) ((FontColor){(word) >> 24, (word) >> 16, (word) >> 8, (word)})
#endif

/* Reads a format tag of the form "/x..." at the start of `text`, applies it to `state`, and returns its length, or
 * 0 when there is none. */
s32 font_parse_tag(u8 *text, FontState *state) {
    u32 hex_value;
    u32 tag_char;
    s32 i;
    s32 shift;
    s32 mode;
    u8 *p;
    s32 n;
    s32 ret;

    hex_value = 0;
    if (text[0] != 0x2F) {
        return 0;
    }
    tag_char = text[1];
    if (tag_char == 0x62 || tag_char == 0x6F) {
        mode = ((0x62 - tag_char) | (tag_char - 0x62)) >> 31;
        p = text + 2;
        if (text[2] != 0x63) {
            return 0;
        }
        if (p[7] != 0x2F) {
            return 0;
        }
        n = 3;
        shift = 0x1C;
        ret = 9;
    } else if (tag_char == 0x74) {
        p = text + 2;
        if (text[2] != 0x72) {
            return 0;
        }
        if (p[3] != 0x2F) {
            return 0;
        }
        mode = 2;
        n = 1;
        shift = 4;
        ret = 5;
    } else {
        return 0;
    }
    for (i = 0; i < n * 2; i++, shift -= 4) {
        switch (p[i + 1]) {
        case 0x30:
            break;
        case 0x31:
            hex_value |= 1 << shift;
            break;
        case 0x32:
            hex_value |= 2 << shift;
            break;
        case 0x33:
            hex_value |= 3 << shift;
            break;
        case 0x34:
            hex_value |= 4 << shift;
            break;
        case 0x35:
            hex_value |= 5 << shift;
            break;
        case 0x36:
            hex_value |= 6 << shift;
            break;
        case 0x37:
            hex_value |= 7 << shift;
            break;
        case 0x38:
            hex_value |= 8 << shift;
            break;
        case 0x39:
            hex_value |= 9 << shift;
            break;
        case 0x61:
            hex_value |= 0xA << shift;
            break;
        case 0x41:
            hex_value |= 0xA << shift;
            break;
        case 0x62:
            hex_value |= 0xB << shift;
            break;
        case 0x42:
            hex_value |= 0xB << shift;
            break;
        case 0x63:
            hex_value |= 0xC << shift;
            break;
        case 0x43:
            hex_value |= 0xC << shift;
            break;
        case 0x64:
            hex_value |= 0xD << shift;
            break;
        case 0x44:
            hex_value |= 0xD << shift;
            break;
        case 0x65:
            hex_value |= 0xE << shift;
            break;
        case 0x45:
            hex_value |= 0xE << shift;
            break;
        case 0x66:
            hex_value |= 0xF << shift;
            break;
        case 0x46:
            hex_value |= 0xF << shift;
            break;
        }
    }
    switch (mode) {
    case 0:
        if (state != NULL) {
            state->color = FONT_TAG_COLOR(hex_value);
        }
        break;
    case 1:
        if (state != NULL) {
            state->color_add = FONT_TAG_COLOR(hex_value);
        }
        break;
    case 2:
        if (state != NULL) {
            state->alpha = hex_value / 255.0f;
        }
        break;
    }
    return ret;
}

/* The x advance of one character: the letter spacing plus its scaled width. adv is the result of font_get_char_advance. */
static f32 font_advance(const FontState *state, u32 adv) {
    return state->spacing + (s32)(adv & 0xFFFF) * state->scale_x;
}

/* The advance of character c: the font width, scaled for a space; with flag bit 31 the entry of c in the
 * spacing table of the current font, as (x << 16) | width. */
u32 font_get_char_advance(u32 c, FontState *state, const FontInfo *font) {
#if VERSION == VERSION_JPN
    static const FontKern font_kern_asc_24x24[] = {
        {" ", 0, 13}, {"'", 7, 13}, {"\201A", 1, 11}, {"\201B", 1, 12}, {"\201C", 2, 7}, {"\201D", 2, 7},
        {"\201E", 8, 9}, {"\201L", 8, 9}, {"\201e", 16, 8}, {"\201f", 1, 8}, {"\201g", 13, 11}, {"\201h", 1, 11},
        {"\202\201", 5, 16}, {"\202\202", 5, 15}, {"\202\203", 5, 15}, {"\202\204", 4, 16}, {"\202\205", 5, 15}, {"\202\206", 7, 11},
        {"\202\207", 4, 16}, {"\202\210", 5, 15}, {"\202\211", 9, 7}, {"\202\212", 6, 10}, {"\202\213", 6, 15}, {"\202\214", 9, 7},
        {"\202\215", 2, 20}, {"\202\216", 5, 15}, {"\202\217", 4, 16}, {"\202\220", 5, 15}, {"\202\221", 4, 16}, {"\202\222", 7, 11},
        {"\202\223", 5, 14}, {"\202\224", 7, 11}, {"\202\225", 5, 15}, {"\202\226", 5, 15}, {"\202\227", 2, 21}, {"\202\230", 5, 15},
        {"\202\231", 5, 15}, {"\202\232", 5, 15}, {"\202`", 3, 19}, {"\202a", 5, 16}, {"\202b", 3, 18}, {"\202c", 4, 18},
        {"\202d", 5, 16}, {"\202e", 5, 15}, {"\202f", 3, 18}, {"\202g", 4, 17}, {"\202h", 9, 7}, {"\202i", 5, 12},
        {"\202j", 5, 17}, {"\202k", 6, 14}, {"\202l", 2, 20}, {"\202m", 4, 17}, {"\202n", 3, 19}, {"\202o", 5, 16},
        {"\202p", 3, 19}, {"\202q", 5, 17}, {"\202r", 4, 17}, {"\202s", 4, 17}, {"\202t", 4, 17}, {"\202u", 3, 19},
        {"\202v", 1, 23}, {"\202w", 3, 18}, {"\202x", 4, 17}, {"\202y", 4, 16}, {"", 0, 0},
    };
#elif VERSION == VERSION_PAL
    /* GFZP01 adds '!', the Shift-JIS marks 0x8149/0x8146 and the Latin-1 letters and signs. */
    static const FontKern font_kern_asc_24x24[] = {
        {" ", 0, 13}, {"'", 7, 13}, {"!", 8, 12}, {"\201A", 1, 11}, {"\201B", 1, 12}, {"\201C", 2, 7},
        {"\201D", 2, 7}, {"\201E", 8, 9}, {"\201L", 8, 9}, {"\201e", 16, 8}, {"\201f", 1, 8}, {"\201g", 13, 11},
        {"\201h", 1, 11}, {"\201j", 1, 10}, {"\201i", 12, 10}, {"\201|", 6, 14}, {"\201I", 8, 12}, {"\201F", 8, 12},
        {"\241", 3, 7}, {"\242", 1, 14}, {"\243", 2, 16}, {"\244", 1, 14}, {"\245", 1, 16}, {"\246", 3, 6},
        {"\251", 1, 18}, {"\252", 1, 10}, {"\253", 2, 14}, {"\254", 1, 14}, {"\255", 1, 13}, {"\256", 1, 18},
        {"\257", 2, 11}, {"\262", 1, 11}, {"\263", 1, 11}, {"\265", 2, 14}, {"\267", 3, 7}, {"\270", 3, 9},
        {"\271", 2, 8}, {"\272", 1, 10}, {"\273", 2, 14}, {"\274", 1, 18}, {"\275", 2, 18}, {"\276", 2, 18},
        {"\277", 2, 15}, {"\300", 1, 17}, {"\301", 1, 17}, {"\302", 1, 17}, {"\303", 1, 17}, {"\304", 1, 17},
        {"\305", 1, 17}, {"\306", 1, 20}, {"\307", 1, 17}, {"\310", 2, 15}, {"\311", 2, 15}, {"\312", 2, 15},
        {"\313", 2, 15}, {"\314", 1, 10}, {"\315", 1, 10}, {"\316", 1, 10}, {"\317", 1, 10}, {"\320", 1, 18},
        {"\321", 2, 16}, {"\322", 2, 17}, {"\323", 2, 17}, {"\324", 2, 17}, {"\325", 2, 17}, {"\326", 2, 17},
        {"\330", 2, 17}, {"\331", 2, 16}, {"\332", 2, 16}, {"\333", 2, 16}, {"\334", 2, 16}, {"\335", 1, 16},
        {"\336", 2, 15}, {"\337", 2, 13}, {"\340", 1, 15}, {"\341", 1, 15}, {"\342", 1, 15}, {"\343", 1, 15},
        {"\344", 1, 15}, {"\345", 1, 15}, {"\346", 1, 20}, {"\347", 1, 14}, {"\350", 1, 15}, {"\351", 1, 15},
        {"\352", 1, 15}, {"\353", 1, 15}, {"\354", 1, 9}, {"\355", 1, 10}, {"\356", 1, 9}, {"\357", 1, 10},
        {"\360", 2, 14}, {"\361", 2, 14}, {"\362", 1, 15}, {"\363", 1, 15}, {"\364", 1, 15}, {"\365", 1, 15},
        {"\366", 1, 15}, {"\370", 1, 15}, {"\371", 2, 14}, {"\372", 2, 14}, {"\373", 2, 14}, {"\374", 2, 14},
        {"\375", 1, 14}, {"\376", 2, 14}, {"\377", 1, 14}, {"\202\201", 5, 15}, {"\202\202", 5, 15}, {"\202\203", 5, 15},
        {"\202\204", 4, 16}, {"\202\205", 5, 15}, {"\202\206", 7, 11}, {"\202\207", 4, 16}, {"\202\210", 5, 15}, {"\202\211", 9, 7},
        {"\202\212", 6, 10}, {"\202\213", 6, 15}, {"\202\214", 9, 7}, {"\202\215", 3, 20}, {"\202\216", 5, 15}, {"\202\217", 4, 16},
        {"\202\220", 5, 15}, {"\202\221", 4, 16}, {"\202\222", 7, 11}, {"\202\223", 5, 14}, {"\202\224", 7, 11}, {"\202\225", 5, 15},
        {"\202\226", 5, 15}, {"\202\227", 2, 21}, {"\202\230", 5, 15}, {"\202\231", 5, 15}, {"\202\232", 5, 15}, {"\202`", 4, 17},
        {"\202a", 5, 16}, {"\202b", 4, 17}, {"\202c", 4, 18}, {"\202d", 5, 15}, {"\202e", 5, 15}, {"\202f", 4, 17},
        {"\202g", 4, 17}, {"\202h", 9, 7}, {"\202i", 5, 12}, {"\202j", 5, 17}, {"\202k", 6, 14}, {"\202l", 2, 20},
        {"\202m", 4, 17}, {"\202n", 4, 18}, {"\202o", 5, 16}, {"\202p", 4, 18}, {"\202q", 5, 16}, {"\202r", 6, 15},
        {"\202s", 6, 14}, {"\202t", 4, 17}, {"\202u", 5, 17}, {"\202v", 1, 23}, {"\202w", 3, 18}, {"\202x", 4, 17},
        {"\202y", 4, 16}, {"", 0, 0},
    };
#else
    static const FontKern font_kern_asc_24x24[] = {
        {" ", 0, 13}, {"'", 7, 13}, {"\201A", 1, 11}, {"\201B", 1, 12}, {"\201C", 2, 7}, {"\201D", 2, 7},
        {"\201E", 8, 9}, {"\201L", 8, 9}, {"\201e", 16, 8}, {"\201f", 1, 8}, {"\201g", 13, 11}, {"\201h", 1, 11},
        {"\201j", 1, 10}, {"\201i", 12, 10}, {"\201|", 6, 14}, {"\202\201", 5, 15}, {"\202\202", 5, 15}, {"\202\203", 5, 15},
        {"\202\204", 4, 16}, {"\202\205", 5, 15}, {"\202\206", 7, 11}, {"\202\207", 4, 16}, {"\202\210", 5, 15}, {"\202\211", 9, 7},
        {"\202\212", 6, 10}, {"\202\213", 6, 15}, {"\202\214", 9, 7}, {"\202\215", 3, 20}, {"\202\216", 5, 15}, {"\202\217", 4, 16},
        {"\202\220", 5, 15}, {"\202\221", 4, 16}, {"\202\222", 7, 11}, {"\202\223", 5, 14}, {"\202\224", 7, 11}, {"\202\225", 5, 15},
        {"\202\226", 5, 15}, {"\202\227", 2, 21}, {"\202\230", 5, 15}, {"\202\231", 5, 15}, {"\202\232", 5, 15}, {"\202`", 4, 17},
        {"\202a", 5, 16}, {"\202b", 4, 17}, {"\202c", 4, 18}, {"\202d", 5, 15}, {"\202e", 5, 15}, {"\202f", 4, 17},
        {"\202g", 4, 17}, {"\202h", 9, 7}, {"\202i", 5, 12}, {"\202j", 5, 17}, {"\202k", 6, 14}, {"\202l", 2, 20},
        {"\202m", 4, 17}, {"\202n", 4, 18}, {"\202o", 5, 16}, {"\202p", 4, 18}, {"\202q", 5, 16}, {"\202r", 6, 15},
        {"\202s", 6, 14}, {"\202t", 4, 17}, {"\202u", 5, 17}, {"\202v", 1, 23}, {"\202w", 3, 18}, {"\202x", 4, 17},
        {"\202y", 4, 16}, {"", 0, 0},
    };
#endif
    static const FontKern font_kern_rac_asc_time_num[] = {
        {"0", 0, 22}, {"1", 0, 22}, {"2", 0, 22}, {"3", 0, 22}, {"4", 0, 22}, {"5", 0, 22},
        {"6", 0, 22}, {"7", 0, 22}, {"8", 0, 22}, {"9", 0, 22}, {":", 0, 22}, {";", 0, 22},
        {"<", 0, 9}, {"=", 0, 13}, {"", 0, 0},
    };
    static const FontKern font_kern_res_asc_time_num[] = {
        {"0", 0, 22}, {"1", 0, 22}, {"2", 0, 22}, {"3", 0, 22}, {"4", 0, 22}, {"5", 0, 22},
        {"6", 0, 22}, {"7", 0, 22}, {"8", 0, 22}, {"9", 0, 22}, {":", 0, 22}, {";", 0, 22},
        {"<", 0, 9}, {"=", 0, 13}, {"", 0, 0},
    };
    static const FontKern font_kern_sel_name_asc[] = {
        {"A", 1, 14}, {"B", 2, 12}, {"C", 2, 12}, {"D", 2, 12}, {"E", 2, 12}, {"F", 2, 12},
        {"G", 2, 12}, {"H", 1, 14}, {"I", 4, 8}, {"J", 2, 12}, {"K", 1, 14}, {"L", 2, 12},
        {"M", 1, 14}, {"N", 1, 14}, {"O", 2, 12}, {"P", 2, 12}, {"Q", 2, 12}, {"R", 2, 12},
        {"S", 2, 12}, {"T", 2, 12}, {"U", 1, 14}, {"V", 1, 14}, {"W", 1, 14}, {"X", 1, 14},
        {"Y", 1, 14}, {"Z", 2, 12}, {"", 0, 0},
    };
    static const FontKern font_kern_resgc_plate_asc[] = {
        {"A", 0, 25}, {"B", 0, 23}, {"C", 0, 23}, {"D", 0, 23}, {"E", 0, 18}, {"F", 0, 17},
        {"G", 0, 23}, {"H", 0, 23}, {"I", 0, 11}, {"J", 0, 15}, {"K", 0, 24}, {"L", 0, 17},
        {"M", 0, 29}, {"N", 0, 21}, {"O", 0, 23}, {"P", 0, 21}, {"Q", 0, 23}, {"R", 0, 22},
        {"S", 0, 24}, {"T", 0, 23}, {"U", 0, 23}, {"V", 0, 25}, {"W", 0, 31}, {"X", 0, 24},
        {"Y", 0, 23}, {"Z", 0, 19}, {"", 0, 0},
    };
    static const FontKern font_kern_resgc_plate_asc_s[] = {
        {"A", 0, 11}, {"B", 0, 11}, {"C", 0, 11}, {"D", 0, 11}, {"E", 0, 9}, {"F", 0, 9},
        {"G", 0, 11}, {"H", 0, 11}, {"I", 0, 6}, {"J", 0, 8}, {"K", 0, 11}, {"L", 0, 8},
        {"M", 0, 13}, {"N", 0, 11}, {"O", 0, 11}, {"P", 0, 11}, {"Q", 0, 11}, {"R", 0, 11},
        {"S", 0, 11}, {"T", 0, 11}, {"U", 0, 11}, {"V", 0, 11}, {"W", 0, 15}, {"X", 0, 11},
        {"Y", 0, 11}, {"Z", 0, 9}, {"", 0, 0},
    };
    static const FontKern font_kern_res_asc[] = {
        {"0", 0, 16}, {"1", 0, 16}, {"2", 0, 16}, {"3", 0, 16}, {"4", 0, 16}, {"5", 0, 16},
        {"6", 0, 16}, {"7", 0, 16}, {"8", 0, 16}, {"9", 0, 16}, {":", 0, 8}, {";", 0, 14},
        {"", 0, 0},
    };
    static const FontKern font_kern_res_name_asc[] = {
        {",", 0, 13}, {"-", 0, 13}, {".", 0, 13}, {"/", 0, 13}, {"0", 0, 13}, {"1", 0, 13},
        {"2", 0, 13}, {"3", 0, 13}, {"4", 0, 13}, {"5", 0, 13}, {"6", 0, 13}, {"7", 0, 13},
        {"8", 0, 13}, {"9", 0, 13}, {":", 0, 13}, {";", 0, 13}, {"[", 0, 13}, {"]", 0, 13},
        {"_", 0, 13}, {"?", 0, 13}, {" ", 0, 13}, {"A", 0, 13}, {"B", 0, 13}, {"C", 0, 13},
        {"D", 0, 13}, {"E", 0, 13}, {"F", 0, 13}, {"G", 0, 13}, {"H", 0, 13}, {"I", 0, 6},
        {"J", 0, 13}, {"K", 0, 13}, {"L", 0, 13}, {"M", 0, 15}, {"N", 0, 13}, {"O", 0, 13},
        {"P", 0, 13}, {"Q", 0, 13}, {"R", 0, 13}, {"S", 0, 13}, {"T", 0, 13}, {"U", 0, 13},
        {"V", 0, 13}, {"W", 0, 15}, {"X", 0, 13}, {"Y", 0, 13}, {"Z", 0, 13}, {"[", 0, 5},
        {"", 0, 0},
    };
    static const FontKern font_kern_res_name_asc_s[] = {
        {",", 0, 9}, {"-", 0, 9}, {".", 0, 9}, {"/", 0, 9}, {"0", 0, 9}, {"1", 0, 9},
        {"2", 0, 9}, {"3", 0, 9}, {"4", 0, 9}, {"5", 0, 9}, {"6", 0, 9}, {"7", 0, 9},
        {"8", 0, 9}, {"9", 0, 9}, {":", 0, 9}, {";", 0, 9}, {"[", 0, 9}, {"]", 0, 9},
        {"_", 0, 9}, {"?", 0, 9}, {" ", 0, 9}, {"A", 0, 9}, {"B", 0, 9}, {"C", 0, 9},
        {"D", 0, 9}, {"E", 0, 9}, {"F", 0, 9}, {"G", 0, 9}, {"H", 0, 9}, {"I", 0, 5},
        {"J", 0, 9}, {"K", 0, 9}, {"L", 0, 9}, {"M", 0, 11}, {"N", 0, 9}, {"O", 0, 9},
        {"P", 0, 9}, {"Q", 0, 9}, {"R", 0, 9}, {"S", 0, 9}, {"T", 0, 9}, {"U", 0, 9},
        {"V", 0, 9}, {"W", 0, 11}, {"X", 0, 9}, {"Y", 0, 9}, {"Z", 0, 9}, {"", 0, 0},
    };
    static const FontKern font_kern_resac_num[] = {
        {"0", 0, 25}, {"1", 0, 25}, {"2", 0, 25}, {"3", 0, 25}, {"4", 0, 25}, {"5", 0, 25},
        {"6", 0, 25}, {"7", 0, 25}, {"8", 0, 25}, {"9", 0, 25}, {":", -3, 7}, {";", -3, 5},
        {"<", -3, 9}, {"", 0, 0},
    };
    static const FontKern font_kern_selac_data_num[] = {
        {"0", 0, 17}, {"1", 0, 17}, {"2", 0, 17}, {"3", 0, 17}, {"4", 0, 17}, {"5", 0, 17},
        {"6", 0, 17}, {"7", 0, 17}, {"8", 0, 17}, {"9", 0, 17}, {":", -2, 5}, {";", -2, 3},
        {"<", -2, 6}, {"", 0, 0},
    };
    static const FontKern font_kern_view_num[] = {
        {"0", 0, 26}, {"1", 0, 26}, {"2", 0, 26}, {"3", 0, 26}, {"4", 0, 26}, {"5", 0, 26},
        {"6", 0, 26}, {"7", 0, 26}, {"8", 0, 26}, {"9", 0, 26}, {":", -3, 12}, {";", -3, 8},
        {"<", -3, 10}, {"", 0, 0},
    };
    static const FontKern font_kern_asc_sel_12x16[] = {
        {" ", 0, 12}, {"!", 0, 2}, {" ", 0, 12}, {" ", 0, 12}, {" ", 0, 12}, {" ", 0, 12},
        {"&", 0, 10}, {"'", 0, 2}, {"(", 0, 4}, {")", 0, 4}, {" ", 0, 12}, {" ", 0, 12},
        {",", 0, 2}, {"-", 0, 6}, {".", 0, 2}, {"/", 0, 6}, {"0", 0, 8}, {"1", 0, 6},
        {"2", 0, 8}, {"3", 0, 8}, {"4", 0, 8}, {"5", 0, 8}, {"6", 0, 8}, {"7", 0, 8},
        {"8", 0, 8}, {"9", 0, 8}, {":", 0, 2}, {";", 0, 2}, {"[", 0, 4}, {"]", 0, 4},
        {"_", 0, 6}, {"?", 0, 6}, {" ", 0, 12}, {"A", 0, 10}, {"B", 0, 8}, {"C", 0, 8},
        {"D", 0, 8}, {"E", 0, 6}, {"F", 0, 6}, {"G", 0, 8}, {"H", 0, 8}, {"I", 0, 6},
        {"J", 0, 6}, {"K", 0, 8}, {"L", 0, 6}, {"M", 0, 8}, {"N", 0, 8}, {"O", 0, 8},
        {"P", 0, 8}, {"Q", 0, 8}, {"R", 0, 8}, {"S", 0, 8}, {"T", 0, 8}, {"U", 0, 8},
        {"V", 0, 10}, {"W", 0, 10}, {"X", 0, 8}, {"Y", 0, 8}, {"Z", 0, 8}, {" ", 0, 12},
        {" ", 0, 12}, {" ", 0, 12}, {" ", 0, 12}, {" ", 0, 12}, {" ", 0, 12}, {"a", 0, 8},
        {"b", 0, 8}, {"c", 0, 8}, {"d", 0, 8}, {"e", 0, 8}, {"f", 0, 6}, {"g", 0, 8},
        {"h", 0, 6}, {"i", 0, 2}, {"j", 0, 4}, {"k", 0, 8}, {"l", 0, 6}, {"m", 0, 10},
        {"n", 0, 8}, {"o", 0, 8}, {"p", 0, 8}, {"q", 0, 8}, {"r", 0, 6}, {"s", 0, 6},
        {"t", 0, 6}, {"u", 0, 6}, {"v", 0, 8}, {"w", 0, 8}, {"x", 0, 8}, {"y", 0, 8},
        {"z", 0, 6}, {"", 0, 0},
    };
    static const FontKern font_kern_asc_sel_24x24[] = {
        {" ", 0, 12}, {"!", 10, 4}, {" ", 0, 24}, {" ", 0, 24}, {" ", 0, 24}, {" ", 0, 24},
        {"&", 4, 16}, {"'", FONT_P(0, 9), 6}, {"(", 8, 8}, {")", 8, 8}, {" ", 0, 24}, {" ", 0, 24},
        {",", 9, 6}, {"-", 5, 14}, {".", 10, 4}, {"/", 5, 14}, {"0", 4, 16}, {"1", 7, 10},
        {"2", 3, 18}, {"3", 4, 16}, {"4", 3, 18}, {"5", 4, 16}, {"6", 4, 16}, {"7", 4, 16},
        {"8", 4, 16}, {"9", 4, 16}, {" ", 10, 4}, {" ", 10, 4}, {" ", 9, 6}, {" ", 9, 6},
        {" ", 5, 14}, {" ", 4, 16}, {" ", 4, 16}, {"A", 1, 22}, {"B", 2, 20}, {"C", 3, 18},
        {"D", 2, 20}, {"E", 3, 18}, {"F", 3, 18}, {"G", 2, 20}, {"H", 1, 22}, {"I", 7, 10},
        {"J", 2, 20}, {"K", 1, 22}, {"L", 3, 18}, {"M", 1, 22}, {"N", 1, 22}, {"O", 3, 18},
        {"P", 2, 20}, {"Q", 2, 20}, {"R", 1, 22}, {"S", 4, 16}, {"T", 3, 18}, {"U", 1, 22},
        {"V", 1, 22}, {"W", 1, 22}, {"X", 1, 22}, {"Y", 1, 22}, {"Z", 3, 18}, {" ", 3, 18},
        {" ", 0, 24}, {" ", 0, 24}, {" ", 0, 24}, {" ", 0, 24}, {" ", 0, 24}, {"a", 3, 18},
        {"b", 3, 18}, {"c", 5, 14}, {"d", 3, 18}, {"e", 5, 14}, {"f", 5, 14}, {"g", 4, 16},
        {"h", 2, 20}, {"i", 8, 8}, {"j", 7, 10}, {"k", 3, 18}, {"l", 8, 8}, {"m", 1, 22},
        {"n", 2, 20}, {"o", 4, 16}, {"p", 3, 18}, {"q", 3, 18}, {"r", 4, 16}, {"s", 6, 14},
        {"t", 6, 12}, {"u", 2, 20}, {"v", 3, 18}, {"w", 1, 22}, {"x", 2, 20}, {"y", 2, 20},
        {"z", 5, 14},
#if VERSION == VERSION_PAL
        {" ", 0, 24}, {" ", 0, 24},
#endif
        {"", 0, 0},
    };
    static const FontKern font_kern_asc_18x18[] = {
        {" ", 0, 18}, {"!", 6, 6}, {" ", 0, 18}, {" ", 0, 18}, {" ", 0, 18}, {" ", 0, 18},
        {"&", 1, 15}, {"'", 6, 6}, {"(", 6, 6}, {")", 6, 6}, {" ", 0, 18}, {"+", 3, 12},
        {",", 0, 18}, {"-", 3, 12}, {".", 0, 14}, {"/", 5, 8}, {"0", 1, 16}, {"1", 6, 6},
        {"2", 1, 16}, {"3", 1, 16}, {"4", 1, 16}, {"5", 1, 16}, {"6", 1, 16}, {"7", 1, 16},
        {"8", 1, 16}, {"9", 1, 16}, {":", 6, 6}, {";", 6, 6}, {"[", 6, 6}, {"]", 6, 6},
        {"_", 2, 14}, {"?", 1, 16}, {" ", 0, 18}, {"A", 1, 16}, {"B", 1, 16}, {"C", 1, 16},
        {"D", 1, 16}, {"E", 1, 16}, {"F", 1, 16}, {"G", 1, 16}, {"H", 1, 16}, {"I", 6, 6},
        {"J", 1, 16}, {"K", 1, 16}, {"L", 1, 16}, {"M", 1, 16}, {"N", 1, 16}, {"O", 1, 16},
        {"P", 1, 16}, {"Q", 1, 16}, {"R", 1, 16}, {"S", 1, 16}, {"T", 1, 16}, {"U", 1, 16},
        {"V", 1, 16}, {"W", 1, 16}, {"X", 1, 16}, {"Y", 1, 16}, {"Z", 1, 16}, {" ", 0, 18},
        {" ", 0, 18}, {" ", 0, 18}, {" ", 0, 18}, {" ", 0, 18}, {" ", 0, 18}, {"a", 0, 18},
        {"b", FONT_P(0, 4), FONT_P(18, 10)}, {"c", FONT_J(4, 1), 10}, {"d", 0, 18}, {"e", 0, 18}, {"f", 0, 18}, {"g", 0, 18},
        {"h", 0, 18}, {"i", 6, 6}, {"j", 0, 18}, {"k", 0, 18}, {"l", 0, 18}, {"m", 0, 18},
        {"n", FONT_J(4, 1), 10}, {"o", 0, 18}, {"p", 0, 18}, {"q", 0, 18}, {"r", 0, 18}, {"s", 0, 18},
        {"", 0, 0},
    };
    static const FontKern font_kern_asc_18x18_time[] = {
        {" ", 0, 18}, {"!", 7, 4}, {"\"", 4, 10}, {" ", 0, 18}, {" ", 0, 18}, {" ", 0, 18},
        {"&", 1, 15}, {"'", 6, 8}, {"(", 6, 6}, {")", 6, 6}, {" ", 0, 18}, {"+", 3, 12},
        {",", 0, 18}, {"-", 3, 12}, {".", 0, 14}, {"/", 5, 8}, {"0", 1, 16}, {"1", 1, 16},
        {"2", 1, 16}, {"3", 1, 16}, {"4", 1, 16}, {"5", 1, 16}, {"6", 1, 16}, {"7", 1, 16},
        {"8", 1, 16}, {"9", 1, 16}, {":", 7, 4}, {";", 7, 4}, {"[", 6, 6}, {"]", 6, 6},
        {"_", 2, 14}, {"?", 1, 16}, {" ", 0, 18}, {"A", 1, 16}, {"B", 1, 16}, {"C", 1, 16},
        {"D", 1, 16}, {"E", 1, 16}, {"F", 1, 16}, {"G", 1, 16}, {"H", 1, 16}, {"I", 6, 6},
        {"J", 1, 16}, {"K", 1, 16}, {"L", 1, 16}, {"M", 1, 16}, {"N", 1, 16}, {"O", 1, 16},
        {"P", 1, 16}, {"Q", 1, 16}, {"R", 1, 16}, {"S", 1, 16}, {"T", 1, 16}, {"U", 1, 16},
        {"V", 1, 16}, {"W", 1, 16}, {"X", 1, 16}, {"Y", 1, 16}, {"Z", 1, 16}, {" ", 0, 18},
        {" ", 0, 18}, {" ", 0, 18}, {" ", 0, 18}, {" ", 0, 18}, {" ", 0, 18}, {"a", 0, 18},
        {"b", FONT_P(0, 4), FONT_P(18, 10)}, {"c", FONT_J(4, 1), 10}, {"d", 0, 18}, {"e", 0, 18}, {"f", 0, 18}, {"g", 0, 18},
        {"h", 0, 18}, {"i", 7, 4}, {"j", 0, 18}, {"k", 0, 18}, {"l", 0, 18}, {"m", 0, 18},
        {"n", FONT_J(4, 1), 10}, {"o", 0, 18}, {"p", 0, 18}, {"q", 0, 18}, {"r", 0, 18}, {"s", 0, 18},
        {"", 0, 0},
    };
    const FontKern *entry;
    u32 adv;
    s32 found;
    const u8 *str;
    u8 b;

    adv = font->width;
    if ((u16)c == ' ') {
        return adv * state->space_scale;
    }
    if (!(state->flags & FONT_PROPORTIONAL)) {
        return adv;
    }
    entry = NULL;
    found = 0;
    switch (state->font) {
    case FONT_ASC_18x18: entry = font_kern_asc_18x18; break;
    case FONT_ASC_18x18_TIME: entry = font_kern_asc_18x18_time; break;
    case FONT_ASC_24x24: entry = font_kern_asc_24x24; break;
    case FONT_ASC_SEL_12x16: entry = font_kern_asc_sel_12x16; break;
    case FONT_ASC_SEL_24x24: entry = font_kern_asc_sel_24x24; break;
    case FONT_SEL_NAME_ASC: entry = font_kern_sel_name_asc; break;
    case FONT_RAC_ASC_TIME_NUM: entry = font_kern_rac_asc_time_num; break;
    case FONT_RESGC_PLATE_ASC: entry = font_kern_resgc_plate_asc; break;
    case FONT_RESGC_PLATE_ASC_S: entry = font_kern_resgc_plate_asc_s; break;
    case FONT_RES_ASC: entry = font_kern_res_asc; break;
    case FONT_RES_NAME_ASC: entry = font_kern_res_name_asc; break;
    case FONT_RES_NAME_ASC_S: entry = font_kern_res_name_asc_s; break;
    case FONT_RES_ASC_TIME_NUM: entry = font_kern_res_asc_time_num; break;
    case FONT_RESAC_NUM: entry = font_kern_resac_num; break;
    case FONT_VIEW_NUM: entry = font_kern_view_num; break;
    case FONT_SELAC_DATA_NUM: entry = font_kern_selac_data_num; break;
    }
    if (entry != NULL) {
#if VERSION == VERSION_PAL
        /* GFZP01 looks Latin-1 letters up by their single byte; the 0x86A0 range is the full-width form of them. */
        if ((u16)c >= 0x86A0 && (u16)c <= 0x86FF) {
            c = (u16)(c - 0x8600);
        }
        if ((u16)c >= 0xA0 && (u16)c <= 0xFF) {
            for (; entry->width != 0; entry++) {
                b = entry->glyph[0];
                if (b >= 0xA0 && b == (u16)c) {
                    found = 1;
                    break;
                }
            }
        } else {
            u16 code = c;
            if (code >= 0x80) {
                /* a two-byte character: match both bytes */
                for (; entry->width != 0; entry++) {
                    str = (const u8 *)entry->glyph;
                    if (str[0] >= 0x80 && code == (u16)((str[0] << 8) | str[1])) {
                        found = 1;
                        break;
                    }
                }
            } else {
                for (; entry->width != 0; entry++) {
                    b = entry->glyph[0];
                    if (b <= 0x80 && b == code) {
                        found = 1;
                        break;
                    }
                }
            }
        }
#else
        if ((u16)c > 0x80) {
            /* a two-byte character: match both bytes */
            for (; entry->width != 0; entry++) {
                str = (const u8 *)entry->glyph;
                if (str[0] >= 0x80 && (u16)c == (u16)((str[0] << 8) | str[1])) {
                    found = 1;
                    break;
                }
            }
        } else {
            for (; entry->width != 0; entry++) {
                b = entry->glyph[0];
                if (b <= 0x80 && b == (u16)c) {
                    found = 1;
                    break;
                }
            }
        }
#endif
        if (found) {
            adv = (entry->x << 16) | entry->width;
        }
    }
    return adv;
}

/* REVIEW NOTE: this function is reconstructed. Nothing calls it and the linker strips it (strip_allow.txt).
 * Evidence: its error string (.data 1C39C) names it and prints the character that was not found.
 * Inferred: the body, which is the glyph lookup that font_print open-codes. */
static s32 get_tex_id(FontInfo *font, u16 ch) {
    s32 i;
    u16 *code;

    for (i = 0, code = font->chars; *code != 0; i++, code++) {
        if (*code == ch) {
            return font->char_slots[i];
        }
    }
    OSReport("ARAM FONT SEARCH ERROR at get_tex_id [ch:%d]\n", ch);
    return -1;
}

/* Draws a string with the current font state. GFZP01 reads the Latin-1 letters 0xA0..0xFF as one byte and draws accented
 * ones as a base letter plus an accent sprite. */
void font_print(const char *text) {
    static const FontColor shadow_color = {0, 0, 0, 0};
#if VERSION == VERSION_PAL
    FontDrawPacket pkt;
    FontState saved;
    FontDrawPacket accent_pkt;
    char buf[32];
    FontState *state2;
    FontState *state;
    FontInfo *font;
    s32 first;
    s32 accent_idx;
    FontAccent *accent;
    f32 width;
    f32 spacing;
    f32 x; /* position of the previous glyph; the ruby anchor stays on it when no glyph is drawn */
    f32 y;
    f32 offset;
    f32 advance;
    f32 u;
    f32 v;
    u32 packed_advance;
    u16 *char_entry;
    u16 code;
    u8 ruby_length;
    s16 count;
    s32 glyph;
    s32 row;
    s32 col;
    s32 tag_length;
    u32 base;
    FontInfo *saved_font;
#else
    FontDrawPacket pkt;
    FontState saved;
    char buf[32];
    FontState *state;
    FontInfo *font;
    s32 first;
    FontState *state2;
    u16 *char_entry;
    f32 width;
    f32 spacing;
    f32 x; /* position of the previous glyph; the ruby anchor stays on it when no glyph is drawn */
    f32 y;
#if VERSION != VERSION_JPN
    f32 offset;
    f32 advance;
#endif
    f32 u;
    f32 v;
#if VERSION == VERSION_JPN
    f32 cell_w;
    f32 u_ofs = 0.0f;
#endif
    u32 code;
    u16 ch;
    u32 packed_advance;
    u8 ruby_length;
    s16 count;
    s32 glyph;
    s32 row;
    s32 col;
    s32 tag_length;
    FontInfo *saved_font;
#endif

    char_entry = NULL;
    if (text == NULL && font_null_text_seen[0] == 0) {
        font_null_text_seen[0] = 1;
        return;
    }
    state = &font_state;
    font = &font_table[state->font];
    mem_util_set(&pkt, 0, sizeof(pkt));
    state2 = &font_state;
    pkt.image = font->image;
    pkt.z = state->z;
    pkt.alpha = state->alpha;
    pkt.rotation_z = state->rotation;
    pkt.color = state->color;
    pkt.color_add = state->color_add;
    pkt.flags = state->anchor | (state->flags & ~SPRITE_ANCHOR_MASK);
    if ((s32)pkt.image == -1) {
        pkt.flags |= SPRITE_FONT_GLYPH;
    }
    first = 1;
    switch (state->align & (TEXT_MIDDLE | TEXT_BOTTOM)) {
    case TEXT_TOP:
        break;
    case TEXT_MIDDLE:
        state->y -= font_get_height(text) / 2.0f;
        break;
    case TEXT_BOTTOM:
        state->y -= font_get_height(text);
        break;
    }

    for (; *(const u8 *)text != 0; text++) {
#if VERSION == VERSION_PAL
        accent_idx = 0;
        accent = NULL;
#endif
        if (state->flags & SPRITE_TEXT_Z_STEP) {
            pkt.z += 0.01f;
        }
        if (first) {
            first = 0;
            width = font_get_width(text);
            count = font_get_char_count(text);
            if ((state->align & TEXT_JUSTIFY) && state->width > width) {
                spacing = (state->width - width) / (count - 1);
            } else {
                spacing = 0.0f;
            }
        }
#if VERSION == VERSION_PAL
        code = *(const u8 *)text;
        if (state->flags & FONT_UPPERCASE) {
            code = font_to_upper(code);
        }
        if (code < 0x80) {
            if ((pkt.flags & SPRITE_FONT_GLYPH) && code != '\n' && code != ' ' &&
                (font_furigana_markup == 0 || (code != '[' && code != ']'))) {
                code = font_parse_char_code((const u8 *)text);
                if (code >= 0x80) {
                    text += 6;
                } else {
                    if (code == '/' && (s8)(tag_length = font_parse_tag((u8 *)text, state)) != 0) {
                        text += (s8)tag_length;
                        pkt.color = state->color;
                        pkt.color_add = state->color_add;
                        continue;
                    }
                    code = font_ascii_to_sjis(code);
                }
            }
            if (code < 0x80) {
                if (code == '/' && (s8)(tag_length = font_parse_tag((u8 *)text, state)) != 0) {
                    text += (s8)tag_length;
                    pkt.color = state->color;
                    pkt.color_add = state->color_add;
                    continue;
                }
                packed_advance = font_get_char_advance(code, state, font);
                if (code == '\n') {
                    first = 1;
                    state->x = state->home_x;
                    state->y += state->line_spacing + font->height * state->scale_y;
                    continue;
                }
                if (code == ' ') {
                    state->x += font_advance(state, packed_advance);
                    continue;
                }
                if (font_furigana_markup != 0 && code == '[') {
                    ruby_length = 0;
                    do {
                        text++;
                        tag_length = font_parse_char_code((const u8 *)text);
                        if ((u16)tag_length >= 0x80) {
                            mem_util_copy(&buf[ruby_length], text, 2);
                            text++;
                            ruby_length += 2;
                        } else if ((u16)tag_length != ']') {
                            buf[ruby_length++] = *text;
                        }
                    } while ((u16)tag_length != ']');
                    buf[ruby_length] = 0;
                    if (font_furigana_visible != 0) {
                        mem_util_copy(&saved, state, sizeof(saved));
                        saved_font = &font_table[saved.font];
                        state2->z = saved.z - 0.01f;
                        font_state.spacing = 0.0f;
                        font_state.line_spacing = 0.0f;
                        font_state.x = x;
                        font_state.home_x = x;
                        font_state.align = TEXT_CENTER | TEXT_BOTTOM;
                        font_state.space_scale = 1.0f;
                        font_state.y = y - 1.0f + font_furigana_offset_y;
                        font_set_scale(0.5f * saved.scale_x / saved_font->scale, 0.5f * saved.scale_y / saved_font->scale);
                        font_furigana_markup = 0;
                        font_print(buf);
                        font_furigana_markup = 1;
                        mem_util_copy(state, &saved, sizeof(saved));
                    }
                    continue;
                }
                if (code < font->first || code > font->last) {
                    packed_advance = font_get_char_advance(' ', state, font);
                    state->x += font_advance(state, packed_advance);
                    continue;
                }
            } else {
                font_find_glyph(font, state, &pkt, &code, &packed_advance, &char_entry);
            }
        } else if (code >= 0xA0) {
            base = font_get_base_code((const u8 *)text, state->font);
            if (!(pkt.flags & SPRITE_FONT_GLYPH) && (base == ' ' || base < font->first || base > font->last)) {
                packed_advance = font_get_char_advance(' ', state, font);
                state->x += font_advance(state, packed_advance);
                continue;
            }
            code = base;
            if (state->flags & FONT_UPPERCASE) {
                code = font_to_upper(code);
            }
            packed_advance = font_get_char_advance(code, state, font);
            accent_idx = font_get_accent_index((const u8 *)text);
            accent = font_get_accent(code, state->font, accent_idx);
            if (accent == NULL) {
                accent_idx = 0;
            }
            if (pkt.flags & SPRITE_FONT_GLYPH) {
                code = font_ascii_to_sjis(code);
                font_find_glyph(font, state, &pkt, &code, &packed_advance, &char_entry);
            }
        } else {
            code = (code << 8) | *(const u8 *)++text;
            packed_advance = font_get_char_advance(code, state, font);
            if (code == 0x8140) {
                state->x += font_advance(state, packed_advance);
                continue;
            }
            if (pkt.flags & SPRITE_FONT_GLYPH) {
                font_find_glyph(font, state, &pkt, &code, &packed_advance, &char_entry);
            }
        }
#else
        ch = *(const u8 *)text;
        code = ch;
        if ((state->flags & FONT_UPPERCASE) && (u16)code >= 'a' && (u16)code <= 'z') {
            code = ch - 0x20;
        }
        if ((u16)code < 0x80) {
            if ((pkt.flags & SPRITE_FONT_GLYPH) && (u16)code != '\n' && (u16)code != ' ' &&
                (font_furigana_markup == 0 || ((u16)code != '[' && (u16)code != ']'))) {
                code = font_parse_char_code((const u8 *)text);
                if ((u16)code >= 0x80) {
                    text += 6;
                } else {
                    if ((u16)code == '/' && (s8)(tag_length = font_parse_tag((u8 *)text, state)) != 0) {
                        text += (s8)tag_length;
                        pkt.color = state->color;
                        pkt.color_add = state->color_add;
                        continue;
                    }
                    code = font_ascii_to_sjis(code);
                }
            }
            if ((u16)code < 0x80) {
                if ((u16)code == '/' && (s8)(tag_length = font_parse_tag((u8 *)text, state)) != 0) {
                    text += (s8)tag_length;
                    pkt.color = state->color;
                    pkt.color_add = state->color_add;
                    continue;
                }
                packed_advance = font_get_char_advance(code, state, font);
                if ((u16)code == '\n') {
                    first = 1;
                    state->x = state->home_x;
                    state->y += state->line_spacing + font->height * state->scale_y;
                    continue;
                }
                if ((u16)code == ' ') {
                    state->x += font_advance(state, packed_advance);
                    continue;
                }
                if (font_furigana_markup != 0 && (u16)code == '[') {
                    ruby_length = 0;
                    do {
                        text++;
                        code = font_parse_char_code((const u8 *)text);
                        if ((u16)code >= 0x80) {
                            mem_util_copy(&buf[ruby_length], text, 2);
                            text++;
                            ruby_length += 2;
                        } else if ((u16)code != ']') {
                            buf[ruby_length++] = *text;
                        }
                    } while ((u16)code != ']');
                    buf[ruby_length] = 0;
                    if (font_furigana_visible != 0) {
                        mem_util_copy(&saved, state, sizeof(saved));
                        saved_font = &font_table[saved.font];
                        state2->z = saved.z - 0.01f;
                        font_state.spacing = 0.0f;
                        font_state.line_spacing = 0.0f;
                        font_state.x = x;
                        font_state.home_x = x;
                        font_state.align = TEXT_CENTER | TEXT_BOTTOM;
                        font_state.space_scale = 1.0f;
                        font_state.y = y - 1.0f + font_furigana_offset_y;
                        font_set_scale(0.5f * saved.scale_x / saved_font->scale, 0.5f * saved.scale_y / saved_font->scale);
                        font_furigana_markup = 0;
                        font_print(buf);
                        font_furigana_markup = 1;
                        mem_util_copy(state, &saved, sizeof(saved));
                    }
                    continue;
                }
                if ((u16)code < font->first || (u16)code > font->last) {
                    state->x += font_advance(state, packed_advance);
                    continue;
                }
            } else {
                u16 *entry;
                s32 i;

                pkt.image = -2;
                entry = font->chars;
                for (i = 0; *entry != 0; i++, entry++) {
                    if (*entry == (u16)code) {
                        packed_advance = font_get_char_advance(code, state, font);
                        pkt.image = font->char_slots[i];
                        if ((s32)pkt.image != -1) {
                            code = 0;
                        }
                        break;
                    }
                }
                char_entry = entry;
            }
        } else {
            u16 *entry;
            s32 i;

            code = (((u16)code << 8) | *(const u8 *)++text) & 0xFFFF;
            if (code == 0x8140) {
                packed_advance = font_get_char_advance(code, state, font);
                state->x += font_advance(state, packed_advance);
                continue;
            }
            pkt.image = -2;
            entry = font->chars;
            for (i = 0; *entry != 0; i++, entry++) {
                if (*entry == code) {
                    packed_advance = font_get_char_advance(code, state, font);
                    pkt.image = font->char_slots[i];
                    if ((s32)pkt.image != -1) {
                        code = 0;
                    }
                    break;
                }
            }
            char_entry = entry;
        }
#endif

        if ((s32)pkt.image < 0) {
            /* No glyph drawn: x and y keep the previous glyph's position for the ruby anchor. Retail shows only that
             * something was compiled out here; this message and its switch are inferred. */
            if (char_entry != NULL && *char_entry != 0 && DIP_SWITCH(DIP_DISP)) {
                OSReport("font: no image for %x\n", code);
            }
        } else {
            if (pkt.flags & SPRITE_FONT_GLYPH) {
                pkt.image &= 0xFFFF;
                pkt.image |= (state->font & 0xFF) << 16;
                pkt.image |= state->style << 24;
            }
            glyph = (u16)code - font->first;
            row = glyph / font->columns;
            col = glyph % font->columns;
            if ((state->align & 3) == TEXT_RIGHT) {
                pkt.x = state->x - width;
            } else if ((state->align & 3) == TEXT_CENTER) {
                pkt.x = state->x - width / 2.0f;
            } else {
                pkt.x = state->x;
            }
            pkt.y = state->y;
            y = state->y;
#if VERSION == VERSION_JPN
            /* GFZJ01 adds a U offset that is 0.0f in this build (retail keeps the unfolded fadds of the
             * 0.0f literal) and reads the cell width into a local after computing u; the USA build has neither. */
            pkt.x -= (s16)(packed_advance >> 16) * state->scale_x;
            x = pkt.x + 0.5f * (state->scale_x * (s32)(packed_advance & 0xFFFF));
            u = font->cell_w * col;
            cell_w = font->cell_w;
            v = font->cell_h * row;
            pkt.v0 = v;
            pkt.u0 = u + u_ofs;
            pkt.u1 = cell_w + pkt.u0;
            pkt.v1 = v + font->cell_h;
#else
            offset = (s16)(packed_advance >> 16) * state->scale_x;
            advance = (s32)(packed_advance & 0xFFFF);
            pkt.x -= offset;
            x = pkt.x + 0.5f * (state->scale_x * (s32)(packed_advance & 0xFFFF));
            u = font->cell_w * col;
            v = font->cell_h * row;
            pkt.u0 = u;
            pkt.v0 = v;
            pkt.u1 = u + font->cell_w;
            pkt.v1 = v + font->cell_h;
#endif
            pkt.scale_x = state->scale_x * font->cell_w;
            pkt.scale_y = state->scale_y * font->cell_h;
            if (state->vertex_callback != 0) {
                pkt.vertex_callback = state->vertex_callback;
                pkt.vertex_callback_param = state->vertex_callback_param;
                pkt.flags |= SPRITE_CALLBACK;
            }
#if VERSION == VERSION_JPN
            if (font_text_bounds.enabled != 0) {
                font_grow_text_bounds(&pkt, state, font, (s32)(packed_advance & 0xFFFF));
            }
            if (font_highlight_bounds.enabled != 0) {
                font_grow_highlight_bounds(&pkt, state, font, (s32)(packed_advance & 0xFFFF));
            }
#else
            if (font_text_bounds.enabled != 0) {
                pkt.x += offset;
                font_grow_text_bounds(&pkt, state, font, advance);
                pkt.x -= offset;
            }
            if (font_highlight_bounds.enabled != 0) {
                pkt.x += offset;
                font_grow_highlight_bounds(&pkt, state, font, advance);
                pkt.x -= offset;
            }
#endif
            if (char_entry != NULL && *char_entry >= 0x839F && *char_entry <= 0x83B8) {
                pkt.flags |= SPRITE_FULL_COLOR;
            } else {
                pkt.flags &= ~SPRITE_FULL_COLOR;
            }
#if VERSION == VERSION_PAL
            if (accent_idx < 7)
#endif
            {
                if ((pkt.flags & SPRITE_FONT_GLYPH) && (state->flags & FONT_SHADOW)) {
                    pkt.x += state->shadow_x;
                    pkt.y += state->shadow_y;
                    pkt.z += 0.02f;
                    pkt.alpha = state->alpha * state->shadow_alpha;
                    pkt.color = shadow_color;
                    font_draw_packet(&pkt);
                    pkt.x -= state->shadow_x;
                    pkt.y -= state->shadow_y;
                    pkt.z -= 0.02f;
                    pkt.alpha = state->alpha;
                    pkt.color = state->color;
                }
                font_draw_packet(&pkt);
            }
#if VERSION == VERSION_PAL
            if (accent != NULL) {
                f32 texel_w;
                f32 texel_h;

                accent_pkt = pkt;
                texel_w = font->texel_w;
                texel_h = font->texel_h;
                accent_pkt.x += state->scale_x * (accent->offset_x * font->width);
                if (code >= 'A' && code <= 'Z') {
                    accent_pkt.y += state->scale_y * (accent->capital_offset_y * font->height);
                } else {
                    accent_pkt.y += state->scale_y * (accent->offset_y * font->height);
                }
                accent_pkt.u0 = accent->box[0] * texel_w;
                accent_pkt.v0 = accent->box[1] * texel_h;
                accent_pkt.u1 = accent->box[2] * texel_w;
                accent_pkt.v1 = accent->box[3] * texel_h;
                accent_pkt.z -= 0.04f;
                accent_pkt.scale_x *= accent->scale_x;
                accent_pkt.scale_y *= accent->scale_y;
                accent_pkt.flags |= accent->flags;
                font_draw_packet(&accent_pkt);
            }
#endif
        }
        state->x += spacing + font_advance(state, packed_advance);
    }

    switch (state->align & (TEXT_MIDDLE | TEXT_BOTTOM)) {
    case TEXT_TOP:
        break;
    case TEXT_MIDDLE:
        state->y += font_get_height(text) / 2.0f;
        break;
    case TEXT_BOTTOM:
        state->y += font_get_height(text);
        break;
    }
}

#if VERSION == VERSION_PAL
/* The kana search of font_print: looks the character up in the font's chars table and fetches its image and advance. */
void font_find_glyph(const FontInfo *font, FontState *state, FontDrawPacket *pkt, u16 *c, u32 *adv, u16 **p) {
    u16 *q;
    s32 i;

    q = font->chars;
    pkt->image = -2;
    for (i = 0; *q != 0; i++, q++) {
        if (*q == *c) {
            *adv = font_get_char_advance(*c, state, font);
            pkt->image = font->char_slots[i];
            if ((s32)pkt->image != -1) {
                *c = 0;
            }
            break;
        }
    }
    *p = q;
}
#endif

#ifndef __MWERKS__
extern s32 sprite_wide_anchor_enabled;
extern s32 sprite_wide_anchor_x;
#endif
void font_draw_packet(FontDrawPacket *value) {
    FontDrawPacket local = *value;
    int x_ok;

    if (font_state.viewport_relative != 0) {
        local.x = sprite_to_viewport_x(local.x);
        local.y = sprite_to_viewport_y(local.y);
        local.scale_x = sprite_to_viewport_width(local.scale_x);
        local.scale_y = sprite_to_viewport_height(local.scale_y);
    }

    if (font_state.clip_enabled != 0) {
        x_ok = (local.x > (font_state.clip_x + font_state.clip_width))
                   ? 0
                   : ((local.x < font_state.clip_x) ? 0 : 1);
        if (x_ok == 0 ||
            ((local.y > (font_state.clip_y + font_state.clip_height))
                        ? 0
                        : ((local.y < font_state.clip_y) ? 0 : 1)) == 0) {
            return;
        }
    }

    if (font_state.buffered != 0) {
        SprToBuf(&local);
    } else if ((local.flags & SPRITE_FONT_GLYPH) != 0) {
        if (font_state.skip_draw_setup == 0) {
            sprite_begin_draw();
        }
#ifndef __MWERKS__
        /* From TheMrIron2/fzgx-ps3: apply the 16:9 wide anchor to immediate system font draws too. */
        if (sprite_wide_anchor_enabled != 0) {
            local.flags |= SPRITE_WIDE_ANCHOR;
            local.wide_anchor_x = (f32)sprite_wide_anchor_x;
        }
#endif
        TEXSprPut_Sub(&local);
        if (font_state.skip_draw_setup == 0) {
            sprite_end_draw();
        }
    } else {
        sprite_draw_now(&local);
    }
}

void font_printf(const char* format, ...) {
    char buffer[512];
    __va_list args;
    PPC_VA_START(args, format);
    vsprintf(buffer, format, args);
    PPC_VA_END(args);
    font_print(buffer);
}

void font_set_furigana_offset_y(f32 value) {
    font_furigana_offset_y = value;
}

u32 font_set_furigana_markup(u32 value) {
    u32 previous = font_furigana_markup;

    font_furigana_offset_y = 0.0f;
    font_furigana_markup = value;

    return previous;
}

u32 font_set_furigana_visible(u32 value) {
    u32 previous = font_furigana_visible;

    font_furigana_offset_y = 0.0f;
    font_furigana_visible = value;

    return previous;
}

void font_print_furigana_markup(const char *text) {
    u32 saved_markup;
    saved_markup = font_furigana_markup;
    font_furigana_offset_y = 0.0f;
    font_furigana_markup = 1;
    font_print(text);
    font_furigana_markup = saved_markup;
}

void font_printf_furigana_markup(const char *format, ...) {
    __va_list args;
    char buffer[512];
    u32 previous = font_furigana_markup;

    PPC_VA_START(args, format);
    vsprintf(buffer, format, args);
    PPC_VA_END(args);

    font_furigana_markup = 1;
    font_furigana_offset_y = 0.0f;
    font_print(buffer);
    font_furigana_markup = previous;
}

f32 font_get_width(const char *text) {
    return font_measure(MEASURE_WIDTH, text);
}

f32 font_get_max_width(const char *text) {
    return font_measure(MEASURE_WIDEST_LINE, text);
}

f32 font_get_height(const char *text) {
    s32 count;
    s32 index;
    FontInfo *entry;
    f32 a;
    f32 b;

    index = font_state.font;
    entry = &font_table[index];
    count = font_get_line_count(text);
    if (count - 1 > 0) {
        count = font_get_line_count(text) - 1;
    } else {
        count = 0;
    }
    a = font_state.scale_y *
        (entry->scale * (entry->height * font_get_line_count(text)));
    b = font_state.line_spacing * count;
    return a + b;
}

s32 font_get_line_count(const char *text) {
    return font_measure(MEASURE_LINES, text);
}

s32 font_get_char_count(const char *text) {
    return font_measure(MEASURE_CHARS, text);
}

/* Measures a text without drawing it: width, widest line, lines, or characters, as chosen by `mode`. */
f32 font_measure(s32 mode, const char *str) {
    FontState * p;
    s32 i;
    FontState *state;
    FontInfo *font;
    f32 width;
    f32 maxWidth;
    s32 adv;
    s32 count;
    s32 maxCount;
    s32 doWidth;
    s32 doCount;
    s32 doLines;
    s32 doMax;
    s32 newline;
    u8 *text;
    s32 lines;
    u8 *cursor;
    u32 c;
    u16 raw_char;
    s32 n;

    text = (u8 *)str;
    p = &font_state;
    maxWidth = 0.0f;
    width = -p->spacing;
    adv = 0;
    count = 0;
    maxCount = 0;
    lines = 1;
    doWidth = 0;
    doCount = 0;
    doLines = 0;
    doMax = 0;
    newline = 0;

    if (text == NULL && font_null_text_seen[0] == 0) {
        font_null_text_seen[0] = 1;
        return maxWidth;
    }

    switch (mode) {
    case MEASURE_WIDTH:
        doWidth = 1;
        break;
    case MEASURE_WIDEST_LINE:
        doWidth = 1;
        doMax = 1;
        break;
    case MEASURE_LINES:
        doLines = 1;
        break;
    case MEASURE_CHARS:
        doCount = 1;
        break;
    case MEASURE_MOST_CHARS:
        doCount = 1;
        doMax = 1;
        break;
    }

    i = 0;
    font = &font_table[font_state.font];
    for (; (raw_char = *(cursor = text + i)) != 0; i++) {
        state = &font_state;
        c = raw_char;
#if VERSION == VERSION_PAL
        if (state->flags & FONT_UPPERCASE) {
            c = font_to_upper(c);
        }
#else
        if ((state->flags & FONT_UPPERCASE) && (u16)c >= 'a' && (u16)c <= 'z') {
            c = raw_char - 0x20;
        }
#endif
        if (newline) {
            newline = 0;
            lines++;
        }
        if (doWidth) {
            adv = font_get_char_advance(c, state, font) & 0xFFFF;
        }
        if ((u16)c < 0x80) {
            if (font->image == -1) {
                c = font_parse_char_code(cursor);
                if ((u16)c >= 0x80) {
                    i += 6;
                } else {
                    if ((u16)c == '/' && (s8)(n = font_parse_tag(cursor, 0)) != 0) {
                        i += (s8)n;
                        continue;
                    }
                    c = font_ascii_to_sjis(c);
                }
                if (font_furigana_markup != 0 && (u16)c == '[') {
                    while (text[i] != ']') {
                        i++;
                    }
                    continue;
                }
                if ((u16)c == '\n') {
                    if (doLines) {
                        newline = 1;
                    } else {
                        if (!doMax) {
                            break;
                        }
                        if (doWidth) {
                            maxWidth = MAX(maxWidth, width);
                            width = -p->spacing;
                        } else if (doCount) {
                            maxCount = MAX(maxCount, count);
                            count = 0;
                        }
                        continue;
                    }
                }
                if (doWidth) {
                    adv = font_get_char_advance(c, state, font) & 0xFFFF;
                }
            } else {
                if ((u16)c == '/' && (s8)(n = font_parse_tag(cursor, 0)) != 0) {
                    i += (s8)n;
                    continue;
                }
                if (font_furigana_markup != 0 && (u16)c == '[') {
                    while (text[i] != ']') {
                        i++;
                    }
                    continue;
                }
                if ((u16)c == '\n') {
                    if (doLines || !doMax) {
                        break;
                    }
                    if (doWidth) {
                        maxWidth = MAX(maxWidth, width);
                        width = -p->spacing;
                    } else if (doCount) {
                        maxCount = MAX(maxCount, count);
                        count = 0;
                    }
                    continue;
                }
            }
#if VERSION == VERSION_PAL
        } else if ((u16)c >= 0xA0) {
            u32 base;

            base = font_get_base_code(cursor, state->font);
            if (font->image != -1 && (base == ' ' || base < font->first || base > font->last)) {
                adv = font_get_char_advance(' ', state, font) & 0xFFFF;
                continue;
            } else {
                u32 code = (u16)base;

                if (state->flags & FONT_UPPERCASE) {
                    code = font_to_upper(code);
                }
                adv = font_get_char_advance(code, state, font) & 0xFFFF;
            }
        } else {
            i++;
            c = (u16)(((u16)c << 8) | text[i]);
            if (doWidth) {
                adv = font_get_char_advance(c, state, font) & 0xFFFF;
            }
        }
#else
        } else {
            i++;
            c = (u16)(((u16)c << 8) | text[i]);
            if (doWidth) {
                adv = font_get_char_advance(c, state, font) & 0xFFFF;
            }
        }
#endif
        if (doWidth) {
            width += p->spacing + (state->scale_x * (adv * font->scale));
        } else if (doCount) {
            count++;
        }
    }

    if (doMax) {
        if (doWidth) {
            maxWidth = MAX(maxWidth, width);
        } else if (doCount) {
            maxCount = MAX(maxCount, count);
        }
    }

    switch (mode) {
    case 0:
        return width;
    case 1:
        return maxWidth;
    case 2:
        return lines;
    case 3:
        return count;
    case 4:
        return maxCount;
    default:
        return -1.0f;
    }
}

/* grow font_text_bounds to the glyph cell (vertex pass of font_print) */
void font_grow_text_bounds(const FontDrawPacket *pkt, const FontState *state, const FontInfo *font, f32 advance) {
    if (pkt->x < font_text_bounds.left) {
        font_text_bounds.left = pkt->x;
    }
    if (pkt->x + advance * state->scale_x > font_text_bounds.right) {
        font_text_bounds.right = pkt->x + advance * state->scale_x;
    }
    if (pkt->y < font_text_bounds.top) {
        font_text_bounds.top = pkt->y;
    }
    if (pkt->y + font->height * state->scale_y > font_text_bounds.bottom) {
        font_text_bounds.bottom = pkt->y + font->height * state->scale_y;
    }
}

/* the same for the second box font_highlight_bounds */
void font_grow_highlight_bounds(const FontDrawPacket *pkt, const FontState *state, const FontInfo *font, f32 advance) {
    if (pkt->x < font_highlight_bounds.left) {
        font_highlight_bounds.left = pkt->x;
    }
    if (pkt->x + advance * state->scale_x > font_highlight_bounds.right) {
        font_highlight_bounds.right = pkt->x + advance * state->scale_x;
    }
    if (pkt->y < font_highlight_bounds.top) {
        font_highlight_bounds.top = pkt->y;
    }
    if (pkt->y + font->height * state->scale_y > font_highlight_bounds.bottom) {
        font_highlight_bounds.bottom = pkt->y + font->height * state->scale_y;
    }
}

void font_make_pad_format(char *out, const char *format, const char *text, const char *prefix) {
    u32 length;
    s32 extra_count;

    length = strlen(prefix);
    extra_count = font_measure(MEASURE_CHARS, text + length);
    sprintf(out, format, length + extra_count);
}

void font_file_dma_done_callback(uintptr_t request) {
    font_file_dma_busy = 0;
}

void font_glyph_dma_done_callback(uintptr_t request) {
    font_glyph_dma_busy = 0;
}

void font_load_file_to_aram(void)
{
    u32 size;
    char *src = "./font/fnt_asc_24x24.bin";
    AvFile file;
    void *arenaHi;
    OSModuleHeader *p;
    u32 q;
    s32 flag;
    s32 opened;

    arenaHi = OSGetArenaHi();

    opened = av_file_open(src, &file);
    if (opened == 0) {
        OSReport("dvdopen err %s\n", src);
        OSPanic("font.c", FONT_LINE(0xA77, 0xA87, 0xB50), "Stopped...\n");
    }

    size = OSRoundUp32B(av_file_get_size(&file));
    p = OSAllocFromArenaHi(size, 0x20);
    av_file_read(&file, p, size, 0);
    flag = 1;
    q = ARQGetChunkSize();

    while (ARGetDMAStatus() != 0) {
    }

    ARQSetChunkSize(size);
    font_file_dma_busy = 1;
    DCFlushRange(p, size);
    ARQPostRequest(&font_aram_request, 1, 0, 1, (uintptr_t)p, 0xF96000,
        size, font_file_dma_done_callback);

    while (flag == 1 && font_file_dma_busy != 0) {
    }

    ARQSetChunkSize(q);
    OSSetArenaHi(arenaHi);
}

void font_read_glyph_from_aram(u8 font_type, s32 glyph_index, void *buffer)
{
    u32 saved;
    u32 dest;
    u16 len;

    if (font_type >= 0x2C) {
        OSReport("Type = %d (Max %d)\n", font_type, 0x2C);
        OSPanic("font.c", FONT_LINE(0xAB4, 0xAC4, 0xB8D), "Font Type Error");
    }

    len = font_table[font_type & 0xFF].tex_size;
    dest = font_aram_offsets[font_type & 0xFF] + 0xF96000 + len * glyph_index;

    saved = ARQGetChunkSize();
    ARQSetChunkSize(0x20);

    font_glyph_dma_busy = 1;

    while (ARGetDMAStatus() != 0) {
    }

    DCInvalidateRange(buffer, len);
    ARQPostRequest(&font_aram_request, 1, 1, 1, (uintptr_t)dest, (uintptr_t)buffer,
        len, font_glyph_dma_done_callback);

    while (font_glyph_dma_busy != 0) {
    }

    ARQSetChunkSize(saved);
}

/* for every font with image == -1: clear each character slot whose font_glyph_heaps entry is not -1,
 * and count the font's characters into font_char_counts */

static inline void reset_font_slots(FontInfo *table) {
    s32 i;
    s32 glyph_index;
    FontInfo *font;
    u16 *code;
    s32 *count = font_char_counts;

    for (i = 0, font = table; i < 44; i++, font++) {
        count[i] = 0;
        if (font->image == -1) {
            for (glyph_index = 0, code = font->chars; *code != 0; glyph_index++, code++) {
                s16 slot = font->char_slots[glyph_index];
                if (slot != -1 && font_glyph_heaps[slot] != -1) {
                    font->char_slots[glyph_index] = -1;
                }
                count[i]++;
            }
        }
    }
}

/* the s8 is read through a pointer, as retail loads it straight into the index register */

static inline void load_font_chars(s8 *selected) {
    s32 index = *selected;
    s32 glyph_index;
    u16 *code;
    FontInfo *font;

    font = &font_table[index];
    if (font->image == -1) {
        for (glyph_index = 0, code = font->chars; *code != 0; glyph_index++, code++) {
            if (font->char_slots[glyph_index] == -1) {
                font_load_glyph(glyph_index, index, font, 0);
            }
        }
    }
}

void font_test_init(void) {
    FontViewer *state = &font_test_state;
    FontInfo *prev = &font_table[state->font];

    state->prev_font = 3;
    state->font = FONT_ASC_12x12;
    state->proportional = 0;
    state->style = 0;
    state->page = 0;
    state->cursor = 0;
    reset_font_slots(font_table);
    if (prev->image == -1) {
        load_font_chars(&state->font);
    } else {
        bitmap_load((prev->image >> 8) & 0xFFFF);
    }
}

void font_unused_noop(void) {
}

/* Test screen for the fonts: changes the font, page and character with the pad. */
void font_test_main(u32 unused0, u32 unused1, u32 unused2) {
    GamePad *p_d58;
    s32 page_size;
    FontInfo *elem;
    s32 cols;
    s32 rows;
    s32 prev_font;
    s32 prev_page;
    s32 prev_cursor;
    s32 count;
    s32 max_page;
    FontViewer *viewer;

    viewer = &font_test_state;
    elem = &font_table[viewer->font];
    if (elem->image == -1) {
        cols = 16;
        rows = 8;
    } else {
        cols = elem->columns;
        rows = elem->rows;
    }

    prev_font = viewer->font;
    p_d58 = &pad_any_buttons;

    if (((p_d58->repeat.buttons >> PAD_RIGHT) & 1) != 0) {
        if ((s8)++viewer->font > 43) {
            viewer->font = 0;
        }
    }
    if ((p_d58->repeat.buttons & (1 << PAD_LEFT)) != 0) {
        if (--viewer->font < 0) {
            viewer->font = 43;
        }
    }

    elem = &font_table[viewer->font];
    if (prev_font != viewer->font) {
        viewer->page = 0;
        if (elem->image == -1) {
            font_free_glyphs(viewer->prev_font);
            load_font_chars(&viewer->font);
        } else {
            bitmap_free((font_table[viewer->prev_font].image >> 8) & 0xFFFF);
            bitmap_load((elem->image >> 8) & 0xFFFF);
        }
        viewer->prev_font = viewer->font;
    }

    if (elem->image == -1) {
        page_size = cols * rows;
        prev_page = viewer->page;
        max_page = font_char_counts[viewer->font] / page_size;
        if (((p_d58->repeat.buttons >> PAD_DOWN) & 1) != 0) {
            if ((s8)++viewer->page > max_page) {
                viewer->page = 0;
            }
        }
        if (((p_d58->repeat.buttons >> PAD_UP) & 1) != 0) {
            if (--viewer->page < 0) {
                viewer->page = max_page;
            }
        }
        if (prev_page != viewer->page) {
            if (viewer->page != viewer->cursor / page_size) {
                viewer->cursor = viewer->page * page_size;
            }
        }
    }

    prev_cursor = viewer->cursor;
    if (elem->image == -1) {
        count = font_char_counts[viewer->font];
    } else {
        count = elem->last + 1;
    }

    if (((pad_any_buttons.repeat.analog >> PAD_CSTICK_RIGHT) & 1) != 0) {
        if (++viewer->cursor > count - 1) {
            viewer->cursor = 0;
        }
    }
    if (((pad_any_buttons.repeat.analog >> PAD_CSTICK_LEFT) & 1) != 0) {
        if (--viewer->cursor < 0) {
            viewer->cursor = count - 1;
        }
    }
    if (((pad_any_buttons.repeat.analog >> PAD_CSTICK_DOWN) & 1) != 0) {
        viewer->cursor += cols;
        if (viewer->cursor > count - 1) {
            viewer->cursor %= cols;
        }
    }
    if (((pad_any_buttons.repeat.analog >> PAD_CSTICK_UP) & 1) != 0) {
        viewer->cursor -= cols;
        if (viewer->cursor < 0) {
            viewer->cursor = (viewer->cursor % cols) + ((count - 1) / cols + 1) * cols;
        }
        if (viewer->cursor > count - 1) {
            viewer->cursor -= cols;
        }
    }

    if (prev_cursor != viewer->cursor) {
        if (viewer->page != viewer->cursor / (cols * rows)) {
            viewer->page = viewer->cursor / (cols * rows);
        }
    }

    if (elem->image == -1) {
        if (((pad_any_buttons.pressed.buttons >> PAD_X) & 1) != 0) {
            viewer->proportional ^= 1;
        }
        if (((pad_any_buttons.pressed.buttons >> PAD_Y) & 1) != 0) {
            if ((s8)++viewer->style == 6) {
                viewer->style = 0;
            }
        }
    }

    if (((pad_any_buttons.pressed.buttons >> PAD_START) & 1) != 0) {
        mode_next_submode = SMD_TEST_MENU;
    }

    font_test_draw();
}

/* bounds reset, inlined in font_test_draw, font_begin_text_bounds and font_begin_highlight_bounds */
static void font_reset_bounds(FontBounds *bounds) {
    bounds->enabled = 1;
    bounds->left = 640.0f;
    bounds->right = 0.0f;
    bounds->top = 480.0f;
    bounds->bottom = 0.0f;
}

static inline void font_draw_glyph(s32 code) {
    FontDrawPacket pkt;
    FontInfo *font = &font_table[font_state.font];
    s32 idx = code - font->first;
    s32 row = idx / font->columns;
    s32 col = idx % font->columns;
    f32 u;
    f32 v;

    pkt.image = font->image;
    pkt.x = font_state.x;
    pkt.y = font_state.y;
    pkt.z = font_state.z;
    u = font->cell_w * col;
    v = font->cell_h * row;
    pkt.u0 = u;
    pkt.v0 = v;
    pkt.u1 = u + font->cell_w;
    pkt.v1 = v + font->cell_h;
    pkt.scale_x = font_state.scale_x * font->cell_w;
    pkt.scale_y = font_state.scale_y * font->cell_h;
    pkt.rotation_z = font_state.rotation;
    pkt.alpha = font_state.alpha;
    pkt.flags = font_state.anchor | (font_state.flags & ~SPRITE_ANCHOR_MASK);
    pkt.color = font_state.color;
    pkt.color_add = font_state.color_add;
    if (font_state.vertex_callback != 0) {
        pkt.vertex_callback = font_state.vertex_callback;
        pkt.flags |= SPRITE_CALLBACK;
    }
    font_draw_packet(&pkt);
}

/* Draws the font test screen: one page of the font's characters and its data. */
void font_test_draw(void) {
    FontViewer *viewer = &font_test_state;
    s32 i;
    s32 j;
    s32 page_size;
    s32 rows;
    FontInfo *font;
    s32 cols;

    font = &font_table[viewer->font];
    if (font->image == -1) {
        cols = 16;
        rows = 8;
    } else {
        cols = font->columns;
        rows = font->rows;
    }

    debug_text_set_pos_in_cells(1, 3);
    if (font->image == -1) {
        debug_text_printf("\"%s\" %12s %d/%d\n", font_type_names[viewer->font], font_style_names[viewer->style], viewer->style, 5);
    } else {
        debug_text_printf("\"%s\"\n", font_type_names[viewer->font]);
    }
    debug_text_puts("\n");
    debug_text_puts("LR:font select\n");
    if (font->image == -1) {
        debug_text_puts("DU:page next/prev\n");
    }
    debug_text_puts("3D:charactor select\n");
    if (font->image == -1) {
        debug_text_puts("X :fixed/proportional\n");
        debug_text_puts("Y :style change\n");
    }

    font_reset();
    font_set_type(viewer->font);
    font_state.home_x = font_state.x = 320.0f - font->scale * (font->width * cols) / 2.0f;
    font_state.y = 150.0f;
    if (viewer->proportional) {
        font_enable_flags(FONT_PROPORTIONAL);
    }
    font_set_style(viewer->style);

    if (font->image == -1) {
        char buf[3];
        u16 *p;

        page_size = cols * rows;
        buf[2] = 0;
        font_reset_bounds(&font_text_bounds);
        for (i = 0, p = font->chars; *p != 0; i++, p++) {
            if (i < viewer->page * page_size) {
                continue;
            }
            if (i >= viewer->page * page_size + page_size) {
                break;
            }
            buf[0] = *p >> 8;
            buf[1] = *p;
            {
                FontColor color = {0x80, 0x80, 0x80, 0x00};
                font_set_color(color);
            }
            {
                FontColor color = {0xFF, 0xFF, 0xFF, 0x00};
                for (j = 0; j < FONT_SLOT_COUNT; j++) {
                    if (*p == font_chars[j]) {
                        font_set_color(color);
                    }
                }
            }
            if (viewer->cursor == i) {
                FontColor color = {0xFF, 0xFF, 0x00, 0x00};
                font_set_color(color);
            }
            if (font->char_slots[i] == -1) {
                font_print("\201E");
                font_set_type(viewer->font);
            } else {
                font_print(buf);
            }
            if (i % cols == cols - 1) {
                font_print("\n");
            }
            {
                FontColor color = {0xFF, 0xFF, 0xFF, 0x00};
                font_set_color(color);
            }
        }
        font_text_bounds.enabled = 0;
        font_state.flags &= ~FONT_PROPORTIONAL;
        if (font->char_slots[viewer->cursor] != -1) {
            buf[0] = (font->chars[viewer->cursor] >> 8) & 0xFF;
            buf[1] = font->chars[viewer->cursor];
            font_set_pos(12.0f, 150.0f);
            font_set_scale(2.0f, 2.0f);
            font_print(buf);
        }
        font_set_type(FONT_ASC_12x12);
        font_set_pos(12.0f, (font->height * 2 + 162));
        font_set_scale(1.0f, 1.0f);
        font_printf("%X\n", font->chars[viewer->cursor]);
        if (font->char_slots[viewer->cursor] == -1) {
            font_print("is no load.\n");
        } else {
            font_printf("aram:%d\n", font->char_slots[viewer->cursor]);
        }
        font_printf("\npage:%d/%d\n", viewer->page, font_char_counts[viewer->font] / page_size);
    } else {
        char buf[2];

        buf[1] = 0;
        font_reset_bounds(&font_text_bounds);
        for (i = font->first, j = 0; i < font->last + 1; i++, j++) {
            if (viewer->cursor == i) {
                FontColor color = {0xFF, 0xFF, 0x00, 0x00};
                font_set_color(color);
            }
            if (i == 0) {
                FontColor color = {0xFF, 0x00, 0x00, 0x00};
                font_set_add_color(color);
                font_draw_glyph(0);
                font_print(" ");
            } else if (i == 10) {
                FontColor color = {0xFF, 0x00, 0x00, 0x00};
                font_set_add_color(color);
                font_draw_glyph(10);
                font_print(" ");
            } else {
                buf[0] = i;
                font_print(buf);
            }
            if (j % cols == cols - 1) {
                font_print("\n");
            }
            {
                FontColor color = {0xFF, 0xFF, 0xFF, 0x00};
                FontColor color_add = {0x00, 0x00, 0x00, 0x00};
                font_set_color(color);
                font_set_add_color(color_add);
            }
        }
        font_text_bounds.enabled = 0;
        font_state.flags &= ~FONT_PROPORTIONAL;
        buf[0] = viewer->cursor;
        font_set_pos(12.0f, 150.0f);
        font_set_scale(2.0f, 2.0f);
        font_print(buf);
        font_set_type(FONT_ASC_12x12);
        font_set_pos(12.0f, (font->height * 2 + 162));
        font_set_scale(1.0f, 1.0f);
        font_printf("%X", viewer->cursor);
    }
}

/* Convert the selected font entry's byte metrics to floating-point coordinates. */

void font_get_glyph_size(f32 *x, f32 *y) {
    FontInfo *entry;
    s16 index;

    index = font_state.font;
    entry = &font_table[index];
    *x = (f32)(u32)entry->width;
    *y = (f32)(u32)entry->height;
}

void font_print_fit_width(f32 limit, const char *text) {
    f32 saved;
    f32 first;
    f32 adjusted;
    s32 count;

    saved = font_state.scale_x;
    first = font_measure(MEASURE_WIDEST_LINE, text);
    count = font_measure(MEASURE_CHARS, text);
    count -= 1;
    adjusted = font_state.spacing * count;
    adjusted = first + adjusted;
    if (adjusted > limit) {
        font_state.scale_x =
            font_state.scale_x * (limit / adjusted);
    }
    font_print(text);
    font_state.scale_x = saved;
}

void font_printf_fit_width(f32 limit, const char *format, ...) {
    FontState *font;
    char buffer[512];
    __va_list list;
    f32 saved;
    f32 first;
    f32 adjusted;
    s32 count;

    PPC_VA_START(list, format);

    vsprintf(buffer, format, list);
    PPC_VA_END(list);

    font = &font_state;
    saved = font->scale_x;
    first = font_measure(MEASURE_WIDEST_LINE, buffer);
    count = font_measure(MEASURE_CHARS, buffer);
    count -= 1;
    adjusted = font->spacing * count;
    adjusted = first + adjusted;
    if (adjusted > limit) {
        font->scale_x = font->scale_x * (limit / adjusted);
    }
    font_print(buffer);
    font->scale_x = saved;
}

void font_begin_text_bounds(void) {
    font_reset_bounds(&font_text_bounds);
}

void font_draw_frame(FontColor color, f32 value) {
    font_draw_frame_at_z(color, 0.1f, value);
}

void font_draw_frame_at_z(FontColor color, f32 z, f32 padding) {
    s32 w, h, cx, cy;
    if (font_text_bounds.enabled != 0) {
        font_text_bounds.enabled = 0;
        if (640.0f == font_text_bounds.left && 0.0 == font_text_bounds.right && 480.0f == font_text_bounds.top && 0.0 == font_text_bounds.bottom) {
            return;
        }
        if (font_text_bounds.top > font_text_bounds.bottom) return;
        if (font_text_bounds.left > font_text_bounds.right) return;
        {
            f32 left = font_text_bounds.left;
            f32 right = font_text_bounds.right;
            f32 bottom = font_text_bounds.bottom;
            f32 top = font_text_bounds.top;
            w = PPC_ABS((right - left));
            h = PPC_ABS((top - bottom));
            cx = (left + right) / 2.0f;
            cy = (top + bottom) / 2.0f;
        }
        sprite_draw_frame(&color, cx, cy, w + padding, h + padding, z);
    }
}

void font_draw_window(FontColor color, f32 value) {
    font_draw_window_at_z(color, 0.1f, value);
}

void font_draw_window_at_z(FontColor fill_color, f32 z, f32 padding) {
    f32 left, bottom, top, right;
    s32 x, y;
    f32 alpha;
    u32 a;
    s32 width, height;
    FontDrawPacket draw;
    if (font_text_bounds.enabled != 0) {
        font_text_bounds.enabled = 0;
        if (640.0f == (left = font_text_bounds.left) && 0.0 == font_text_bounds.right &&
            480.0f == font_text_bounds.top && 0.0 == font_text_bounds.bottom) return;
        top = font_text_bounds.top;
        bottom = font_text_bounds.bottom;
        if (top > bottom) return;
        right = font_text_bounds.right;
        if (left > right) return;
        width = PPC_ABS((right - left));
        height = PPC_ABS((top - bottom));
        draw = sprite_default_packet;
        x = (left + right) / 2.0f;
        y = (top + bottom) / 2.0f;
        a = fill_color.a;
        draw.image = BMP_COM_WINDOW;
        draw.x = x;
        draw.y = y;
        draw.z = z;
        alpha = a / 255.0f;
        draw.flags = SPRITE_CENTER;
        draw.color = fill_color;
        draw.alpha = alpha;
        sprite_draw_nine_slice(&draw, width + padding, height + padding, 13.0f, 26.0f);
    }
}

void font_begin_highlight_bounds(void) {
    font_reset_bounds(&font_highlight_bounds);
}

void font_draw_highlight(FontColor color, f32 z, f32 ofs) {
    FontDrawPacket packet;
    FontColor c;
    s32 w;
    s32 h;
    f32 height;
    f32 width;
    f32 left;
    f32 right;
    f32 bottom;
    f32 top;

    if (font_highlight_bounds.enabled == 0) {
        return;
    }
    font_highlight_bounds.enabled = 0;
    if (640.0f == font_highlight_bounds.left && 0.0 == font_highlight_bounds.right &&
        480.0f == font_highlight_bounds.top && 0.0 == font_highlight_bounds.bottom) {
        return;
    }
    left = font_highlight_bounds.left;
    top = font_highlight_bounds.top;
    bottom = font_highlight_bounds.bottom;
    if (top > bottom) {
        return;
    }
    right = font_highlight_bounds.right;
    if (left > right) {
        return;
    }
    c = color;
    w = PPC_ABS((right - left));
    h = PPC_ABS((top - bottom));
    packet = sprite_default_packet;
    packet.z = z;
    packet.image = BMP_WHITE_MASK8X8;
    packet.alpha = 0.1882353f;
    packet.flags = SPRITE_CENTER;
    packet.color = c;
    packet.x = (s32)((left + right) / 2.0f);
    packet.y = (s32)((top + bottom) / 2.0f);
    width = w + ofs;
    height = h + ofs;
    sprite_draw_nine_slice(&packet, width, height, 2.0f, 2.0f);
    packet.alpha *= 0.8f;
    sprite_draw_nine_slice(&packet, 4.0f + width, 2.0f + height, 2.0f, 2.0f);
    packet.alpha *= 0.8f;
    sprite_draw_nine_slice(&packet, 8.0f + width, 4.0f + height, 2.0f, 2.0f);
    packet.alpha *= 0.8f;
    sprite_draw_nine_slice(&packet, 12.0f + width, 6.0f + height, 2.0f, 2.0f);
    packet.alpha *= 0.8f;
    sprite_draw_nine_slice(&packet, 16.0f + width, 8.0f + height, 2.0f, 2.0f);
}

#if VERSION == VERSION_JPN
static inline s32 font_is_alnum_pair(s32 a, s32 b) {
    if ((__ctype_map[a] & 0xd0) && (__ctype_map[b] & 0xd0)) {
        return 1;
    }
    return 0;
}

/* GFZJ01: no word-wrap parameter and no kinsoku handling of ASCII . and , */
u8 *font_wrap_text(s32 hyphenate, s32 kinsoku, s32 width, u8 *out, const char *fmt, ...) {
    __va_list args;
    u8 line[0x200];
    u8 text[0x400];
    u8 *p;
    s16 i;
    u8 *q;
    s16 start;
    s16 len;
    s32 hyphen;
    s32 flag;
    s16 single;
    u8 c;

    PPC_VA_START(args, fmt);
    vsprintf((char *)text, fmt, args);
    PPC_VA_END(args);
    q = line;
    for (i = 0; (c = *(p = text + i)) != 0; i++) {
        start = i;
        hyphen = 0;
        flag = 0;
        if (c < 0x80) {
            len = 1;
            *q++ = c;
            if (hyphenate == 1 && i > 0) {
                if (font_is_alnum_pair(text[i - 1], *p)) {
                    hyphen = 1;
                }
            }
        } else {
            if (kinsoku == 1) {
                if (strncmp((char *)p, "\201B", 2) == 0 || strncmp((char *)p, "\201A", 2) == 0 ||
                    strncmp((char *)p, "\201v", 2) == 0) {
                    q[0] = text[i++];
                    flag = 1;
                    q[1] = text[i++];
                    q += 2;
                }
            }
            q[0] = text[i++];
            len = 2;
            q[1] = text[i];
            q += 2;
        }
        *q = 0;
        if (font_measure(MEASURE_WIDEST_LINE, (char *)line) > (s16)width) {
            q -= len;
            if (hyphen == 1) {
                *q++ = '-';
            }
            q[0] = '\n';
            q[1] = 0;
            strcpy((char *)out, (char *)line);
            out += strlen((char *)line);
            q = line;
            c = text[start];
            single = c < 0x80 ? 1 : 0;
            if (single) {
                if (!(__ctype_map[c] & 6)) {
                    *q++ = c;
                    start++;
                }
            } else {
                if (flag == 1) {
                    start += 2;
                }
                q[0] = text[start++];
                q[1] = text[start++];
                q += 2;
            }
            if (text[start] == 0) {
                *q = 0;
                break;
            }
        }
    }
    strcpy((char *)out, (char *)line);
    out += strlen((char *)line);
    out[1] = 0;
    return out;
}

#else
#if VERSION == VERSION_PAL
/* GFZP01: Latin-1 letters and marks above 0x80 that the word wrap treats like letters. Every character is
 * listed: MWCC merges the consecutive compares into the three range tests, and the 73 compares make the
 * function too long for -inline auto (over 30 front-end statements), which is why retail calls it. */
s32 font_is_extended_word_char(u8 code) {
    if (code == 0x99 || code == 0x9F || code == 0xA1 || code == 0xA9 || code == 0xAE || code == 0xB0 ||
        code == 0xBD || code == 0xBE || code == 0xBF || code == 0xC0 || code == 0xC1 || code == 0xC2 ||
        code == 0xC3 || code == 0xC4 || code == 0xC5 || code == 0xC6 || code == 0xC7 || code == 0xC8 ||
        code == 0xC9 || code == 0xCA || code == 0xCB || code == 0xCC || code == 0xCD || code == 0xCE ||
        code == 0xCF || code == 0xD0 || code == 0xD1 || code == 0xD2 || code == 0xD3 || code == 0xD4 ||
        code == 0xD5 || code == 0xD6 || code == 0xD8 || code == 0xD9 || code == 0xDA || code == 0xDB ||
        code == 0xDC || code == 0xDD || code == 0xDE || code == 0xDF || code == 0xE0 || code == 0xE1 ||
        code == 0xE2 || code == 0xE3 || code == 0xE4 || code == 0xE5 || code == 0xE6 || code == 0xE7 ||
        code == 0xE8 || code == 0xE9 || code == 0xEA || code == 0xEB || code == 0xEC || code == 0xED ||
        code == 0xEE || code == 0xEF || code == 0xF0 || code == 0xF1 || code == 0xF2 || code == 0xF3 ||
        code == 0xF4 || code == 0xF5 || code == 0xF6 || code == 0xF8 || code == 0xF9 || code == 0xFA ||
        code == 0xFB || code == 0xFC || code == 0xFD || code == 0xFE || code == 0xFF || code == 0xAB ||
        code == 0xBB) {
        return 1;
    }
    return 0;
}

/* both characters are letters, digits or one of - " ' ( ) ; */

static inline s32 font_is_word_pair(u8 a, u8 b) {
    if ((font_is_extended_word_char(a) || (__ctype_map[a] & 0xd0) || a == '-' || a == '"' || a == '\'' || a == '(' ||
         a == ')' || a == ';') &&
        (font_is_extended_word_char(b) || (__ctype_map[b] & 0xd0) || b == '-' || b == '"' || b == '\'' || b == '(' ||
         b == ')' || b == ';')) {
        return 1;
    }
    return 0;
}
#else
/* both characters are alphanumeric or one of - " ' ( ) */

static inline s32 font_is_word_pair(u8 a, u8 b) {
    if (((__ctype_map[a] & 0xd0) || a == '-' || a == '"' || a == '\'' || a == '(' || a == ')') &&
        ((__ctype_map[b] & 0xd0) || b == '-' || b == '"' || b == '\'' || b == '(' || b == ')')) {
        return 1;
    }
    return 0;
}

#endif

static inline s32 font_is_alnum_pair(s32 a, s32 b) {
    if ((__ctype_map[a] & 0xd0) && (__ctype_map[b] & 0xd0)) {
        return 1;
    }
    return 0;
}

/* Formats a text and inserts line breaks at `width`. `wordWrap` breaks between words, `hyphenate` splits them,
 * `kinsoku` keeps punctuation from starting a line. */
u8 *font_wrap_text(s32 wordWrap, s32 hyphenate, s32 kinsoku, s32 width, u8 *out, const char *fmt, ...) {
    __va_list args;
    u8 line[0x200];
#if VERSION == VERSION_PAL
    u8 text[1500];
#else
    u8 text[0x400];
#endif
    s16 i;
    u8 *q;
    s16 start;
    u8 *cursor;
    s16 len;
    s32 hyphen;
    s32 flag;
    u8 first_byte;
    s16 count;
#if VERSION == VERSION_PAL
    s16 single;
#endif

    PPC_VA_START(args, fmt);
    vsprintf((char *)text, fmt, args);
    PPC_VA_END(args);
    q = line;
    i = 0;
    while ((first_byte = *(cursor = text + i)) != 0) {
        start = i;
        hyphen = 0;
        flag = 0;
        if (first_byte < 0x80) {
            if (kinsoku == 1) {
                if (strncmp((char *)cursor, ".", 1) == 0 || strncmp((char *)cursor, ",", 1) == 0) {
                    *q++ = text[i++];
                    flag = 1;
                }
            }
            len = 1;
            *q++ = text[i];
            if (hyphenate == 1 && i > 0) {
                if (font_is_alnum_pair(text[i - 1], text[i])) {
                    hyphen = 1;
                }
            }
        } else {
            if (kinsoku == 1) {
                if (strncmp((char *)cursor, "\201B", 2) == 0 || strncmp((char *)cursor, "\201A", 2) == 0 ||
                    strncmp((char *)cursor, "\201v", 2) == 0) {
                    q[0] = text[i++];
                    flag = 1;
                    q[1] = text[i++];
                    q += 2;
                }
            }
            q[0] = text[i++];
            len = 2;
            q[1] = text[i];
            q += 2;
        }
        *q = 0;
        if (font_measure(MEASURE_WIDEST_LINE, (char *)line) > (s16)width) {
            q -= len;
            count = 0;
            if (wordWrap != 0) {
                while (font_is_word_pair(q[-1], q[0])) {
                    q--;
                    count++;
                }
            }
            if (hyphen == 1) {
                *q++ = '-';
            }
            q[0] = '\n';
            q[1] = 0;
            strcpy((char *)out, (char *)line);
            out += strlen((char *)line);
            line[0] = 0;
            q = line;
#if VERSION == VERSION_PAL
            single = text[start] < 0x80 ? 1 : 0;
            if (single || font_is_extended_word_char(text[start])) {
                while (count-- != 0) {
                    *q++ = text[start - count - 1];
                }
                if (flag == 1) {
                    start++;
                }
                if (font_is_extended_word_char(text[start])) {
                    *q++ = text[start++];
                    *q++ = text[start++];
                } else if (!(__ctype_map[text[start]] & 6)) {
                    *q++ = text[start++];
                }
            } else {
                if (flag == 1) {
                    start += 2;
                }
                q[0] = text[start++];
                q[1] = text[start++];
                q += 2;
            }
#else
            if (text[start] < 0x80) {
                while (count-- != 0) {
                    *q++ = text[start - count - 1];
                }
                if (flag == 1) {
                    start++;
                }
                first_byte = text[start];
                if (!(__ctype_map[first_byte] & 6)) {
                    *q++ = first_byte;
                    start++;
                }
            } else {
                if (flag == 1) {
                    start += 2;
                }
                q[0] = text[start++];
                q[1] = text[start++];
                q += 2;
            }
#endif
            if (text[start] == 0) {
                *q = 0;
                break;
            }
        }
        i++;
    }
    strcpy((char *)out, (char *)line);
    out += strlen((char *)line);
    out[1] = 0;
    return out;
}

#endif

/* the saved-state flag, inlined in font_save_state and font_restore_state. Evidence is the .bss order only: 4BB3C precedes
 * 4BB40, and .bss is laid out in first-access order, so a function writing 4BB3C precedes font_save_state in the file
 * (a static helper, stripped after inlining; strip_allow entry). */
static void font_set_saved(u8 saved) {
    font_state_saved = saved;
}

void font_save_state(void) {
    font_saved_state = font_state;
    font_set_saved(1);
}

void font_restore_state(void) {
    font_state = font_saved_state;
    font_set_saved(0);
}

// Replaces the stored font state value and returns its previous value.

u32 font_set_anchor(u32 value) {
    u32 old_value = font_state.anchor;
    font_state.anchor = value;
    return old_value;
}

#if VERSION != VERSION_JPN /* GFZJ01 has no font_test traces in .rodata/.data */
/* REVIEW NOTE: this function is reconstructed. Nothing calls it and the linker strips it (strip_allow.txt).
 * Evidence: retail keeps a magenta FontColor, 240.0f, 0.09f and 0.095f (.rodata 26E8) and the test text (.data "%s",
 * "It's Font\nTest."; PAL has the accented letters, plain and after a 0x86 byte, instead).
 * Inferred: the name, and which font call takes which number. */
#if VERSION == VERSION_PAL
static void font_test(void) {
    static const FontColor color = {0xFF, 0x00, 0xFF, 0xFF};

    font_reset();
    font_set_color(color);
    font_set_pos(450.0f, 30.0f);
    font_set_scale(0.09f, 0.095f);
    font_printf("\240\241\242\243\244\245\246\247\n");
    font_printf("\206\240\206\241\206\242\206\243\206\244\206\245\206\246\206\247\n");
    font_printf("\270\271\272\273\274\275\276\277\n");
    font_printf("\206\270\206\271\206\272\206\273\206\274\206\275\206\276\206\277\n");
    font_printf("\320\n");
    font_printf("\206\320\n");
    font_printf("\350\n");
    font_printf("\206\350\n");
}
#else
static void font_test(void) {
    static const FontColor color = {0xFF, 0x00, 0xFF, 0xFF};

    font_reset();
    font_set_color(color);
    font_set_pos(0.0f, 240.0f);
    font_set_scale(0.09f, 0.095f);
    font_printf("%s", "It's Font\nTest.");
}
#endif
#endif

#if VERSION == VERSION_PAL
/* GFZP01 Latin-1 letters (0xA0..0xFF). Unknown retail objects: the two class tables and the two accent sprite tables. */
u8 font_accent_index_table[0x60] = {
    0x00, 0x0D, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x0B, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0C, 0x01, 0x02, 0x03, 0x04,
    0x05, 0x06, 0x00, 0x08, 0x01, 0x02, 0x03, 0x05, 0x01, 0x02, 0x03, 0x05,
    0x00, 0x04, 0x01, 0x02, 0x03, 0x04, 0x05, 0x00, 0x00, 0x01, 0x02, 0x03,
    0x05, 0x02, 0x00, 0x0A, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x00, 0x09,
    0x01, 0x02, 0x03, 0x05, 0x01, 0x02, 0x03, 0x05, 0x00, 0x04, 0x01, 0x02,
    0x03, 0x04, 0x05, 0x00, 0x00, 0x01, 0x02, 0x03, 0x05, 0x02, 0x00, 0x05,
};
u8 font_accent_base_codes[0x60] = {
    0x00, 0x21, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x2E, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x3F, 0x41, 0x41, 0x41, 0x41,
    0x41, 0x41, 0x00, 0x43, 0x45, 0x45, 0x45, 0x45, 0x49, 0x49, 0x49, 0x49,
    0x44, 0x4E, 0x4F, 0x4F, 0x4F, 0x4F, 0x4F, 0x78, 0x4F, 0x55, 0x55, 0x55,
    0x55, 0x59, 0x00, 0x53, 0x61, 0x61, 0x61, 0x61, 0x61, 0x61, 0x00, 0x63,
    0x65, 0x65, 0x65, 0x65, 0x69, 0x69, 0x69, 0x69, 0x64, 0x6E, 0x6F, 0x6F,
    0x6F, 0x6F, 0x6F, 0x78, 0x6F, 0x75, 0x75, 0x75, 0x75, 0x79, 0x00, 0x79,
};
FontAccent font_accents_24x24[14] = {
    {{0, 0, 0, 0}, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0x0},
    {{96, 120, 120, 144}, 0.0f, 0.0f, -0.25f, 1.0f, 1.0f, 0x0},
    {{96, 120, 120, 144}, 0.0f, 0.0f, -0.25f, 1.0f, 1.0f, 0x80000},
    {{48, 120, 72, 144}, 0.0f, 0.0f, -0.25f, 1.0f, 1.0f, 0x0},
    {{192, 168, 216, 192}, 0.0f, 0.0f, -0.25f, 1.0f, 1.0f, 0x0},
    {{168, 168, 192, 192}, 0.0f, 0.0f, -0.25f, 1.0f, 1.0f, 0x0},
    {{168, 144, 192, 168}, 0.28f, -0.1f, -0.35f, 0.3f, 0.3f, 0x0},
    {{0, 0, 0, 0}, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0x0},
    {{0, 0, 0, 0}, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0x0},
    {{0, 0, 0, 0}, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0x0},
    {{0, 0, 0, 0}, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0x0},
    {{0, 0, 0, 0}, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0x0},
    {{168, 48, 192, 72}, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0x180000},
    {{24, 0, 48, 24}, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0x100000},
};
FontAccent font_accents_18x18[14] = {
    {{0, 0, 0, 0}, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0x0},
    {{72, 90, 90, 108}, 0.0f, 0.0f, -0.32f, 1.0f, 1.0f, 0x0},
    {{72, 90, 90, 108}, 0.0f, 0.0f, -0.32f, 1.0f, 1.0f, 0x80000},
    {{0, 90, 18, 108}, 0.0f, 0.0f, -0.32f, 1.0f, 1.0f, 0x0},
    {{90, 90, 108, 108}, 0.0f, 0.0f, -0.32f, 1.0f, 1.0f, 0x0},
    {{36, 0, 54, 18}, 0.0f, 0.0f, -0.32f, 1.0f, 1.0f, 0x0},
    {{198, 54, 216, 72}, 0.28f, -0.1f, -0.42f, 0.3f, 0.3f, 0x0},
    {{0, 0, 0, 0}, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0x0},
    {{0, 0, 0, 0}, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0x0},
    {{0, 0, 0, 0}, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0x0},
    {{0, 0, 0, 0}, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0x0},
    {{0, 0, 0, 0}, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0x0},
    {{126, 36, 144, 54}, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0x180000},
    {{18, 0, 36, 18}, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0x100000},
};

u8 font_to_upper(u8 c) {
    if (c >= 'a' && c <= 'z') {
        c -= 0x20;
    } else if (c >= 0xE0 && c <= 0xFE) {
        c -= 0x20;
    }
    return c;
}

u32 font_get_accent_index(const u8 *s) {
    u32 c = *s;

    if (c < 0x7A) {
        return 0;
    }
    if (c < 0xA0) {
        return 0;
    }
    return font_accent_index_table[c - 0xA0];
}

u32 font_get_base_code(const u8 *s, s32 font) {
    u32 c = *s;

    if (c < 0xA0) {
        return c;
    }
    switch (font) {
    case 42:
        return c + 0x8600;
    }
    return font_accent_base_codes[c - 0xA0];
}

FontAccent *font_get_accent(u32 c, s32 font, s32 accent) {
    switch (font) {
    case 8:
        return &font_accents_24x24[accent];
    case 5:
    case 6:
        return &font_accents_18x18[accent];
    default:
        return NULL;
    }
}

void decode_octal_escapes(const u8 *src, u8 *dst) {
    u32 c;

    do {
        c = *src;
        if (c == '\\') {
            u8 hi = (src[1] - '0') << 6;
            u8 mid = (src[2] - '0') << 3;
            u8 lo = src[3] - '0';

            src += 4;
            *dst = hi + mid + lo;
        } else {
            *dst = c;
            src++;
        }
        dst++;
    } while (c != 0);
}
#endif
