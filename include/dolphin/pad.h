#ifndef DOLPHIN_PAD_H
#define DOLPHIN_PAD_H

#include "types.h"
#include <dolphin/types.h>

typedef struct PADStatus {
    u16 button;
    s8 stickX;
    s8 stickY;
    s8 substickX;
    s8 substickY;
    u8 triggerLeft;
    u8 triggerRight;
    u8 analogA;
    u8 analogB;
    s8 err;
} PADStatus;

u32 PADRead(PADStatus *status);
BOOL PADReset(u32 mask);
BOOL PADRecalibrate(u32 mask);
void PADClamp(PADStatus *status);
/* dol/pad/Pad.c */
void PADControlAllMotors(u32 *commands);
#define PAD_MOTOR_STOP 0
#define PAD_MOTOR_RUMBLE 1
#define PAD_MOTOR_STOP_HARD 2
void PADControlMotor(s32 chan, u32 command);
void PADSetAnalogMode(u32 mode);
BOOL __PADDisableRecalibration(BOOL disable);

/* dol/pad/Pad.c */
extern u32 __PADSpec;

/* dol/pad/Pad.c */
BOOL PADInit(void);

#endif
