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

extern void game_b_reloc_table(void *arg0);
extern void lbl_8006D7B0(void);
extern void lbl_8006D5A4(void *a, void *b, void *out, f32 t);
extern void lbl_8006DD7C(void);
extern f32 lbl_8006D188(s32);
extern void fn_8006E5FC(void *);
extern void fn_8006E8DC(void *);
extern void fn_8006E978(void *out, void *a, void *b);
extern void fn_8006EB4C(void *, void *, void *, f32);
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

void fn_1_42AD0(Skeleton *skeleton, const MotionRange *range, u32 motion, u16 blend, u32 flags);
void fn_1_4300C(Skeleton *skeleton);
void fn_1_43120(Skeleton *skeleton, u32 index, Vec3 *target);
s32 fn_1_431B8(SkeletonJoint *joints, SkeletonJoint *joint);
void fn_1_4322C(MotionRange *range);
void fn_1_43264(MotionRange *range, f32 step);
void fn_1_433A4(MotionRange *dst, MotionRange *src);
void fn_1_433E0(Skeleton *skeleton);
void fn_1_438AC(Skeleton *skeleton, SkeletonJoint *joint, s32 previous);
void fn_1_43E08(Skeleton *skeleton, SkeletonJoint *joint, u16 frame_a, u16 frame_b, f32 t);
s32 fn_1_442D8(Vec3 *out, SkeletonJoint *joint, u16 track, f32 frame, s32 previous);
void fn_1_44884(MotVec3 *dir);
void fn_1_449A8(Vec3 *target);
void fn_1_44A74(Skeleton *skeleton, SkeletonJoint *joint);

#define MTXA ((f32 *)(LC_BASE + 0x0))

/* squared length of a vector */
static inline f32 mot_vec_sq_len(const MotVec3 *v) {
    f32 x = v->x;
    f32 y = v->y;
    f32 z = v->z;

    return mathutil_sum_of_sq_3(x, y, z);
}

static inline void fn_1_4247C_set(MotVec3 *v) {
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

void fn_1_4247C(Skeleton *skeleton, SkeletonJoint *joints, u16 *file) {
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
    fn_1_4322C(&skeleton->motion);
    fn_1_4322C(&skeleton->prev_motion);

    p = (u8 *)file + 4;
    for (i = 0; i < skeleton->count; i++) {
        skeleton->joints[i].parent = ((JointFile *)p)->parent;
        skeleton->joints[i].flags = ((JointFile *)p)->flags;
        quat = p += 4;
        quat2 = p += sizeof(MotQuat);
        mathutil_mtxA_from_quat(quat);
        lbl_8006DB74(skeleton->joints[i].bone_mtx);
        mathutil_mtxA_from_quat(quat2);
        lbl_8006DB74(skeleton->joints[i].rest_mtx);
        p += sizeof(MotQuat);
        skeleton->joints[i].bone.x = ((Vec3 *)p)->x;
        skeleton->joints[i].bone.y = ((Vec3 *)p)->y;
        skeleton->joints[i].bone.z = ((Vec3 *)p)->z;
        p += sizeof(Vec3);
        v = &skeleton->joints[i].bone;
        skeleton->joints[i].length = lbl_8006D0B4(mot_vec_sq_len(v));
        skeleton->joints[i].fixed_bone = skeleton->joints[i].bone;
        skeleton->joints[i].length_scale = 1.0f;
        skeleton->joints[i].name = (char *)p;
        skeleton->joints[i].mirror = 0;
        fn_1_4247C_set(&skeleton->joints[i].scale);
        lbl_8006D784(skeleton->joints[i].mtx);
        /* Record size: 1 for the NUL plus the name padded to 4. */
        length = strlen((char *)p);
        length += 3 - (length & 3);
        size = 1;
        size += length;
        p += size;
    }
}

void fn_1_426AC(Skeleton *skeleton, const JointMirror *mirror) {
    s32 i;

    skeleton->mirror = mirror;
    for (i = 0; i < skeleton->count; i++) {
        skeleton->joints[i].mirror = mirror++;
    }
}

void fn_1_426E4(Skeleton *skeleton, MotionArchive *motions) {
    skeleton->motions = motions;
    game_b_reloc_table(motions);
}

/* Starts a motion: finds the keys of every track of every joint. */
void fn_1_4270C(Skeleton *skeleton, const MotionRange *range, u32 motion) {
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
            joint->key_count[JOINT_TRACK_POS + 2] == 0 && fn_1_431B8(skeleton->joints, joint)) {
            joint->flags |= 0x100;
        }
    }
}

