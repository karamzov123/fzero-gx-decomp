#ifndef DOL_GXUTIL_H
#define DOL_GXUTIL_H

/* Cached GX state setters and helpers defined in dol/av/gxcache.c and dol/av/gxutil.c. */
#include "types.h"

void gxutil_set_fog_enable(s32 enable);
void gxutil_set_vtx_desc_direct(u32 value);
void gxutil_draw_noop(void);
void gxutil_load_pos_nrm_mtxA(void);
void gx_cache_set_cull_mode(s32 mode);
void gx_cache_set_blend_mode(s32 type, s32 source, s32 dest, s32 op);
void gx_cache_set_tev_swap_mode(s32 stage, s32 ras, s32 tex);
void gx_cache_set_tev_color_in(s32 stage, s32 a, s32 b, s32 c, s32 d);
void gx_cache_set_tev_alpha_in(s32 stage, s32 a, s32 b, s32 c, s32 d);
void gx_cache_set_tev_color_op(s32 stage, s32 op, s32 bias, s32 scale, u8 clamp, s32 out);
void gx_cache_set_tev_alpha_op(s32 stage, s32 op, s32 bias, s32 scale, u8 clamp, s32 out);
void gx_cache_set_tev_op(s32 stage, s32 mode);
void gx_cache_set_tev_order(s32 stage, s32 coord, s32 map, s32 color);
void gx_cache_set_tev_kcolor_sel(s32 stage, s32 select);
void gx_cache_set_tev_kalpha_sel(s32 stage, s32 select);
void gx_cache_set_num_tev_stages(u8 count);
void gx_cache_load_tex_obj(void *object, s32 index);
void gx_cache_set_num_ind_stages(u8 count);
void gx_cache_set_tev_direct(s32 stage);
void gx_cache_set_scissor(u32 left, u32 top, u32 width, u32 height);
void gx_cache_set_tex_coord_gen2(u32 coord, s32 func, s32 source, u32 matrix, u8 normalize, u32 postMatrix);
void gx_cache_set_num_tex_gens(u8 count);
void gx_cache_set_num_chans(u8 count);
void gx_cache_set_chan_ctrl(u32 id, u8 enable, s32 ambient, s32 material, u32 lights, s32 diffuse, s32 attenuation);
void gx_cache_set_z_mode(u8 enable, s32 func, u8 update);

/* What GXSetProjectionv takes: the type, then the six values of the matrix that are not constant. */
typedef struct GxutilProjection {
    f32 type;
    f32 m00;
    f32 offset_x;
    f32 m11;
    f32 offset_y;
    f32 m22;
    f32 m23;
} GxutilProjection;

#endif
