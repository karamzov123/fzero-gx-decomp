#ifndef DOL_MATHUTIL_ANGLE_H
#define DOL_MATHUTIL_ANGLE_H

#include "types.h"

/* The functions of dol/av/mathutil.c and mathutil_vec.c that take or return an angle (0x10000 is a full turn). They
 * have their own header because some callers were compiled with 16-bit prototypes: those files declare them again
 * (docs/PLATFORM_BOUNDARY.md). */
f32 mathutil_sin(s32 angle);
void mathutil_sin_cos(s16 angle, f32 *sc);
void mathutil_sin_cos_split(s32 angle, f32 *s, f32 *c);
s32 mathutil_atan2(f32 y, f32 x);
s16 mathutil_atan(f32 x);
s16 mathutil_asin(f32 x);
s16 mathutil_acos(f32 x);
void mathutil_mtxA_rotate_x(s32 angle);
void mathutil_mtxA_rotate_y(s32 angle);
void mathutil_mtxA_rotate_z(s32 angle);
void mathutil_mtxA_from_rotate_x(s16 angle);
void mathutil_mtxA_from_rotate_y(s16 angle);
void mathutil_mtxA_from_rotate_z(s16 angle);
u16 mathutil_mtxA_get_z_axis_yaw(void);

#endif
