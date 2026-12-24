/* Built with -fp_contract off (TU-wide build setting, MWCC's default; SMB1's game code from the same engine builds this way).
 * Retail fuses only the sums of squares of the math library's inline-asm kernels. */
#include "types.h"
#include "dol/mathutil.h"
#include "msl/string.h"
#include "msl/math.h"
#include "dolphin/hw_regs.h"
#include "mathutil.h"
#include "mathutil_lc.h"
#include "mathutil_mtxA_set_translate.h"
#include "mathutil_mtxA_set_translate_at.h"
#include "mathutil_mtxA_translate_col.h"
#include "mathutil_vec_cross_prod.h"
#include "psvec.h"
#include "psvec_set_xyz.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/motasglist.h"

extern void offset_table_relocate(void *data);
extern void mathutil_mtxA_set_3x3_identity(void);
extern void mathutil_vec_lerp(void *a, void *b, void *out, f32 t);
extern void mathutil_mtxA_invert(void);
extern f32 mathutil_sin(s32);
extern void mathutil_mtxA_to_quat(void *);
extern void mathutil_quat_normalize(void *);
extern void mathutil_quat_from_two_vecs(void *out, void *a, void *b);
extern void mathutil_quat_slerp(void *, void *, void *, f32);
extern void mathutil_mtxA_from_quat(void *q);
extern void mathutil_mtxA_rotate_x(s32 angle);
extern void mathutil_mtxA_rotate_y(s32 angle);
extern void mathutil_mtxA_rotate_z(s32 angle);
#include "mathutil_data.h"

typedef Vec3 MotVec3;

typedef JointQuat MotQuat;

typedef struct TmpMtx {
    u8 data[56];
} TmpMtx;

typedef struct MotionTrack {
    u16 count;
    u16 pad_2;
    MotionKey keys[1];
} MotionTrack;

/* One joint of a motion: a bit for each track that follows. */
typedef struct MotionJoint {
    u16 tracks;
    u16 pad_2;
} MotionJoint;

typedef struct MotionHeader {
    u16 length;
    u16 joint_count;
} MotionHeader;

void skl_blend_to_motion(Skeleton *skeleton, const MotionRange *range, u32 motion, u16 blend, u32 flags);
void skl_advance_motions(Skeleton *skeleton);
void skl_aim_joint_at(Skeleton *skeleton, u32 index, Vec3 *target);
s32 skl_has_ik_parent_rot_keys(SkeletonJoint *joints, SkeletonJoint *joint);
void skl_init_playback(MotionRange *range);
void skl_advance_playback(MotionRange *range, f32 step);
void skl_copy_playback(MotionRange *dst, MotionRange *src);
void skl_apply_blend_and_scale(Skeleton *skeleton);
void skl_calc_joint(Skeleton *skeleton, SkeletonJoint *joint, s32 previous);
void skl_calc_joint_lerp_frames(Skeleton *skeleton, SkeletonJoint *joint, u16 frame_a, u16 frame_b, f32 t);
s32 skl_eval_tracks(Vec3 *out, SkeletonJoint *joint, u16 track, f32 frame, s32 previous);
void skl_set_mtxA_rot_from_x_axis(MotVec3 *dir);
void skl_rotate_mtxA_x_axis_to(Vec3 *target);
void skl_solve_ik(Skeleton *skeleton, SkeletonJoint *joint);

#define MTXA ((f32 *)(LC_BASE + 0x0))

/* squared length of a vector */
static inline f32 skl_vec_len_sq(const MotVec3 *v) {
    f32 x = v->x;
    f32 y = v->y;
    f32 z = v->z;

    return mathutil_sum_of_sq_3(x, y, z);
}

static inline void skl_set_vec_one(MotVec3 *v) {
    v->x = 1.0f;
    v->y = 1.0f;
    v->z = 1.0f;
}

/* A joint in a .skl file; its name follows, padded to a multiple of four bytes. */
typedef struct JointFile {
    u16 parent;
    u16 flags;
    MotQuat bone_rot;
    MotQuat rest_rot;
    Vec3 bone;
} JointFile;

void skl_init(Skeleton *skeleton, SkeletonJoint *joints, u16 *file) {
    MotVec3 *v;
    u8 *p;
    u32 i;
    u32 length;
    u32 size;
    u8 *quat;
    u8 *quat2;

    skeleton->step = 1.0f;
    skeleton->count = *file;
    skeleton->joints = joints;
    skeleton->scale.x = 1.0f;
    skeleton->scale.y = 1.0f;
    skeleton->scale.z = 1.0f;
    skeleton->motions = 0;
    skeleton->flags = 0x100;
    skeleton->blend_frame = 0.0f;
    skeleton->blend_length = 0.0f;
    skeleton->root.x = 0.0f;
    skeleton->root.y = 0.0f;
    skeleton->root.z = 0.0f;
    skeleton->blend_root.x = 0.0f;
    skeleton->blend_root.y = 0.0f;
    skeleton->blend_root.z = 0.0f;
    skl_init_playback(&skeleton->motion);
    skl_init_playback(&skeleton->prev_motion);

    p = (u8 *)file + 4;
    for (i = 0; i < skeleton->count; i++) {
        skeleton->joints[i].parent = ((JointFile *)p)->parent;
        skeleton->joints[i].flags = ((JointFile *)p)->flags;
        quat = p += 4;
        quat2 = p += sizeof(MotQuat);
        mathutil_mtxA_from_quat(quat);
        mathutil_mtxA_to_mtx(skeleton->joints[i].bone_mtx);
        mathutil_mtxA_from_quat(quat2);
        mathutil_mtxA_to_mtx(skeleton->joints[i].rest_mtx);
        p += sizeof(MotQuat);
        skeleton->joints[i].bone.x = ((Vec3 *)p)->x;
        skeleton->joints[i].bone.y = ((Vec3 *)p)->y;
        skeleton->joints[i].bone.z = ((Vec3 *)p)->z;
        p += sizeof(Vec3);
        v = &skeleton->joints[i].bone;
        skeleton->joints[i].length = mathutil_sqrt(skl_vec_len_sq(v));
        skeleton->joints[i].fixed_bone = skeleton->joints[i].bone;
        skeleton->joints[i].length_scale = 1.0f;
        skeleton->joints[i].name = (char *)p;
        skeleton->joints[i].mirror = 0;
        skl_set_vec_one(&skeleton->joints[i].scale);
        mathutil_mtx_from_identity(skeleton->joints[i].mtx);
        /* Record size: 1 for the NUL plus the name padded to 4. */
        length = strlen((char *)p);
        length += 3 - (length & 3);
        size = 1;
        size += length;
        p += size;
    }
}

