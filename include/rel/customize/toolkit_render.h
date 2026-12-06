#ifndef REL_CUSTOMIZE_TOOLKIT_RENDER_H
#define REL_CUSTOMIZE_TOOLKIT_RENDER_H

#include "types.h"

typedef struct {
    u8 r, g, b, a;
} fn_3_1C278_Fn3_1C278_Rgba;

typedef struct {
    u32 image;
    f32 x, y, z;
    f32 scale_x, scale_y;
    f32 u0, v0, u1, v1;
    s16 rotation_z, rotation_y;
    f32 alpha;
    u32 flags;
    f32 depth;
    u8 color[4], color_add[4];
    u32 format;
    u16 width, height;
    void *pixels;
    void *secondary;
    void *color_ptr;
    u32 unk_54;
} fn_3_1C278_Fn3_1C278_Packet;

void fn_3_1C8D0(s16 id, void *color, f32 alpha);

#endif
