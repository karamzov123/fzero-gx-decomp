#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/os/OSContext.h>
#include <dolphin/os/OSInterrupt.h>
#include <dolphin/os/OSReset.h>
#include <dolphin/si.h>
#include <dolphin/pad.h>
#include "sdk_addresses.h"
#include "ppc_intrinsics.h"
extern void SISetCommand(s32 chan, u32 command);
extern BOOL SIBusy(void);
extern u32 SIGetType(s32 chan);
extern void SIRefreshSamplingRate(void);
extern BOOL SIIsChanBusy(s32 chan);
extern u32 SIGetStatus(s32 chan);
#include "version.h"

/* SDK assertions: checked in the debug library, empty statements in this release one. */
#define ASSERTMSG(cond, msg) ((void)0)

typedef void (*SPECCallback)(s32, PADStatus *, u32 *);
typedef void (*PADSamplingCallback)(void);

extern u32 lbl_801A6818;
extern u32 lbl_801A699C;
extern u32 lbl_801A69A0;
extern void (*lbl_801A69A4)(void);

AT_EXTERN u8 __gUnknown800030E3 AT_ADDRESS(FZGX_ADDR___gUnknown800030E3);
AT_EXTERN u16 __OSWirelessPadFixMode AT_ADDRESS(FZGX_ADDR___OSWirelessPadFixMode);

static BOOL Initialized;
static u32 EnabledBits;
static u32 ResettingBits;
static u32 RecalibrateBits;
static u32 WaitingBits;
static u32 CheckingBits;
static u32 PendingBits;
#if VERSION == VERSION_PAL
static u32 BarrelBits;
#endif

static u32 Type[4];
static PADStatus Origin[4];
static u32 CmdProbeDevice[4];

u32 __PADSpec;

void *memset(void *dst, int val, unsigned long size);
void OSRegisterVersion(const char *id);
void OSRegisterResetFunction(OSResetFunctionInfo *info);
void OSClearContext(OSContext *context);
void OSSetCurrentContext(OSContext *context);

void UpdateOrigin(s32 chan);
void PADOriginCallback(s32 chan, u32 error, OSContext *context);
void PADOriginUpdateCallback(s32 chan, u32 error, OSContext *context);
void PADProbeCallback(s32 chan, u32 error, OSContext *context);
void PADTypeAndStatusCallback(s32 chan, u32 type);
void PADReceiveCheckCallback(s32 chan, u32 type);
BOOL PADReset(u32 mask);
BOOL PADRecalibrate(u32 mask);
BOOL PADInit(void);
u32 PADRead(PADStatus *status);
void PADControlAllMotors(u32 *commands);
void PADControlMotor(s32 chan, u32 command);
void PADSetSpec(u32 spec);
void SPEC0_MakeStatus(s32 chan, PADStatus *status, u32 data[2]);
void SPEC1_MakeStatus(s32 chan, PADStatus *status, u32 data[2]);
void SPEC2_MakeStatus(s32 chan, PADStatus *status, u32 data[2]);
void PADSetAnalogMode(u32 mode);
BOOL OnReset_Pad(BOOL final);

#if VERSION == VERSION_PAL
const char *__PADVersion = "<< Dolphin SDK - PAD\trelease build: Aug  6 2003 04:30:02 (0x2301) >>";
#else
const char *__PADVersion = "<< Dolphin SDK - PAD\trelease build: Sep  5 2002 05:34:02 (0x2301) >>";
#endif
static s32 ResettingChan = 32;
static u32 XPatchBits = 0xF0000000;
static u32 AnalogMode = 0x00000300;
static u32 Spec = 5;
static SPECCallback MakeStatus = SPEC2_MakeStatus;
static u32 CmdReadOrigin = 0x41 << 24;
static u32 CmdCalibrate = 0x42 << 24;
static OSResetFunctionInfo ResetFunctionInfo = {OnReset_Pad, 127};
void SamplingHandler_Pad(__OSInterrupt interrupt, OSContext *context);
PADSamplingCallback PADSetSamplingCallback_Pad(PADSamplingCallback callback);
BOOL __PADDisableRecalibration(BOOL disable);
void (*AIRegisterDMACallback(void (*callback)(void)))(void);