void skl_set_mirror_table(Skeleton *skeleton, const JointMirror *mirror) {
    s32 i;

    skeleton->mirror = mirror;
    for (i = 0; i < skeleton->count; i++) {
        skeleton->joints[i].mirror = mirror++;
    }
}

void skl_set_motion_table(Skeleton *skeleton, MotionArchive *motions) {
    skeleton->motions = motions;
    offset_table_relocate(motions);
}

/* Starts a motion: finds the keys of every track of every joint. */
void skl_set_motion(Skeleton *skeleton, const MotionRange *range, u32 motion) {
    u8 *p;
    u32 i;
    s32 track;
    u32 joint_count;
    u8 *keys;
    u16 count;
    u16 tracks;
    SkeletonJoint *joint;

    p = skeleton->motions->motions[motion & 0xFFFF];
    skeleton->blend_frame = 0.0f;
    skeleton->blend_length = 0.0f;
    skeleton->flags &= 0x30A;
    skeleton->blend_root.x = 0.0f;
    skeleton->blend_root.y = 0.0f;
    skeleton->blend_root.z = 0.0f;
    if (0 != range) {
        if (skeleton->motion.end >= range->end) {
            skeleton->motion.end = range->end;
        } else {
            skeleton->motion.end = ((MotionHeader *)p)->length;
        }
        skeleton->motion.start = range->start;
        skeleton->motion.restart = range->restart;
        skeleton->motion.count = 0;
    } else {
        skeleton->motion.end = ((MotionHeader *)p)->length;
        skeleton->motion.start = 0;
        skeleton->motion.restart = 0;
        skeleton->motion.count = 0;
    }
    skeleton->motion.flags = 0;
    skeleton->motion.length = ((MotionHeader *)p)->length;
    skeleton->motion.frame = skeleton->motion.start;
    joint_count = ((MotionHeader *)p)->joint_count;
    if (skeleton->count < joint_count) {
        joint_count = skeleton->count;
    }
    p += sizeof(MotionHeader);
    for (i = 0; i < joint_count; i++) {
        tracks = ((MotionJoint *)p)->tracks;
        p += sizeof(MotionJoint);
        for (track = 0; track < 3; track++) {
            if (tracks & 1) {
                keys = p + 4;
                count = *(u16 *)p;
                p += 2;
                skeleton->joints[i].key_count[JOINT_TRACK_SCALE + track] = count;
                skeleton->joints[i].keys[JOINT_TRACK_SCALE + track] = (MotionKey *)keys;
                p += skeleton->joints[i].key_count[JOINT_TRACK_SCALE + track] * sizeof(MotionKey);
                p += 2;
            } else {
                skeleton->joints[i].key_count[JOINT_TRACK_SCALE + track] = 0;
                skeleton->joints[i].keys[JOINT_TRACK_SCALE + track] = 0;
            }
            tracks >>= 1;
            skeleton->joints[i].key_cursor[JOINT_TRACK_SCALE + track] = 0;
        }
        for (track = 0; track < 3; track++) {
            if (tracks & 1) {
                keys = p + 4;
                count = *(u16 *)p;
                p += 2;
                skeleton->joints[i].key_count[JOINT_TRACK_ROT + track] = count;
                skeleton->joints[i].keys[JOINT_TRACK_ROT + track] = (MotionKey *)keys;
                p += skeleton->joints[i].key_count[JOINT_TRACK_ROT + track] * sizeof(MotionKey);
                p += 2;
            } else {
                skeleton->joints[i].key_count[JOINT_TRACK_ROT + track] = 0;
                skeleton->joints[i].keys[JOINT_TRACK_ROT + track] = 0;
            }
            tracks >>= 1;
            skeleton->joints[i].key_cursor[JOINT_TRACK_ROT + track] = 0;
        }
        for (track = 0; track < 3; track++) {
            if (tracks & 1) {
                keys = p + 4;
                count = *(u16 *)p;
                p += 2;
                skeleton->joints[i].key_count[JOINT_TRACK_POS + track] = count;
                skeleton->joints[i].keys[JOINT_TRACK_POS + track] = (MotionKey *)keys;
                p += skeleton->joints[i].key_count[JOINT_TRACK_POS + track] * sizeof(MotionKey);
                p += 2;
            } else {
                skeleton->joints[i].key_count[JOINT_TRACK_POS + track] = 0;
                skeleton->joints[i].keys[JOINT_TRACK_POS + track] = 0;
            }
            tracks >>= 1;
            skeleton->joints[i].key_cursor[JOINT_TRACK_POS + track] = 0;
        }
    }
    for (i = 0; i < skeleton->count; i++) {
        joint = &skeleton->joints[i];
        if ((joint->flags & 1) && joint->key_count[JOINT_TRACK_POS] == 0 && joint->key_count[JOINT_TRACK_POS + 1] == 0 &&
            joint->key_count[JOINT_TRACK_POS + 2] == 0 && skl_has_ik_parent_rot_keys(skeleton->joints, joint)) {
            joint->flags |= 0x100;
        }
    }
}

