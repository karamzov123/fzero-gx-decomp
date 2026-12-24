#include "types.h"
#include "dol/mathutil.h"
#include "ppc_intrinsics.h"
#include "rel/main_rel/globals.h"

#include "rel/main_rel/enemy_ctrl.h"
#include "font.h"
#include "lc_mtx.h"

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

/* _prologue */

/* _prologue */

/* _prologue */

/* _prologue */

/* _prologue */

/* _prologue */

/* _prologue */

/* _prologue */

/* _prologue */

/* _prologue */

/* _prologue */

/* _prologue */

/* _prologue */
struct EfbPeekColorOut {
    u32 argb;
};

/* _prologue */
struct EfbPeekDepthOut {
    u32 z;
};

/* _prologue */

/* hud_draw_view_split */
typedef signed char s8;

/* efb_peek_read */
struct EfbPeekView {
    u8 pad_0[0x4];
    u16 x;
    u16 y;
    u16 screen_y;
    u8 pad_A[0x16];
    u8 alpha;
    u8 red;
    u8 green;
    u8 blue;
};

extern void GXPeekZ(u16 x, u16 y, u32* z);
extern void GXPokeAlphaRead(u32 mode);
/* The result is an int for its callers: hud_draw_rank and hud_draw_rank_ac use r3 as it is (no clrlwi), and face.c and
 * accessory.c declare u32 too. Retail's body (lbz, blr) fits both types. game.c still defines it as u8. */
extern u32 game_get_surviving_racer_count(void);
extern void sprite_calc_pulse_colors(u32, f32, u8, GXColor *, GXColor *);  /* fzgx-allow: S2 prototype matches the definition in font.c */
extern u16 screen_get_xfb_height(void);
extern void draw2d_begin(void);
extern void draw2d_rect_outline(s16 x, s16 y, s16 w, s16 h, GXColor color);
extern void draw2d_rect_fill(s16 x, s16 y, s16 w, s16 h, GXColor color);
extern void draw2d_end(void);
/* The result is signed for its caller: hud_draw_rank_faces tests it with cmpwi. face.c defines it as u32 (lwz, blr fits both). */
extern void GXPeekARGB(u16 x, u16 y, u32 *color);
void enemy_ctrl_free(void);
void enemy_ctrl_reset_ai_wrapper(void *body);
u8 *enemy_ctrl_get_line_data(void);
void enemy_ctrl_set_enabled(u8 value);
void hud_draw_screen(void);
void hud_draw_view(void);
extern void hud_draw_view_split(void);
void hud_draw_energy_meter_split(s32 car_index, s32 x, s32 y);
extern void hud_draw_rank(int);
void hud_draw_rank_split(s32 car_index, s32 x, s32 y);
extern void hud_draw_rank_ac(int, int, int);
void hud_draw_speed_split(s32 car_index, s32 x, s32 y);
void hud_start_lap_list_scroll(u8 value);
void hud_draw_split_dummy(s32 car_index, s32 x, s32 y);
void hud_draw_lap_count_split(s32 car_index, s32 x, s32 y);
void hud_draw_player_number(s32 car_index, s32 x, s32 y);
void hud_init(void);
void hud_hide_all(void);
void hud_set_lap_time(u32 index, u32 value);
void hud_set_best_lap_time(u32 view, u32 time);
void hud_draw_course_map_marks(f32 fov, f32 x, f32 y);
void hud_draw_energy_meter_for_operation(s32 car_index);
u32 efb_peek_is_enabled(void);
u16* efb_peek_get_x_ptr(void);
u8* efb_peek_get_y_ptr(void);
u8* efb_peek_get_screen_y_ptr(void);
u8* efb_peek_get_depth_ptr(void);
u8* efb_peek_get_cols_ptr(void);
u8* efb_peek_get_rows_ptr(void);
u16* efb_peek_get_cell_size_ptr(void);
u8* efb_peek_get_draw_x_ptr(void);
u16* efb_peek_get_draw_y_ptr(void);
EfbPeekState* efb_peek_get_state(void);
u8* efb_peek_get_alpha_ptr(void);
u8* efb_peek_get_red_ptr(void);
u8* efb_peek_get_green_ptr(void);
u8* efb_peek_get_blue_ptr(void);
void efb_peek_read(void);
void efb_peek_draw(void);

