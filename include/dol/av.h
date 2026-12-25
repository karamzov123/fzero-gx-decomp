#ifndef DOL_AV_H
#define DOL_AV_H

#include "dolphin/dvd.h"
#include "dol/av_material.h"
#include "dol/gx_state_cache.h"
#include "game/vec3.h"
#include "dol/mathutil.h"
#include "dol/mathutil_quat.h"
#include "dol/av_model.h"
#include "dol/av_model_archive.h"
#include "types.h"

typedef struct AvTextureSwap {
    u16 key;
    u16 value;
} AvTextureSwap;

/* dol/av/avcopy.c */
void av_copy_init(void);
void av_copy_memcpy_lc(u8 *dst, u8 *src, u32 nBytes);
void *av_copy_memset_lc(void *dest, s32 fill_byte, u32 size);
void av_copy_memcpy_words(u8 *dst, u8 *src, s32 len);
/* dol/av/avdisp.c */
void av_disp_init(void);
void av_disp_clear_mtx_buffers(void);
void av_disp_set_alpha(f32 alpha);
void *av_disp_get_effective_vertices(AvModel *model);
void *av_disp_get_effective_header(AvModel *model);
void av_disp_set_cull_flip(s32 flip);
u32 av_disp_calc_vtx_num(AvModelArchive *archive);
void av_disp_setup_first_material(AvModel *model);
void av_disp_draw_model_geometry(AvModel *model);
void av_disp_draw_model(AvModel *model);
void av_disp_draw_model_opaque(AvModel *model);
void av_disp_draw_model_translucent(AvModel *model);
/* dol/av/avframe.c */
void av_frame_init(void);
void av_frame_begin(void);
s32 av_frame_wait_draw_done(void);
void av_frame_show_buffer(void);
void av_frame_set_buffer_hold(s32 value);
u32 av_frame_get_fifo_used(void);
void av_frame_set_retrace_interval(s32 interval);
u16 av_frame_set_draw_sync(void);
/* dol/av/avload.c */
void av_load_free_model_archive(AvModelArchive *archive);
AvModel *av_load_find_model(AvModelArchive *archive, const char *name);
/* dol/av/avmaterial.c */
void av_material_set_tex_mtx(s32 index, void *matrix);
void av_material_set_blend_override(s32 source, s32 dest);
void av_material_reset_blend_override(void);
AvMaterialCallback av_material_set_callback(AvMaterialCallback callback);
AvDrawCallback av_disp_set_draw_callback(AvDrawCallback callback);
void av_material_set_mul_color(f32 r, f32 g, f32 b, f32 a);
void av_material_set_mul_color_u8(GXStateColor *color);
void av_material_set_add_color(f32 r, f32 g, f32 b, f32 a);
void av_material_set_add_color_u8(GXStateColor *color);
void av_material_set_ambient_color(f32 r, f32 g, f32 b);
s32 av_material_set_light_mask(s32 lights);
void av_material_set_specular_attn(s32 enable);
void av_material_set_specular_light_dir(Vec3 *direction);
void av_material_set_specular_scale(f32 r, f32 g, f32 b);
void av_material_set_texture_enable(s32 enable);
void av_material_init(void);
void av_material_begin_model(AvModel *model, AvMaterial *material);
void av_material_setup(AvMaterial *material, AvTexture *textures);
void av_material_load_sphere_map_mtxs(void);
/* dol/av/avsupport.c */
void *av_support_default_alloc(u32 size);
void av_support_default_free(void *ptr);
DVDFileInfo *av_support_default_get_handle(void);
BOOL av_support_default_open(const char *path, DVDFileInfo *file);
u32 av_support_default_get_size(DVDFileInfo *file);
s32 av_support_default_read(DVDFileInfo *file, void *buffer, s32 length, s32 offset);
BOOL av_support_default_close(DVDFileInfo *file);
void av_support_default_after_close(DVDFileInfo *file);
/* dol/av/avsystem.c */
void av_system_init_lc(s32 useLC);
u8 *av_system_alloc_lc_blocks(u32 block_count);
s32 av_system_count_free_lc_blocks(void);
void av_system_init_arena(void);
void av_system_set_render_mode(s32 progressive);
void av_system_set_deflicker(s32 enable);
void av_system_set_single_frame_buffer(u32 enable);
void av_system_init_gx(u32 use_second_fifo, u32 fifo_size, u32 use_dst_alpha);
void av_system_init_mtx_stack(u32 count, s32 locked);
/* dol/av/boot_picture.c */
void boot_picture_show(void);
s32 boot_picture_busy_wait(void);
/* dol/av/game_main.c */
/* dol/av/game_main_disc.c */
s32 disc_read_sync(DVDFileInfo *fileInfo, void *buffer, s32 length, s32 offset);
void disc_error_init(void);
void disc_error_check(void);
void disc_error_set_poll_callback(void (*callback)(void));
void disc_error_set_skip_callback(s32 (*callback)(void));
int disc_error_is_in_poll_callback(void);
/* dol/av/gxutil.c */
void gxutil_init(void);
void gxutil_set_fog(s32 type, f32 start, f32 end);
void gxutil_set_fog_color(GXStateColor color);
void gxutil_set_material_fog_enable(s32 enable);
void gxutil_set_perspective(f32 fovy, f32 aspect, f32 near_z, f32 far_z);
void gxutil_save_projection(void);
void gxutil_restore_projection(void);
void gxutil_begin_display_list(void *list, u32 size);
u32 gxutil_end_display_list(void);
void gxutil_reset_vtx_desc_cache(void);
u32 gxutil_get_vertex_size(u32 mask, s32 packed);
void gxutil_load_pos_nrm_mtx(void *matrix, s32 id);
void gxutil_set_mat_color0(GXColor color);
void gxutil_set_amb_color0(GXColor color);
void gxutil_set_vtx_attr_fmt(u32 format, s32 attr, s32 count, s32 type, u8 fractionalBits);
/* dol/av/mathutil_vec.c */
s32 mathutil_str_equal(const char *a, const char *b);
s32 mathutil_strn_equal(const char *a, const char *b, s32 n);
/* dol/av/mmu.c */
void mmu_init(void);
void mmu_map_range(u32 ea, uintptr_t pa, u32 size, u32 write_through, u32 cache_inhibit, u32 pp);
void mmu_set_write_protect(uintptr_t start_ea, u32 size, u32 protect);