void skl_blend_to_motion(Skeleton *skeleton, const MotionRange *range, u32 motion, u16 blend, u32 flags) {
    f32 progress;
    f32 length;
    f32 start;
    f32 new_length;
    s32 i;
    SkeletonJoint *joint;
    s32 keep;
    u16 mode;

    if (blend == 0 || (skeleton->flags & 0x100)) {
        skl_set_motion(skeleton, range, motion);
        return;
    }
    start = skeleton->motion.start;
    length = skeleton->motion.end - start;
    progress = (skeleton->motion.frame - start) / length;
    skl_copy_playback(&skeleton->prev_motion, &skeleton->motion);
    keep = flags & 2;
    mode = flags;
    if (keep) {
        for (i = 0; i < skeleton->count; i++) {
            joint = &skeleton->joints[i];
            joint->key_count[JOINT_TRACK_SCALE + 3] = joint->key_count[JOINT_TRACK_SCALE];
            joint->key_count[JOINT_TRACK_ROT + 3] = joint->key_count[JOINT_TRACK_ROT];
            joint->key_count[JOINT_TRACK_POS + 3] = joint->key_count[JOINT_TRACK_POS];
            joint->keys[JOINT_TRACK_SCALE + 3] = joint->keys[JOINT_TRACK_SCALE];
            joint->keys[JOINT_TRACK_ROT + 3] = joint->keys[JOINT_TRACK_ROT];
            joint->keys[JOINT_TRACK_POS + 3] = joint->keys[JOINT_TRACK_POS];
            joint->key_cursor[JOINT_TRACK_SCALE + 3] = joint->key_cursor[JOINT_TRACK_SCALE];
            joint->key_cursor[JOINT_TRACK_ROT + 3] = joint->key_cursor[JOINT_TRACK_ROT];
            joint->key_cursor[JOINT_TRACK_POS + 3] = joint->key_cursor[JOINT_TRACK_POS];
            joint->key_count[JOINT_TRACK_SCALE + 4] = joint->key_count[JOINT_TRACK_SCALE + 1];
            joint->key_count[JOINT_TRACK_ROT + 4] = joint->key_count[JOINT_TRACK_ROT + 1];
            joint->key_count[JOINT_TRACK_POS + 4] = joint->key_count[JOINT_TRACK_POS + 1];
            joint->keys[JOINT_TRACK_SCALE + 4] = joint->keys[JOINT_TRACK_SCALE + 1];
            joint->keys[JOINT_TRACK_ROT + 4] = joint->keys[JOINT_TRACK_ROT + 1];
            joint->keys[JOINT_TRACK_POS + 4] = joint->keys[JOINT_TRACK_POS + 1];
            joint->key_cursor[JOINT_TRACK_SCALE + 4] = joint->key_cursor[JOINT_TRACK_SCALE + 1];
            joint->key_cursor[JOINT_TRACK_ROT + 4] = joint->key_cursor[JOINT_TRACK_ROT + 1];
            joint->key_cursor[JOINT_TRACK_POS + 4] = joint->key_cursor[JOINT_TRACK_POS + 1];
            joint->key_count[JOINT_TRACK_SCALE + 5] = joint->key_count[JOINT_TRACK_SCALE + 2];
            joint->key_count[JOINT_TRACK_ROT + 5] = joint->key_count[JOINT_TRACK_ROT + 2];
            joint->key_count[JOINT_TRACK_POS + 5] = joint->key_count[JOINT_TRACK_POS + 2];
            joint->keys[JOINT_TRACK_SCALE + 5] = joint->keys[JOINT_TRACK_SCALE + 2];
            joint->keys[JOINT_TRACK_ROT + 5] = joint->keys[JOINT_TRACK_ROT + 2];
            joint->keys[JOINT_TRACK_POS + 5] = joint->keys[JOINT_TRACK_POS + 2];
            joint->key_cursor[JOINT_TRACK_SCALE + 5] = joint->key_cursor[JOINT_TRACK_SCALE + 2];
            joint->key_cursor[JOINT_TRACK_ROT + 5] = joint->key_cursor[JOINT_TRACK_ROT + 2];
            joint->key_cursor[JOINT_TRACK_POS + 5] = joint->key_cursor[JOINT_TRACK_POS + 2];
        }
    } else {
        for (i = 0; i < skeleton->count; i++) {
            joint = &skeleton->joints[i];
            mathutil_mtxA_from_mtx(joint->mtx);
            mathutil_mtxA_to_quat(&joint->prev_rot);
            joint->prev_scale = joint->scale;
            joint->prev_pos = joint->pos;
        }
    }
    skl_set_motion(skeleton, range, motion);
    new_length = (skeleton->motion.end - skeleton->motion.start);
    if (keep) {
        skeleton->flags |= 1;
        skeleton->prev_motion.speed *= length / new_length;
    }
    if (mode & 0x20) {
        skeleton->flags |= 0x400;
    }
    if (mode & 0x80) {
        skeleton->flags |= 0x800;
    }
    if (mode & 0x40) {
        skeleton->flags |= 0x200;
    }
    if (mode & 1) {
        f32 offset = new_length * progress;

        skeleton->motion.frame = skeleton->motion.start + offset;
    }
    if (mode & 4) {
        skeleton->flags |= 0x20;
    }
    if (mode & 8) {
        skeleton->flags |= 0x40;
    }
    if (mode & 0x10) {
        skeleton->flags |= 0x80;
    }
    skeleton->blend_length = blend;
    skeleton->blend_root.x = skeleton->joints->mtx[0][3];
    skeleton->blend_root.y = skeleton->joints->mtx[1][3];
    skeleton->blend_root.z = skeleton->joints->mtx[2][3];
}

