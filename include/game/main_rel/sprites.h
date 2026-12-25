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
    u32 flags; /* SPRITE3D_* */
    GXColor color;
} BackgroundQuad;

CHECK_SIZE(BackgroundQuad, 0x40);

/* BackgroundQuad.flags; BgSprite.flags has only the first */
#define SPRITE3D_OUTSIDE_VIEW 0x1
#define SPRITE3D_RADIUS_IS_HEIGHT 0x2
#define SPRITE3D_ALWAYS_DRAWN 0x4

/* A quad that faces the camera. */
typedef struct BgSprite {
    Vec3 pos;
    f32 size;
    s16 rotZ;
    u16 flags; /* SPRITE3D_* */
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