static inline void PADEnable(s32 chan) {
    u32 cmd;
    u32 chanBit;
    u32 data[2];
    chanBit = 0x80000000 >> chan;
    EnabledBits |= chanBit;
    SIGetResponse(chan, data);
    cmd = (0x40 << 16) | AnalogMode;
    SISetCommand(chan, cmd);
    SIEnablePolling(EnabledBits);
}

static inline void PADDisable(s32 chan) {
    BOOL enabled;
    u32 chanBit;
    enabled = OSDisableInterrupts();
    chanBit = 0x80000000 >> chan;
    SIDisablePolling(chanBit);
    EnabledBits &= ~chanBit;
    WaitingBits &= ~chanBit;
    CheckingBits &= ~chanBit;
    PendingBits &= ~chanBit;
#if VERSION == VERSION_PAL
    BarrelBits &= ~chanBit;
#endif
    OSSetWirelessID(chan, 0);
    OSRestoreInterrupts(enabled);
}

static inline void DoReset(void) {
    u32 chanBit;
    ResettingChan = PPC_CNTLZW(ResettingBits);
    if (ResettingChan == 32) {
        return;
    }
    chanBit = 0x80000000 >> ResettingChan;
    ResettingBits &= ~chanBit;
    memset(&Origin[ResettingChan], 0, sizeof(PADStatus));
    SIGetTypeAsync(ResettingChan, PADTypeAndStatusCallback);
}

static inline BOOL PADSync(void) {
    return ResettingBits == 0 && (s32)ResettingChan == 32 && !SIBusy();
}


void UpdateOrigin(s32 chan) {
    PADStatus *origin;
    u32 chanBit = 0x80000000 >> chan;
    origin = &Origin[chan];
    switch (AnalogMode & 0x00000700u) {
    case 0x00000000u:
    case 0x00000500u:
    case 0x00000600u:
    case 0x00000700u:
        origin->triggerLeft &= ~15;
        origin->triggerRight &= ~15;
        origin->analogA &= ~15;
        origin->analogB &= ~15;
        break;
    case 0x00000100u:
        origin->substickX &= ~15;
        origin->substickY &= ~15;
        origin->analogA &= ~15;
        origin->analogB &= ~15;
        break;
    case 0x00000200u:
        origin->substickX &= ~15;
        origin->substickY &= ~15;
        origin->triggerLeft &= ~15;
        origin->triggerRight &= ~15;
        break;
    case 0x00000300u:
        break;
    case 0x00000400u:
        break;
    }
    origin->stickX -= 128;
    origin->stickY -= 128;
    origin->substickX -= 128;
    origin->substickY -= 128;
    if (XPatchBits & chanBit) {
        if (64 < origin->stickX && (SIGetType(chan) & 0xffff0000) == (0x08000000u | 0x01000000)) {
            origin->stickX = 0;
        }
    }
}

void PADOriginCallback(s32 chan, u32 error, OSContext *context) {
    if (!(error & (0x0001 | 0x0002 | 0x0008 | 0x0004))) {
        UpdateOrigin(ResettingChan);
        PADEnable(ResettingChan);
    }
    DoReset();
}

void PADOriginUpdateCallback(s32 chan, u32 error, OSContext *context) {
    if (!(EnabledBits & (0x80000000 >> chan)))
        return;
    if (!(error & (0x0001 | 0x0002 | 0x0008 | 0x0004)))
        UpdateOrigin(chan);
    if (error & 0x0008) {
        PADDisable(chan);
    }
}

void PADProbeCallback(s32 chan, u32 error, OSContext *context) {
    if (!(error & (0x0001 | 0x0002 | 0x0008 | 0x0004))) {
        PADEnable(ResettingChan);
        WaitingBits |= 0x80000000u >> ResettingChan;
    }
    DoReset();
}

