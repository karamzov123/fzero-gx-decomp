#include "types.h"
#include "dolphin/gx/GXFunc.h"
#include "dol/gxutil.h"
#include "dol/mathutil.h"
#include "dolphin/gx/GXStruct.h"
#include "version.h"
#include "dolphin/GXVert.h"


typedef f32 Mtx44[4][4];

typedef struct Vec {
    f32 x;
    f32 y;
    f32 z;
} Vec;

/* 2D debug drawing state: drawing is on, and the projection saved by draw2d_begin */
typedef struct Draw2d {
    s32 active;
    f32 fovy;
    f32 aspect;
    f32 near_z;
    f32 far_z;
    /* Unknown retail object: the bytes up to the next object (memcard.c's first static) differ per region. */
    u8 pad_14[VERSION_SELECT(0x1C, 0xC, 4)];
} Draw2d;

#include "mathutil_data.h"
extern void get_perspective(f32 *a, f32 *b, f32 *c, f32 *d);
extern void set_perspective(f32 fovy, f32 aspect, f32 near, f32 far);
extern void gx_cache_set_projection(f32 matrix[4][4], s32 type);
extern void C_MTXOrtho(void *out, f32 top, f32 bottom, f32 left, f32 fractionalBits, f32 near, f32 far);
extern void GXSetCurrentMtx(u32 value);
extern void mathutil_mtxA_from_view_look_at_up(Vec *pos, Vec *up, Vec *at);
extern void gxutil_set_vtx_attr_fmt(u32 format, s32 attr, s32 count, s32 type, u8 fractionalBits);
extern void gx_cache_set_line_width(u8 value, s32 offset);
extern void gx_cache_set_point_size(u8 value, s32 tex_offset);
void draw2d_rect_fill(s16 x, s16 y, s16 w, s16 h, GXColor color);

Draw2d draw2d_state;

void draw2d_begin(void) {
    Mtx44 proj;
    Draw2d *dd = (Draw2d *)&draw2d_state;

    get_perspective(&dd->fovy, &dd->aspect, &dd->near_z, &dd->far_z);
    gxutil_set_vtx_desc_direct(2560);
    gxutil_set_fog_enable(0);
    gx_cache_set_chan_ctrl(4, 0, 1, 1, 0, 2, 1);
    gx_cache_set_tev_order(0, 255, 255, 4);
    gx_cache_set_tev_op(0, 4);
    gx_cache_set_tev_direct(0);
    gxutil_set_vtx_attr_fmt(0, 9, 1, 4, 8);
    gx_cache_set_point_size(6, 0);
    gx_cache_set_line_width(6, 0);
    gx_cache_set_num_tev_stages(1);
    gx_cache_set_num_tex_gens(0);
    gx_cache_set_num_ind_stages(0);
    gx_cache_set_num_chans(1);
    mathutil_mtxA_push();
    {
        Vec pos = {0.0f, 0.0f, 100.0f};
        Vec up = {0.0f, 1.0f, 0.0f};
        Vec at = {0.0f, 0.0f, -100.0f};

        mathutil_mtxA_from_view_look_at_up(&pos, &up, &at);
    }
    GXSetCurrentMtx(0);
    GXLoadPosMtxImm(av_system_mathutil_data->mtxA, 0);
    mathutil_mtxA_pop();
    C_MTXOrtho(proj, 0.0f, 480.0f, 0.0f, 640.0f, 0.0f, 90000.0f);
    gx_cache_set_projection(proj, 1);
    gx_cache_set_z_mode(1, 7, 0);
    dd->active = 1;
}

/* Draws one line (GXBegin 0xA8, two vertices) from (x0, y0) to (x1, y1), each coordinate offset by 0.5. */
/* Draws one line (GXBegin 0xA8, two vertices) from (x0, y0) to (x1, y1), each coordinate offset by 0.5,
 * while draw2d_state.unk_0 is set. */
void draw2d_line(s16 x0, s16 y0, s16 x1, s16 y1, GXColor color) {
    if (draw2d_state.active != 0) {
        GXBegin(0xA8, 0, 2);
        GXPosition3f32(0.5f + x0, 0.5f + y0, 0.0f);
        GXColor4u8(color.r, color.g, color.b, color.a);
        GXPosition3f32(0.5f + x1, 0.5f + y1, 0.0f);
        GXColor4u8(color.r, color.g, color.b, color.a);
    }
}

