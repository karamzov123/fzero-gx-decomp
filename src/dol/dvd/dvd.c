#include "version.h"
#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/os/OSAlarm.h>
#include <dolphin/os/OSInterrupt.h>
#include <dolphin/os/OSThread.h>
#include <dolphin/os/OSTime.h>
#include <dolphin/dvd.h>
#include "sdk_addresses.h"
#include "dolphin/hw_regs.h"
#include "msl/string.h"
extern __OSInterruptHandler __OSSetInterruptHandler(__OSInterrupt interrupt, __OSInterruptHandler handler);
extern void __DVDPrintFatalMessage(void);
extern void OSInitThreadQueue(OSThreadQueue *queue);
extern void __fstLoad(void);

typedef volatile s32 vs32; /* fzgx-allow: S2 SDK asynchronous state */
typedef void (*DVDLowCallback)(u32 intType);
typedef struct DVDDriveInfo {
    u16 revisionLevel;
    u16 deviceCode;
    u32 releaseDate;
    u8 padding[24];
} DVDDriveInfo;

typedef struct OSBootInfo {
    DVDDiskID DVDDiskID;
    u32 magic;
    u32 version;
    u32 memorySize;
    u32 consoleSimulatedMemSize;
    void *arenaLo;
    void *arenaHi;
    void *FSTLocation;
    u32 FSTMaxLength;
} OSBootInfo;

/* The error path uses the linker-backed alias of the DI register bank. */
extern vu32 __DVDRegs[16];
extern OSThreadQueue __DVDThreadQueue;
typedef void (*DVDOptionalCommandChecker)(DVDCommandBlock *block, DVDLowCallback cb);

typedef struct DVDBB2 {
    u32 bootFilePosition;
    u32 FSTPosition;
    u32 FSTLength;
    u32 FSTMaxLength;
    void *FSTAddress;
    u32 userPosition;
    u32 userLength;
    u32 padding0;
} DVDBB2;

static DVDBB2 BB2 __attribute__((aligned(32)));
static DVDDiskID CurrDiskID __attribute__((aligned(32)));
static DVDCommandBlock DummyCommandBlock;
static OSAlarm ResetAlarm;

typedef void (*stateFunc)(DVDCommandBlock *block);
#if VERSION == VERSION_PAL
const char *__DVDVersion = "<< Dolphin SDK - DVD\trelease build: Jul 23 2003 11:27:57 (0x2301) >>";
#else
const char *__DVDVersion = "<< Dolphin SDK - DVD\trelease build: Oct 29 2002 09:56:49 (0x2301) >>";
#endif
stateFunc dvd_last_state;
BOOL DVDInitialized;
BOOL FirstTimeInBootrom;
BOOL ResetRequired;
vs32 dvd_num_internal_retry;
u32 dvd_last_error;
vu32 CancelLastError;
vu32 ResumeFromHere;
DVDCBCallback dvd_cancel_callback;
vu32 dvd_canceling;
vu32 CurrCommand;
BOOL FatalErrorFlag;
BOOL dvd_auto_finishing;
volatile BOOL PausingFlag; /* fzgx-allow: S2 SDK asynchronous state */
volatile BOOL PauseFlag; /* fzgx-allow: S2 SDK asynchronous state */
OSBootInfo *bootInfo;
DVDDiskID *IDShouldBe;
DVDCommandBlock *executing;
extern void __DVDInterruptHandler(__OSInterrupt interrupt, OSContext *context);
typedef DVDCommandBlock CommandBlock;

void __DVDFSInit(void);
void __DVDInitWA(void);
void __DVDClearWaitingQueue(void);
BOOL __DVDPushWaitingQueue(s32 prio, DVDCommandBlock *block);
DVDCommandBlock *__DVDPopWaitingQueue(void);
BOOL __DVDCheckWaitingQueue(void);
BOOL __DVDDequeueWaitingQueue(DVDCommandBlock *block);
void __DVDStoreErrorCode(u32 error);
BOOL DVDCompareDiskID(const DVDDiskID *id1, const DVDDiskID *id2);
void DCInvalidateRange(void *addr, u32 nBytes);
void OSReport(const char *msg, ...);
void OSCreateAlarm(OSAlarm *alarm);
void OSSetAlarm(OSAlarm *alarm, OSTime tick, OSAlarmHandler handler);
void OSRegisterVersion(const char *id);
void OSSleepThread(OSThreadQueue *queue);
void OSWakeupThread(OSThreadQueue *queue);
BOOL DVDLowRead(void *addr, u32 length, u32 offset, DVDLowCallback callback);
BOOL DVDLowSeek(u32 offset, DVDLowCallback callback);
BOOL DVDLowWaitCoverClose(DVDLowCallback callback);
BOOL DVDLowReadDiskID(DVDDiskID *diskID, DVDLowCallback callback);
BOOL DVDLowStopMotor(DVDLowCallback callback);
BOOL DVDLowRequestError(DVDLowCallback callback);
BOOL DVDLowInquiry(DVDDriveInfo *info, DVDLowCallback callback);
BOOL DVDLowAudioStream(u32 subcmd, u32 length, u32 offset, DVDLowCallback callback);
BOOL DVDLowRequestAudioStatus(u32 subcmd, DVDLowCallback callback);
BOOL DVDLowAudioBufferConfig(BOOL enable, u32 size, DVDLowCallback callback);
void DVDLowReset(void);
BOOL DVDLowBreak(void);
DVDLowCallback DVDLowClearCallback(void);
void stateReadingFST(void);
void cbForStateReadingFST(u32 intType);
void cbForStateError(u32 intType);
void stateTimeout(void);
void stateGettingError(void);
int CategorizeError(u32 error);
void cbForStateGettingError(u32 intType);
void cbForUnrecoveredError(u32 intType);
void cbForUnrecoveredErrorRetry(u32 intType);
void stateGoToRetry(void);
void cbForStateGoToRetry(u32 intType);
void stateCheckID(void);
void stateCheckID3(DVDCommandBlock *block);
void stateCheckID2a(DVDCommandBlock *block);
void cbForStateCheckID2a(u32 intType);
void stateCheckID2(DVDCommandBlock *block);
void cbForStateCheckID1(u32 intType);
void cbForStateCheckID2(u32 intType);
void cbForStateCheckID3(u32 intType);
void AlarmHandler(OSAlarm *alarm, OSContext *context);
void stateCoverClosed(void);
void stateCoverClosed_CMD(DVDCommandBlock *block);
void cbForStateCoverClosed(u32 intType);
void stateMotorStopped(void);
void cbForStateMotorStopped(u32 intType);
void stateReady(void);
void stateBusy(DVDCommandBlock *block);
void cbForStateBusy(u32 intType);
void DVDReset(void);
BOOL DVDCancelAsync(DVDCommandBlock *block, DVDCBCallback callback);
void cbForCancelSync(s32 result, DVDCommandBlock *block);

