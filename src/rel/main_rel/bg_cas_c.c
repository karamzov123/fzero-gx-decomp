/* Projecting emblems onto the body of a machine. */
#include "game/game_camera.h"
#include "dolphin/gx/GXEnum.h"
#include "game/main_rel/car_flags.h"
#include "game/flag_bit.h"
#include "dol/av.h"
#include "dol/gx_state_cache.h"
#include "dol/mtx.h"
#include "game/mtx34.h"
#include "dol/mathutil_angle.h"
#include "dol/render.h"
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
#include "mathutil.h"

#include "game/emb_projection.h"
#include "rel/main_rel/objput_api.h"
#include "rel/main_rel/camera_api.h"
#include "rel/main_rel/car_api.h"
#include "rel/main_rel/game_api.h"
#include "rel/main_rel/avline_api.h"
#include "game/car_id.h"

/* State of the emblem projection: retail places these `= 0` objects first in .bss. */
u32 emb_projection_unused_u32 = 0;
u8 emb_projection_customize_show_all = 0;
u8 emb_projection_customize_category = 0;
u8 emb_projection_draw_disabled = 0;
MachinePart *emb_projection_customize_parts = 0;
MachineParts *emb_projection_customize_table = 0;
u32 emb_projection_cleared_u32 = 0;
f32 emb_projection_near;
f32 emb_projection_far;
u8 emb_projection_depth_ramp[0x100] __attribute__((aligned(32)));
u8 emb_projection_facing_mask[0x20] __attribute__((aligned(32)));
u32 emb_projection_depth_map_size;
GXTexObj emb_projection_facing_mask_tex;
GXTexObj emb_projection_depth_ramp_tex;

EmbProjectionView *emb_projection_current_view[2] = {0};
u8 emb_projection_view_counts[4] = {0};

extern u32 GXGetTexBufferSize(u16, u16, u32, u8, u8);
extern void GXInitTexObj(void *, void *, u16, u16, u32, u32, u32, u8);
extern void GXInitTexObjLOD(
    void *obj, u32 min_filt, u32 mag_filt, f32 min_lod, f32 max_lod, f32 lod_bias, u8 bias_clamp, u8 do_edge_lod, u32 max_aniso);
extern void PSMTXScale(Mtx m, f32 x, f32 y, f32 z);
extern void GXCopyTex(void *, u8);
extern void GXSetTevColor(s32 id, GXColor color);
extern void gxutil_set_projectionv(void *);
#include "mathutil_data.h"
#include "dolphin/GXVert.h"

void emb_projection_init_textures(void);
void emb_projection_init_depth_ramp(void);
void emb_projection_draw_depth_map(EmbProjection *projector, EmbProjectionView *view);
void emb_projection_setup_tev(void);
s32 emb_projection_draw_callback(AvDrawCall *call);
void emb_projection_draw_preview_quad(MachineEmblem *emblem, f32 draw_scale);

void emb_projection_init(EmbProjection *projectors, int count) {
    u32 size;

    emb_projection_near = 2.0f;
    emb_projection_far = 8.0f;
    size = GXGetTexBufferSize(0x10, 0x10, GX_TF_I8, 0, 0);
    mem_util_set(emb_projection_depth_ramp, 0, size);
    mem_util_set(emb_projection_facing_mask, 0, 0x20);
    emb_projection_depth_map_size = GXGetTexBufferSize(0x80, 0x80, GX_TF_I8, 0, 0);
    emb_projection_clear_work(projectors, count);
    emb_projection_cleared_u32 = 0;
    emb_projection_init_textures();
}

