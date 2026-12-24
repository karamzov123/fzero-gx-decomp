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
#include "mathutil_mtxA_set_translate.h"
#include "mathutil_vec_cross_prod.h"
#include "mathutil_mtxA_get_translate_vec.h"

typedef Vec3 ShadowVec;


/* The object that casts the shadow. */
typedef struct {
    u32 flags;
    u8 pad_4[0x148];
    f32 mtx[3][4]; /* 0x14C */
    u8 pad_17C[0x40];
    ShadowVec ground_normal; /* 0x1BC */
    f32 ground_proximity; /* 0x1C8 */
    u8 pad_1CC[0x8];
    ShadowVec ground_point; /* 0x1D4 */
} ShadowTarget;

typedef struct {
    u8 pad_0[0x38C];
    u8 lod_mask; /* 0x38C */
    u8 pad_38D[0x2B];
    s16 cv; /* 0x3B8 */
} ShadowModel;

/* A shadow map (0x4C bytes). */
typedef struct {
    u32 flags;
    u32 state;
    f32 alpha;
    f32 mtx[3][4]; /* 0x0C */
    void *texObj; /* 0x3C */
    void *texBuf; /* 0x40 */
    ShadowModel *model; /* 0x44 */
    ShadowTarget *target; /* 0x48 */
} ShadowMap;

/* A shadow quad of the draw list (0x44 bytes). */
typedef struct ShadowQuad {
    void *next;
    void (*draw)(struct ShadowQuad *);
    ShadowVec p0;
    ShadowVec p1;
    ShadowVec p2;
    ShadowVec p3;
    void *texObj; /* 0x38 */
    GXColor color; /* 0x3C */
    u32 z_func; /* 0x40 */
} ShadowQuad;

#include "game/scene_work.h"
#include "mathutil_data.h"

extern u32 GXGetTexBufferSize(u16, u16, u32, u8, u8);
extern void GXInitTexObj(void *obj, void* image_ptr, u16 width, u16 height, u32 format, u32 wrap_s, u32 wrap_t, u8 mipmap);
extern void GXInitTexObjLOD(void *obj, u32 min_filt, u32 mag_filt, f32 min_lod, f32 max_lod, f32 lod_bias, u8 bias_clamp, u8 do_edge_lod, u32 max_aniso);
extern void GXSetAlphaCompare(u32 comp0, u8 ref0, u32 op, u32 comp1, u8 ref1);
extern void C_MTXOrtho(void *, f32, f32, f32, f32, f32, f32);
extern void render_apply_clear_color(void);
extern void GXCopyTex(void* dest, u8 clear);
extern void GXSetTevColor(s32 id, GXColor color);
extern void mathutil_mtxA_from_scale_uniform(f32);
extern void mathutil_mtxA_from_rotate_x_s_c(f32, f32);
extern void mathutil_mtxA_rigid_invert(void);
extern void mathutil_mtxA_mult_left(void *);
extern void mathutil_mtxA_translate_neg_xyz(f32, f32, f32);
extern void mathutil_mtxA_tf_point_xyz(void *, f32, f32, f32);
extern void mathutil_mtxA_from_view_look_at_up(void *, void *, void *);
extern void gxutil_set_projectionv(void *);
extern void gxutil_set_mat_color0(GXColor color);
extern void gxutil_set_amb_color0(GXColor color);
extern void gx_cache_set_projection(void *, s32);
extern void gx_cache_set_tex_copy_src(u16, u16, u16, u16);
extern void gx_cache_set_tex_copy_dst(u16, u16, u32, u32);
extern void gx_cache_set_copy_clear(GXColor color, u32 z);
extern void av_disp_set_draw_callback(void *);
extern void ord_tbl_insert_node(void *, void *);
extern void *ord_tbl_alloc_node(u32 size);
extern void *ord_tbl_get_entry_for_z(f32);
extern int objput_keep_material(void);
extern s32 camera_is_sphere_visible(void *sphere_pos, f32 radius);
extern void car_draw(void *, s8, void *, s16, u8, f32);
void shadowmap_draw_quad(ShadowQuad *quad);

