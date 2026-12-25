#include "dolphin/gx/GXEnum.h"
#include "dolphin/gx/GXInternal.h"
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
    u32 projection[18];

    C_MTXOrtho(projection, 0.0f, screen_2d_height, 0.0f, screen_2d_width, 0.0f, 1000.0f);
    gx_cache_set_projection(projection, GX_ORTHOGRAPHIC);
    mathutil_mtxA_from_identity();
    GXLoadPosMtxImm(av_system_mathutil_data->mtxA, GX_PNMTX0);
}

void screen_2d_draw(void) {
    mathutil_mtxA_from_identity();
    GXLoadPosMtxImm(av_system_mathutil_data->mtxA, GX_PNMTX0);
    if (screen_2d_draw_callback != 0) {
        screen_2d_draw_callback();
    }
    mathutil_mtxA_from_identity();
    GXLoadPosMtxImm(av_system_mathutil_data->mtxA, GX_PNMTX0);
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
    gx_cache_set_z_mode(0, GX_ALWAYS, 0);
    gx_cache_set_num_chans(1);
    gx_cache_set_num_tex_gens(0);
    gx_cache_set_num_tev_stages(1);
    gx_cache_set_num_ind_stages(0);
    gx_cache_set_tev_direct(GX_TEVSTAGE0);
    gx_cache_set_chan_ctrl(GX_COLOR0A0, 0, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_CLAMP, GX_AF_NONE);
    gx_cache_set_tev_swap_mode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP0);
    gx_cache_set_tev_order(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    gx_cache_set_tev_color_in(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_C0);
    gx_cache_set_tev_color_op(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
    gx_cache_set_tev_alpha_in(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_A0);
    gx_cache_set_tev_alpha_op(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
    gx_cache_set_blend_mode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    gx_cache_set_cull_mode(GX_CULL_BACK);
    gxutil_set_vtx_desc_direct(GX_VA_BIT(GX_VA_POS));
    color = screen_fade_color;
    GXSetTevColor(GX_TEVREG0, color);
    GXBegin(GX_QUADS, GX_VTXFMT7, 4);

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
