#ifndef DOLPHIN_SISTEERING_H
#define DOLPHIN_SISTEERING_H

#include "types.h"

/* Per-channel transfer state of the steering wheel library. */
typedef struct SISteeringControl {
    u8 output[3];
    u8 input[9];
    u32 outputBytes;
    u32 inputBytes;
    void (*callback)(s32, s32);
    s32 status; /* also the channel's last SIReadSteering error */
    u8 pad1C[8];
    void (*proc)(s32);
} SISteeringControl;

extern SISteeringControl si_steering_control[4];
/* dol/si/SISteering.c */
s32 SIResetSteeringAsync(u32 channel, void (*callback)(s32, s32));

#endif
