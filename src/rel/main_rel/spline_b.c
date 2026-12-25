#include "dolphin/gx/GXEnum.h"
#include "game/inline_math.h"
#include "game/mtx34.h"
#include "minmax.h"
#include "dolphin/gx/GXStruct.h"
#include "game/main_rel/course_work.h"
#include "types.h"
#include "game/scene_models.h"
#include "rel/main_rel/frustum.h"
#include "rel/main_rel/camera_view.h"
#include "dolphin/gx/GXFunc.h"
#include "dol/gxutil.h"
#include "dol/mathutil.h"
#include "version.h"
#include "ppc_intrinsics.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/burner.h"
#include "rel/main_rel/camera.h"
#include "game/vec3.h"
#include "mathutil.h"
#include "mathutil_vec_distance_sq.h"
#include "rel/main_rel/car_test.h"
#include "dolphin/gx.h"
#include "dolphin/GXVert.h"
#include "game/rand.h"
#include "game/main_rel/course_work.h"
#include "dol/gx_state_cache.h"
#include "rel/main_rel/background_api.h"

void bg_fir_init_motes(BgFirWork *motes);
void bg_fir_update_motes(BgFirWork *motes);
void bg_fir_draw_motes(BgFirWork *obj);

// bg_fir_load: empty in retail (single blr).
void bg_fir_load(void) {
}

void bg_fir_init(void) {
    BgFirWork *motes = current_background.work;
    background_init_common();
    bg_fir_init_motes(motes);
}

void bg_fir_start(void) {
}

// Update the common background, then the motes (one view only).
void bg_fir_update(void) {
    BgFirWork *state;

    state = current_background.work;
    background_update_common();
    if (state->active != 0) {
        bg_fir_update_motes(state);
    }
}

void bg_fir_exit(void) {
}

void bg_fir_draw(void) {
    BgFirWork *obj = current_background.work;

    background_draw_common();
    if (obj->active != 0) {
        bg_fir_draw_motes(obj);
    }
}

void bg_fir_noop(void) {
}

void bg_fir_init_motes(BgFirWork *motes) {
    s32 i;
    Mote *node;
    MoteModel *model;

    if (camera_get_view_count() < 2) {
        motes->active = 1;
    } else {
        motes->active = 0;
        return;
    }

    motes->density = 0.0f;
    node = motes->motes;
    model = (MoteModel *)effect_models->entries[EFFECT_MODEL_CIR_GRAD_C_R1S1].model;
    motes->texture = model->texture;
    motes->texture2 = model->texture;

    for (i = 0; i < 36; i++, node++) {
        node->pos.x = 6.0f * RAND01();
        node->pos.y = 6.0f * RAND01();
        node->pos.z = 6.0f * RAND01();
        node->prev = node->pos;
        node->vel.x = 0.0f;
        node->vel.y = 0.0f;
        node->vel.z = 0.0f;
        node->alpha = 0.0f;
        node->base_size = 0.02f * (RAND01() + 1.0f);
        node->size = node->base_size;
        node->life = 15.0f * RAND01();
    }
}

#include "game/vec3.h"

#include "mathutil_data.h"
#include "game/scene_work.h"


/* F-Zero AX (disc GFZJ8P Rev C, sys/main.dol, address 800fb598) has this function too. It showed that the order of the
 * first constants (0.1f, 36.0f, 0.5, 1.5f) is the function's own; the CLAMP below gives that order. */