BOOL autoInvalidation = TRUE;
static void defaultOptionalCommandChecker(DVDCommandBlock *block, DVDLowCallback cb) {
}

static DVDOptionalCommandChecker checkOptionalCommand = defaultOptionalCommandChecker;

static inline void stateError(u32 error) {
    __DVDStoreErrorCode(error);
    DVDLowStopMotor(cbForStateError);
}

static inline void stateTimeoutInline(void) {
    __DVDStoreErrorCode(0x1234568);
    DVDReset();
    cbForStateError(0);
}

static inline void stateGettingErrorInline(void) {
    DVDLowRequestError(cbForStateGettingError);
}

static inline void stateMotorStoppedInline(void) {
    DVDLowWaitCoverClose(cbForStateMotorStopped);
}

static inline BOOL CheckCancel(u32 resume) {
    DVDCommandBlock *finished;
    if (dvd_canceling) {
        ResumeFromHere = resume;
        dvd_canceling = 0;
        finished = executing;
        executing = &DummyCommandBlock;
        finished->state = 10;
        if (finished->callback) {
            finished->callback(-3, finished);
        }
        if (dvd_cancel_callback) {
            dvd_cancel_callback(0, finished);
        }
        stateReady();
        return TRUE;
    }
    return FALSE;
}

void DVDInit() {
    if (DVDInitialized) {
        return;
    }
    OSRegisterVersion(__DVDVersion);
    DVDInitialized = 1;
    __DVDFSInit();
    __DVDClearWaitingQueue();
    __DVDInitWA();
    bootInfo = (OSBootInfo *)((void *)((u32)(0x0000) + (0x8000 << 16)));
    IDShouldBe = &(bootInfo->DVDDiskID);
    __OSSetInterruptHandler(21, __DVDInterruptHandler);
    __OSUnmaskInterrupts(0x400);
    OSInitThreadQueue(&__DVDThreadQueue);
    __DIRegs[0] = 0x2a;
    __DIRegs[1] = 0;
    if (bootInfo->magic == 0xE5207C22) {
        OSReport("load fst\n");
        __fstLoad();
    } else if (bootInfo->magic != 0xD15EA5E) {
        FirstTimeInBootrom = 1;
    }
}

void stateReadingFST(void) {
    dvd_last_state = (stateFunc)stateReadingFST;
    if (bootInfo->FSTMaxLength < BB2.FSTLength) {
        OSPanic("dvd.c", VERSION_SELECT(647, 650, 647), "DVDChangeDisk(): FST in the new disc is too big.   ");
    }
    DVDLowRead(bootInfo->FSTLocation, (BB2.FSTLength + 0x1f) & ~0x1f,
                BB2.FSTPosition, cbForStateReadingFST);
}

void cbForStateReadingFST(u32 intType) {
    CommandBlock *old;

    if (intType == 16) {
        executing->state = -1;
        stateTimeout();
    } else if ((intType & 1) != 0) {
        dvd_num_internal_retry = 0;
        __DVDFSInit();
        old = executing;
        executing = &DummyCommandBlock;
        old->state = 0;
        if (old->callback != 0) {
            old->callback(0, old);
        }
        stateReady();
    } else {
        stateGettingError();
    }
}

void cbForStateError(u32 intType) {
    DVDCommandBlock *block;

    if (intType == 16) {
        block = executing;
        *(s32 *)((u8 *)block + 12) = -1;
        stateTimeout();
    } else {
        __DVDPrintFatalMessage();
        block = executing;
        FatalErrorFlag = 1;
        executing = (DVDCommandBlock *)&DummyCommandBlock;
        if (block->callback != 0) {
            block->callback(-1, block);
        }
        if (dvd_canceling != 0) {
            dvd_canceling = 0;
            if (dvd_cancel_callback != 0) {
                ((void (*)(s32, DVDCommandBlock *))dvd_cancel_callback)(0, block);
            }
        }
        stateReady();
    }
}