void skl_update(Skeleton *skeleton) {
    s32 i;
    SkeletonJoint *joint;

    mathutil_mtxA_push();
    if (skeleton->flags & 1) {
        for (i = 0; i < skeleton->count; i++) {
            skl_calc_joint(skeleton, &skeleton->joints[i], 1);
        }

        for (i = 0; i < skeleton->count; i++) {
            joint = &skeleton->joints[i];
            mathutil_mtxA_from_mtx(joint->mtx);
            mathutil_mtxA_to_quat(&joint->prev_rot);
            joint->prev_scale = joint->scale;
            joint->prev_pos = joint->pos;
        }
    }

    for (i = 0; i < skeleton->count; i++) {
        skl_calc_joint(skeleton, &skeleton->joints[i], 0);
    }
    skeleton->root.x = skeleton->joints->mtx[0][3];
    skeleton->root.y = skeleton->joints->mtx[1][3];
    skeleton->root.z = skeleton->joints->mtx[2][3];
    skl_apply_blend_and_scale(skeleton);
    mathutil_mtxA_pop();
    if (!(skeleton->flags & 0x10)) {
        skl_advance_motions(skeleton);
    }
    if (skeleton->motion.flags & 2) {
        skeleton->flags |= 4;
    } else {
        skeleton->flags &= ~4;
    }
    skeleton->flags &= ~0x100;
}

void skl_advance_motions(Skeleton *skeleton) {
    skl_advance_playback(&skeleton->motion, skeleton->step);
    if (skeleton->flags & 1) {
        skl_advance_playback(&skeleton->prev_motion, skeleton->step);
    }
}

/* Poses the skeleton between two frames of its motion. */
void skl_update_lerp_frames(Skeleton *skeleton, u16 frame_a, u16 frame_b, f32 t) {
    s32 i;

    mathutil_mtxA_push();
    for (i = 0; i < skeleton->count; i++) {
        skl_calc_joint_lerp_frames(skeleton, &skeleton->joints[i], frame_a, frame_b, t);
    }
    skeleton->root.x = skeleton->joints->mtx[0][3];
    skeleton->root.y = skeleton->joints->mtx[1][3];
    skeleton->root.z = skeleton->joints->mtx[2][3];
    skl_apply_blend_and_scale(skeleton);
    mathutil_mtxA_pop();
    skeleton->flags &= ~0x100;
}

/* Turns a joint towards a point. */
void skl_aim_joint_at(Skeleton *skeleton, u32 index, Vec3 *target) {
    SkeletonJoint *joint;
    Vec3 delta;

    joint = &skeleton->joints[index & 0xFFFF];
    mathutil_mtxA_push();
    delta.x = target->x - joint->mtx[0][2];
    delta.y = target->y - joint->mtx[1][2];
    delta.z = target->z - joint->mtx[2][2];
    mathutil_vec_normalize_len(&delta);
    mathutil_mtxA_from_mtx(joint->mtx);
    skl_rotate_mtxA_x_axis_to(&delta);
    mathutil_mtxA_to_mtx(joint->mtx);
    mathutil_mtxA_pop();
}

/* Does a joint between this one and the root of its limb have rotation keys? */
s32 skl_has_ik_parent_rot_keys(SkeletonJoint *joints, SkeletonJoint *joint) {
    SkeletonJoint *entry;
    s32 count;

    entry = &joints[joint->parent];
    count = 0;
    while (!(entry->flags & 2)) {
        if (count == 2) {
            // The retail loop shares one exit for both termination checks.
            goto done;
        }
        if (entry->parent == -1) {
            // The retail loop shares one exit for both termination checks.
            goto done;
        }
        count++;
        if (entry->key_count[JOINT_TRACK_ROT] != 0 || entry->key_count[JOINT_TRACK_ROT + 1] != 0 ||
            entry->key_count[JOINT_TRACK_ROT + 2] != 0) {
            return 1;
        }
        entry = &joints[entry->parent];
    }
done:
    return 0;
}

void skl_init_playback(MotionRange *range) {
    u16 zero;

    zero = 0;
    range->flags = zero;
    range->speed = 1.0f;
    range->frame = 0.0f;
    range->length = 0.0f;
    range->start = zero;
    range->end = zero;
    range->restart = zero;
}

void skl_advance_playback(MotionRange *range, f32 speed) {
    f32 restart;
    f32 start;
    f32 end;
    f32 step;

    if (range->flags & 2) {
        return;
    }
    step = speed * range->speed;
    start = range->start;
    end = range->end;
    range->flags &= ~4;
    if ((range->frame += step) > end) {
        if (range->flags & 1) {
            range->frame = end;
            range->flags |= 2;
        } else {
            restart = range->restart;
            range->start = restart;
            range->frame -= end + step - restart;
            range->count++;
            range->flags |= 4;
        }
    } else if (range->frame < start) {
        if (range->flags & 1) {
            range->frame = start;
            range->flags |= 2;
        } else {
            range->frame += end - step - start;
            range->start = range->restart;
            range->count++;
            range->flags |= 4;
        }
    }
}

