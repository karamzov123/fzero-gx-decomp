#ifndef GAME_MOTION_LIST_H
#define GAME_MOTION_LIST_H

/* Motion lists (.mal files, motasglist.c): the motions a character's body can play, and which motion the hands, the
 * face, the eyes and so on play at each frame of them. Hand-owned. */

#include "types.h"
#include "layout_check.h"
#include "game/skeleton.h"

/* MotaKey.flags */
#define MOTA_KEY_FREE_RUNNING 0x2  /* the motion plays by itself, not at the frame value gives */
#define MOTA_KEY_KEEP 0x4          /* keep the key the slot has */

/* From this frame on, a slot plays this motion. */
typedef struct MotaKey {
    /* 0x00 */ u16 flags;   /* MOTA_KEY_* */
    /* 0x02 */ u16 frame;
    /* 0x04 */ s16 value;   /* in 1/10000, when the motion does not change */
    /* 0x06 */ u8 slot;     /* which slot; see motasglist_for_each_key_of_type */
    /* 0x07 */ u8 pad_7;
    /* 0x08 */ u32 motion;  /* offset of its name, then the motion's number plus one */
    /* 0x0C */ u16 left;    /* keys of a list that is being edited form a tree; 0xFFFF: none */
    /* 0x0E */ u16 right;
} MotaKey;
CHECK_SIZE(MotaKey, 0x10);

/* The keys of one slot during one motion. */
typedef struct MotaKeyRange {
    /* 0x00 */ u8 unused_byte;
    /* 0x01 */ u8 count;
    /* 0x02 */ u16 start;
} MotaKeyRange;

typedef struct MotaMotion {
    /* 0x00 */ u16 copied_00;
    /* 0x02 */ u16 motion;  /* number in the motion archive */
    /* 0x04 */ u8 copied_04;
    /* 0x05 */ u8 copied_05;
    /* 0x06 */ u16 copied_06;
    /* 0x08 */ u16 copied_08;
    /* 0x0A */ u16 copied_0A;
    /* 0x0C */ u16 copied_0C;
    /* 0x0E */ u16 copied_0E;
    /* 0x10 */ u16 cleared_10;
    /* 0x12 */ u16 unused_12;
    /* 0x14 */ f32 copied_float_14;
    /* 0x18 */ f32 copied_float_18;
    /* 0x1C */ u32 name;    /* offset in the list's names */
    /* 0x20 */ u32 copied_20;
    /* 0x24 */ u32 copied_24;
    /* 0x28 */ MotaKeyRange *key_ranges;    /* one per slot */
    /* 0x2C */ u32 cleared_2C;
    /* 0x30 */ struct MotaMotion *next;     /* when the motions are not in one array */
} MotaMotion;
CHECK_SIZE(MotaMotion, 0x34);

typedef struct MotaGroup {
    /* 0x00 */ char *name;
    /* 0x04 */ MotaMotion *motions;
    /* 0x08 */ u16 count;
    /* 0x0A */ u16 current;
} MotaGroup;
CHECK_SIZE(MotaGroup, 0xC);

enum {
    MOTA_ARRAY = 1,             /* the motions are in one array */
    MOTA_SHARED_SKELETON = 2,   /* the skeleton belongs to somebody else */
    MOTA_FILE = 4               /* made from a .mal file; its keys are sorted by frame */
};

typedef struct MotaList {
    /* 0x00 */ u8 character;
    /* 0x01 */ u8 slot_count;
    /* 0x02 */ u16 flags;
    /* 0x04 */ MotionArchive *archive;
    /* 0x08 */ Skeleton *skeleton;
    /* 0x0C */ MotaMotion *motions;
    /* 0x10 */ u16 motion_count;
    /* 0x12 */ u16 group;       /* the group that plays */
    /* 0x14 */ char *names;
    /* 0x18 */ u32 copied_18;
    /* 0x1C */ u16 *skeleton_file;
    /* 0x20 */ MotaKey *keys;
    /* 0x24 */ u16 key_count;
    /* 0x26 */ u8 group_count;
    /* 0x27 */ u8 cleared_27;
    /* 0x28 */ MotaGroup *groups;
    /* 0x2C */ MotaKey *current_keys;   /* of each slot: the key at or before this frame, */
    /* 0x30 */ MotaKey *next_keys;      /* and the one after it */
    /* 0x34 */ MotaGroup *extra_groups; /* numbered from extra_group_base */
    /* 0x38 */ void *freed_extra_block;
    /* 0x3C */ MotaKey *extra_keys;
    /* 0x40 */ char *extra_names;
    /* 0x44 */ u32 cleared_44;
    /* 0x48 */ u16 cleared_48;
    /* 0x4A */ u16 extra_key_count;
    /* 0x4C */ u8 extra_group_base;
    /* 0x4D */ u8 pad_4D[0x13];
} MotaList;
CHECK_SIZE(MotaList, 0x60);
CHECK_OFFSET(MotaList, extra_keys, 0x3C);

/* What a slot plays now. */
typedef struct MotaPose {
    /* 0x00 */ u16 motion;
    /* 0x02 */ u16 next_motion; /* one more than the motion number, 0 for none */
    /* 0x04 */ f32 value;       /* how far it is from the first to the next motion */
    /* 0x08 */ u16 flags;
    /* 0x0A */ u16 pad_A;
} MotaPose;

/* Turns the name of a motion into its number plus one. */
typedef u16 (*MotaNameCallback)(void *arg, const char *name);

void motasglist_for_each_key_of_type(MotaList *list, int slot, MotaNameCallback callback, void *arg);
void motasglist_set_motion_table(MotaList *list, MotionArchive *archive);
void motasglist_free(MotaList *list);
MotaGroup *motasglist_get_track(MotaList *list, s32 index);
MotaMotion *motasglist_get_track_item(MotaList *list, s32 group, s32 index);
void motasglist_update(MotaList *list);
void motasglist_interp_keys(MotaList *list, u32 slot, MotaPose *pose);

#endif  // GAME_MOTION_LIST_H
