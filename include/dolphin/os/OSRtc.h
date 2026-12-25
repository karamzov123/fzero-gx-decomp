#ifndef DOLPHIN_OS_OSRTC_H
#define DOLPHIN_OS_OSRTC_H

#include "types.h"
#include <dolphin/types.h>

typedef struct OSSramEx {
    u8 flashID[2][12];
    u32 wirelessKeyboardID;
    u16 wirelessPadID[4];
    u8 dvdErrorCode;
    u8 _padding0;
    u8 flashIDCheckSum[2];
    u16 gbs;
    u8 _padding1[2];
} OSSramEx;

typedef struct OSSram {
    u16 checkSum;
    u16 checkSumInv;
    u32 ead0;
    u32 ead1;
    u32 counterBias;
    s8 displayOffsetH;
    u8 ntd;
    u8 language;
    u8 flags;
} OSSram;


typedef struct SramControlBlock {
    u8 sram[64];
    u32 offset;
    BOOL enabled;
    BOOL locked;
    BOOL sync;
    void (*callback)(void);
} SramControlBlock;
/* dol/os/OSRtc.c */
OSSram *__OSLockSram(void);
BOOL __OSSyncSram(void);
u32 OSGetSoundMode(void);
u32 OSGetProgressiveMode(void);
u8 OSGetLanguage(void);
u32 OSGetEuRgb60Mode(void);
void OSSetEuRgb60Mode(u32 on);

/* dol/os/OSRtc.c */
BOOL __OSReadROM(void *buffer, s32 length, s32 offset);
OSSramEx *__OSLockSramEx(void);

#endif
