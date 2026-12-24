#ifndef DOL_MATHUTIL_H
#define DOL_MATHUTIL_H

/* Out-of-line Amusement Vision mathutil matrix/vector/scalar API (dol/av/mathutil.c). */
#include "types.h"

f32 mathutil_sqrt(f32 x);
f32 mathutil_tan(s32 angle);
f32 mathutil_vec_normalize_len(void *vec);
f32 mathutil_vec_cos_between_unchecked(void *value, void *target);
void mathutil_mtxA_from_identity(void);
void mathutil_mtx_from_identity(void *mtx);
void mathutil_mtxA_from_translate(void *vec);
void mathutil_mtxA_from_translate_xyz(f32 x, f32 y, f32 z);
void mathutil_mtxA_from_mtxB_translate(void *vec);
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
void mathutil_mtxA_translate(void *vec);
void mathutil_mtxA_translate_xyz(f32 x, f32 y, f32 z);
void mathutil_mtxA_translate_neg(void *vec);
void mathutil_mtxA_scale(void *vec);
void mathutil_mtxA_scale_uniform(f32 s);
void mathutil_mtxA_scale_xyz(f32 x, f32 y, f32 z);
void mathutil_mtxA_tf_point(void *src, void *dst);
void mathutil_mtxA_tf_vec(void *src, void *dst);
void mathutil_mtxA_tf_vec_xyz(void *out, f32 x, f32 y, f32 z);
void mathutil_mtxA_rigid_inv_tf_point(void *a, void *b);

#endif