void fn_1_42AD0(Skeleton *skeleton, const MotionRange *range, u32 motion, u16 blend, u32 flags) {
    f32 progress;
    f32 length;
    f32 start;
    f32 new_length;
    s32 i;
    SkeletonJoint *joint;
    s32 keep;
    u16 mode;

    if (blend == 0 || (skeleton->flags & 0x100)) {
        fn_1_4270C(skeleton, range, motion);
        return;
    }
    start = skeleton->motion.start;
    length = skeleton->motion.end - start;
    progress = (skeleton->motion.frame - start) / length;
    fn_1_433A4(&skeleton->prev_motion, &skeleton->motion);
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
            lbl_8006DBAC(joint->mtx);
            fn_8006E5FC(&joint->prev_rot);
            joint->prev_scale = joint->scale;
            joint->prev_pos = joint->pos;
        }
    }
    fn_1_4270C(skeleton, range, motion);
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

void fn_1_42E74(Skeleton *skeleton) {
    s32 i;
    SkeletonJoint *joint;

    lbl_8006DAEC();
    if (skeleton->flags & 1) {
        for (i = 0; i < skeleton->count; i++) {
            fn_1_438AC(skeleton, &skeleton->joints[i], 1);
        }

        for (i = 0; i < skeleton->count; i++) {
            joint = &skeleton->joints[i];
            lbl_8006DBAC(joint->mtx);
            fn_8006E5FC(&joint->prev_rot);
            joint->prev_scale = joint->scale;
            joint->prev_pos = joint->pos;
        }
    }

    for (i = 0; i < skeleton->count; i++) {
        fn_1_438AC(skeleton, &skeleton->joints[i], 0);
    }
    skeleton->root.x = skeleton->joints->mtx[0][3];
    skeleton->root.y = skeleton->joints->mtx[1][3];
    skeleton->root.z = skeleton->joints->mtx[2][3];
    fn_1_433E0(skeleton);
    lbl_8006DB30();
    if (!(skeleton->flags & 0x10)) {
        fn_1_4300C(skeleton);
    }
    if (skeleton->motion.flags & 2) {
        skeleton->flags |= 4;
    } else {
        skeleton->flags &= ~4;
    }
    skeleton->flags &= ~0x100;
}

void fn_1_4300C(Skeleton *skeleton) {
    fn_1_43264(&skeleton->motion, skeleton->step);
    if (skeleton->flags & 1) {
        fn_1_43264(&skeleton->prev_motion, skeleton->step);
    }
}

/* Poses the skeleton between two frames of its motion. */
void fn_1_43058(Skeleton *skeleton, u16 frame_a, u16 frame_b, f32 t) {
    s32 i;

    lbl_8006DAEC();
    for (i = 0; i < skeleton->count; i++) {
        fn_1_43E08(skeleton, &skeleton->joints[i], frame_a, frame_b, t);
    }
    skeleton->root.x = skeleton->joints->mtx[0][3];
    skeleton->root.y = skeleton->joints->mtx[1][3];
    skeleton->root.z = skeleton->joints->mtx[2][3];
    fn_1_433E0(skeleton);
    lbl_8006DB30();
    skeleton->flags &= ~0x100;
}

/* Turns a joint towards a point. */
void fn_1_43120(Skeleton *skeleton, u32 index, Vec3 *target) {
    SkeletonJoint *joint;
    Vec3 delta;

    joint = &skeleton->joints[index & 0xFFFF];
    lbl_8006DAEC();
    delta.x = target->x - joint->mtx[0][2];
    delta.y = target->y - joint->mtx[1][2];
    delta.z = target->z - joint->mtx[2][2];
    lbl_8006D668(&delta);
    lbl_8006DBAC(joint->mtx);
    fn_1_449A8(&delta);
    lbl_8006DB74(joint->mtx);
    lbl_8006DB30();
}

