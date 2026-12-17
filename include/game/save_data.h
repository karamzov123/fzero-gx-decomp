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

/* One controller kind's bindings. button: steer, brake, accel and view pairs; stick: the inputs of pitch, side and
 * three requests of PadControl (game/pad_state.h). */
typedef struct PadConfig {
    u16 button[4];
    u32 stick[5];
} PadConfig;

typedef struct SaveData {
    u16 card_serial_32;         /* 0x0000: the memory card's serial number, in four halfwords */
    u8 rumble_mask;             /* 0x0002: bit n enables rumble for player n */
    u8 display_mode;            /* 0x0003: argument of fn_1_A6840; 0 or 1 */
    u8 pad_4[2];
    u16 card_serial_48;         /* 0x0006 */
    StickPoint cal_gate[4][8];  /* 0x0008 */
    StickRange cal_center[4];   /* 0x0048 */
    PadConfig pad_cfg[4][3];    /* 0x0050 */
    u16 card_serial_0;          /* 0x01A0 */
    u8 pad_1A2[0x1E];
    u8 scrambled[0x5360];       /* 0x01C0: lbl_1_bss_7F0C0 as fn_1_F85A0 writes it and fn_1_F8918 reads it */
    u16 card_serial_16;         /* 0x5520 */
    char name[0x20];            /* 0x5522: player name, Shift-JIS */
    StickRange cal_max[4];      /* 0x5542 */
    StickRange cal_dead[4];     /* 0x554A */
    u8 pad_5552[4];
    u8 unk_5556[4];             /* 0x5556: copy of lbl_1_data_2B60 */
    u8 pad_555A[0x68];
    u8 unk_55C2[0x41E];         /* 0x55C2: the block lbl_1_bss_718C0 points to */
} SaveData;                     /* 0x59E0 */

/* Serialized race-select standings stored at SaveData.unk_55C2 (an odd halfword):
 * packed calendar timestamp from fn_1_C3688(), followed by 0x8A bytes mirroring
 * RaceSelect.level, RaceSelect.group (6 bytes) and RaceSelect.players[4]. */
typedef struct SaveRaceSelect {
    u32 timestamp;               /* 0x00 */
    u8 level[4];                 /* 0x04 */
    u8 group[6];                 /* 0x08 */
    RaceSelectPlayer players[4]; /* 0x0E */
} SaveRaceSelect;

extern SaveRaceSelect *lbl_1_bss_718C0;
extern SaveData lbl_1_bss_718E0;

extern StickPoint lbl_1_data_2AC0[4][8]; /* live SaveData.cal_gate */
extern StickRange lbl_1_data_2B40[4];    /* live SaveData.cal_center */
extern StickRange lbl_1_data_2B50[4];    /* live SaveData.cal_max */
extern StickRange lbl_1_data_2B58[4];    /* live SaveData.cal_dead */
extern u8 lbl_1_data_2B60[4];            /* live SaveData.unk_5556; car.c picks a handling routine by it */
extern PadConfig lbl_1_bss_AA0[4][3];    /* live SaveData.pad_cfg */

#endif
