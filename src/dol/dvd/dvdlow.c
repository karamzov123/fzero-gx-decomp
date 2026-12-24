#include "version.h"
#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/os/OSAlarm.h>
extern void OSCreateAlarm(OSAlarm *alarm);
extern void OSSetAlarm(OSAlarm *alarm, OSTime tick, OSAlarmHandler handler);
extern void OSInitAlarm(void);
extern void OSCancelAlarm(OSAlarm *alarm);
#include <dolphin/os/OSInterrupt.h>
#include <dolphin/os/OSTime.h>
#include <dolphin/dvd.h>
#include "sdk_addresses.h"
#include "dolphin/hw_regs.h"

typedef void (*DVDLowCallback)(u32 intType);
typedef struct DVDDriveInfo { u16 revisionLevel; u16 deviceCode; u32 releaseDate; u8 padding[24]; } DVDDriveInfo;
typedef struct DVDDiskID DVDDiskID;

typedef struct DVDBuffer {
    void *addr;
    u32 length;
    u32 offset;
} DVDBuffer;

typedef struct DVDCommand {
    s32 cmd;
    void *addr;
    u32 length;
    u32 offset;
    DVDLowCallback callback;
} DVDCommand;

AT_EXTERN u32 __OSBusClock AT_ADDRESS(FZGX_ADDR___OSBusClock);

vu32 NextCommandNumber;
volatile BOOL dvd_last_command_was_read; /* fzgx-allow: S2 SDK asynchronous state */
OSTime dvd_last_read_issued;
volatile OSTime dvd_last_read_finished; /* fzgx-allow: S2 SDK asynchronous state */
u32 WorkAroundSeekLocation;
volatile u32 WorkAroundType; /* fzgx-allow: S2 SDK asynchronous state */
BOOL dvd_breaking;
volatile BOOL WaitingCoverClose; /* fzgx-allow: S2 SDK asynchronous state */
volatile u32 ResetOccurred; /* fzgx-allow: S2 SDK asynchronous state */
volatile OSTime LastResetEnd; /* fzgx-allow: S2 SDK asynchronous state */
DVDLowCallback dvd_reset_cover_callback;
DVDLowCallback Callback;
u32 dvd_last_length;
volatile BOOL StopAtNextInt; /* fzgx-allow: S2 SDK asynchronous state */
static BOOL FirstRead = TRUE;

static DVDCommand CommandList[3];
static OSAlarm __DVDLowAlarmForWA;
static OSAlarm AlarmForTimeout;
static OSAlarm AlarmForBreak;
static DVDBuffer __DVDLowPrev;
static DVDBuffer __DVDLowCurr;

void Read(void *addr, u32 length, u32 offset, DVDLowCallback callback);
BOOL DVDLowSeek(u32 offset, DVDLowCallback callback);
void AlarmHandler_dvdlow(OSAlarm *alarm, OSContext *context);
void AlarmHandlerForTimeout(OSAlarm *alarm, OSContext *context);
void __DVDLowSetWAType(u32 type, u32 seekLocation);
DVDDiskID *DVDGetCurrentDiskID(void);
void SeekTwiceBeforeRead(void *addr, u32 length, u32 offset, DVDLowCallback callback);

static inline BOOL ProcessNextCommand(void) {
    s32 n = NextCommandNumber;
    if (CommandList[n].cmd == 1) {
        ++NextCommandNumber;
        Read(CommandList[n].addr, CommandList[n].length, CommandList[n].offset, CommandList[n].callback);
        return TRUE;
    } else if (CommandList[n].cmd == 2) {
        ++NextCommandNumber;
        DVDLowSeek(CommandList[n].offset, CommandList[n].callback);
        return TRUE;
    }
    return FALSE;
}

static inline void SetTimeoutAlarm(OSTime timeout) {
    OSCreateAlarm(&AlarmForTimeout);
    OSSetAlarm(&AlarmForTimeout, timeout, AlarmHandlerForTimeout);
}

static inline BOOL HitCache(DVDBuffer *cur, DVDBuffer *prev) {
    u32 prev_end_block = (prev->offset + prev->length - 1) >> 15;
    u32 cur_block = (cur->offset >> 15);
    u32 block_margin = (DVDGetCurrentDiskID()->streaming ? 1 : 0) ? 5 : 15;
    if ((cur_block > prev_end_block - 2) || (cur_block < prev_end_block + block_margin + 3)) {
        return 1;
    }
    return 0;
}

