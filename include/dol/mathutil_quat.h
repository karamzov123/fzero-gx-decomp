#ifndef DOL_MATHUTIL_QUAT_H
#define DOL_MATHUTIL_QUAT_H

#include "game/quat.h"
#include "game/vec3.h"

/* dol/av/mathutil.c */
void mathutil_mtxA_from_quat(Quat *quat);
void mathutil_quat_mult(Quat *out, Quat *a, Quat *b);
/* dol/av/mathutil_quat.c */
void mathutil_mtxA_to_quat(Quat *quat);
void mathutil_quat_from_axis_angle(Quat *quat, Vec3 *axis, s32 angle);
void mathutil_quat_normalize(Quat *quat);
void mathutil_quat_from_two_vecs(Quat *quat, Vec3 *from, Vec3 *to);
void mathutil_quat_slerp(Quat *dest, Quat *from, Quat *to, f32 t);

#endif
