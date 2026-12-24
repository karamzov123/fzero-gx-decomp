#include "dolphin/gx/GXStruct.h"
#include "types.h"
#include "dolphin/gx/GXFunc.h"
#include "game/machine_record.h"
#include "game/main_rel/parts.h"
#include "dol/gxutil.h"
#include "dolphin/os/OSCache.h"
#include "dol/mathutil.h"
#include "dol/mem_util.h"
#include "rel/main_rel/part_display.h"
#include "ppc_intrinsics.h"
#include "mathutil_lc.h"
#include "mathutil_mtxA_translate_col.h"


typedef struct {
    f32 m[12];
} EmbProjectionMtx;

/* One view of the emblem projection (0x4100 bytes). */
typedef struct {
    u8 texobj[0x20];     /* 0x0 */
    u8 texobj2[0x20];    /* 0x20 */
    EmbProjectionMtx proj_tex_mtx;       /* 0x40 */
    EmbProjectionMtx depth_mtx;       /* 0x70 */
    EmbProjectionMtx view_mtx;       /* 0xA0 */
    u8 unused_before_depth_map[0x10];
    u8 depth_map[0x4000];   /* 0xE0 */
    f32 car_alpha;
    f32 size_x;
    f32 size_y;
    void *obj;           /* 0x40EC */
    MachineEmblem *emblem;         /* 0x40F0 */
    void *part;           /* 0x40F4 */
    u8 pad_40F8[8];
} EmbProjectionView;

typedef struct EmbProjection {
    void *car;           /* 0x0 */
    u8 count;            /* 0x4 */
    u8 pad_5[7];
    u32 flags;           /* 0xC */
    u8 pad_10[0x10];
    EmbProjectionView views[4];    /* 0x20 */
    s32 (*should_skip)(void *);
    s32 (*can_draw)(void *);
    void (*render)(struct EmbProjection *, EmbProjectionView *);    /* 0x10428 */
    void (*draw)(struct EmbProjection *, EmbProjectionView *);      /* 0x1042C */
    u8 pad_10430[0x10];
} EmbProjection;            /* 0x10440 bytes */

/* One entry of the selection table that emb_projection_set_customize_selection installs (8 bytes). */
typedef struct {
    u8 index;
    u8 pad_1[7];
} EmbProjectionPart;

/* State of the emblem projection: retail places these `= 0` objects first in .bss. */
u32 emb_projection_unused_u32 = 0;
u8 emb_projection_customize_show_all = 0;
u8 emb_projection_customize_category = 0;
u8 emb_projection_draw_disabled = 0;
EmbProjectionPart *emb_projection_customize_parts = 0;
MachineParts *emb_projection_customize_table = 0;
u32 emb_projection_cleared_u32 = 0;
f32 emb_projection_near;
f32 emb_projection_far;
u8 emb_projection_depth_ramp[0x100] __attribute__((aligned(32)));
u8 emb_projection_facing_mask[0x20] __attribute__((aligned(32)));
u32 emb_projection_depth_map_size;
u8 emb_projection_facing_mask_tex[0x20];
u8 emb_projection_depth_ramp_tex[0x20];

EmbProjectionView *emb_projection_current_view[2] = {0};
u8 emb_projection_view_counts[4] = {0};

extern u32 GXGetTexBufferSize(u16, u16, u32, u8, u8);
extern void GXInitTexObj(void *, void *, u16, u16, u32, u32, u32, u8);
extern void GXInitTexObjLOD(void *obj, u32 min_filt, u32 mag_filt, f32 min_lod, f32 max_lod, f32 lod_bias, u8 bias_clamp, u8 do_edge_lod, u32 max_aniso);
extern void PSMTXScale(void *, f32, f32, f32);
extern void C_MTXFrustum(void *, f32, f32, f32, f32, f32, f32);
extern void render_apply_clear_color(void);
extern void C_MTXLightFrustum(f32 (*out)[4], f32 t, f32 b, f32 l, f32 r, f32 n, f32 scaleS, f32 scaleT, f32 transS, f32 transT);
extern void GXCopyTex(void *, u8);
extern void GXSetTevColor(s32 id, GXColor color);
extern void mathutil_mtxA_from_view_look_at_up(Vec3 *, Vec3 *, Vec3 *);
extern void gxutil_set_projectionv(void *);
extern void gx_cache_set_tev_kcolor(s32 index, GXColor color);
extern void gx_cache_set_projection(void *, s32);
extern void gx_cache_set_tex_copy_src();
extern void gx_cache_set_tex_copy_dst(u16 width, u16 height, s32 format, u8 mipmap);
extern void gx_cache_set_copy_clear(GXColor color, u32 z);
extern void mathutil_mtxA_invert(void);
extern void mathutil_mtx_mult(void *, void *, void *);
extern void mathutil_mtxA_rotate_x(s32);
extern void mathutil_mtxA_rotate_y(s32);
#include "mathutil_data.h"
extern s16 camera_get_3p_live_car(void);
extern s32 camera_get_mode(void);
extern u32 camera_get_current_view_kind(void);
extern u32 game_get_player_count(void);
extern void objput_draw_model(void *value);
extern uintptr_t objput_set_draw_callback(uintptr_t callback);
extern void objput_set_dst_alpha(int enable, u8 alpha);
extern void avline_set_blend(u32 type, u32 src, u32 dst, u32 op);
#ifdef __MWERKS__
extern void car_draw_body_emblem(void *, f32);
#else
extern void car_draw_body_emblem(void *);
#define car_draw_body_emblem(obj, alpha) (car_draw_body_emblem)(obj)
#endif
extern void car_draw_emblem_part_animated(void *car, u32 part, f32 alpha);
extern void car_draw_emblem_part_placed(void *car, u32 part, f32 alpha);
extern void car_draw_emblem_part(void *car, u32 part, f32 alpha);
extern f32 car_get_alpha(void *);
extern void car_draw_main_model(void *car, s8, f32);

