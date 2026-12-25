#ifndef GAME_RACE_RESULT_H
#define GAME_RACE_RESULT_H

#include "types.h"
#include "game/machine_record.h"

/* RaceResult.flags */
#define RACE_RESULT_GRAND_PRIX 0x1  /* only the debug menu sets it */
#define RACE_RESULT_VS_BATTLE 0x2

/* What game.c keeps of a finished race for the interview, the winning run and the story screens. */

/* The racers in finishing order. */
typedef struct RaceResultEntry {
    MachineRecord *machine;  /* 0x0: NULL unless the racer drives a garage machine */
    u8 type;                 /* 0x4: the pilot ("TYPE" in the debug menus) */
    u8 car;                  /* 0x5: machine number, 41 and up for garage machines */
    u8 color;                /* 0x6: one bit, colour n is 1 << n (0x10 << n in a race) */
    u8 pad_7;
} RaceResultEntry;

typedef struct GamePlayer {
    void *name;
    u16 total_points;
    u16 total_destroy_count;       /* 0x06: sum of race_destroy_counts */
    u8 rank;         /* 0x08: from 0 */
    u8 race_points[5];
    u8 race_places[5];
    u8 race_destroy_counts[5];
    u16 max_speeds[5];
    u16 cleared_halfword_22;
    u32 race_times[5];
    u32 best_lap_times[5];
    u16 race_scores[5];
    u8 pad_56[0x2];
    u32 lap_times[8]; /* 0x58 */
    u32 total_score;
    u8 body;
    u8 cockpit;
    u8 booster;
    u8 pad_7F[0x1];
    u8 stock_car;
    u8 balance;
    u8 car;
    u8 prev_rank;
    s16 place_points;
    s16 destroy_points;
    s16 total_time_points;
    u16 cleared_halfword_8A;
    s16 safe_driving_points;
    s16 booster_points;
    u32 champion_points;
    u32 target_time_points;
    s16 max_speed_points;
    u16 cleared_halfword_9A;
    s16 special_points;
    u16 win_count;
} GamePlayer;        /* 0xA0 */

typedef struct RaceResult {
    RaceResultEntry entries[30];  /* 0x000 */
    GamePlayer player;            /* 0x0F0: the player's own result */
    u8 next_game_mode;
    u8 flags;                     /* 0x191: RACE_RESULT_* */
    u8 player_count;              /* 0x192 */
    u8 pad_193;
    u8 order[4];                  /* 0x194: player number by finishing position */
} RaceResult;                     /* 0x198 */

extern RaceResult game_race_result;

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

extern TicketMessage game_prize_message;

/* A starting grid slot, as a replay stores it. */
typedef struct GridSlot {
    u8 is_player;  /* 0x0 */
    u8 car;        /* 0x1 */
    u8 color;      /* 0x2: players only */
    u8 balance;      /* 0x3 */
    u8 car_index;
} GridSlot;

extern GridSlot game_grid_slots[30];

#endif
