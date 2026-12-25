#ifndef DOLPHIN_SI_H
#define DOLPHIN_SI_H
#include "types.h"
#include <dolphin/os/OSContext.h>
#include <dolphin/os/OSInterrupt.h>
#include <dolphin/os/OSTime.h>

/* One report of a steering wheel. */
typedef struct SISteeringReport {
    u16 buttons;
    u8 flags;
    s8 wheel;
    u8 accel;
    u8 brake;
    u8 left_paddle;
    u8 right_paddle;
    s8 status;
} SISteeringReport;

#define SI_ERROR_UNDER_RUN 0x0001
#define SI_ERROR_OVER_RUN 0x0002
#define SI_ERROR_COLLISION 0x0004
#define SI_ERROR_NO_RESPONSE 0x0008
#define SI_ERROR_UNKNOWN 0x0040
#define SI_ERROR_BUSY 0x0080

/* the bits of a device type */
#define SI_TYPE_MASK 0x18000000u
#define SI_TYPE_GC 0x08000000u
#define SI_GC_WIRELESS 0x80000000
#define SI_GC_STANDARD 0x01000000
#define SI_WIRELESS_RECEIVED 0x40000000
#define SI_WIRELESS_IR 0x04000000
#define SI_WIRELESS_STATE 0x02000000
#define SI_WIRELESS_ORIGIN 0x00200000
#define SI_WIRELESS_FIX_ID 0x00100000
#define SI_WIRELESS_CONT_MASK 0x00080000
#define SI_WIRELESS_LITE 0x00040000
#define SI_WIRELESS_TYPE_ID (0x000f0000 | 0x00c0ff00)

/* SIProbe / SIGetType device types */
#define SI_GC_STEERING 0x08000000
#define SI_GC_CONTROLLER 0x09000000
#define SI_GC_RECEIVER 0x88000000
#define SI_GC_WAVEBIRD 0x8B100000

typedef void (*SICallback)(s32 chan, u32 sr, OSContext *context);

typedef void (*SITypeAndStatusCallback)(s32 chan, u32 type);

u32 SIDecodeType(u32 type);
u32 SIDisablePolling(u32 poll);
u32 SIEnablePolling(u32 poll);
BOOL SIEnablePollingInterrupt(BOOL enable);
BOOL SIGetResponse(s32 chan, void *data);
BOOL SIGetResponseRaw(s32 chan);
u32 SIGetTypeAsync(s32 chan, SITypeAndStatusCallback callback);
BOOL SIRegisterPollingHandler(__OSInterruptHandler handler);
u32 SISetXY(u32 x, u32 y);
BOOL SITransfer(s32 chan, void *output, u32 outputBytes, void *input, u32 inputBytes,
                SICallback callback, OSTime delay);
void SITransferCommands(void);
BOOL SIUnregisterPollingHandler(__OSInterruptHandler handler);
/* dol/si/SIBios.c */
BOOL SIBusy(void);
BOOL SIIsChanBusy(s32 chan);
void SIInit(void);
u32 SIGetStatus(s32 chan);
void SISetCommand(s32 chan, u32 command);
u32 SIGetType(s32 chan);
u32 SIProbe(s32 chan);
/* dol/si/SISamplingRate.c */
void SISetSamplingRate(u32 msec);
void SIRefreshSamplingRate(void);
/* dol/si/SISteeringAuto.c */
uintptr_t SISetSteeringSamplingCallback(uintptr_t callback);
void SIControlSteering(u32 channel, u32 command, s32 repeat);

/* dol/si/SIBios.c */
extern u32 __PADFixBits;
/* dol/si/SISteeringAuto.c */
extern u32 si_steering_enabled_bits;

/* dol/si/SISteeringAuto.c */
u32 SIReadSteering(u32 channel, SISteeringReport *response);

#endif
