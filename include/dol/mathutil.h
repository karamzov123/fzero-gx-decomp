#ifndef DOL_MATHUTIL_H
#define DOL_MATHUTIL_H

/* Out-of-line Amusement Vision mathutil matrix/vector/scalar API (dol/av/mathutil.c). */
#include "types.h"
#include "game/vec3.h"

f32 mathutil_sqrt(f32 x);
f32 mathutil_tan(s32 angle);
f32 mathutil_vec_normalize_len(Vec3 *vec);
f32 mathutil_vec_cos_between_unchecked(const Vec3 *a, const Vec3 *b);
void mathutil_mtxA_from_identity(void);
void mathutil_mtx_from_identity(void *mtx);
void mathutil_mtxA_from_translate(const Vec3 *vec);
void mathutil_mtxA_from_translate_xyz(f32 x, f32 y, f32 z);
void mathutil_mtxA_from_mtxB_translate(const Vec3 *vec);
void mathutil_mtxA_push(void);
void mathutil_mtxA_pop(void);
void mathutil_mtxA_to_mtx(void *mtx);
void mathutil_mtxA_from_mtx(void *mtx);
void mathutil_mtxA_peek(void);
void mathutil_mtx_stack_drop(void);
void mathutil_mtxA_set_3x3(void *mtx);
void mathutil_mtxA_from_mtxB();
void mathutil_mtxA_to_mtxB(void);
void mathutil_mtx_copy(void *a, void *b);
void mathutil_mtxA_mult_right(void *mtx);
void mathutil_mtxA_from_mtxB_mult_right(void *mtx);
void mathutil_mtxA_translate(const Vec3 *vec);
void mathutil_mtxA_translate_xyz(f32 x, f32 y, f32 z);
void mathutil_mtxA_translate_neg(const Vec3 *vec);
void mathutil_mtxA_scale(const Vec3 *vec);
void mathutil_mtxA_scale_uniform(f32 s);
void mathutil_mtxA_scale_xyz(f32 x, f32 y, f32 z);
void mathutil_mtxA_tf_point(const Vec3 *src, Vec3 *dst);
void mathutil_mtxA_tf_vec(const Vec3 *src, Vec3 *dst);
void mathutil_mtxA_tf_vec_xyz(Vec3 *out, f32 x, f32 y, f32 z);
void mathutil_mtxA_rigid_inv_tf_point(const Vec3 *src, Vec3 *dst);

void mathutil_init(void);
f32 mathutil_rsqrt(f32 x);
f32 mathutil_rsqrt_and_sqrt(f32 x, f32 *root);
f32 mathutil_vec_cos_between(const Vec3 *a, const Vec3 *b);
void mathutil_vec_lerp(const Vec3 *a, const Vec3 *b, Vec3 *out, f32 t);
void mathutil_vec_set_len(f32 length, const Vec3 *src, Vec3 *dst);
void mathutil_mtxA_set_3x3_identity(void);
void mathutil_mtxA_from_scale_xyz(f32 x, f32 y, f32 z);
void mathutil_mtxA_from_scale_uniform(f32 s);
void mathutil_mtxA_from_rotate_x_s_c(f32 s, f32 c);
void mathutil_mtxA_from_rotate_y_s_c(f32 s, f32 c);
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
void mathutil_mtxA_tf_point_xyz(Vec3 *out, f32 x, f32 y, f32 z);
void mathutil_mtxA_rigid_inv_tf_vec_xyz(Vec3 *out, f32 x, f32 y, f32 z);
void mathutil_mtxA_rigid_inv_tf_vec(const Vec3 *src, Vec3 *dst);
void mathutil_mtxA_rigid_inv_tf_origin(Vec3 *out);
void mathutil_mtxA_rotate_x_s_c(f32 s, f32 c);
void mathutil_mtxA_rotate_z_s_c(f32 s, f32 c);
/* dol/av/mathutil_vec.c */
void mathutil_calc_look_at_euler(Vec3 *from, Vec3 *target, s16 *rot);
void mathutil_calc_look_at_pitch_yaw(Vec3 *from, Vec3 *target, s16 *pitch, s16 *yaw);
void mathutil_vec_to_euler(const Vec3 *input, s16 *output);
void mathutil_vec_to_pitch_yaw(Vec3 *vec, s16 *pitch, s16 *yaw);
f32 mathutil_euler_to_vec(s16 *rot, f32 length, Vec3 *vec);
void mathutil_mtxA_from_view_look_at_roll(Vec3 *eye, Vec3 *target, s16 roll);
void mathutil_mtxA_from_view_look_at(Vec3 *eye, Vec3 *target);
void mathutil_mtxA_from_view_look_at_up(Vec3 *eye, Vec3 *up_vec, Vec3 *target);
void mathutil_mtxA_to_yaw_pitch_roll(s16 *yaw, s16 *pitch, s16 *roll);
void mathutil_mtxA_to_euler_yxz(s16 *rot);
void mathutil_mtxA_to_roll_yaw_pitch(s16 *roll, s16 *yaw, s16 *pitch);
f32 mathutil_set_screen_size(f32 width, f32 height);
void mathutil_mtxA_project_to_screen(const Vec3 *point, Vec3 *screen_pos, f32 perspective_tan);
void mathutil_mtxA_project_to_ndc(const Vec3 *point, Vec3 *ndc_pos, f32 perspective_tan);
void mathutil_mtx_slerp_rotation(f32 t, f32 (*from_mtx)[4], f32 (*to_mtx)[4], f32 (*out)[4]);
s32 mathutil_str_equal(const char *a, const char *b);
s32 mathutil_strn_equal(const char *a, const char *b, s32 n);

#endif
