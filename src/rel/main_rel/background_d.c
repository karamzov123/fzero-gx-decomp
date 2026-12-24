#include "types.h"
#include "rel/main_rel/frustum.h"
#include "dolphin/gx/GXFunc.h"
#include "dol/gxutil.h"
#include "dol/mathutil.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/background.h"


#include "game/main_rel/background_types.h"



#include "mathutil_data.h"
/* The color is passed by value: MWCC copies it to the stack and passes the copy's address. */
extern void gx_cache_set_tev_kcolor();
extern void mathutil_mtxA_tf_point_xyz(void *, f32, f32, f32);
extern void mathutil_mtxA_rotate_z(s32);
extern void mathutil_mtxA_set_3x3_identity(void);

#include "dolphin/gx.h"
#include "dolphin/GXVert.h"

void bg_draw_sprite_list(s32 count, BgSprite *list) {
    BgSprite *sprites;
    s32 remaining;
    f32 v[4][3];
    GXColor col;
    s32 i;
    BgSprite *start;
    BgSprite *last;
    BgSprite *s;
    s32 visible;
    s32 n;
    f32 neg;
    f32 size;

    s = list;
    visible = 0;
    for (i = count; i > 0; i--, s++) {
        if (test_sphere_in_frustum(s, s->size) != 0) {
            visible++;
            s->flags &= ~1;
        } else {
            s->flags |= 1;
        }
    }
    if (visible == 0) {
        return;
    }

    gxutil_draw_noop();
    gxutil_set_vtx_desc_direct(0x2200);
    mathutil_mtxA_push();
    mathutil_mtxA_from_identity();
    GXLoadPosMtxImm(av_system_mathutil_data->mtxA, 0);
    mathutil_mtxA_pop();

    sprites = list;
    remaining = count;
    while (remaining > 0) {
        while (remaining > 0) {
            if (!(sprites->flags & 1)) {
                break;
            }
            remaining--;
            sprites++;
        }
        if (remaining == 0) {
            return;
        }
        col = sprites->color;
        gx_cache_set_tev_kcolor(0, col);
        GXBegin(0x90, 0, 8);
        start = sprites;
        remaining--;
        sprites++;
        for (i = 0; i < 8; i++) {
            GXPosition3f32(0.0f, 0.0f, 0.0f);
            GXTexCoord2f32(0.0f, 0.0f);
        }
        n = 1;
        while (remaining > 0) {
            if (!(sprites->flags & 1)) {
                if (col.r != sprites->color.r || col.g != sprites->color.g ||
                    col.b != sprites->color.b || col.a != sprites->color.a) {
                    remaining++;
                    last = sprites - 1;
                    break;
                }
                n++;
            }
            remaining--;
            sprites++;
        }
        GXBegin(0x80, 0, (u16)(n * 4));
        sprites = start;
        while (n > 0) {
            if (!(sprites->flags & 1)) {
                size = sprites->size;
                neg = -size;
                mathutil_mtxA_push();
                mathutil_mtxA_translate(sprites);
                mathutil_mtxA_set_3x3_identity();
                if (sprites->rotZ != 0) {
                    mathutil_mtxA_rotate_z(sprites->rotZ);
                }
                mathutil_mtxA_tf_point_xyz(v[0], neg, neg, 0.0f);
                mathutil_mtxA_tf_point_xyz(v[1], size, neg, 0.0f);
                mathutil_mtxA_tf_point_xyz(v[2], size, size, 0.0f);
                mathutil_mtxA_tf_point_xyz(v[3], neg, size, 0.0f);
                mathutil_mtxA_pop();
                n--;
                GXPosition3f32(v[0][0], v[0][1], v[0][2]);
                GXTexCoord2f32(0.0f, 0.0f);
                GXPosition3f32(v[1][0], v[1][1], v[1][2]);
                GXTexCoord2f32(1.0f, 0.0f);
                GXPosition3f32(v[2][0], v[2][1], v[2][2]);
                GXTexCoord2f32(1.0f, 1.0f);
                GXPosition3f32(v[3][0], v[3][1], v[3][2]);
                GXTexCoord2f32(0.0f, 1.0f);
            }
            sprites++;
        }
        remaining--;
        sprites = last + 1;
    }
}