void emb_projection_clear_work(void *projectors, int count);
void emb_projection_init_textures(void);
void emb_projection_init_depth_ramp(void);
void emb_projection_draw_depth_map(EmbProjection *projector, EmbProjectionView *view);
void emb_projection_setup_tev(void);
int emb_projection_draw_callback(void);
void emb_projection_draw_preview_quad(MachineEmblem *emblem, f32 draw_scale);

void emb_projection_init(void *projectors, int count) {
    u32 size;

    emb_projection_near = 2.0f;
    emb_projection_far = 8.0f;
    size = GXGetTexBufferSize(0x10, 0x10, 1, 0, 0);
    mem_util_set(emb_projection_depth_ramp, 0, size);
    mem_util_set(emb_projection_facing_mask, 0, 0x20);
    emb_projection_depth_map_size = GXGetTexBufferSize(0x80, 0x80, 1, 0, 0);
    emb_projection_clear_work(projectors, count);
    emb_projection_cleared_u32 = 0;
    emb_projection_init_textures();
}

void emb_projection_clear_work(void *projectors, int count) {
    if (projectors != 0) {
        mem_util_set(projectors, 0, (count & 0xff) * 0x10440);
    }
}

static inline void emb_projection_set_white(GXColor *c) {
    GXColor white = {0xFF, 0xFF, 0xFF, 0xFF};

    *c = white;
}

void emb_projection_init_textures(void) {
    emb_projection_init_depth_ramp();

    emb_projection_facing_mask[0] = 0xff;
    emb_projection_facing_mask[1] = 0xff;
    emb_projection_facing_mask[2] = 0;
    emb_projection_facing_mask[3] = 0;
    emb_projection_facing_mask[4] = 0;
    emb_projection_facing_mask[5] = 0;
    emb_projection_facing_mask[6] = 0;
    emb_projection_facing_mask[7] = 0;

    mem_util_copy(emb_projection_facing_mask + 8, emb_projection_facing_mask, 8);
    mem_util_copy(emb_projection_facing_mask + 0x10, emb_projection_facing_mask, 8);
    mem_util_copy(emb_projection_facing_mask + 0x18, emb_projection_facing_mask, 8);
    DCFlushRange(emb_projection_facing_mask, 0x20);

    GXInitTexObj(emb_projection_facing_mask_tex, emb_projection_facing_mask, 8, 4, 1, 0, 0, 0);
    GXInitTexObjLOD(emb_projection_facing_mask_tex, 1, 1, 0.0f, 0.0f, 0.0f, 0, 0, 0);
}