/* Outlines the w by h rectangle at (x, y) with four lines, filling it first through draw2d_rect_fill when either side
 * is 2 or less. */
/* Outlines the w by h rectangle at (x, y) with four lines, filling it first through draw2d_rect_fill when either side
 * is 2 or less, while draw2d_state.unk_0 is set. */
/* draw2d_line's body (one line, GXBegin 0xA8): retail inlines the calls here four times */
void draw2d_rect_outline(s16 x, s16 y, s16 w, s16 h, GXColor color) {
    if (draw2d_state.active == 0 || w == 0 || h == 0) {
        return;
    }
    if (w <= 2 || h <= 2) {
        draw2d_rect_fill(x, y, w, h, color);
    }
    draw2d_line(x, y, x + w - 1, y, color);
    draw2d_line(x + w - 1, y, x + w - 1, y + h - 1, color);
    draw2d_line(x, y + 1, x, y + h, color);
    draw2d_line(x + 1, y + h - 1, x + w, y + h - 1, color);
}

/* Fills the w by h rectangle at (x, y) with one color (GXBegin 0x80, four vertices), each coordinate offset
 * by 0.5. */
/* Fills the w by h rectangle at (x, y) with one color (GXBegin 0x80, four vertices), each coordinate offset
 * by 0.5, while draw2d_state.unk_0 is set. */
void draw2d_rect_fill(s16 x, s16 y, s16 w, s16 h, GXColor color) {
    if (draw2d_state.active != 0) {
        GXBegin(0x80, 0, 4);
        GXPosition3f32(0.5f + x, 0.5f + y, 0.0f);
        GXColor4u8(color.r, color.g, color.b, color.a);
        GXPosition3f32(0.5f + (x + w), 0.5f + y, 0.0f);
        GXColor4u8(color.r, color.g, color.b, color.a);
        GXPosition3f32(0.5f + (x + w), 0.5f + (y + h), 0.0f);
        GXColor4u8(color.r, color.g, color.b, color.a);
        GXPosition3f32(0.5f + x, 0.5f + (y + h), 0.0f);
        GXColor4u8(color.r, color.g, color.b, color.a);
    }
}

/* Fills the w by h rectangle at (x, y) with one color per corner (GXBegin 0x80, four vertices, clockwise from
 * (x, y)), each coordinate offset by 0.5. */
/* Fills the w by h rectangle at (x, y) with one color per corner (GXBegin 0x80, four vertices, clockwise from
 * (x, y)), each coordinate offset by 0.5, while draw2d_state.unk_0 is set. */
void draw2d_rect_grad(s16 x, s16 y, s16 w, s16 h, GXColor top_left, GXColor top_right, GXColor bottom_right, GXColor bottom_left) {
    if (draw2d_state.active != 0) {
        GXBegin(0x80, 0, 4);
        GXPosition3f32(0.5f + x, 0.5f + y, 0.0f);
        GXColor4u8(top_left.r, top_left.g, top_left.b, top_left.a);
        GXPosition3f32(0.5f + (x + w), 0.5f + y, 0.0f);
        GXColor4u8(top_right.r, top_right.g, top_right.b, top_right.a);
        GXPosition3f32(0.5f + (x + w), 0.5f + (y + h), 0.0f);
        GXColor4u8(bottom_right.r, bottom_right.g, bottom_right.b, bottom_right.a);
        GXPosition3f32(0.5f + x, 0.5f + (y + h), 0.0f);
        GXColor4u8(bottom_left.r, bottom_left.g, bottom_left.b, bottom_left.a);
    }
}

/* Draws n points (GXBegin 0x98) from the x and y arrays, one RGBA color per point. */
void draw2d_points(s16 *x, s16 *y, u8 *color, u32 n) {
    u32 i;
    if (draw2d_state.active != 0) {
        GXBegin(0x98, 0, (u16)n);
        for (i = 0; i < n; i++) {
            GXPosition3f32(*x++, *y++, 0.0f);
            GXColor4u8(color[0], color[1], color[2], color[3]);
            color += 4;
        }
    }
}

// Initialize the shared rendering state and submit the associated configuration.
void draw2d_end(void) {
    Draw2d *dd = (Draw2d *)&draw2d_state;

    set_perspective(dd->fovy, dd->aspect, dd->near_z, dd->far_z);
    gx_cache_set_z_mode(1, 3, 1);
    dd->active = 1;
}