void skl_copy_playback(MotionRange *dst, MotionRange *src) {
    dst->flags = src->flags;
    dst->frame = src->frame;
    dst->length = src->length;
    dst->speed = src->speed;
    dst->start = src->start;
    dst->restart = src->restart;
    dst->end = src->end;
}

static inline void skl_clear_mtxA_translation(void) {
    f32 *m = MTXA;
    mathutil_mtxA_set_translate_at(m, 0.0f, 0.0f, 0.0f);
}

void skl_apply_blend_and_scale(Skeleton *skeleton) {
    f32 *mtxA;
    SkeletonJoint *joint;
    SkeletonJoint *joints;
    s32 i;
    SkeletonJoint *parent;
    f32 t;
    MotVec3 selected_offset;
    f32 mtx[3][4];
    MotVec3 vec;
    MotQuat blend_quat;
    MotQuat target_quat;
    f32 base;
    f32 z;
    f32 y;
    f32 x;

    if (skeleton->blend_frame < skeleton->blend_length) {
        t = skeleton->blend_frame / skeleton->blend_length;
        if (skeleton->flags & 0xC00) {
            t = mathutil_sin((182.044449f * (90.0f * t)));
            if (skeleton->flags & 0x800) {
                t = t * t;
            }
        }
        skeleton->blend_frame += 1.0f;
    } else {
        t = 1.0f;
        skeleton->blend_frame = 0.0f;
        skeleton->blend_length = 0.0f;
        skeleton->flags &= ~1;
    }

    joints = skeleton->joints;
    joint = joints;
    for (i = 0; i < skeleton->count; i++) {
        parent = NULL;
        if (i == 0) {
            vec.x = skeleton->root.x * skeleton->scale.x;
            vec.y = skeleton->root.y * skeleton->scale.y;
            vec.z = skeleton->root.z * skeleton->scale.z;
            if (!(skeleton->flags & 0x20)) {
                base = skeleton->blend_root.x;
                vec.x = base + t * (vec.x - base);
            }
            if (!(skeleton->flags & 0x40)) {
                base = skeleton->blend_root.y;
                vec.y = base + t * (vec.y - base);
            }
            if (!(skeleton->flags & 0x80)) {
                base = skeleton->blend_root.z;
                vec.z = base + t * (vec.z - base);
            }
        } else {
            if (joint->parent == 0xFFFF) {
                mathutil_mtxA_from_identity();
            } else {
                parent = &joints[joint->parent];
                mathutil_mtxA_from_mtx(parent->mtx);
            }
            if (joint->flags & 0x11) {
                base = joint->length * skeleton->scale.x;
                vec.y = 0.0f;
                vec.x = base;
                vec.z = 0.0f;
                if (skeleton->flags & 8) {
                    vec.x = base * joint->length_scale;
                }
            } else {
                if (skeleton->flags & 8) {
                    selected_offset = joint->fixed_bone;
                } else {
                    selected_offset = joint->pos;
                }
                vec = selected_offset;
                if (t < 1.0f && (joint->flags & 0x40)) {
                    base = joint->prev_pos.x * (joint->prev_scale.x / joint->scale.x);
                    vec.x = base + t * (vec.x - base);
                    base = joint->prev_pos.y * (joint->prev_scale.y / joint->scale.y);
                    vec.y = base + t * (vec.y - base);
                    base = joint->prev_pos.z * (joint->prev_scale.z / joint->scale.z);
                    vec.z = base + t * (vec.z - base);
                }
            }
            mathutil_mtxA_tf_point(&vec, &vec);
        }

        joint->scale.x = joint->scale.x * skeleton->scale.x;
        joint->scale.y = joint->scale.y * skeleton->scale.y;
        joint->scale.z = joint->scale.z * skeleton->scale.z;

        if (t < 1.0f) {
            if ((skeleton->flags & 0x200) && parent != NULL && joint->parent != 0) {
                mathutil_mtxA_from_quat(&joint->prev_rot);
                mathutil_mtxA_to_mtx(mtx);
                mathutil_mtxA_from_quat(&parent->prev_rot);
                mathutil_mtxA_invert();
                mathutil_mtxA_mult_right(mtx);
                mathutil_mtxA_to_quat(&target_quat);
                mathutil_mtxA_from_mtx(parent->mtx);
                skl_clear_mtxA_translation();
                mathutil_mtxA_invert();
                mathutil_mtxA_mult_right(joint->mtx);
                skl_clear_mtxA_translation();
                mathutil_mtxA_to_quat(&blend_quat);
                mathutil_quat_normalize(&blend_quat);
                mathutil_quat_normalize(&target_quat);
                mathutil_quat_slerp(&blend_quat, &target_quat, &blend_quat, t);
                mathutil_quat_normalize(&blend_quat);
                mathutil_mtxA_from_quat(&blend_quat);
                mathutil_mtxA_to_mtx(mtx);
                mathutil_mtxA_from_mtx(parent->mtx);
                skl_clear_mtxA_translation();
                mathutil_mtxA_mult_right(mtx);
            } else {
                mathutil_mtxA_from_mtx(joint->mtx);
                mathutil_mtxA_to_quat(&blend_quat);
                mathutil_quat_slerp(&blend_quat, &joint->prev_rot, &blend_quat, t);
                mathutil_mtxA_from_quat(&blend_quat);
            }
        } else {
            mathutil_mtxA_from_mtx(joint->mtx);
        }

        x = vec.x;
        y = vec.y;
        z = vec.z;
        mtxA = MTXA;
        mathutil_mtxA_set_translate_at(mtxA, z, y, x);
        mathutil_mtxA_scale_xyz(joint->scale.x, joint->scale.y, joint->scale.z);
        mathutil_mtxA_to_mtx(joint->mtx);
        joint++;
    }
}

