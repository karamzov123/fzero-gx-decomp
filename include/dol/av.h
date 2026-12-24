#ifndef DOL_AV_H
#define DOL_AV_H

#include "dolphin/dvd.h"
#include "dol/av_material.h"
#include "dol/gx_state_cache.h"
#include "game/vec3.h"
#include "dol/av_model.h"
#include "dol/av_model_archive.h"
#include "types.h"

/* dol/av/avcopy.c */
void av_copy_init(void);
void av_copy_memcpy_lc(u8 *dst, u8 *src, u32 nBytes);
void *av_copy_memset_lc(u8 *dest, u32 fill_byte, u32 size);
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
void av_frame_set_retrace_interval(u32 interval);
u16 av_frame_set_draw_sync(void);
/* dol/av/avload.c */
void av_load_free_model_archive(AvModelArchive *archive);
AvModel *av_load_find_model(AvModelArchive *archive, const char *name);
/* dol/av/avmaterial.c */
void av_material_set_tex_mtx(u32 index, void *matrix);
void av_material_set_blend_override(s32 source, s32 dest);
void av_material_reset_blend_override(void);
AvMaterialCallback av_material_set_callback(AvMaterialCallback callback);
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
void main(int argc, char **argv);
/* dol/av/game_main_disc.c */
s32 disc_read_sync(DVDFileInfo *fileInfo, void *buffer, s32 length, s32 offset);
void disc_error_init(void);
void disc_error_check(void);
void disc_error_set_poll_callback(void (*callback)(void));
void disc_error_set_skip_callback(s32 (*callback)(void));
int disc_error_is_in_poll_callback(void);
/* dol/av/gxutil.c */
void gxutil_init(void);
void gxutil_set_fog(f32 start, f32 end, s32 type);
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
void gxutil_set_mat_color0(GXStateColor color);
void gxutil_set_amb_color0(GXStateColor color);
void gxutil_set_vtx_attr_fmt(u32 format, s32 attr, s32 count, s32 type, u8 fractionalBits);
/* dol/av/mathutil.c */
void mathutil_init(void);
f32 mathutil_rsqrt(f32 x);
f32 mathutil_rsqrt_and_sqrt(f32 x, f32 *root);
f32 mathutil_sin(s32 angle);
void mathutil_sin_cos(s16 angle, f32 *sc);
void mathutil_sin_cos_split(s32 angle, f32 *s, f32 *c);
s32 mathutil_atan2(f32 y, f32 x);
s16 mathutil_atan(f32 x);
s16 mathutil_asin(f32 x);
s16 mathutil_acos(f32 x);
f32 mathutil_vec_cos_between(const f32 *a, const f32 *b);
void mathutil_vec_lerp(Vec3 *a, Vec3 *b, Vec3 *out, f32 t);
void mathutil_vec_set_len(const f32 *src, f32 *dst, f32 length);
void mathutil_mtxA_set_3x3_identity(void);
void mathutil_mtxA_from_scale_xyz(f32 x, f32 y, f32 z);
void mathutil_mtxA_from_scale_uniform(f32 s);
void mathutil_mtxA_from_rotate_x(s16 angle);
void mathutil_mtxA_from_rotate_x_s_c(f32 s, f32 c);
void mathutil_mtxA_from_rotate_y_s_c(f32 s, f32 c);
void mathutil_mtxA_from_rotate_y(s16 angle);
void mathutil_mtxA_from_rotate_z(s16 angle);
void mathutil_mtxA_set_3x3_rotate_y(s32 angle);
void mathutil_mtxA_set_3x3_rotate_z(s32 angle);
void mathutil_mtxA_from_mtxB_translate_xyz(f32 x, f32 y, f32 z);
void mathutil_mtxA_normalize_axes(void);
void *mathutil_mtxA_get_3x3(void *mtx);
void *mathutil_mtx_copy_3x3(void *src, void *dst);
void mathutil_mtxA_invert(void);
void mathutil_mtxA_rigid_invert(void);
void mathutil_mtx_mult(void *a, void *b, void *out);
void mathutil_mtxA_mult_left(void *mtx);
void mathutil_mtxA_translate_neg_xyz(f32 x, f32 y, f32 z);
void mathutil_mtxA_tf_point_xyz(void *out, f32 x, f32 y, f32 z);
void mathutil_mtxA_rigid_inv_tf_vec_xyz(void *out, f32 x, f32 y, f32 z);
void mathutil_mtxA_rigid_inv_tf_origin(void *out);
void mathutil_mtxA_rotate_x(s32 angle);
void mathutil_mtxA_rotate_x_s_c(f32 s, f32 c);
void mathutil_mtxA_rotate_y(s32 angle);
void mathutil_mtxA_rotate_z(s32 angle);
void mathutil_mtxA_rotate_z_s_c(f32 s, f32 c);
void mathutil_mtxA_from_quat(void *quat);
void mathutil_quat_mult(f32 *out, f32 *a, f32 *b);
/* dol/av/mathutil_quat.c */
void mathutil_mtxA_to_quat(f32 *quat);
void mathutil_quat_from_two_vecs(f32 *quat, Vec3 *from, Vec3 *to);
/* dol/av/mathutil_vec.c */
void mathutil_calc_look_at_euler(Vec3 *from, Vec3 *target, s16 *rot);
void mathutil_calc_look_at_pitch_yaw(Vec3 *from, Vec3 *target, s16 *pitch, s16 *yaw);
void mathutil_vec_to_euler(const Vec3 *input, s16 *output);
void mathutil_vec_to_pitch_yaw(Vec3 *vec, s16 *pitch, s16 *yaw);
f32 mathutil_euler_to_vec(s16 *rot, f32 length, f32 *vec);
void mathutil_mtxA_from_view_look_at_roll(Vec3 *eye, Vec3 *target, s16 roll);
void mathutil_mtxA_from_view_look_at(Vec3 *eye, Vec3 *target);
void mathutil_mtxA_from_view_look_at_up(Vec3 *eye, Vec3 *up_vec, Vec3 *target);
u16 mathutil_mtxA_get_z_axis_yaw(void);
void mathutil_mtxA_to_yaw_pitch_roll(s16 *yaw, s16 *pitch, s16 *roll);
void mathutil_mtxA_to_euler_yxz(s16 *rot);
void mathutil_mtxA_to_roll_yaw_pitch(s16 *roll, s16 *yaw, s16 *pitch);
f32 mathutil_set_screen_size(f32 width, f32 height);
void mathutil_mtxA_project_to_screen(void *point, Vec3 *screen_pos, f32 perspective_tan);
void mathutil_mtxA_project_to_ndc(void *point, Vec3 *ndc_pos, f32 perspective_tan);
void mathutil_mtx_slerp_rotation(f32 t, f32 (*from_mtx)[4], f32 (*to_mtx)[4], f32 (*out)[4]);
s32 mathutil_str_equal(const char *a, const char *b);
s32 mathutil_strn_equal(const char *a, const char *b, s32 n);
/* dol/av/mmu.c */
void mmu_init(void);
void mmu_map_range(u32 ea, uintptr_t pa, u32 size, u32 write_through, u32 cache_inhibit, u32 pp);
void mmu_set_write_protect(uintptr_t start_ea, u32 size, u32 protect);

#endif
