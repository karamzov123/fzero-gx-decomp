#ifndef GAME_SOUND_SLOT_H
#define GAME_SOUND_SLOT_H

#include "types.h"

/* A machine heard by one of the four players. camera.c picks the machine and its level, sound.c plays it. */
typedef struct SoundSlot {
    u8 flags;
    u8 id;    /* racer, 0xFF = none */
    u8 unk_2;
    u8 vol;
    s8 unk_4;
    u8 unk_5;
    u8 unk_6;
    u8 pad_7;
    u16 unk_8;
    u8 unk_A;
    u8 pad_B;
    f32 unk_C; /* squared distance to the camera */
    f32 pitch;
} SoundSlot;

extern SoundSlot lbl_1_bss_6F1E4[4];
extern f32 lbl_1_bss_6F3A4[30];
extern f32 lbl_1_bss_6F524[30];

#endif
