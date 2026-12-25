#ifndef GAME_PILOTPOINT_PILOTPOINT_TYPES_H
#define GAME_PILOTPOINT_PILOTPOINT_TYPES_H

#include "types.h"
#include "game/rob.h"

/* PPOffer.flags */
#define OFFER_SOLD_OUT 0x1
#define OFFER_SAME_CHOICE 0x2  /* sold together with the one before */
#define OFFER_EXIT 0x4
#define OFFER_PART 0x8
#define OFFER_PILOT 0x10
#define OFFER_LAST_OF_ROW 0x20
#define OFFER_BOUGHT 0x40

/* PPExchange.flags */
#define EXCHANGE_PILOT_FLASHES 0x20000000
#define EXCHANGE_PART_FLASHES 0x40000000
#define EXCHANGE_ON_EXIT 0x80000000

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

/* a scissor rectangle for a sprite's vertex callback */
#endif
