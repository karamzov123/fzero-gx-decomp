#ifndef GAME_RENDER_VIEW_H
#define GAME_RENDER_VIEW_H

#include "types.h"
#include "font.h"

/* An off-screen view (0x64 bytes): the menus set one up per model (render_view_init), allocate its texture (render_view_alloc_image),
 * render into it with a callback and copy the frame buffer to the texture (render_view_draw_common, render_view_draw_as_sprite). */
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
    GXColor fill_color;
    void *image;
} RenderView;

/* draws the view's contents; receives the argument given to the render call */
typedef s32 (*RenderViewCallback)(void *);

void render_view_init(RenderView *view, u16 width, u16 height);
void render_view_alloc_image(RenderView *view);
void render_view_free_image(RenderView *view);
void render_view_draw_to_image(RenderView *view, RenderViewCallback callback, void *context);
void render_view_draw(RenderView *view, RenderViewCallback callback, void *context);
u32 render_view_draw_as_sprite(RenderView *view, const FontDrawPacket *packet, RenderViewCallback callback, void *arg);
/* the same setup and release for `count` views */
void sels_init_views(RenderView *views, s16 count, u32 width, u32 height);
void sels_free_views(RenderView *views, s16 count);

#endif