void stateTimeout(void) {
    __DVDStoreErrorCode(0x1234568);
    DVDReset();
    cbForStateError(0);
}

void stateGettingError(void) {
    DVDLowRequestError(cbForStateGettingError);
}

int CategorizeError(u32 value) {
    u32 masked;
    if (value - 0x20000 == 0x400) {
        dvd_last_error = value;
        return 1;
    }

    masked = value & 0x00ffffff;
    if (masked - 0x60000 == 0x2800 ||
        masked - 0x20000 == 0x3a00 ||
        masked - 0xb0000 == 0x5a01) {
        return 0;
    }

    dvd_num_internal_retry++;
    if (dvd_num_internal_retry == 2) {
        if (masked == dvd_last_error) {
            dvd_last_error = masked;
            return 1;
        }
        dvd_last_error = masked;
        return 2;
    }

    dvd_last_error = masked;
    if (masked - 0x30000 == 0x1100 ||
        executing->command == 5) {
        return 2;
    }
    return 3;
}

void cbForStateGettingError(u32 intType) {
    u32 error;
    u32 status;
    u32 errorCategory;
    u32 resume;
    if (intType == 16) {
        executing->state = -1;
        stateTimeoutInline();
        return;
    }
    if (intType & 2) {
        executing->state = -1;
        stateError(0x1234567);
        return;
    }
    error = __DIRegs[8];
    status = error & 0xff000000;
    errorCategory = CategorizeError(error);
    if (errorCategory == 1) {
        executing->state = -1;
        stateError(error);
        return;
    }
    if ((errorCategory == 2) || (errorCategory == 3)) {
        resume = 0;
    } else {
        if (status == 0x01000000)
            resume = 4;
        else if (status == 0x02000000)
            resume = 6;
        else if (status == 0x03000000)
            resume = 3;
        else
            resume = 5;
    }
    if (CheckCancel(resume))
        return;
    if (errorCategory == 2) {
        __DVDStoreErrorCode(error);
        stateGoToRetry();
        return;
    }
    if (errorCategory == 3) {
        if ((error & 0x00ffffff) == 0x00031100) {
            DVDLowSeek(executing->offset, cbForUnrecoveredError);
        } else {
            dvd_last_state(executing);
        }
        return;
    }
    if (status == 0x01000000) {
        executing->state = 5;
        stateMotorStopped();
        return;
    } else if (status == 0x02000000) {
        executing->state = 3;
        stateCoverClosed();
        return;
    } else if (status == 0x03000000) {
        executing->state = 4;
        stateMotorStopped();
        return;
    } else {
        executing->state = -1;
        stateError(0x1234567);
        return;
    }
}

void cbForUnrecoveredError(u32 intType) {
    if (intType == 0x10) {
        executing->state = -1;
        __DVDStoreErrorCode(0x01234568);
        DVDReset();
        cbForStateError(0);
    } else if (intType & 1) {
        stateGoToRetry();
    } else {
        DVDLowRequestError(cbForUnrecoveredErrorRetry);
    }
}

void cbForUnrecoveredErrorRetry(u32 intType) {
    if (intType == 0x10) {
        executing->state = -1;
        __DVDStoreErrorCode(0x01234568);
        DVDReset();
        cbForStateError(0);
    } else {
        executing->state = -1;
        if (intType & 2) {
            __DVDStoreErrorCode(0x01234567);
            DVDLowStopMotor(cbForStateError);
        } else {
            __DVDStoreErrorCode(__DVDRegs[8]);
            DVDLowStopMotor(cbForStateError);
        }
    }
}

void stateGoToRetry(void) {
    DVDLowStopMotor(cbForStateGoToRetry);
}

void cbForStateGoToRetry(u32 intType) {
    if (intType == 16) {
        executing->state = -1;
        stateTimeoutInline();
        return;
    }
    if (intType & 2) {
        executing->state = -1;
        stateError(0x1234567);
        return;
    }
    dvd_num_internal_retry = 0;
    if ((CurrCommand == 4) || (CurrCommand == 5) ||
        (CurrCommand == 13) || (CurrCommand == 15)) {
        ResetRequired = 1;
    }
    if (!CheckCancel(2)) {
        executing->state = 11;
        stateMotorStopped();
    }
}

void stateCheckID(void) {
    switch (CurrCommand) {
    case 3:
        if (DVDCompareDiskID(&CurrDiskID, executing->id)) {
            memcpy(IDShouldBe, &CurrDiskID, 0x20);
            executing->state = 1;
            DCInvalidateRange(&BB2.bootFilePosition, 0x20);
            dvd_last_state = (stateFunc)stateCheckID2a;
            stateCheckID2a(executing);
        } else {
            DVDLowStopMotor(cbForStateCheckID1);
        }
        break;
    default:
        if (memcmp(&CurrDiskID, IDShouldBe, 0x20)) {
            DVDLowStopMotor(cbForStateCheckID1);
        } else {
            dvd_last_state = (stateFunc)stateCheckID3;
            stateCheckID3(executing);
        }
        break;
    }
}

void stateCheckID3(DVDCommandBlock *block) {
    DVDLowAudioBufferConfig(IDShouldBe->streaming, 10, cbForStateCheckID3);
}