/* Does a joint between this one and the root of its limb have rotation keys? */
s32 fn_1_431B8(SkeletonJoint *joints, SkeletonJoint *joint) {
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

void fn_1_4322C(MotionRange *range) {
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

void fn_1_43264(MotionRange *range, f32 speed) {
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

void fn_1_433A4(MotionRange *dst, MotionRange *src) {
    dst->flags = src->flags;
    dst->frame = src->frame;
    dst->length = src->length;
    dst->speed = src->speed;
    dst->start = src->start;
    dst->restart = src->restart;
    dst->end = src->end;
}

static inline void mtxA_clear_translation(void) {
    f32 *m = MTXA;
    mathutil_mtxA_set_translate_at(m, 0.0f, 0.0f, 0.0f);
}

void fn_1_433E0(Skeleton *skeleton) {
    f32 *mtxA;
    SkeletonJoint *joint;
    SkeletonJoint *joints;
    s32 i;
    SkeletonJoint *parent;
    f32 t;
    MotVec3 tmp;
    f32 mtx[3][4];
    MotVec3 vec;
    MotQuat q1;
    MotQuat q0;
    f32 base;
    f32 z;
    f32 y;
    f32 x;

    if (skeleton->blend_frame < skeleton->blend_length) {
        t = skeleton->blend_frame / skeleton->blend_length;
        if (skeleton->flags & 0xC00) {
            t = lbl_8006D188((182.044449f * (90.0f * t)));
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
                lbl_8006D758();
            } else {
                parent = &joints[joint->parent];
                lbl_8006DBAC(parent->mtx);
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
                    tmp = joint->fixed_bone;
                } else {
                    tmp = joint->pos;
                }
                vec = tmp;
                if (t < 1.0f && (joint->flags & 0x40)) {
                    base = joint->prev_pos.x * (joint->prev_scale.x / joint->scale.x);
                    vec.x = base + t * (vec.x - base);
                    base = joint->prev_pos.y * (joint->prev_scale.y / joint->scale.y);
                    vec.y = base + t * (vec.y - base);
                    base = joint->prev_pos.z * (joint->prev_scale.z / joint->scale.z);
                    vec.z = base + t * (vec.z - base);
                }
            }
            lbl_8006E1B0(&vec, &vec);
        }

        joint->scale.x = joint->scale.x * skeleton->scale.x;
        joint->scale.y = joint->scale.y * skeleton->scale.y;
        joint->scale.z = joint->scale.z * skeleton->scale.z;

        if (t < 1.0f) {
            if ((skeleton->flags & 0x200) && parent != NULL && joint->parent != 0) {
                mathutil_mtxA_from_quat(&joint->prev_rot);
                lbl_8006DB74(mtx);
                mathutil_mtxA_from_quat(&parent->prev_rot);
                lbl_8006DD7C();
                lbl_8006DFC4(mtx);
                fn_8006E5FC(&q0);
                lbl_8006DBAC(parent->mtx);
                mtxA_clear_translation();
                lbl_8006DD7C();
                lbl_8006DFC4(joint->mtx);
                mtxA_clear_translation();
                fn_8006E5FC(&q1);
                fn_8006E8DC(&q1);
                fn_8006E8DC(&q0);
                fn_8006EB4C(&q1, &q0, &q1, t);
                fn_8006E8DC(&q1);
                mathutil_mtxA_from_quat(&q1);
                lbl_8006DB74(mtx);
                lbl_8006DBAC(parent->mtx);
                mtxA_clear_translation();
                lbl_8006DFC4(mtx);
            } else {
                lbl_8006DBAC(joint->mtx);
                fn_8006E5FC(&q1);
                fn_8006EB4C(&q1, &joint->prev_rot, &q1, t);
                mathutil_mtxA_from_quat(&q1);
            }
        } else {
            lbl_8006DBAC(joint->mtx);
        }

        x = vec.x;
        y = vec.y;
        z = vec.z;
        mtxA = MTXA;
        mathutil_mtxA_set_translate_at(mtxA, z, y, x);
        lbl_8006E15C(joint->scale.x, joint->scale.y, joint->scale.z);
        lbl_8006DB74(joint->mtx);
        joint++;
    }
}

/* REVIEW NOTE: the vec_set_xyz call is inferred. F-Zero AX (disc GFZJ8P Rev C, main.dol, 80088dc4) sets this vector too, but x, y and z
 * share one constant, so its code fits plain stores as well. With plain stores 13 rows differ here: the register of
 * the zero. */
void fn_1_438AC(Skeleton *skeleton, SkeletonJoint *joint, s32 previous) {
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
            lbl_8006D758();
            scale.x = 1.0f;
            scale.y = 1.0f;
            scale.z = 1.0f;
        } else if ((joint->flags & 4) != 0) {
            lbl_8006D7B0();
            scale.x = 1.0f;
            scale.y = 1.0f;
            scale.z = 1.0f;
        } else {
            SkeletonJoint *parent = &skeleton->joints[parent_index];
            lbl_8006DBAC(parent->mtx);
            scale = parent->scale;
        }
        if ((skeleton->flags & 2) != 0) {
            mirror = joint->mirror;
            if ((mirror->flags & 64) == 0) {
                source = &skeleton->joints[mirror->joint];
            }
        }
        if ((joint->flags & 1) != 0) {
            lbl_8006E1B0(&joint->bone, &pos);
            fn_1_442D8(&pos, source, (u16)(track + JOINT_TRACK_POS), frame, previous);
            if ((skeleton->flags & 2) != 0) {
                if ((joint->mirror->flags & 1) != 0) pos.x = -pos.x;
                if ((joint->mirror->flags & 2) != 0) pos.y = -pos.y;
                if ((joint->mirror->flags & 4) != 0) pos.z = -pos.z;
            }
        } else {
            pos = joint->bone;
            fn_1_442D8(&pos, source, (u16)(track + JOINT_TRACK_POS), frame, previous);
            if ((skeleton->flags & 2) != 0) {
                if ((joint->mirror->flags & 1) != 0) pos.x = -pos.x;
                if ((joint->mirror->flags & 2) != 0) pos.y = -pos.y;
                if ((joint->mirror->flags & 4) != 0) pos.z = -pos.z;
            }
            lbl_8006E1B0(&pos, &pos);
        }
        mathutil_mtxA_set_translate_at(MTXA, pos.z, pos.y, pos.x);
        psvec_set(&joint->pos, MTXA[11], MTXA[7], MTXA[3]);
        vec_set_xyz(&rot, 0.0f, 0.0f, 0.0f);
        lbl_8006DFC4(joint->bone_mtx);
        if ((skeleton->flags & 2) != 0) {
            mathutil_mtxA_rotate_z((182.044449f * (joint->mirror->rot_z * 45)));
            mathutil_mtxA_rotate_y((182.044449f * (joint->mirror->rot_y * 45)));
            mathutil_mtxA_rotate_x((182.044449f * (joint->mirror->rot_x * 45)));
        }
        if ((joint->flags & 1) != 0) {
            lbl_8006DB74(joint->mtx);
            fn_1_44A74(skeleton, joint);
        }
        if (fn_1_442D8(&rot, source, (u16)(track + JOINT_TRACK_ROT), frame, previous)) {
            if ((skeleton->flags & 2) != 0) {
                if ((joint->mirror->flags & 8) != 0) rot.x = -rot.x;
                if ((joint->mirror->flags & 16) != 0) rot.y = -rot.y;
                if ((joint->mirror->flags & 32) != 0) rot.z = -rot.z;
            }
            mathutil_mtxA_rotate_z((182.044449f * rot.z));
            mathutil_mtxA_rotate_y((182.044449f * rot.y));
            mathutil_mtxA_rotate_x((182.044449f * rot.x));
        } else if ((joint->flags & 4) == 0) {
            lbl_8006DFC4(joint->rest_mtx);
        }
        vec_set_xyz(&joint->scale, 1.0f, 1.0f, 1.0f);
        fn_1_442D8(&joint->scale, source, (u16)track, frame, previous);
        joint->scale.x *= scale.x;
        joint->scale.y *= scale.y;
        joint->scale.z *= scale.z;
        lbl_8006DB74(joint->mtx);
        if ((joint->flags & 1) == 0) {
            parent_index = joint->parent;
            if (parent_index != 65535) {
                lbl_8006DBAC(skeleton->joints[parent_index].mtx);
                fn_8006E250(&joint->pos, &joint->pos);
            }
        }
    }
}

