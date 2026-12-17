#ifndef GAME_SOUND_STREAMS_H
#define GAME_SOUND_STREAMS_H

/* The two ADX streams every module plays music and voices through. sound_system_init (sound.c) allocates and
   clears the block (0x974A0 bytes) and creates both players on its own work areas; modules re-create a player
   that was destroyed. Hand-owned. */
#include "types.h"

struct ADXTHandle;

typedef struct SoundStreams {
    /* +0x00000 */ struct ADXTHandle *bgm;
    /* +0x00004 */ struct ADXTHandle *voice;
    /* +0x00008 */ u32 unk_8; /* cleared with the block, no reader found */
    /* +0x0000C */ u32 unk_C;
    /* +0x00010 */ u8 bgm_work[0x4A248];   /* ADXT_Create work area of bgm */
    /* +0x4A258 */ u8 voice_work[0x4A248]; /* ADXT_Create work area of voice */
    /* +0x944A0 */ u8 unk_944A0[0x3000];   /* passed with the voice player to fn_80051E64 */
} SoundStreams;

extern SoundStreams *lbl_1_bss_6EAD0;
extern u32 lbl_1_bss_6EAB4; /* sound.c: stop and fade request bits, cleared as they are handled */

#endif