extern void hud_draw_lap_time();

EfbPeekState efb_peek_state = {
    0, 320, 240, 240, {0}, 25, 25, 6, 100, 100, {0}, 0xFF000000, 0, 0, 0, 0, {0}
};

u32 efb_peek_is_enabled(void) {
    return efb_peek_state.enabled;
}

u16* efb_peek_get_x_ptr(void) {
    return &efb_peek_state.x;
}

u8* efb_peek_get_y_ptr(void) {
    return (u8*)&efb_peek_state.y;
}

u8* efb_peek_get_screen_y_ptr(void) {
    return (u8*)&efb_peek_state.screen_y;
}

u8* efb_peek_get_depth_ptr(void) {
    return (u8*)&efb_peek_state + 0xc;
}

u8* efb_peek_get_cols_ptr(void) {
    return (u8*)&efb_peek_state.cols;
}

u8* efb_peek_get_rows_ptr(void) {
    return (u8*)&efb_peek_state.rows;
}

u16* efb_peek_get_cell_size_ptr(void) {
    return &efb_peek_state.cell_size;
}

u8* efb_peek_get_draw_x_ptr(void) {
    return (u8*)&efb_peek_state.draw_x;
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
    GXPokeAlphaRead(2);
    GXPeekARGB(efb_peek_state.x, efb_peek_state.y, &efb_peek_state.color);
    efb_peek_state.alpha = efb_peek_state.color >> 24;
    efb_peek_state.red = efb_peek_state.color >> 16;
    efb_peek_state.green = efb_peek_state.color >> 8;
    efb_peek_state.blue = efb_peek_state.color;
    GXPeekZ(efb_peek_state.x, efb_peek_state.y, (void *)((struct EfbPeekDepthOut *)&efb_peek_state.pad_A[2]));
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
    s32 hw;
    s32 hh;
    s32 y;
    u32 argb;
    GXColor c;

    cols = efb_peek_state.cols;
    rows = efb_peek_state.rows;
    x0 = efb_peek_state.draw_x;
    y0 = efb_peek_state.draw_y;
    cell_w = efb_peek_state.cell_size;
    cell_h = efb_peek_state.cell_size;
    hw = cols / 2;
    hh = rows / 2;
    draw2d_begin();
    for (i = -hw; i <= hw; i++) {
        for (j = -hh; j <= hh; j++) {
            if (((efb_peek_state.x + i) > 639.0f ? 0 : (efb_peek_state.x + i) >= 0)
                && ((y = efb_peek_state.y + j) > screen_get_xfb_height() - 1 ? 0 : y >= 0)) {
                GXPeekARGB(efb_peek_state.x + i, y, &argb);
                c.a = (argb & 0xFF000000) >> 24;
                c.r = (argb & 0xFF0000) >> 16;
                c.g = (argb & 0xFF00) >> 8;
                c.b = argb & 0xFF;
                draw2d_rect_fill(x0 + i * cell_w + 1, y0 + j * cell_h + 1, cell_w - 1, cell_h - 1, c);
                if (i == 0 && j == 0) {
                    static const GXColor white = {0xFF, 0xFF, 0xFF, 0xFF};
                    draw2d_rect_outline(x0 - 1, y0 - 1, cell_w + 2, cell_h + 2, white);
                }
            }
        }
    }
    {
        static const GXColor white = {0xFF, 0xFF, 0xFF, 0xFF};
        draw2d_rect_outline(efb_peek_state.x - hw - 1,
                   480.0f * (efb_peek_state.y - hh - 1) / screen_get_xfb_height(),
                   cols + 2,
                   480.0f * (rows + 2) / screen_get_xfb_height(),
                   white);
    }
    draw2d_end();
}

extern u32 game_get_surviving_racer_count(void);