/* dol/av/avdisp.c */
Mtx **av_disp_alloc_mtx_buffers(u32 count, s32 useArena);
/* dol/av/avload.c */
void av_load_init_tex_obj(AvTexture *layer, AvTextureFileEntry *tex, struct AvTextureList *textures);
/* dol/av/avsupport.c */
void av_support_init_layer_texture(AvTexture *layer, struct AvTextureList *textures);
/* dol/av/avsystem.c */
extern u32 av_system_flags;
extern uintptr_t av_system_extra_mem_top;
extern u32 av_system_fifo_size;
extern uintptr_t av_system_extra_mem_bottom;
/* dol/av/game_main.c */
extern u8 game_reset_saved_data[4];
extern u32 savedEuRgb60Mode;
/* dol/av/game_main_disc.c */
void disc_error_set_poll_callback(void (*callback)(void));
/* dol/av/mathutil_vec.c */
void mathutil_mtxA_nlerp_rotation(f32 t, f32 (*mtx)[4]);

/* dol/av/avload.c */
void av_load_init_archive_textures(AvModelArchive *archive, struct AvTextureList *textures);
/* dol/av/game_main_disc.c */
void disc_error_set_poll_callback(void (*callback)(void));

/* dol/av/game_main_disc.c */
void disc_error_set_poll_callback(void (*callback)(void));

/* dol/av/avdisp.c */
Mtx *av_disp_reset_model_mtxs(AvModel *model, Mtx **table);
/* dol/av/game_main_disc.c */
void disc_error_set_poll_callback(void (*callback)(void));

/* dol/av/game_main_disc.c */
void disc_error_set_poll_callback(void (*callback)(void));
/* dol/av/mathutil_vec.c */
void mathutil_mtx_nlerp_rotation(f32 t, f32 (*from_rows)[4], f32 (*to_rows)[4], f32 (*out)[4]);

/* dol/av/avdisp.c */
Mtx **av_disp_get_mtx_table(void);
/* dol/av/game_main_disc.c */
void disc_error_set_poll_callback(void (*callback)(void));

/* dol/av/avload.c */
void av_load_free_texture_list(struct AvTextureList *list);
void av_load_init_external_textures(AvModelArchive *archive, struct AvTextureList *textures, AvTextureSwap *swaps);
/* dol/av/gxutil.c */
extern f32 gxutil_projection[7];

#endif