/* REVIEW NOTE: the vec_set_xyz call is inferred. F-Zero AX (disc GFZJ8P Rev C, main.dol, 80088dc4) sets this vector too, but x, y and z
 * share one constant, so its code fits plain stores as well. With plain stores 13 rows differ here: the register of
 * the zero. */
void skl_calc_joint(Skeleton *skeleton, SkeletonJoint *joint, s32 previous) {
    u32 track;
    u16 parent_index;
    SkeletonJoint *source = joint;
    const JointMirror *mirror;
    MotVec3 scale;
    MotVec3 rot;
    MotVec3 pos;
    {
        f32 frame;
        if (previous != 0) {
            frame = skeleton->prev_motion.frame;
            track = 3;
        } else {
            track = 0;
            frame = skeleton->motion.frame;
        }
        parent_index = joint->parent;
        if (parent_index == 65535) {
            mathutil_mtxA_from_identity();
            scale.x = 1.0f;
            scale.y = 1.0f;
            scale.z = 1.0f;
        } else if ((joint->flags & 4) != 0) {
            mathutil_mtxA_set_3x3_identity();
            scale.x = 1.0f;
            scale.y = 1.0f;
            scale.z = 1.0f;
        } else {
            SkeletonJoint *parent = &skeleton->joints[parent_index];
            mathutil_mtxA_from_mtx(parent->mtx);
            scale = parent->scale;
        }
        if ((skeleton->flags & 2) != 0) {
            mirror = joint->mirror;
            if ((mirror->flags & 64) == 0) {
                source = &skeleton->joints[mirror->joint];
            }
        }
        if ((joint->flags & 1) != 0) {
            mathutil_mtxA_tf_point(&joint->bone, &pos);
            skl_eval_tracks(&pos, source, (u16)(track + JOINT_TRACK_POS), frame, previous);
            if ((skeleton->flags & 2) != 0) {
                if ((joint->mirror->flags & 1) != 0) pos.x = -pos.x;
                if ((joint->mirror->flags & 2) != 0) pos.y = -pos.y;
                if ((joint->mirror->flags & 4) != 0) pos.z = -pos.z;
            }
        } else {
            pos = joint->bone;
            skl_eval_tracks(&pos, source, (u16)(track + JOINT_TRACK_POS), frame, previous);
            if ((skeleton->flags & 2) != 0) {
                if ((joint->mirror->flags & 1) != 0) pos.x = -pos.x;
                if ((joint->mirror->flags & 2) != 0) pos.y = -pos.y;
                if ((joint->mirror->flags & 4) != 0) pos.z = -pos.z;
            }
            mathutil_mtxA_tf_point(&pos, &pos);
        }
        mathutil_mtxA_set_translate_at(MTXA, pos.z, pos.y, pos.x);
        psvec_set(&joint->pos, MTXA[11], MTXA[7], MTXA[3]);
        vec_set_xyz(&rot, 0.0f, 0.0f, 0.0f);
        mathutil_mtxA_mult_right(joint->bone_mtx);
        if ((skeleton->flags & 2) != 0) {
            mathutil_mtxA_rotate_z((182.044449f * (joint->mirror->rot_z * 45)));
            mathutil_mtxA_rotate_y((182.044449f * (joint->mirror->rot_y * 45)));
            mathutil_mtxA_rotate_x((182.044449f * (joint->mirror->rot_x * 45)));
        }
        if ((joint->flags & 1) != 0) {
            mathutil_mtxA_to_mtx(joint->mtx);
            skl_solve_ik(skeleton, joint);
        }
        if (skl_eval_tracks(&rot, source, (u16)(track + JOINT_TRACK_ROT), frame, previous)) {
            if ((skeleton->flags & 2) != 0) {
                if ((joint->mirror->flags & 8) != 0) rot.x = -rot.x;
                if ((joint->mirror->flags & 16) != 0) rot.y = -rot.y;
                if ((joint->mirror->flags & 32) != 0) rot.z = -rot.z;
            }
            mathutil_mtxA_rotate_z((182.044449f * rot.z));
            mathutil_mtxA_rotate_y((182.044449f * rot.y));
            mathutil_mtxA_rotate_x((182.044449f * rot.x));
        } else if ((joint->flags & 4) == 0) {
            mathutil_mtxA_mult_right(joint->rest_mtx);
        }
        vec_set_xyz(&joint->scale, 1.0f, 1.0f, 1.0f);
        skl_eval_tracks(&joint->scale, source, (u16)track, frame, previous);
        joint->scale.x *= scale.x;
        joint->scale.y *= scale.y;
        joint->scale.z *= scale.z;
        mathutil_mtxA_to_mtx(joint->mtx);
        if ((joint->flags & 1) == 0) {
            parent_index = joint->parent;
            if (parent_index != 65535) {
                mathutil_mtxA_from_mtx(skeleton->joints[parent_index].mtx);
                mathutil_mtxA_rigid_inv_tf_point(&joint->pos, &joint->pos);
            }
        }
    }
}