static const GXColor shadowmap_amb_color = {0, 0, 0, 0};

void shadowmap_init(ShadowMap *maps, int count) {
    u32 size;
    int i;
    ShadowMap *map;

    map = maps;
    i = 0;
    while (i < count) {
        size = GXGetTexBufferSize(0x40, 0x40, 0, 0, 0);
        map->flags = 0;
        map->state = 0;
        map->alpha = 0.0f;
        map->texObj = alloc_from_heap(__OSCurrHeap, 0x20, "shadowmap.c", 0x67);
        map->texBuf = alloc_from_heap(__OSCurrHeap, size, "shadowmap.c", 0x68);
        map->model = NULL;
        map->target = NULL;
        GXInitTexObj(map->texObj, map->texBuf, 0x40, 0x40, 0, 0, 0, 0);
        GXInitTexObjLOD(map->texObj, 1, 1, 0.0f, 0.0f, 0.0f, 0, 0, 0);
        i++;
        map++;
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

void shadowmap_set_target(ShadowMap *map, ShadowTarget *target, ShadowModel *model) {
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

void shadowmap_render(ShadowMap *map) {
    ShadowTarget *target;
    ShadowModel *model;
    s32 flag;
    f32 scale;
    s32 i;
    ShadowVec *vec;
    f32 ax, ay, az;
    f32 ortho[16];
    f32 view[12];
    f32 viewport[6];
    f32 proj[7];
    ShadowVec eye;
    ShadowVec axisX;
    ShadowVec axisY;
    ShadowVec axisZ;
    ShadowVec at;
    u32 left;
    u32 top;
    u32 width;
    u32 height;

    target = map->target;
    flag = (map->flags >> 1) & 1;

    if (!(flag != 0 || (flag == 0 && (map->state & 1) == 0))) {
        return;
    }
    map->state &= ~3;
    if (flag) {
        map->state |= 2;
    } else {
        map->state |= 1;
    }

    GXGetViewportv(viewport);
    GXGetScissor(&left, &top, &width, &height);
    GXGetProjectionv(proj);

    if (flag) {
        ax = PPC_FABS(target->ground_normal.x);
        ay = PPC_FABS(target->ground_normal.y);
        az = PPC_FABS(target->ground_normal.z);
        if (ax <= ay && ax <= az) {
            axisX = (ShadowVec){1.0f, 0.0f, 0.0f};
            vec = &axisX;
        } else if (ay <= az && ay <= ax) {
            axisY = (ShadowVec){0.0f, 1.0f, 0.0f};
            vec = &axisY;
        } else {
            axisZ = (ShadowVec){0.0f, 0.0f, 1.0f};
            vec = &axisZ;
        }
        scale = -3.0f;
        vec->x = -vec->x;
        vec->y = -vec->y;
        vec->z = -vec->z;
        psvec_scale(&target->ground_normal, scale, &eye);
        at = (ShadowVec){0.0f, 0.0f, 0.0f};
        mathutil_mtxA_from_view_look_at_up(&eye, vec, &at);
        mathutil_mtxA_to_mtx(view);
    } else {
        mathutil_mtxA_from_rotate_x_s_c(1.0f, 0.0f);
        mathutil_mtxA_translate_neg_xyz(0.0f, 20.0f, 0.0f);
        mathutil_mtxA_to_mtx(view);
    }

    C_MTXOrtho(ortho, 3.0f, -3.0f, -3.0f, 3.0f, 0.0f, 100.0f);
    gx_cache_set_projection(ortho, 1);
    GXSetViewport(0.0f, 0.0f, 128.0f, 128.0f, 0.0f, 1.0f);
    gx_cache_set_scissor(0, 0, 128, 128);
    gx_cache_set_tex_copy_src(0, 0, 128, 128);
    gx_cache_set_tex_copy_dst(64, 64, 0, 1);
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
    gx_cache_set_chan_ctrl(4, 0, 0, 0, 1, 2, 1);
    gx_cache_set_tev_direct(0);
    gx_cache_set_tev_order(0, 255, 255, 4);
    gx_cache_set_tev_op(0, 4);
    gx_cache_set_blend_mode(1, 1, 0, 0);
    gx_cache_set_z_mode(1, 3, 1);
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

static inline void shadowmap_negate_vec(ShadowVec *src, ShadowVec *dst) {
    dst->x = -src->x;
    dst->y = -src->y;
    dst->z = -src->z;
}
/* locked-cache current matrix (translation column) */
void shadowmap_update(ShadowMap *entry) {
    ShadowTarget *target;
    f32 (*m)[4];
    f32 dist;
    f32 ax;
    f32 ay;
    f32 az;
    f32 alpha;
    ShadowVec *axis;
    ShadowVec c;
    ShadowVec a;
    ShadowVec b;
    ShadowVec e;
    ShadowVec f;
    ShadowVec d;
    ShadowVec axis_x;
    ShadowVec axis_y;
    ShadowVec axis_z;
    target = entry->target;
    entry->flags &= ~3;
    if (target->flags & 0x8000) {
        dist = 20.0f;
    } else {
        dist = target->ground_proximity;
    }
    mathutil_mtxA_from_mtx(target->mtx);
    if (dist <= 0.0f || !camera_is_sphere_visible(0, 6.0f)) {
        entry->flags &= ~4;
        return;
    }
    entry->flags |= 1;
    ax = PPC_FABS(target->ground_normal.x);
    ay = PPC_FABS(target->ground_normal.y);
    az = PPC_FABS(target->ground_normal.z);
    if (ax <= ay && ax <= az) {
        axis_x = (ShadowVec){1.0f, 0.0f, 0.0f};
        axis = &axis_x;
    } else if (ay <= az && ay <= ax) {
        axis_y = (ShadowVec){0.0f, 1.0f, 0.0f};
        axis = &axis_y;
    } else {
        axis_z = (ShadowVec){0.0f, 0.0f, 1.0f};
        axis = &axis_z;
    }
    if ((entry->flags >> 1) & 1) {
        a = *axis;
        b = target->ground_normal;
        mathutil_vec_cross_prod(&a, &b, &c);
        mathutil_vec_cross_prod(&b, &c, &a);
        mathutil_vec_cross_prod(&c, &a, &b);
        mathutil_vec_normalize_len(&c);
        mathutil_vec_normalize_len(&a);
        mathutil_vec_normalize_len(&b);
        entry->mtx[0][0] = c.x;
        entry->mtx[0][1] = a.x;
        entry->mtx[0][2] = b.x;
        entry->mtx[0][3] = target->ground_point.x;
        entry->mtx[1][0] = c.y;
        entry->mtx[1][1] = a.y;
        entry->mtx[1][2] = b.y;
        entry->mtx[1][3] = target->ground_point.y;
        entry->mtx[2][0] = c.z;
        entry->mtx[2][1] = a.z;
        entry->mtx[2][2] = b.z;
        entry->mtx[2][3] = target->ground_point.z;
    } else {
        shadowmap_negate_vec(&target->ground_normal, &d);
        mathutil_vec_cross_prod(axis, &d, &e);
        mathutil_vec_normalize_len(&e);
        mathutil_vec_cross_prod(&d, &e, &f);
        mathutil_vec_normalize_len(&f);
        {
            ShadowVec trans = {0.0f, 0.0f, 0.0f};
            m = av_system_mathutil_data->mtxA;
            m[0][0] = e.x;
            m[0][1] = f.x;
            m[0][2] = d.x;
            m[0][3] = trans.x;
            m[1][0] = e.y;
            m[1][1] = f.y;
            m[1][2] = d.y;
            m[1][3] = trans.y;
            m[2][0] = e.z;
            m[2][1] = f.z;
            m[2][2] = d.z;
            m[2][3] = trans.z;
        }
        mathutil_mtxA_push();
        mathutil_mtxA_rigid_invert();
        mathutil_mtxA_to_mtx(av_system_mathutil_data->scratchMtx);
        mathutil_mtxA_pop();
        mathutil_mtxA_scale_xyz(1.0f, 1.0f, 0.0f);
        mathutil_mtxA_mult_right(av_system_mathutil_data->scratchMtx);
        mathutil_mtxA_mult_right(target->mtx);
        mathutil_mtxA_set_translate(&target->ground_point);
        mathutil_mtxA_to_mtx(entry->mtx);
    }
    alpha = 0.05f * dist;
    entry->flags |= 4;
    if (alpha < 0.0f) {
        alpha = 0.0f;
    } else if (alpha > 1.0f) {
        alpha = 1.0f;
    }
    entry->alpha = alpha;
    if (target->flags & 0x8000) {
        entry->alpha = 1.0f;
    }
}

void shadowmap_draw_quad(ShadowQuad *quad) {
    GXColor color;

    gx_cache_load_tex_obj(quad->texObj, 0);
    gxutil_draw_noop();
    gxutil_set_vtx_desc_direct(0x2200);
    gx_cache_set_num_chans(0);
    gx_cache_set_num_tex_gens(1);
    gx_cache_set_num_tev_stages(1);
    gx_cache_set_num_ind_stages(0);
    gx_cache_set_tev_direct(0);
    gx_cache_set_tex_coord_gen2(0, 1, 4, 0x3C, 0, 0x7D);
    gx_cache_set_tev_order(0, 0, 0, 0xFF);
    gx_cache_set_tev_swap_mode(0, 0, 0);
    color = quad->color;
    GXSetTevColor(1, color);
    gx_cache_set_tev_color_in(0, 0xF, 0xF, 0xF, 2);
    gx_cache_set_tev_color_op(0, 0, 0, 0, 1, 0);
    gx_cache_set_tev_alpha_in(0, 7, 7, 7, 4);
    gx_cache_set_tev_alpha_op(0, 0, 0, 0, 1, 0);
    gxutil_set_fog_enable(0);
    gx_cache_set_cull_mode(2);
    GXSetAlphaCompare(4, 0x4F, 0, 3, 0xFF);
    gx_cache_set_blend_mode(1, 7, 6, 0);
    gx_cache_set_z_mode(1, quad->z_func, 0);
    mathutil_mtxA_from_identity();
    GXLoadPosMtxImm(av_system_mathutil_data->mtxA, 0);
    GXBegin(0x80, 0, 4);

    GXPosition3f32(quad->p0.x, quad->p0.y, quad->p0.z);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(quad->p1.x, quad->p1.y, quad->p1.z);
    GXTexCoord2f32(1.0f, 0.0f);
    GXPosition3f32(quad->p2.x, quad->p2.y, quad->p2.z);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(quad->p3.x, quad->p3.y, quad->p3.z);
    GXTexCoord2f32(0.0f, 1.0f);

    gx_cache_set_z_mode(1, 3, 1);
    GXSetAlphaCompare(7, 0, 0, 7, 0);
}

/* The two FLAG_BIT tests: F-Zero AX (disc GFZJ8P Rev C, main.dol, address 800b4a00) tests the same two bits as
 * one-bit fields compared as signed, next to ordinary mask tests. With plain shifts 5 rows differ: the flag word and
 * the literal pool's base change registers. */
void shadowmap_queue_quad(ShadowMap *src, GXColor *color) {
    u32 flags;
    void *list;
    ShadowQuad *quad;
    f32 size;
    f32 n;

    if (!FLAG_BIT(src->flags, 2)) {
        return;
    }
    flags = src->flags & src->state;
    if (!(flags & 1) && !(flags & 2)) {
        return;
    }
    quad = (ShadowQuad *)ord_tbl_alloc_node(sizeof(ShadowQuad));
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
    quad->draw = shadowmap_draw_quad;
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
    quad->color.a = quad->color.a * src->alpha;
    ord_tbl_insert_node(list, quad);
}
