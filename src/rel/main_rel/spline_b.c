/* Built with -fp_contract off (TU-wide build setting, MWCC's default; SMB1's game code from the same engine builds this way).
 * Retail fuses only the sums of squares of the math library's inline-asm kernels. */
#include "dolphin/gx/GXStruct.h"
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

extern void background_init_common(void);
extern void background_update_common(void);
extern void background_draw_common(void);

struct BgFirEffect;
void bg_fir_init_motes(BackgroundWork *arg0_in);
void bg_fir_update_motes(void *motes);
void bg_fir_draw_motes(struct BgFirEffect *obj);


// bg_fir_load: empty in retail (single blr).
void bg_fir_load(void) {
}


void bg_fir_init(void) {
    BackgroundWork *motes = current_background.work;
    background_init_common();
    bg_fir_init_motes(motes);
}


// bg_fir_start: empty in retail (single blr).
void bg_fir_start(void) {
}


// Update the common background, then the motes (one view only).
void bg_fir_update(void) {
    BackgroundWork *state;

    state = current_background.work;
    background_update_common();
    if ((s32)state->ship_count_or_motes_enabled != 0) {
        bg_fir_update_motes(state);
    }
}


// bg_fir_exit: empty in retail (single blr).
void bg_fir_exit(void) {
}


void bg_fir_draw(void) {
    BackgroundWork *obj = current_background.work;

    background_draw_common();
    if ((s32)obj->ship_count_or_motes_enabled != 0) {
        bg_fir_draw_motes((struct BgFirEffect *)obj);
    }
}


// bg_fir_noop: empty in retail (single blr).
void bg_fir_noop(void) {
}


extern u32 game_rand_seed;


typedef struct {
    Vec3f pos;
    Vec3f prev;
    f32 vel_x;
    f32 vel_y;
    f32 vel_z;
    f32 alpha;
    f32 size;
    f32 base_size;
    s32 life;
} BgFirMoteNode;

typedef struct {
    u8 pad[0x24];
    u32 textureObjects;
} NodeTarget;

typedef struct {
    u32 tex_obj;
    u32 texture_objects;
    u32 camera_speed;
    f32 density;
    u32 active;
    BgFirMoteNode nodes[36];
} BgFirMotes;

void bg_fir_init_motes(BackgroundWork *arg0_in) {
    BgFirMotes *motes = (BgFirMotes *)arg0_in;
    s32 i;
    BgFirMoteNode *node;
    NodeTarget *model;

    if ((u32)camera_get_view_count() < 2) {
        motes->active = 1;
    } else {
        motes->active = 0;
        return;
    }

    motes->density = 0.0f;
    node = motes->nodes;
    model = (NodeTarget *)effect_models->entries[EFFECT_MODEL_20].model;
    motes->tex_obj = model->textureObjects;
    motes->texture_objects = model->textureObjects;

    for (i = 0; i < 36; i++, node++) {
        node->pos.x = 6.0f * (rand15() / 32767.0f);
        node->pos.y = 6.0f * (rand15() / 32767.0f);
        node->pos.z = 6.0f * (rand15() / 32767.0f);
        node->prev = node->pos;
        node->vel_x = 0.0f;
        node->vel_y = 0.0f;
        node->vel_z = 0.0f;
        node->alpha = 0.0f;
        node->base_size = 0.019999999552965164f * ((rand15() / 32767.0f) + 1.0f);
        node->size = node->base_size;
        node->life = (15.0f * (rand15() / 32767.0f));
    }
}

#ifndef GAME_MAIN_REL_BURNER_TYPES_H
#define GAME_MAIN_REL_BURNER_TYPES_H

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} MtxOriginVec;

extern void mathutil_mtxA_rigid_inv_tf_origin(MtxOriginVec *);

#endif  // GAME_MAIN_REL_BURNER_TYPES_H

#include "game/vec3.h"

extern u32 game_rand_seed;
#include "mathutil_data.h"
#include "game/scene_work.h"
#define CLAMP(x, lo, hi) ((x) < (lo) ? (lo) : (x) > (hi) ? (hi) : (x))

#define F(o) (*(f32 *)((u8 *)ptr + (o)))
#define I(o) (*(s32 *)((u8 *)ptr + (o)))
#define RND() ((f32)rand15() / 32767.0f)

/* squared length of a vector */
static inline f32 bg_fir_vec_sq_len(const void *v) {
    f32 x = ((const Vec3 *)v)->x;
    f32 y = ((const Vec3 *)v)->y;
    f32 z = ((const Vec3 *)v)->z;

    return mathutil_sum_of_sq_3(x, y, z);
}

/* F-Zero AX (disc GFZJ8P Rev C, sys/main.dol, address 800fb598) has this function too. It showed that the order of the
 * first constants (0.1f, 36.0f, 0.5, 1.5f) is the function's own; the CLAMP below gives that order. */