static inline void DoJustRead(void *addr, u32 length, u32 offset, DVDLowCallback callback) {
    CommandList[0].cmd = -1;
    NextCommandNumber = 0;
    Read(addr, length, offset, callback);
}

static inline void WaitBeforeRead(void *addr, u32 length, u32 offset, DVDLowCallback callback, OSTime timeout) {
    CommandList[0].cmd = 1;
    CommandList[0].addr = addr;
    CommandList[0].length = length;
    CommandList[0].offset = offset;
    CommandList[0].callback = callback;
    CommandList[1].cmd = -1;
    NextCommandNumber = 0;
    OSCreateAlarm(&__DVDLowAlarmForWA);
    OSSetAlarm(&__DVDLowAlarmForWA, timeout, AlarmHandler_dvdlow);
}

void __DVDInitWA(void) {
    NextCommandNumber = 0;
    CommandList[0].cmd = -1;
    __DVDLowSetWAType(0, 0);
    OSInitAlarm();
}

void __DVDInterruptHandler(__OSInterrupt interrupt, OSContext *context) {
    DVDLowCallback cb;
    OSContext exceptionContext;
    u32 cause = 0;
    u32 reg;
    u32 intr;
    u32 mask;
    if (dvd_last_command_was_read) {
        dvd_last_read_finished = __OSGetSystemTime();
        FirstRead = 0;
        __DVDLowPrev.addr = __DVDLowCurr.addr;
        __DVDLowPrev.length = __DVDLowCurr.length;
        __DVDLowPrev.offset = __DVDLowCurr.offset;
        if (StopAtNextInt == 1) {
            cause |= 8;
        }
    }
    dvd_last_command_was_read = 0;
    StopAtNextInt = 0;
    reg = __DIRegs[0];
    mask = reg & 0x2a;
    intr = (reg & 0x54) & (mask << 1);
    if (intr & 0x40) {
        cause |= 8;
    }
    if (intr & 0x10) {
        cause |= 1;
    }
    if (intr & 4) {
        cause |= 2;
    }
    if (cause) {
        ResetOccurred = 0;
        OSCancelAlarm(&AlarmForTimeout);
    }
    __DIRegs[0] = intr | mask;
    if (ResetOccurred && (__OSGetSystemTime() - LastResetEnd) <
                                      ((200) * (((u32)__OSBusClock / 4) / 1000))) {
        reg = __DIRegs[1];
        mask = reg & 0x2;
        intr = (reg & 4) & (mask << 1);
        if (intr & 4) {
            if (dvd_reset_cover_callback) {
                dvd_reset_cover_callback(4);
            }
            dvd_reset_cover_callback = 0;
        }
        __DIRegs[1] = __DIRegs[1];
    } else if (WaitingCoverClose) {
        reg = __DIRegs[1];
        mask = reg & 2;
        intr = (reg & 4) & (mask << 1);
        if (intr & 4) {
            cause |= 4;
        }
        __DIRegs[1] = intr | mask;
        WaitingCoverClose = 0;
    } else {
        __DIRegs[1] = 0;
    }
    if ((cause & 8) && !dvd_breaking) {
        cause &= ~8;
    }
    if ((cause & 1)) {
        if (ProcessNextCommand()) {
            return;
        }
    } else {
        CommandList[0].cmd = -1;
        NextCommandNumber = 0;
    }
    OSClearContext(&exceptionContext);
    OSSetCurrentContext(&exceptionContext);
    if (cause) {
        cb = Callback;
        Callback = 0;
        if (cb) {
            cb(cause);
        }
        dvd_breaking = 0;
    }
    OSClearContext(&exceptionContext);
    OSSetCurrentContext(context);
}

void AlarmHandler_dvdlow(OSAlarm *alarm, OSContext *context) {
    BOOL processed = ProcessNextCommand();
    ((void)0);
}

void AlarmHandlerForTimeout(OSAlarm *alarm, OSContext *context) {
    OSContext tmpContext;
    DVDLowCallback callback;
    __OSMaskInterrupts(0x400);
    OSClearContext(&tmpContext);
    OSSetCurrentContext(&tmpContext);
    callback = Callback;
    Callback = 0;
    if (callback != 0) {
        callback(0x10);
    }
    OSClearContext(&tmpContext);
    OSSetCurrentContext(context);
}