void PADTypeAndStatusCallback(s32 chan, u32 type) {
    u32 chanBit;
    u32 recalibrate;
    BOOL rc = 1;
    u32 error;
    chanBit = 0x80000000 >> ResettingChan;
    error = type & 0xFF;
    recalibrate = RecalibrateBits & chanBit;
    RecalibrateBits &= ~chanBit;
    if (error & (0x0001 | 0x0002 | 0x0008 | 0x0004)) {
        DoReset();
        return;
    }
    type &= ~0xFF;
    Type[ResettingChan] = type;
    if ((type & 0x18000000u) != 0x08000000u || !(type & 0x01000000)) {
        DoReset();
        return;
    }
    if (Spec < 2) {
        PADEnable(ResettingChan);
        DoReset();
        return;
    }
    if (!(type & 0x80000000) || (type & 0x04000000)) {
        if (recalibrate) {
            rc = SITransfer(ResettingChan, &CmdCalibrate, 3, &Origin[ResettingChan], 10, PADOriginCallback,
                            0);
        } else {
            rc = SITransfer(ResettingChan, &CmdReadOrigin, 1, &Origin[ResettingChan], 10, PADOriginCallback,
                            0);
        }
    } else if ((type & 0x00100000) && (type & 0x00080000) == 0x00000000 && !(type & 0x00040000)) {
        if (type & 0x40000000) {
            rc = SITransfer(ResettingChan, &CmdReadOrigin, 1, &Origin[ResettingChan], 10, PADOriginCallback,
                            0);
        } else {
            rc = SITransfer(ResettingChan, &CmdProbeDevice[ResettingChan], 3, &Origin[ResettingChan],
                            8, PADProbeCallback, 0);
        }
    }
    if (!rc) {
        PendingBits |= chanBit;
        DoReset();
        return;
    }
}

void PADReceiveCheckCallback(s32 chan, u32 type) {
    u32 error;
    u32 chanBit;
    chanBit = 0x80000000 >> chan;
    if (EnabledBits & chanBit) {
        error = type & 0xFF;
        type &= ~0xFF;
        WaitingBits &= ~chanBit;
        CheckingBits &= ~chanBit;
        if (!(error & (0x0001 | 0x0002 | 0x0008 | 0x0004)) && (type & 0x80000000) &&
            (type & 0x00100000) && (type & 0x40000000) && !(type & 0x04000000) &&
            (type & 0x00080000) == 0x00000000 && !(type & 0x00040000)) {
            SITransfer(chan, &CmdReadOrigin, 1, &Origin[chan], 10, PADOriginUpdateCallback, 0);
        } else {
            PADDisable(chan);
        }
    }
}

int PADReset(u32 mask) {
    BOOL enabled;
    u32 disableBits;
    ASSERTMSG(!(mask & 0x0FFFFFFF), "PADReset(): invalid mask");
    enabled = OSDisableInterrupts();
    mask |= PendingBits;
    PendingBits = 0;
    mask &= ~(WaitingBits | CheckingBits);
    ResettingBits |= mask;
    disableBits = ResettingBits & EnabledBits;
    EnabledBits &= ~mask;
#if VERSION == VERSION_PAL
    BarrelBits &= ~mask;
#endif
    if (Spec == 4) {
        RecalibrateBits |= mask;
    }
    SIDisablePolling(disableBits);
    if (ResettingChan == 0x20) {
        DoReset();
    }
    OSRestoreInterrupts(enabled);
    return 1;
}

BOOL PADRecalibrate(u32 mask) {
    BOOL enabled;
    u32 disableBits;
    ASSERTMSG(!(mask & 0x0FFFFFFF), "PADReset(): invalid mask");
    enabled = OSDisableInterrupts();
    mask |= PendingBits;
    PendingBits = 0;
    mask &= ~(WaitingBits | CheckingBits);
    ResettingBits |= mask;
    disableBits = ResettingBits & EnabledBits;
    EnabledBits &= ~mask;
#if VERSION == VERSION_PAL
    BarrelBits &= ~mask;
#endif
    if (!(__gUnknown800030E3 & 0x40)) {
        RecalibrateBits |= mask;
    }
    SIDisablePolling(disableBits);
    if (ResettingChan == 32)
        DoReset();
    OSRestoreInterrupts(enabled);
    return 1;
}

