#ifndef GAME_DRIVER_H
#define GAME_DRIVER_H

#include "types.h"
#include "layout_check.h"
#include "game/vec3.h"
#include "game/character_part.h"

/* A character sitting in a machine (three per machine) or shown on its own (one per character). driver.c. */
typedef struct Driver {
    /* 0x000 */ f32 mtx[4][3][4];
    /* 0x0C0 */ Vec3 hand_offset[2];
    /* 0x0D8 */ f32 head_roll;
    /* 0x0DC */ f32 yaw;
    /* 0x0E0 */ f32 roll;
    /* 0x0E4 */ f32 pitch;
    /* 0x0E8 */ u8 chara_id;
    /* 0x0E9 */ u8 in_custom_car; /* sits in a machine of kind 0x29 or later: offset and scaled by type */
    /* 0x0EA */ s16 rot_y;
    /* 0x0EC */ s16 rot_x;
    /* 0x0EE */ s16 rot_z;
    /* 0x0F0 */ Vec3 pos;
    /* 0x0FC */ CharacterPart *parts;
    /* 0x100 */ s32 part_count;
    /* 0x104 */ void *model;
    /* 0x108 */ void *textures;
    /* 0x10C */ f32 upper_arm;
    /* 0x110 */ f32 forearm;
    /* 0x114 */ Vec3 seat;
    /* 0x120 */ Vec3 seat_offset;
    /* 0x12C */ f32 joints[10][3][4];
} Driver;
CHECK_SIZE(Driver, 0x30C);

#endif  // GAME_DRIVER_H
