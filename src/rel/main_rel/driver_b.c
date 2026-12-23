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

/* 2D debug drawing state: drawing is on, and the projection saved by debug_draw_begin */
typedef struct DebugDraw {
    s32 active;
    f32 proj_0;
    f32 proj_1;
    f32 proj_2;
    f32 proj_3;
    /* Unknown retail object: the bytes up to the next object (memcard.c's first static) differ per region. */
    u8 pad_14[VERSION_SELECT(0x1C, 0xC, 4)];
} DebugDraw;

#include "mathutil_data.h"
extern void get_perspective(f32 *a, f32 *b, f32 *c, f32 *d);
extern void set_perspective(f32 arg0, f32 arg1, f32 arg2, f32 arg3);
extern void fn_800737E4(f32 matrix[4][4], s32 type);
extern void C_MTXOrtho(void *out, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6);
extern void GXSetCurrentMtx(u32 value);
extern void fn_8006F1F0(Vec *pos, Vec *up, Vec *at);
extern void fn_8007264C(u32 arg0, s32 arg1, s32 arg2, s32 arg3, u8 arg4);
extern void fn_800746A8(u8 value, s32 arg);
extern void fn_80074718(u8 value, s32 arg);
void debug_draw_rect_fill(s16 x, s16 y, s16 w, s16 h, GXColor color);

DebugDraw lbl_1_bss_71690;

void debug_draw_begin(void) {
    Mtx44 proj;
    DebugDraw *dd = (DebugDraw *)&lbl_1_bss_71690;

    get_perspective(&dd->proj_0, &dd->proj_1, &dd->proj_2, &dd->proj_3);
    fn_8007245C(2560);
    fn_800720B0(0);
    fn_800747D0(4, 0, 1, 1, 0, 2, 1);
    fn_800734A8(0, 255, 255, 4);
    fn_80072EDC(0, 4);
    fn_80073C6C(0);
    fn_8007264C(0, 9, 1, 4, 8);
    fn_80074718(6, 0);
    fn_800746A8(6, 0);
    fn_80073678(1);
    fn_80074660(0);
    fn_80073898(0);
    fn_80074788(1);
    lbl_8006DAEC();
    {
        Vec pos = {0.0f, 0.0f, 100.0f};
        Vec up = {0.0f, 1.0f, 0.0f};
        Vec at = {0.0f, 0.0f, -100.0f};

        fn_8006F1F0(&pos, &up, &at);
    }
    GXSetCurrentMtx(0);
    GXLoadPosMtxImm(lbl_801A6D00->mtxA, 0);
    lbl_8006DB30();
    C_MTXOrtho(proj, 0.0f, 480.0f, 0.0f, 640.0f, 0.0f, 90000.0f);
    fn_800737E4(proj, 1);
    fn_80074918(1, 7, 0);
    dd->active = 1;
}

/* Draws one line (GXBegin 0xA8, two vertices) from (x0, y0) to (x1, y1), each coordinate offset by 0.5. */
/* Draws one line (GXBegin 0xA8, two vertices) from (x0, y0) to (x1, y1), each coordinate offset by 0.5,
 * while lbl_1_bss_71690.unk_0 is set. */
void debug_draw_line(s16 x0, s16 y0, s16 x1, s16 y1, GXColor color) {
    if (lbl_1_bss_71690.active != 0) {
        GXBegin(0xA8, 0, 2);
        GXPosition3f32(0.5f + x0, 0.5f + y0, 0.0f);
        GXColor4u8(color.r, color.g, color.b, color.a);
        GXPosition3f32(0.5f + x1, 0.5f + y1, 0.0f);
        GXColor4u8(color.r, color.g, color.b, color.a);
    }
}

/* Outlines the w by h rectangle at (x, y) with four lines, filling it first through debug_draw_rect_fill when either side
 * is 2 or less. */
/* Outlines the w by h rectangle at (x, y) with four lines, filling it first through debug_draw_rect_fill when either side
 * is 2 or less, while lbl_1_bss_71690.unk_0 is set. */
/* debug_draw_line's body (one line, GXBegin 0xA8): retail inlines the calls here four times */
void debug_draw_rect_outline(s16 x, s16 y, s16 w, s16 h, GXColor color) {
    if (lbl_1_bss_71690.active == 0 || w == 0 || h == 0) {
        return;
    }
    if (w <= 2 || h <= 2) {
        debug_draw_rect_fill(x, y, w, h, color);
    }
    debug_draw_line(x, y, x + w - 1, y, color);
    debug_draw_line(x + w - 1, y, x + w - 1, y + h - 1, color);
    debug_draw_line(x, y + 1, x, y + h, color);
    debug_draw_line(x + 1, y + h - 1, x + w, y + h - 1, color);
}

/* Fills the w by h rectangle at (x, y) with one color (GXBegin 0x80, four vertices), each coordinate offset
 * by 0.5. */
/* Fills the w by h rectangle at (x, y) with one color (GXBegin 0x80, four vertices), each coordinate offset
 * by 0.5, while lbl_1_bss_71690.unk_0 is set. */
void debug_draw_rect_fill(s16 x, s16 y, s16 w, s16 h, GXColor color) {
    if (lbl_1_bss_71690.active != 0) {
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
 * (x, y)), each coordinate offset by 0.5, while lbl_1_bss_71690.unk_0 is set. */
void debug_draw_rect_grad(s16 x, s16 y, s16 w, s16 h, GXColor c0, GXColor c1, GXColor c2, GXColor c3) {
    if (lbl_1_bss_71690.active != 0) {
        GXBegin(0x80, 0, 4);
        GXPosition3f32(0.5f + x, 0.5f + y, 0.0f);
        GXColor4u8(c0.r, c0.g, c0.b, c0.a);
        GXPosition3f32(0.5f + (x + w), 0.5f + y, 0.0f);
        GXColor4u8(c1.r, c1.g, c1.b, c1.a);
        GXPosition3f32(0.5f + (x + w), 0.5f + (y + h), 0.0f);
        GXColor4u8(c2.r, c2.g, c2.b, c2.a);
        GXPosition3f32(0.5f + x, 0.5f + (y + h), 0.0f);
        GXColor4u8(c3.r, c3.g, c3.b, c3.a);
    }
}

/* Draws n points (GXBegin 0x98) from the x and y arrays, one RGBA color per point. */
void debug_draw_points(s16 *x, s16 *y, u8 *color, u32 n) {
    u32 i;
    if (lbl_1_bss_71690.active != 0) {
        GXBegin(0x98, 0, (u16)n);
        for (i = 0; i < n; i++) {
            GXPosition3f32(*x++, *y++, 0.0f);
            GXColor4u8(color[0], color[1], color[2], color[3]);
            color += 4;
        }
    }
}

// Initialize the shared rendering state and submit the associated configuration.
void debug_draw_end(void) {
    DebugDraw *dd = (DebugDraw *)&lbl_1_bss_71690;

    set_perspective(dd->proj_0, dd->proj_1, dd->proj_2, dd->proj_3);
    fn_80074918(1, 3, 1);
    dd->active = 1;
}
