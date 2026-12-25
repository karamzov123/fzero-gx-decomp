#ifndef REL_MAIN_REL_MOTASGLIST_B_API_H
#define REL_MAIN_REL_MOTASGLIST_B_API_H

#include "types.h"
#include "game/skeleton.h"
#include "game/vec3.h"

/* rel/main_rel/motasglist_b.c */
void skl_blend_to_motion(Skeleton *skeleton, const MotionRange *range, u32 motion, u16 blend, u32 flags);
void skl_aim_joint_at(Skeleton *skeleton, u32 index, Vec3 *target);

void skl_set_mtxA_rot_from_x_axis(Vec3 *dir);

#endif
