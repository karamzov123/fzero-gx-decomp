#ifndef FONT_H
#define FONT_H

#include "types.h"
#include "dolphin/gx/GXStruct.h"
#include "font_callback.h"

typedef struct FontDrawPacket FontDrawPacket;
typedef struct FontVertex {
    f32 x, y, z;
} FontVertex;

struct FontDrawPacket {
    u32 image;
    f32 x, y, z;
    f32 scale_x, scale_y;
    f32 u0, v0, u1, v1;
    s16 rotation_z, rotation_y;
    f32 alpha;
    u32 flags;
    f32 depth;
    GXColor color;
    GXColor color_add;
    u32 format;
    u16 width, height;
    void* pixels;
    FontDrawPacket* secondary;
    FontVertexCallback vertex_callback;
    f32 unk_54;
};

/* The default packet (sprite.c .rodata): callers copy it, then set the fields they draw with. */
extern const FontDrawPacket lbl_1_rodata_26F8;

void fn_1_49410(void);
void fn_1_494CC(u8 value);
void fn_1_494DC(s16 index);
void fn_1_4953C(int value);
void fn_1_4954C(f32 value);
void fn_1_4955C(f32 value1, f32 value2);
void fn_1_49590(f32 value);
void fn_1_495A0(f32 value);
void fn_1_495B0(u32 value);
void fn_1_495C8(int value);
void fn_1_495D8(u16 value1, u16 value2, f32 value3);
void fn_1_495FC(void);
void fn_1_49614(void);
void fn_1_4962C(void);
void fn_1_49644(void);
void fn_1_4965C(u8 value);
void fn_1_4966C(f32 value1, f32 value2);
void fn_1_49680(f32 value1, f32 value2);
void fn_1_496FC(f32 value1, f32 value2);
void fn_1_49714(f32 value1, f32 value2, f32 value3);
void fn_1_49728(u8 value);
void fn_1_49738(FontVertexCallback callback);
void fn_1_49748(f32 value);
void fn_1_49758(u8 value);
void fn_1_49768(u8 value);
void fn_1_49778(s16 value1, s16 value2, s16 value3, s16 value4);
void fn_1_4A0D8(const char* text);
void fn_1_4AE0C(const char* format, ...);
void fn_1_4AEB4(f32 value);
u32 fn_1_4AEC0(u32 value);
u32 fn_1_4AEE8(u32 value);
void fn_1_4AF10(const char* text);
void fn_1_4AF64(const char* format, ...);
f32 fn_1_4B040(const char* text);
f32 fn_1_4B068(const char* text);
f32 fn_1_4B090(const char* text);
s32 fn_1_4B16C(const char* text);
s32 fn_1_4B1A0(const char* text);
int fn_1_4F734(FontDrawPacket* packet);
void fn_1_4EDAC(FontDrawPacket* packet, f32 width, f32 height);
void fn_1_51678(FontDrawPacket* packet, u32 image, s16 x, s16 y, s16 width, s16 height);
void fn_1_517EC(FontDrawPacket* packet, s16 x, s16 y, s16 width, s16 height,
               s16 texture_width, s16 texture_height);
void fn_1_5233C(const FontDrawPacket* packet, FontVertex* vertex);

#endif
