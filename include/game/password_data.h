#ifndef GAME_PASSWORD_DATA_H
#define GAME_PASSWORD_DATA_H

#include "types.h"

/* What the ranking password encodes, and the two texts made from it. */
typedef struct PasswordData {
    /* 0x00 */ u8 name[0x10];
    /* 0x10 */ u32 player_id_high;
    /* 0x14 */ u32 player_id_low;
    /* 0x18 */ u8 player_id_text[0x1C];
    /* 0x34 */ u32 time_ms;
    /* 0x38 */ u8 use_ax_car_number;
    /* 0x39 */ u8 car;
    /* 0x3A */ u8 body;
    /* 0x3B */ u8 cockpit;
    /* 0x3C */ u8 booster;
    /* 0x3D */ u8 course_id;
    /* 0x3E */ u8 balance;
    /* 0x3F */ u8 password[0x19];
} PasswordData; /* 0x58 */

#endif
