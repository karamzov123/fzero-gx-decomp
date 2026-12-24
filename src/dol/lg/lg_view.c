#include "types.h"
#include "dolphin/gx/GXFunc.h"
#include "dol/gxutil.h"
#include "dol/mathutil.h"
#include "dolphin/gx.h"
#include "dolphin/gx/GXPriv.h"

extern GXRenderModeObj *av_system_render_mode_ptr;
#include "mathutil_data.h"
void (*screen_2d_draw_callback)(void);
GXColor screen_fade_color;
f32 screen_2d_width;
f32 screen_2d_height;

extern void C_MTXOrtho(void *, f32, f32, f32, f32, f32, f32);
extern void GXSetTevColor(s32 id, GXColor color);
extern void gx_cache_set_projection(void *, s32);
void screen_fade_draw(void);

void screen_2d_init(void) {
    GXRenderModeObj *mode = av_system_render_mode_ptr;
    GXColor black = {0, 0, 0, 0xFF};
    u16 width;
    u16 height;

    screen_2d_draw_callback = 0;
    screen_fade_color = black;
    width = mode->viWidth;
    screen_2d_width = width;
    height = mode->viHeight;
    screen_2d_height = height;
}

void screen_2d_set_size(f32 width, f32 height) {
    screen_2d_width = width;
    screen_2d_height = height;
}

void screen_2d_get_size(f32 *width, f32 *height) {
    *width = screen_2d_width;
    *height = screen_2d_height;
}

f32 screen_2d_set_height(f32 height) {
    f32 previous = screen_2d_height;

    screen_2d_height = height;
    return previous;
}

void screen_2d_setup_projection(void) {
    struct { u32 a[18]; } projection;

    C_MTXOrtho(&projection, 0.0f, screen_2d_height, 0.0f, screen_2d_width, 0.0f, 1000.0f);
    gx_cache_set_projection(&projection, 1);
    mathutil_mtxA_from_identity();
    GXLoadPosMtxImm(av_system_mathutil_data->mtxA, 0);
}

void screen_2d_draw(void) {
    mathutil_mtxA_from_identity();
    GXLoadPosMtxImm(av_system_mathutil_data->mtxA, 0);
    if (screen_2d_draw_callback != 0) {
        screen_2d_draw_callback();
    }
    mathutil_mtxA_from_identity();
    GXLoadPosMtxImm(av_system_mathutil_data->mtxA, 0);
    screen_fade_draw();
}

void screen_fade_set_color(GXColor color) {
    screen_fade_color.r = color.r;
    screen_fade_color.g = color.g;
    screen_fade_color.b = color.b;
}

void screen_fade_set_alpha(f32 alpha) {
    screen_fade_color.a = 255.0f * alpha;
}

void screen_fade_draw(void) {
    GXColor color;
    f32 width;
    f32 height;

    if (screen_fade_color.a == 0) {
        return;
    }
    gx_cache_set_z_mode(0, 7, 0);
    gx_cache_set_num_chans(1);
    gx_cache_set_num_tex_gens(0);
    gx_cache_set_num_tev_stages(1);
    gx_cache_set_num_ind_stages(0);
    gx_cache_set_tev_direct(0);
    gx_cache_set_chan_ctrl(4, 0, 0, 0, 0, 2, 2);
    gx_cache_set_tev_swap_mode(0, 0, 0);
    gx_cache_set_tev_order(0, 255, 255, 4);
    gx_cache_set_tev_color_in(0, 15, 15, 15, 2);
    gx_cache_set_tev_color_op(0, 0, 0, 0, 1, 0);
    gx_cache_set_tev_alpha_in(0, 7, 7, 7, 1);
    gx_cache_set_tev_alpha_op(0, 0, 0, 0, 1, 0);
    gx_cache_set_blend_mode(1, 4, 5, 0);
    gx_cache_set_cull_mode(2);
    gxutil_set_vtx_desc_direct(512);
    color = screen_fade_color;
    GXSetTevColor(1, color);
    GXBegin(128, 7, 4);

    GX_WRITE_F32(0.0f);
    GX_WRITE_F32(0.0f);
    GX_WRITE_F32(-1.0f);
    width = screen_2d_width;
    GX_WRITE_F32(width);
    GX_WRITE_F32(0.0f);
    GX_WRITE_F32(-1.0f);
    GX_WRITE_F32(width);
    height = screen_2d_height;
    GX_WRITE_F32(height);
    GX_WRITE_F32(-1.0f);
    GX_WRITE_F32(0.0f);
    GX_WRITE_F32(height);
    GX_WRITE_F32(-1.0f);
}