BOOL PADInit() {
    s32 chan;
    if (Initialized) {
        return 1;
    }
    OSRegisterVersion(__PADVersion);
    if (__PADSpec)
        PADSetSpec(__PADSpec);
    Initialized = 1;
    if (lbl_801A6818 != 0) {
        OSTime time = OSGetTime();
        __OSWirelessPadFixMode = (u16)((((time) & 0xffff) + ((time >> 16) & 0xffff) +
                                        ((time >> 32) & 0xffff) + ((time >> 48) & 0xffff)) &
                                       0x3fffu);
        RecalibrateBits = 0x80000000 | 0x40000000 | 0x20000000 | 0x10000000;
    }
    for (chan = 0; chan < 4; ++chan) {
        CmdProbeDevice[chan] =
            (0x4D << 24) | (chan << 22) | ((__OSWirelessPadFixMode & 0x3fffu) << 8);
    }
    SIRefreshSamplingRate();
    OSRegisterResetFunction(&ResetFunctionInfo);
    return PADReset(0x80000000 | 0x40000000 | 0x20000000 | 0x10000000);
}

u32 PADRead(PADStatus *status) {
    BOOL enabled;
    s32 chan;
    u32 data[2];
    u32 chanBit;
    u32 sr;
    int chanShift;
    u32 motor;
    enabled = OSDisableInterrupts();
    motor = 0;
    for (chan = 0; chan < 4; chan++, status++) {
        chanBit = 0x80000000 >> chan;
        chanShift = 8 * (4 - 1 - chan);
        if (PendingBits & chanBit) {
            PADReset(0);
            status->err = -2;
            memset(status, 0, ((size_t)&(((PADStatus *)0)->err)));
        } else if ((ResettingBits & chanBit) || ResettingChan == chan) {
            status->err = -2;
            memset(status, 0, ((size_t)&(((PADStatus *)0)->err)));
        } else if (!(EnabledBits & chanBit)) {
            status->err = -1;
            memset(status, 0, ((size_t)&(((PADStatus *)0)->err)));
        } else if (SIIsChanBusy(chan)) {
            status->err = -3;
            memset(status, 0, ((size_t)&(((PADStatus *)0)->err)));
        } else {
            sr = SIGetStatus(chan);
            if (sr & 0x0008) {
                SIGetResponse(chan, data);
                if (WaitingBits & chanBit) {
                    status->err = 0;
                    memset(status, 0, ((size_t)&(((PADStatus *)0)->err)));
                    if (!(CheckingBits & chanBit)) {
                        CheckingBits |= chanBit;
                        SIGetTypeAsync(chan, PADReceiveCheckCallback);
                    }
                } else {
                    PADDisable(chan);
                    status->err = -1;
                    memset(status, 0, ((size_t)&(((PADStatus *)0)->err)));
                }
            } else {
                if (!(SIGetType(chan) & 0x20000000)) {
                    motor |= chanBit;
                }
                if (!SIGetResponse(chan, &data)) {
                    status->err = -3;
                    memset(status, 0, ((size_t)&(((PADStatus *)0)->err)));
                } else if (data[0] & 0x80000000) {
                    status->err = -3;
                    memset(status, 0, ((size_t)&(((PADStatus *)0)->err)));
                } else {
                    MakeStatus(chan, status, data);
                    if (status->button & 0x2000) {
                        status->err = -3;
                        memset(status, 0, ((size_t)&(((PADStatus *)0)->err)));
                        SITransfer(chan, &CmdReadOrigin, 1, &Origin[chan], 10,
                                   PADOriginUpdateCallback, 0);
                    } else {
                        status->err = 0;
                        status->button &= ~0x0080;
                    }
                }
            }
        }
    }
    OSRestoreInterrupts(enabled);
    return motor;
}

