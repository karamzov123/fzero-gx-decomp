#ifndef DOL_RENDER_H
#define DOL_RENDER_H

#include "game/vec3.h"
#include "types.h"
#include "game/mtx34.h"
#include "dolphin/gx/GXStruct.h"

typedef struct RenderRect {
    f32 z;
    f32 left;
    f32 top;
    f32 right;
    f32 bottom;
    s32 mode;
    GXColor color;
    s32 show_corners;
    Vec3 corners[4];
} RenderRect;

/* dol/render/render_clear.c */
void render_clear_screen_black(void);
void render_claim_clear_color(GXColor color);
void render_claim_black_clear_color(void);
void render_apply_clear_color(void);
void render_reset_clear_color(s32 force);
/* dol/render/render_util.c */
s32 mathutil_vec_is_nan_or_inf(f32 *vec);
s32 mathutil_mtx_is_nan_or_inf(Mtx mtx);
GXColor color_pulse_at_frame(GXColor from, GXColor to, f32 speed, s32 counter);
GXColor color_pulse(GXColor from, GXColor to, f32 speed);
void render_fill_view(GXColor *color);
void mathutil_mtx_quat_slerp(void *first, f32 amount, void *second, void *out);
s32 tv_scale_frame_count(s32 frames);

/* dol/render/render_clear.c */
extern GXColor render_clear_color;
extern s32 render_clear_color_claimed;

/* dol/render/render_util.c */
void mathutil_mtxA_from_look_dir(Vec3 *position, Vec3 *up, Vec3 *dir);

/* dol/render/render_util.c */
void render_draw_texture_preview(void *texture, RenderRect *rect);

#endif
