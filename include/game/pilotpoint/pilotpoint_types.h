#ifndef GAME_PILOTPOINT_PILOTPOINT_TYPES_H
#define GAME_PILOTPOINT_PILOTPOINT_TYPES_H

#include "types.h"
#include "game/rob.h"

/* one reward entry of .data 0x2AB4: a part id and its flags */
typedef struct PPOffer {
    s16 id;
    u32 flags;
} PPOffer;

/* the rewards of this visit (.bss 0x110) */
typedef struct PPExchange {
    u32 flags;
    s16 cursor;
    s16 return_cursor;
    PPOffer offers[8];
    u32 flash_start_frame;
    u32 flash_time;
} PPExchange;

typedef struct PPVec {
    f32 x;
    f32 y;
    f32 z;
} PPVec;

/* camera eye and target */
typedef struct PPCamera {
    u32 flags;
    PPVec eye;
    PPVec target;
    u8 pad_1C[8];
} PPCamera;

typedef struct PPPilotModels {
    Rob robs[3];
} PPPilotModels;

/* fzgx:begin pilotpoint_password_init */
typedef struct PPRecord {
    u8 minutes;
    u8 seconds;
    u16 milliseconds;
    u8 car;
    u8 pad_5[0x3];
    u8 balance;
    u8 pad_9[0x15];
} PPRecord;

/* a scissor rectangle for a sprite's vertex callback */
typedef struct PPRect {
    s16 x, y, w, h;
} PPRect;

#endif