/* REVIEW NOTE: the vec_set_xyz calls are inferred. F-Zero AX (disc GFZJ8P Rev C, main.dol, 80088934) sets these vectors too, but x, y
 * and z share one constant, so its code fits plain stores as well. With the members stored directly 8 rows differ; a
 * setter written in C fits here as well. */
void skl_calc_joint_lerp_frames(Skeleton *skeleton, SkeletonJoint *joint, u16 frame_a, u16 frame_b, f32 t) {
    MotVec3 scale;
    MotVec3 rot;
    MotVec3 scale_a;
    MotVec3 pos;
    MotVec3 start;
    u16 parent;

    parent = joint->parent;
    if (parent == 0xFFFF) {
        mathutil_mtxA_from_identity();
        vec_set_xyz(&scale, 1.0f, 1.0f, 1.0f);
    } else if (joint->flags & 4) {
        mathutil_mtxA_set_3x3_identity();
        vec_set_xyz(&scale, 1.0f, 1.0f, 1.0f);
    } else {
        SkeletonJoint *parentEntry = &skeleton->joints[parent];
        mathutil_mtxA_from_mtx(parentEntry->mtx);
        scale = parentEntry->scale;
    }

    if (joint->flags & 1) {
        mathutil_mtxA_tf_point(&joint->bone, &pos);
        start = pos;
        skl_eval_tracks(&start, joint, JOINT_TRACK_POS, frame_a, 0);
        skl_eval_tracks(&pos, joint, JOINT_TRACK_POS, frame_b, 0);
        mathutil_vec_lerp(&start, &pos, &pos, t);
    } else {
        pos = joint->bone;
        start = pos;
        skl_eval_tracks(&start, joint, JOINT_TRACK_POS, frame_a, 0);
        skl_eval_tracks(&pos, joint, JOINT_TRACK_POS, frame_b, 0);
        mathutil_vec_lerp(&start, &pos, &pos, t);
        mathutil_mtxA_tf_point(&pos, &pos);
    }

    mathutil_mtxA_set_translate_at(MTXA, pos.z, pos.y, pos.x);
    psvec_set(&joint->pos, MTXA[11], MTXA[7], MTXA[3]);

    mathutil_mtxA_mult_right(joint->bone_mtx);
    if (skl_eval_tracks(&rot, joint, JOINT_TRACK_ROT, frame_b, 0)) {
        skl_eval_tracks(&start, joint, JOINT_TRACK_ROT, frame_a, 0);
        mathutil_vec_lerp(&start, &rot, &rot, t);
        if (skeleton->flags & 2) {
            rot.x = -rot.x;
            rot.y = -rot.y;
        }
        mathutil_mtxA_rotate_z((182.044449f * rot.z));
        mathutil_mtxA_rotate_y((182.044449f * rot.y));
        mathutil_mtxA_rotate_x((182.044449f * rot.x));
    } else {
        mathutil_mtxA_mult_right(joint->rest_mtx);
    }

    vec_set_xyz(&scale_a, 1.0f, 1.0f, 1.0f);
    vec_set_xyz(&joint->scale, 1.0f, 1.0f, 1.0f);
    skl_eval_tracks(&scale_a, joint, JOINT_TRACK_SCALE, frame_a, 0);
    skl_eval_tracks(&joint->scale, joint, JOINT_TRACK_SCALE, frame_b, 0);
    mathutil_vec_lerp(&scale_a, &joint->scale, &joint->scale, t);
    joint->scale.x *= scale.x;
    joint->scale.y *= scale.y;
    joint->scale.z *= scale.z;

    if (joint->flags & 1) {
        skl_solve_ik(skeleton, joint);
    } else {
        mathutil_mtxA_to_mtx(joint->mtx);
        if (joint->parent != 0xFFFF) {
            mathutil_mtxA_from_mtx(skeleton->joints[joint->parent].mtx);
            mathutil_mtxA_rigid_inv_tf_point(&joint->pos, &joint->pos);
        }
    }
}

/* Evaluate a keyframe track: linear (mode 1) or Hermite (mode 0) between the bracketing keys. */
#define EVAL_TRACK(idx, dst) \
    { \
        s32 i; \
        u32 count = joint->key_count[idx]; \
        if (count != 0) { \
            MotionKey *keys = joint->keys[idx]; \
            MotionKey *key; \
            u32 start; \
            f32 c, b, a, value, duration, t, t3, t2, three, two, negprod; \
            if (frame < keys[0].frame) { \
                value = keys[0].value; \
            } else if (frame >= keys[count - 1].frame) { \
                value = keys[count - 1].value; \
            } else { \
                key = keys; \
                i = 0; \
                while (frame >= key[1].frame) { \
                    key++; \
                    i++; \
                } \
                keys += i; \
                key = keys; \
                start = key[0].frame; \
                duration = (key[1].frame - (s32)start); \
                t = (frame - start) / duration; \
                value = key[0].value; \
                a = key[1].value; \
                b = key[0].slope_out; \
                c = key[1].slope_in; \
                switch (key[0].flags & 3) { \
                case 1: \
                    value = value + t * (a - value); \
                    break; \
                case 0: \
                    t2 = t * t; \
                    t3 = t2 * t; \
                    three = 3.0f * t2; \
                    two = 2.0f * t3; \
                    negprod = -2.0f * t3; \
                    value = value * (1.0f + (two - three)) + \
                            a * (negprod + three); \
                    value = value + (0.0333333351f * duration) * \
                                        (b * (t + (t3 - 2.0f * t2)) + c * (t3 - t2)); \
                    break; \
                } \
            } \
            dst = value; \
            result = 1; \
        } \
    }

