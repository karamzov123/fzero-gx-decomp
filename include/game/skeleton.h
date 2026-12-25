#ifndef GAME_SKELETON_H
#define GAME_SKELETON_H

/* The skeletal animation state of characters, course objects and burners (motasglist_b.c). Hand-owned. */

#include "types.h"
#include "layout_check.h"
#include "game/vec3.h"
#include "game/quat.h"
#include "game/string_table.h"

/* JointMirror.flags: what is negated */
#define MIRROR_POS_X 0x1
#define MIRROR_POS_Y 0x2
#define MIRROR_POS_Z 0x4
#define MIRROR_ROT_X 0x8
#define MIRROR_ROT_Y 0x10
#define MIRROR_ROT_Z 0x20
#define MIRROR_OWN_KEYS 0x40  /* keeps this joint's own keys */

/* SkeletonJoint.flags */
#define JOINT_LIMB_END 0x1  /* the limb is bent so that this joint reaches its place */
#define JOINT_LIMB_ROOT 0x2
#define JOINT_NO_INHERIT 0x4  /* ignores rotation and scale of the parent */
#define JOINT_BEND_BACK 0x8  /* the limb bends the other way */
#define JOINT_FIXED_LENGTH 0x10  /* the position is the length of the bone */
#define JOINT_BLEND_POS 0x40
#define JOINT_NO_LIMB 0x100  /* the motion rotates the limb itself */

/* Skeleton.flags */
#define SKELETON_BLEND_KEYS 0x1  /* blends from the previous motion, which keeps playing, not from a pose */
#define SKELETON_MIRRORED 0x2
#define SKELETON_ENDED 0x4  /* the motion ended */
#define SKELETON_FIXED_BONES 0x8  /* fixed_bone and length_scale instead of the animated positions */
#define SKELETON_PAUSED 0x10  /* the motions do not advance */
#define SKELETON_SNAP_ROOT_X 0x20  /* the root takes its new place without blending */
#define SKELETON_SNAP_ROOT_Y 0x40
#define SKELETON_SNAP_ROOT_Z 0x80
#define SKELETON_NO_POSE 0x100  /* nothing to blend from yet */
#define SKELETON_BLEND_LOCAL 0x200  /* rotations blend relative to the parent joint */
#define SKELETON_EASE_OUT 0x400  /* the blend follows a sine */
#define SKELETON_EASE_IN_OUT 0x800  /* the square of a sine */

/* skl_blend_to_motion() */
#define BLEND_SAME_PHASE 0x1  /* starts as far into the new motion as the old one was */
#define BLEND_FROM_MOTION 0x2  /* SKELETON_BLEND_KEYS */
#define BLEND_SNAP_ROOT_X 0x4
#define BLEND_SNAP_ROOT_Y 0x8
#define BLEND_SNAP_ROOT_Z 0x10
#define BLEND_EASE_OUT 0x20
#define BLEND_LOCAL 0x40
#define BLEND_EASE_IN_OUT 0x80

/* A loaded .mta file: the names of its motions, then the motions. */
typedef struct MotionArchive {
    /* 0x00 */ StringTable names;
    /* 0x08 */ u8 *motions[1];
} MotionArchive;

/* How to mirror one joint of the other hand's motion. */
typedef struct JointMirror {
    /* 0x00 */ u8 flags;    /* MIRROR_* */
    /* 0x01 */ s8 rot_x;    /* in steps of 45 degrees */
    /* 0x02 */ s8 rot_y;
    /* 0x03 */ s8 rot_z;
    /* 0x04 */ u16 joint;
    /* 0x06 */ u16 pad_6;
} JointMirror;

/* MotionKey.flags & KEY_CURVE_MASK: how to reach the next key */
enum {
    KEY_HERMITE = 0,
    KEY_LINEAR = 1,
};
#define KEY_CURVE_MASK 0x3

typedef struct MotionKey {
    /* 0x00 */ u16 flags;   /* KEY_* */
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

typedef struct SkeletonJoint {
    /* 0x000 */ char *name;
    /* 0x004 */ u16 flags;       /* JOINT_* */
    /* 0x006 */ u16 parent;      /* 0xFFFF: none */
    /* 0x008 */ Vec3 bone;
    /* 0x014 */ f32 length;
    /* 0x018 */ Vec3 fixed_bone;  /* used instead of the animated position with SKELETON_FIXED_BONES */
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
    /* 0x164 */ Quat prev_rot;  /* the pose a new motion blends from */
    /* 0x174 */ Vec3 prev_scale;
    /* 0x180 */ Vec3 prev_pos;
} SkeletonJoint;
CHECK_SIZE(SkeletonJoint, 0x18C);
CHECK_OFFSET(SkeletonJoint, key_count, 0xD4);
CHECK_OFFSET(SkeletonJoint, prev_rot, 0x164);

/* MotionRange.flags */
#define MOTION_ONCE 0x1  /* stops at the end instead of starting again */
#define MOTION_ENDED 0x2
#define MOTION_RESTARTED 0x4  /* went back to the start in this step */

/* The part of the motion that plays, in frames. */
typedef struct MotionRange {
    /* 0x00 */ u16 flags;   /* MOTION_* */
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
    /* 0x02 */ u16 flags;   /* SKELETON_* */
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

void skl_init(Skeleton *skeleton, SkeletonJoint *joints, u16 *file);
void skl_set_mirror_table(Skeleton *skeleton, const JointMirror *mirror);
void skl_set_motion_table(Skeleton *skeleton, MotionArchive *motions);
void skl_set_motion(Skeleton *skeleton, const MotionRange *range, u32 motion);
void skl_update(Skeleton *skeleton);
void skl_update_lerp_frames(Skeleton *skeleton, u16 frame_a, u16 frame_b, f32 t);

#endif  // GAME_SKELETON_H
