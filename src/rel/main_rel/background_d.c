#include "game/main_rel/sprites.h"
#include "dolphin/gx/GXEnum.h"
#include "dol/mathutil_angle.h"
#include "dol/av.h"
#include "types.h"
#include "dol/gx_state_cache.h"
#include "rel/main_rel/frustum.h"
#include "dolphin/gx/GXFunc.h"
#include "dol/gxutil.h"
#include "dol/mathutil.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/background.h"


#include "game/main_rel/background_types.h"



#include "mathutil_data.h"

#include "dolphin/gx.h"
#include "dolphin/GXVert.h"

/* Vertex format and matrix of a quad in camera coordinates. */
static inline void bg_begin_quad(void) {
    gxutil_draw_noop();
    gxutil_set_vtx_desc_direct(GX_VA_BIT(GX_VA_POS) | GX_VA_BIT(GX_VA_TEX0));
    mathutil_mtxA_push();
    mathutil_mtxA_from_identity();
    GXLoadPosMtxImm(av_system_mathutil_data->mtxA, GX_PNMTX0);
    mathutil_mtxA_pop();
}

void bg_draw_sprite_list(s32 count, BgSprite *list) {
    BgSprite *sprites;
    s32 remaining;
    Vec3 v[4];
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
            s->flags &= ~SPRITE3D_OUTSIDE_VIEW;
        } else {
            s->flags |= SPRITE3D_OUTSIDE_VIEW;
        }
    }
    if (visible == 0) {
        return;
    }

    bg_begin_quad();

    sprites = list;
    remaining = count;
    while (remaining > 0) {
        while (remaining > 0) {
            if (!(sprites->flags & SPRITE3D_OUTSIDE_VIEW)) {
                break;
            }
            remaining--;
            sprites++;
        }
        if (remaining == 0) {
            return;
        }
        col = sprites->color;
        gx_cache_set_tev_kcolor(GX_KCOLOR0, col);
        GXBegin(GX_TRIANGLES, GX_VTXFMT0, 8);
        start = sprites;
        remaining--;
        sprites++;
        for (i = 0; i < 8; i++) {
            GXPosition3f32(0.0f, 0.0f, 0.0f);
            GXTexCoord2f32(0.0f, 0.0f);
        }
        n = 1;
        while (remaining > 0) {
            if (!(sprites->flags & SPRITE3D_OUTSIDE_VIEW)) {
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
        GXBegin(GX_QUADS, GX_VTXFMT0, (u16)(n * 4));
        sprites = start;
        while (n > 0) {
            if (!(sprites->flags & SPRITE3D_OUTSIDE_VIEW)) {
                size = sprites->size;
                neg = -size;
                mathutil_mtxA_push();
                mathutil_mtxA_translate(&sprites->pos);
                mathutil_mtxA_set_3x3_identity();
                if (sprites->rotZ != 0) {
                    mathutil_mtxA_rotate_z(sprites->rotZ);
                }
                mathutil_mtxA_tf_point_xyz(&v[0], neg, neg, 0.0f);
                mathutil_mtxA_tf_point_xyz(&v[1], size, neg, 0.0f);
                mathutil_mtxA_tf_point_xyz(&v[2], size, size, 0.0f);
                mathutil_mtxA_tf_point_xyz(&v[3], neg, size, 0.0f);
                mathutil_mtxA_pop();
                n--;
                GXPosition3f32(v[0].x, v[0].y, v[0].z);
                GXTexCoord2f32(0.0f, 0.0f);
                GXPosition3f32(v[1].x, v[1].y, v[1].z);
                GXTexCoord2f32(1.0f, 0.0f);
                GXPosition3f32(v[2].x, v[2].y, v[2].z);
                GXTexCoord2f32(1.0f, 1.0f);
                GXPosition3f32(v[3].x, v[3].y, v[3].z);
                GXTexCoord2f32(0.0f, 1.0f);
            }
            sprites++;
        }
        remaining--;
        sprites = last + 1;
    }
}

/* Eight empty vertices in front of the quad (retail does this before every sprite). */
static inline void bg_draw_empty_triangles(void) {
    GXBegin(GX_TRIANGLES, GX_VTXFMT0, 8);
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
}

void bg_draw_sprite(BgSprite *sprite) {
    Vec3 v[4];
    GXColor col;
    f32 neg;
    f32 size;

    if (test_sphere_in_frustum(sprite, sprite->size) == 0) {
        sprite->flags |= SPRITE3D_OUTSIDE_VIEW;
        return;
    }
    sprite->flags &= ~SPRITE3D_OUTSIDE_VIEW;
    bg_begin_quad();
    col = sprite->color;
    gx_cache_set_tev_kcolor(GX_KCOLOR0, col);
    bg_draw_empty_triangles();
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    size = sprite->size;
    neg = -size;
    mathutil_mtxA_push();
    mathutil_mtxA_translate(&sprite->pos);
    if (sprite->rotZ != 0) {
        mathutil_mtxA_rotate_z(sprite->rotZ);
    }
    mathutil_mtxA_tf_point_xyz(&v[0], neg, neg, 0.0f);
    mathutil_mtxA_tf_point_xyz(&v[1], size, neg, 0.0f);
    mathutil_mtxA_tf_point_xyz(&v[2], size, size, 0.0f);
    mathutil_mtxA_tf_point_xyz(&v[3], neg, size, 0.0f);
    mathutil_mtxA_pop();
    GXPosition3f32(v[0].x, v[0].y, v[0].z);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(v[1].x, v[1].y, v[1].z);
    GXTexCoord2f32(1.0f, 0.0f);
    GXPosition3f32(v[2].x, v[2].y, v[2].z);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(v[3].x, v[3].y, v[3].z);
    GXTexCoord2f32(0.0f, 1.0f);
}

void bg_draw_quad(BackgroundQuad *quad) {
    f32 pos[3];
    GXColor color;
    Vec3 v[4];
    f32 radius;
    f32 neg;
    f32 size;

    pos[0] = quad->mtx[0][3];
    pos[1] = quad->mtx[1][3];
    pos[2] = quad->mtx[2][3];
    if (quad->flags & SPRITE3D_RADIUS_IS_HEIGHT) {
        radius = quad->cull_radius;
    } else {
        radius = quad->half_size;
    }
    if (!(quad->flags & SPRITE3D_ALWAYS_DRAWN) && test_sphere_in_frustum(pos, radius) == 0) {
        quad->flags |= SPRITE3D_OUTSIDE_VIEW;
        return;
    }
    quad->flags &= ~SPRITE3D_OUTSIDE_VIEW;
    bg_begin_quad();
    color = quad->color;
    gx_cache_set_tev_kcolor(GX_KCOLOR0, color);
    bg_draw_empty_triangles();
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    size = quad->half_size;
    neg = -size;
    mathutil_mtxA_push();
    mathutil_mtxA_mult_right(quad->mtx);
    mathutil_mtxA_tf_point_xyz(&v[0], neg, neg, 0.0f);
    mathutil_mtxA_tf_point_xyz(&v[1], size, neg, 0.0f);
    mathutil_mtxA_tf_point_xyz(&v[2], size, size, 0.0f);
    mathutil_mtxA_tf_point_xyz(&v[3], neg, size, 0.0f);
    mathutil_mtxA_pop();
    GXPosition3f32(v[0].x, v[0].y, v[0].z);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(v[1].x, v[1].y, v[1].z);
    GXTexCoord2f32(1.0f, 0.0f);
    GXPosition3f32(v[2].x, v[2].y, v[2].z);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(v[3].x, v[3].y, v[3].z);
    GXTexCoord2f32(0.0f, 1.0f);
}

void bg_draw_quad_nostate(BackgroundQuad *quad) {
    f32 pos[3];
    f32 radius;
    Vec3 v[4];
    GXColor color;
    f32 neg;
    f32 size;

    pos[0] = quad->mtx[0][3];
    pos[1] = quad->mtx[1][3];
    pos[2] = quad->mtx[2][3];
    if (quad->flags & SPRITE3D_RADIUS_IS_HEIGHT) {
        radius = quad->cull_radius;
    } else {
        radius = quad->half_size;
    }
    if (!(quad->flags & SPRITE3D_ALWAYS_DRAWN) && test_sphere_in_frustum(pos, radius) == 0) {
        quad->flags |= SPRITE3D_OUTSIDE_VIEW;
    } else {
        quad->flags &= ~SPRITE3D_OUTSIDE_VIEW;
        color = quad->color;
        gx_cache_set_tev_kcolor(GX_KCOLOR0, color);
        bg_draw_empty_triangles();
        GXBegin(GX_QUADS, GX_VTXFMT0, 4);
        size = quad->half_size;
        neg = -size;
        mathutil_mtxA_push();
        mathutil_mtxA_mult_right(quad->mtx);
        mathutil_mtxA_tf_point_xyz(&v[0], neg, neg, 0.0f);
        mathutil_mtxA_tf_point_xyz(&v[1], size, neg, 0.0f);
        mathutil_mtxA_tf_point_xyz(&v[2], size, size, 0.0f);
        mathutil_mtxA_tf_point_xyz(&v[3], neg, size, 0.0f);
        mathutil_mtxA_pop();
        GXPosition3f32(v[0].x, v[0].y, v[0].z);
        GXTexCoord2f32(0.0f, 0.0f);
        GXPosition3f32(v[1].x, v[1].y, v[1].z);
        GXTexCoord2f32(1.0f, 0.0f);
        GXPosition3f32(v[2].x, v[2].y, v[2].z);
        GXTexCoord2f32(1.0f, 1.0f);
        GXPosition3f32(v[3].x, v[3].y, v[3].z);
        GXTexCoord2f32(0.0f, 1.0f);
    }
}

void bg_draw_sprite_nostate(BgSprite *sprite) {
    Vec3 v[4];
    GXColor col;
    f32 neg;
    f32 size;

    if (test_sphere_in_frustum(sprite, sprite->size) == 0) {
        sprite->flags |= SPRITE3D_OUTSIDE_VIEW;
    } else {
        sprite->flags &= ~SPRITE3D_OUTSIDE_VIEW;
        col = sprite->color;
        gx_cache_set_tev_kcolor(GX_KCOLOR0, col);
        bg_draw_empty_triangles();
        GXBegin(GX_QUADS, GX_VTXFMT0, 4);
        size = sprite->size;
        neg = -size;
        mathutil_mtxA_push();
        mathutil_mtxA_translate(&sprite->pos);
        if (sprite->rotZ != 0) {
            mathutil_mtxA_rotate_z(sprite->rotZ);
        }
        mathutil_mtxA_tf_point_xyz(&v[0], neg, neg, 0.0f);
        mathutil_mtxA_tf_point_xyz(&v[1], size, neg, 0.0f);
        mathutil_mtxA_tf_point_xyz(&v[2], size, size, 0.0f);
        mathutil_mtxA_tf_point_xyz(&v[3], neg, size, 0.0f);
        mathutil_mtxA_pop();
        GXPosition3f32(v[0].x, v[0].y, v[0].z);
        GXTexCoord2f32(0.0f, 0.0f);
        GXPosition3f32(v[1].x, v[1].y, v[1].z);
        GXTexCoord2f32(1.0f, 0.0f);
        GXPosition3f32(v[2].x, v[2].y, v[2].z);
        GXTexCoord2f32(1.0f, 1.0f);
        GXPosition3f32(v[3].x, v[3].y, v[3].z);
        GXTexCoord2f32(0.0f, 1.0f);
    }
}
