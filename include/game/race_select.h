#ifndef GAME_RACE_SELECT_H
#define GAME_RACE_SELECT_H

/* The race setup the selection screens build and the race, menus, ghosts and memory card read
   (lbl_1_bss_8B3A0, main_rel .bss, defined in sel_static.c; 0x14C bytes). Hand-owned. */
#include "types.h"

/* one player's choice; the card stores the four of them as one 0x80-byte block */
typedef struct RaceSelectPlayer {
    /* +0x00 */ s16 unk_0;
    /* +0x02 */ s16 car; /* -1 while nothing is chosen */
    /* +0x04 */ u8 pad_4[0x4];
    /* +0x08 */ u8 unk_8;
    /* +0x09 */ u8 pad_9[0x17];
} RaceSelectPlayer;

/* a place in the machine grid */
typedef struct RaceSelectCell {
    s16 unk_0;
    s16 unk_2;
} RaceSelectCell;

typedef struct RaceSelectSlot {
    s16 value;
    u8 pad_2[0x2];
} RaceSelectSlot;

typedef struct RaceSelectRecord {
    s16 unk_0;
    u8 pad_2[0x1A];
} RaceSelectRecord;

/* one entry (0x94 bytes) of the table RaceSelect.courses points to */
typedef struct RaceSelectCourse {
    /* +0x00 */ RaceSelectSlot unk_0[5];
    /* +0x14 */ s16 unk_14; /* the active one of unk_0 */
    /* +0x16 */ u8 unk_16;
    /* +0x17 */ u8 unk_17;
    /* +0x18 */ u8 pad_18;
    /* +0x19 */ u8 unk_19;
    /* +0x1A */ u8 unk_1A;
    /* +0x1B */ u8 pad_1B[0x5];
    /* +0x20 */ u16 unk_20;
    /* +0x22 */ u8 unk_22;
    /* +0x23 */ u8 pad_23;
    /* +0x24 */ RaceSelectRecord unk_24[4];
} RaceSelectCourse;

typedef struct RaceSelect {
    /* +0x000 */ s16 mode;
    /* +0x002 */ s16 unk_2;
    /* +0x004 */ s16 unk_4;
    /* +0x006 */ s16 unk_6;
    /* +0x008 */ s16 unk_8;
    /* +0x00A */ s16 unk_A;
    /* +0x00C */ RaceSelectPlayer players[4];
    /* +0x08C */ s16 group;
    /* +0x08E */ s16 column;
    /* +0x090 */ s16 unk_90;
    /* +0x092 */ s16 unk_92;
    /* +0x094 */ u32 flags;
    /* +0x098 */ u32 player_bits; /* bit 31 - player */
    /* +0x09C */ s16 unk_9C;
    /* +0x09E */ u8 port; /* controller in charge */
    /* +0x09F */ u8 level[4]; /* per player, 0..100 */
    /* +0x0A3 */ u8 pad_A3;
    /* +0x0A4 */ RaceSelectCourse *courses; /* indexed by screen id - 14 */
    /* +0x0A8 */ u8 pad_A8[0x8];
    /* +0x0B0 */ RaceSelectCell cursor[4];
    /* +0x0C0 */ RaceSelectCell repeat[4];
    /* +0x0D0 */ RaceSelectCell anchor[4];
    /* +0x0E0 */ u32 unk_E0[4]; /* frame counts taken from lbl_801A66A0 */
    /* +0x0F0 */ u32 start_time[4];
    /* +0x100 */ s32 unk_100[4];
    /* +0x110 */ s32 unk_110[4];
    /* +0x120 */ u32 unk_120;
    /* +0x124 */ u32 unk_124;
    /* +0x128 */ u8 unk_128;
    /* +0x129 */ u8 unk_129;
    /* +0x12A */ u8 unk_12A;
    /* +0x12B */ u8 unk_12B;
    /* +0x12C */ s16 unk_12C;
    /* +0x12E */ s16 unk_12E;
    /* +0x130 */ s16 unk_130;
    /* +0x132 */ s16 unk_132;
    /* +0x134 */ s16 unk_134;
    /* +0x136 */ s16 unk_136;
    /* +0x138 */ s16 unk_138;
    /* +0x13A */ s16 unk_13A;
    /* +0x13C */ s16 unk_13C;
    /* +0x13E */ u8 pad_13E[0x2];
    /* +0x140 */ u32 flags_140;
    /* +0x144 */ s16 step;
    /* +0x146 */ s16 value;
    /* +0x148 */ s16 limit;
    /* +0x14A */ u8 pad_14A[0x2];
} RaceSelect;

#ifdef __MWERKS__
typedef char RaceSelectCourseSizeCheck[sizeof(RaceSelectCourse) == 0x94 ? 1 : -1];
typedef char RaceSelectSizeCheck[sizeof(RaceSelect) == 0x14C ? 1 : -1];
#endif

extern RaceSelect lbl_1_bss_8B3A0;

#endif