void PADControlAllMotors(u32 *commands) {
    BOOL enabled;
    int chan;
    u32 command;
    BOOL commit;
    u32 chanBit;

    enabled = OSDisableInterrupts();
    commit = FALSE;
    for (chan = 0; chan < 4; chan++, commands++) {
        chanBit = 0x80000000 >> chan;
        if ((EnabledBits & chanBit) && !(SIGetType(chan) & 0x20000000)) {
            command = *commands;
            ASSERTMSG(!(command & 0xFFFFFFFC), "PADControlAllMotors(): invalid command");
            if (Spec < 2 && command == 2) {
                command = 0;
            }
#if VERSION == VERSION_PAL
            if (__gUnknown800030E3 & 0x20) {
                command = 0;
            }
#endif
            SISetCommand(chan, (0x40 << 16) | AnalogMode | (command & 3));
            commit = TRUE;
        }
    }
    if (commit) {
        SITransferCommands();
    }
    OSRestoreInterrupts(enabled);
}

void PADControlMotor(s32 chan, u32 command) {
    BOOL enabled;
    u32 chanBit;

    ASSERTMSG(!(command & 0xFFFFFFFC), "PADControlMotor(): invalid command");
    enabled = OSDisableInterrupts();
    chanBit = 0x80000000 >> chan;
    if ((EnabledBits & chanBit) && !(SIGetType(chan) & 0x20000000)) {
        if (Spec < 2 && command == 2) {
            command = 0;
        }
#if VERSION == VERSION_PAL
        if (__gUnknown800030E3 & 0x20) {
            command = 0;
        }
#endif
        SISetCommand(chan, (0x40 << 16) | AnalogMode | (command & 3));
        SITransferCommands();
    }
    OSRestoreInterrupts(enabled);
}

void PADSetSpec(u32 spec) {
    __PADSpec = 0;
    switch (spec) {
    case 0:
        MakeStatus = SPEC0_MakeStatus;
        break;
    case 1:
        MakeStatus = SPEC1_MakeStatus;
        break;
    case 2:
    case 3:
    case 4:
    case 5:
        MakeStatus = SPEC2_MakeStatus;
        break;
    }
    Spec = spec;
}

void SPEC0_MakeStatus(s32 chan, PADStatus *status, u32 data[2]) {
    status->button = 0;
    status->button |= ((data[0] >> 16) & 0x0008) ? 0x0100 : 0;
    status->button |= ((data[0] >> 16) & 0x0020) ? 0x0200 : 0;
    status->button |= ((data[0] >> 16) & 0x0100) ? 0x0400 : 0;
    status->button |= ((data[0] >> 16) & 0x0001) ? 0x0800 : 0;
    status->button |= ((data[0] >> 16) & 0x0010) ? 0x1000 : 0;
    status->stickX = (s8)(data[1] >> 16);
    status->stickY = (s8)(data[1] >> 24);
    status->substickX = (s8)(data[1]);
    status->substickY = (s8)(data[1] >> 8);
    status->triggerLeft = (u8)(data[0] >> 8);
    status->triggerRight = (u8)data[0];
    status->analogA = 0;
    status->analogB = 0;
    if (170 <= status->triggerLeft) {
        status->button |= 0x0040;
    }
    if (170 <= status->triggerRight) {
        status->button |= 0x0020;
    }
    status->stickX -= 128;
    status->stickY -= 128;
    status->substickX -= 128;
    status->substickY -= 128;
}