typedef struct BgFirMoteTrail {
    MtxOriginVec pos; /* 0x00 */
    MtxOriginVec prev; /* 0x0C */
} BgFirMoteTrail;

void bg_fir_update_motes(void *motes) {
    f32 size_flicker;
    f32 rnd, density;
    s32 i;
    void *ptr = motes;
    s32 active_count;
    f32 zero;
    f32 speed;
    MtxOriginVec cur_camera_pos;
    MtxOriginVec prev_camera_pos;

    mathutil_mtxA_from_mtx((Vec3 *)game_scene_work->prev_view_mtx);
    mathutil_mtxA_rigid_inv_tf_origin(&prev_camera_pos);
    mathutil_mtxA_from_mtx((Vec3 *)(av_system_mathutil_data->mtxB));
    mathutil_mtxA_rigid_inv_tf_origin(&cur_camera_pos);
    F(8) = mathutil_sqrt(mathutil_vec_distance_sq((Vec3 *)&cur_camera_pos, (Vec3 *)&prev_camera_pos));
    density = F(12);
    F(12) = density + 0.1f * (1.0f - density);
    active_count = (36.0f * F(12));
    if (F(8) > 0.5) {
        active_count = active_count * (1.0f / CLAMP(F(8) - 2.0f, 1.5f, 2.0f));
    }
    ptr = (u8 *)ptr + 20;
    for (i = 36; i > 0; i--) {
        if (active_count > i && I(48) == 0) {
            zero = 0.0f;
            F(0) = 6.0f * RND();
            F(4) = 6.0f * RND();
            F(8) = 6.0f * RND();
            ((BgFirMoteTrail *)ptr)->prev = ((BgFirMoteTrail *)ptr)->pos;
            F(24) = zero + 0.4f * (RND() - 0.5f);
            F(28) = 0.1f + 0.2f * RND();
            F(32) = zero + 0.4f * (RND() - 0.5f);
            F(36) = zero;
            F(40) = 0.02f * (1.0f + RND());
            F(44) = 0.02f * (1.0f + RND());
            F(40) = F(44);
            I(48) = (30.0f + 180.0f * RND());
        }
        if (I(48) > 0) {
            speed = mathutil_sqrt(bg_fir_vec_sq_len(&F(24)));
            size_flicker = 1.0f / (1.0f + 2.5f * speed);
            F(40) = (1.0f - size_flicker * RND()) * F(44);
            rnd = RND();
            F(24) = F(24) + 0.025f * (speed * (rnd - 0.5f));
            rnd = RND();
            F(28) = F(28) + 0.025f * (speed * (rnd - 0.5f));
            rnd = RND();
            F(32) += 0.025f * (speed * (rnd - 0.5f));
            zero = 0.0f;
            F(28) += 0.0005f;
            F(24) += 0.04f * (zero - F(24));
            F(28) += 0.04f * (0.2f - F(28));
            F(32) += 0.04f * (zero - F(32));
            ((BgFirMoteTrail *)ptr)->prev = ((BgFirMoteTrail *)ptr)->pos;
            rnd = RND();
            F(0) = F(0) + (F(24) + 0.05f * (rnd - 0.5f));
            rnd = RND();
            F(4) = F(4) + (F(28) + 0.05f * (rnd - 0.5f));
            rnd = RND();
            F(8) = F(8) + (F(32) + 0.05f * (rnd - 0.5f));
            while (F(0) < 0.0f) F(0) += 6.0f;
            while (F(0) > 6.0f) F(0) -= 6.0f;
            while (F(4) < 0.0f) F(4) += 6.0f;
            while (F(4) > 6.0f) F(4) -= 6.0f;
            while (F(8) < 0.0f) F(8) += 6.0f;
            while (F(8) > 6.0f) F(8) -= 6.0f;
            I(48)--;
            if (I(48) < 15.0f) {
                F(36) = F(36) * ((f32)I(48) / (I(48) + 1));
            } else {
                F(36) = F(36) + 0.2f * (1.0f - F(36));
            }
            if (I(48) <= 0) {
                F(36) = 0.0f;
                I(48) = 0;
            }
        }
        ptr = (u8 *)ptr + 52;
    }
}


#ifndef GAME_MAIN_REL_BURNER_TYPES_H
#define GAME_MAIN_REL_BURNER_TYPES_H

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} MtxOriginVec;

extern void mathutil_mtxA_rigid_inv_tf_origin(MtxOriginVec *);

#endif  // GAME_MAIN_REL_BURNER_TYPES_H
#ifndef GAME_MAIN_REL_CAMERA_TYPES_H
#define GAME_MAIN_REL_CAMERA_TYPES_H





#endif  // GAME_MAIN_REL_CAMERA_TYPES_H

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} TfVec3;

