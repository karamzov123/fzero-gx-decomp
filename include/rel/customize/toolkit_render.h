#ifndef REL_CUSTOMIZE_TOOLKIT_RENDER_H
#define REL_CUSTOMIZE_TOOLKIT_RENDER_H

#include "types.h"
#include "font_callback.h"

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
    FontVertexCallback color_ptr;
    u32 unk_54;
} fn_3_1C278_Fn3_1C278_Packet;

void fn_1_49738(FontVertexCallback callback);
void fn_1_5233C(const struct FontDrawPacket *packet, struct FontVertex *vertices);
void fn_3_1C278(s16 id, s16 a, s16 b, s16 c, FontVertexCallback color, f32 alpha);
void fn_3_1C8D0(s16 id, FontVertexCallback color, f32 alpha);
void fn_3_2406C(const struct FontDrawPacket *packet, struct FontVertex *vertices);
void fn_3_240A4(const struct FontDrawPacket *packet, struct FontVertex *vertices);
void fn_3_240DC(const struct FontDrawPacket *packet, struct FontVertex *vertices);

#endif