void bg_fir_update_motes(BgFirWork *motes) {
    f32 size_flicker;
    f32 rnd, density;
    s32 i;
    BgFirWork *work = motes;
    Mote *mote;
    s32 active_count;
    f32 zero;
    f32 speed;
    Vec3 cur_camera_pos;
    Vec3 prev_camera_pos;

    mathutil_mtxA_from_mtx(game_scene_work->prev_view_mtx);
    mathutil_mtxA_rigid_inv_tf_origin(&prev_camera_pos);
    mathutil_mtxA_from_mtx(av_system_mathutil_data->mtxB);
    mathutil_mtxA_rigid_inv_tf_origin(&cur_camera_pos);
    work->camera_speed = mathutil_sqrt(mathutil_vec_distance_sq(&cur_camera_pos, &prev_camera_pos));
    density = work->density;
    work->density = density + 0.1f * (1.0f - density);
    active_count = 36.0f * work->density;
    if (work->camera_speed > 0.5) {
        active_count = active_count * (1.0f / CLAMP_LOW_FIRST(work->camera_speed - 2.0f, 1.5f, 2.0f));
    }
    mote = work->motes;
    for (i = 36; i > 0; i--) {
        if (active_count > i && mote->life == 0) {
            zero = 0.0f;
            mote->pos.x = 6.0f * RAND01();
            mote->pos.y = 6.0f * RAND01();
            mote->pos.z = 6.0f * RAND01();
            mote->prev = mote->pos;
            mote->vel.x = zero + 0.4f * (RAND01() - 0.5f);
            mote->vel.y = 0.1f + 0.2f * RAND01();
            mote->vel.z = zero + 0.4f * (RAND01() - 0.5f);
            mote->alpha = zero;
            mote->size = 0.02f * (1.0f + RAND01());
            mote->base_size = 0.02f * (1.0f + RAND01());
            mote->size = mote->base_size;
            mote->life = 30.0f + 180.0f * RAND01();
        }
        if (mote->life > 0) {
            speed = mathutil_sqrt(vec3_len_sq(&mote->vel));
            size_flicker = 1.0f / (1.0f + 2.5f * speed);
            mote->size = (1.0f - size_flicker * RAND01()) * mote->base_size;
            rnd = RAND01();
            mote->vel.x = mote->vel.x + 0.025f * (speed * (rnd - 0.5f));
            rnd = RAND01();
            mote->vel.y = mote->vel.y + 0.025f * (speed * (rnd - 0.5f));
            rnd = RAND01();
            mote->vel.z += 0.025f * (speed * (rnd - 0.5f));
            zero = 0.0f;
            mote->vel.y += 0.0005f;
            mote->vel.x += 0.04f * (zero - mote->vel.x);
            mote->vel.y += 0.04f * (0.2f - mote->vel.y);
            mote->vel.z += 0.04f * (zero - mote->vel.z);
            mote->prev = mote->pos;
            rnd = RAND01();
            mote->pos.x = mote->pos.x + (mote->vel.x + 0.05f * (rnd - 0.5f));
            rnd = RAND01();
            mote->pos.y = mote->pos.y + (mote->vel.y + 0.05f * (rnd - 0.5f));
            rnd = RAND01();
            mote->pos.z = mote->pos.z + (mote->vel.z + 0.05f * (rnd - 0.5f));
            while (mote->pos.x < 0.0f) mote->pos.x += 6.0f;
            while (mote->pos.x > 6.0f) mote->pos.x -= 6.0f;
            while (mote->pos.y < 0.0f) mote->pos.y += 6.0f;
            while (mote->pos.y > 6.0f) mote->pos.y -= 6.0f;
            while (mote->pos.z < 0.0f) mote->pos.z += 6.0f;
            while (mote->pos.z > 6.0f) mote->pos.z -= 6.0f;
            mote->life--;
            if (mote->life < 15.0f) {
                mote->alpha = mote->alpha * ((f32)mote->life / (mote->life + 1));
            } else {
                mote->alpha = mote->alpha + 0.2f * (1.0f - mote->alpha);
            }
            if (mote->life <= 0) {
                mote->alpha = 0.0f;
                mote->life = 0;
            }
        }
        mote++;
    }
}

#ifndef GAME_MAIN_REL_CAMERA_TYPES_H

#endif  // GAME_MAIN_REL_CAMERA_TYPES_H

#ifdef __MWERKS__
extern s16 mathutil_atan2(f32, f32);
#else
extern s32 mathutil_atan2(f32, f32);
#endif
#ifdef __MWERKS__
extern void mathutil_mtxA_rotate_z(s16);
#else
extern void mathutil_mtxA_rotate_z(s32);
#endif

/* Eight dummy vertices that flush the previous draw state. */
#define F65_DUMMY_QUADS()                                                   \
    do {                                                                    \
        F65_DUMMY_VTX(); F65_DUMMY_VTX(); F65_DUMMY_VTX(); F65_DUMMY_VTX(); \
        F65_DUMMY_VTX(); F65_DUMMY_VTX(); F65_DUMMY_VTX(); F65_DUMMY_VTX(); \
    } while (0)
#define F65_DUMMY_VTX()                                                     \
    GXPosition3f32(0.0f, 0.0f, -10.0f);                                     \
    GXTexCoord2f32(0.0f, 0.0f)

/* Byte view of the current colour: indexed access keeps &cur.g/&cur.b live. */
#define CUR(i) (((u8 *)&cur)[i])

/* fades from 1 by `rate` a frame once `speed` passes 1, down to `low` */
static inline f32 bg_fir_calc_speed_fade(f32 speed, f32 rate, f32 low) {
    return CLAMP_LOW_FIRST(1.0f - (speed - 1.0f) * rate, low, 1.0f);
}

