#ifndef GAME_DRIVER_POSE_H
#define GAME_DRIVER_POSE_H

#include "game/vec3.h"

/* A driver's default joint rotations and offsets, used when no skeleton is given; fn_1_A7F84 applies
 * one joint at a time. The second member of a mirrored pair of joints uses the same values with x negated. */
typedef struct DriverPose {
    s16 unk_0;        /* 0x00 */
    s16 unk_2;
    s16 unk_4;
    S16Vec3 unk_6;    /* 0x06 */
    S16Vec3 unk_C;    /* 0x0C */
    s16 unk_12;
    S16Vec3 unk_14;   /* 0x14 */
    f32 unk_1C;
    f32 unk_20;
    Vec3 unk_24;      /* 0x24 */
    Vec3 unk_30;      /* 0x30 */
    Vec3 unk_3C;      /* 0x3C */
    Vec3 unk_48;      /* 0x48 */
    f32 unk_54;
    f32 unk_58;
} DriverPose;         /* 0x5C */

extern DriverPose lbl_1_data_345D4[44]; /* by driver type */

#endif
