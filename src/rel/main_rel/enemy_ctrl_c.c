/* Reading colours back from the frame buffer. */
#include "dolphin/gx/GXEnum.h"
#include "dolphin/gx/GXInternal.h"
#include "rel/main_rel/driver_b_api.h"
#include "rel/main_rel/enemy_ctrl_b_api.h"
#include "types.h"
#include "dol/mathutil.h"
#include "ppc_intrinsics.h"
#include "rel/main_rel/globals.h"

#include "rel/main_rel/enemy_ctrl_c_api.h"
#include "font.h"
#include "lc_mtx.h"
#include "rel/main_rel/screen.h"
#include "rel/main_rel/game_api.h"
#include "rel/main_rel/enemy_ctrl_api.h"
#include "rel/main_rel/sprite_api.h"

/* _prologue */
typedef signed short s16;

/* _prologue */

/* _prologue */
typedef unsigned short u16;

/* _prologue */

/* _prologue */
typedef unsigned char u8;

/* _prologue */
typedef float f32;

/* _prologue */
typedef double f64;

/* hud_draw_view_split */
typedef signed char s8;

/* The result is an int for its callers: hud_draw_rank and hud_draw_rank_ac use r3 as it is (no clrlwi), and face.c and
 * accessory.c declare u32 too. Retail's body (lbz, blr) fits both types. game.c still defines it as u8. */

EfbPeekState efb_peek_state = {
    0, 320, 240, 240, 0, 25, 25, 6, 100, 100, 0xFF000000
};

s32 efb_peek_is_enabled(void) {
    return efb_peek_state.enabled;
}

u16* efb_peek_get_x_ptr(void) {
    return &efb_peek_state.x;
}

u16* efb_peek_get_y_ptr(void) {
    return &efb_peek_state.y;
}

u16* efb_peek_get_screen_y_ptr(void) {
    return &efb_peek_state.screen_y;
}

u32* efb_peek_get_depth_ptr(void) {
    return &efb_peek_state.depth;
}

u16* efb_peek_get_cols_ptr(void) {
    return &efb_peek_state.cols;
}

u16* efb_peek_get_rows_ptr(void) {
    return &efb_peek_state.rows;
}

u16* efb_peek_get_cell_size_ptr(void) {
    return &efb_peek_state.cell_size;
}

u16* efb_peek_get_draw_x_ptr(void) {
    return &efb_peek_state.draw_x;
}

u16* efb_peek_get_draw_y_ptr(void) {
    return &efb_peek_state.draw_y;
}

EfbPeekState* efb_peek_get_state(void) {
    return &efb_peek_state;
}

u8* efb_peek_get_alpha_ptr(void) {
    return &efb_peek_state.alpha;
}

u8* efb_peek_get_red_ptr(void) {
    return &efb_peek_state.red;
}

u8* efb_peek_get_green_ptr(void) {
    return &efb_peek_state.green;
}

u8* efb_peek_get_blue_ptr(void) {
    return &efb_peek_state.blue;
}

void efb_peek_read(void) {
    GXPokeAlphaRead(GX_READ_NONE);
    GXPeekARGB(efb_peek_state.x, efb_peek_state.y, &efb_peek_state.color);
    efb_peek_state.alpha = efb_peek_state.color >> 24;
    efb_peek_state.red = efb_peek_state.color >> 16;
    efb_peek_state.green = efb_peek_state.color >> 8;
    efb_peek_state.blue = efb_peek_state.color;
    GXPeekZ(efb_peek_state.x, efb_peek_state.y, &efb_peek_state.depth);
    efb_peek_state.screen_y = 480.0f * efb_peek_state.y / screen_get_xfb_height();
}

/* Debug EFB magnifier: reads the (cols+1) x (rows+1) framebuffer pixels around (x, y)
 * with GXPeekARGB (GXPeekARGB) and draws each as a cell_w x cell_h square at (x0, y0), outlining
 * the centre cell and the sampled area in white. Off-screen pixels are skipped. */

void efb_peek_draw(void) {
    s32 cell_w;
    s32 cell_h;
    s32 i;
    s32 j;
    s32 x0;
    s32 y0;
    s32 cols;
    s32 rows;
    s32 half_cols;
    s32 half_rows;
    s32 y;
    u32 argb;
    GXColor color;

    cols = efb_peek_state.cols;
    rows = efb_peek_state.rows;
    x0 = efb_peek_state.draw_x;
    y0 = efb_peek_state.draw_y;
    cell_w = efb_peek_state.cell_size;
    cell_h = efb_peek_state.cell_size;
    half_cols = cols / 2;
    half_rows = rows / 2;
    draw2d_begin();
    for (i = -half_cols; i <= half_cols; i++) {
        for (j = -half_rows; j <= half_rows; j++) {
            if (((efb_peek_state.x + i) > 639.0f ? 0 : (efb_peek_state.x + i) >= 0) &&
                ((y = efb_peek_state.y + j) > screen_get_xfb_height() - 1 ? 0 : y >= 0)) {
                GXPeekARGB(efb_peek_state.x + i, y, &argb);
                color.a = (argb & 0xFF000000) >> 24;
                color.r = (argb & 0xFF0000) >> 16;
                color.g = (argb & 0xFF00) >> 8;
                color.b = argb & 0xFF;
                draw2d_rect_fill(x0 + i * cell_w + 1, y0 + j * cell_h + 1, cell_w - 1, cell_h - 1, color);
                if (i == 0 && j == 0) {
                    static const GXColor white = {0xFF, 0xFF, 0xFF, 0xFF};
                    draw2d_rect_outline(x0 - 1, y0 - 1, cell_w + 2, cell_h + 2, white);
                }
            }
        }
    }
    {
        static const GXColor white = {0xFF, 0xFF, 0xFF, 0xFF};
        draw2d_rect_outline(efb_peek_state.x - half_cols - 1,
            480.0f * (efb_peek_state.y - half_rows - 1) / screen_get_xfb_height(),
            cols + 2,
            480.0f * (rows + 2) / screen_get_xfb_height(),
            white);
    }
    draw2d_end();
}
