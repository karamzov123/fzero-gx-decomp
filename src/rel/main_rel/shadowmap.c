/* Shadow of a machine, drawn into a texture. */
#include "dolphin/gx/GXEnum.h"
#include "game/main_rel/car_flags.h"
#include "dol/gx_state_cache.h"
#include "dol/av.h"
#include "dol/mtx.h"
#include "game/mtx34.h"
#include "game/main_rel/shadow_map.h"
#include "dolphin/gx/GXInternal.h"
#include "dol/render.h"
#include "rel/main_rel/ord_tbl_api.h"
#include "game/main_rel/car_types.h"
#include "dolphin/gx/GXStruct.h"
#include "types.h"
#include "rel/main_rel/frustum.h"
#include "dolphin/gx/GXFunc.h"
#include "dol/gxutil.h"
#include "dol/mathutil.h"
#include "msl/string.h"
#include "rel/main_rel/heap.h"
#include "game/flag_bit.h"
#include "ppc_intrinsics.h"
#include "psvec.h"
#include "dolphin/hw_regs.h"
#include "dolphin/gx.h"
#include "dolphin/GXVert.h"
#include "game/vec3.h"
#include "mathutil.h"
#include "rel/main_rel/objput_api.h"
#include "rel/main_rel/camera_api.h"

/* ShadowMap.flags */
#define SHADOW_DRAWN_ONCE 0x1    /* the texture is drawn once, from above */
#define SHADOW_DRAWN_ALWAYS 0x2  /* the texture is drawn every frame, along the slope of the ground; nothing sets this */
#define SHADOW_PLACED 0x4  /* mtx is set */

/* A shadow quad of the draw list (0x44 bytes). */
typedef struct ShadowQuad {
    OrdTblNode node;
    Vec3 p0;
    Vec3 p1;
    Vec3 p2;
    Vec3 p3;
    void *texObj; /* 0x38 */
    GXColor color; /* 0x3C */
    u32 z_func; /* 0x40 */
} ShadowQuad;

#include "game/scene_work.h"
#include "mathutil_data.h"

extern void gxutil_set_projectionv(void *);
extern void car_draw(Car *car, s8 lod, Car *joint_source, s16 is_animated, u8 color, f32 alpha);
void shadowmap_draw_quad(OrdTblNode *node);

static const GXColor shadowmap_amb_color = {0, 0, 0, 0};

void shadowmap_init(ShadowMap *maps, int count) {
    u32 size;
    int i;
    ShadowMap *map;

    map = maps;
    for (i = 0; i < count; i++, map++) {
        size = GXGetTexBufferSize(0x40, 0x40, GX_TF_I4, 0, 0);
        map->flags = 0;
        map->state = 0;
        map->alpha = 0.0f;
        map->texObj = alloc_from_heap(__OSCurrHeap, 0x20, "shadowmap.c", 0x67);
        map->texBuf = alloc_from_heap(__OSCurrHeap, size, "shadowmap.c", 0x68);
        map->model = NULL;
        map->target = NULL;
        GXInitTexObj(map->texObj, map->texBuf, 0x40, 0x40, GX_TF_I4, GX_CLAMP, GX_CLAMP, 0);
        GXInitTexObjLOD(map->texObj, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, 0, 0, GX_ANISO_1);
    }
}

// Frees the texture of each shadow map and clears it.
void shadowmap_free(ShadowMap *maps, u32 count) {
    u32 i;
    ShadowMap *map;

    for (i = 0, map = maps; i < count; i++, map++) {
        alloc_free_to_heap(__OSCurrHeap, map->texObj, "shadowmap.c", 0x87);
        alloc_free_to_heap(__OSCurrHeap, map->texBuf, "shadowmap.c", 0x88);
        memset(map, 0, sizeof(ShadowMap));
    }
}

void shadowmap_set_target(ShadowMap *map, CarBody *target, Car *model) {
    map->target = target;
    map->model = model;
}

