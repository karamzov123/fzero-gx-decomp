#ifndef REL_INTERVIEW_SOUND_STATE_H
#define REL_INTERVIEW_SOUND_STATE_H

#include "types.h"

/* lbl_1_bss_6EAD0 holds a pointer to the sound state; its first two words are the BGM and voice ADXT handles */
typedef struct IvSound {
    u32 first;
    u32 second;
} IvSound;
extern IvSound *lbl_1_bss_6EAD0;

#endif
