#ifndef GAME_SOUND_SLOT_H
#define GAME_SOUND_SLOT_H

#include "types.h"

/* SoundSlot.flags */
#define SOUND_SLOT_NEW_CAR 0x1  /* the slot has changed its car in this frame */
#define SOUND_SLOT_GLIDE_PITCH 0x2  /* the engine pitch moves in steps of 4 */
#define SOUND_SLOT_JUMP_PLATE 0x4  /* the jump plate has sounded */
#define SOUND_SLOT_AIR 0x8  /* the wind of a machine in the air sounds */
#define SOUND_SLOT_DRIFT 0x10  /* the drift sounds */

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