void emb_projection_init_depth_ramp(void) {
    u8 *tex;
    u8 *buf;
    u32 size;
    u32 i;

    size = GXGetTexBufferSize(0x10, 0x10, 1, 0, 0);
    tex = emb_projection_depth_ramp_tex;
    buf = emb_projection_depth_ramp;

    for (i = 0; i < 0x100; i++) {
        int idx = ((i & 0x80) >> 2) + ((i >> 4) & 7) + ((i & 0xC) << 4) + ((i & 3) << 3);
        if (i >= 0xA) {
            buf[idx] = (u8)i - 0xA;
        } else {
            buf[idx] = 0;
        }
    }

    GXInitTexObj(tex, buf, 0x10, 0x10, 1, 0, 1, 0);
    GXInitTexObjLOD(tex, 0, 0, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    DCFlushRange(buf, size);
}

void emb_projection_draw_depth_map(EmbProjection *projector, EmbProjectionView *view) {
    f32 half, size_x, size_y;
    f32 near, far, range;
    f32 scale, ratio;
    f32 frustum_mtx[16];
    EmbProjectionMtx light_mtx;
    EmbProjectionMtx depth_mtx;
    f32 viewport[6];
    f32 proj_params[7];
    u32 scissor_x, scissor_y, scissor_width, scissor_height;
    GXColor clear_color;

    GXGetViewportv(viewport);
    GXGetScissor(&scissor_x, &scissor_y, &scissor_width, &scissor_height);
    GXGetProjectionv(proj_params);
    half = 0.5f;
    size_x = view->size_x;
    size_y = view->size_y;
    C_MTXLightFrustum((f32 (*)[4])light_mtx.m, -size_y, size_y, -size_x, size_x, emb_projection_near, half, half, half, half);
    near = emb_projection_near;
    far = emb_projection_far;
    range = far - near;
    PSMTXScale(&depth_mtx, 0.0f, 0.0f, 0.0f);
    ratio = far / range;
    depth_mtx.m[2] = ratio;
    depth_mtx.m[3] = (far * near) / range;
    scale = 16.0f;
    depth_mtx.m[6] = ratio * scale;
    depth_mtx.m[7] = depth_mtx.m[3] * scale;
    depth_mtx.m[10] = 1.0f;
    mathutil_mtx_mult(&light_mtx, &view->view_mtx, &view->proj_tex_mtx);
    mathutil_mtx_mult(&depth_mtx, &view->view_mtx, &view->depth_mtx);
    C_MTXFrustum(frustum_mtx, view->size_y, -view->size_y, -view->size_x, view->size_x, emb_projection_near, emb_projection_far);
    gx_cache_set_projection(frustum_mtx, 0);
    GXSetViewport(0.0f, 0.0f, 128.0f, 128.0f, 0.0f, 1.0f);
    gx_cache_set_scissor(0, 0, 128, 128);
    gx_cache_set_tex_copy_src(0, 0, 128, 128);
    gx_cache_set_tex_copy_dst(128, 128, 17, 0);
    {
        GXColor black = {0, 0, 0, 0};
        clear_color = black;
    }
    gx_cache_set_copy_clear(clear_color, 0xffffff);
    GXCopyTex(view->depth_map, 1);
    render_apply_clear_color();
    mathutil_mtxA_from_mtx(&view->view_mtx);
    projector->render(projector, view);
    DCInvalidateRange(view->depth_map, emb_projection_depth_map_size);
    GXCopyTex(view->depth_map, 1);
    GXInitTexObj(view, view->depth_map, 128, 128, 1, 0, 0, 0);
    GXInitTexObjLOD(view, 1, 1, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    GXInvalidateTexAll();
    GXSetViewport(viewport[0], viewport[1], viewport[2], viewport[3], viewport[4], viewport[5]);
    gx_cache_set_scissor(scissor_x, scissor_y, scissor_width, scissor_height);
    gxutil_set_projectionv(proj_params);
}

#define CAS_VIEW (emb_projection_current_view[0])

void emb_projection_setup_tev(void) {
    GXColor color = {0xFF, 0xFF, 0xFF, 0xFF};
    u16 j;
    s32 i;

    gx_cache_set_tev_kcolor(0, color);

    for (i = 0; (u16)i < 4; i++) {
        j = i;
        gx_cache_set_tev_kcolor_sel(j, 12);
        gx_cache_set_tev_kalpha_sel(j, 28);
    }

    gx_cache_load_tex_obj(emb_projection_depth_ramp_tex, 0);
    gx_cache_load_tex_obj(CAS_VIEW->texobj, 1);
    gx_cache_load_tex_obj(CAS_VIEW->texobj2, 2);
    gx_cache_load_tex_obj(emb_projection_facing_mask_tex, 3);

    GXLoadTexMtxImm(&CAS_VIEW->depth_mtx, 30, 0);
    GXLoadTexMtxImm(&CAS_VIEW->proj_tex_mtx, 33, 0);

    mathutil_mtxA_push();
    {
        Vec3 trans = {0.0f, 0.0f, 0.0f};
        mathutil_mtxA_from_mtx(&CAS_VIEW->view_mtx);
        mathutil_mtxA_scale_uniform(-1.0f);

        mathutilData->mtxA[0][3] = trans.x;
        mathutilData->mtxA[1][3] = trans.y;
        mathutilData->mtxA[2][3] = trans.z;
    }

    GXLoadTexMtxImm(av_system_mathutil_data->mtxA, 0x24, 0);
    mathutil_mtxA_from_identity();

    av_system_mathutil_data->mtxA[0][0] = 0.0f;
    if (CAS_VIEW->emblem->facing_mask_scale < 0.5f || CAS_VIEW->emblem->facing_mask_scale >= 1.0f) {
        CAS_VIEW->emblem->facing_mask_scale = 0.5f;
    }
    if (CAS_VIEW->emblem->facing_mask_offset <= 0.0f || CAS_VIEW->emblem->facing_mask_offset > 0.5f) {
        CAS_VIEW->emblem->facing_mask_offset = 0.5f;
    }

    av_system_mathutil_data->mtxA[0][2] = CAS_VIEW->emblem->facing_mask_scale;
    av_system_mathutil_data->mtxA[0][3] = CAS_VIEW->emblem->facing_mask_offset;
    av_system_mathutil_data->mtxA[1][1] = 0.0f;
    av_system_mathutil_data->mtxA[2][2] = 0.0f;
    av_system_mathutil_data->mtxA[2][3] = 1.0f;

    GXLoadTexMtxImm(av_system_mathutil_data->mtxA, 0x46, 0);
    mathutil_mtxA_pop();

    gx_cache_set_num_tex_gens(4);
    gx_cache_set_tex_coord_gen2(0, 0, 0, 30, 0, 125);
    gx_cache_set_tex_coord_gen2(1, 0, 0, 33, 0, 125);
    gx_cache_set_tex_coord_gen2(2, 0, 0, 33, 0, 125);
    gx_cache_set_num_tev_stages(4);
    gx_cache_set_num_ind_stages(0);
    gx_cache_set_tev_direct(0);
    gx_cache_set_tev_swap_mode(0, 0, 0);
    gx_cache_set_tev_order(0, 0, 0, 0xFF);
    gx_cache_set_tev_color_in(0, 0xF, 0xF, 0xF, 0xF);
    gx_cache_set_tev_color_op(0, 0, 0, 0, 1, 0);
    gx_cache_set_tev_alpha_in(0, 7, 7, 7, 4);
    gx_cache_set_tev_alpha_op(0, 0, 0, 0, 1, 0);
    gx_cache_set_tev_direct(1);
    gx_cache_set_tev_swap_mode(1, 0, 0);
    gx_cache_set_tev_order(1, 1, 1, 0xFF);
    gx_cache_set_tev_color_in(1, 0xF, 0xF, 0xF, 0xF);
    gx_cache_set_tev_color_op(1, 0, 0, 0, 1, 0);
    gx_cache_set_tev_alpha_in(1, 4, 0, 6, 7);
    gx_cache_set_tev_alpha_op(1, 14, 0, 0, 0, 0);
    gx_cache_set_tev_direct(2);
    gx_cache_set_tev_swap_mode(2, 0, 0);
    gx_cache_set_tev_order(2, 2, 2, 4);
    gx_cache_set_tev_color_in(2, 0xF, 0xF, 0xF, 8);
    gx_cache_set_tev_color_op(2, 0, 0, 0, 1, 0);
    gx_cache_set_tev_alpha_in(2, 7, 0, 4, 7);
    gx_cache_set_tev_alpha_op(2, 0, 0, 1, 1, 0);
    gx_cache_set_tev_direct(3);
    gx_cache_set_tev_swap_mode(3, 0, 0);
    gx_cache_set_tex_coord_gen2(3, 0, 1, 36, 1, 70);
    gx_cache_set_tev_order(3, 3, 3, 4);
    gx_cache_set_tev_color_in(3, 0xF, 0xF, 0xF, 0);
    gx_cache_set_tev_color_op(3, 0, 0, 0, 1, 0);
    gx_cache_set_tev_alpha_in(3, 7, 4, 0, 7);
    gx_cache_set_tev_alpha_op(3, 0, 0, 0, 1, 0);
}

int emb_projection_draw_callback(void) {
    emb_projection_setup_tev();
    return 1;
}

void emb_projection_reset_view_counts(void) {
    mem_util_set(emb_projection_view_counts, 0, 4);
}

typedef struct {
    u8 pad_0[0x320];
    s16 index;
} CasRacer;


void EmbProjectionDummyObjPutMain(EmbProjection *m) {
    s32 live_car;
    s32 (*should_skip_func)(void *);
    s32 (*can_draw_func)(void *);
    u8 cur;
    u32 status;
    u8 state;
    u8 lim;
    CasRacer *p;
    u8 ok;
    GXColor c;
    s32 i;

    if (m == 0) {
        return;
    }
    should_skip_func = m->should_skip;
    if (should_skip_func != 0 && should_skip_func((u8 *)m + 0x10000) != 0) {
        return;
    }
    if (emb_projection_draw_disabled != 0) {
        return;
    }
    if ((m->flags & 0x40000000) != 0) {
        p = m->car;
        status = camera_get_current_view_kind();
        state = camera_get_mode();
        lim = (u8)game_get_player_count();
        if (p == 0) {
            ok = 0;
        } else {
            cur = emb_projection_view_counts[p->index];
            if ((s16)status == 2 && state == 6) {
                live_car = camera_get_3p_live_car();
                if (!(live_car == p->index)) {
                    ok = 0;
                } else {
                    goto allowed; /* fzgx-allow: S1 shared success block matches retail control flow */
                }
            } else if ((s16)status == 2) {
                goto allowed; /* fzgx-allow: S1 shared success block matches retail control flow */
            } else {
                if (++emb_projection_view_counts[p->index] >= lim) {
                    emb_projection_view_counts[p->index] = 0;
                }
                if (!(cur == p->index)) {
                    ok = 0;
                } else {
                    goto allowed; /* fzgx-allow: S1 shared success block matches retail control flow */
                }
            }
        }
    } else {
        if (!((m->flags & 0x80000000) == 0)) {
            ok = 0;
        } else {
allowed:
            ok = 1;
        }
    }
    if (ok == 0) {
        return;
    }
    can_draw_func = m->can_draw;
    if (can_draw_func != 0 && can_draw_func(m) == 0) {
        return;
    }
    gxutil_draw_noop();
    gxutil_set_vtx_desc_direct(0x2200);
    {
        /* REVIEW NOTE: the initial value is inferred from the unread colour at .rodata 0x7638; emb_projection_set_white overwrites it. */
        GXColor white = {0xFF, 0xFF, 0xFF, 0xFF};

        emb_projection_set_white(&white);
        gx_cache_set_num_chans(1);
        gx_cache_set_chan_ctrl(4, 0, 0, 0, 0, 2, 2);
        c = white;
    }
    GXSetTevColor(0, c);
    gx_cache_set_z_mode(1, 7, 0);
    gxutil_set_fog_enable(0);
    gx_cache_set_cull_mode(2);
    for (i = 0; (s16)i < m->count; i++) {
        if (m->views[i].emblem != 0) {
            emb_projection_current_view[0] = &m->views[i];
            m->draw(m, &m->views[i]);
        }
    }
}

void emb_projection_draw_part_at_origin(EmbProjection *projector, EmbProjectionView *view) {
    EmbProjectionView *persistent;
    void *value;
    void *result;
    s16 part;
    u8 local[0x30];

    persistent = view;
    value = projector->car;
    mathutil_mtxA_to_mtx(local);
    if (persistent->emblem != 0 && (persistent->emblem->flags & ~0x7fffffffU) != 0) {
        result = (void *)objput_set_draw_callback((uintptr_t)emb_projection_draw_callback);
        part = persistent->emblem->part;
        if (part == 0) {
            car_draw_body_emblem(value, 1.0f);
        } else {
            car_draw_emblem_part(value, part, 1.0f);
        }
        mathutil_mtxA_from_mtx(local);
        objput_set_draw_callback((uintptr_t)result);
    }
}

void emb_projection_draw_part_placed(EmbProjection *projector, EmbProjectionView *view) {
    EmbProjectionView *persistent;
    void *value;
    void *result;
    s16 part;
    u8 local[0x30];

    persistent = view;
    value = projector->car;
    mathutil_mtxA_to_mtx(local);
    if (persistent->emblem != 0 && (persistent->emblem->flags & ~0x7fffffffU) != 0) {
        result = (void *)objput_set_draw_callback((uintptr_t)emb_projection_draw_callback);
        part = persistent->emblem->part;
        if (part == 0) {
            car_draw_body_emblem(value, 1.0f);
        } else {
            car_draw_emblem_part_placed(value, part, 1.0f);
        }
        mathutil_mtxA_from_mtx(local);
        objput_set_draw_callback((uintptr_t)result);
    }
}

typedef struct {
    u8 pad390[0x390];
    u32 a;
    u8 pad3a0[0xC];
    u32 b;
    u32 c;
} EmbCanDrawCarView;

int emb_projection_can_draw_model(void *projector) {
    EmbCanDrawCarView *p;

    if (projector == 0) {
        return 0;
    }
    p = *(EmbCanDrawCarView **)projector;
    if (p == 0) {
        return 0;
    }
    if ((PPC_RLWNM(p->a, 6, 31, 31) != 0 && p->b == 0)) {
        return 0;
    }
    if (p->c == 0) {
        return 0;
    }
    return 1;
}

void emb_projection_draw_preview(MachineEmblem *emblem, f32 draw_scale) {
    emb_projection_draw_preview_quad(emblem, draw_scale);
}

#include "dolphin/GXVert.h"

static inline void emb_projection_get_up_vector(Vec3 *up) {
    Vec3 v = {0.0f, 1.0f, 0.0f};

    *up = v;
}

static inline f32 emb_projection_lerp_depth(f32 t) {
    f32 d = emb_projection_far - emb_projection_near;
    f32 m = t * d;

    return emb_projection_near + m;
}

static inline void set_grey(GXColor *c) {
    GXColor grey = {0x80, 0x80, 0x80, 0x80};

    *c = grey;
}

void emb_projection_draw_preview_quad(MachineEmblem *emblem, f32 draw_scale) {
    f32 depth_scale;
    f32 size_x;
    f32 size_y;
    f32 left;
    f32 right;
    f32 bottom;
    f32 top;
    EmbProjectionMtx inv_mtx, quad_mtx, light_mtx;
    GXColor color;

    size_x = emblem->size_x;
    size_y = emblem->size_y;
    right = size_x * draw_scale; left = (-size_x) * draw_scale; bottom = (-size_y) * draw_scale; top = size_y * draw_scale;
    gxutil_load_pos_nrm_mtxA();
    mathutil_mtxA_to_mtx(av_system_mathutil_data->scratchMtx);
    mathutil_mtxA_invert(); mathutil_mtxA_to_mtx(&inv_mtx); mathutil_mtxA_from_mtxB(); mathutil_mtxA_mult_right(&inv_mtx);
    gxutil_load_pos_nrm_mtxA(); avline_set_blend(1, 1, 1, 0);
    depth_scale = emb_projection_lerp_depth(0.0f);
    mathutil_mtxA_from_mtx(&inv_mtx);
    mathutil_mtxA_translate_z(-depth_scale);
    mathutil_mtxA_to_mtx(&quad_mtx); mathutil_mtxA_from_mtxB(); mathutil_mtxA_mult_right(&quad_mtx); gxutil_load_pos_nrm_mtxA();
    { f32 h = 0.5f; C_MTXLightFrustum((f32 (*)[4])light_mtx.m, bottom, top, left, right, emb_projection_near, h, h, h, h); }
    mathutil_mtxA_from_mtx(&light_mtx); mathutil_mtxA_mult_right(av_system_mathutil_data->scratchMtx);
    mathutil_mtxA_translate_z(5.0f - depth_scale);
    GXInitTexObj(emb_projection_current_view[0]->texobj2, emblem->image, 64, 64, 5, 0, 0, 0);
    GXInitTexObjLOD(emb_projection_current_view[0]->texobj2, 1, 1, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    gxutil_draw_noop(); gxutil_set_vtx_desc_direct(0x2200);
    set_grey(&color);
    gx_cache_set_num_chans(1); gx_cache_set_chan_ctrl(4, 0, 0, 0, 0, 2, 2); GXSetTevColor(1, color);
    gx_cache_set_z_mode(1, 7, 0); gx_cache_set_blend_mode(1, 4, 5, 0); gxutil_set_fog_enable(0); gx_cache_set_cull_mode(2);
    gx_cache_load_tex_obj(emb_projection_current_view[0]->texobj2, 0);
    GXLoadTexMtxImm(av_system_mathutil_data->mtxA, 30, 0);
    gx_cache_set_num_tex_gens(1); gx_cache_set_tex_coord_gen2(0, 0, 0, 30, 0, 125); gx_cache_set_num_tev_stages(1); gx_cache_set_num_ind_stages(0); gx_cache_set_tev_direct(0);
    gx_cache_set_tev_swap_mode(0, 0, 0); gx_cache_set_tev_order(0, 0, 0, 4); gx_cache_set_tev_color_in(0, 2, 8, 3, 15);
    gx_cache_set_tev_color_op(0, 0, 0, 0, 1, 0); gx_cache_set_tev_alpha_in(0, 7, 4, 1, 7); gx_cache_set_tev_alpha_op(0, 0, 0, 0, 1, 0);
    depth_scale = emb_projection_lerp_depth(depth_scale) / emb_projection_near;
    GXBegin(128, 0, 4);
    {
        f32 a = depth_scale * left; f32 c = depth_scale * top; f32 d = depth_scale * right; f32 b = depth_scale * bottom;
        GXPosition3f32(a, b, 0.0f);
        GXTexCoord2f32(0.0f, 0.0f);
        GXPosition3f32(a, c, 0.0f);
        GXTexCoord2f32(0.0f, 1.0f);
        GXPosition3f32(d, c, 0.0f);
        GXTexCoord2f32(1.0f, 1.0f);
        GXPosition3f32(d, b, 0.0f);
        GXTexCoord2f32(1.0f, 0.0f);
    }
}

typedef struct {
    u32 info;
    u8 pad_4[8];
} CasElem12;

/* the car referenced by the manager */
typedef struct {
    u8 pad_0[0x338];
    CasElem12 elems[7];  /* 0x338 */
    u8 pad_38C[4];
    u32 flags;
    u8 pad_394[0xC];
    CarPart *parts;
    u8 pad_3A4[0x16];
    s16 lod;
} CasObj;

u8 emb_projection_setup_machine(MachineRecord *src, EmbProjection *ctx) {
    u8 i;
    CarPart *table;
    u8 j;
    CasObj *obj;
    u8 *texobj;
    Vec3 target;
    Vec3 eye;

    obj = ctx->car;
    if (src == NULL) {
        return 0;
    }
    if (ctx == NULL) {
        return 0;
    }
    if (obj == NULL) {
        return 0;
    }
    if (obj->flags & 0x4000000) {
        for (j = 0; j < 3; j++) {
            if (obj->parts == 0) {
                return 0;
            }
            if (obj->parts[j].lods[obj->lod] == 0) {
                return 0;
            }
        }
    } else {
        if (obj->elems[obj->lod].info == 0) {
            return 0;
        }
    }

    for (i = 0; i < ctx->count; i++) {
        if (!(src->emblems[i].flags & 0x80000000)) {
            ctx->views[i].emblem = 0;
        } else {
            Vec3 up;
            ctx->views[i].obj = ctx->car;
            emb_projection_get_up_vector(&up);
            eye = src->emblems[i].view.eye;
            target = src->emblems[i].view.target;
            emb_projection_near = 2.0f;
            emb_projection_far = 8.0f;
            ctx->views[i].emblem = &src->emblems[i];
            ctx->views[i].part = &src->parts[src->emblems[i].part];
            ctx->views[i].size_x = ctx->views[i].emblem->size_x;
            ctx->views[i].size_y = ctx->views[i].emblem->size_y;
            mathutil_mtxA_from_view_look_at_up(&eye, &up, &target);
            mathutil_mtxA_rotate_x(ctx->views[i].emblem->rot.x);
            mathutil_mtxA_rotate_y(ctx->views[i].emblem->rot.y);
            mathutil_mtxA_to_mtx(&ctx->views[i].view_mtx);
            texobj = ctx->views[i].texobj2;
            GXInitTexObj(texobj, ctx->views[i].emblem->image, 0x40, 0x40, 5, 0, 0, 0);
            GXInitTexObjLOD(texobj, 1, 1, 0.0f, 0.0f, 0.0f, 0, 0, 0);
        }
    }

    for (i = 0; i < ctx->count; i++) {
        MachineEmblem *tex;
        if (ctx->render == 0) {
            break;
        }
        tex = ctx->views[i].emblem;
        if (tex != NULL && (tex->flags & 0x80000000)) {
            if (0.0f == tex->size_x || 0.0f == tex->size_y) {
                tex->flags &= 0x7FFFFFFF;
            } else {
                emb_projection_draw_depth_map(ctx, &ctx->views[i]);
            }
        }
    }
    return 1;
}



typedef struct {
    u8 pad_0[0x58C];
    u32 flags2;
} CasPartOwner;

typedef struct {
    CasPartOwner *body;
    u32 part_mtxs;
    void **models;
} CasPart;

typedef struct {
    u8 pad_0[0x320];
    s16 index;
    u8 pad_322[6];
    s8 kind;
    u8 pad_329[3];
    CasPart lods[8];
    u8 pad_38C[4];
    u32 flags;
    u8 pad_394[0xC];
    void *custom_parts;
    u32 emblem_models;
    u8 pad_3A8[0x12];
    s16 lod;
} CasRacerObj;

s32 emb_projection_can_draw_car(void **projector) {
    CasRacerObj *p;
    CasPartOwner *q;
    if (projector == 0) {
        return 0;
    }
    p = *projector;
    if (p == 0) {
        return 0;
    }
    if (p->index >= 4) {
        return 0;
    }
    if (p->emblem_models == 0) {
        return 0;
    }
    if (p->lod == 5) {
        return 0;
    }
    if (PPC_RLWNM(p->flags, 6, 31, 31) && p->custom_parts == 0) {
        return 0;
    }
    if ((p->flags & 0x200000) != 0) {
        return 0;
    }
    q = p->lods[0].body;
    if (q != 0 && (q->flags2 & 0x10) != 0) {
        return 0;
    }
    return 1;
}

struct EmbProjectionEmblemRef { u8 pad_0[0x40F0]; s16 *emblem; };
typedef struct { u32 x; u32 y; u32 z; } CasTriple;
void emb_projection_draw_depth_part(CasRacerObj **projector, struct EmbProjectionEmblemRef *view, f32 unused_value) {
    CasRacerObj *car;
    void *car_parts;
    s8 lod;
    s16 part;
    CasTriple origin;
    void *cockpit;
    void *booster;
    if (projector != 0) {
        car = *projector;
        lod = (s8)car->lod;
        if ((car->flags & 0x4000000) != 0) {
            cockpit = 0;
            booster = 0;
            {
                CasTriple zero = {0, 0, 0};
                origin = zero;
            }
            part = *view->emblem;
            car_parts = car->custom_parts;
            switch (part) {
            case 0:
                parts_draw_body(car_parts, &cockpit, &booster, lod, 1.0f);
                break;
            case 1:
                parts_draw_cockpit(car_parts, &origin, lod, 1.0f);
                break;
            case 2:
                parts_draw_booster(car_parts, &origin, lod, 1.0f);
                break;
            }
        } else {
            part = *view->emblem;
            if (part == 0) {
                car_draw_main_model(car, lod, 1.0f);
            } else if (car->kind == 4) {
                objput_draw_model(car->lods[lod].models[part]);
            } else if (car->kind == 40) {
                if (lod == 0) {
                    objput_draw_model(car->lods[lod].models[part + 2]);
                } else {
                    objput_draw_model(car->lods[lod].models[part]);
                }
            }
        }
    }
}




typedef struct {
    u8 pad_0[0x32C];
    u8 *body;
    u8 pad_330[0x60];
    u32 flags;
    u8 pad_394[0x26];
    s16 lod;
} BgCasRacer;

typedef struct {
    u8 pad_0[0x40E0];
    f32 car_alpha;
    u8 pad_40E4[0xC];
    s16 *emblem;
} EmbProjectionAlphaView;

void emb_projection_draw_on_car(BgCasRacer **projector, EmbProjectionAlphaView *view) {
    s16 index;
    BgCasRacer *racer;
    f32 value;
    void *saved;
    s16 saved_lod;
    s32 part;

    racer = *projector;
    saved_lod = racer->lod;
    if (saved_lod == 3) {
        racer->lod = 2;
    }
    if (view->emblem == NULL) {
        return;
    }
    index = *view->emblem;
    if (racer->body == NULL) {
        value = 0.5f;
    } else {
        value = view->car_alpha = car_get_alpha(racer);
        if (value <= 0.7f) {
            return;
        }
    }
    saved = (void *)objput_set_draw_callback((uintptr_t)emb_projection_draw_callback);
    part = index;
    objput_set_dst_alpha(1, 0xFF);
    if (racer->body != NULL) {
        mathutil_mtxA_from_mtxB_mult_right(racer->body + 0x14C);
    } else {
        mathutil_mtxA_from_mtxB();
    }
    if (index == 0) {
        car_draw_body_emblem(racer, value);
    } else if (racer->flags & 0x04000000) {
        car_draw_emblem_part_placed(racer, part, value);
    } else {
        car_draw_emblem_part_animated(racer, part, value);
    }
    objput_set_dst_alpha(0, 0);
    objput_set_draw_callback((uintptr_t)saved);
    racer->lod = saved_lod;
}


typedef struct {
    u8 pad_0[0x32C];
    u8 *body;
    u8 pad_330[0x60];
    u32 flags;
    u8 pad_394[0x26];
    s16 lod;
} EmbPartCar;

typedef struct {
    u8 pad_0[0x40F0];
    s16 *emblem;
} EmbPartView;

void emb_projection_draw_part(EmbPartCar **projector, EmbPartView *view) {
    s16 index;
    u8 mtx[0x30];
    s32 part;
    EmbPartCar *racer;
    void *saved;
    s16 saved_lod;
    f32 value;

    mathutil_mtxA_to_mtx(mtx);
    racer = *projector;
    saved_lod = racer->lod;
    if (saved_lod == 3) {
        racer->lod = 2;
    }
    if (view->emblem != NULL) {
        index = *view->emblem;
        if (racer->body == NULL) {
            value = 0.5f;
        } else {
            value = 1.0f;
        }
        saved = (void *)objput_set_draw_callback((uintptr_t)emb_projection_draw_callback);
        part = index;
        objput_set_dst_alpha(1, 0xFF);
        if (index == 0) {
            car_draw_body_emblem(racer, value);
        } else if (racer->flags & 0x04000000) {
            car_draw_emblem_part_placed(racer, part, value);
        } else {
            car_draw_emblem_part_animated(racer, part, value);
        }
        objput_set_dst_alpha(0, 0);
        objput_set_draw_callback((uintptr_t)saved);
        racer->lod = saved_lod;
    }
    mathutil_mtxA_from_mtx(mtx);
    gxutil_load_pos_nrm_mtxA();
}


// Turns the emblem projection off.
void emb_projection_disable_draw(void) {
    emb_projection_draw_disabled = 1;
}


void emb_projection_enable_draw(void) {
    emb_projection_draw_disabled = 0;
}
typedef struct {
s16 index;
u8 pad_2[0x360 - 2];
} CasTableEntry;
typedef struct {
u8 pad_0[0x32C];
u32 body;
u8 pad_330[0x60];
u32 flags;
u8 pad_394[0xC];
CasTableEntry *parts;
u32 emblem_models;
u8 pad_3A8[0x12];
s16 lod;
} Car;
static inline void cas_draw_inner(EmbProjection *ref, EmbProjectionView *ctx) {
u8 inner[0x30];
Car *obj;
void *prev;
s16 part;
s16 saved;
f32 alpha;
mathutil_mtxA_to_mtx(inner);
obj = ref->car; saved = obj->lod; if (saved == 3) { obj->lod = 2; } if (ctx->emblem != ((void *)0)) { part = ctx->emblem->part; alpha = (obj->body == 0) ? 0.5f : 1.0f; prev = (void *)objput_set_draw_callback((uintptr_t)emb_projection_draw_callback); objput_set_dst_alpha(1, 0xff); if (part == 0) { car_draw_body_emblem(obj, alpha); } else if (obj->flags & 0x4000000) { car_draw_emblem_part_placed(obj, part, alpha); } else { car_draw_emblem_part_animated(obj, part, alpha); } objput_set_dst_alpha(0, 0); objput_set_draw_callback((uintptr_t)prev); obj->lod = saved; } ;
mathutil_mtxA_from_mtx(inner);
}
static inline void emb_projection_draw_part_on_own_body(EmbProjection *ref, EmbProjectionView *ctx) {
u8 outer[0x30];
mathutil_mtxA_to_mtx(outer);
gxutil_load_pos_nrm_mtxA();
cas_draw_inner(ref, ctx);
gxutil_load_pos_nrm_mtxA();
mathutil_mtxA_from_mtx(outer);
}
static inline void emb_projection_draw_part_unplaced(EmbProjection *ref, EmbProjectionView *ctx) {
Car *obj;
void *prev;
s16 part;
s16 saved;
f32 alpha;
obj = ref->car; saved = obj->lod; if (saved == 3) { obj->lod = 2; } if (ctx->emblem != ((void *)0)) { part = ctx->emblem->part; alpha = (obj->body == 0) ? 0.5f : 1.0f; prev = (void *)objput_set_draw_callback((uintptr_t)emb_projection_draw_callback); objput_set_dst_alpha(1, 0xff); if (part == 0) { car_draw_body_emblem(obj, alpha); } else if (obj->flags & 0x4000000) { car_draw_emblem_part(obj, part, alpha); } else { car_draw_emblem_part_animated(obj, part, alpha); } objput_set_dst_alpha(0, 0); objput_set_draw_callback((uintptr_t)prev); obj->lod = saved; } ;
}
static inline void emb_projection_draw_part_on_selected_body(EmbProjection *ref, EmbProjectionView *ctx) {
u8 buf[0x30];
void *res;
s16 part;
res = ((void *)0) ;
mathutil_mtxA_to_mtx(buf);
part = ctx->emblem->part;
if (part != 0) {
if (part == 1) {
res = parts_get_cockpit_point(emb_projection_customize_table[emb_projection_customize_parts->index]);
} else if (part == 2) {
res = parts_get_booster_point(emb_projection_customize_table[emb_projection_customize_parts->index]);
}
mathutil_mtxA_translate(res);
}
gxutil_load_pos_nrm_mtxA();
emb_projection_draw_part_unplaced(ref, ctx);
mathutil_mtxA_from_mtx(buf);
}
void emb_projection_draw_customize_part(EmbProjection *ref, EmbProjectionView *ctx) {
Car *obj;
CasTableEntry *tbl;
EmbProjectionPart *sel;
s16 idx;
s32 b;
s32 a;
obj = ref->car;
if (obj == ((void *)0) || obj->emblem_models == 0 || (tbl = obj->parts) == ((void *)0) || emb_projection_customize_table == ((void *)0) ||
(sel = emb_projection_customize_parts) == ((void *)0) ) {
return;
}
a = tbl[0].index;
b = sel[0].index;
if (a == b && tbl[1].index == sel[1].index && tbl[2].index == sel[2].index && emb_projection_customize_show_all == 0) {
if (emb_projection_customize_category == ctx->emblem->part) {
emb_projection_draw_part_on_own_body(ref, ctx);
}
} else if (emb_projection_customize_show_all != 0) {
idx = ctx->emblem->part;
if (tbl[idx].index == sel[idx].index) {
emb_projection_draw_part_on_selected_body(ref, ctx);
}
} else {
idx = ctx->emblem->part;
if (emb_projection_customize_category == idx && tbl[idx].index == sel[idx].index) {
if (a != b) {
emb_projection_draw_part_on_selected_body(ref, ctx);
} else {
emb_projection_draw_part_on_own_body(ref, ctx);
}
}
}
}


void emb_projection_set_customize_selection(u8 category, MachineParts *part_models, EmbProjectionPart *selected_parts, u8 show_all) {
    emb_projection_customize_show_all = show_all;
    emb_projection_customize_category = category;
    emb_projection_customize_parts = selected_parts;
    emb_projection_customize_table = part_models;
}

/* LOST CODE (docs/LOST_CODE.md): the function that used these numbers is gone. Nothing shows what it did.
 * STRIPPED-FUNCTION STAND-IN, not original code. Stub for a function retail stripped: it creates the unread literals of .rodata 0x7660..0x7688 in retail order (strip_allow.txt). */
static void emb_projection_stripped_offset_constants(Vec3 *v, f32 *f, u32 n) {
    Vec3 a = {0.0f, 0.0f, 5.0f};
    Vec3 b = {0.0f, 0.0f, 0.0f};

    v[0] = a;
    v[1] = b;
    f[0] = 0.35f;
    f[1] = 0.01f;
    f[2] = n;
}

/* LOST CODE (docs/LOST_CODE.md): the function that used this colour and vector is gone. Nothing shows what it did.
 * STRIPPED-FUNCTION STAND-IN, not original code. Stub for a function retail stripped: it creates the unread literals of .rodata 0x7688..0x76A8 in retail order (strip_allow.txt). */
static void emb_projection_stripped_color_constants(GXColor *c, Vec3 *v) {
    GXColor white = {0xFF, 0xFF, 0xFF, 0xFF};
    Vec3 a = {0.0f, 0.0f, 0.0f};
    Vec3 b = {0.0f, 0.0f, 0.0f};
    GXColor black = {0, 0, 0, 0};

    c[0] = white;
    v[0] = a;
    v[1] = b;
    c[1] = black;
}
