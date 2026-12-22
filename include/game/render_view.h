#ifndef GAME_RENDER_VIEW_H
#define GAME_RENDER_VIEW_H

#include "types.h"
#include "font.h"

/* An off-screen view (0x64 bytes): the menus set one up per model (fn_1_8CED0), allocate its texture (fn_1_8D0A4),
 * render into it with a callback and copy the frame buffer to the texture (fn_1_8D210, fn_1_8D3F8). */
typedef struct RenderView {
    f32 left;
    f32 top;
    f32 width;
    f32 height;
    f32 near_z;
    f32 far_z;
    f32 scissor_left;
    f32 scissor_top;
    f32 scissor_width;
    f32 scissor_height;
    u16 copy_left;
    u16 copy_top;
    u16 copy_width;
    u16 copy_height;
    u16 texture_width;
    u16 texture_height;
    u32 format;
    u8 clear;  /* clear the frame buffer after the copy */
    u8 mipmap; /* halves the texture */
    u8 z_compare;
    u32 z_function;
    u8 z_update;
    f32 fov_y;
    f32 aspect;
    f32 near_plane;
    f32 far_plane;
    s16 draw_ordered; /* call DrawOrdSys after the callback */
    s32 fill;         /* fill the view with fill_color first */
    u8 fill_color[4];
    void *image;
} RenderView;

/* draws the view's contents; receives the argument given to the render call */
typedef s32 (*RenderViewCallback)(void *);

void fn_1_8CED0(RenderView *view, u16 width, u16 height);
void fn_1_8D0A4(RenderView *view);
void fn_1_8D168(RenderView *view);
void fn_1_8D1C8(RenderView *view, RenderViewCallback callback, void *arg);
void fn_1_8D1EC(RenderView *view, RenderViewCallback callback, void *arg);
u32 fn_1_8D3F8(RenderView *view, const FontDrawPacket *packet, RenderViewCallback callback, void *arg);
/* the same setup and release for `count` views */
void fn_1_12BF7C(RenderView *views, s16 count, u32 width, u32 height);
void fn_1_12C000(RenderView *views, s16 count);

#endif