/* REVIEW NOTE: the vec_set_xyz calls are inferred. F-Zero AX (disc GFZJ8P Rev C, main.dol, 80088934) sets these vectors too, but x, y
 * and z share one constant, so its code fits plain stores as well. With the members stored directly 8 rows differ; a
 * setter written in C fits here as well. */
void fn_1_43E08(Skeleton *skeleton, SkeletonJoint *joint, u16 frame_a, u16 frame_b, f32 t) {
    MotVec3 scale;
    MotVec3 rot;
    MotVec3 unit;
    MotVec3 pos;
    MotVec3 start;
    u16 parent;

    parent = joint->parent;
    if (parent == 0xFFFF) {
        lbl_8006D758();
        vec_set_xyz(&scale, 1.0f, 1.0f, 1.0f);
    } else if (joint->flags & 4) {
        lbl_8006D7B0();
        vec_set_xyz(&scale, 1.0f, 1.0f, 1.0f);
    } else {
        SkeletonJoint *parentEntry = &skeleton->joints[parent];
        lbl_8006DBAC(parentEntry->mtx);
        scale = parentEntry->scale;
    }

    if (joint->flags & 1) {
        lbl_8006E1B0(&joint->bone, &pos);
        start = pos;
        fn_1_442D8(&start, joint, JOINT_TRACK_POS, frame_a, 0);
        fn_1_442D8(&pos, joint, JOINT_TRACK_POS, frame_b, 0);
        lbl_8006D5A4(&start, &pos, &pos, t);
    } else {
        pos = joint->bone;
        start = pos;
        fn_1_442D8(&start, joint, JOINT_TRACK_POS, frame_a, 0);
        fn_1_442D8(&pos, joint, JOINT_TRACK_POS, frame_b, 0);
        lbl_8006D5A4(&start, &pos, &pos, t);
        lbl_8006E1B0(&pos, &pos);
    }

    mathutil_mtxA_set_translate_at(MTXA, pos.z, pos.y, pos.x);
    psvec_set(&joint->pos, MTXA[11], MTXA[7], MTXA[3]);

    lbl_8006DFC4(joint->bone_mtx);
    if (fn_1_442D8(&rot, joint, JOINT_TRACK_ROT, frame_b, 0)) {
        fn_1_442D8(&start, joint, JOINT_TRACK_ROT, frame_a, 0);
        lbl_8006D5A4(&start, &rot, &rot, t);
        if (skeleton->flags & 2) {
            rot.x = -rot.x;
            rot.y = -rot.y;
        }
        mathutil_mtxA_rotate_z((182.044449f * rot.z));
        mathutil_mtxA_rotate_y((182.044449f * rot.y));
        mathutil_mtxA_rotate_x((182.044449f * rot.x));
    } else {
        lbl_8006DFC4(joint->rest_mtx);
    }

    vec_set_xyz(&unit, 1.0f, 1.0f, 1.0f);
    vec_set_xyz(&joint->scale, 1.0f, 1.0f, 1.0f);
    fn_1_442D8(&unit, joint, JOINT_TRACK_SCALE, frame_a, 0);
    fn_1_442D8(&joint->scale, joint, JOINT_TRACK_SCALE, frame_b, 0);
    lbl_8006D5A4(&unit, &joint->scale, &joint->scale, t);
    joint->scale.x *= scale.x;
    joint->scale.y *= scale.y;
    joint->scale.z *= scale.z;

    if (joint->flags & 1) {
        fn_1_44A74(skeleton, joint);
    } else {
        lbl_8006DB74(joint->mtx);
        if (joint->parent != 0xFFFF) {
            lbl_8006DBAC(skeleton->joints[joint->parent].mtx);
            fn_8006E250(&joint->pos, &joint->pos);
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

s32 fn_1_442D8(Vec3 *out, SkeletonJoint *joint, u16 track, f32 frame, s32 previous) {
    s32 result = 0;
    (void)previous;

    EVAL_TRACK(track, out->x)
    EVAL_TRACK((u16)(track + 1), out->y)
    EVAL_TRACK((u16)(track + 2), out->z)
    return result;
}

void fn_1_44884(MotVec3 *dir) {
    MotVec3 side;
    MotVec3 up;
    MotVec3 *pu = &up;

    pu->x = lbl_801A6D00->mtxA[0][2];
    pu->y = lbl_801A6D00->mtxA[1][2];
    pu->z = lbl_801A6D00->mtxA[2][2];
    mathutil_vec_cross_prod(pu, dir, &side);
    lbl_8006D668(&side);
    mathutil_vec_cross_prod(dir, &side, pu);
    lbl_801A6D00->mtxA[0][0] = dir->x;
    lbl_801A6D00->mtxA[1][0] = dir->y;
    lbl_801A6D00->mtxA[2][0] = dir->z;
    lbl_801A6D00->mtxA[0][1] = side.x;
    lbl_801A6D00->mtxA[1][1] = side.y;
    lbl_801A6D00->mtxA[2][1] = side.z;
    lbl_801A6D00->mtxA[0][2] = pu->x;
    lbl_801A6D00->mtxA[1][2] = pu->y;
    lbl_801A6D00->mtxA[2][2] = pu->z;
}

void fn_1_449A8(Vec3 *target) {
    MotVec3 src;
    MotVec3 v;
    MotQuat q;
    TmpMtx m;
    MotQuat *p;

    p = (MotQuat *)lbl_801A6D00;
    src.x = p[0].x;
    src.y = p[1].x;
    src.z = p[2].x;

    lbl_8006DB74(&m);

    psvec_set(&v, mathutilData->mtxA[2][3], mathutilData->mtxA[1][3],
        mathutilData->mtxA[0][3]);

    fn_8006E978(&q, &src, target);
    mathutil_mtxA_from_quat(&q);
    lbl_8006DFC4(&m);

    mathutilData->mtxA[0][3] = v.x;
    mathutilData->mtxA[1][3] = v.y;
    mathutilData->mtxA[2][3] = v.z;
}

/* fn_1_44884, which MWCC inlines here */
/* retail translates mtxA in place (each fmadds result in its LC column register) */
void fn_1_44A74(Skeleton *skeleton, SkeletonJoint *joint) {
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
    lbl_8006DBAC(node->mtx);
    v.x = dx = joint->mtx[0][3] - lbl_801A6D00->mtxA[0][3];
    v.y = dy = joint->mtx[1][3] - lbl_801A6D00->mtxA[1][3];
    v.z = dz = joint->mtx[2][3] - lbl_801A6D00->mtxA[2][3];
    len = lbl_8006D0B4(mathutil_sum_of_sq_3(dx, dy, dz));
    lbl_8006D668(&v);
    fn_1_44884(&v);
    if (n > 1) {
        a = chain[0]->length;
        b = joint->length;
        bb = b * b;
        x = ((a * a) - bb + len * len) / (2.0f * len);
        if (a > x) {
            h = lbl_8006D0B4((a * a) - x * x);
        } else {
            x = a;
            h = 0.0f;
        }
        if (!(chain[0]->flags & 8)) {
            h = -h;
        }
        lbl_8006E1F0(&w, x, h, 0.0f);
        root = chain[1];
        pp->x = root->mtx[0][3] + w.x;
        pp->y = root->mtx[1][3] + w.y;
        pp->z = root->mtx[2][3] + w.z;
        lbl_8006D668(&w);
        fn_1_44884(&w);
        lbl_8006DB74(root->mtx);
        w.x = joint->mtx[0][3] - p.x;
        w.y = joint->mtx[1][3] - p.y;
        w.z = joint->mtx[2][3] - p.z;
        lbl_8006D668(&w);
        fn_1_44884(&w);
        mathutil_mtxA_set_translate(pp);
        lbl_8006DB74(chain[0]->mtx);
    } else {
        lbl_8006DB74(chain[0]->mtx);
    }
    s = joint->length;
    mathutil_mtxA_translate_x(s);
    if (joint->flags & 4) {
        lbl_8006D7B0();
    }
    lbl_8006DB74(joint->mtx);
}