void emb_projection_clear_work(EmbProjection *projectors, int count) {
    if (projectors != 0) {
        mem_util_set(projectors, 0, (count & 0xff) * sizeof(EmbProjection));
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

    GXInitTexObj(&emb_projection_facing_mask_tex, emb_projection_facing_mask, 8, 4, GX_TF_I8, GX_CLAMP, GX_CLAMP, 0);
    GXInitTexObjLOD(&emb_projection_facing_mask_tex, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, 0, 0, GX_ANISO_1);
}

void emb_projection_init_depth_ramp(void) {
    GXTexObj *tex;
    u8 *buf;
    u32 size;
    u32 i;

    size = GXGetTexBufferSize(0x10, 0x10, GX_TF_I8, 0, 0);
    tex = &emb_projection_depth_ramp_tex;
    buf = emb_projection_depth_ramp;

    for (i = 0; i < 0x100; i++) {
        int idx = ((i & 0x80) >> 2) + ((i >> 4) & 7) + ((i & 0xC) << 4) + ((i & 3) << 3);
        if (i >= 0xA) {
            buf[idx] = (u8)i - 0xA;
        } else {
            buf[idx] = 0;
        }
    }

    GXInitTexObj(tex, buf, 0x10, 0x10, GX_TF_I8, GX_CLAMP, GX_REPEAT, 0);
    GXInitTexObjLOD(tex, GX_NEAR, GX_NEAR, 0.0f, 0.0f, 0.0f, 0, 0, GX_ANISO_1);
    DCFlushRange(buf, size);
}

void emb_projection_draw_depth_map(EmbProjection *projector, EmbProjectionView *view) {
    f32 half, size_x, size_y;
    f32 near, far, range;
    f32 scale, ratio;
    Mtx44 frustum_mtx;
    Mtx34 light_mtx;
    Mtx34 depth_mtx;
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
    C_MTXLightFrustum(light_mtx.m, -size_y, size_y, -size_x, size_x, emb_projection_near, half, half, half, half);
    near = emb_projection_near;
    far = emb_projection_far;
    range = far - near;
    PSMTXScale(depth_mtx.m, 0.0f, 0.0f, 0.0f);
    ratio = far / range;
    depth_mtx.m[0][2] = ratio;
    depth_mtx.m[0][3] = (far * near) / range;
    scale = 16.0f;
    depth_mtx.m[1][2] = ratio * scale;
    depth_mtx.m[1][3] = depth_mtx.m[0][3] * scale;
    depth_mtx.m[2][2] = 1.0f;
    mathutil_mtx_mult(light_mtx.m, view->view_mtx.m, view->proj_tex_mtx.m);
    mathutil_mtx_mult(depth_mtx.m, view->view_mtx.m, view->depth_mtx.m);
    C_MTXFrustum(frustum_mtx, view->size_y, -view->size_y, -view->size_x, view->size_x, emb_projection_near, emb_projection_far);
    gx_cache_set_projection(frustum_mtx, GX_PERSPECTIVE);
    GXSetViewport(0.0f, 0.0f, 128.0f, 128.0f, 0.0f, 1.0f);
    gx_cache_set_scissor(0, 0, 128, 128);
    gx_cache_set_tex_copy_src(0, 0, 128, 128);
    gx_cache_set_tex_copy_dst(128, 128, GX_TF_Z8, 0);
    {
        GXColor black = {0, 0, 0, 0};
        clear_color = black;
    }
    gx_cache_set_copy_clear(clear_color, 0xffffff);
    GXCopyTex(view->depth_map, 1);
    render_apply_clear_color();
    mathutil_mtxA_from_mtx(view->view_mtx.m);
    projector->render(projector, view);
    DCInvalidateRange(view->depth_map, emb_projection_depth_map_size);
    GXCopyTex(view->depth_map, 1);
    GXInitTexObj(view, view->depth_map, 128, 128, GX_TF_I8, GX_CLAMP, GX_CLAMP, 0);
    GXInitTexObjLOD(view, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, 0, 0, GX_ANISO_1);
    GXInvalidateTexAll();
    GXSetViewport(viewport[0], viewport[1], viewport[2], viewport[3], viewport[4], viewport[5]);
    gx_cache_set_scissor(scissor_x, scissor_y, scissor_width, scissor_height);
    gxutil_set_projectionv(proj_params);
}

void emb_projection_setup_tev(void) {
    GXColor color = {0xFF, 0xFF, 0xFF, 0xFF};
    u16 j;
    s32 i;

    gx_cache_set_tev_kcolor(GX_KCOLOR0, color);

    for (i = 0; (u16)i < 4; i++) {
        j = i;
        gx_cache_set_tev_kcolor_sel(j, GX_TEV_KCSEL_K0);
        gx_cache_set_tev_kalpha_sel(j, GX_TEV_KASEL_K0_A);
    }

    gx_cache_load_tex_obj(&emb_projection_depth_ramp_tex, GX_TEXMAP0);
    gx_cache_load_tex_obj(&emb_projection_current_view[0]->depth_tex, GX_TEXMAP1);
    gx_cache_load_tex_obj(&emb_projection_current_view[0]->emblem_tex, GX_TEXMAP2);
    gx_cache_load_tex_obj(&emb_projection_facing_mask_tex, GX_TEXMAP3);

    GXLoadTexMtxImm(&emb_projection_current_view[0]->depth_mtx, GX_TEXMTX0, GX_MTX3x4);
    GXLoadTexMtxImm(&emb_projection_current_view[0]->proj_tex_mtx, GX_TEXMTX1, GX_MTX3x4);

    mathutil_mtxA_push();
    {
        Vec3 trans = {0.0f, 0.0f, 0.0f};
        mathutil_mtxA_from_mtx(emb_projection_current_view[0]->view_mtx.m);
        mathutil_mtxA_scale_uniform(-1.0f);

        mathutilData->mtxA[0][3] = trans.x;
        mathutilData->mtxA[1][3] = trans.y;
        mathutilData->mtxA[2][3] = trans.z;
    }

    GXLoadTexMtxImm(av_system_mathutil_data->mtxA, GX_TEXMTX2, GX_MTX3x4);
    mathutil_mtxA_from_identity();

    av_system_mathutil_data->mtxA[0][0] = 0.0f;
    if (emb_projection_current_view[0]->emblem->facing_mask_scale < 0.5f ||
        emb_projection_current_view[0]->emblem->facing_mask_scale >= 1.0f) {
        emb_projection_current_view[0]->emblem->facing_mask_scale = 0.5f;
    }
    if (emb_projection_current_view[0]->emblem->facing_mask_offset <= 0.0f ||
        emb_projection_current_view[0]->emblem->facing_mask_offset > 0.5f) {
        emb_projection_current_view[0]->emblem->facing_mask_offset = 0.5f;
    }

    av_system_mathutil_data->mtxA[0][2] = emb_projection_current_view[0]->emblem->facing_mask_scale;
    av_system_mathutil_data->mtxA[0][3] = emb_projection_current_view[0]->emblem->facing_mask_offset;
    av_system_mathutil_data->mtxA[1][1] = 0.0f;
    av_system_mathutil_data->mtxA[2][2] = 0.0f;
    av_system_mathutil_data->mtxA[2][3] = 1.0f;

    GXLoadTexMtxImm(av_system_mathutil_data->mtxA, GX_PTTEXMTX2, GX_MTX3x4);
    mathutil_mtxA_pop();

    gx_cache_set_num_tex_gens(4);
    gx_cache_set_tex_coord_gen2(GX_TEXCOORD0, GX_TG_MTX3x4, GX_TG_POS, GX_TEXMTX0, 0, GX_PTIDENTITY);
    gx_cache_set_tex_coord_gen2(GX_TEXCOORD1, GX_TG_MTX3x4, GX_TG_POS, GX_TEXMTX1, 0, GX_PTIDENTITY);
    gx_cache_set_tex_coord_gen2(GX_TEXCOORD2, GX_TG_MTX3x4, GX_TG_POS, GX_TEXMTX1, 0, GX_PTIDENTITY);
    gx_cache_set_num_tev_stages(4);
    gx_cache_set_num_ind_stages(0);
    gx_cache_set_tev_direct(GX_TEVSTAGE0);
    gx_cache_set_tev_swap_mode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP0);
    gx_cache_set_tev_order(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    gx_cache_set_tev_color_in(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO);
    gx_cache_set_tev_color_op(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
    gx_cache_set_tev_alpha_in(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_TEXA);
    gx_cache_set_tev_alpha_op(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
    gx_cache_set_tev_direct(GX_TEVSTAGE1);
    gx_cache_set_tev_swap_mode(GX_TEVSTAGE1, GX_TEV_SWAP0, GX_TEV_SWAP0);
    gx_cache_set_tev_order(GX_TEVSTAGE1, GX_TEXCOORD1, GX_TEXMAP1, GX_COLOR_NULL);
    gx_cache_set_tev_color_in(GX_TEVSTAGE1, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO);
    gx_cache_set_tev_color_op(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
    gx_cache_set_tev_alpha_in(GX_TEVSTAGE1, GX_CA_TEXA, GX_CA_APREV, GX_CA_KONST, GX_CA_ZERO);
    gx_cache_set_tev_alpha_op(GX_TEVSTAGE1, GX_TEV_COMP_RGB8_GT, GX_TB_ZERO, GX_CS_SCALE_1, 0, GX_TEVPREV);
    gx_cache_set_tev_direct(GX_TEVSTAGE2);
    gx_cache_set_tev_swap_mode(GX_TEVSTAGE2, GX_TEV_SWAP0, GX_TEV_SWAP0);
    gx_cache_set_tev_order(GX_TEVSTAGE2, GX_TEXCOORD2, GX_TEXMAP2, GX_COLOR0A0);
    gx_cache_set_tev_color_in(GX_TEVSTAGE2, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
    gx_cache_set_tev_color_op(GX_TEVSTAGE2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
    gx_cache_set_tev_alpha_in(GX_TEVSTAGE2, GX_CA_ZERO, GX_CA_APREV, GX_CA_TEXA, GX_CA_ZERO);
    gx_cache_set_tev_alpha_op(GX_TEVSTAGE2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_2, 1, GX_TEVPREV);
    gx_cache_set_tev_direct(GX_TEVSTAGE3);
    gx_cache_set_tev_swap_mode(GX_TEVSTAGE3, GX_TEV_SWAP0, GX_TEV_SWAP0);
    gx_cache_set_tex_coord_gen2(GX_TEXCOORD3, GX_TG_MTX3x4, GX_TG_NRM, GX_TEXMTX2, 1, GX_PTTEXMTX2);
    gx_cache_set_tev_order(GX_TEVSTAGE3, GX_TEXCOORD3, GX_TEXMAP3, GX_COLOR0A0);
    gx_cache_set_tev_color_in(GX_TEVSTAGE3, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_CPREV);
    gx_cache_set_tev_color_op(GX_TEVSTAGE3, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
    gx_cache_set_tev_alpha_in(GX_TEVSTAGE3, GX_CA_ZERO, GX_CA_TEXA, GX_CA_APREV, GX_CA_ZERO);
    gx_cache_set_tev_alpha_op(GX_TEVSTAGE3, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
}

s32 emb_projection_draw_callback(AvDrawCall *call) {
    emb_projection_setup_tev();
    return 1;
}

void emb_projection_reset_view_counts(void) {
    mem_util_set(emb_projection_view_counts, 0, 4);
}

void EmbProjectionDummyObjPutMain(EmbProjection *projection) {
    s32 live_car;
    s32 (*should_skip_func)(void);
    s32 (*can_draw_func)(EmbProjection *);
    u8 cur;
    u32 status;
    u8 state;
    u8 lim;
    Car *car;
    u8 ok;
    GXColor c;
    s32 i;

    if (projection == 0) {
        return;
    }
    should_skip_func = projection->should_skip;
    if (should_skip_func != 0 && should_skip_func() != 0) {
        return;
    }
    if (emb_projection_draw_disabled != 0) {
        return;
    }
    if ((projection->flags & PROJECTION_OWN_VIEW) != 0) {
        car = projection->car;
        status = camera_get_current_view_kind();
        state = camera_get_mode();
        lim = (u8)game_get_player_count();
        if (car == 0) {
            ok = 0;
        } else {
            cur = emb_projection_view_counts[car->index];
            if ((s16)status == 2 && state == VIEWS_THREE_AND_LIVE) {
                live_car = camera_get_3p_live_car();
                if (!(live_car == car->index)) {
                    ok = 0;
                } else {
                    goto allowed; /* fzgx-allow: S1 shared success block matches retail control flow */
                }
            } else if ((s16)status == 2) {
                goto allowed; /* fzgx-allow: S1 shared success block matches retail control flow */
            } else {
                if (++emb_projection_view_counts[car->index] >= lim) {
                    emb_projection_view_counts[car->index] = 0;
                }
                if (!(cur == car->index)) {
                    ok = 0;
                } else {
                    goto allowed; /* fzgx-allow: S1 shared success block matches retail control flow */
                }
            }
        }
    } else {
        if (!((projection->flags & PROJECTION_NOT_DRAWN) == 0)) {
            ok = 0;
        } else {
allowed:
            ok = 1;
        }
    }
    if (ok == 0) {
        return;
    }
    can_draw_func = projection->can_draw;
    if (can_draw_func != 0 && can_draw_func(projection) == 0) {
        return;
    }
    gxutil_draw_noop();
    gxutil_set_vtx_desc_direct(GX_VA_BIT(GX_VA_POS) | GX_VA_BIT(GX_VA_TEX0));
    {
        /* REVIEW NOTE: the initial value is inferred from the unread colour at .rodata 0x7638; emb_projection_set_white overwrites it. */
        GXColor white = {0xFF, 0xFF, 0xFF, 0xFF};

        emb_projection_set_white(&white);
        gx_cache_set_num_chans(1);
        gx_cache_set_chan_ctrl(GX_COLOR0A0, 0, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_CLAMP, GX_AF_NONE);
        c = white;
    }
    GXSetTevColor(GX_TEVPREV, c);
    gx_cache_set_z_mode(1, GX_ALWAYS, 0);
    gxutil_set_fog_enable(0);
    gx_cache_set_cull_mode(GX_CULL_BACK);
    for (i = 0; (s16)i < projection->count; i++) {
        if (projection->views[i].emblem != 0) {
            emb_projection_current_view[0] = &projection->views[i];
            projection->draw(projection, &projection->views[i]);
        }
    }
}

void emb_projection_draw_part_at_origin(EmbProjection *projector, EmbProjectionView *view) {
    EmbProjectionView *persistent;
    Car *car;
    AvDrawCallback result;
    s16 part;
    Mtx local;

    persistent = view;
    car = projector->car;
    mathutil_mtxA_to_mtx(local);
    if (persistent->emblem != 0 && (persistent->emblem->flags & EMBLEM_IN_USE) != 0) {
        result = objput_set_draw_callback(emb_projection_draw_callback);
        part = persistent->emblem->part;
        if (part == 0) {
            car_draw_body_emblem(car, 1.0f);
        } else {
            car_draw_emblem_part(car, part, 1.0f);
        }
        mathutil_mtxA_from_mtx(local);
        objput_set_draw_callback(result);
    }
}

void emb_projection_draw_part_placed(EmbProjection *projector, EmbProjectionView *view) {
    EmbProjectionView *persistent;
    Car *car;
    AvDrawCallback result;
    s16 part;
    Mtx local;

    persistent = view;
    car = projector->car;
    mathutil_mtxA_to_mtx(local);
    if (persistent->emblem != 0 && (persistent->emblem->flags & EMBLEM_IN_USE) != 0) {
        result = objput_set_draw_callback(emb_projection_draw_callback);
        part = persistent->emblem->part;
        if (part == 0) {
            car_draw_body_emblem(car, 1.0f);
        } else {
            car_draw_emblem_part_placed(car, part, 1.0f);
        }
        mathutil_mtxA_from_mtx(local);
        objput_set_draw_callback(result);
    }
}

s32 emb_projection_can_draw_model(EmbProjection *projector) {
    Car *car;

    if (projector == 0) {
        return 0;
    }
    car = projector->car;
    if (car == 0) {
        return 0;
    }
    if ((BIT_TEST_MSB(car->flags, 5) != 0 && car->parts == 0)) {
        return 0;
    }
    if (car->emblem_models == 0) {
        return 0;
    }
    return 1;
}

void emb_projection_draw_preview(MachineEmblem *emblem, f32 draw_scale) {
    emb_projection_draw_preview_quad(emblem, draw_scale);
}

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
    Mtx34 inv_mtx, quad_mtx, light_mtx;
    GXColor color;
    f32 x0;
    f32 y0;
    f32 x1;
    f32 y1;

    size_x = emblem->size_x;
    size_y = emblem->size_y;
    right = size_x * draw_scale;
    left = (-size_x) * draw_scale;
    bottom = (-size_y) * draw_scale;
    top = size_y * draw_scale;
    gxutil_load_pos_nrm_mtxA();
    mathutil_mtxA_to_mtx(av_system_mathutil_data->scratchMtx);
    mathutil_mtxA_invert();
    mathutil_mtxA_to_mtx(inv_mtx.m);
    mathutil_mtxA_from_mtxB();
    mathutil_mtxA_mult_right(inv_mtx.m);
    gxutil_load_pos_nrm_mtxA();
    avline_set_blend(1, 1, 1, 0);
    depth_scale = emb_projection_lerp_depth(0.0f);
    mathutil_mtxA_from_mtx(inv_mtx.m);
    mathutil_mtxA_translate_z(-depth_scale);
    mathutil_mtxA_to_mtx(quad_mtx.m);
    mathutil_mtxA_from_mtxB();
    mathutil_mtxA_mult_right(quad_mtx.m);
    gxutil_load_pos_nrm_mtxA();
    {
        f32 h = 0.5f;
        C_MTXLightFrustum(light_mtx.m, bottom, top, left, right, emb_projection_near, h, h, h, h);
    }
    mathutil_mtxA_from_mtx(light_mtx.m);
    mathutil_mtxA_mult_right(av_system_mathutil_data->scratchMtx);
    mathutil_mtxA_translate_z(5.0f - depth_scale);
    GXInitTexObj(&emb_projection_current_view[0]->emblem_tex, emblem->image, 64, 64, GX_TF_RGB5A3, GX_CLAMP, GX_CLAMP, 0);
    GXInitTexObjLOD(&emb_projection_current_view[0]->emblem_tex, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, 0, 0, GX_ANISO_1);
    gxutil_draw_noop();
    gxutil_set_vtx_desc_direct(GX_VA_BIT(GX_VA_POS) | GX_VA_BIT(GX_VA_TEX0));
    set_grey(&color);
    gx_cache_set_num_chans(1);
    gx_cache_set_chan_ctrl(GX_COLOR0A0, 0, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_CLAMP, GX_AF_NONE);
    GXSetTevColor(GX_TEVREG0, color);
    gx_cache_set_z_mode(1, GX_ALWAYS, 0);
    gx_cache_set_blend_mode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    gxutil_set_fog_enable(0);
    gx_cache_set_cull_mode(GX_CULL_BACK);
    gx_cache_load_tex_obj(&emb_projection_current_view[0]->emblem_tex, GX_TEXMAP0);
    GXLoadTexMtxImm(av_system_mathutil_data->mtxA, GX_TEXMTX0, GX_MTX3x4);
    gx_cache_set_num_tex_gens(1);
    gx_cache_set_tex_coord_gen2(GX_TEXCOORD0, GX_TG_MTX3x4, GX_TG_POS, GX_TEXMTX0, 0, GX_PTIDENTITY);
    gx_cache_set_num_tev_stages(1);
    gx_cache_set_num_ind_stages(0);
    gx_cache_set_tev_direct(GX_TEVSTAGE0);
    gx_cache_set_tev_swap_mode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP0);
    gx_cache_set_tev_order(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    gx_cache_set_tev_color_in(GX_TEVSTAGE0, GX_CC_C0, GX_CC_TEXC, GX_CC_A0, GX_CC_ZERO);
    gx_cache_set_tev_color_op(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
    gx_cache_set_tev_alpha_in(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_A0, GX_CA_ZERO);
    gx_cache_set_tev_alpha_op(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
    depth_scale = emb_projection_lerp_depth(depth_scale) / emb_projection_near;
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    x0 = depth_scale * left;
    y0 = depth_scale * top;
    x1 = depth_scale * right;
    y1 = depth_scale * bottom;
    GXPosition3f32(x0, y1, 0.0f);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(x0, y0, 0.0f);
    GXTexCoord2f32(0.0f, 1.0f);
    GXPosition3f32(x1, y0, 0.0f);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(x1, y1, 0.0f);
    GXTexCoord2f32(1.0f, 0.0f);
}

u8 emb_projection_setup_machine(MachineRecord *src, EmbProjection *ctx) {
    u8 i;
    u8 j;
    Car *car;
    GXTexObj *texobj;
    Vec3 target;
    Vec3 eye;

    car = ctx->car;
    if (src == NULL) {
        return 0;
    }
    if (ctx == NULL) {
        return 0;
    }
    if (car == NULL) {
        return 0;
    }
    if (car->flags & CAR_FLAG_CUSTOM) {
        for (j = 0; j < 3; j++) {
            if (car->parts == 0) {
                return 0;
            }
            if (car->parts[j].lods[car->lod] == 0) {
                return 0;
            }
        }
    } else {
        if (car->lods[car->lod].info == 0) {
            return 0;
        }
    }

    for (i = 0; i < ctx->count; i++) {
        if (!(src->emblems[i].flags & EMBLEM_IN_USE)) {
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
            mathutil_mtxA_to_mtx(ctx->views[i].view_mtx.m);
            texobj = &ctx->views[i].emblem_tex;
            GXInitTexObj(texobj, ctx->views[i].emblem->image, 0x40, 0x40, GX_TF_RGB5A3, GX_CLAMP, GX_CLAMP, 0);
            GXInitTexObjLOD(texobj, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, 0, 0, GX_ANISO_1);
        }
    }

    for (i = 0; i < ctx->count; i++) {
        MachineEmblem *tex;
        if (ctx->render == 0) {
            break;
        }
        tex = ctx->views[i].emblem;
        if (tex != NULL && (tex->flags & EMBLEM_IN_USE)) {
            if (0.0f == tex->size_x || 0.0f == tex->size_y) {
                tex->flags &= ~EMBLEM_IN_USE;
            } else {
                emb_projection_draw_depth_map(ctx, &ctx->views[i]);
            }
        }
    }
    return 1;
}

s32 emb_projection_can_draw_car(EmbProjection *projector) {
    Car *car;
    CarBody *body;
    if (projector == 0) {
        return 0;
    }
    car = projector->car;
    if (car == 0) {
        return 0;
    }
    if (car->index >= 4) {
        return 0;
    }
    if (car->emblem_models == 0) {
        return 0;
    }
    if (car->lod == CARLOD_NODISP) {
        return 0;
    }
    if (BIT_TEST_MSB(car->flags, 5) && car->parts == 0) {
        return 0;
    }
    if ((car->flags & CAR_FLAG_DESTROYED) != 0) {
        return 0;
    }
    body = car->body;
    if (body != 0 && (body->flags2 & BODY2_WRECKED) != 0) {
        return 0;
    }
    return 1;
}

void emb_projection_draw_depth_part(EmbProjection *projector, EmbProjectionView *view) {
    Car *car;
    CarPart *car_parts;
    s8 lod;
    s16 part;
    Vec3 origin;
    void *cockpit;
    void *booster;
    if (projector != 0) {
        car = projector->car;
        lod = (s8)car->lod;
        if ((car->flags & CAR_FLAG_CUSTOM) != 0) {
            cockpit = 0;
            booster = 0;
            {
                Vec3 zero = {0.0f, 0.0f, 0.0f};
                origin = zero;
            }
            part = view->emblem->part;
            car_parts = car->parts;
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
            part = view->emblem->part;
            if (part == 0) {
                car_draw_main_model(car, lod, 1.0f);
            } else if (car->kind == CAR_FSTING) {
                objput_draw_model(car->lods[lod].models[part]);
            } else if (car->kind == CAR_RAINP) {
                if (lod == 0) {
                    objput_draw_model(car->lods[lod].models[part + 2]);
                } else {
                    objput_draw_model(car->lods[lod].models[part]);
                }
            }
        }
    }
}

static inline void emb_projection_draw_emblem(s16 index, Car *racer, f32 value, s32 part, AvDrawCallback saved, s16 saved_lod) {
    if (index == 0) {
        car_draw_body_emblem(racer, value);
    } else if (racer->flags & CAR_FLAG_CUSTOM) {
        car_draw_emblem_part_placed(racer, part, value);
    } else {
        car_draw_emblem_part_animated(racer, part, value);
    }
    objput_set_dst_alpha(0, 0);
    objput_set_draw_callback(saved);
    racer->lod = saved_lod;
}

void emb_projection_draw_on_car(EmbProjection *projector, EmbProjectionView *view) {
    s16 index;
    Car *racer;
    f32 value;
    AvDrawCallback saved;
    s16 saved_lod;
    s32 part;

    racer = projector->car;
    saved_lod = racer->lod;
    if (saved_lod == 3) {
        racer->lod = CARLOD_MLOW;
    }
    if (view->emblem == NULL) {
        return;
    }
    index = view->emblem->part;
    if (racer->body == NULL) {
        value = 0.5f;
    } else {
        value = view->car_alpha = car_get_alpha(racer);
        if (value <= 0.7f) {
            return;
        }
    }
    saved = objput_set_draw_callback(emb_projection_draw_callback);
    part = index;
    objput_set_dst_alpha(1, 0xFF);
    if (racer->body != NULL) {
        mathutil_mtxA_from_mtxB_mult_right(racer->body->mtx);
    } else {
        mathutil_mtxA_from_mtxB();
    }
    emb_projection_draw_emblem(index, racer, value, part, saved, saved_lod);
}

void emb_projection_draw_part(EmbProjection *projector, EmbProjectionView *view) {
    s16 index;
    Mtx mtx;
    s32 part;
    Car *racer;
    AvDrawCallback saved;
    s16 saved_lod;
    f32 value;

    mathutil_mtxA_to_mtx(mtx);
    racer = projector->car;
    saved_lod = racer->lod;
    if (saved_lod == 3) {
        racer->lod = CARLOD_MLOW;
    }
    if (view->emblem != NULL) {
        index = view->emblem->part;
        if (racer->body == NULL) {
            value = 0.5f;
        } else {
            value = 1.0f;
        }
        saved = objput_set_draw_callback(emb_projection_draw_callback);
        part = index;
        objput_set_dst_alpha(1, 0xFF);
        emb_projection_draw_emblem(index, racer, value, part, saved, saved_lod);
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
static inline void cas_draw_inner(EmbProjection *ref, EmbProjectionView *ctx) {
    Mtx inner;
    Car *car;
    AvDrawCallback prev;
    s16 part;
    s16 saved;
    f32 alpha;
    mathutil_mtxA_to_mtx(inner);
    car = ref->car;
    saved = car->lod;
    if (saved == CARLOD_LOW) { car->lod = CARLOD_MLOW; }
    if (ctx->emblem != NULL) {
        part = ctx->emblem->part;
        alpha = (car->body == 0) ? 0.5f : 1.0f;
        prev = objput_set_draw_callback(emb_projection_draw_callback);
        objput_set_dst_alpha(1, 0xff);
        if (part == 0) {
            car_draw_body_emblem(car, alpha);
        } else if (car->flags & 0x4000000) {
            car_draw_emblem_part_placed(car, part, alpha);
        } else {
            car_draw_emblem_part_animated(car, part, alpha);
        }
        objput_set_dst_alpha(0, 0);
        objput_set_draw_callback(prev);
        car->lod = saved;
    };
    mathutil_mtxA_from_mtx(inner);
}
static inline void emb_projection_draw_part_on_own_body(EmbProjection *ref, EmbProjectionView *ctx) {
    Mtx outer;
    mathutil_mtxA_to_mtx(outer);
    gxutil_load_pos_nrm_mtxA();
    cas_draw_inner(ref, ctx);
    gxutil_load_pos_nrm_mtxA();
    mathutil_mtxA_from_mtx(outer);
}
static inline void emb_projection_draw_part_unplaced(EmbProjection *ref, EmbProjectionView *ctx) {
    Car *car;
    AvDrawCallback prev;
    s16 part;
    s16 saved;
    f32 alpha;
    car = ref->car;
    saved = car->lod;
    if (saved == CARLOD_LOW) { car->lod = CARLOD_MLOW; }
    if (ctx->emblem != NULL) {
        part = ctx->emblem->part;
        alpha = (car->body == 0) ? 0.5f : 1.0f;
        prev = objput_set_draw_callback(emb_projection_draw_callback);
        objput_set_dst_alpha(1, 0xff);
        if (part == 0) {
            car_draw_body_emblem(car, alpha);
        } else if (car->flags & 0x4000000) {
            car_draw_emblem_part(car, part, alpha);
        } else {
            car_draw_emblem_part_animated(car, part, alpha);
        }
        objput_set_dst_alpha(0, 0);
        objput_set_draw_callback(prev);
        car->lod = saved;
    };
}
static inline void emb_projection_draw_part_on_selected_body(EmbProjection *ref, EmbProjectionView *ctx) {
    Mtx buf;
    Vec3 *res;
    s16 part;
    res = NULL;
    mathutil_mtxA_to_mtx(buf);
    part = ctx->emblem->part;
    if (part != 0) {
        if (part == 1) {
            res = parts_get_cockpit_point(emb_projection_customize_table[emb_projection_customize_parts->id]);
        } else if (part == 2) {
            res = parts_get_booster_point(emb_projection_customize_table[emb_projection_customize_parts->id]);
        }
        mathutil_mtxA_translate(res);
    }
    gxutil_load_pos_nrm_mtxA();
    emb_projection_draw_part_unplaced(ref, ctx);
    mathutil_mtxA_from_mtx(buf);
}
void emb_projection_draw_customize_part(EmbProjection *ref, EmbProjectionView *ctx) {
    Car *car;
    CarPart *tbl;
    MachinePart *sel;
    s16 idx;
    s32 b;
    s32 a;
    car = ref->car;
    if (car == NULL || car->emblem_models == 0 || (tbl = car->parts) == NULL || emb_projection_customize_table == NULL ||
        (sel = emb_projection_customize_parts) == NULL) {
        return;
    }
    a = tbl[0].index;
    b = sel[0].id;
    if (a == b && tbl[1].index == sel[1].id && tbl[2].index == sel[2].id && emb_projection_customize_show_all == 0) {
        if (emb_projection_customize_category == ctx->emblem->part) {
            emb_projection_draw_part_on_own_body(ref, ctx);
        }
    } else if (emb_projection_customize_show_all != 0) {
        idx = ctx->emblem->part;
        if (tbl[idx].index == sel[idx].id) {
            emb_projection_draw_part_on_selected_body(ref, ctx);
        }
    } else {
        idx = ctx->emblem->part;
        if (emb_projection_customize_category == idx && tbl[idx].index == sel[idx].id) {
            if (a != b) {
                emb_projection_draw_part_on_selected_body(ref, ctx);
            } else {
                emb_projection_draw_part_on_own_body(ref, ctx);
            }
        }
    }
}

void emb_projection_set_customize_selection(u8 category, MachineParts *part_models, MachinePart *selected_parts, u8 show_all) {
    emb_projection_customize_show_all = show_all;
    emb_projection_customize_category = category;
    emb_projection_customize_parts = selected_parts;
    emb_projection_customize_table = part_models;
}

/* LOST CODE (docs/LOST_CODE.md): the function that used these numbers is gone. Nothing shows what it did.
 * STRIPPED-FUNCTION STAND-IN, not original code. Stub for a function retail stripped: it creates the unread literals of .rodata
 * 0x7660..0x7688 in retail order (strip_allow.txt). */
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
 * STRIPPED-FUNCTION STAND-IN, not original code. Stub for a function retail stripped: it creates the unread literals of .rodata
 * 0x7688..0x76A8 in retail order (strip_allow.txt). */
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
