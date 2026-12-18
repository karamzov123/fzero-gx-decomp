#ifndef GAME_REP_MEMCARD_TABLES_H
#define GAME_REP_MEMCARD_TABLES_H

#include "types.h"

/* rep_memcard.c's tables, which the machine selection also reads. */
typedef struct RepMemcardWindow {
    u16 unk_0;
    u8 pad_2[10];
    u16 unk_C;
    u16 unk_E;
    u16 unk_10;
    u16 unk_12;
    u16 unk_14;
} RepMemcardWindow;

typedef struct RepMemcardWindowSpec {
    u8 pad_0[44];
    RepMemcardWindow window;
    u8 pad_42[44];
} RepMemcardWindowSpec;

typedef struct RepMemcardPair {
    u32 unk_0;
    u32 unk_4;
} RepMemcardPair;

extern const u8 lbl_1_rodata_D5B8[6][6];
extern const RepMemcardWindowSpec lbl_1_rodata_D5DC[6];
extern const u32 lbl_1_rodata_D870[6];
extern const RepMemcardPair lbl_1_rodata_D888[6];
extern const u16 lbl_1_rodata_D8B8[8];

#endif