void bg_draw_sprite(BgSprite *sprite) {
    f32 v[4][3];
    GXColor col;
    f32 neg;
    f32 size;

    if (test_sphere_in_frustum(sprite, sprite->size) == 0) {
        sprite->flags |= 1;
        return;
    }
    sprite->flags &= ~1;
    gxutil_draw_noop();
    gxutil_set_vtx_desc_direct(0x2200);
    mathutil_mtxA_push();
    mathutil_mtxA_from_identity();
    GXLoadPosMtxImm(av_system_mathutil_data->mtxA, 0);
    mathutil_mtxA_pop();
    col = sprite->color;
    gx_cache_set_tev_kcolor(0, col);
    GXBegin(0x90, 0, 8);
    GXPosition3f32(0.0f, 0.0f, 0.0f);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(0.0f, 0.0f, 0.0f);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(0.0f, 0.0f, 0.0f);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(0.0f, 0.0f, 0.0f);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(0.0f, 0.0f, 0.0f);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(0.0f, 0.0f, 0.0f);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(0.0f, 0.0f, 0.0f);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(0.0f, 0.0f, 0.0f);
    GXTexCoord2f32(0.0f, 0.0f);
    GXBegin(0x80, 0, 4);
    size = sprite->size;
    neg = -size;
    mathutil_mtxA_push();
    mathutil_mtxA_translate(sprite);
    if (sprite->rotZ != 0) {
        mathutil_mtxA_rotate_z(sprite->rotZ);
    }
    mathutil_mtxA_tf_point_xyz(v[0], neg, neg, 0.0f);
    mathutil_mtxA_tf_point_xyz(v[1], size, neg, 0.0f);
    mathutil_mtxA_tf_point_xyz(v[2], size, size, 0.0f);
    mathutil_mtxA_tf_point_xyz(v[3], neg, size, 0.0f);
    mathutil_mtxA_pop();
    GXPosition3f32(v[0][0], v[0][1], v[0][2]);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(v[1][0], v[1][1], v[1][2]);
    GXTexCoord2f32(1.0f, 0.0f);
    GXPosition3f32(v[2][0], v[2][1], v[2][2]);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(v[3][0], v[3][1], v[3][2]);
    GXTexCoord2f32(0.0f, 1.0f);
}

void bg_draw_quad(BackgroundQuad *quad) {
    f32 pos[3];
    u32 color;
    f32 v[4][3];
    f32 radius;
    f32 neg;
    f32 size;

    pos[0] = quad->mtx[0][3];
    pos[1] = quad->mtx[1][3];
    pos[2] = quad->mtx[2][3];
    if (quad->flags & 2) {
        radius = quad->cull_radius;
    } else {
        radius = quad->half_size;
    }
    if (!(quad->flags & 4) && test_sphere_in_frustum(pos, radius) == 0) {
        quad->flags |= 1;
        return;
    }
    quad->flags &= ~1;
    gxutil_draw_noop();
    gxutil_set_vtx_desc_direct(0x2200);
    mathutil_mtxA_push();
    mathutil_mtxA_from_identity();
    GXLoadPosMtxImm(av_system_mathutil_data->mtxA, 0);
    mathutil_mtxA_pop();
    color = quad->color.word;
    gx_cache_set_tev_kcolor(0, &color);
    GXBegin(0x90, 0, 8);
    GXPosition3f32(0.0f, 0.0f, 0.0f);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(0.0f, 0.0f, 0.0f);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(0.0f, 0.0f, 0.0f);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(0.0f, 0.0f, 0.0f);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(0.0f, 0.0f, 0.0f);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(0.0f, 0.0f, 0.0f);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(0.0f, 0.0f, 0.0f);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(0.0f, 0.0f, 0.0f);
    GXTexCoord2f32(0.0f, 0.0f);
    GXBegin(0x80, 0, 4);
    size = quad->half_size;
    neg = -size;
    mathutil_mtxA_push();
    mathutil_mtxA_mult_right(quad->mtx);
    mathutil_mtxA_tf_point_xyz(v[0], neg, neg, 0.0f);
    mathutil_mtxA_tf_point_xyz(v[1], size, neg, 0.0f);
    mathutil_mtxA_tf_point_xyz(v[2], size, size, 0.0f);
    mathutil_mtxA_tf_point_xyz(v[3], neg, size, 0.0f);
    mathutil_mtxA_pop();
    GXPosition3f32(v[0][0], v[0][1], v[0][2]);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(v[1][0], v[1][1], v[1][2]);
    GXTexCoord2f32(1.0f, 0.0f);
    GXPosition3f32(v[2][0], v[2][1], v[2][2]);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(v[3][0], v[3][1], v[3][2]);
    GXTexCoord2f32(0.0f, 1.0f);
}