static inline void shadow_set_chan(GXColor color) {
    gx_cache_set_num_chans(1);
    gx_cache_set_num_tex_gens(0);
    gx_cache_set_num_tev_stages(1);
    gx_cache_set_num_ind_stages(0);
    gxutil_set_mat_color0(color);
}

/* Renders the shadow texture of a machine as seen from the light. A map that is not flagged for updates is
 * rendered only once. */
void shadowmap_render(ShadowMap *map) {
    CarBody *target;
    Car *model;
    s32 flag;
    f32 scale;
    s32 i;
    Vec3 *vec;
    f32 abs_x, abs_y, abs_z;
    Mtx44 ortho;
    Mtx view;
    f32 viewport[6];
    f32 proj[7];
    Vec3 eye;
    Vec3 axisX;
    Vec3 axisY;
    Vec3 axisZ;
    Vec3 at;
    u32 left;
    u32 top;
    u32 width;
    u32 height;

    target = map->target;
    flag = (map->flags >> 1) & 1;

    if (!(flag != 0 || (flag == 0 && (map->state & SHADOW_DRAWN_ONCE) == 0))) {
        return;
    }
    map->state &= ~(SHADOW_DRAWN_ONCE | SHADOW_DRAWN_ALWAYS);
    if (flag) {
        map->state |= SHADOW_DRAWN_ALWAYS;
    } else {
        map->state |= SHADOW_DRAWN_ONCE;
    }

    GXGetViewportv(viewport);
    GXGetScissor(&left, &top, &width, &height);
    GXGetProjectionv(proj);

    if (flag) {
        abs_x = PPC_FABS(target->ground_normal.x);
        abs_y = PPC_FABS(target->ground_normal.y);
        abs_z = PPC_FABS(target->ground_normal.z);
        if (abs_x <= abs_y && abs_x <= abs_z) {
            axisX = (Vec3){1.0f, 0.0f, 0.0f};
            vec = &axisX;
        } else if (abs_y <= abs_z && abs_y <= abs_x) {
            axisY = (Vec3){0.0f, 1.0f, 0.0f};
            vec = &axisY;
        } else {
            axisZ = (Vec3){0.0f, 0.0f, 1.0f};
            vec = &axisZ;
        }
        scale = -3.0f;
        vec->x = -vec->x;
        vec->y = -vec->y;
        vec->z = -vec->z;
        psvec_scale(&target->ground_normal, scale, &eye);
        at = (Vec3){0.0f, 0.0f, 0.0f};
        mathutil_mtxA_from_view_look_at_up(&eye, vec, &at);
        mathutil_mtxA_to_mtx(view);
    } else {
        mathutil_mtxA_from_rotate_x_s_c(1.0f, 0.0f);
        mathutil_mtxA_translate_neg_xyz(0.0f, 20.0f, 0.0f);
        mathutil_mtxA_to_mtx(view);
    }

    C_MTXOrtho(ortho, 3.0f, -3.0f, -3.0f, 3.0f, 0.0f, 100.0f);
    gx_cache_set_projection(ortho, GX_ORTHOGRAPHIC);
    GXSetViewport(0.0f, 0.0f, 128.0f, 128.0f, 0.0f, 1.0f);
    gx_cache_set_scissor(0, 0, 128, 128);
    gx_cache_set_tex_copy_src(0, 0, 128, 128);
    gx_cache_set_tex_copy_dst(64, 64, GX_TF_I4, 1);
    gx_cache_set_copy_clear((GXColor){0, 0, 0, 0}, 0x00FFFFFF);
    GXCopyTex(map->texBuf, 1);
    render_apply_clear_color();

    if (flag) {
        mathutil_mtxA_set_3x3(target->mtx);
        mathutil_mtxA_mult_left(view);
    } else {
        mathutil_mtxA_from_mtx(view);
    }

    gxutil_load_pos_nrm_mtxA();
    shadow_set_chan((GXColor){0x00, 0xFF, 0x00, 0xFF});
    gxutil_set_amb_color0(shadowmap_amb_color);
    gx_cache_set_chan_ctrl(GX_COLOR0A0, 0, GX_SRC_REG, GX_SRC_REG, GX_LIGHT0, GX_DF_CLAMP, GX_AF_SPOT);
    gx_cache_set_tev_direct(GX_TEVSTAGE0);
    gx_cache_set_tev_order(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    gx_cache_set_tev_op(GX_TEVSTAGE0, GX_PASSCLR);
    gx_cache_set_blend_mode(GX_BM_BLEND, GX_BL_ONE, GX_BL_ZERO, GX_LO_CLEAR);
    gx_cache_set_z_mode(1, GX_LEQUAL, 1);
    av_disp_set_draw_callback(objput_keep_material);

    model = map->model;
    for (i = 0; i < 6; i++) {
        if (i != 5 && (model->lod_mask & (1 << i))) {
            car_draw(model, (s8)i, model, 0, model->cv & 0xFF, 1.0f);
            break;
        }
    }

    av_disp_set_draw_callback(0);
    GXCopyTex(map->texBuf, 1);
    GXInvalidateTexAll();
    GXSetViewport(viewport[0], viewport[1], viewport[2], viewport[3], viewport[4], viewport[5]);
    gx_cache_set_scissor(left, top, width, height);
    gxutil_set_projectionv(proj);
}

static inline void shadowmap_negate_vec(Vec3 *src, Vec3 *dst) {
    dst->x = -src->x;
    dst->y = -src->y;
    dst->z = -src->z;
}
/* locked-cache current matrix (translation column) */
void shadowmap_update(ShadowMap *shadow) {
    CarBody *target;
    f32 (*mtx)[4];
    f32 dist;
    f32 abs_x;
    f32 abs_y;
    f32 abs_z;
    f32 alpha;
    Vec3 *axis;
    Vec3 side;
    Vec3 along;
    Vec3 normal;
    Vec3 down_side;
    Vec3 down_along;
    Vec3 down;
    Vec3 axis_x;
    Vec3 axis_y;
    Vec3 axis_z;
    target = shadow->target;
    shadow->flags &= ~(SHADOW_DRAWN_ONCE | SHADOW_DRAWN_ALWAYS);
    if (target->flags & BODY_START_HOLD) {
        dist = 20.0f;
    } else {
        dist = target->ground_proximity;
    }
    mathutil_mtxA_from_mtx(target->mtx);
    if (dist <= 0.0f || !camera_is_sphere_visible(0, 6.0f)) {
        shadow->flags &= ~SHADOW_PLACED;
        return;
    }
    shadow->flags |= SHADOW_DRAWN_ONCE;
    abs_x = PPC_FABS(target->ground_normal.x);
    abs_y = PPC_FABS(target->ground_normal.y);
    abs_z = PPC_FABS(target->ground_normal.z);
    if (abs_x <= abs_y && abs_x <= abs_z) {
        axis_x = (Vec3){1.0f, 0.0f, 0.0f};
        axis = &axis_x;
    } else if (abs_y <= abs_z && abs_y <= abs_x) {
        axis_y = (Vec3){0.0f, 1.0f, 0.0f};
        axis = &axis_y;
    } else {
        axis_z = (Vec3){0.0f, 0.0f, 1.0f};
        axis = &axis_z;
    }
    if ((shadow->flags >> 1) & 1) {
        along = *axis;
        normal = target->ground_normal;
        mathutil_vec_cross_prod(&along, &normal, &side);
        mathutil_vec_cross_prod(&normal, &side, &along);
        mathutil_vec_cross_prod(&side, &along, &normal);
        mathutil_vec_normalize_len(&side);
        mathutil_vec_normalize_len(&along);
        mathutil_vec_normalize_len(&normal);
        shadow->mtx[0][0] = side.x;
        shadow->mtx[0][1] = along.x;
        shadow->mtx[0][2] = normal.x;
        shadow->mtx[0][3] = target->ground_point.x;
        shadow->mtx[1][0] = side.y;
        shadow->mtx[1][1] = along.y;
        shadow->mtx[1][2] = normal.y;
        shadow->mtx[1][3] = target->ground_point.y;
        shadow->mtx[2][0] = side.z;
        shadow->mtx[2][1] = along.z;
        shadow->mtx[2][2] = normal.z;
        shadow->mtx[2][3] = target->ground_point.z;
    } else {
        shadowmap_negate_vec(&target->ground_normal, &down);
        mathutil_vec_cross_prod(axis, &down, &down_side);
        mathutil_vec_normalize_len(&down_side);
        mathutil_vec_cross_prod(&down, &down_side, &down_along);
        mathutil_vec_normalize_len(&down_along);
        {
            Vec3 trans = {0.0f, 0.0f, 0.0f};
            mtx = av_system_mathutil_data->mtxA;
            mtx[0][0] = down_side.x;
            mtx[0][1] = down_along.x;
            mtx[0][2] = down.x;
            mtx[0][3] = trans.x;
            mtx[1][0] = down_side.y;
            mtx[1][1] = down_along.y;
            mtx[1][2] = down.y;
            mtx[1][3] = trans.y;
            mtx[2][0] = down_side.z;
            mtx[2][1] = down_along.z;
            mtx[2][2] = down.z;
            mtx[2][3] = trans.z;
        }
        mathutil_mtxA_push();
        mathutil_mtxA_rigid_invert();
        mathutil_mtxA_to_mtx(av_system_mathutil_data->scratchMtx);
        mathutil_mtxA_pop();
        mathutil_mtxA_scale_xyz(1.0f, 1.0f, 0.0f);
        mathutil_mtxA_mult_right(av_system_mathutil_data->scratchMtx);
        mathutil_mtxA_mult_right(target->mtx);
        mathutil_mtxA_set_translate(&target->ground_point);
        mathutil_mtxA_to_mtx(shadow->mtx);
    }
    alpha = 0.05f * dist;
    shadow->flags |= SHADOW_PLACED;
    if (alpha < 0.0f) {
        alpha = 0.0f;
    } else if (alpha > 1.0f) {
        alpha = 1.0f;
    }
    shadow->alpha = alpha;
    if (target->flags & BODY_START_HOLD) {
        shadow->alpha = 1.0f;
    }
}

void shadowmap_draw_quad(OrdTblNode *node) {
    ShadowQuad *quad = (ShadowQuad *)node;
    GXColor color;

    gx_cache_load_tex_obj(quad->texObj, GX_TEXMAP0);
    gxutil_draw_noop();
    gxutil_set_vtx_desc_direct(GX_VA_BIT(GX_VA_POS) | GX_VA_BIT(GX_VA_TEX0));
    gx_cache_set_num_chans(0);
    gx_cache_set_num_tex_gens(1);
    gx_cache_set_num_tev_stages(1);
    gx_cache_set_num_ind_stages(0);
    gx_cache_set_tev_direct(GX_TEVSTAGE0);
    gx_cache_set_tex_coord_gen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, 0, GX_PTIDENTITY);
    gx_cache_set_tev_order(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    gx_cache_set_tev_swap_mode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP0);
    color = quad->color;
    GXSetTevColor(GX_TEVREG0, color);
    gx_cache_set_tev_color_in(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_C0);
    gx_cache_set_tev_color_op(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
    gx_cache_set_tev_alpha_in(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_TEXA);
    gx_cache_set_tev_alpha_op(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
    gxutil_set_fog_enable(0);
    gx_cache_set_cull_mode(GX_CULL_BACK);
    GXSetAlphaCompare(GX_GREATER, 0x4F, GX_AOP_AND, GX_LEQUAL, 0xFF);
    gx_cache_set_blend_mode(GX_BM_BLEND, GX_BL_INVDSTALPHA, GX_BL_DSTALPHA, GX_LO_CLEAR);
    gx_cache_set_z_mode(1, quad->z_func, 0);
    mathutil_mtxA_from_identity();
    GXLoadPosMtxImm(av_system_mathutil_data->mtxA, GX_PNMTX0);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);

    GXPosition3f32(quad->p0.x, quad->p0.y, quad->p0.z);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(quad->p1.x, quad->p1.y, quad->p1.z);
    GXTexCoord2f32(1.0f, 0.0f);
    GXPosition3f32(quad->p2.x, quad->p2.y, quad->p2.z);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(quad->p3.x, quad->p3.y, quad->p3.z);
    GXTexCoord2f32(0.0f, 1.0f);

    gx_cache_set_z_mode(1, GX_LEQUAL, 1);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
}

/* The two FLAG_BIT tests: F-Zero AX (disc GFZJ8P Rev C, main.dol, address 800b4a00) tests the same two bits as
 * one-bit fields compared as signed, next to ordinary mask tests. With plain shifts 5 rows differ: the flag word and
 * the literal pool's base change registers. */
void shadowmap_queue_quad(ShadowMap *src, GXColor *color) {
    u32 flags;
    OrdTblNode *list;
    ShadowQuad *quad;
    f32 size;
    f32 n;

    if (!FLAG_BIT(src->flags, 2 /* SHADOW_PLACED */)) {
        return;
    }
    flags = src->flags & src->state;
    if (!(flags & SHADOW_DRAWN_ONCE) && !(flags & SHADOW_DRAWN_ALWAYS)) {
        return;
    }
    quad = ord_tbl_alloc_node(sizeof(ShadowQuad));
    if (quad == NULL) {
        return;
    }
    mathutil_mtxA_from_mtxB();
    game_scene_work->scratchVec.x = src->mtx[0][3];
    game_scene_work->scratchVec.y = src->mtx[1][3];
    game_scene_work->scratchVec.z = src->mtx[2][3];
    if (test_sphere_in_frustum(&game_scene_work->scratchVec, 3.0f) == 0) {
        return;
    }
    mathutil_mtxA_mult_right(src->mtx);
    list = ord_tbl_get_entry_for_z(av_system_mathutil_data->mtxA[2][3]);
    quad->node.drawFunc = shadowmap_draw_quad;
    /* The shadow's position in view space is the translation of matrix A. */
    mathutil_mtxA_get_translate_vec((f32 *)LC_BASE, &game_scene_work->scratchVec);
    game_scene_work->scratchVec.z = -game_scene_work->scratchVec.z;
    if (game_scene_work->scratchVec.z > 6.1) {
        mathutil_mtxA_to_mtx(av_system_mathutil_data->scratchMtx);
        mathutil_mtxA_from_scale_uniform((game_scene_work->scratchVec.z - 3.0f) / game_scene_work->scratchVec.z);
        mathutil_mtxA_mult_right(av_system_mathutil_data->scratchMtx);
        quad->z_func = 3;
    } else {
        quad->z_func = 7;
    }
    size = 3.0f;
    if (FLAG_BIT(src->flags, 1)) {
        n = -size;
        mathutil_mtxA_tf_point_xyz(&quad->p0, n, n, 0.0f);
        mathutil_mtxA_tf_point_xyz(&quad->p1, size, n, 0.0f);
        mathutil_mtxA_tf_point_xyz(&quad->p2, size, size, 0.0f);
        mathutil_mtxA_tf_point_xyz(&quad->p3, n, size, 0.0f);
    } else {
        n = -size;
        mathutil_mtxA_tf_point_xyz(&quad->p0, n, 0.0f, n);
        mathutil_mtxA_tf_point_xyz(&quad->p1, size, 0.0f, n);
        mathutil_mtxA_tf_point_xyz(&quad->p2, size, 0.0f, size);
        mathutil_mtxA_tf_point_xyz(&quad->p3, n, 0.0f, size);
    }
    quad->texObj = src->texObj;
    quad->color = *color;
    quad->color.a *= src->alpha;
    ord_tbl_insert_node(list, &quad->node);
}