void stateCheckID2a(DVDCommandBlock *block) {
    DVDLowAudioBufferConfig(IDShouldBe->streaming, 10, cbForStateCheckID2a);
}

void cbForStateCheckID2a(u32 intType) {
    if (intType == 0x10) {
        executing->state = -1;
        __DVDStoreErrorCode(0x01234568);
        DVDReset();
        cbForStateError(0);
    } else if (intType & 1) {
        dvd_num_internal_retry = 0;
        stateCheckID2(executing);
    } else {
        DVDLowRequestError(cbForStateGettingError);
    }
}

void stateCheckID2(DVDCommandBlock *block) {
    DVDLowRead(&BB2, 32, 1056, cbForStateCheckID2);
}

void cbForStateCheckID1(u32 intType) {
    if (intType == 16) {
        executing->state = -1;
        stateTimeoutInline();
        return;
    }
    if (intType & 2) {
        executing->state = -1;
        stateError(0x1234567);
        return;
    }
    dvd_num_internal_retry = 0;
    if (!CheckCancel(1)) {
        executing->state = 6;
        stateMotorStopped();
    }
}

void cbForStateCheckID2(u32 intType) {
    if (intType == 0x10) {
        executing->state = -1;
        __DVDStoreErrorCode(0x01234568);
        DVDReset();
        cbForStateError(0);
    } else if (intType & 1) {
        dvd_num_internal_retry = 0;
        dvd_last_state = (stateFunc)stateReadingFST;
        if (bootInfo->FSTMaxLength < BB2.FSTLength) {
            OSPanic("dvd.c", VERSION_SELECT(647, 650, 647), "DVDChangeDisk(): FST in the new disc is too big.   ");
        }
        DVDLowRead(bootInfo->FSTLocation,
                    (BB2.FSTLength + 0x1f) & ~0x1f,
                    BB2.FSTPosition,
                    cbForStateReadingFST);
    } else {
        DVDLowRequestError(cbForStateGettingError);
    }
}

void cbForStateCheckID3(u32 intType) {
    if (intType == 16) {
        executing->state = -1;
        stateTimeoutInline();
        return;
    }
    if (intType & 1) {
        dvd_num_internal_retry = 0;
        if (!CheckCancel(0)) {
            executing->state = 1;
            stateBusy(executing);
        }
    } else {
        stateGettingErrorInline();
    }
}

void AlarmHandler(OSAlarm *alarm, OSContext *context) {
    DVDReset();
    DCInvalidateRange(&CurrDiskID, 32);
    dvd_last_state = (stateFunc)stateCoverClosed_CMD;
    stateCoverClosed_CMD(executing);
}

void stateCoverClosed() {

    DVDCommandBlock *finished;
    switch (CurrCommand) {
    case 5:
    case 4:
    case 13:
    case 15:
        __DVDClearWaitingQueue();
        finished = executing;
        executing = &(DummyCommandBlock);
        if (finished->callback) {
            (finished->callback)(-4, finished);
        }
        stateReady();
        break;
    default:
        DVDReset();
        OSCreateAlarm(&(ResetAlarm));
        OSSetAlarm(&(ResetAlarm), ((1150) * (((u32)__OSBusClock / 4) / 1000)), AlarmHandler);
        break;
    }
}

void stateCoverClosed_CMD(DVDCommandBlock *block) {
    DVDLowReadDiskID(&CurrDiskID, cbForStateCoverClosed);
}

void cbForStateCoverClosed(u32 intType) {
    if (intType == 0x10) {
        executing->state = -1;
        __DVDStoreErrorCode(0x01234568);
        DVDReset();
        cbForStateError(0);
    } else if (intType & 1) {
        dvd_num_internal_retry = 0;
        stateCheckID();
    } else {
        DVDLowRequestError(cbForStateGettingError);
    }
}

void stateMotorStopped(void) {
    DVDLowWaitCoverClose(cbForStateMotorStopped);
}

void cbForStateMotorStopped(u32 intType) {
    DVDCommandBlock *finished;

    __DIRegs[1] = 0;
    executing->state = 3;
    switch (CurrCommand) {
    case 5:
    case 4:
    case 13:
    case 15:
        __DVDClearWaitingQueue();
        finished = executing;
        executing = &(DummyCommandBlock);
        if (finished->callback) {
            (finished->callback)(-4, finished);
        }
        stateReady();
        break;
    default:
        DVDReset();
        OSCreateAlarm(&(ResetAlarm));
        OSSetAlarm(&(ResetAlarm),
                   ((1150) * (((u32)__OSBusClock / 4) / 1000)), AlarmHandler);
        break;
    }
}

static inline void stateCoverClosed_inline(void) {

    DVDCommandBlock *finished;
    switch (CurrCommand) {
    case 5:
    case 4:
    case 13:
    case 15:
        __DVDClearWaitingQueue();
        finished = executing;
        executing = &(DummyCommandBlock);
        if (finished->callback) {
            (finished->callback)(-4, finished);
        }
        stateReady();
        break;
    default:
        DVDReset();
        OSCreateAlarm(&(ResetAlarm));
        OSSetAlarm(&(ResetAlarm), ((1150) * (((u32)__OSBusClock / 4) / 1000)), AlarmHandler);
        break;
    }
}

