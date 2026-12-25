#include "dolphin/gx/GXEnum.h"
#include "game/sprite_flags.h"
#include "game/image_id.h"
#include "rel/main_rel/font_api.h"
#include "dol/mtx.h"
#include "game/mtx34.h"
#include "rel/main_rel/screen.h"
#include "dolphin/gx/GXInternal.h"
#include "rel/main_rel/ranking_d_api.h"
#include "rel/main_rel/perspective.h"
#include "dol/gx_state_cache.h"
#include "minmax.h"
#include "types.h"
#include "rel/main_rel/bitmap_api.h"
#include "dolphin/gx/GXFunc.h"
#include "dol/gxutil.h"
#include "dolphin/os/OSCache.h"
#include "dol/mathutil.h"
#include "dol/mem_util.h"
#include "dolphin/os/OSError.h"
#include "rel/main_rel/sprite_color.h"
#include "version.h"
#include "dolphin/types.h"
#include "rel/main_rel/globals.h"
#include "runtime/va_list.h"
#include "font.h"
#include "game/vec3.h"
#include "dolphin/GXVert.h"
#include "rel/main_rel/bitmap_resource.h"
#include "psvec_fill.h"
#include "rel/main_rel/game_api.h"
#include "game/language.h"

/* font_init */

#include "game/main_rel/sprite_object.h"
#include "dol/printf.h"

typedef struct DrawFields {
    u32 image;
    f32 x, y, z;
    f32 scale_x, scale_y;
    f32 u0, v0, u1, v1;
    s16 angle_z, angle_y;
    f32 alpha;
    u32 flags;
    f32 wide_anchor_x;
    GXColor color, add_color;
    s32 format;
    u16 width, height;
    u32 pixels;
    FontDrawPacket *mask;
    void (*callback)(FontDrawPacket *, Vec3 *);
} DrawFields;

struct OutlineStyle { GXColor color; f32 x, y; };

#ifdef __MWERKS__
extern f32 mathutil_sin(s16);
#else
extern f32 mathutil_sin(s32);
#endif
#include "game/game_main.h"

#include "game/scene_work.h"
#include "mathutil_data.h"
extern void mathutil_mtxA_rotate_y(s32 angle);
extern void mathutil_mtxA_rotate_z(s32);
#include "msl/stdlib.h"

f32 *sprite_get_object0_x_ptr(void);
f32 *sprite_get_object0_y_ptr(void);
f32 *sprite_get_object0_z_ptr(void);
f32 *sprite_get_object0_scale_x_ptr(void);
f32 *sprite_get_object0_scale_y_ptr(void);
s16 *sprite_get_object0_rotation_z_ptr(void);
f32 *sprite_get_object0_alpha_ptr(void);
u8 *sprite_get_object0_color_r_ptr(void);
u8 *sprite_get_object0_color_g_ptr(void);
u8 *sprite_get_object0_color_b_ptr(void);
u8 *sprite_get_object0_color_add_r_ptr(void);
u8 *sprite_get_object0_color_add_g_ptr(void);
u8 *sprite_get_object0_color_add_b_ptr(void);
s16 *sprite_get_object0_state_ptr(void);
u32 *sprite_get_object0_unread_word_ptr(void);
void sprite_init_objects(void);
Sprite *sprite_reset_objects(void);
void sprite_update_objects(void);
void sprite_draw_objects(void);
Sprite *sprite_alloc_object(void);
void sprite_exit_objects(void);
int sprite_compare_z(u16 *left, u16 *right);
void sprite_setup_gx(void);
void sprite_load_mask_stage(FontDrawPacket *mask, u32 tev_stage, u32 tex_coord, u32 tex_map, u32 tex_mtx);
void sprite_begin_draw(void);
void sprite_set_projection(s32 perspective);
void sprite_end_draw(void);
s32 sprite_draw_now(FontDrawPacket *packet);
s32 sprite_draw_pixels_now(const FontDrawPacket *src, u32 format, u16 width, u16 height, void *pixels);
s32 sprite_draw_image(const FontDrawPacket *self);
s32 sprite_draw_pixels(const FontDrawPacket *packet);
void sprite_clear_buffer(void);
s32 sprite_add_pixels(const FontDrawPacket *obj, u32 format, u16 width, u16 height, void *pixels);
void sprite_draw_buffer(void);
void sprite_draw_nine_slice(FontDrawPacket *packet, f32 width, f32 height, f32 a, f32 b);
void sprite_draw_nine_slice_margins(FontDrawPacket *packet, f32 width, f32 height, f32 margin_left, f32 margin_right, f32 margin_top, f32 margin_bottom);
void sprite_draw_tiled(FontDrawPacket *obj, f32 dx, f32 dy);
void sprite_draw_nine_slice_tiled(FontDrawPacket *sprite_packet, s32 border_width, s32 border_height, s32 width, s32 height);
void sprite_set_cell_grid(s16 origin_x, s16 origin_y, s16 width, s16 height, s16 columns, s16 rows);
void sprite_set_cell(FontDrawPacket *packet, u32 image, s16 x, s16 y);
void sprite_add_mask(const FontDrawPacket *src);
void sprite_use_mask(FontDrawPacket *packet);
f32 sprite_get_format_pixel_size(u32 format);
f32 sprite_to_viewport_x(f32 x);
f32 sprite_to_viewport_y(f32 y);
f32 sprite_to_viewport_width(f32 w);
f32 sprite_to_viewport_height(f32 h);
void sprite_object_to_viewport(Sprite *obj);
void sprite_draw_in_viewport(FontDrawPacket *src);
void sprite_set_wide_anchor(u32 value);
void sprite_clear_wide_anchor(void);
void sprite_save_wide_anchor(void);
void sprite_restore_wide_anchor(void);
f32 sprite_get_wide_x(s32 value);
f32 sprite_get_wide_width(s32 value);
void sprite_skew_callback(const FontDrawPacket *packet, FontVertex *vertex);
void sprite_two_color_callback(const FontDrawPacket *packet, FontVertex *vertices);
void sprite_outline_callback(const struct FontDrawPacket *sprite_packet, struct FontVertex *vertices);
void sprite_load_pixels_callback(const FontDrawPacket *packet, FontVertex *vertices);
void sprite_additive_callback(const FontDrawPacket *packet, FontVertex *vertices);
void sprite_gradient_callback(const FontDrawPacket *packet, FontVertex *vertices);
void sprite_printf_outline(s32 x, s32 y, const char *format, f32 depth, ...);
void sprite_round_outline_callback_0deg(const FontDrawPacket *packet, FontVertex *vertices);
void sprite_round_outline_callback_22deg(const FontDrawPacket *packet, FontVertex *vertices);
void sprite_round_outline_callback_45deg(const FontDrawPacket *packet, FontVertex *vertices);
void sprite_round_outline_callback_67deg(const FontDrawPacket *packet, FontVertex *vertices);
void sprite_setup_round_outline_tev(const FontDrawPacket *packet, FontVertex *vertices, s16 angle);
void sprite_round_outline_bottom_callback(const FontDrawPacket *packet, FontVertex *vertices);
void sprite_draw_rect_outline(GXColor color, f32 x, f32 y, f32 z, f32 width, f32 height, f32 thickness);
void sprite_calc_pulse_colors(u32 period, f32 x, u8 val, GXColor *a, GXColor *b);

void sprite_draw_frame(GXColor *color, f32 x, f32 y, f32 width, f32 height, f32 z);
void sprite_draw_window(GXColor *color, f32 x, f32 y, f32 width, f32 height, f32 z);
void sprite_draw_text_in_frame(GXColor *color, f32 x, f32 y, f32 z, f32 margin, f32 scale, const char *text);
void sprite_draw_text_in_window(GXColor *color, f32 x, f32 y, f32 z, f32 padding, f32 scale, const char *name);
void sprite_draw_rank_icon(void *packet, u8 idx);
char *ordinal_get_suffix(u32 number);
char *ordinal_lookup_suffix(u32 number, s32 column);
void sprite_set_offset(s32 x, s32 y);
void sprite_set_alpha_scale(f32 value);
s32 sprite_get_offset_x(void);
s32 sprite_get_offset_y(void);
f32 sprite_get_alpha_scale(void);

/* TU B (sprite.c) .bss */
FontDrawPacket *sprite_last_mask = NULL;
s32 sprite_buf_over_reported = 0;
s32 sprite_offset_x = 0;
s32 sprite_offset_y = 0;
Sprite sprite_objects[64];
GXTexObj sprite_mask_tex_obj;
s32 sprite_wide_anchor_enabled;
s32 sprite_wide_anchor_x;
GXTexObj sprite_pixels_tex_obj;
s16 sprite_cell_origin_x;
s16 sprite_cell_origin_y;
s16 sprite_cell_width;
s16 sprite_cell_height;
s16 sprite_cell_columns;
s16 sprite_cell_rows;
s32 sprite_saved_wide_anchor_enabled;
s32 sprite_saved_wide_anchor_x;
GXTexObj sprite_callback_tex_obj;
/* Unknown retail object: 8 bytes of .bss that nothing reads. The next object (ord_tbl.c's table) starts 8 bytes
 * past the end of sprite_callback_tex_obj in all three regions; in GFZP01 that address is not 16-byte aligned, so these
 * bytes are not padding. */
u8 sprite_unused_8_bytes[8];
extern FontDrawPacket *sprite_buf;

/* TU B .rodata: the default sprite packet */
const FontDrawPacket sprite_default_packet = {
    0, 0.0f, 0.0f, 0.1f, 1.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0, 0, 1.0f, 5, 0.0f,
    {0xFF, 0xFF, 0xFF, 0xFF}, {0, 0, 0, 0},
};

/* fzgx:begin sprite_get_object0_x_ptr */
/* accessors of the first sprite object's packet fields */

f32 *sprite_get_object0_x_ptr(void) {
    return &sprite_objects[0].packet.x;
}
/* fzgx:end sprite_get_object0_x_ptr */

/* fzgx:begin sprite_get_object0_y_ptr */
f32 *sprite_get_object0_y_ptr(void) {
    return &sprite_objects[0].packet.y;
}
/* fzgx:end sprite_get_object0_y_ptr */

/* fzgx:begin sprite_get_object0_z_ptr */
f32 *sprite_get_object0_z_ptr(void) {
    return &sprite_objects[0].packet.z;
}
/* fzgx:end sprite_get_object0_z_ptr */

/* fzgx:begin sprite_get_object0_scale_x_ptr */
f32 *sprite_get_object0_scale_x_ptr(void) {
    return &sprite_objects[0].packet.scale_x;
}
/* fzgx:end sprite_get_object0_scale_x_ptr */

/* fzgx:begin sprite_get_object0_scale_y_ptr */
f32 *sprite_get_object0_scale_y_ptr(void) {
    return &sprite_objects[0].packet.scale_y;
}
/* fzgx:end sprite_get_object0_scale_y_ptr */

/* fzgx:begin sprite_get_object0_rotation_z_ptr */
s16 *sprite_get_object0_rotation_z_ptr(void) {
    return &sprite_objects[0].packet.rotation_z;
}
/* fzgx:end sprite_get_object0_rotation_z_ptr */

/* fzgx:begin sprite_get_object0_alpha_ptr */
f32 *sprite_get_object0_alpha_ptr(void) {
    return &sprite_objects[0].packet.alpha;
}
/* fzgx:end sprite_get_object0_alpha_ptr */

/* fzgx:begin sprite_get_object0_color_r_ptr */
u8 *sprite_get_object0_color_r_ptr(void) {
    return &sprite_objects[0].packet.color.r;
}
/* fzgx:end sprite_get_object0_color_r_ptr */

/* fzgx:begin sprite_get_object0_color_g_ptr */
u8 *sprite_get_object0_color_g_ptr(void) {
    return &sprite_objects[0].packet.color.g;
}
/* fzgx:end sprite_get_object0_color_g_ptr */

/* fzgx:begin sprite_get_object0_color_b_ptr */
u8 *sprite_get_object0_color_b_ptr(void) {
    return &sprite_objects[0].packet.color.b;
}
/* fzgx:end sprite_get_object0_color_b_ptr */

/* fzgx:begin sprite_get_object0_color_add_r_ptr */
u8 *sprite_get_object0_color_add_r_ptr(void) {
    return &sprite_objects[0].packet.color_add.r;
}
/* fzgx:end sprite_get_object0_color_add_r_ptr */

