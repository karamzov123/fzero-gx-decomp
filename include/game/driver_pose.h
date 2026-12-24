#ifndef GAME_DRIVER_POSE_H
#define GAME_DRIVER_POSE_H

#include "game/vec3.h"

/* A driver's default joint rotations and offsets, used when no skeleton is given; driver_calc_mtxA_from_pose applies
 * one joint at a time. The second member of a mirrored pair of joints uses the same values with x negated. */
typedef struct DriverPose {
    s16 root_rot_x;        /* 0x00 */
    s16 torso_rot_y;
    s16 head_rot_y;
    S16Vec3 upper_arm_rot;    /* 0x06 */
    S16Vec3 forearm_rot;    /* 0x0C */
    s16 waist_rot_y;
    S16Vec3 leg_rot;   /* 0x14 */
    f32 head_offset_y;
    f32 head_offset_z;
    Vec3 upper_arm_offset;      /* 0x24 */
    Vec3 forearm_offset;      /* 0x30 */
    Vec3 leg_offset;      /* 0x3C */
    Vec3 hand_pos;      /* 0x48 */
    f32 len1;
    f32 len2;
} DriverPose;         /* 0x5C */

extern DriverPose driver_poses[44]; /* by driver type */

#endif