extern void gx_cache_set_tev_kcolor();
extern void mathutil_mtxA_tf_point_xyz(void *, f32, f32, f32);
void bg_draw_quad_nostate(BackgroundQuad *quad) {
    f32 pos[3];
    f32 radius;
    f32 v[4][3];
    u32 color;
    f32 neg;
    f32 size;

    pos[0] = quad->mtx[0][3];
    pos[1] = quad->mtx[1][3];
    pos[2] = quad->mtx[2][3];
    if (quad->flags & 2) {
        radius = quad->cull_radius;
    } else {
        radius = quad->half_size;
    }
    if (!(quad->flags & 4) && test_sphere_in_frustum(pos, radius) == 0) {
        quad->flags |= 1;
    } else {
        quad->flags &= ~1;
        color = quad->color.word;
        gx_cache_set_tev_kcolor(0, &color);
        GXBegin(0x90, 0, 8);
        GXPosition3f32(0.0f, 0.0f, 0.0f);
        GXTexCoord2f32(0.0f, 0.0f);
        GXPosition3f32(0.0f, 0.0f, 0.0f);
        GXTexCoord2f32(0.0f, 0.0f);
        GXPosition3f32(0.0f, 0.0f, 0.0f);
        GXTexCoord2f32(0.0f, 0.0f);
        GXPosition3f32(0.0f, 0.0f, 0.0f);
        GXTexCoord2f32(0.0f, 0.0f);
        GXPosition3f32(0.0f, 0.0f, 0.0f);
        GXTexCoord2f32(0.0f, 0.0f);
        GXPosition3f32(0.0f, 0.0f, 0.0f);
        GXTexCoord2f32(0.0f, 0.0f);
        GXPosition3f32(0.0f, 0.0f, 0.0f);
        GXTexCoord2f32(0.0f, 0.0f);
        GXPosition3f32(0.0f, 0.0f, 0.0f);
        GXTexCoord2f32(0.0f, 0.0f);
        GXBegin(0x80, 0, 4);
        size = quad->half_size;
        neg = -size;
        mathutil_mtxA_push();
        mathutil_mtxA_mult_right(quad->mtx);
        mathutil_mtxA_tf_point_xyz(v[0], neg, neg, 0.0f);
        mathutil_mtxA_tf_point_xyz(v[1], size, neg, 0.0f);
        mathutil_mtxA_tf_point_xyz(v[2], size, size, 0.0f);
        mathutil_mtxA_tf_point_xyz(v[3], neg, size, 0.0f);
        mathutil_mtxA_pop();
        GXPosition3f32(v[0][0], v[0][1], v[0][2]);
        GXTexCoord2f32(0.0f, 0.0f);
        GXPosition3f32(v[1][0], v[1][1], v[1][2]);
        GXTexCoord2f32(1.0f, 0.0f);
        GXPosition3f32(v[2][0], v[2][1], v[2][2]);
        GXTexCoord2f32(1.0f, 1.0f);
        GXPosition3f32(v[3][0], v[3][1], v[3][2]);
        GXTexCoord2f32(0.0f, 1.0f);
    }
}

void bg_draw_sprite_nostate(BgSprite *sprite) {
    f32 v[4][3];
    GXColor col;
    f32 neg;
    f32 size;

    if (test_sphere_in_frustum(sprite, sprite->size) == 0) {
        sprite->flags |= 1;
    } else {
        sprite->flags &= ~1;
        col = sprite->color;
        gx_cache_set_tev_kcolor(0, col);
        GXBegin(0x90, 0, 8);
        GXPosition3f32(0.0f, 0.0f, 0.0f);
        GXTexCoord2f32(0.0f, 0.0f);
        GXPosition3f32(0.0f, 0.0f, 0.0f);
        GXTexCoord2f32(0.0f, 0.0f);
        GXPosition3f32(0.0f, 0.0f, 0.0f);
        GXTexCoord2f32(0.0f, 0.0f);
        GXPosition3f32(0.0f, 0.0f, 0.0f);
        GXTexCoord2f32(0.0f, 0.0f);
        GXPosition3f32(0.0f, 0.0f, 0.0f);
        GXTexCoord2f32(0.0f, 0.0f);
        GXPosition3f32(0.0f, 0.0f, 0.0f);
        GXTexCoord2f32(0.0f, 0.0f);
        GXPosition3f32(0.0f, 0.0f, 0.0f);
        GXTexCoord2f32(0.0f, 0.0f);
        GXPosition3f32(0.0f, 0.0f, 0.0f);
        GXTexCoord2f32(0.0f, 0.0f);
        GXBegin(0x80, 0, 4);
        size = sprite->size;
        neg = -size;
        mathutil_mtxA_push();
        mathutil_mtxA_translate(sprite);
        if (sprite->rotZ != 0) {
            mathutil_mtxA_rotate_z(sprite->rotZ);
        }
        mathutil_mtxA_tf_point_xyz(v[0], neg, neg, 0.0f);
        mathutil_mtxA_tf_point_xyz(v[1], size, neg, 0.0f);
        mathutil_mtxA_tf_point_xyz(v[2], size, size, 0.0f);
        mathutil_mtxA_tf_point_xyz(v[3], neg, size, 0.0f);
        mathutil_mtxA_pop();
        GXPosition3f32(v[0][0], v[0][1], v[0][2]);
        GXTexCoord2f32(0.0f, 0.0f);
        GXPosition3f32(v[1][0], v[1][1], v[1][2]);
        GXTexCoord2f32(1.0f, 0.0f);
        GXPosition3f32(v[2][0], v[2][1], v[2][2]);
        GXTexCoord2f32(1.0f, 1.0f);
        GXPosition3f32(v[3][0], v[3][1], v[3][2]);
        GXTexCoord2f32(0.0f, 1.0f);
    }
}