/* fzgx:begin sprite_get_object0_color_add_g_ptr */
u8 *sprite_get_object0_color_add_g_ptr(void) {
    return &sprite_objects[0].packet.color_add.g;
}
/* fzgx:end sprite_get_object0_color_add_g_ptr */

/* fzgx:begin sprite_get_object0_color_add_b_ptr */
u8 *sprite_get_object0_color_add_b_ptr(void) {
    return &sprite_objects[0].packet.color_add.b;
}
/* fzgx:end sprite_get_object0_color_add_b_ptr */

/* fzgx:begin sprite_get_object0_state_ptr */
s16 *sprite_get_object0_state_ptr(void) {
    return &sprite_objects[0].state;
}
/* fzgx:end sprite_get_object0_state_ptr */

/* fzgx:begin sprite_get_object0_unread_word_ptr */
u32 *sprite_get_object0_unread_word_ptr(void) {
    return &sprite_objects[0].car_index;
}
/* fzgx:end sprite_get_object0_unread_word_ptr */

/* fzgx:begin sprite_init_objects */
void sprite_init_objects(void) {
    Sprite *sprite = sprite_objects;
    s32 i;

    for (i = 0; i < 64; i++, sprite++) {
        sprite->active = 0;
    }
}
/* fzgx:end sprite_init_objects */

/* fzgx:begin sprite_reset_objects */
Sprite *sprite_reset_objects(void) {
    Sprite *sprite = sprite_objects;
    s32 i;

    for (i = 0; i < 64; i++, sprite++) {
        sprite->active = 0;
    }
    return sprite;
}
/* fzgx:end sprite_reset_objects */

/* fzgx:begin sprite_update_objects */
void sprite_update_objects(void) {
    int i;
    Sprite *sprite;

    if (game_is_paused2() == 0) {
        sprite = sprite_objects;
        for (i = 0; i < 64; i++, sprite++) {
            if (sprite->active != 0 && sprite->update != NULL) {
                sprite->update(sprite);
            }
        }
    }
}
/* fzgx:end sprite_update_objects */

/* fzgx:begin sprite_draw_objects */
void sprite_draw_objects(void) {
    FontDrawPacket packet;
    void (*draw)(Sprite *);
    s32 i;
    Sprite *sprite;

    i = 0;
    sprite = sprite_objects;
    do {
        if (sprite->active != 0) {
            draw = sprite->draw;
            if (draw == NULL) {
                packet = sprite->packet;
                SprToBuf(&packet);
            } else {
                draw(sprite);
            }
        }
        i += 1;
        sprite++;
    } while (i < 64);
}
/* fzgx:end sprite_draw_objects */

/* fzgx:begin sprite_alloc_object */
Sprite *sprite_alloc_object(void) {
    int i;
    Sprite *sprite;

    sprite = sprite_objects;
    for (i = 0; i < 64; i++, sprite++) {
        if (sprite->active == 0) {
            break;
        }
    }

    if (sprite->active != 0) {
        return NULL;
    }

    sprite->active = 1;
    sprite->packet = sprite_default_packet;
    sprite->state = 0;
    sprite->cleared_word_b = 0;
    sprite->cleared_word_a = 0;
    sprite->car_index = 0;
    sprite->cleared_float_c = 0.0f;
    sprite->cleared_float_b = 0.0f;
    sprite->cleared_float_a = 0.0f;
    sprite->draw = NULL;
    sprite->update = NULL;
    sprite->cleared_byte = 0;
    return sprite;
}
/* fzgx:end sprite_alloc_object */

/* fzgx:begin sprite_exit_objects */
void sprite_exit_objects(void) {
    Sprite *sprite = sprite_objects;
    u32 i;

    for (i = 0; i < 64; i++, sprite++) {
        sprite->active = 0;
    }
}
/* fzgx:end sprite_exit_objects */

/* fzgx:begin sprite_compare_z */
int sprite_compare_z(u16 *left, u16 *right) {
    u16 left_index;
    FontDrawPacket *packets;
    u16 right_index;
    f32 left_value;
    f32 right_value;

    left_index = *left;
    packets = sprite_buf;
    right_index = *right;

    left_value = packets[left_index].z;
    right_value = packets[right_index].z;
    if (left_value > right_value) {
        return -1;
    }
    if (left_value == right_value) {
        return 0;
    }
    return 1;
}
/* fzgx:end sprite_compare_z */