void SPEC1_MakeStatus(s32 chan, PADStatus *status, u32 data[2]) {
    status->button = 0;
    status->button |= ((data[0] >> 16) & 0x0080) ? 0x0100 : 0;
    status->button |= ((data[0] >> 16) & 0x0100) ? 0x0200 : 0;
    status->button |= ((data[0] >> 16) & 0x0020) ? 0x0400 : 0;
    status->button |= ((data[0] >> 16) & 0x0010) ? 0x0800 : 0;
    status->button |= ((data[0] >> 16) & 0x0200) ? 0x1000 : 0;
    status->stickX = (s8)(data[1] >> 16);
    status->stickY = (s8)(data[1] >> 24);
    status->substickX = (s8)(data[1]);
    status->substickY = (s8)(data[1] >> 8);
    status->triggerLeft = (u8)(data[0] >> 8);
    status->triggerRight = (u8)data[0];
    status->analogA = 0;
    status->analogB = 0;
    if (170 <= status->triggerLeft) {
        status->button |= 0x0040;
    }
    if (170 <= status->triggerRight) {
        status->button |= 0x0020;
    }
    status->stickX -= 128;
    status->stickY -= 128;
    status->substickX -= 128;
    status->substickY -= 128;
}

static inline s8 ClampS8(s8 var, s8 org) {
    if (0 < org) {
        s8 min = (s8)(-128 + org);
        if (var < min)
            var = min;
    } else if (org < 0) {
        s8 max = (s8)(127 + org);
        if (max < var)
            var = max;
    }
    return var -= org;
}

static inline u8 ClampU8(u8 var, u8 org) {
    if (var < org)
        var = org;
    return var -= org;
}


void SPEC2_MakeStatus(s32 chan, PADStatus *status, u32 data[2]) {
    PADStatus *origin;
    status->button =
        (u16)((data[0] >> 16) & (0x0001 | 0x0002 | 0x0004 | 0x0008 | 0x0010 | 0x0020 | 0x0040 |
                                 0x0100 | 0x0200 | 0x0400 | 0x0800 | 0x1000 | 0x2000 | 0x0080));
    status->stickX = (s8)(data[0] >> 8);
    status->stickY = (s8)(data[0]);
    switch (AnalogMode & 0x00000700) {
    case 0x00000000:
    case 0x00000500:
    case 0x00000600:
    case 0x00000700:
        status->substickX = (s8)(data[1] >> 24);
        status->substickY = (s8)(data[1] >> 16);
        status->triggerLeft = (u8)(((data[1] >> 12) & 0x0f) << 4);
        status->triggerRight = (u8)(((data[1] >> 8) & 0x0f) << 4);
        status->analogA = (u8)(((data[1] >> 4) & 0x0f) << 4);
        status->analogB = (u8)(((data[1] >> 0) & 0x0f) << 4);
        break;
    case 0x00000100:
        status->substickX = (s8)(((data[1] >> 28) & 0x0f) << 4);
        status->substickY = (s8)(((data[1] >> 24) & 0x0f) << 4);
        status->triggerLeft = (u8)(data[1] >> 16);
        status->triggerRight = (u8)(data[1] >> 8);
        status->analogA = (u8)(((data[1] >> 4) & 0x0f) << 4);
        status->analogB = (u8)(((data[1] >> 0) & 0x0f) << 4);
        break;
    case 0x00000200:
        status->substickX = (s8)(((data[1] >> 28) & 0x0f) << 4);
        status->substickY = (s8)(((data[1] >> 24) & 0x0f) << 4);
        status->triggerLeft = (u8)(((data[1] >> 20) & 0x0f) << 4);
        status->triggerRight = (u8)(((data[1] >> 16) & 0x0f) << 4);
        status->analogA = (u8)(data[1] >> 8);
        status->analogB = (u8)(data[1] >> 0);
        break;
    case 0x00000300:
        status->substickX = (s8)(data[1] >> 24);
        status->substickY = (s8)(data[1] >> 16);
        status->triggerLeft = (u8)(data[1] >> 8);
        status->triggerRight = (u8)(data[1] >> 0);
        status->analogA = 0;
        status->analogB = 0;
        break;
    case 0x00000400:
        status->substickX = (s8)(data[1] >> 24);
        status->substickY = (s8)(data[1] >> 16);
        status->triggerLeft = 0;
        status->triggerRight = 0;
        status->analogA = (u8)(data[1] >> 8);
        status->analogB = (u8)(data[1] >> 0);
        break;
    }
    status->stickX -= 128;
    status->stickY -= 128;
    status->substickX -= 128;
    status->substickY -= 128;
#if VERSION == VERSION_PAL
    if (((Type[chan] & 0xffff0000) == (0x08000000u | 0x01000000)) && ((status->button & 0x0080) ^ 0x0080)) {
        BarrelBits |= (0x80000000 >> chan);
        status->stickX = 0;
        status->stickY = 0;
        status->substickX = 0;
        status->substickY = 0;
        return;
    } else {
        BarrelBits &= ~(0x80000000 >> chan);
    }
#endif
    origin = &Origin[chan];
    status->stickX = ClampS8(status->stickX, origin->stickX);
    status->stickY = ClampS8(status->stickY, origin->stickY);
    status->substickX = ClampS8(status->substickX, origin->substickX);
    status->substickY = ClampS8(status->substickY, origin->substickY);
    status->triggerLeft = ClampU8(status->triggerLeft, origin->triggerLeft);
    status->triggerRight = ClampU8(status->triggerRight, origin->triggerRight);
}