void Read(void *addr, u32 length, u32 offset, DVDLowCallback callback) {
    StopAtNextInt = 0;
    dvd_last_command_was_read = 1;
    Callback = callback;
    dvd_last_read_issued = __OSGetSystemTime();
    __DIRegs[2] = 0xa8000000;
    __DIRegs[3] = offset / 4;
    __DIRegs[4] = length;
    __DIRegs[5] = (u32)addr;
    __DIRegs[6] = length;
    dvd_last_length = length;
    __DIRegs[7] = 3;
    if (length > 0xa00000) {
        SetTimeoutAlarm(((20) * ((u32)__OSBusClock / 4)));
    } else {
        SetTimeoutAlarm(((10) * ((u32)__OSBusClock / 4)));
    }
}

void __DVDLowSetWAType(u32 type, u32 seekLocation);
DVDDiskID *DVDGetCurrentDiskID(void);
void SeekTwiceBeforeRead(void *addr, u32 length, u32 offset, DVDLowCallback callback) {
    u32 newOffset = offset & ~0x7FFF;
    if (!newOffset) {
        newOffset = 0;
    } else {
        newOffset += WorkAroundSeekLocation;
    }
    CommandList[0].cmd = 2;
    CommandList[0].offset = newOffset;
    CommandList[0].callback = callback;
    CommandList[1].cmd = 1;
    CommandList[1].addr = addr;
    CommandList[1].length = length;
    CommandList[1].offset = offset;
    CommandList[1].callback = callback;
    CommandList[2].cmd = -1;
    NextCommandNumber = 0;
    DVDLowSeek(newOffset, callback);
}

BOOL DVDLowRead(void *addr, u32 length, u32 offset, DVDLowCallback callback) {
    OSTime diff;
    u32 prev;
    __DIRegs[6] = length;
    __DVDLowCurr.addr = addr;
    __DVDLowCurr.length = length;
    __DVDLowCurr.offset = offset;
    if (WorkAroundType == 0) {
        DoJustRead(addr, length, offset, callback);
    } else if (WorkAroundType == 1) {
        if (FirstRead) {
            SeekTwiceBeforeRead(addr, length, offset, callback);
        } else {
            if (!HitCache(&__DVDLowCurr, &__DVDLowPrev)) {
                DoJustRead(addr, length, offset, callback);
            } else {
                prev = (__DVDLowPrev.offset + __DVDLowPrev.length - 1) >> 15;
                if (prev == __DVDLowCurr.offset >> 15 || prev + 1 == __DVDLowCurr.offset >> 15) {
                    diff = __OSGetSystemTime() - dvd_last_read_finished;
                    if (((5) * (((u32)__OSBusClock / 4) / 1000)) < diff) {
                        DoJustRead(addr, length, offset, callback);
                    } else {
                        WaitBeforeRead(addr, length, offset, callback,
                                       ((5) * (((u32)__OSBusClock / 4) / 1000)) - diff +
                                           (((500) * (((u32)__OSBusClock / 4) / 125000)) / 8));
                    }
                } else {
                    SeekTwiceBeforeRead(addr, length, offset, callback);
                }
            }
        }
    }
    return 1;
}

BOOL DVDLowSeek(u32 offset, DVDLowCallback callback) {
    ((void)0);
    StopAtNextInt = 0;
    Callback = callback;
    __DIRegs[2] = 0xab000000;
    __DIRegs[3] = offset / 4;
    __DIRegs[7] = 1;
    SetTimeoutAlarm(((10) * ((u32)__OSBusClock / 4)));
    return 1;
}

BOOL DVDLowWaitCoverClose(DVDLowCallback callback) {
    Callback = callback;
    WaitingCoverClose = 1;
    StopAtNextInt = 0;
    __DIRegs[1] = 2;
    return 1;
}

BOOL DVDLowReadDiskID(DVDDiskID *diskID, DVDLowCallback callback) {
    StopAtNextInt = 0;
    Callback = callback;
    __DIRegs[2] = 0xa8000040;
    __DIRegs[3] = 0;
    __DIRegs[4] = sizeof(DVDDiskID);
    __DIRegs[5] = (u32)diskID;
    __DIRegs[6] = sizeof(DVDDiskID);
    __DIRegs[7] = 3;
    SetTimeoutAlarm(((10) * ((u32)__OSBusClock / 4)));
    return 1;
}

