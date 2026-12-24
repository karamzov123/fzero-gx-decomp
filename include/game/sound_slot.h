#ifndef GAME_SOUND_SLOT_H
#define GAME_SOUND_SLOT_H

#include "types.h"

/* A machine heard by one of the four players. camera.c picks the machine and its level, sound.c plays it. */
typedef struct SoundSlot {
    u8 flags;
    u8 id;    /* racer, 0xFF = none */
    u8 se_volume;
    u8 vol;
    s8 pan;
    u8 span;
    u8 engine_pitch;
    u8 pad_7;
    u16 engine_program;
    u8 volume;
    u8 pad_B;
    f32 dist_sq; /* squared distance to the camera */
    f32 pitch;
} SoundSlot;

extern SoundSlot sound_car_slots[4];
extern f32 car_drift_amounts[30];
extern f32 sound_car_dists_sq[30];

#endif
