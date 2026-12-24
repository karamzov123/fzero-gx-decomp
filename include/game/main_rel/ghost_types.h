#ifndef GAME_MAIN_REL_GHOST_TYPES_H
#define GAME_MAIN_REL_GHOST_TYPES_H

#include "types.h"
#include "layout_check.h"
#include "game/main_rel/car_progress.h"

/* A recorded run. The memory card, staff ghost and story ghost files hold a GhostData as it is here. */
typedef struct GhostHeader {
    /* 0x00 */ u8 car;
    /* 0x01 */ u8 course;
    /* 0x02 */ u8 shifted_balance; /* always 0: the balance shifted left by 8 bits */
    /* 0x03 */ u8 is_used;
    /* 0x04 */ u8 has_parts;       /* 1: a garage machine made of the three parts below */
    /* 0x05 */ u8 body;
    /* 0x06 */ u8 cockpit;
    /* 0x07 */ u8 booster;
    /* 0x08 */ char name[0x10];
    /* 0x18 */ u16 frame_num;
    /* 0x1A */ u8 pad_1A[2];
    /* 0x1C */ CarTime total_time;
} GhostHeader;

CHECK_SIZE(GhostHeader, 0x28);

/* One sample. The three coordinates are packed into two words (ghost_pack_pos). */
typedef struct GhostFrame {
    /* 0x0 */ u8 frame_delta;   /* frames since the previous sample */
    /* 0x1 */ s8 lap;
    /* 0x2 */ u8 pitch;         /* the high byte of the angle, as is roll */
    /* 0x3 */ u8 roll;
    /* 0x4 */ s16 yaw;
    /* 0x6 */ u16 lap_progress; /* 0xFFFF: a whole lap */
    /* 0x8 */ u32 pos_packed[2];
} GhostFrame;

CHECK_SIZE(GhostFrame, 0x10);

#define GHOST_MAX_FRAMES 1000

typedef struct GhostData {
    GhostHeader header;
    GhostFrame frames[GHOST_MAX_FRAMES];
} GhostData;

CHECK_SIZE(GhostData, 0x3EA8);

#endif