void stateReady() {

    DVDCommandBlock *finished;
    if (!__DVDCheckWaitingQueue()) {
        executing = (DVDCommandBlock *)0;
        return;
    }
    if (PauseFlag) {
        PausingFlag = 1;
        executing = (DVDCommandBlock *)0;
        return;
    }
    executing = __DVDPopWaitingQueue();
    if (FatalErrorFlag) {
        executing->state = -1;
        finished = executing;
        executing = &(DummyCommandBlock);
        if (finished->callback) {
            (finished->callback)(-1, finished);
        }
        stateReady();
        return;
    }
    CurrCommand = executing->command;
    if (ResumeFromHere) {
        switch (ResumeFromHere) {
        case 2:
            executing->state = 11;
            stateMotorStoppedInline();
            break;
        case 3:
            executing->state = 4;
            stateMotorStoppedInline();
            break;
        case 4:
            executing->state = 5;
            stateMotorStoppedInline();
            break;
        case 1:
        case 7:
        case 6:
            executing->state = 3;
            stateCoverClosed_inline();
            break;
        case 5:
            executing->state = -1;
            stateError(CancelLastError);
            break;
        }
        ResumeFromHere = 0;
    } else {
        executing->state = 1;
        stateBusy(executing);
    }
}

void stateBusy(DVDCommandBlock *block) {
    DVDCommandBlock *finished;
    dvd_last_state = stateBusy;
    switch (block->command) {
    case 5:
        __DIRegs[1] = __DIRegs[1];
        block->currTransferSize = sizeof(DVDDiskID);
        DVDLowReadDiskID(block->addr, cbForStateBusy);
        break;
    case 1:
    case 4:
        if (!block->length) {
            finished = executing;
            executing = &DummyCommandBlock;
            finished->state = 0;
            if (finished->callback) {
                finished->callback(0, finished);
            }
            stateReady();
        } else {
            __DIRegs[1] = __DIRegs[1];
            block->currTransferSize = block->length - block->transferredSize > 0x80000
                                          ? 0x80000
                                          : block->length - block->transferredSize;
            DVDLowRead((void *)((u8 *)block->addr + block->transferredSize),
                        block->currTransferSize, block->offset + block->transferredSize,
                        cbForStateBusy);
        }
        break;
    case 2:
        __DIRegs[1] = __DIRegs[1];
        DVDLowSeek(block->offset, cbForStateBusy);
        break;
    case 3:
        DVDLowStopMotor(cbForStateBusy);
        break;
    case 15:
        DVDLowStopMotor(cbForStateBusy);
        break;
    case 6:
        __DIRegs[1] = __DIRegs[1];
        if (dvd_auto_finishing) {
            executing->currTransferSize = 0;
            DVDLowRequestAudioStatus(0, cbForStateBusy);
        } else {
            executing->currTransferSize = 1;
            DVDLowAudioStream(0, block->length, block->offset, cbForStateBusy);
        }
        break;
    case 7:
        __DIRegs[1] = __DIRegs[1];
        DVDLowAudioStream(0x10000, 0, 0, cbForStateBusy);
        break;
    case 8:
        __DIRegs[1] = __DIRegs[1];
        dvd_auto_finishing = 1;
        DVDLowAudioStream(0, 0, 0, cbForStateBusy);
        break;
    case 9:
        __DIRegs[1] = __DIRegs[1];
        DVDLowRequestAudioStatus(0, cbForStateBusy);
        break;
    case 10:
        __DIRegs[1] = __DIRegs[1];
        DVDLowRequestAudioStatus(0x10000, cbForStateBusy);
        break;
    case 11:
        __DIRegs[1] = __DIRegs[1];
        DVDLowRequestAudioStatus(0x20000, cbForStateBusy);
        break;
    case 12:
        __DIRegs[1] = __DIRegs[1];
        DVDLowRequestAudioStatus(0x30000, cbForStateBusy);
        break;
    case 13:
        __DIRegs[1] = __DIRegs[1];
        DVDLowAudioBufferConfig(block->offset, block->length, cbForStateBusy);
        break;
    case 14:
        __DIRegs[1] = __DIRegs[1];
        block->currTransferSize = sizeof(DVDDriveInfo);
        DVDLowInquiry(block->addr, cbForStateBusy);
        break;
    default:
        checkOptionalCommand(block, cbForStateBusy);
        break;
    }
}
static u32 ImmCommand[] = {0xFFFFFFFF};


static inline BOOL IsImmCommandWithResult(u32 command) {
    static u32 dvd_imm_command_table[20] = {
        0xFFFFFFFFU, 0xFFFFFFFFU, 0xFFFFFFFFU,
        0x44564443U, 0x68616E67U, 0x65446973U, 0x6B417379U, 0x6E632829U,
        0x3A20596FU, 0x75206361U, 0x6E277420U, 0x73706563U, 0x69667920U,
        0x4E554C4CU, 0x20746F20U, 0x636F6D70U, 0x616E7920U, 0x6E616D65U,
        0x2E20200AU, 0x00000000U
    };
    u32 i;
    if (command == 9 || command == 10 || command == 11 || command == 12) {
        return 1;
    }
    for (i = 0; i < 3; i++) {
        if (command == dvd_imm_command_table[i])
            return 1;
    }
    return 0;
}

static inline BOOL IsDmaCommand(u32 command) {
    u32 i;
    if (command == 1 || command == 4 || command == 5 || command == 14)
        return 1;
    for (i = 0; i < sizeof(ImmCommand) / sizeof(ImmCommand[0]); i++) {
        if (command == ImmCommand[i])
            return 1;
    }
    return 0;
}