/* fzgx:begin sprite_setup_gx */
void sprite_setup_gx(void) {
    gxutil_draw_noop();
    gxutil_set_vtx_desc_direct(GX_VA_BIT(GX_VA_POS) | GX_VA_BIT(GX_VA_TEX0));
    gx_cache_set_num_chans(0);
    gx_cache_set_num_tex_gens(1);
    gx_cache_set_num_tev_stages(1);
    gx_cache_set_num_ind_stages(0);
    gx_cache_set_tev_direct(GX_TEVSTAGE0);
    gx_cache_set_tex_coord_gen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, 0, GX_PTIDENTITY);
    gx_cache_set_tev_order(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    gx_cache_set_tev_swap_mode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP0);
    gx_cache_set_tev_color_in(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_C0, GX_CC_TEXC, GX_CC_C1);
    gx_cache_set_tev_color_op(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
    gx_cache_set_tev_alpha_in(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_A0, GX_CA_TEXA, GX_CA_A1);
    gx_cache_set_tev_alpha_op(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
    gx_cache_set_z_mode(1, GX_ALWAYS, 0);
    gx_cache_set_blend_mode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    gxutil_set_fog_enable(0);
    gx_cache_set_cull_mode(GX_CULL_BACK);
}
/* fzgx:end sprite_setup_gx */

/* fzgx:begin sprite_load_mask_stage */
void sprite_load_mask_stage(FontDrawPacket *mask, u32 tev_stage, u32 tex_coord, u32 tex_map, u32 tex_mtx) {
    Mtx34 mtx;
    u32 tex_coord_id;
    s32 tex_mtx_id;
    u32 image;
    BitmapImages *images;
    u32 stage_id;
    f32 size;
    f32 width;
    f32 height;

    mathutil_mtxA_from_translate_xyz(mask->x, mask->y, 0.0f);
    mathutil_mtxA_scale_xyz(mask->scale_x, mask->scale_y, 1.0f);
    if (mask->rotation_z != 0) {
        mathutil_mtxA_rotate_z(mask->rotation_z);
    }
    mathutil_mtxA_invert();
    mathutil_mtxA_to_mtx(mtx.m);
    tex_coord_id = tex_coord & 0xFF;
    tex_mtx_id = tex_mtx & 0xFF;
    gx_cache_set_tex_coord_gen2(tex_coord_id, GX_TG_MTX2x4, GX_TG_TEX0, tex_mtx_id, 0, GX_PTIDENTITY);
    GXLoadTexMtxImm(&mtx, tex_mtx_id, GX_MTX2x4);
    if (mask->flags & SPRITE_PIXELS) {
        size = sprite_get_format_pixel_size(mask->format);
        width = mask->width;
        height = mask->height;
        size = width * size;
        size = height * size;
        DCFlushRange(mask->pixels, (u32)size);
        {
            u32 w = mask->width, h = mask->height;
            GXInitTexObj(&sprite_mask_tex_obj, mask->pixels, w, h, (GXTexFmt)mask->format, GX_CLAMP, GX_CLAMP, 0);
        }
        gx_cache_load_tex_obj(&sprite_mask_tex_obj, tex_map & 0xFF);
    } else {
        image = mask->image;
        images = bitmap_records[(image >> 8) & 0xFFFF].images;
        if (!(0.0f != mask->scale_x && 0.0f != mask->scale_y && images != 0)) {
            return;
        } else {
            gx_cache_load_tex_obj(images->textures[image & 0xFF], tex_map & 0xFF);
        }
    }
    stage_id = tev_stage & 0xFF;
    gx_cache_set_tev_direct(stage_id);
    gx_cache_set_tev_order(stage_id, tex_coord_id, tex_map & 0xFF, GX_COLOR_NULL);
    if ((GXTexFmt)mask->format == GX_TF_I4 || (GXTexFmt)mask->format == GX_TF_I8) {
        gx_cache_set_tev_color_in(stage_id, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_CPREV);
        gx_cache_set_tev_color_op(stage_id, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
        gx_cache_set_tev_alpha_in(stage_id, GX_CA_ZERO, GX_CA_APREV, GX_CA_TEXA, GX_CA_ZERO);
        gx_cache_set_tev_alpha_op(stage_id, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
    } else {
        gx_cache_set_tev_swap_mode_table(GX_TEV_SWAP2, GX_CH_RED, GX_CH_RED, GX_CH_RED, GX_CH_RED);
        gx_cache_set_tev_swap_mode(stage_id, GX_TEV_SWAP0, GX_TEV_SWAP2);
        gx_cache_set_tev_color_in(stage_id, GX_CC_TEXC, GX_CC_ZERO, GX_CC_CPREV, GX_CC_ZERO);
        gx_cache_set_tev_color_op(stage_id, GX_TEV_COMP_R8_GT, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
        gx_cache_set_tev_alpha_in(stage_id, GX_CA_TEXA, GX_CA_ZERO, GX_CA_APREV, GX_CA_ZERO);
        gx_cache_set_tev_alpha_op(stage_id, GX_TEV_COMP_RGB8_GT, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
    }
}
/* fzgx:end sprite_load_mask_stage */

/* fzgx:begin sprite_begin_draw */
void sprite_begin_draw(void) {
    save_perspective();
    sprite_setup_gx();
    mathutil_mtxA_from_identity();
    gxutil_load_pos_nrm_mtxA();
}
/* fzgx:end sprite_begin_draw */

/* fzgx:begin sprite_set_projection */
void sprite_set_projection(s32 perspective) {

    if (perspective != 0) {
        C_MTXPerspective(av_system_mathutil_data->projection,
                    55.0f, get_aspect_ratio(), 0.1f, 90000.0f);
        gx_cache_set_projection(av_system_mathutil_data->projection, GX_PERSPECTIVE);
    } else {
        C_MTXOrtho(av_system_mathutil_data->projection,
                    0.0f, 480.0f, 0.0f, 640.0f,
                    0.0f, 90000.0f);
        gx_cache_set_projection(av_system_mathutil_data->projection, GX_ORTHOGRAPHIC);
    }
}
/* fzgx:end sprite_set_projection */

/* fzgx:begin sprite_end_draw */
void sprite_end_draw(void) {
    restore_perspective();
    gx_cache_set_z_mode(1, GX_LEQUAL, 1);
}
/* fzgx:end sprite_end_draw */

/* fzgx:begin sprite_draw_now */
s32 sprite_draw_now(FontDrawPacket *packet) {
    FontDrawPacket local = *packet;
    s32 ret;

    sprite_begin_draw();

    if (sprite_wide_anchor_enabled != 0) {
        local.flags |= SPRITE_WIDE_ANCHOR;
        local.wide_anchor_x = sprite_wide_anchor_x;
    }

    av_system_mathutil_data->projectionKind = 0xff;

    if (local.flags & SPRITE_PIXELS) {
        ret = sprite_draw_pixels(&local);
    } else {
        ret = sprite_draw_image(&local);
    }

    restore_perspective();
    gx_cache_set_z_mode(1, GX_LEQUAL, 1);

    return ret;
}
/* fzgx:end sprite_draw_now */

/* fzgx:begin sprite_draw_pixels_now */
s32 sprite_draw_pixels_now(const FontDrawPacket *src, u32 format, u16 width, u16 height, void *pixels) {
    FontDrawPacket packet = *src;

    packet.format = format;
    packet.flags |= SPRITE_PIXELS;
    packet.width = width;
    packet.height = height;
    packet.pixels = pixels;
    return sprite_draw_now(&packet);
}
/* fzgx:end sprite_draw_pixels_now */

/* fzgx:begin sprite_draw_image */
s32 sprite_draw_image(const FontDrawPacket *self) {
    u32 index;
    BitmapImageInfo *info;
    f32 x;
    f32 y;

    if (self->flags & SPRITE_IS_MASK) {
        return 0;
    }

    bitmap_cache_load(self->image);

    index = (self->image >> 8) & 0xffff;
    if (bitmap_records[index].loaded == 0) {
        return 0;
    }

    info = &bitmap_records[index].images->info[self->image & 0xff];
    x = info->width;
    y = info->height;
    gx_cache_load_tex_obj((bitmap_records[index].images->textures[self->image & 0xff]), GX_TEXMAP0);
    sprite_draw_quad((FontDrawPacket *)self, x, y);
    return 1;
}
/* fzgx:end sprite_draw_image */

/* fzgx:begin sprite_draw_pixels */
/* the const packet lets MWCC (GC/2.x) load packet->flags ahead of the r31 save, as retail does */

s32 sprite_draw_pixels(const FontDrawPacket *packet) {
    if (packet->flags & SPRITE_IS_MASK) {
        return 0;
    }
    DCFlushRange(packet->pixels,
                 (packet->height * (packet->width * sprite_get_format_pixel_size(packet->format))));
    {
        u32 width = packet->width, height = packet->height;
        GXInitTexObj(&sprite_pixels_tex_obj, packet->pixels, width, height, packet->format, GX_CLAMP, GX_CLAMP, 0);
    }
    GXInitTexObjLOD(&sprite_pixels_tex_obj, GX_NEAR, GX_NEAR, 0.0f, 0.0f, 0.0f, 0, 0, GX_ANISO_1);
    gx_cache_load_tex_obj(&sprite_pixels_tex_obj, GX_TEXMAP0);
    sprite_draw_quad((FontDrawPacket *)packet, packet->width, packet->height);
    return 1;
}
/* fzgx:end sprite_draw_pixels */

/* fzgx:begin sprite_draw_quad */
#include "dolphin/gx.h"
#include "dolphin/GXVert.h"

static inline void draw_vertex(Vec3 *v, f32 u, f32 t) {
    f32 z = v->z;
    f32 y = v->y;
    f32 x = v->x;
    GXPosition3f32(x, y, z);
    GXTexCoord2f32(u, t);
}

static inline u32 sprite_is_perspective(FontDrawPacket *packet) {
    u32 result = (packet->flags >> 18) & 1;
    return result;
}

void sprite_draw_quad(FontDrawPacket *sprite_packet, f32 quad_width, f32 quad_height) {
    MathutilData *mathutil;
    f32 x;
    Vec3 *corners;
    u8 perspective;
    f32 y, depth, u0, u1, v0, v1;
    GXColor add_color, color;
    u32 flags;
    DrawFields *packet = (DrawFields *)sprite_packet;
    perspective = sprite_is_perspective(sprite_packet);
    mathutil = av_system_mathutil_data;
    x = 0.0f;
    corners = (Vec3 *)mathutil->quadCorners;
    psvec_fill4(corners, x);
    if (perspective) {
        C_MTXPerspective(av_system_mathutil_data->projection, 55.0f, get_aspect_ratio(),
            0.1f, 90000.0f);
        gx_cache_set_projection(av_system_mathutil_data->projection, GX_PERSPECTIVE);
    } else {
        C_MTXOrtho(av_system_mathutil_data->projection, x, 480.0f,
            x, 640.0f, x, 90000.0f);
        gx_cache_set_projection(av_system_mathutil_data->projection, GX_ORTHOGRAPHIC);
    }
    flags = sprite_packet->flags;
    av_system_mathutil_data->projectionKind = perspective;
    if ((flags & SPRITE_MASKED) && packet->mask) {
        gx_cache_set_num_tex_gens(2);
        gx_cache_set_num_tev_stages(2);
        sprite_load_mask_stage(packet->mask, 1, 1, 1, 0x21);
    } else {
        gx_cache_set_num_tev_stages(1);
    }
    x = packet->x;
    y = packet->y;
    depth = -packet->z;
    u0 = packet->u0;
    u1 = packet->u1;
    v0 = packet->v0;
    v1 = packet->v1;
    switch (sprite_packet->flags & 3) {
    case 0:
    case 1:
    default:
        corners[0].x = corners[2].x = 0.0f;
        corners[1].x = corners[3].x = quad_width;
        break;
    case 2: {
        f32 bottom;
        f32 top;
        top = -quad_width / 2.0;
        bottom = quad_width / 2.0;
        corners[0].x = corners[2].x = top;
        corners[1].x = corners[3].x = bottom;
        break;
    }
    case 3: {
        f32 bottom;
        f32 top;
        top = -quad_width;
        bottom = 0.0f;
        corners[0].x = corners[2].x = top;
        corners[1].x = corners[3].x = bottom;
        break;
    }
    }
    switch ((sprite_packet->flags >> 2) & 3) {
    case 0:
    case 1:
    default:
        corners[0].y = corners[1].y = 0.0f;
        corners[2].y = corners[3].y = quad_height;
        break;
    case 2: {
        f32 bottom;
        f32 top;
        top = -quad_height / 2.0;
        bottom = quad_height / 2.0;
        corners[0].y = corners[1].y = top;
        corners[2].y = corners[3].y = bottom;
        break;
    }
    case 3: {
        f32 bottom;
        f32 top;
        top = -quad_height;
        bottom = 0.0f;
        corners[0].y = corners[1].y = top;
        corners[2].y = corners[3].y = bottom;
        break;
    }
    }
    if ((sprite_packet->flags & SPRITE_WIDE_ANCHOR) && (screen_get_mode() == SCREEN_WIDE || screen_get_mode() == SCREEN_LETTERBOX)) {
        mathutil_mtxA_from_translate_xyz(packet->wide_anchor_x, 0.0f, 0.0f);
        mathutil_mtxA_scale_xyz(0.75f, 1.0f, 1.0f);
        mathutil_mtxA_translate_xyz(x - packet->wide_anchor_x, y, 0.0f);
    } else {
        mathutil_mtxA_from_translate_xyz(x, y, 0.0f);
    }
    if (packet->angle_z)
        mathutil_mtxA_rotate_z((s16)-packet->angle_z);
    if (packet->angle_y)
        mathutil_mtxA_rotate_y((s16)-packet->angle_y);
    mathutil_mtxA_scale_xyz(packet->scale_x, packet->scale_y, 1.0f);
    mathutil_mtxA_tf_point(&corners[0], &corners[0]);
    mathutil_mtxA_tf_point(&corners[1], &corners[1]);
    mathutil_mtxA_tf_point(&corners[2], &corners[2]);
    mathutil_mtxA_tf_point(&corners[3], &corners[3]);
    font_apply_style(sprite_packet, (void *)corners);
    if (perspective) {
        f32 scratch;
        f32 scale;
        f32 cy;
        f32 cx;
        f32 vx;
        scale = 0.002405626 * packet->z;
        vx = corners[0].x;
        cx = 320.0f;
        cy = 240.0f;
        scratch = vx - cx;
        corners[0].x = scratch * scale;
        scratch = corners[0].y - cy;
        corners[0].y = -(scratch * scale);
        scratch = corners[1].x - cx;
        corners[1].x = scratch * scale;
        scratch = corners[1].y - cy;
        corners[1].y = -(scratch * scale);
        scratch = corners[2].x - cx;
        corners[2].x = scratch * scale;
        scratch = corners[2].y - cy;
        corners[2].y = -(scratch * scale);
        scratch = corners[3].x - cx;
        corners[3].x = scratch * scale;
        scratch = corners[3].y - cy;
        corners[3].y = -(scratch * scale);
    }
    if (sprite_packet->flags & SPRITE_FLIP_X) {
        u0 = packet->u1;
        u1 = packet->u0;
    }
    if (sprite_packet->flags & SPRITE_FLIP_Y) {
        v0 = packet->v1;
        v1 = packet->v0;
    }
    if (!(sprite_packet->flags & SPRITE_PIXELS) && !(sprite_packet->flags & SPRITE_FULL_COLOR) &&
        (bitmap_get_image_format(packet->image) == 0 || bitmap_get_image_format(packet->image) == 1)) {
        color.r = 0;
        color.g = 0;
        color.b = 0;
        color.a = 255.0f * packet->alpha;
        add_color.r = MIN(packet->color.r + packet->add_color.r, 255);
        add_color.g = MIN(packet->color.g + packet->add_color.g, 255);
        add_color.b = MIN(packet->color.b + packet->add_color.b, 255);
        add_color.a = 0;
        GXSetTevColor(GX_TEVREG0, color);
        GXSetTevColor(GX_TEVREG1, add_color);
    } else {
        color.r = packet->color.r;
        color.g = packet->color.g;
        color.b = packet->color.b;
        color.a = 255.0f * packet->alpha;
        GXSetTevColor(GX_TEVREG0, color);
        GXSetTevColor(GX_TEVREG1, packet->add_color);
    }
    if ((sprite_packet->flags & SPRITE_CALLBACK) && packet->callback)
        packet->callback(sprite_packet, corners);
    if (!perspective) {
        corners[0].z = corners[1].z = corners[2].z = corners[3].z = depth;
    }
    GXBegin(GX_QUADS, GX_VTXFMT7, 4);
    draw_vertex(&corners[0], u0, v0);
    draw_vertex(&corners[1], u1, v0);
    draw_vertex(&corners[3], u1, v1);
    draw_vertex(&corners[2], u0, v1);
    gx_cache_set_tev_swap_mode(GX_TEVSTAGE1, GX_TEV_SWAP0, GX_TEV_SWAP0);
    if ((sprite_packet->flags & SPRITE_MASKED) && packet->mask) {
        sprite_setup_gx();
        gx_cache_set_num_tex_gens(1);
        gx_cache_set_tev_swap_mode(GX_TEVSTAGE1, GX_TEV_SWAP0, GX_TEV_SWAP0);
    }
    if (sprite_packet->flags & SPRITE_CALLBACK) {
        u32 height;
        sprite_setup_gx();
        height = screen_get_xfb_height();
        gx_cache_set_scissor(0, 0, screen_get_fb_width(), height);
    }
}
/* fzgx:end sprite_draw_quad */

/* fzgx:begin sprite_clear_buffer */
/* sprite packet buffer */
#define SPRITE_CAPACITY VERSION_SELECT(0x400, 0x600, 0x400)
FontDrawPacket sprite_default_buf[SPRITE_CAPACITY];
u32 sprite_buf_capacity = SPRITE_CAPACITY;
FontDrawPacket *sprite_buf = sprite_default_buf;
f32 sprite_alpha_scale = 1.0f;
u16 sprite_saved_buf_count;
u16 sprite_buf_count;

/* Switches to another packet buffer; the default one must be active. The USA and Japan links strip this
   function and the next one, which only PAL calls. */
void SprBufChg(FontDrawPacket *packets, u32 capacity) {
    if (sprite_buf != sprite_default_buf) {
        OSPanic("sprite.c", 889, "You must do SprBufUnChg() before using SprBufChg()");
    }
    sprite_saved_buf_count = sprite_buf_count;
    sprite_buf = packets;
    sprite_buf_count = 0;
    sprite_buf_capacity = capacity;
}

/* Goes back to the default buffer and the packet count it had. */
void SprBufUnChg(void) {
    sprite_buf = sprite_default_buf;
    sprite_buf_count = sprite_saved_buf_count;
    sprite_buf_capacity = SPRITE_CAPACITY;
}

// Drop all buffered sprites.

void sprite_clear_buffer(void) {
    sprite_buf_count = 0;
}
/* fzgx:end sprite_clear_buffer */

/* fzgx:begin SprToBuf */
int SprToBuf(FontDrawPacket *input) {
    if (input->image >= 0xffff0000u)
        return 0;
    if (input->flags & SPRITE_DRAW_NOW) {
        return sprite_draw_now(input);
    } else {
        u16 count = sprite_buf_count;
        FontDrawPacket *dst;
        if (count >= sprite_buf_capacity) {
            if (!sprite_buf_over_reported) {
                OSReport("*** SprToBuf : SPRITE BUFFER OVER !! ***\n");
                sprite_buf_over_reported = 1;
            }
            return 0;
        }
        dst = &sprite_buf[count];
        mem_util_copy(dst, input, sizeof(FontDrawPacket));
        dst->x += sprite_get_offset_x();
        dst->y += sprite_get_offset_y();
        dst->alpha *= sprite_get_alpha_scale();
        if (sprite_wide_anchor_enabled) {
            dst->flags |= SPRITE_WIDE_ANCHOR;
            dst->wide_anchor_x = sprite_wide_anchor_x;
        }
        sprite_buf_count++;
        return 1;
    }
}
/* fzgx:end SprToBuf */

/* fzgx:begin sprite_add_pixels */
s32 sprite_add_pixels(const FontDrawPacket *obj, u32 format, u16 width, u16 height, void *pixels) {
    FontDrawPacket *entry;
    u16 index;

    if (obj->image >= 0xffff0000) {
        return 0;
    }
    index = sprite_buf_count;
    if (index >= sprite_buf_capacity) {
        return 0;
    }

    entry = &sprite_buf[index];
    mem_util_copy(entry, obj, sizeof(FontDrawPacket));
    entry->flags |= SPRITE_PIXELS;
    entry->format = format;
    entry->width = width;
    entry->height = height;
    entry->pixels = pixels;

    if (sprite_wide_anchor_enabled != 0) {
        entry->flags |= SPRITE_WIDE_ANCHOR;
        entry->wide_anchor_x = sprite_wide_anchor_x;
    }

    sprite_buf_count++;
    return 1;
}
/* fzgx:end sprite_add_pixels */

/* fzgx:begin sprite_draw_buffer */
void sprite_draw_buffer(void) {
    u16 *a;
    s32 i;
    a = game_scene_work->sorted_packets;
    for (i = 0; i < sprite_buf_count; i++) {
        a[i] = i;
    }
    qsort(a, sprite_buf_count, 2, (int (*)(const void *, const void *))sprite_compare_z);
    sprite_begin_draw();
    av_system_mathutil_data->projectionKind = 0xFF;
    for (i = 0; i < sprite_buf_count; i++) {
        FontDrawPacket *packet = &sprite_buf[a[i]];
        if (packet->flags & SPRITE_IS_MASK) continue;
        if (packet->flags & SPRITE_FONT_GLYPH) {
            TEXSprPut_Sub(packet);
        } else if (packet->flags & SPRITE_PIXELS) {
            sprite_draw_pixels(packet);
        } else {
            sprite_draw_image(packet);
        }
    }
    restore_perspective();
    gx_cache_set_z_mode(1, GX_LEQUAL, 1);
    sprite_buf_count = 0;
}
/* fzgx:end sprite_draw_buffer */

/* fzgx:begin sprite_draw_nine_slice */
void sprite_draw_nine_slice(FontDrawPacket *packet, f32 width, f32 height, f32 a, f32 b) {
    sprite_draw_nine_slice_margins(packet, width, height, a, a, b, b);
}
/* fzgx:end sprite_draw_nine_slice */

/* fzgx:begin sprite_draw_nine_slice_margins */

void sprite_draw_nine_slice_margins(FontDrawPacket *packet, f32 width, f32 height, f32 margin_left, f32 margin_right, f32 margin_top, f32 margin_bottom) {
    FontDrawPacket part;
    f32 center_x;
    f32 top_y;
    f32 center_scale_x;
    f32 center_scale_y;
    f32 src_right_x;
    f32 right_x;
    f32 src_center_width;
    f32 src_bottom_y;
    f32 bottom_y;
    f32 half;
    f32 src_center_height;
    f32 image_width;
    f32 inner_h;
    f32 left_x;
    f32 middle_y;
    u32 flags;
    u32 x_align;
    u32 y_align;

    image_width = bitmap_get_image_width(packet->image);
    src_center_height = (bitmap_get_image_height(packet->image) - margin_top) - margin_bottom;
    src_center_width = (image_width - margin_left) - margin_right;
    right_x = (width - margin_left) - margin_right;
    inner_h = (height - margin_top) - margin_bottom;
    if (width <= 0.0f || height <= 0.0f || src_center_width <= 0.0f || src_center_height <= 0.0f || right_x <= 0.0f || inner_h <= 0.0f || margin_left < 0.0f || margin_right < 0.0f || margin_top < 0.0f || margin_bottom < 0.0f) {
        return;
    }
    {
        flags = packet->flags;
        x_align = flags & 3;
        switch (x_align) {
        case 1:
        default:
            left_x = packet->x;
            break;
        case 2:
            half = width / 2.0f;
            left_x = packet->x - half;
            break;
        case 3:
            left_x = packet->x - width;
            break;
        }
        y_align = (flags >> 2U) & 3;
        switch (y_align) {
        case 1:
        default:
            top_y = packet->y;
            break;
        case 2:
            half = height / 2.0f;
            top_y = packet->y - half;
            break;
        case 3:
            top_y = packet->y - height;
            break;
        }
        part = *packet;
        sprite_set_image_rect(&part, packet->image, 0, 0, margin_left, margin_top);
        part.x = left_x;
        part.y = top_y;
        part.flags &= ~SPRITE_ANCHOR_MASK;
        SprToBuf(&part);
        part = *packet;
        sprite_set_image_rect(&part, packet->image, margin_left, 0, src_center_width, margin_top);
        center_scale_x = right_x;
        center_scale_x /= src_center_width;
        part.y = top_y;
        center_x = left_x + margin_left;
        part.flags &= ~SPRITE_ANCHOR_MASK;
        part.x = center_x;
        part.scale_x *= center_scale_x;
        SprToBuf(&part);
        part = *packet;
        src_right_x = margin_left;
        src_right_x += src_center_width;
        sprite_set_image_rect(&part, packet->image, src_right_x, 0, margin_right, margin_top);
        right_x += center_x;
        part.y = top_y;
        part.x = right_x;
        part.flags &= ~SPRITE_ANCHOR_MASK;
        SprToBuf(&part);
        part = *packet;
        sprite_set_image_rect(&part, packet->image, 0, margin_top, margin_left, src_center_height);
        center_scale_y = inner_h / src_center_height;
        part.x = left_x;
        middle_y = top_y + margin_top;
        part.flags &= ~SPRITE_ANCHOR_MASK;
        part.y = middle_y;
        part.scale_y *= center_scale_y;
        SprToBuf(&part);
        part = *packet;
        sprite_set_image_rect(&part, packet->image, margin_left, margin_top, src_center_width, src_center_height);
        part.x = center_x;
        part.y = middle_y;
        part.scale_x *= center_scale_x;
        part.scale_y *= center_scale_y;
        part.flags &= ~SPRITE_ANCHOR_MASK;
        SprToBuf(&part);
        part = *packet;
        sprite_set_image_rect(&part, packet->image, src_right_x, margin_top, margin_right, src_center_height);
        part.x = right_x;
        part.y = middle_y;
        part.scale_y *= center_scale_y;
        part.flags &= ~SPRITE_ANCHOR_MASK;
        SprToBuf(&part);
        part = *packet;
        src_bottom_y = margin_top + src_center_height;
        sprite_set_image_rect(&part, packet->image, 0, src_bottom_y, margin_left, margin_bottom);
        bottom_y = inner_h + middle_y;
        part.x = left_x;
        part.y = bottom_y;
        part.flags &= ~SPRITE_ANCHOR_MASK;
        SprToBuf(&part);
        part = *packet;
        sprite_set_image_rect(&part, packet->image, margin_left, src_bottom_y, src_center_width, margin_bottom);
        part.x = center_x;
        part.y = bottom_y;
        part.scale_x *= center_scale_x;
        part.flags &= ~SPRITE_ANCHOR_MASK;
        SprToBuf(&part);
        part = *packet;
        sprite_set_image_rect(&part, packet->image, src_right_x, src_bottom_y, margin_right, margin_bottom);
        part.x = right_x;
        part.y = bottom_y;
        part.flags &= ~SPRITE_ANCHOR_MASK;
        SprToBuf(&part);
    }
}

/* fzgx:end sprite_draw_nine_slice_margins */

/* fzgx:begin sprite_draw_tiled */
void sprite_draw_tiled(FontDrawPacket *obj, f32 dx, f32 dy) {
    FontDrawPacket work;
    s32 x;
    s32 y;
    s32 x_start;
    s32 x_end;
    s32 y_end;
    s32 width;
    s32 height;
    s32 y_start;

    x_start = obj->x;
    x_end = obj->x + dx;
    y_start = obj->y;
    y_end = obj->y + dy;

    width = obj->scale_x * bitmap_get_image_width(obj->image);
    height = obj->scale_y * bitmap_get_image_height(obj->image);

    for (y = y_start; y < y_end; y += height) {
        for (x = x_start; x < x_end; x += width) {
            s32 h;
            s32 w;

            work = *obj;
            h = MIN(y_end - y, height);
            w = MIN(x_end - x, width);
            sprite_set_image_rect(&work, obj->image, 0, 0, w, h);
            work.x = x;
            work.y = y;
            SprToBuf(&work);
        }
    }
}
/* fzgx:end sprite_draw_tiled */

/* fzgx:begin sprite_draw_nine_slice_tiled */


void sprite_draw_nine_slice_tiled(FontDrawPacket *sprite_packet, s32 border_width, s32 border_height, s32 width, s32 height) {
    FontDrawPacket *obj = sprite_packet;
    f32 texBottom;
    u32 dst_height;
    f32 ratioX;
    u32 dst_width;
    s32 positive_mask;
    u32 corner_width;
    u32 corner_height;
    u32 min_width;
    f32 posX;
    f32 posRX;
    u32 min_height;
    f32 texRight;
    f32 rightX;
    f32 bottomY;
    f32 innerX;
    f32 innerY;
    f32 remainderX;
    f32 bottomTexY;
    f32 image_height;
    f32 ratioY;
    f32 rightTexX;
    f32 posRY;
    f32 image_width;
    u32 image_height_int;
    u32 flags;
    u32 x_align;
    f32 src_center_width;
    f32 src_center_height;
    f32 inner_width;
    f32 inner_height;
    f32 left_x;
    f32 y;
    f32 remainderY;
    f32 posY;
    s16 i;
    s16 count;
    FontDrawPacket packet;
    u16 raw_image_width;
    u16 raw_image_height;
    positive_mask = ((-border_width) & ~border_width) >> 31;
    corner_width = border_width & positive_mask;
    min_width = corner_width << 1;
    corner_height = border_height & (((-border_height) & ~border_height) >> 31);
    dst_width = min_width;
    if (width > (s32)min_width) {
        dst_width = width;
    }
    min_height = corner_height << 1;
    dst_height = min_height;
    if (height > (s32)min_height) {
        dst_height = height;
    }
    raw_image_width = bitmap_get_image_width(*(u32 *)(sprite_packet));
    image_width = (u32)(raw_image_width & 0xFFFF);
    raw_image_height = bitmap_get_image_height(*(u32 *)(sprite_packet));
    image_height_int = raw_image_height & 0xFFFF;
    flags = obj->flags;
    x_align = flags & 0x3;
    image_height = image_height_int;
    src_center_width = image_width - (s32)min_width;
    src_center_height = image_height - (s32)min_height;
    inner_width = (s32)(dst_width - min_width);
    inner_height = (s32)(dst_height - min_height);
    switch (x_align) {
    case 1:
    default: left_x = obj->x; break;
    case 2: left_x = obj->x - ((s32)dst_width / 2); break;
    case 3: left_x = obj->x - (s32)dst_width; break;
    }
    switch ((flags >> 2) & 3) {
    case 1:
    default: y = obj->y; break;
    case 2: y = obj->y - ((s32)dst_height / 2); break;
    case 3: y = obj->y - (s32)dst_height; break;
    }
    packet = *sprite_packet;
    sprite_set_image_rect(&packet, sprite_packet->image, (s16)0, (s16)0, (s16)corner_width, (s16)corner_height);
    packet.x = left_x;
    packet.y = y;
    packet.flags &= ~SPRITE_ANCHOR_MASK;
    SprToBuf(&packet);

    packet = *sprite_packet;
    texRight = image_width - (s32)corner_width;
    sprite_set_image_rect(&packet, sprite_packet->image, (s16)texRight, (s16)0, (s16)corner_width, (s16)corner_height);
    innerX = left_x + (s32)corner_width;
    rightX = inner_width + innerX;
    packet.x = rightX;
    packet.y = y;
    packet.flags &= ~SPRITE_ANCHOR_MASK;
    SprToBuf(&packet);

    packet = *sprite_packet;
    texBottom = image_height - (s32)corner_height;
    sprite_set_image_rect(&packet, sprite_packet->image, (s16)0, (s16)texBottom, (s16)corner_width, (s16)corner_height);
    innerY = y + (s32)corner_height;
    bottomY = inner_height + innerY;
    packet.x = left_x;
    packet.y = bottomY;
    packet.flags &= ~SPRITE_ANCHOR_MASK;
    SprToBuf(&packet);

    packet = *sprite_packet;
    sprite_set_image_rect(&packet, sprite_packet->image, (s16)texRight, (s16)texBottom, (s16)corner_width, (s16)corner_height);
    packet.x = rightX;
    packet.y = bottomY;
    packet.flags &= ~SPRITE_ANCHOR_MASK;
    SprToBuf(&packet);

    packet = *sprite_packet;
    sprite_set_image_rect(&packet, sprite_packet->image, (s16)corner_width, (s16)corner_height, (s16)src_center_width, (s16)src_center_height);
    ratioX = inner_width / src_center_width;
    ratioY = inner_height / src_center_height;
    packet.x = innerX;
    packet.y = innerY;
    packet.flags &= ~SPRITE_ANCHOR_MASK;
    packet.scale_x *= ratioX;
    packet.scale_y *= ratioY;
    SprToBuf(&packet);

    if (0.0f != inner_width) {
        count = ratioX;
        bottomTexY = (s32)corner_height + src_center_height;
        for (i = 0; i < count; i++) {
            packet = *sprite_packet;
            sprite_set_image_rect(&packet, sprite_packet->image, (s16)corner_width, (s16)0, (s16)src_center_width, (s16)corner_height);
            posX = innerX + (i * src_center_width);
            packet.x = posX;
            packet.y = y;
            packet.flags &= ~SPRITE_ANCHOR_MASK;
            SprToBuf(&packet);
            packet = *sprite_packet;
            sprite_set_image_rect(&packet, sprite_packet->image, (s16)corner_width, (s16)bottomTexY, (s16)src_center_width, (s16)corner_height);
            packet.x = posX;
            packet.y = bottomY;
            packet.flags &= ~SPRITE_ANCHOR_MASK;
            SprToBuf(&packet);
        }
        remainderX = inner_width - (src_center_width * count);
        packet = *sprite_packet;
        sprite_set_image_rect(&packet, sprite_packet->image, (s16)corner_width, (s16)0, (s16)remainderX, (s16)corner_height);
        posRX = innerX + (i * src_center_width);
        packet.x = posRX;
        packet.y = y;
        packet.flags &= ~SPRITE_ANCHOR_MASK;
        SprToBuf(&packet);
        packet = *sprite_packet;
        sprite_set_image_rect(&packet, sprite_packet->image, (s16)corner_width, (s16)bottomTexY, (s16)remainderX, (s16)corner_height);
        packet.x = posRX;
        packet.y = bottomY;
        packet.flags &= ~SPRITE_ANCHOR_MASK;
        SprToBuf(&packet);
    }
    if (0.0f != inner_height) {
        s16 iY;
        s16 countY;
        countY = ratioY;
        rightTexX = (s32)corner_width + src_center_width;
        for (iY = 0; iY < countY; iY++) {
            packet = *sprite_packet;
            sprite_set_image_rect(&packet, sprite_packet->image, (s16)0, (s16)corner_height, (s16)corner_width, (s16)src_center_height);
            posY = innerY + (iY * src_center_height);
            packet.x = left_x;
            packet.y = posY;
            packet.flags &= ~SPRITE_ANCHOR_MASK;
            SprToBuf(&packet);
            packet = *sprite_packet;
            sprite_set_image_rect(&packet, sprite_packet->image, (s16)rightTexX, (s16)corner_height, (s16)corner_width, (s16)src_center_height);
            packet.x = rightX;
            packet.y = posY;
            packet.flags &= ~SPRITE_ANCHOR_MASK;
            SprToBuf(&packet);
        }
        remainderY = inner_height - (src_center_height * countY);
        packet = *sprite_packet;
        sprite_set_image_rect(&packet, sprite_packet->image, (s16)0, (s16)corner_height, (s16)corner_width, (s16)remainderY);
        posRY = innerY + (iY * src_center_height);
        packet.x = left_x;
        packet.y = posRY;
        packet.flags &= ~SPRITE_ANCHOR_MASK;
        SprToBuf(&packet);
        packet = *sprite_packet;
        sprite_set_image_rect(&packet, sprite_packet->image, (s16)rightTexX, (s16)corner_height, (s16)corner_width, (s16)remainderY);
        packet.x = rightX;
        packet.y = posRY;
        packet.flags &= ~SPRITE_ANCHOR_MASK;
        SprToBuf(&packet);
    }
}
/* fzgx:end sprite_draw_nine_slice_tiled */

/* fzgx:begin sprite_set_cell_grid */

// Describe the grid of cells in an image, for sprite_set_cell.

void sprite_set_cell_grid(s16 origin_x, s16 origin_y, s16 width, s16 height, s16 columns, s16 rows) {
    sprite_cell_origin_x = origin_x;
    sprite_cell_origin_y = origin_y;
    sprite_cell_width = width;
    sprite_cell_height = height;
    sprite_cell_columns = columns;
    sprite_cell_rows = rows;
}
/* fzgx:end sprite_set_cell_grid */

/* fzgx:begin sprite_set_cell */
static inline int in_range(int value, int lower, int upper)
{
    if (value > upper) {
        return 0;
    }
    return value >= lower;
}

void sprite_set_cell(FontDrawPacket *packet, u32 image, s16 x, s16 y)
{
    int max_x = sprite_cell_columns - 1;
    int max_y;
    int coordinate = x;
    if (!in_range(coordinate, 0, max_x)) {
        if (x < 0) {
            coordinate = 0;
        } else if (coordinate > max_x) {
            coordinate = max_x;
        }
        x = coordinate;
    }
    max_y = sprite_cell_rows - 1;
    coordinate = y;
    if (!in_range(coordinate, 0, max_y)) {
        if (y < 0) {
            coordinate = 0;
        } else if (coordinate > max_y) {
            coordinate = max_y;
        }
        y = coordinate;
    }
    sprite_set_image_rect(packet, image, sprite_cell_origin_x + x * sprite_cell_width,
        sprite_cell_origin_y + y * sprite_cell_height,
        sprite_cell_width, sprite_cell_height);
}
/* fzgx:end sprite_set_cell */

/* fzgx:begin sprite_set_image_rect */
void sprite_set_image_rect(FontDrawPacket *packet, u32 image, s16 x, s16 y, s16 width, s16 height) {
    f32 inv_height, inv_width;
    s32 texture_height, texture_width;
    packet->image = image;
    texture_height = (s16)bitmap_get_image_height(image);
    texture_width = (s16)bitmap_get_image_width(image);
    inv_width = 1.0f / texture_width;
    inv_height = 1.0f / texture_height;
    {
        f32 v, u, sy, sx;
        sx = width * inv_width;
        sy = height * inv_height;
        u = x * inv_width;
        v = y * inv_height;
        packet->scale_x *= sx;
        packet->scale_y *= sy;
        packet->u0 = u;
        packet->v0 = v;
    }
    packet->u1 = inv_width * (x + width);
    packet->v1 = inv_height * (y + height);
}
/* fzgx:end sprite_set_image_rect */

/* fzgx:begin sprite_set_rect */
void sprite_set_rect(FontDrawPacket *p, s16 x, s16 y, s16 width, s16 height, s16 texture_width, s16 texture_height) { f32 inv_height, inv_width;
    inv_width = 1.0f / texture_width;
    inv_height = 1.0f / texture_height;
    p->scale_x *= width * inv_width;
    p->scale_y *= height * inv_height;
    p->u0 = x * inv_width;
    p->v0 = y * inv_height;
    p->u1 = inv_width * (x + width);
    p->v1 = inv_height * (y + height);
}
/* fzgx:end sprite_set_rect */

/* fzgx:begin sprite_add_mask */
void sprite_add_mask(const FontDrawPacket *src) {
    FontDrawPacket packet = *src;

    sprite_last_mask = &sprite_buf[sprite_buf_count];
    packet.flags |= SPRITE_IS_MASK;
    SprToBuf(&packet);
}
/* fzgx:end sprite_add_mask */

/* fzgx:begin sprite_use_mask */
void sprite_use_mask(FontDrawPacket *packet) {
    packet->mask = sprite_last_mask;
    packet->flags |= SPRITE_MASKED;
}
/* fzgx:end sprite_use_mask */

/* fzgx:begin sprite_get_format_pixel_size */
f32 sprite_get_format_pixel_size(u32 format) {
    switch (format) {
    case 0:
    case 14:
        return 0.5f;
    case 1:
    case 2:
    case 17:
        return 1.0f;
    case 3:
    case 4:
    case 5:
    case 19:
        return 2.0f;
    case 6:
    case 22:
        return 4.0f;
    default:
        return 0.0f;
    }
}

/* ordinal suffixes: rows 1st, 2nd, 3rd, nth; one column per language (PAL drops the French one) */
#define FRENCH_SUFFIX VERSION_SELECT(".", "", ".")

char *ordinal_suffixes[4][6] = {
    {"st", ".", FRENCH_SUFFIX, ".", ".", ""},
    {"nd", ".", FRENCH_SUFFIX, ".", ".", ""},
    {"rd", ".", FRENCH_SUFFIX, ".", ".", ""},
    {"th", ".", FRENCH_SUFFIX, ".", ".", ""},
};
/* fzgx:end sprite_get_format_pixel_size */

/* fzgx:begin sprite_to_viewport_x */
f32 sprite_to_viewport_x(f32 x) {
    f32 viewport[6];
    f32 left;
    f32 width;

    GXGetViewportv(viewport);
    left = viewport[0];
    width = viewport[2];
    return x * width / screen_get_fb_width() + 640.0f * left / screen_get_fb_width();
}
/* fzgx:end sprite_to_viewport_x */

/* fzgx:begin sprite_to_viewport_y */
f32 sprite_to_viewport_y(f32 y) {
    f32 viewport[6];
    f32 top;
    f32 height;

    GXGetViewportv(viewport);
    top = viewport[1];
    height = viewport[3];
    return y * height / screen_get_xfb_height() + 480.0f * top / screen_get_xfb_height();
}
/* fzgx:end sprite_to_viewport_y */

/* fzgx:begin sprite_to_viewport_width */
f32 sprite_to_viewport_width(f32 w) {
    f32 viewport[6];
    f32 width;

    GXGetViewportv(viewport);
    width = viewport[2];
    return w * width / screen_get_fb_width();
}
/* fzgx:end sprite_to_viewport_width */

/* fzgx:begin sprite_to_viewport_height */
f32 sprite_to_viewport_height(f32 h) {
    f32 viewport[6];
    f32 height;

    GXGetViewportv(viewport);
    height = viewport[3];
    return h * height / screen_get_xfb_height();
}
/* fzgx:end sprite_to_viewport_height */

/* fzgx:begin sprite_object_to_viewport */
void sprite_object_to_viewport(Sprite *obj) {
    obj->packet.x = sprite_to_viewport_x(obj->packet.x);
    obj->packet.y = sprite_to_viewport_y(obj->packet.y);
    obj->packet.scale_x = sprite_to_viewport_width(obj->packet.scale_x);
    obj->packet.scale_y = sprite_to_viewport_height(obj->packet.scale_y);
}
/* fzgx:end sprite_object_to_viewport */

/* fzgx:begin sprite_draw_in_viewport */
void sprite_draw_in_viewport(FontDrawPacket *src) {
    FontDrawPacket packet;

    packet = *src;
    packet.x = sprite_to_viewport_x(packet.x);
    packet.y = sprite_to_viewport_y(packet.y);
    packet.scale_x = sprite_to_viewport_width(packet.scale_x);
    packet.scale_y = sprite_to_viewport_height(packet.scale_y);
    SprToBuf(&packet);
}
/* fzgx:end sprite_draw_in_viewport */

/* fzgx:begin sprite_set_wide_anchor */
void sprite_set_wide_anchor(u32 value) {
    sprite_wide_anchor_enabled = 1;
    sprite_wide_anchor_x = value;
}
/* fzgx:end sprite_set_wide_anchor */

/* fzgx:begin sprite_clear_wide_anchor */
void sprite_clear_wide_anchor(void) {
    sprite_wide_anchor_enabled = 0;
    sprite_wide_anchor_x = 0;
}
/* fzgx:end sprite_clear_wide_anchor */

/* fzgx:begin sprite_save_wide_anchor */
void sprite_save_wide_anchor(void) {
    u32 anchor_enabled;
    u32 anchor_x;

    anchor_enabled = sprite_wide_anchor_enabled;
    anchor_x = sprite_wide_anchor_x;
    sprite_saved_wide_anchor_enabled = anchor_enabled;
    sprite_saved_wide_anchor_x = anchor_x;
}
/* fzgx:end sprite_save_wide_anchor */

/* fzgx:begin sprite_restore_wide_anchor */
void sprite_restore_wide_anchor(void) {
    u32 anchor_enabled;
    u32 anchor_x;

    anchor_enabled = sprite_saved_wide_anchor_enabled;
    anchor_x = sprite_saved_wide_anchor_x;
    sprite_wide_anchor_enabled = anchor_enabled;
    sprite_wide_anchor_x = anchor_x;
}
/* fzgx:end sprite_restore_wide_anchor */

/* fzgx:begin sprite_get_wide_x */
f32 sprite_get_wide_x(s32 value) {
    s32 base;
    f32 scaled;

    if (screen_is_wide() && sprite_wide_anchor_enabled != 0) {
        base = sprite_wide_anchor_x;
        scaled = (value - base) * 0.75f;
        return base + scaled;
    }
    return value;
}
/* fzgx:end sprite_get_wide_x */

/* fzgx:begin sprite_get_wide_width */
// A width, times 0.75 on a wide screen with the wide anchor on.

f32 sprite_get_wide_width(s32 value) {
    if (screen_is_wide() && sprite_wide_anchor_enabled != 0) {
        return 0.75f * value;
    }

    return value;
}
/* fzgx:end sprite_get_wide_width */

/* fzgx:begin sprite_skew_callback */
void sprite_skew_callback(const FontDrawPacket *packet, FontVertex *vertex) {
    f32 addend;
    f32 current;

    current = vertex[0].x;
    addend = packet->vertex_callback_param;
    current += addend;
    vertex[0].x = current;
    current = vertex[1].x;
    current += addend;
    vertex[1].x = current;
}
/* fzgx:end sprite_skew_callback */

/* fzgx:begin sprite_two_color_callback */
void sprite_two_color_callback(const FontDrawPacket *packet, FontVertex *vertices) {
    GXColor add;
    GXColor color;

    color.r = packet->color.r;
    color.g = packet->color.g;
    color.b = packet->color.b;
    color.a = 255.0f * packet->alpha;
    add.r = packet->color_add.r;
    add.g = packet->color_add.g;
    add.b = packet->color_add.b;
    add.a = 0;
    GXSetTevColor(GX_TEVREG0, color);
    GXSetTevColor(GX_TEVREG1, add);
    gx_cache_set_tev_color_in(GX_TEVSTAGE0, GX_CC_C1, GX_CC_C0, GX_CC_TEXC, GX_CC_ZERO);
    gx_cache_set_tev_alpha_in(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_A0);
}
/* fzgx:end sprite_two_color_callback */

/* fzgx:begin sprite_outline_callback */
#if VERSION == VERSION_PAL
#define OUTLINE_VERTEX(x, y, u, v)                                                                                      \
    GXPosition3f32(x, y, -(0.1f + sprite_packet->z));                                                                           \
    GXTexCoord2f32(u, v)
#else
#define OUTLINE_VERTEX(x, y, u, v)                                                                                      \
    GXPosition3f32(x, y, -(0.1f + packet.z));                                                                          \
    GXTexCoord2f32(packet.u, packet.v)
#endif

/* Draws the sprite's outline: its shape four times, moved up, down, left and right, in the style's colour. */
void sprite_outline_callback(const struct FontDrawPacket *sprite_packet, struct FontVertex *vertices) {
    struct OutlineStyle table[] = {
        {{0x00, 0x00, 0x00, 0x00}, 2.0f, 2.0f},
        {{0x00, 0x00, 0x00, 0x00}, 1.0f, 1.0f},
        {{0x9B, 0x00, 0x00, 0x00}, 2.0f, 2.0f},
        {{0x9B, 0x00, 0x00, 0x00}, 1.0f, 1.0f},
        {{0x00, 0x00, 0xFF, 0x00}, 2.0f, 2.0f},
        {{0x00, 0x00, 0xFF, 0x00}, 1.0f, 1.0f},
        {{0xFF, 0xF2, 0x00, 0x00}, 1.0f, 1.0f},
        {{0xFF, 0x80, 0x00, 0x00}, 1.0f, 1.0f},
        {{0x00, 0x00, 0x80, 0x00}, 2.0f, 2.0f},
#if VERSION == VERSION_PAL
        {{0x00, 0x80, 0x00, 0x00}, 1.0f, 1.0f},
#endif
    };
#if VERSION == VERSION_PAL
    f32 u0, v0, u1, v1;
    s32 flip;
#else
    FontDrawPacket packet;
#endif
    GXColor color;
    GXColor outline_color;
    GXColor transparent_color;
    struct OutlineStyle *entry;
    f32 dx, dy;

    entry = &table[(u32)sprite_packet->vertex_callback_param];
    if (!(sprite_packet->flags & SPRITE_FULL_COLOR)) {
#if VERSION != VERSION_PAL
        packet = *sprite_packet;
#endif
        dx = entry->x;
        dy = entry->y;
#if VERSION == VERSION_PAL
        flip = sprite_packet->flags & SPRITE_FLIP_X;
        u0 = flip ? sprite_packet->u1 : sprite_packet->u0;
        u1 = flip ? sprite_packet->u0 : sprite_packet->u1;
        flip = sprite_packet->flags & SPRITE_FLIP_Y;
        v0 = flip ? sprite_packet->v1 : sprite_packet->v0;
        v1 = flip ? sprite_packet->v0 : sprite_packet->v1;
#endif
        outline_color = entry->color;
        GXSetTevColor(GX_TEVREG1, outline_color);
        GXBegin(GX_QUADS, GX_VTXFMT7, 16);
        OUTLINE_VERTEX(vertices[0].x, vertices[0].y - dy, u0, v0);
        OUTLINE_VERTEX(vertices[1].x, vertices[1].y - dy, u1, v0);
        OUTLINE_VERTEX(vertices[3].x, vertices[3].y - dy, u1, v1);
        OUTLINE_VERTEX(vertices[2].x, vertices[2].y - dy, u0, v1);
        OUTLINE_VERTEX(vertices[0].x, vertices[0].y + dy, u0, v0);
        OUTLINE_VERTEX(vertices[1].x, vertices[1].y + dy, u1, v0);
        OUTLINE_VERTEX(vertices[3].x, vertices[3].y + dy, u1, v1);
        OUTLINE_VERTEX(vertices[2].x, vertices[2].y + dy, u0, v1);
        OUTLINE_VERTEX(vertices[0].x - dx, vertices[0].y, u0, v0);
        OUTLINE_VERTEX(vertices[1].x - dx, vertices[1].y, u1, v0);
        OUTLINE_VERTEX(vertices[3].x - dx, vertices[3].y, u1, v1);
        OUTLINE_VERTEX(vertices[2].x - dx, vertices[2].y, u0, v1);
        OUTLINE_VERTEX(vertices[0].x + dx, vertices[0].y, u0, v0);
        OUTLINE_VERTEX(vertices[1].x + dx, vertices[1].y, u1, v0);
        OUTLINE_VERTEX(vertices[3].x + dx, vertices[3].y, u1, v1);
        OUTLINE_VERTEX(vertices[2].x + dx, vertices[2].y, u0, v1);
#if VERSION == VERSION_PAL
        color.r = sprite_packet->color.r;
        color.g = sprite_packet->color.g;
        color.b = sprite_packet->color.b;
#else
        color.r = packet.color.r;
        color.g = packet.color.g;
        color.b = packet.color.b;
#endif
        color.a = 0;
        transparent_color = color;
        GXSetTevColor(GX_TEVREG1, transparent_color);
    }
}
#undef OUTLINE_VERTEX
/* fzgx:end sprite_outline_callback */

/* fzgx:begin sprite_load_pixels_callback */
void sprite_load_pixels_callback(const FontDrawPacket *packet, FontVertex *vertices) {
    u32 width = packet->width, height = packet->height;

    GXInitTexObj(&sprite_callback_tex_obj, packet->pixels, width, height, packet->format, GX_CLAMP, GX_CLAMP, 0);
    GXInitTexObjLOD(&sprite_callback_tex_obj, GX_NEAR, GX_NEAR, 0.0f, 0.0f, 0.0f, 0, 0, GX_ANISO_1);
    gx_cache_load_tex_obj(&sprite_callback_tex_obj, GX_TEXMAP0);
}
/* fzgx:end sprite_load_pixels_callback */

/* fzgx:begin sprite_additive_callback */
void sprite_additive_callback(const FontDrawPacket *packet, FontVertex *vertices) {
    GXColor color;

    color.r = packet->color.r;
    color.g = packet->color.g;
    color.b = packet->color.b;
    color.a = 255.0f * packet->alpha;
    GXSetTevColor(GX_TEVREG0, color);
    GXSetTevColor(GX_TEVREG1, packet->color_add);
    gx_cache_set_blend_mode(GX_BM_BLEND, GX_BL_ONE, GX_BL_ONE, GX_LO_CLEAR);
}
/* fzgx:end sprite_additive_callback */

/* fzgx:begin sprite_gradient_callback */
void sprite_gradient_callback(const FontDrawPacket *packet, FontVertex *vertices) {
    Mtx scratch;
    FontDrawPacket *state;
    BitmapResource *entry;
    BitmapImages *obj;
    u32 value;
    u32 index;

    state = sprite_last_mask;
    if (state != 0) {
        gx_cache_set_z_mode(1, GX_LEQUAL, 1);
        mathutil_mtxA_from_translate_xyz(state->x, state->y, 0.0f);
        mathutil_mtxA_scale_xyz(state->scale_x, state->scale_y, 1.0f);
        mathutil_mtxA_rotate_z(state->rotation_z);
        mathutil_mtxA_invert();
        mathutil_mtxA_to_mtx(scratch);
        gx_cache_set_tex_coord_gen2(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX1, 0, GX_PTIDENTITY);
        GXLoadTexMtxImm(scratch, GX_TEXMTX1, GX_MTX2x4);
        value = state->image;
        index = (value >> 8) & 0xffff;
        entry = bitmap_records;
        entry += index;
        obj = entry->images;
        if (0.0f == state->scale_x ||
            0.0f == state->scale_y ||
            obj == 0) {
            return;
        }
        gx_cache_load_tex_obj(&obj->textures[value & 0xff], GX_TEXMAP1);
    }
    gx_cache_set_num_tex_gens(2);
    gx_cache_set_num_tev_stages(2);
    gx_cache_set_tev_direct(GX_TEVSTAGE1);
    gx_cache_set_tev_order(GX_TEVSTAGE1, GX_TEXCOORD1, GX_TEXMAP1, GX_COLOR_NULL);
    gx_cache_set_tev_color_in(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO);
    gx_cache_set_tev_color_in(GX_TEVSTAGE1, GX_CC_C1, GX_CC_ONE, GX_CC_TEXC, GX_CC_ZERO);
    gx_cache_set_tev_color_op(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
    gx_cache_set_tev_alpha_in(GX_TEVSTAGE1, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
    gx_cache_set_tev_alpha_op(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
}
/* fzgx:end sprite_gradient_callback */

/* fzgx:begin sprite_printf_outline */
// Draw formatted text as four rotated layers (one vertex callback each, each

// slightly deeper), then, unless the language is Japanese, a layer 3 lower through sprite_round_outline_bottom_callback.

void sprite_printf_outline(s32 x, s32 y, const char *format, f32 depth, ...) {
    char buffer[4096];
    __va_list args;
    FontVertexCallback callbacks[4] = { sprite_round_outline_callback_0deg, sprite_round_outline_callback_22deg, sprite_round_outline_callback_45deg, sprite_round_outline_callback_67deg };
    u32 i;
    f32 step;

    PPC_VA_START(args, depth);
    vsprintf(buffer, format, args);
    PPC_VA_END(args);

    for (i = 0; i < 4; i++) {
        font_set_pos(x, y);
        font_set_vertex_callback(callbacks[i]);
        step = 0.1f * (s32)i;
        font_set_z(depth + step);
        font_print(buffer);
    }

#if VERSION != VERSION_JPN
    if (main_language != LANGUAGE_JAPANESE) {
        font_set_pos(x, (y + 3));
        font_set_vertex_callback(sprite_round_outline_bottom_callback);
        font_set_z(0.5f + depth);
        font_print(buffer);
    }
#endif
}
/* fzgx:end sprite_printf_outline */

/* fzgx:begin sprite_round_outline_callback_0deg */
void sprite_round_outline_callback_0deg(const FontDrawPacket *packet, FontVertex *vertices) {
    sprite_setup_round_outline_tev(packet, vertices, 0);
}
/* fzgx:end sprite_round_outline_callback_0deg */

/* fzgx:begin sprite_round_outline_callback_22deg */
void sprite_round_outline_callback_22deg(const FontDrawPacket *packet, FontVertex *vertices) {
    sprite_setup_round_outline_tev(packet, vertices, 0x1000);
}
/* fzgx:end sprite_round_outline_callback_22deg */

/* fzgx:begin sprite_round_outline_callback_45deg */
void sprite_round_outline_callback_45deg(const FontDrawPacket *packet, FontVertex *vertices) {
    sprite_setup_round_outline_tev(packet, vertices, 0x2000);
}
/* fzgx:end sprite_round_outline_callback_45deg */

/* fzgx:begin sprite_round_outline_callback_67deg */
void sprite_round_outline_callback_67deg(const FontDrawPacket *packet, FontVertex *vertices) {
    sprite_setup_round_outline_tev(packet, vertices, 0x3000);
}
/* fzgx:end sprite_round_outline_callback_67deg */

/* fzgx:begin sprite_setup_round_outline_tev */
void sprite_setup_round_outline_tev(const FontDrawPacket *packet, FontVertex *vertices, s16 angle) {
    s16 s = angle;
#if VERSION == VERSION_JPN
    s32 angle_odd_quarter;
    s32 angle_half;
    s32 angle_three_quarters;
#else
    s32 angle_odd_quarter;
    s32 angle_half;
#endif

    (void)vertices;
    mathutil_mtxA_from_identity();
#if VERSION == VERSION_JPN
    av_system_mathutil_data->mtxA[0][3] = packet->vertex_callback_param * mathutil_sin(s + game_frame_count * 50 + 0x4000);
    av_system_mathutil_data->mtxA[1][3] = packet->vertex_callback_param * mathutil_sin(s + game_frame_count * 50);
    GXLoadTexMtxImm(av_system_mathutil_data->mtxA, GX_TEXMTX0, GX_MTX2x4);
    angle_odd_quarter = s + 0x4000;
    av_system_mathutil_data->mtxA[0][3] = packet->vertex_callback_param * mathutil_sin(angle_odd_quarter + game_frame_count * 50 + 0x4000);
    av_system_mathutil_data->mtxA[1][3] = packet->vertex_callback_param * mathutil_sin(angle_odd_quarter + game_frame_count * 50);
    GXLoadTexMtxImm(av_system_mathutil_data->mtxA, GX_TEXMTX1, GX_MTX2x4);
    angle_half = s + 0x8000;
    av_system_mathutil_data->mtxA[0][3] = packet->vertex_callback_param * mathutil_sin(angle_half + game_frame_count * 50 + 0x4000);
    av_system_mathutil_data->mtxA[1][3] = packet->vertex_callback_param * mathutil_sin(angle_half + game_frame_count * 50);
    GXLoadTexMtxImm(av_system_mathutil_data->mtxA, GX_TEXMTX2, GX_MTX2x4);
    angle_three_quarters = s + 0xC000;
    av_system_mathutil_data->mtxA[0][3] = packet->vertex_callback_param * mathutil_sin(angle_three_quarters + game_frame_count * 50 + 0x4000);
    av_system_mathutil_data->mtxA[1][3] = packet->vertex_callback_param * mathutil_sin(angle_three_quarters + game_frame_count * 50);
    GXLoadTexMtxImm(av_system_mathutil_data->mtxA, GX_TEXMTX3, GX_MTX2x4);
#else
    angle_odd_quarter = s + 0x4000;
    av_system_mathutil_data->mtxA[0][3] = packet->vertex_callback_param * mathutil_sin(angle_odd_quarter);
    av_system_mathutil_data->mtxA[1][3] = packet->vertex_callback_param * mathutil_sin(angle);
    GXLoadTexMtxImm(av_system_mathutil_data->mtxA, GX_TEXMTX0, GX_MTX2x4);
    angle_half = s + 0x8000;
    av_system_mathutil_data->mtxA[0][3] = packet->vertex_callback_param * mathutil_sin(angle_half);
    av_system_mathutil_data->mtxA[1][3] = packet->vertex_callback_param * mathutil_sin(angle_odd_quarter);
    GXLoadTexMtxImm(av_system_mathutil_data->mtxA, GX_TEXMTX1, GX_MTX2x4);
    angle_odd_quarter = s + 0xC000;
    av_system_mathutil_data->mtxA[0][3] = packet->vertex_callback_param * mathutil_sin(angle_odd_quarter);
    av_system_mathutil_data->mtxA[1][3] = packet->vertex_callback_param * mathutil_sin(angle_half);
    GXLoadTexMtxImm(av_system_mathutil_data->mtxA, GX_TEXMTX2, GX_MTX2x4);
    av_system_mathutil_data->mtxA[0][3] = packet->vertex_callback_param * mathutil_sin((s + 0x10000));
    av_system_mathutil_data->mtxA[1][3] = packet->vertex_callback_param * mathutil_sin(angle_odd_quarter);
    GXLoadTexMtxImm(av_system_mathutil_data->mtxA, GX_TEXMTX3, GX_MTX2x4);
#endif
    gxutil_set_vtx_desc_direct(GX_VA_BIT(GX_VA_POS) | GX_VA_BIT(GX_VA_TEX0));
    gx_cache_set_num_tev_stages(5U);
    gx_cache_set_num_tex_gens(4U);
    gx_cache_set_tex_coord_gen2(0U, GX_TG_MTX2x4, GX_TG_TEX0, 0x1EU, 0U, 0x7DU);
    gx_cache_set_tex_coord_gen2(1U, GX_TG_MTX2x4, GX_TG_TEX0, 0x21U, 0U, 0x7DU);
    gx_cache_set_tex_coord_gen2(2U, GX_TG_MTX2x4, GX_TG_TEX0, 0x24U, 0U, 0x7DU);
    gx_cache_set_tex_coord_gen2(3U, GX_TG_MTX2x4, GX_TG_TEX0, 0x27U, 0U, 0x7DU);
    gx_cache_set_tev_direct(GX_TEVSTAGE0);
    gx_cache_set_tev_direct(GX_TEVSTAGE1);
    gx_cache_set_tev_direct(GX_TEVSTAGE2);
    gx_cache_set_tev_direct(GX_TEVSTAGE3);
    gx_cache_set_tev_direct(GX_TEVSTAGE4);
    gx_cache_set_tev_order(0U, 0U, 0U, 0xFFU);
    gx_cache_set_tev_order(1U, 1U, 0U, 0xFFU);
    gx_cache_set_tev_order(2U, 2U, 0U, 0xFFU);
    gx_cache_set_tev_order(3U, 3U, 0U, 0xFFU);
    gx_cache_set_tev_order(4U, 0xFFU, 0xFFU, 0xFFU);
    gx_cache_set_tev_color_in(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
    gx_cache_set_tev_color_op(0U, 0U, 0U, 0U, 1U, 0U);
    gx_cache_set_tev_alpha_in(0U, 7U, 7U, 7U, 4U);
    gx_cache_set_tev_alpha_op(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1U, GX_TEVPREV);
    gx_cache_set_tev_color_in(GX_TEVSTAGE1, GX_CC_ZERO, GX_CC_TEXC, GX_CC_ONE, GX_CC_CPREV);
    gx_cache_set_tev_color_op(1U, 0U, 0U, 0U, 1U, 0U);
    gx_cache_set_tev_alpha_in(1U, 4U, 7U, 7U, 0U);
    gx_cache_set_tev_alpha_op(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1U, GX_TEVPREV);
    gx_cache_set_tev_color_in(GX_TEVSTAGE2, GX_CC_ZERO, GX_CC_TEXC, GX_CC_ONE, GX_CC_CPREV);
    gx_cache_set_tev_color_op(2U, 0U, 0U, 0U, 1U, 0U);
    gx_cache_set_tev_alpha_in(2U, 4U, 7U, 7U, 0U);
    gx_cache_set_tev_alpha_op(GX_TEVSTAGE2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1U, GX_TEVPREV);
    gx_cache_set_tev_color_in(GX_TEVSTAGE3, GX_CC_ZERO, GX_CC_TEXC, GX_CC_ONE, GX_CC_CPREV);
    gx_cache_set_tev_color_op(3U, 0U, 0U, 0U, 1U, 0U);
    gx_cache_set_tev_alpha_in(3U, 4U, 7U, 7U, 0U);
    gx_cache_set_tev_alpha_op(GX_TEVSTAGE3, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1U, GX_TEVPREV);
    gx_cache_set_tev_color_in(GX_TEVSTAGE4, GX_CC_ZERO, GX_CC_C0, GX_CC_CPREV, GX_CC_C1);
    gx_cache_set_tev_color_op(4U, 0U, 0U, 0U, 1U, 0U);
    gx_cache_set_tev_alpha_in(4U, 7U, 1U, 0U, 2U);
    gx_cache_set_tev_alpha_op(GX_TEVSTAGE4, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1U, GX_TEVPREV);
    gx_cache_set_z_mode(1U, GX_LEQUAL, 1U);
}
/* fzgx:end sprite_setup_round_outline_tev */

#if VERSION != VERSION_JPN
/* fzgx:begin sprite_round_outline_bottom_callback */
void sprite_round_outline_bottom_callback(const FontDrawPacket *packet, FontVertex *vertices) {
    (void)vertices;
    mathutil_mtxA_from_identity();
    av_system_mathutil_data->mtxA[0][3] = packet->vertex_callback_param * mathutil_sin(-6144);
    av_system_mathutil_data->mtxA[1][3] = 0.125f + packet->vertex_callback_param * mathutil_sin(-22528);
    GXLoadTexMtxImm(av_system_mathutil_data->mtxA, GX_TEXMTX0, GX_MTX2x4);
    av_system_mathutil_data->mtxA[0][3] = packet->vertex_callback_param * mathutil_sin(-2048);
    av_system_mathutil_data->mtxA[1][3] = 0.125f + packet->vertex_callback_param * mathutil_sin(-18432);
    GXLoadTexMtxImm(av_system_mathutil_data->mtxA, GX_TEXMTX1, GX_MTX2x4);
    av_system_mathutil_data->mtxA[0][3] = packet->vertex_callback_param * mathutil_sin(2048);
    av_system_mathutil_data->mtxA[1][3] = 0.125f + packet->vertex_callback_param * mathutil_sin(-14336);
    GXLoadTexMtxImm(av_system_mathutil_data->mtxA, GX_TEXMTX2, GX_MTX2x4);
    av_system_mathutil_data->mtxA[0][3] = packet->vertex_callback_param * mathutil_sin(6144);
    av_system_mathutil_data->mtxA[1][3] = 0.125f + packet->vertex_callback_param * mathutil_sin(-10240);
    GXLoadTexMtxImm(av_system_mathutil_data->mtxA, GX_TEXMTX3, GX_MTX2x4);
    gxutil_set_vtx_desc_direct(GX_VA_BIT(GX_VA_POS) | GX_VA_BIT(GX_VA_TEX0));
    gx_cache_set_num_tev_stages(5);
    gx_cache_set_num_tex_gens(4);
    gx_cache_set_tex_coord_gen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX0, 0, GX_PTIDENTITY);
    gx_cache_set_tex_coord_gen2(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX1, 0, GX_PTIDENTITY);
    gx_cache_set_tex_coord_gen2(GX_TEXCOORD2, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX2, 0, GX_PTIDENTITY);
    gx_cache_set_tex_coord_gen2(GX_TEXCOORD3, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX3, 0, GX_PTIDENTITY);
    gx_cache_set_tev_direct(GX_TEVSTAGE0);
    gx_cache_set_tev_direct(GX_TEVSTAGE1);
    gx_cache_set_tev_direct(GX_TEVSTAGE2);
    gx_cache_set_tev_direct(GX_TEVSTAGE3);
    gx_cache_set_tev_direct(GX_TEVSTAGE4);
    gx_cache_set_tev_order(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    gx_cache_set_tev_order(GX_TEVSTAGE1, GX_TEXCOORD1, GX_TEXMAP0, GX_COLOR_NULL);
    gx_cache_set_tev_order(GX_TEVSTAGE2, GX_TEXCOORD2, GX_TEXMAP0, GX_COLOR_NULL);
    gx_cache_set_tev_order(GX_TEVSTAGE3, GX_TEXCOORD3, GX_TEXMAP0, GX_COLOR_NULL);
    gx_cache_set_tev_order(GX_TEVSTAGE4, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
    gx_cache_set_tev_color_in(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
    gx_cache_set_tev_color_op(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
    gx_cache_set_tev_alpha_in(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_TEXA);
    gx_cache_set_tev_alpha_op(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
    gx_cache_set_tev_color_in(GX_TEVSTAGE1, GX_CC_ZERO, GX_CC_TEXC, GX_CC_ONE, GX_CC_CPREV);
    gx_cache_set_tev_color_op(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
    gx_cache_set_tev_alpha_in(GX_TEVSTAGE1, GX_CA_TEXA, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
    gx_cache_set_tev_alpha_op(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
    gx_cache_set_tev_color_in(GX_TEVSTAGE2, GX_CC_ZERO, GX_CC_TEXC, GX_CC_ONE, GX_CC_CPREV);
    gx_cache_set_tev_color_op(GX_TEVSTAGE2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
    gx_cache_set_tev_alpha_in(GX_TEVSTAGE2, GX_CA_TEXA, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
    gx_cache_set_tev_alpha_op(GX_TEVSTAGE2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
    gx_cache_set_tev_color_in(GX_TEVSTAGE3, GX_CC_ZERO, GX_CC_TEXC, GX_CC_ONE, GX_CC_CPREV);
    gx_cache_set_tev_color_op(GX_TEVSTAGE3, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
    gx_cache_set_tev_alpha_in(GX_TEVSTAGE3, GX_CA_TEXA, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
    gx_cache_set_tev_alpha_op(GX_TEVSTAGE3, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
    gx_cache_set_tev_color_in(GX_TEVSTAGE4, GX_CC_ZERO, GX_CC_C0, GX_CC_CPREV, GX_CC_C1);
    gx_cache_set_tev_color_op(GX_TEVSTAGE4, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
    gx_cache_set_tev_alpha_in(GX_TEVSTAGE4, GX_CA_ZERO, GX_CA_A0, GX_CA_APREV, GX_CA_A1);
    gx_cache_set_tev_alpha_op(GX_TEVSTAGE4, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
    gx_cache_set_z_mode(1, GX_LEQUAL, 1);
}
/* fzgx:end sprite_round_outline_bottom_callback */
#endif

/* fzgx:begin sprite_draw_rect_outline */

/* font.h declares the packet colour as u8[4]; it holds a GXColor */


void sprite_draw_rect_outline(GXColor color, f32 x, f32 y, f32 z, f32 width, f32 height, f32 thickness) {
    FontDrawPacket packet;

    packet = sprite_default_packet;
    packet.image = BMP_WHITE_MASK8X8;
    packet.x = x;
    packet.y = y;
    packet.z = z;
    packet.scale_x *= width / 8.0f;
    packet.scale_y *= thickness / 8.0f;
    packet.color = color;
    SprToBuf(&packet);

    packet = sprite_default_packet;
    packet.image = BMP_WHITE_MASK8X8;
    packet.x = x;
    packet.y = y;
    packet.z = z;
    packet.scale_x *= thickness / 8.0f;
    packet.scale_y *= height / 8.0f;
    packet.color = color;
    SprToBuf(&packet);

    packet = sprite_default_packet;
    packet.image = BMP_WHITE_MASK8X8;
    packet.x = x;
    packet.y = y + height;
    packet.z = z;
    packet.scale_x *= width / 8.0f;
    packet.scale_y *= thickness / 8.0f;
    packet.flags = SPRITE_BOTTOM_LEFT;
    packet.color = color;
    SprToBuf(&packet);

    packet = sprite_default_packet;
    packet.image = BMP_WHITE_MASK8X8;
    packet.x = x + width;
    packet.y = y;
    packet.z = z;
    packet.scale_x *= thickness / 8.0f;
    packet.scale_y *= height / 8.0f;
    packet.flags = SPRITE_TOP_RIGHT;
    packet.color = color;
    SprToBuf(&packet);
}
/* fzgx:end sprite_draw_rect_outline */

/* fzgx:begin sprite_calc_pulse_colors */
void sprite_calc_pulse_colors(u32 period, f32 x, u8 val, GXColor *a, GXColor *b) {
    u32 t = game_frame_count % period;
    f32 f;
    u8 c;
    if (t < period / 2) {
        f = mathutil_sin((65536.0f * t / period));
        c = val * f;
        a->b = c;
        a->g = c;
        a->r = c;
        a->a = 0;
        {
            GXColor white = {0xFF, 0xFF, 0xFF, 0x00};
            *b = white;
        }
    } else {
        f = mathutil_sin((65536.0f * t / period));
        f = (1.0f - x) * f;
        f = 1.0f + f;
        c = 255.0f * f;
        b->b = c;
        b->g = c;
        b->r = c;
        b->a = 0;
        {
            GXColor black = {0x00, 0x00, 0x00, 0x00};
            *a = black;
        }
    }
}
/* fzgx:end sprite_calc_pulse_colors */

/* fzgx:begin color_blend */
/* LOST CODE (docs/LOST_CODE.md): the function that used 80 and 60 is gone. Two uses are plausible and nothing
   decides between them.
   STRIPPED-FUNCTION STAND-IN, not original code. A bulk explicit-data replacement failed the retail hash.
   This stripped placeholder preserves literals (.rodata 283C 80.0f and 2840
   60.0f, first used after sprite_calc_pulse_colors and referenced by no retail code). Body unknown. */
static f32 sprite_scale_80_60(f32 x) {
    return x * 80.0f / 60.0f;
}

GXColor color_blend(GXColor a, GXColor b, f32 t) {
    GXColor color;
    color.r = a.r * t + b.r * (1.0f - t);
    color.g = a.g * t + b.g * (1.0f - t);
    color.b = a.b * t + b.b * (1.0f - t);
    color.a = a.a * t + b.a * (1.0f - t);
    return color;
}
/* fzgx:end color_blend */

/* fzgx:begin sprite_draw_frame */
void sprite_draw_frame(GXColor *color, f32 x, f32 y, f32 width, f32 height, f32 z)
{
    FontDrawPacket packet = sprite_default_packet;

    packet.image = BMP_COM_WAKU;
    packet.x = x;
    packet.y = y;
    packet.z = z;
    if (color != NULL) {
        packet.alpha = color->a / 255.0;
        packet.color = *color;
    }
    packet.flags = SPRITE_CENTER;
    sprite_draw_nine_slice_margins(&packet, width, height, 8.0f, 8.0f, 8.0f, 8.0f);
}
/* fzgx:end sprite_draw_frame */

/* fzgx:begin sprite_draw_window */
void sprite_draw_window(GXColor *color, f32 x, f32 y, f32 width, f32 height, f32 z) {
    FontDrawPacket params = sprite_default_packet;

    params.image = BMP_COM_WINDOW;
    params.x = x;
    params.y = y;
    params.z = z;
    if (color != NULL) {
        params.alpha = color->a / 255.0;
        params.color = *color;
    }
    params.flags = SPRITE_CENTER;
    sprite_draw_nine_slice_margins(&params, width, height, 13.0f, 13.0f, 26.0f, 26.0f);
}
/* fzgx:end sprite_draw_window */

/* fzgx:begin sprite_draw_text_in_frame */
void sprite_draw_text_in_frame(GXColor *color, f32 x, f32 y, f32 z, f32 margin, f32 scale, const char *text)
{
    f32 padding = margin;
    FontDrawPacket packet;
    f32 text_width;
    f32 width, height;
    if (z < 0.01f) {
        z = 0.01f;
    }
    font_set_pos(x, y);
    font_set_z(z - 0.0005);
    font_set_scale(scale, scale);
    font_set_align(TEXT_CENTER | TEXT_MIDDLE);
    font_print(text);
    text_width = font_get_max_width(text);
    width = text_width;
    padding *= scale;
    width = padding + width;
    height = padding + font_get_height(text);
    packet = sprite_default_packet;
    packet.image = BMP_COM_WAKU;
    packet.x = x;
    packet.y = y;
    packet.z = z;
    if (color != 0) {
        packet.alpha = color->a / 255.0;
        packet.color = *color;
    }
    packet.flags = SPRITE_CENTER;
    sprite_draw_nine_slice_margins(&packet, width, height, 8.0f, 8.0f, 8.0f, 8.0f);
}
/* fzgx:end sprite_draw_text_in_frame */

/* fzgx:begin sprite_draw_text_in_window */
void sprite_draw_text_in_window(GXColor *color, f32 x, f32 y, f32 z, f32 padding, f32 scale, const char *name) {
    f32 total;
    f32 box_height;

    if (z < 0.01f) {
        z = 0.01f;
    }
    font_set_pos(x, y);
    font_set_z((z - 0.0005));
    font_set_scale(scale, scale);
    font_set_align(TEXT_CENTER | TEXT_MIDDLE);
    font_print(name);
    total = padding * scale + font_get_max_width(name);
    box_height = padding * scale + font_get_height(name);

    {
        FontDrawPacket rec = sprite_default_packet;

        rec.image = BMP_COM_WINDOW;
        rec.x = x;
        rec.y = y;
        rec.z = z;
        if (color != 0) {
            rec.alpha = color->a / 255.0;
            rec.color = *color;
        }
        rec.flags = SPRITE_CENTER;

        sprite_draw_nine_slice_margins(&rec, total, box_height, 13.0f, 13.0f, 26.0f, 26.0f);
    }
}
/* fzgx:end sprite_draw_text_in_window */

/* fzgx:begin sprite_draw_rank_icon */
/* The packet arrives untyped and is copied into a typed local. */
void sprite_draw_rank_icon(void *packet, u8 idx) {
    u32 image;
    s16 w;
    s16 h;
    f32 inv_height;
    f32 inv_width;
    s16 x;
    s16 y;
    FontDrawPacket *obj;
    obj = packet;
    image = obj->image;
    x = (idx % 10) * 20;
    y = (idx / 10) * 20;
    h = bitmap_get_image_height(image);
    w = bitmap_get_image_width(image);
    inv_width = 1.0f / w;
    inv_height = 1.0f / h;
    obj->scale_x = obj->scale_x * (20.0f * inv_width);
    obj->scale_y = obj->scale_y * (20.0f * inv_height);
    obj->u0 = x * inv_width;
    obj->v0 = y * inv_height;
    obj->u1 = inv_width * (x + 20);
    obj->v1 = inv_height * (y + 20);
    SprToBuf(obj);
}

/* fzgx:end sprite_draw_rank_icon */

/* fzgx:begin ordinal_get_suffix_for_language */
char *ordinal_get_suffix_for_language(s32 number, s32 column) {
    return ordinal_lookup_suffix(number, column);
}
/* fzgx:end ordinal_get_suffix_for_language */

/* fzgx:begin ordinal_get_suffix */
char *ordinal_get_suffix(u32 number) {
    return ordinal_lookup_suffix(number, main_language);
}
/* fzgx:end ordinal_get_suffix */

/* fzgx:begin ordinal_lookup_suffix */
// Select the localized form for a number and column, including the special 10–20 range.

char *ordinal_lookup_suffix(u32 number, s32 column) {
    s32 is_special;
    u32 remainder;
    s32 row_index;
    char **row;

    if (number == 0) {
        return "";
    }

    remainder = number - (number / 100) * 100;
    is_special = 0;
    if (remainder >= 10 && remainder <= 20) {
        is_special = 1;
    }

    if (is_special != 0) {
        row_index = 3;
    } else {
        number = remainder - (remainder / 10) * 10;
        is_special = 0;
        if (number >= 4 || number == 0) {
            is_special = 1;
        }
        row_index = 3;
        if (is_special == 0) {
            row_index = number - 1;
        }
    }

    row = ordinal_suffixes[row_index];
    return row[CLAMP_LOW_FIRST(column, 0, 5)];
}
/* fzgx:end ordinal_lookup_suffix */

/* fzgx:begin sprite_set_offset */
void sprite_set_offset(s32 x, s32 y) {
    sprite_offset_x = x;
    sprite_offset_y = y;
}
/* fzgx:end sprite_set_offset */

/* fzgx:begin sprite_set_alpha_scale */
void sprite_set_alpha_scale(f32 value) {
    sprite_alpha_scale = value;
}
/* fzgx:end sprite_set_alpha_scale */

/* fzgx:begin sprite_get_offset_x */
s32 sprite_get_offset_x(void) {
    return sprite_offset_x;
}
/* fzgx:end sprite_get_offset_x */

/* fzgx:begin sprite_get_offset_y */
s32 sprite_get_offset_y(void) {
    return sprite_offset_y;
}
/* fzgx:end sprite_get_offset_y */

/* fzgx:begin sprite_get_alpha_scale */
f32 sprite_get_alpha_scale(void) {
    return sprite_alpha_scale;
}
/* fzgx:end sprite_get_alpha_scale */