s32 skl_eval_tracks(Vec3 *out, SkeletonJoint *joint, u16 track, f32 frame, s32 previous) {
    s32 result = 0;
    (void)previous;

    EVAL_TRACK(track, out->x)
    EVAL_TRACK((u16)(track + 1), out->y)
    EVAL_TRACK((u16)(track + 2), out->z)
    return result;
}

void skl_set_mtxA_rot_from_x_axis(MotVec3 *dir) {
    MotVec3 side;
    MotVec3 up;
    MotVec3 *pu = &up;

    pu->x = av_system_mathutil_data->mtxA[0][2];
    pu->y = av_system_mathutil_data->mtxA[1][2];
    pu->z = av_system_mathutil_data->mtxA[2][2];
    mathutil_vec_cross_prod(pu, dir, &side);
    mathutil_vec_normalize_len(&side);
    mathutil_vec_cross_prod(dir, &side, pu);
    av_system_mathutil_data->mtxA[0][0] = dir->x;
    av_system_mathutil_data->mtxA[1][0] = dir->y;
    av_system_mathutil_data->mtxA[2][0] = dir->z;
    av_system_mathutil_data->mtxA[0][1] = side.x;
    av_system_mathutil_data->mtxA[1][1] = side.y;
    av_system_mathutil_data->mtxA[2][1] = side.z;
    av_system_mathutil_data->mtxA[0][2] = pu->x;
    av_system_mathutil_data->mtxA[1][2] = pu->y;
    av_system_mathutil_data->mtxA[2][2] = pu->z;
}

void skl_rotate_mtxA_x_axis_to(Vec3 *target) {
    MotVec3 src;
    MotVec3 v;
    MotQuat q;
    TmpMtx m;
    MotQuat *p;

    p = (MotQuat *)av_system_mathutil_data;
    src.x = p[0].x;
    src.y = p[1].x;
    src.z = p[2].x;

    mathutil_mtxA_to_mtx(&m);

    psvec_set(&v, mathutilData->mtxA[2][3], mathutilData->mtxA[1][3],
        mathutilData->mtxA[0][3]);

    mathutil_quat_from_two_vecs(&q, &src, target);
    mathutil_mtxA_from_quat(&q);
    mathutil_mtxA_mult_right(&m);

    mathutilData->mtxA[0][3] = v.x;
    mathutilData->mtxA[1][3] = v.y;
    mathutilData->mtxA[2][3] = v.z;
}

/* skl_set_mtxA_rot_from_x_axis, which MWCC inlines here */
/* retail translates mtxA in place (each fmadds result in its LC column register) */
void skl_solve_ik(Skeleton *skeleton, SkeletonJoint *joint) {
    SkeletonJoint *chain[3];
    MotVec3 v;
    MotVec3 w;
    MotVec3 p;
    MotVec3 *pp = &p;
    SkeletonJoint *nodes;
    SkeletonJoint *node;
    SkeletonJoint *root;
    s32 n;
    f32 len;
    f32 a;
    f32 b;
    f32 x;
    f32 h;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 bb;
    f32 s;

    nodes = skeleton->joints;
    n = 0;
    if (joint->flags & 0x100) {
        return;
    }
    for (node = &nodes[joint->parent]; !(node->flags & 2); node = &nodes[node->parent]) {
        if (n == 2 || node->parent == -1) {
            break;
        }
        chain[n++] = node;
    }
    if (n == 0 || (n == 1 && chain[0]->length > 1.1920929e-07f)) {
        chain[n++] = node;
    }
    mathutil_mtxA_from_mtx(node->mtx);
    v.x = dx = joint->mtx[0][3] - av_system_mathutil_data->mtxA[0][3];
    v.y = dy = joint->mtx[1][3] - av_system_mathutil_data->mtxA[1][3];
    v.z = dz = joint->mtx[2][3] - av_system_mathutil_data->mtxA[2][3];
    len = mathutil_sqrt(mathutil_sum_of_sq_3(dx, dy, dz));
    mathutil_vec_normalize_len(&v);
    skl_set_mtxA_rot_from_x_axis(&v);
    if (n > 1) {
        a = chain[0]->length;
        b = joint->length;
        bb = b * b;
        x = ((a * a) - bb + len * len) / (2.0f * len);
        if (a > x) {
            h = mathutil_sqrt((a * a) - x * x);
        } else {
            x = a;
            h = 0.0f;
        }
        if (!(chain[0]->flags & 8)) {
            h = -h;
        }
        mathutil_mtxA_tf_vec_xyz(&w, x, h, 0.0f);
        root = chain[1];
        pp->x = root->mtx[0][3] + w.x;
        pp->y = root->mtx[1][3] + w.y;
        pp->z = root->mtx[2][3] + w.z;
        mathutil_vec_normalize_len(&w);
        skl_set_mtxA_rot_from_x_axis(&w);
        mathutil_mtxA_to_mtx(root->mtx);
        w.x = joint->mtx[0][3] - p.x;
        w.y = joint->mtx[1][3] - p.y;
        w.z = joint->mtx[2][3] - p.z;
        mathutil_vec_normalize_len(&w);
        skl_set_mtxA_rot_from_x_axis(&w);
        mathutil_mtxA_set_translate(pp);
        mathutil_mtxA_to_mtx(chain[0]->mtx);
    } else {
        mathutil_mtxA_to_mtx(chain[0]->mtx);
    }
    s = joint->length;
    mathutil_mtxA_translate_x(s);
    if (joint->flags & 4) {
        mathutil_mtxA_set_3x3_identity();
    }
    mathutil_mtxA_to_mtx(joint->mtx);
}
