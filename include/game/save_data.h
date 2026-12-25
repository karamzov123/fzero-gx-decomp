#ifndef GAME_SAVE_DATA_H
#define GAME_SAVE_DATA_H

#include "types.h"
#include "game/race_select.h"

/* main.rel's copy of the game save file, and the live controller settings it keeps. */

typedef struct StickPoint {
    s8 x;
    s8 y;
} StickPoint;

typedef struct StickRange {
    u8 x;
    u8 y;
} StickRange;

/* One controller kind's bindings. axis_bindings: steer, slide, pitch and view pairs; button_bindings: the inputs of accel, brake and
 * three requests of PadControl (game/pad_state.h). */
typedef struct PadConfig {
    u16 axis_bindings[4];
    u32 button_bindings[5];
} PadConfig;

typedef struct SaveData {
    u16 card_serial_32;         /* 0x0000: the memory card's serial number, in four halfwords */
    u8 rumble_mask;             /* 0x0002: bit n enables rumble for player n */
    u8 screen_mode;            /* 0x0003: argument of screen_set_mode; 0 or 1 */
    u8 pad_4[2];
    u16 card_serial_48;         /* 0x0006 */
    StickPoint cal_gate[4][8];  /* 0x0008 */
    StickRange cal_stick_dead[4];   /* 0x0048 */
    PadConfig pad_cfg[4][3];    /* 0x0050 */
    u16 card_serial_0;          /* 0x01A0 */
    u8 pad_1A2[0x1E];
    u8 scrambled[0x5360];       /* 0x01C0: game_progress as game_progress_scramble writes it and game_progress_unscramble reads it */
    u16 card_serial_16;         /* 0x5520 */
    char name[0x20];            /* 0x5522: player name, Shift-JIS */
    StickRange cal_wheel_max[4];      /* 0x5542 */
    StickRange cal_wheel_dead[4];     /* 0x554A */
    u8 pad_5552[4];
    u8 wheel_steering_settings[4];             /* 0x5556: copy of pad_wheel_steering_settings */
    u8 pad_555A[0x68];
    u8 race_settings[0x41E];         /* 0x55C2: the block memcard_race_settings points to */
} SaveData;                     /* 0x59E0 */

/* Serialized race-select standings stored at SaveData.race_settings (an odd halfword):
 * packed calendar timestamp from memcard_make_timestamp(), followed by 0x8A bytes mirroring
 * RaceSelect.balance, RaceSelect.cup (6 bytes) and RaceSelect.players[4]. */
typedef struct SaveRaceSelect {
    u32 timestamp;               /* 0x00 */
    u8 balance[4];                 /* 0x04 */
    u8 cup[6];                 /* 0x08 */
    RaceSelectPlayer players[4]; /* 0x0E */
} SaveRaceSelect;

extern SaveRaceSelect *memcard_race_settings;
extern SaveData memcard_game_data;

extern StickPoint pad_main_stick_gates[4][8]; /* live SaveData.cal_gate */
extern StickRange pad_main_stick_dead_zones[4];    /* live SaveData.cal_stick_dead */
extern StickRange pad_axis_max_ranges[4];    /* live SaveData.cal_wheel_max */
extern StickRange pad_axis_dead_zones[4];    /* live SaveData.cal_wheel_dead */
extern u8 pad_wheel_steering_settings[4];            /* live SaveData.wheel_steering_settings; car.c picks a handling routine by it */
extern PadConfig pad_configs[4][3];    /* live SaveData.pad_cfg */

#endif