typedef struct F65Vec { f32 x, y, z; } F65Vec;

typedef struct BgFirMote {
    F65Vec pos;     /* 0x00 */
    F65Vec prev;   /* 0x0C */
    F65Vec vel;    /* 0x18 */
    f32 alpha;      /* 0x24 */
    f32 size;       /* 0x28 */
    f32 base_size;
    s32 life;
} BgFirMote; /* 0x34 */

struct BgFirEffect {
    void *tex_obj;
    u8 pad_4[4];
    f32 camera_speed;
    u8 pad_C[8];
    BgFirMote nodes[36]; /* 0x14 */
};

typedef struct F65Mtx { f32 m[3][4]; } F65Mtx;

extern void gx_cache_set_tev_kcolor(s32 index, GXColor color);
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
    return CLAMP(1.0f - (speed - 1.0f) * rate, low, 1.0f);
}

void bg_fir_draw_motes(struct BgFirEffect *obj) {
#define motes effect
    F65Vec quad[4];
    F65Mtx mtxA;
    F65Mtx mtxB;
    F65Mtx mtxC;
    F65Mtx mtxD;
    F65Vec pos;
    F65Vec prev_pos;
    f32 snap[3];
    f32 offset[3];
    GXColor cur;
    GXColor newColor;
    s32 n;
    BgFirMote *node;
    s32 k;
    f32 scale;
    f32 alpha;
    f32 size;
    f32 grow;
    f32 dist;
    f32 width;
    f32 len;
    struct BgFirEffect *effect;
    s32 i;
    s32 j;
    s16 angle;

    effect = obj;
    scale = bg_fir_calc_speed_fade(motes->camera_speed, 0.049999997f, 0.8f);

    gx_cache_load_tex_obj(motes->tex_obj, 0);
    gx_cache_set_blend_mode(1, 1, 1, 0);
    gx_cache_set_z_mode(1, 3, 0);
    gxutil_set_fog_enable(0);
    gx_cache_set_cull_mode(0);
    gx_cache_set_tev_direct(0);
    gx_cache_set_tex_coord_gen2(0, 1, 4, 60, 0, 125);
    gx_cache_set_tev_order(0, 0, 0, 255);
    gx_cache_set_tev_kcolor_sel(0, 12);
    gx_cache_set_tev_kalpha_sel(0, 28);
    gx_cache_set_tev_color_in(0, 15, 8, 14, 15);
    gx_cache_set_tev_color_op(0, 0, 0, 0, 1, 0);
    gx_cache_set_tev_alpha_in(0, 7, 4, 6, 7);
    gx_cache_set_tev_alpha_op(0, 0, 0, 0, 1, 0);
    gx_cache_set_num_tev_stages(1);
    gx_cache_set_num_tex_gens(1);
    gx_cache_set_num_ind_stages(0);
    gx_cache_set_num_chans(0);
    gxutil_draw_noop();
    gxutil_set_vtx_desc_direct(0x2200);
    mathutil_mtxA_from_identity();
    GXLoadPosMtxImm(av_system_mathutil_data->mtxA, 0);

    CUR(0) = 216;
    CUR(1) = 122;
    CUR(2) = 76;
    CUR(3) = 255;
    gx_cache_set_tev_kcolor(0, cur);
    GXBegin(0x90, 0, 8);
    F65_DUMMY_QUADS();

    mathutil_mtxA_from_mtx((Vec3 *)(av_system_mathutil_data->mtxB));
    mathutil_mtxA_rigid_inv_tf_origin((MtxOriginVec *)snap);
    if (snap[0] < 0.0f) {
        snap[0] -= 6.0f;
    }
    if (snap[1] < 0.0f) {
        snap[1] -= 6.0f;
    }
    if (snap[2] < 0.0f) {
        snap[2] -= 6.0f;
    }
    snap[0] = 6.0f * (s32)(0.16666667f * snap[0]);
    snap[1] = 6.0f * (s32)(0.16666667f * snap[1]);
    snap[2] = 6.0f * (s32)(0.16666667f * snap[2]);
    mathutil_mtxA_translate(snap);
    mathutil_mtxA_to_mtx(&mtxA);
    mathutil_mtxA_from_mtx((Vec3 *)game_scene_work->prev_view_mtx);
    mathutil_mtxA_translate(snap);
    mathutil_mtxA_to_mtx(&mtxB);

    for (i = -1; i <= 1; i++) {
        offset[2] = 6.0f * i;
        for (j = -1; j <= 1; j++) {
            offset[1] = 6.0f * j;
            for (k = -1; k <= 1; k++) {
                offset[0] = 6.0f * k;
                mathutil_mtxA_from_mtx((Vec3 *)&mtxA);
                mathutil_mtxA_translate(offset);
                mathutil_mtxA_to_mtx(&mtxC);
                mathutil_mtxA_from_mtx((Vec3 *)&mtxB);
                mathutil_mtxA_translate(offset);
                mathutil_mtxA_to_mtx(&mtxD);

                node = motes->nodes;
                n = 36;
                do {
                    alpha = node->alpha * scale;
                    /* goto: shared loop-step exit for every rejected node */
                    if (alpha <= 0.0f) {
                        goto next; /* Keep the verified branch to next. */
                    }
                    size = 2.0f * node->size;
                    grow = CLAMP(3.8f * motes->camera_speed + 1.0f, 1.0f, 20.0f);
                    mathutil_mtxA_from_mtx((Vec3 *)&mtxC);
                    if (test_sphere_in_frustum(node, size * grow) == 0) {
                        goto next; /* goto: loop step */
                    }
                    mathutil_mtxA_tf_point((TfVec3 *)node, (TfVec3 *)&pos);
                    if (pos.z >= -0.1) {
                        goto next; /* goto: loop step */
                    }
                    dist = mathutil_sqrt(mathutil_sum_of_sq_3(pos.x, pos.y, pos.z));
                    if (dist > 10.0f) {
                        goto next; /* goto: loop step */
                    }
                    if (dist > 9.0f) {
                        alpha *= 10.0f - dist;
                    } else if (dist < 1.0f) {
                        alpha *= dist;
                    }
                    mathutil_mtxA_from_mtx((Vec3 *)&mtxD);
                    prev_pos.x = node->pos.x - node->vel.x;
                    prev_pos.y = node->pos.y - node->vel.y;
                    prev_pos.z = node->pos.z - node->vel.z;
                    mathutil_mtxA_tf_point((TfVec3 *)&prev_pos, (TfVec3 *)&prev_pos);
                    if (prev_pos.z >= -0.1) {
                        goto next; /* goto: loop step */
                    }
                    if (prev_pos.z >= -0.1) {
                        goto next; /* goto: loop step */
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
                        snap[0] = prev_pos.x - pos.x;
                        snap[1] = prev_pos.y - pos.y;
                    }
                    if (0.0f != snap[0] || 0.0f != snap[1]) {
                        snap[2] = 0.0f;
                        len = mathutil_vec_normalize_len(snap);
                        width = 2.0f * size;
                        pos.x -= size * snap[0];
                        pos.y -= size * snap[1];
                        prev_pos.x += size * snap[0];
                        prev_pos.y += size * snap[1];
                        len += width;
                        angle = mathutil_atan2(snap[1], snap[0]);
                        mathutil_mtxA_from_translate(&pos);
                        mathutil_mtxA_rotate_z(angle);
                        mathutil_mtxA_scale_xyz(len / width, 1.0f, 1.0f);
                        mathutil_mtxA_rotate_z((s16)-angle);
                        mathutil_mtxA_translate_neg(&pos);
                        mathutil_mtxA_tf_point((TfVec3 *)&quad[0], (TfVec3 *)&quad[0]);
                        mathutil_mtxA_tf_point((TfVec3 *)&quad[1], (TfVec3 *)&quad[1]);
                        mathutil_mtxA_tf_point((TfVec3 *)&quad[2], (TfVec3 *)&quad[2]);
                        mathutil_mtxA_tf_point((TfVec3 *)&quad[3], (TfVec3 *)&quad[3]);
                    }
                    newColor.r = 255.0f * alpha;
                    newColor.g = 127.5f * alpha;
                    newColor.b = 25.5f * alpha;
                    if (CUR(0) != newColor.r || CUR(1) != newColor.g || CUR(2) != newColor.b) {
                        newColor.a = 255;
                        cur = newColor;
                        gx_cache_set_tev_kcolor(0, cur);
                        GXBegin(0x90, 0, 8);
                        F65_DUMMY_QUADS();
                    }
                    GXBegin(0x80, 0, 4);
                    GXPosition3f32(quad[0].x, quad[0].y, quad[0].z);
                    GXTexCoord2f32(0.0f, 0.0f);
                    GXPosition3f32(quad[1].x, quad[1].y, quad[1].z);
                    GXTexCoord2f32(1.0f, 0.0f);
                    GXPosition3f32(quad[2].x, quad[2].y, quad[2].z);
                    GXTexCoord2f32(1.0f, 1.0f);
                    GXPosition3f32(quad[3].x, quad[3].y, quad[3].z);
                    GXTexCoord2f32(0.0f, 1.0f);
                next:
                    node++;
                } while (--n > 0);
            }
        }
    }
}


// bg_fir_register_model: returns a constant.
s32 bg_fir_register_model(u32 kind, void *model) {
    return 1;
}


// bg_fir_register_entry: returns a constant.
s32 bg_fir_register_entry(s32 kind, CourseObject *object) {
    return 1;
}
