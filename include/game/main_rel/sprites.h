#ifndef GAME_MAIN_REL_SPRITES_H
#define GAME_MAIN_REL_SPRITES_H

#include "types.h"
#include "layout_check.h"
#include "game/vec3.h"
#include "dolphin/gx/GXStruct.h"

/* A textured quad in its own matrix (background_d.c draws it). */
typedef struct BackgroundQuad {
    f32 half_size;
    f32 cull_radius;
    f32 mtx[3][4];
    u32 flags; /* 1: outside the view, 2: the height is the radius, 4: always drawn */
    union {
        u8 bytes[4];
        u32 word;
    } color;
} BackgroundQuad;

CHECK_SIZE(BackgroundQuad, 0x40);

/* A quad that faces the camera. */
typedef struct BgSprite {
    Vec3 pos;
    f32 size;
    s16 rotZ;
    u16 flags; /* 1: outside the view */
    GXColor color;
} BgSprite;

CHECK_SIZE(BgSprite, 0x18);

struct AvModel;

/* The frame's queues (ptclput.c), 0x100 of each at most. The model supplies the quad's texture. */
int ptclput_add_quad(const BackgroundQuad *quad, const struct AvModel *model);
s32 ptclput_add_sprite(BgSprite *sprite);
void bg_draw_quad_nostate(BackgroundQuad *quad);
void bg_draw_sprite_nostate(BgSprite *sprite);

#endif
