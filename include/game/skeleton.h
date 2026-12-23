#ifndef GAME_SKELETON_H
#define GAME_SKELETON_H

/* The skeletal animation state of characters, course objects and burners (motasglist_b.c). Hand-owned. */

#include "types.h"
#include "layout_check.h"
#include "game/vec3.h"

/* A table of strings that follow one another; game_b_strtable_get and game_b_strtable_find read it. */
typedef struct StringTable {
    /* 0x00 */ u32 count;   /* bit 31: game_b_reloc_table has turned the offsets into addresses */
    /* 0x04 */ char *strings;
} StringTable;

/* A loaded .mta file: the names of its motions, then the motions. */
typedef struct MotionArchive {
    /* 0x00 */ StringTable names;
    /* 0x08 */ u8 *motions[1];
} MotionArchive;

/* How to mirror one joint of the other hand's motion. */
typedef struct JointMirror {
    /* 0x00 */ u8 flags;    /* bits 0-2 negate the position, 3-5 the rotation, 6: keep this joint's own keys */
    /* 0x01 */ s8 rot_x;    /* in steps of 45 degrees */
    /* 0x02 */ s8 rot_y;
    /* 0x03 */ s8 rot_z;
    /* 0x04 */ u16 joint;
    /* 0x06 */ u16 pad_6;
} JointMirror;

typedef struct MotionKey {
    /* 0x00 */ u16 flags;   /* 0: Hermite curve to the next key, 1: straight line */
    /* 0x02 */ u16 frame;
    /* 0x04 */ f32 value;
    /* 0x08 */ f32 slope_in;
    /* 0x0C */ f32 slope_out;
} MotionKey;

/* First of the six tracks of each kind: x, y, z of the motion that plays, then x, y, z of the previous one. */
enum {
    JOINT_TRACK_SCALE = 0,
    JOINT_TRACK_ROT = 6,
    JOINT_TRACK_POS = 12,
    JOINT_TRACK_COUNT = 18
};

typedef struct JointQuat {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} JointQuat;

typedef struct SkeletonJoint {
    /* 0x000 */ char *name;
    /* 0x004 */ u16 flags;       /* 1: end of a limb that is bent to reach it, 2: root of a limb, 8: bends the other way, 0x100: no limb */
    /* 0x006 */ u16 parent;      /* 0xFFFF: none */
    /* 0x008 */ Vec3 bone;
    /* 0x014 */ f32 length;
    /* 0x018 */ Vec3 fixed_bone;  /* used instead of the animated position when the skeleton has flag 8 */
    /* 0x024 */ f32 length_scale;
    /* 0x028 */ f32 bone_mtx[3][4];
    /* 0x058 */ f32 rest_mtx[3][4];  /* the rotation when the motion has no rotation keys */
    /* 0x088 */ f32 mtx[3][4];
    /* 0x0B8 */ Vec3 scale;
    /* 0x0C4 */ Vec3 pos;
    /* 0x0D0 */ const JointMirror *mirror;
    /* 0x0D4 */ u16 key_count[JOINT_TRACK_COUNT];
    /* 0x0F8 */ u16 key_cursor[JOINT_TRACK_COUNT];
    /* 0x11C */ MotionKey *keys[JOINT_TRACK_COUNT];
    /* 0x164 */ JointQuat prev_rot;  /* the pose a new motion blends from */
    /* 0x174 */ Vec3 prev_scale;
    /* 0x180 */ Vec3 prev_pos;
} SkeletonJoint;
CHECK_SIZE(SkeletonJoint, 0x18C);
CHECK_OFFSET(SkeletonJoint, key_count, 0xD4);
CHECK_OFFSET(SkeletonJoint, prev_rot, 0x164);

/* The part of the motion that plays, in frames. */
typedef struct MotionRange {
    /* 0x00 */ u16 flags;   /* 2: ended, 4: went back to the start */
    /* 0x02 */ u16 start;
    /* 0x04 */ u16 end;
    /* 0x06 */ u16 restart;
    /* 0x08 */ f32 speed;
    /* 0x0C */ f32 frame;
    /* 0x10 */ f32 length;
    /* 0x14 */ u16 count;
    /* 0x16 */ u16 pad_16;
} MotionRange;
CHECK_SIZE(MotionRange, 0x18);

typedef struct Skeleton {
    /* 0x00 */ u16 count;
    /* 0x02 */ u16 flags;   /* 1: the previous motion keeps playing, 2: mirrored, 4: the motion ended */
    /* 0x04 */ f32 step;
    /* 0x08 */ SkeletonJoint *joints;
    /* 0x0C */ Vec3 scale;
    /* 0x18 */ Vec3 root;
    /* 0x24 */ MotionArchive *motions;
    /* 0x28 */ f32 blend_frame;
    /* 0x2C */ f32 blend_length;
    /* 0x30 */ Vec3 blend_root;
    /* 0x3C */ const JointMirror *mirror;
    /* 0x40 */ MotionRange motion;
    /* 0x58 */ MotionRange prev_motion;
} Skeleton;
CHECK_SIZE(Skeleton, 0x70);
CHECK_OFFSET(Skeleton, motion.frame, 0x4C);

void fn_1_4247C(Skeleton *skeleton, SkeletonJoint *joints, u16 *file);
void fn_1_426AC(Skeleton *skeleton, const JointMirror *mirror);
void fn_1_426E4(Skeleton *skeleton, MotionArchive *motions);
void fn_1_4270C(Skeleton *skeleton, const MotionRange *range, u32 motion);
void fn_1_42E74(Skeleton *skeleton);
void fn_1_43058(Skeleton *skeleton, u16 frame_a, u16 frame_b, f32 t);

#endif  // GAME_SKELETON_H