BOOL DVDLowStopMotor(DVDLowCallback callback) {
    StopAtNextInt = 0;
    Callback = callback;
    __DIRegs[2] = 0xe3000000;
    __DIRegs[7] = 1;
    SetTimeoutAlarm(((10) * ((u32)__OSBusClock / 4)));
    return 1;
}

BOOL DVDLowRequestError(DVDLowCallback callback) {
    StopAtNextInt = 0;
    Callback = callback;
    __DIRegs[2] = 0xe0000000;
    __DIRegs[7] = 1;
    SetTimeoutAlarm(((10) * ((u32)__OSBusClock / 4)));
    return 1;
}

BOOL DVDLowInquiry(DVDDriveInfo *info, DVDLowCallback callback) {
    StopAtNextInt = 0;
    Callback = callback;
    __DIRegs[2] = 0x12000000;
    __DIRegs[4] = sizeof(DVDDriveInfo);
    __DIRegs[5] = (u32)info;
    __DIRegs[6] = sizeof(DVDDriveInfo);
    __DIRegs[7] = 3;
    SetTimeoutAlarm(((10) * ((u32)__OSBusClock / 4)));
    return 1;
}

BOOL DVDLowAudioStream(u32 subcmd, u32 length, u32 offset, DVDLowCallback callback) {
    StopAtNextInt = 0;
    Callback = callback;
    __DIRegs[2] = subcmd | 0xe1000000;
    __DIRegs[3] = offset >> 2;
    __DIRegs[4] = length;
    __DIRegs[7] = 1;
    SetTimeoutAlarm(((10) * ((u32)__OSBusClock / 4)));
    return 1;
}

BOOL DVDLowRequestAudioStatus(u32 subcmd, DVDLowCallback callback) {
    StopAtNextInt = 0;
    Callback = callback;
    __DIRegs[2] = subcmd | 0xe2000000;
    __DIRegs[7] = 1;
    SetTimeoutAlarm(((10) * ((u32)__OSBusClock / 4)));
    return 1;
}

BOOL DVDLowAudioBufferConfig(BOOL enable, u32 size, DVDLowCallback callback) {
    StopAtNextInt = 0;
    Callback = callback;
    __DIRegs[2] = 0xe4000000 | (enable != 0 ? 0x10000 : 0) | size;
    __DIRegs[7] = 1;
    SetTimeoutAlarm(((10) * ((u32)__OSBusClock / 4)));
    return 1;
}

void DVDLowReset() {
    u32 reg;
    OSTime resetStart;
    __DIRegs[1] = 2;
    reg = __PIRegs[9];
    __PIRegs[9] = (reg & ~4) | 1;
    resetStart = __OSGetSystemTime();
    while ((__OSGetSystemTime() - resetStart) < (((12) * (((u32)__OSBusClock / 4) / 125000)) / 8))
        ;
    __PIRegs[9] = reg | 5;
    ResetOccurred = 1;
    LastResetEnd = __OSGetSystemTime();
}

s32 DVDLowBreak(void) {
    StopAtNextInt = 1;
    dvd_breaking = 1;
    return 1;
}

DVDLowCallback DVDLowClearCallback() {
    DVDLowCallback old;
    __DIRegs[1] = 0;
#if VERSION == VERSION_PAL
    WaitingCoverClose = 0;
#endif
    old = Callback;
    Callback = ((void *)0);
    return old;
}

void __DVDLowSetWAType(u32 type, u32 seekLocation) {
    u32 interrupt_state;
    interrupt_state = OSDisableInterrupts();
    WorkAroundType = (type + 0);
    WorkAroundSeekLocation = (seekLocation + 0);
    OSRestoreInterrupts(interrupt_state);
}

#if VERSION == VERSION_PAL
BOOL __DVDLowTestAlarm(OSAlarm *alarm) {
    if (alarm == &AlarmForBreak) {
        return TRUE;
    }
    if (alarm == &AlarmForTimeout) {
        return TRUE;
    }
    return FALSE;
}
#endif
