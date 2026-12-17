#ifndef GAME_RACE_RESULT_H
#define GAME_RACE_RESULT_H

#include "types.h"

/* What game.c keeps of a finished race for the interview, the winning run and the story screens. */

typedef struct MachinePart {
    u8 id;
    u8 pad_1[7];
} MachinePart;

/* A garage machine, as fn_1_36AD0 returns them (0x81C0 bytes). flags: 0x80000000 = in use, 0x40000000 = built from
 * parts; without the second one `car` is the number of a stock machine. */
typedef struct MachineRecord {
    u32 flags;             /* 0x0000 */
    u8 unk_4;
    u8 unk_5;
    u8 unk_6;
    u8 unk_7;
    u8 pad_8[0x8198];
    u8 car;                /* 0x81A0 */
    u8 pad_81A1[3];
    MachinePart parts[3];  /* 0x81A4: body, cockpit, booster */
    u8 pad_81BC[4];
} MachineRecord;

/* The racers in finishing order. */
typedef struct RaceResultEntry {
    MachineRecord *machine;  /* 0x0: NULL unless the racer drives a garage machine */
    u8 type;                 /* 0x4: the pilot ("TYPE" in the debug menus) */
    u8 car;                  /* 0x5: machine number, 41 and up for garage machines */
    u8 color;                /* 0x6: one bit, colour n is 1 << n (0x10 << n in a race) */
    u8 pad_7;
} RaceResultEntry;

typedef struct GamePlayer {
    u32 unk_0;
    u16 unk_4;
    u16 unk_6;       /* 0x06: sum of unk_13 */
    u8 rank;         /* 0x08: from 0 */
    u8 unk_9[5];
    u8 unk_E[5];
    u8 unk_13[5];
    u16 unk_18[5];
    u16 unk_22;
    u32 unk_24[5];
    u32 unk_38[5];
    u16 unk_4C[5];
    u8 pad_56[0x2];
    u32 unk_58;
    u8 pad_5C[0x1C];
    u32 unk_78;
    u8 unk_7C;
    u8 unk_7D;
    u8 unk_7E;
    u8 pad_7F[0x1];
    u8 unk_80;
    u8 unk_81;
    u8 unk_82;
    u8 unk_83;
    u16 unk_84;
    s16 unk_86;
    u16 unk_88;
    u16 unk_8A;
    s16 unk_8C;
    s16 unk_8E;
    u32 unk_90;
    u32 unk_94;
    s16 unk_98;
    u16 unk_9A;
    s16 unk_9C;
    u16 unk_9E;
} GamePlayer;        /* 0xA0 */

typedef struct RaceResult {
    RaceResultEntry entries[30];  /* 0x000 */
    GamePlayer player;            /* 0x0F0: the player's own result */
    u8 unk_190;
    u8 flags;                     /* 0x191: 2 = VS battle */
    u8 player_count;              /* 0x192 */
    u8 pad_193;
    u8 order[4];                  /* 0x194: player number by finishing position */
} RaceResult;                     /* 0x198 */

extern RaceResult lbl_1_bss_525C;

/* The "arrived at the shop" box (ticket_control, disp_ticket_message). It shows one page per item won: the tickets,
 * then the staff ghost, the story chapter, the music, the cars, the parts and the arcade courses. */
typedef struct TicketMessage {
    u16 tickets;             /* 0x00 */
    u8 part_count;           /* 0x02 */
    u8 car_count;            /* 0x03 */
    u8 cars[4];              /* 0x04 */
    u16 parts[4];            /* 0x08 */
    u16 x;                   /* 0x10 */
    u16 y;                   /* 0x12 */
    f32 width;               /* 0x14 */
    f32 height;              /* 0x18 */
    f32 open;                /* 0x1C: 0 closed, 1 open */
    char text[0xC0];         /* 0x20 */
    u8 timer;                /* 0xE0: frames on this page; 120 starts closing it */
    u8 page;                 /* 0xE1 */
    u8 active;               /* 0xE2 */
    u8 staff_ghost;          /* 0xE3: course, 0xFF for none */
    u8 arcade_count;         /* 0xE4 */
    u8 chapter;              /* 0xE5: story chapter, 0xFF for none */
    u8 arcade_courses[5];    /* 0xE6 */
    u8 music;                /* 0xEB: 0xFF for none */
} TicketMessage;             /* 0xEC */

extern TicketMessage lbl_1_bss_5138;

/* A starting grid slot, as a replay stores it. */
typedef struct GridSlot {
    u8 is_player;  /* 0x0 */
    u8 car;        /* 0x1 */
    u8 color;      /* 0x2: players only */
    u8 unk_3;
    u8 unk_4;
} GridSlot;

extern GridSlot lbl_1_bss_26B80[30];

#endif