void cbForStateBusy(u32 intType) {
    DVDCommandBlock *finished;
    if (intType == 16) {
        executing->state = -1;
        stateTimeoutInline();
        return;
    }
    if ((CurrCommand == 3) || (CurrCommand == 15)) {
        if (intType & 2) {
            executing->state = -1;
            stateError(0x1234567);
            return;
        }
        dvd_num_internal_retry = 0;
        if (CurrCommand == 15) {
            ResetRequired = 1;
        }
        if (CheckCancel(7)) {
            return;
        }
        executing->state = 7;
        stateMotorStoppedInline();
        return;
    }
    if (IsDmaCommand(CurrCommand)) {
        executing->transferredSize += executing->currTransferSize - __DIRegs[6];
    }
    if (intType & 8) {
        dvd_canceling = 0;
        finished = executing;
        executing = &DummyCommandBlock;
        finished->state = 10;
        if (finished->callback)
            (*finished->callback)(-3, finished);
        if (dvd_cancel_callback)
            (dvd_cancel_callback)(0, finished);
        stateReady();
        return;
    }
    if (intType & 1) {
        dvd_num_internal_retry = 0;
        if (CheckCancel(0))
            return;
        if (IsDmaCommand(CurrCommand)) {
            if (executing->transferredSize != executing->length) {
                stateBusy(executing);
                return;
            }
            finished = executing;
            executing = &DummyCommandBlock;
            finished->state = 0;
            if (finished->callback) {
                (finished->callback)((s32)finished->transferredSize, finished);
            }
            stateReady();
        } else if (IsImmCommandWithResult(CurrCommand)) {
            s32 result;
            if ((CurrCommand == 11) || (CurrCommand == 10)) {
                result = (s32)(__DIRegs[8] << 2);
            } else {
                result = (s32)__DIRegs[8];
            }
            finished = executing;
            executing = &DummyCommandBlock;
            finished->state = 0;
            if (finished->callback) {
                (finished->callback)(result, finished);
            }
            stateReady();
        } else if (CurrCommand == 6) {
            if (executing->currTransferSize == 0) {
                if (__DIRegs[8] & 1) {
                    finished = executing;
                    executing = &DummyCommandBlock;
                    finished->state = 9;
                    if (finished->callback) {
                        (finished->callback)(-2, finished);
                    }
                    stateReady();
                } else {
                    dvd_auto_finishing = 0;
                    executing->currTransferSize = 1;
                    DVDLowAudioStream(0, executing->length, executing->offset,
                                      cbForStateBusy);
                }
            } else {
                finished = executing;
                executing = &DummyCommandBlock;
                finished->state = 0;
                if (finished->callback) {
                    (finished->callback)(0, finished);
                }
                stateReady();
            }
        } else {
            finished = executing;
            executing = &DummyCommandBlock;
            finished->state = 0;
            if (finished->callback) {
                (finished->callback)(0, finished);
            }
            stateReady();
        }
    } else {
        if (CurrCommand == 14) {
            executing->state = -1;
            stateError(0x01234567);
            return;
        }
        if ((CurrCommand == 1 || CurrCommand == 4 || CurrCommand == 5 ||
             CurrCommand == 14) &&
            (executing->transferredSize == executing->length)) {
            if (CheckCancel(0)) {
                return;
            }
            finished = executing;
            executing = &DummyCommandBlock;
            finished->state = 0;
            if (finished->callback) {
                (finished->callback)((s32)finished->transferredSize, finished);
            }
            stateReady();
            return;
        }
        stateGettingErrorInline();
    }
}

u32 DVDReadAbsAsyncPrio(DVDCommandBlock *block, void *addr, u32 length, u32 offset, void *callback, u32 prio) {
    u32 result;
    u32 interrupts;
    u64 alignment;

    alignment = 0;
    block->command = 1;
    block->addr = addr;
    block->length = length;
    block->offset = offset;
    block->transferredSize = 0;
    block->callback = (DVDCBCallback)callback;

    if (autoInvalidation != 0) {
        if (block->command == 1 ||
            (block->command - 4) <= 1 ||
            block->command == 0xe) {
            DCInvalidateRange(block->addr, block->length);
        }
    }

    interrupts = OSDisableInterrupts();
    block->state = 2;
    result = __DVDPushWaitingQueue(prio, block);

    if (executing == NULL && PauseFlag == 0) {
        stateReady();
    }

    OSRestoreInterrupts(interrupts);
    return result;
}

u32 DVDReadAbsAsyncForBS(DVDCommandBlock *block, void *addr, u32 length, u32 offset,
                void *callback) {
    u32 result;
    u32 interrupts;
    u64 alignment;

    block->command = 4;
    block->addr = addr;
    block->length = length;
    block->offset = offset;
    block->transferredSize = 0;
    block->callback = (DVDCBCallback)callback;

    if (autoInvalidation != 0) {
        if (block->command == 1 ||
            (block->command - 4) <= 1 ||
            block->command == 0xe) {
            DCInvalidateRange(block->addr, block->length);
        }
    }

    interrupts = OSDisableInterrupts();
    block->state = 2;
    result = __DVDPushWaitingQueue(2, block);

    if (executing == NULL && PauseFlag == 0) {
        stateReady();
    }

    OSRestoreInterrupts(interrupts);
    return result;
}

