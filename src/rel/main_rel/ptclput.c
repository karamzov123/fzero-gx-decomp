#include "types.h"
#include "ppc_intrinsics.h"
#include "game/scene_models.h"
#include "dolphin/gx/GXFunc.h"
#include "dol/gxutil.h"
#include "dol/mathutil.h"
#include "dol/mem_util.h"
#include "rel/main_rel/heap.h"
#include "version.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/ptclput.h"
#include "psvec.h"
#include "rel/main_rel/background.h"
#include "dol/av_model.h"
#include "dolphin/hw_regs.h"




#define PTCLPUT_MAX 256

BackgroundQuad *ptclput_pair_quads;
AvModel *ptclput_pair_materials;
BgSprite *ptclput_entries;
u16 ptclput_pair_count;
u16 ptclput_entry_count;

#include "mathutil_data.h"
extern void mathutil_mtxA_set_3x3_identity(void);
extern void mathutil_mtxA_from_scale_uniform(f32);

/* fzgx:begin ptclput_init */
void ptclput_init(void) {

    ptclput_pair_quads = alloc_from_heap(__OSCurrHeap, PTCLPUT_MAX * sizeof(*ptclput_pair_quads), "ptclput.c", 0x4c1);
    ptclput_pair_materials = alloc_from_heap(__OSCurrHeap, PTCLPUT_MAX * sizeof(*ptclput_pair_materials), "ptclput.c", 0x4c2);
    ptclput_entries = alloc_from_heap(__OSCurrHeap, PTCLPUT_MAX * sizeof(*ptclput_entries), "ptclput.c", 0x4c3);
}
/* fzgx:end ptclput_init */

/* fzgx:begin ptclput_free */

void ptclput_free(void) {
    alloc_free_to_heap(__OSCurrHeap, ptclput_pair_quads, "ptclput.c", 1226);
    alloc_free_to_heap(__OSCurrHeap, ptclput_pair_materials, "ptclput.c", 1227);
    alloc_free_to_heap(__OSCurrHeap, ptclput_entries, "ptclput.c", 1228);
}
/* fzgx:end ptclput_free */

/* fzgx:begin ptclput_reset */
void ptclput_reset(void) {
    ptclput_pair_count = 0;
    ptclput_entry_count = 0;
}
/* fzgx:end ptclput_reset */

/* fzgx:begin ptclput_add_quad */
int ptclput_add_quad(const BackgroundQuad *quad, const AvModel *model) {
    if (ptclput_pair_count == PTCLPUT_MAX) {
        return 0;
    }
    mem_util_copy(&ptclput_pair_quads[ptclput_pair_count], quad, sizeof(*quad));
    mem_util_copy(&ptclput_pair_materials[ptclput_pair_count], model, sizeof(*model));
    ptclput_pair_count = ptclput_pair_count + 1;
    return 1;
}
/* fzgx:end ptclput_add_quad */

/* fzgx:begin ptclput_add_sprite */
s32 ptclput_add_sprite(BgSprite *sprite) {
    if (ptclput_entry_count == PTCLPUT_MAX) {
        return 0;
    }
    ptclput_entries[ptclput_entry_count] = *sprite;
    ptclput_entry_count++;
    return 1;
}
/* fzgx:end ptclput_add_sprite */

/* fzgx:begin ptclput_draw */

void ptclput_draw(void) {
    s32 i;
    AvModel *model;
    f32 radius;
    f32 len;
    Vec3 v;
    BgSprite e;
    f32 m[3][4];

    gx_cache_set_num_chans(0);
    gx_cache_set_cull_mode(0);
    gx_cache_set_tex_coord_gen2(0, 1, 4, 60, 0, 125);
    gx_cache_set_tev_order(0, 0, 0, 255);
    gx_cache_set_tev_swap_mode(0, 0, 0);
    gx_cache_set_tev_kcolor_sel(0, 12);
    gx_cache_set_tev_kalpha_sel(0, 28);
    gx_cache_set_tev_direct(0);
    gx_cache_set_tev_color_in(0, 15, 14, 8, 15);
    gx_cache_set_tev_color_op(0, 0, 0, 0, 1, 0);
    gx_cache_set_tev_alpha_in(0, 7, 6, 4, 7);
    gx_cache_set_tev_alpha_op(0, 0, 0, 0, 1, 0);
    gx_cache_set_num_tev_stages(1);
    gx_cache_set_num_tex_gens(1);
    gx_cache_set_z_mode(1, 3, 0);
    gxutil_set_fog_enable(0);
    gx_cache_set_blend_mode(1, 1, 1, 0);
    mathutil_mtxA_from_identity();
    GXLoadPosMtxImm(av_system_mathutil_data->mtxA, 0);
    gxutil_draw_noop();
    gxutil_set_vtx_desc_direct(0x2200);
    for (i = 0; i < ptclput_pair_count; i++) {
        gx_cache_load_tex_obj(ptclput_pair_materials[i].textureObjects, 0);
        bg_draw_quad_nostate(&ptclput_pair_quads[i]);
    }
    ptclput_pair_count = 0;

    gx_cache_set_num_chans(0);
    gx_cache_set_cull_mode(0);
    gx_cache_set_tex_coord_gen2(0, 1, 4, 60, 0, 125);
    gx_cache_set_tev_order(0, 0, 0, 255);
    gx_cache_set_tev_swap_mode(0, 0, 0);
    gx_cache_set_tev_kcolor_sel(0, 12);
    gx_cache_set_tev_kalpha_sel(0, 28);
    gx_cache_set_tev_direct(0);
    gx_cache_set_tev_color_in(0, 15, 15, 15, 14);
    gx_cache_set_tev_color_op(0, 0, 0, 0, 1, 0);
    gx_cache_set_tev_alpha_in(0, 7, 6, 4, 7);
    gx_cache_set_tev_alpha_op(0, 0, 0, 0, 1, 0);
    gx_cache_set_num_tev_stages(1);
    gx_cache_set_num_tex_gens(1);
    gx_cache_set_z_mode(1, 3, 0);
    gxutil_set_fog_enable(0);
    gx_cache_set_blend_mode(1, 4, 1, 0);
    if (ptclput_entry_count != 0) {
        model = (AvModel *)effect_models->entries[EFFECT_MODEL_20].model;
        gx_cache_load_tex_obj(model->textureObjects, 0);
    }
    for (i = 0; i < ptclput_entry_count; i++) {
        e = ptclput_entries[i];
        radius = e.size;
        mathutil_mtxA_from_mtxB_translate(&e);
        mathutil_mtxA_set_3x3_identity();
        /* translation column of the current matrix in the locked cache */
        psvec_set(&v, mathutilData->mtxA[2][3], mathutilData->mtxA[1][3], mathutilData->mtxA[0][3]);
        len = v.x * v.x;
        len = PPC_FMADDS(v.y, v.y, len);
        len = PPC_FMADDS(v.z, v.z, len);
        len = mathutil_sqrt(len);
        if (len > 0.1f + radius) {
            mathutil_mtxA_to_mtx(m);
            mathutil_mtxA_from_scale_uniform((len - radius) / len);
            mathutil_mtxA_mult_right(m);
        }
        e.pos = model->center;
        e.size = 0.70710677f * radius;
        bg_draw_sprite_nostate(&e);
    }
    ptclput_entry_count = 0;
}
/* fzgx:end ptclput_draw */

