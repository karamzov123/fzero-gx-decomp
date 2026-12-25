#ifndef GAME_ROB_H
#define GAME_ROB_H

/* A character on foot: the menus, the winners' podium, the interview (rob.c). Hand-owned. */

#include "types.h"
#include "layout_check.h"
#include "game/vec3.h"
#include "game/skeleton.h"
#include "game/character_part.h"
#include "dol/av_model_archive.h"
#include "game/motion_list.h"

/* A skeleton and the motions it can play. */
typedef struct RobSlot {
    /* 0x00 */ u16 motion;
    /* 0x04 */ u16 *skeleton_file;  /* .skl: starts with the joint count */
    /* 0x08 */ Skeleton *skeleton;
    /* 0x0C */ MotionArchive *motions;
    /* 0x10 */ MotaPose key;
    /* 0x1C */ s32 own_motion;      /* plays its own motion, not what the body's motion list says */
} RobSlot;
CHECK_SIZE(RobSlot, 0x20);

enum {
    ROB_BODY,
    ROB_HAND_R,
    ROB_HAND_L,
    ROB_FACE,
    ROB_LIP,
    ROB_EYE,
    ROB_SLOT_COUNT
};
#define ROB_ACCESSORY_COUNT 20

/* One frame of a .ltt lip file. */
typedef struct RobLipFrame {
    u32 vowel : 3;
    u32 volume : 29;
} RobLipFrame;

/* Speech: the voice that plays and the lip motion that goes with it. */
typedef struct RobSpeech {
    /* 0x00 */ s8 active;
    /* 0x01 */ s8 start;
    /* 0x02 */ s8 vowel;
    /* 0x03 */ s8 prev_vowel;
    /* 0x04 */ s32 count;
    /* 0x08 */ s32 length;
    /* 0x0C */ f32 blend;
    /* 0x10 */ f32 volume;
    /* 0x14 */ f32 prev_volume;
    /* 0x18 */ s32 index;
    /* 0x1C */ s32 archive;
    /* 0x20 */ void *file;
    /* 0x24 */ s32 frame_count;
    /* 0x28 */ RobLipFrame *frames;
    /* 0x2C */ char *name;
} RobSpeech;
CHECK_SIZE(RobSpeech, 0x30);

/* Rob.lod_mask and Rob.color_mask: which levels of detail and colors are loaded, the best level first */
#define ROB_LOD_MASK(lod) (0x80000000 >> (lod))
#define ROB_COLOR_MASK(color) (0x80000000 >> (color))
#define ROB_ALL_LODS 0xF8000000
#define ROB_ALL_COLORS 0xF0000000

/* Rob.flags */
#define ROB_CLOSEUP 0x8000000  /* the message board fills the view: drawn at once */
#define ROB_TURN_MODEL 0x10000000  /* its position and turn go into the skeleton */
#define ROB_NO_ACCESSORY_UPDATE 0x20000000
#define ROB_HIDDEN 0x40000000
#define ROB_STOPPED 0x80000000  /* its motions do not advance */

typedef struct Rob {
    /* 0x000 */ s32 loaded;
    /* 0x004 */ s32 archives[5];        /* archive of each level of detail, -1 for none */
    /* 0x018 */ u32 flags;
    /* 0x01C */ MotaList *motion_list;
    /* 0x020 */ void *motion_list_file; /* .mal */
    /* 0x024 */ s32 cleared_24;
    /* 0x028 */ s32 hand_motion;        /* the default motion of each slot */
    /* 0x02C */ s32 face_motion;
    /* 0x030 */ s32 lip_motion;
    /* 0x034 */ s32 eye_motion;
    /* 0x038 */ s32 accessory_motions[ROB_ACCESSORY_COUNT];
    /* 0x088 */ s32 character;
    /* 0x08C */ s32 lod;                /* 0 best */
    /* 0x090 */ s32 prev_lod;
    /* 0x094 */ u32 lod_mask;           /* levels that are loaded, from bit 31 down */
    /* 0x098 */ u8 color;
    /* 0x09C */ u32 color_mask;         /* colours that are loaded, from bit 31 down */
    /* 0x0A0 */ s16 rot_y;
    /* 0x0A2 */ s16 rot_x;
    /* 0x0A4 */ s16 rot_z;
    /* 0x0A8 */ Vec3 pos;
    /* 0x0B4 */ f32 height;
    /* 0x0B8 */ f32 scale;
    /* 0x0BC */ CharacterPart *parts[5];
    /* 0x0D0 */ s32 part_count[5];
    /* 0x0E4 */ AvModelArchive *models[5];
    /* 0x0F8 */ struct AvTextureList *textures[5][4];
    /* 0x148 */ RobSlot slots[ROB_SLOT_COUNT];
    /* 0x208 */ RobSlot accessories[ROB_ACCESSORY_COUNT];
    /* 0x488 */ RobSpeech speech;
    /* 0x4B8 */ u32 blink_wait;
    /* 0x4BC */ u32 texture_scroll[2];
    /* 0x4C4 */ u8 winner;                 /* podium: place in the results */
    /* 0x4C8 */ u8 pad_4C8[0xC];
    /* 0x4D4 */ Vec3 look_at;
} Rob;
CHECK_SIZE(Rob, 0x4E0);
CHECK_OFFSET(Rob, character, 0x88);
CHECK_OFFSET(Rob, slots, 0x148);
CHECK_OFFSET(Rob, speech, 0x488);

void rob_set_color(Rob *rob, u8 color);
void rob_preload(s32 character, u32 lod_mask, u32 color_mask);
void rob_load(Rob *rob, s32 character, u32 lod_mask, u32 color_mask);
void rob_load_without_arc(Rob *rob, s32 character, u32 lod_mask, u32 color_mask);
void rob_free(Rob *rob);
void RobExec(void *rob);        /* tasks */
void RobDispClip(void *rob);
void rob_draw(Rob *rob);
void rob_set_motion_by_name(Rob *rob, RobSlot *slot, const char *name);
void rob_blend_to_motion_by_name(Rob *rob, RobSlot *slot, const char *name, f32 blend);
char *rob_get_motion_name(RobSlot *slot);
s32 rob_is_motion_at_end(RobSlot *slot);
void rob_start_talk(Rob *rob, const char *name);
void rob_stop_talk(Rob *rob);
s16 rob_load_lip_archive(Rob *rob, s16 index);

#endif  // GAME_ROB_H