u32 DVDReadDiskID(DVDCommandBlock *block, void *addr, void *callback) {
    u32 result;
    u32 interrupts;
    u64 alignment;

    alignment = 0;
    block->command = 5;
    block->addr = addr;
    block->length = 0x20;
    block->offset = 0;
    block->transferredSize = 0;
    block->callback = (DVDCBCallback)callback;

    if (autoInvalidation != 0) {
        if (block->command == 1 ||
            (block->command - 4) <= 1 ||
            block->command == 0xe) {
            DCInvalidateRange(block->addr, block->length);
        }
    }

    interrupts = OSDisableInterrupts();
    block->state = 2;
    result = __DVDPushWaitingQueue(2, block);

    if (executing == NULL && PauseFlag == 0) {
        stateReady();
    }

    OSRestoreInterrupts(interrupts);
    return result + (u32)alignment;
}

u32 DVDCancelStreamAsync(DVDCommandBlock *block, void *callback) {
    u32 result;
    u32 interrupts;
    u64 alignment;

    block->command = 7;
    block->callback = (DVDCBCallback)callback;

    if (autoInvalidation != 0) {
        if (block->command == 1 ||
            (block->command - 4) <= 1 ||
            block->command == 0xe) {
            DCInvalidateRange(block->addr, block->length);
        }
    }

    interrupts = OSDisableInterrupts();
    block->state = 2;
    result = __DVDPushWaitingQueue(1, block);

    if (executing == NULL && PauseFlag == 0) {
        stateReady();
    }

    OSRestoreInterrupts(interrupts);
    return result;
}

u32 DVDInquiryAsync(DVDCommandBlock *block, void *addr, void *callback) {
    u32 result;
    u32 interrupts;
    u64 alignment;

    alignment = 0;
    block->command = 0xe;
    block->addr = addr;
    block->length = 0x20;
    block->transferredSize = 0;
    block->callback = (DVDCBCallback)callback;

    if (autoInvalidation != 0) {
        if (block->command == 1 ||
            (block->command - 4) <= 1 ||
            block->command == 0xe) {
            DCInvalidateRange(block->addr, block->length);
        }
    }

    interrupts = OSDisableInterrupts();
    block->state = 2;
    result = __DVDPushWaitingQueue(2, block);

    if (executing == NULL && PauseFlag == 0) {
        stateReady();
    }

    OSRestoreInterrupts(interrupts);
    return result + (u32)alignment;
}

void DVDReset(void) {
    DVDLowReset();
    __DIRegs[0] = 0x2a;
    __DIRegs[1] = __DIRegs[1];
    ResetRequired = 0;
    ResumeFromHere = 0;
}

s32 DVDGetCommandBlockStatus(const DVDCommandBlock *block) {
    BOOL enabled;
    s32 retVal;
    enabled = OSDisableInterrupts();
    if (block->state == 3) {
        retVal = 1;
    } else {
        retVal = block->state;
    }
    OSRestoreInterrupts(enabled);
    return retVal;
}

s32 DVDGetDriveStatus(void) {
    u32 enabled;
    uintptr_t retVal;
    u32 innerEnabled;
    u32 outer_interrupt_state, inner_interrupt_state, restore_result;
    outer_interrupt_state = OSDisableInterrupts();
    enabled = (outer_interrupt_state + 0);
    innerEnabled = outer_interrupt_state;
    if ((s32)FatalErrorFlag != 0) {
    retVal = -1;
    } else {
    if ((s32)PausingFlag != 0) {
    retVal = 8;
    } else {
    retVal = (uintptr_t)executing;
    if (retVal == 0) {
    retVal = 0;
    } else {
    if (retVal == (uintptr_t)&DummyCommandBlock) {
    retVal = 0;
    } else {
    inner_interrupt_state = OSDisableInterrupts();
    innerEnabled = inner_interrupt_state;
    retVal = *(u32 *)((u8 *)retVal + 12);
    if ((intptr_t)retVal == 3) {
    retVal = 1;
    }
    restore_result = OSRestoreInterrupts(innerEnabled);
    innerEnabled = restore_result;
    }
    }
    }
    }
    OSRestoreInterrupts(enabled);
    return retVal;
}

BOOL DVDSetAutoInvalidation(BOOL autoInval) {
    BOOL prev;
    prev = autoInvalidation;
    autoInvalidation = autoInval;
    return prev;
}

void DVDResume(void) {
    u32 interrupts;

    interrupts = OSDisableInterrupts();
    PauseFlag = 0;
    if (PausingFlag) {
        PausingFlag = 0;
        stateReady();
    }
    OSRestoreInterrupts(interrupts);
}