void bg_fir_draw_motes(BgFirWork *obj) {
    Vec3 quad[4];
    Mtx34 mtxA;
    Mtx34 mtxB;
    Mtx34 mtxC;
    Mtx34 mtxD;
    Vec3 pos;
    Vec3 prev_pos;
    Vec3 snap;
    Vec3 offset;
    GXColor cur;
    GXColor newColor;
    s32 n;
    Mote *node;
    s32 k;
    f32 scale;
    f32 alpha;
    f32 size;
    f32 grow;
    f32 dist;
    f32 width;
    f32 len;
    BgFirWork *effect;
    s32 i;
    s32 j;
    s16 angle;

    effect = obj;
    scale = bg_fir_calc_speed_fade(effect->camera_speed, 0.049999997f, 0.8f);

    gx_cache_load_tex_obj(effect->texture, GX_TEXMAP0);
    gx_cache_set_blend_mode(GX_BM_BLEND, GX_BL_ONE, GX_BL_ONE, GX_LO_CLEAR);
    gx_cache_set_z_mode(1, GX_LEQUAL, 0);
    gxutil_set_fog_enable(0);
    gx_cache_set_cull_mode(GX_CULL_NONE);
    gx_cache_set_tev_direct(GX_TEVSTAGE0);
    gx_cache_set_tex_coord_gen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, 0, GX_PTIDENTITY);
    gx_cache_set_tev_order(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    gx_cache_set_tev_kcolor_sel(GX_TEVSTAGE0, GX_TEV_KCSEL_K0);
    gx_cache_set_tev_kalpha_sel(GX_TEVSTAGE0, GX_TEV_KASEL_K0_A);
    gx_cache_set_tev_color_in(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_TEXC, GX_CC_KONST, GX_CC_ZERO);
    gx_cache_set_tev_color_op(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
    gx_cache_set_tev_alpha_in(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_KONST, GX_CA_ZERO);
    gx_cache_set_tev_alpha_op(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
    gx_cache_set_num_tev_stages(1);
    gx_cache_set_num_tex_gens(1);
    gx_cache_set_num_ind_stages(0);
    gx_cache_set_num_chans(0);
    gxutil_draw_noop();
    gxutil_set_vtx_desc_direct(GX_VA_BIT(GX_VA_POS) | GX_VA_BIT(GX_VA_TEX0));
    mathutil_mtxA_from_identity();
    GXLoadPosMtxImm(av_system_mathutil_data->mtxA, GX_PNMTX0);

    CUR(0) = 216;
    CUR(1) = 122;
    CUR(2) = 76;
    CUR(3) = 255;
    gx_cache_set_tev_kcolor(GX_KCOLOR0, cur);
    GXBegin(GX_TRIANGLES, GX_VTXFMT0, 8);
    F65_DUMMY_QUADS();

    mathutil_mtxA_from_mtx(av_system_mathutil_data->mtxB);
    mathutil_mtxA_rigid_inv_tf_origin(&snap);
    if (snap.x < 0.0f) {
        snap.x -= 6.0f;
    }
    if (snap.y < 0.0f) {
        snap.y -= 6.0f;
    }
    if (snap.z < 0.0f) {
        snap.z -= 6.0f;
    }
    snap.x = 6.0f * (s32)(0.16666667f * snap.x);
    snap.y = 6.0f * (s32)(0.16666667f * snap.y);
    snap.z = 6.0f * (s32)(0.16666667f * snap.z);
    mathutil_mtxA_translate(&snap);
    mathutil_mtxA_to_mtx(mtxA.m);
    mathutil_mtxA_from_mtx(game_scene_work->prev_view_mtx);
    mathutil_mtxA_translate(&snap);
    mathutil_mtxA_to_mtx(mtxB.m);

    for (i = -1; i <= 1; i++) {
        offset.z = 6.0f * i;
        for (j = -1; j <= 1; j++) {
            offset.y = 6.0f * j;
            for (k = -1; k <= 1; k++) {
                offset.x = 6.0f * k;
                mathutil_mtxA_from_mtx(mtxA.m);
                mathutil_mtxA_translate(&offset);
                mathutil_mtxA_to_mtx(mtxC.m);
                mathutil_mtxA_from_mtx(mtxB.m);
                mathutil_mtxA_translate(&offset);
                mathutil_mtxA_to_mtx(mtxD.m);

                node = effect->motes;
                for (n = 36; n > 0; n--, node++) {
                    alpha = node->alpha * scale;
                    if (alpha <= 0.0f) {
                        continue;
                    }
                    size = 2.0f * node->size;
                    grow = CLAMP_LOW_FIRST(3.8f * effect->camera_speed + 1.0f, 1.0f, 20.0f);
                    mathutil_mtxA_from_mtx(mtxC.m);
                    if (test_sphere_in_frustum(&node->pos, size * grow) == 0) {
                        continue;
                    }
                    mathutil_mtxA_tf_point(&node->pos, &pos);
                    if (pos.z >= -0.1) {
                        continue;
                    }
                    dist = mathutil_sqrt(mathutil_sum_of_sq_3(pos.x, pos.y, pos.z));
                    if (dist > 10.0f) {
                        continue;
                    }
                    if (dist > 9.0f) {
                        alpha *= 10.0f - dist;
                    } else if (dist < 1.0f) {
                        alpha *= dist;
                    }
                    mathutil_mtxA_from_mtx(mtxD.m);
                    prev_pos.x = node->pos.x - node->vel.x;
                    prev_pos.y = node->pos.y - node->vel.y;
                    prev_pos.z = node->pos.z - node->vel.z;
                    mathutil_mtxA_tf_point(&prev_pos, &prev_pos);
                    if (prev_pos.z >= -0.1) {
                        continue;
                    }
                    if (prev_pos.z >= -0.1) {
                        continue;
                    }
                    {
                        f32 left = pos.x - size;
                        f32 bottom = pos.y - size;
                        f32 right = pos.x + size;
                        f32 top = pos.y + size;
                        quad[0].z = pos.z;
                        quad[1].z = pos.z;
                        quad[2].z = pos.z;
                        quad[3].z = pos.z;
                        quad[0].x = left;
                        quad[0].y = bottom;
                        quad[1].x = right;
                        quad[1].y = bottom;
                        quad[2].x = right;
                        quad[2].y = top;
                        quad[3].x = left;
                        quad[3].y = top;
                        prev_pos.x = prev_pos.x * (pos.z / prev_pos.z);
                        prev_pos.y = prev_pos.y * (pos.z / prev_pos.z);
                        prev_pos.z = pos.z;
                        snap.x = prev_pos.x - pos.x;
                        snap.y = prev_pos.y - pos.y;
                    }
                    if (0.0f != snap.x || 0.0f != snap.y) {
                        snap.z = 0.0f;
                        len = mathutil_vec_normalize_len(&snap);
                        width = 2.0f * size;
                        pos.x -= size * snap.x;
                        pos.y -= size * snap.y;
                        prev_pos.x += size * snap.x;
                        prev_pos.y += size * snap.y;
                        len += width;
                        angle = mathutil_atan2(snap.y, snap.x);
                        mathutil_mtxA_from_translate(&pos);
                        mathutil_mtxA_rotate_z(angle);
                        mathutil_mtxA_scale_xyz(len / width, 1.0f, 1.0f);
                        mathutil_mtxA_rotate_z(-angle);
                        mathutil_mtxA_translate_neg(&pos);
                        mathutil_mtxA_tf_point(&quad[0], &quad[0]);
                        mathutil_mtxA_tf_point(&quad[1], &quad[1]);
                        mathutil_mtxA_tf_point(&quad[2], &quad[2]);
                        mathutil_mtxA_tf_point(&quad[3], &quad[3]);
                    }
                    newColor.r = 255.0f * alpha;
                    newColor.g = 127.5f * alpha;
                    newColor.b = 25.5f * alpha;
                    if (CUR(0) != newColor.r || CUR(1) != newColor.g || CUR(2) != newColor.b) {
                        newColor.a = 255;
                        cur = newColor;
                        gx_cache_set_tev_kcolor(GX_KCOLOR0, cur);
                        GXBegin(GX_TRIANGLES, GX_VTXFMT0, 8);
                        F65_DUMMY_QUADS();
                    }
                    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
                    GXPosition3f32(quad[0].x, quad[0].y, quad[0].z);
                    GXTexCoord2f32(0.0f, 0.0f);
                    GXPosition3f32(quad[1].x, quad[1].y, quad[1].z);
                    GXTexCoord2f32(1.0f, 0.0f);
                    GXPosition3f32(quad[2].x, quad[2].y, quad[2].z);
                    GXTexCoord2f32(1.0f, 1.0f);
                    GXPosition3f32(quad[3].x, quad[3].y, quad[3].z);
                    GXTexCoord2f32(0.0f, 1.0f);
                }
            }
        }
    }
}

s32 bg_fir_register_model(s32 kind, AvModelEntry *entry) {
    return 1;
}

s32 bg_fir_register_entry(s32 kind, CourseObject *object) {
    return 1;
}