void PADSetAnalogMode(u32 mode) {
    BOOL enabled;
    u32 mask;
    ASSERTMSG(mode < 8, "PADSetAnalogMode(): invalid mode");
    enabled = OSDisableInterrupts();
    AnalogMode = mode << 8;
    mask = EnabledBits;
    EnabledBits &= ~mask;
    WaitingBits &= ~mask;
    CheckingBits &= ~mask;
    SIDisablePolling(mask);
    OSRestoreInterrupts(enabled);
}

static PADSamplingCallback SamplingCallback;

BOOL OnReset_Pad(BOOL final) {
    static BOOL recalibrated = FALSE;
    BOOL sync;
    if (SamplingCallback)
        PADSetSamplingCallback_Pad(((void *)0));
    if (!final) {
        sync = PADSync();
        if (!recalibrated && sync) {
            recalibrated = PADRecalibrate(0x80000000 | 0x40000000 | 0x20000000 | 0x10000000);
            return 0;
        }
        return sync;
    } else
        recalibrated = 0;
    return 1;
}

void SamplingHandler_Pad(__OSInterrupt interrupt, OSContext *context) {
    OSContext exceptionContext;
    if (SamplingCallback) {
        OSClearContext(&exceptionContext);
        OSSetCurrentContext(&exceptionContext);
        SamplingCallback();
        OSClearContext(&exceptionContext);
        OSSetCurrentContext(context);
    }
}

PADSamplingCallback PADSetSamplingCallback_Pad(PADSamplingCallback callback) {
    PADSamplingCallback prev;
    prev = SamplingCallback;
    SamplingCallback = callback;
    if (callback) {
        SIRegisterPollingHandler(SamplingHandler_Pad);
    } else {
        SIUnregisterPollingHandler(SamplingHandler_Pad);
    }
    return prev;
}

BOOL __PADDisableRecalibration(BOOL disable) {
    BOOL enabled;
    BOOL prev;
    enabled = OSDisableInterrupts();
    prev = (__gUnknown800030E3 & 0x40) ? 1 : 0;
#if VERSION == VERSION_PAL
    __gUnknown800030E3 &= ~0x40;
#else
    __gUnknown800030E3 &= (u8)~0x40;
#endif
    if (disable) {
        __gUnknown800030E3 |= 0x40;
    }
    OSRestoreInterrupts(enabled);
    return prev;
}

void (*AIRegisterDMACallback(void (*callback)(void)))(void) {
    BOOL enabled;
    void (*prev)(void);
    prev = lbl_801A69A4;
    enabled = OSDisableInterrupts();
    lbl_801A69A4 = callback;
    OSRestoreInterrupts(enabled);
    return prev;
}