BOOL DVDCancelAsync(DVDCommandBlock *block, DVDCBCallback callback) {
    BOOL enabled;
    DVDLowCallback old;
    DVDCommandBlock *finished;
    enabled = OSDisableInterrupts();
    switch (block->state) {
    case -1:
    case 0:
    case 10:
        if (callback)
            (*callback)(0, block);
        break;
    case 1:
        if (dvd_canceling) {
            OSRestoreInterrupts(enabled);
            return 0;
        }
        dvd_canceling = 1;
        dvd_cancel_callback = callback;
        if (block->command == 4 || block->command == 1) {
            DVDLowBreak();
        }
        break;
    case 2:
        __DVDDequeueWaitingQueue(block);
        block->state = 10;
        if (block->callback)
            (block->callback)(-3, block);
        if (callback)
            (*callback)(0, block);
        break;
    case 3:
        switch (block->command) {
        case 5:
        case 4:
        case 13:
        case 15:
            if (callback)
                (*callback)(0, block);
            break;
        default:
            if (dvd_canceling) {
                OSRestoreInterrupts(enabled);
                return 0;
            }
            dvd_canceling = 1;
            dvd_cancel_callback = callback;
            break;
        }
        break;
    case 4:
    case 5:
    case 6:
    case 7:
    case 11:
        old = DVDLowClearCallback();
        if (old != cbForStateMotorStopped) {
            OSRestoreInterrupts(enabled);
            return 0;
        }
        if (block->state == 4)
            ResumeFromHere = 3;
        if (block->state == 5)
            ResumeFromHere = 4;
        if (block->state == 6)
            ResumeFromHere = 1;
        if (block->state == 11)
            ResumeFromHere = 2;
        if (block->state == 7)
            ResumeFromHere = 7;
        executing = &DummyCommandBlock;
        block->state = 10;
        if (block->callback) {
            (block->callback)(-3, block);
        }
        if (callback) {
            (callback)(0, block);
        }
        stateReady();
        break;
    }
    OSRestoreInterrupts(enabled);
    return 1;
}

s32 DVDCancel(DVDCommandBlock *block) {
    BOOL interrupt_state;
    s32 state;
    u32 command;

    if (DVDCancelAsync(block, cbForCancelSync) == 0) {
        return -1;
    }

    interrupt_state = OSDisableInterrupts();
    for (;;) {
        state = block->state;
        if ((u32)(state + 1) <= 1 || state == 10) {
            break;
        }
        if (state == 3) {
            command = block->command;
            if ((command - 4) <= 1 || command == 13 || command == 15) {
                break;
            }
        }
        OSSleepThread(&__DVDThreadQueue);
    }
    OSRestoreInterrupts(interrupt_state);
    return 0;
}

void cbForCancelSync(s32 result, DVDCommandBlock *block) {
    OSWakeupThread(&__DVDThreadQueue);
}

DVDDiskID *DVDGetCurrentDiskID(void) {
    return (DVDDiskID *)0x80000000; /* fzgx-allow: A1,A2 unnamed OS/hardware memory */
}

BOOL DVDCheckDisk(void) {
    BOOL enabled;
    s32 retVal;
    s32 state;
    u32 coverReg;
    enabled = OSDisableInterrupts();
    if (FatalErrorFlag) {
        state = -1;
    } else if (PausingFlag) {
        state = 8;
    } else {
        if (executing == (DVDCommandBlock *)0) {
            state = 0;
        } else if (executing == &DummyCommandBlock) {
            state = 0;
        } else {
            state = executing->state;
        }
    }
    switch (state) {
    case 1:
    case 9:
    case 10:
    case 2:
        retVal = 1;
        break;
    case -1:
    case 11:
    case 7:
    case 3:
    case 4:
    case 5:
    case 6:
        retVal = 0;
        break;
    case 0:
    case 8:
        coverReg = __DIRegs[1];
        if (((coverReg >> 2) & 1) || (coverReg & 1)) {
            retVal = 0;
        } else if (ResumeFromHere) {
            retVal = 0;
        } else {
            retVal = 1;
        }
    }
    OSRestoreInterrupts(enabled);
    return retVal;
}

static inline void DVDPause(void) {
    BOOL level;
    level = OSDisableInterrupts();
    PauseFlag = 1;
    if (executing == (DVDCommandBlock *)0) {
        PausingFlag = 1;
    }
    OSRestoreInterrupts(level);
}

static inline void DVDResume_inline(void) {
    BOOL level;
    level = OSDisableInterrupts();
    PauseFlag = 0;
    if (PausingFlag) {
        PausingFlag = 0;
        stateReady();
    }
    OSRestoreInterrupts(level);
}

static inline BOOL DVDCancelAllAsync(DVDCBCallback callback) {
    BOOL enabled;
    DVDCommandBlock *p;
    BOOL retVal;
    enabled = OSDisableInterrupts();
    DVDPause();
    while ((p = __DVDPopWaitingQueue()) != 0) {
        DVDCancelAsync(p, 0);
    }
    if (executing)
        retVal = DVDCancelAsync(executing, callback);
    else {
        retVal = 1;
        if (callback)
            (*callback)(0, 0);
    }
    DVDResume_inline();
    OSRestoreInterrupts(enabled);
    return retVal;
}

void __DVDPrepareResetAsync(DVDCBCallback callback) {
    BOOL enabled;
    enabled = OSDisableInterrupts();
    __DVDClearWaitingQueue();
    if (dvd_canceling) {
        dvd_cancel_callback = callback;
    } else {
        if (executing) {
            executing->callback = 0;
        }
        DVDCancelAllAsync(callback);
    }
    OSRestoreInterrupts(enabled);
}

#if VERSION == VERSION_PAL
BOOL __DVDLowTestAlarm(OSAlarm *alarm);

BOOL __DVDTestAlarm(OSAlarm *alarm) {
    if (alarm == &ResetAlarm) {
        return TRUE;
    }
    return __DVDLowTestAlarm(alarm);
}
#endif
