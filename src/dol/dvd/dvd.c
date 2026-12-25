#include "dolphin/dvd/DVDPriv.h"
#include "dolphin/os/OSInterrupt.h"
#include "dolphin/dvd.h"
#include "dolphin/os/OSAlarm.h"
#include "dolphin/os/OSInternal.h"
#include "dolphin/os/OSCache.h"
#include "dolphin/os/OSError.h"
#include "dolphin/os_address.h"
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
#include "dol/fstload.h"

typedef volatile s32 vs32; /* fzgx-allow: S2 SDK asynchronous state */

#include "dolphin/os/OSBootInfo.h"

/* ResumeFromHere: where a stopped command goes on */
#define RESUME_WRONG_DISK 1
#define RESUME_RETRY 2
#define RESUME_NO_DISK 3
#define RESUME_COVER_OPEN 4
#define RESUME_ERROR 5
#define RESUME_DISK_CHANGED 6
#define RESUME_MOTOR_STOPPED 7

/* the first byte of a drive error */
#define DRIVE_COVER_OPEN 0x1000000
#define DRIVE_DISK_CHANGED 0x2000000
#define DRIVE_NO_DISK 0x3000000

/* The error path uses the linker-backed alias of the DI register bank. */
extern vu32 __DVDRegs[16];
typedef void (*DVDOptionalCommandChecker)(DVDCommandBlock *block, DVDLowCallback cb);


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
typedef DVDCommandBlock CommandBlock;

BOOL DVDCompareDiskID(const DVDDiskID *id1, const DVDDiskID *id2);
extern BOOL DVDLowRead(void *addr, u32 length, u32 offset, DVDLowCallback callback);
extern BOOL DVDLowSeek(u32 offset, DVDLowCallback callback);
extern BOOL DVDLowWaitCoverClose(DVDLowCallback callback);
extern BOOL DVDLowReadDiskID(DVDDiskID *diskID, DVDLowCallback callback);
extern BOOL DVDLowStopMotor(DVDLowCallback callback);
extern BOOL DVDLowRequestError(DVDLowCallback callback);
extern BOOL DVDLowInquiry(DVDDriveInfo *info, DVDLowCallback callback);
extern BOOL DVDLowAudioStream(u32 subcmd, u32 length, u32 offset, DVDLowCallback callback);
extern BOOL DVDLowRequestAudioStatus(u32 subcmd, DVDLowCallback callback);
extern BOOL DVDLowAudioBufferConfig(BOOL enable, u32 size, DVDLowCallback callback);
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
        finished->state = DVD_STATE_CANCELED;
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

void DVDInit(void) {
    if (DVDInitialized) {
        return;
    }
    OSRegisterVersion(__DVDVersion);
    DVDInitialized = 1;
    __DVDFSInit();
    __DVDClearWaitingQueue();
    __DVDInitWA();
    bootInfo = OSPhysicalToCached(0x0000);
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
    DVDLowRead(bootInfo->FSTLocation, OSRoundUp32B(BB2.FSTLength),
                BB2.FSTPosition, cbForStateReadingFST);
}

void cbForStateReadingFST(u32 intType) {
    CommandBlock *old;

    if (intType == DVD_INTTYPE_TIMEOUT) {
        executing->state = DVD_STATE_FATAL_ERROR;
        stateTimeout();
    } else if ((intType & DVD_INTTYPE_TC) != 0) {
        dvd_num_internal_retry = 0;
        __DVDFSInit();
        old = executing;
        executing = &DummyCommandBlock;
        old->state = DVD_STATE_END;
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

    if (intType == DVD_INTTYPE_TIMEOUT) {
        block = executing;
        block->state = DVD_STATE_FATAL_ERROR;
        stateTimeout();
    } else {
        __DVDPrintFatalMessage();
        block = executing;
        FatalErrorFlag = 1;
        executing = &DummyCommandBlock;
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
        executing->command == DVD_COMMAND_READID) {
        return 2;
    }
    return 3;
}

void cbForStateGettingError(u32 intType) {
    u32 error;
    u32 status;
    u32 errorCategory;
    u32 resume;
    if (intType == DVD_INTTYPE_TIMEOUT) {
        executing->state = DVD_STATE_FATAL_ERROR;
        stateTimeoutInline();
        return;
    }
    if (intType & DVD_INTTYPE_DE) {
        executing->state = DVD_STATE_FATAL_ERROR;
        stateError(0x1234567);
        return;
    }
    error = __DIRegs[8];
    status = error & 0xff000000;
    errorCategory = CategorizeError(error);
    if (errorCategory == 1) {
        executing->state = DVD_STATE_FATAL_ERROR;
        stateError(error);
        return;
    }
    if ((errorCategory == 2) || (errorCategory == 3)) {
        resume = 0;
    } else {
        if (status == DRIVE_COVER_OPEN)
            resume = RESUME_COVER_OPEN;
        else if (status == DRIVE_DISK_CHANGED)
            resume = RESUME_DISK_CHANGED;
        else if (status == DRIVE_NO_DISK)
            resume = RESUME_NO_DISK;
        else
            resume = RESUME_ERROR;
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
    if (status == DRIVE_COVER_OPEN) {
        executing->state = DVD_STATE_COVER_OPEN;
        stateMotorStopped();
        return;
    } else if (status == DRIVE_DISK_CHANGED) {
        executing->state = DVD_STATE_COVER_CLOSED;
        stateCoverClosed();
        return;
    } else if (status == DRIVE_NO_DISK) {
        executing->state = DVD_STATE_NO_DISK;
        stateMotorStopped();
        return;
    } else {
        executing->state = DVD_STATE_FATAL_ERROR;
        stateError(0x1234567);
        return;
    }
}

void cbForUnrecoveredError(u32 intType) {
    if (intType == DVD_INTTYPE_TIMEOUT) {
        executing->state = DVD_STATE_FATAL_ERROR;
        __DVDStoreErrorCode(0x01234568);
        DVDReset();
        cbForStateError(0);
    } else if (intType & DVD_INTTYPE_TC) {
        stateGoToRetry();
    } else {
        DVDLowRequestError(cbForUnrecoveredErrorRetry);
    }
}

void cbForUnrecoveredErrorRetry(u32 intType) {
    if (intType == DVD_INTTYPE_TIMEOUT) {
        executing->state = DVD_STATE_FATAL_ERROR;
        __DVDStoreErrorCode(0x01234568);
        DVDReset();
        cbForStateError(0);
    } else {
        executing->state = DVD_STATE_FATAL_ERROR;
        if (intType & DVD_INTTYPE_DE) {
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
    if (intType == DVD_INTTYPE_TIMEOUT) {
        executing->state = DVD_STATE_FATAL_ERROR;
        stateTimeoutInline();
        return;
    }
    if (intType & DVD_INTTYPE_DE) {
        executing->state = DVD_STATE_FATAL_ERROR;
        stateError(0x1234567);
        return;
    }
    dvd_num_internal_retry = 0;
    if ((CurrCommand == DVD_COMMAND_BSREAD) || (CurrCommand == DVD_COMMAND_READID) ||
        (CurrCommand == DVD_COMMAND_AUDIO_BUFFER_CONFIG) || (CurrCommand == DVD_COMMAND_BS_CHANGE_DISK)) {
        ResetRequired = 1;
    }
    if (!CheckCancel(2)) {
        executing->state = DVD_STATE_RETRY;
        stateMotorStopped();
    }
}

void stateCheckID(void) {
    switch (CurrCommand) {
    case DVD_COMMAND_CHANGE_DISK:
        if (DVDCompareDiskID(&CurrDiskID, executing->id)) {
            memcpy(IDShouldBe, &CurrDiskID, 0x20);
            executing->state = DVD_STATE_BUSY;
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
    if (intType == DVD_INTTYPE_TIMEOUT) {
        executing->state = DVD_STATE_FATAL_ERROR;
        __DVDStoreErrorCode(0x01234568);
        DVDReset();
        cbForStateError(0);
    } else if (intType & DVD_INTTYPE_TC) {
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
    if (intType == DVD_INTTYPE_TIMEOUT) {
        executing->state = DVD_STATE_FATAL_ERROR;
        stateTimeoutInline();
        return;
    }
    if (intType & DVD_INTTYPE_DE) {
        executing->state = DVD_STATE_FATAL_ERROR;
        stateError(0x1234567);
        return;
    }
    dvd_num_internal_retry = 0;
    if (!CheckCancel(1)) {
        executing->state = DVD_STATE_WRONG_DISK;
        stateMotorStopped();
    }
}

void cbForStateCheckID2(u32 intType) {
    if (intType == DVD_INTTYPE_TIMEOUT) {
        executing->state = DVD_STATE_FATAL_ERROR;
        __DVDStoreErrorCode(0x01234568);
        DVDReset();
        cbForStateError(0);
    } else if (intType & DVD_INTTYPE_TC) {
        dvd_num_internal_retry = 0;
        dvd_last_state = (stateFunc)stateReadingFST;
        if (bootInfo->FSTMaxLength < BB2.FSTLength) {
            OSPanic("dvd.c", VERSION_SELECT(647, 650, 647), "DVDChangeDisk(): FST in the new disc is too big.   ");
        }
        DVDLowRead(bootInfo->FSTLocation,
                    OSRoundUp32B(BB2.FSTLength),
                    BB2.FSTPosition,
                    cbForStateReadingFST);
    } else {
        DVDLowRequestError(cbForStateGettingError);
    }
}

void cbForStateCheckID3(u32 intType) {
    if (intType == DVD_INTTYPE_TIMEOUT) {
        executing->state = DVD_STATE_FATAL_ERROR;
        stateTimeoutInline();
        return;
    }
    if (intType & DVD_INTTYPE_TC) {
        dvd_num_internal_retry = 0;
        if (!CheckCancel(0)) {
            executing->state = DVD_STATE_BUSY;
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
    case DVD_COMMAND_READID:
    case DVD_COMMAND_BSREAD:
    case DVD_COMMAND_AUDIO_BUFFER_CONFIG:
    case DVD_COMMAND_BS_CHANGE_DISK:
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
    if (intType == DVD_INTTYPE_TIMEOUT) {
        executing->state = DVD_STATE_FATAL_ERROR;
        __DVDStoreErrorCode(0x01234568);
        DVDReset();
        cbForStateError(0);
    } else if (intType & DVD_INTTYPE_TC) {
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
    executing->state = DVD_STATE_COVER_CLOSED;
    switch (CurrCommand) {
    case DVD_COMMAND_READID:
    case DVD_COMMAND_BSREAD:
    case DVD_COMMAND_AUDIO_BUFFER_CONFIG:
    case DVD_COMMAND_BS_CHANGE_DISK:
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
    case DVD_COMMAND_READID:
    case DVD_COMMAND_BSREAD:
    case DVD_COMMAND_AUDIO_BUFFER_CONFIG:
    case DVD_COMMAND_BS_CHANGE_DISK:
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
        executing->state = DVD_STATE_FATAL_ERROR;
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
        case RESUME_RETRY:
            executing->state = DVD_STATE_RETRY;
            stateMotorStoppedInline();
            break;
        case RESUME_NO_DISK:
            executing->state = DVD_STATE_NO_DISK;
            stateMotorStoppedInline();
            break;
        case RESUME_COVER_OPEN:
            executing->state = DVD_STATE_COVER_OPEN;
            stateMotorStoppedInline();
            break;
        case RESUME_WRONG_DISK:
        case RESUME_MOTOR_STOPPED:
        case RESUME_DISK_CHANGED:
            executing->state = DVD_STATE_COVER_CLOSED;
            stateCoverClosed_inline();
            break;
        case RESUME_ERROR:
            executing->state = DVD_STATE_FATAL_ERROR;
            stateError(CancelLastError);
            break;
        }
        ResumeFromHere = 0;
    } else {
        executing->state = DVD_STATE_BUSY;
        stateBusy(executing);
    }
}

void stateBusy(DVDCommandBlock *block) {
    DVDCommandBlock *finished;
    dvd_last_state = stateBusy;
    switch (block->command) {
    case DVD_COMMAND_READID:
        __DIRegs[1] = __DIRegs[1];
        block->currTransferSize = sizeof(DVDDiskID);
        DVDLowReadDiskID(block->addr, cbForStateBusy);
        break;
    case DVD_COMMAND_READ:
    case DVD_COMMAND_BSREAD:
        if (!block->length) {
            finished = executing;
            executing = &DummyCommandBlock;
            finished->state = DVD_STATE_END;
            if (finished->callback) {
                finished->callback(0, finished);
            }
            stateReady();
        } else {
            __DIRegs[1] = __DIRegs[1];
            block->currTransferSize = block->length - block->transferredSize > 0x80000
                                          ? 0x80000
                                          : block->length - block->transferredSize;
            DVDLowRead(((u8 *)block->addr + block->transferredSize),
                        block->currTransferSize, block->offset + block->transferredSize,
                        cbForStateBusy);
        }
        break;
    case DVD_COMMAND_SEEK:
        __DIRegs[1] = __DIRegs[1];
        DVDLowSeek(block->offset, cbForStateBusy);
        break;
    case DVD_COMMAND_CHANGE_DISK:
        DVDLowStopMotor(cbForStateBusy);
        break;
    case DVD_COMMAND_BS_CHANGE_DISK:
        DVDLowStopMotor(cbForStateBusy);
        break;
    case DVD_COMMAND_INITSTREAM:
        __DIRegs[1] = __DIRegs[1];
        if (dvd_auto_finishing) {
            executing->currTransferSize = 0;
            DVDLowRequestAudioStatus(0, cbForStateBusy);
        } else {
            executing->currTransferSize = 1;
            DVDLowAudioStream(0, block->length, block->offset, cbForStateBusy);
        }
        break;
    case DVD_COMMAND_CANCELSTREAM:
        __DIRegs[1] = __DIRegs[1];
        DVDLowAudioStream(0x10000, 0, 0, cbForStateBusy);
        break;
    case DVD_COMMAND_STOP_STREAM_AT_END:
        __DIRegs[1] = __DIRegs[1];
        dvd_auto_finishing = 1;
        DVDLowAudioStream(0, 0, 0, cbForStateBusy);
        break;
    case DVD_COMMAND_REQUEST_AUDIO_ERROR:
        __DIRegs[1] = __DIRegs[1];
        DVDLowRequestAudioStatus(0, cbForStateBusy);
        break;
    case DVD_COMMAND_REQUEST_PLAY_ADDR:
        __DIRegs[1] = __DIRegs[1];
        DVDLowRequestAudioStatus(0x10000, cbForStateBusy);
        break;
    case DVD_COMMAND_REQUEST_START_ADDR:
        __DIRegs[1] = __DIRegs[1];
        DVDLowRequestAudioStatus(0x20000, cbForStateBusy);
        break;
    case DVD_COMMAND_REQUEST_LENGTH:
        __DIRegs[1] = __DIRegs[1];
        DVDLowRequestAudioStatus(0x30000, cbForStateBusy);
        break;
    case DVD_COMMAND_AUDIO_BUFFER_CONFIG:
        __DIRegs[1] = __DIRegs[1];
        DVDLowAudioBufferConfig(block->offset, block->length, cbForStateBusy);
        break;
    case DVD_COMMAND_INQUIRY:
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
    if (command == DVD_COMMAND_REQUEST_AUDIO_ERROR || command == DVD_COMMAND_REQUEST_PLAY_ADDR || command == DVD_COMMAND_REQUEST_START_ADDR || command == DVD_COMMAND_REQUEST_LENGTH) {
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
    if (command == DVD_COMMAND_READ || command == DVD_COMMAND_BSREAD || command == DVD_COMMAND_READID || command == DVD_COMMAND_INQUIRY)
        return 1;
    for (i = 0; i < sizeof(ImmCommand) / sizeof(ImmCommand[0]); i++) {
        if (command == ImmCommand[i])
            return 1;
    }
    return 0;
}

void cbForStateBusy(u32 intType) {
    DVDCommandBlock *finished;
    if (intType == DVD_INTTYPE_TIMEOUT) {
        executing->state = DVD_STATE_FATAL_ERROR;
        stateTimeoutInline();
        return;
    }
    if ((CurrCommand == DVD_COMMAND_CHANGE_DISK) || (CurrCommand == DVD_COMMAND_BS_CHANGE_DISK)) {
        if (intType & DVD_INTTYPE_DE) {
            executing->state = DVD_STATE_FATAL_ERROR;
            stateError(0x1234567);
            return;
        }
        dvd_num_internal_retry = 0;
        if (CurrCommand == DVD_COMMAND_BS_CHANGE_DISK) {
            ResetRequired = 1;
        }
        if (CheckCancel(7)) {
            return;
        }
        executing->state = DVD_STATE_MOTOR_STOPPED;
        stateMotorStoppedInline();
        return;
    }
    if (IsDmaCommand(CurrCommand)) {
        executing->transferredSize += executing->currTransferSize - __DIRegs[6];
    }
    if (intType & DVD_INTTYPE_BR) {
        dvd_canceling = 0;
        finished = executing;
        executing = &DummyCommandBlock;
        finished->state = DVD_STATE_CANCELED;
        if (finished->callback)
            (*finished->callback)(-3, finished);
        if (dvd_cancel_callback)
            (dvd_cancel_callback)(0, finished);
        stateReady();
        return;
    }
    if (intType & DVD_INTTYPE_TC) {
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
            finished->state = DVD_STATE_END;
            if (finished->callback) {
                (finished->callback)((s32)finished->transferredSize, finished);
            }
            stateReady();
        } else if (IsImmCommandWithResult(CurrCommand)) {
            s32 result;
            if ((CurrCommand == DVD_COMMAND_REQUEST_START_ADDR) || (CurrCommand == DVD_COMMAND_REQUEST_PLAY_ADDR)) {
                result = (s32)(__DIRegs[8] << 2);
            } else {
                result = (s32)__DIRegs[8];
            }
            finished = executing;
            executing = &DummyCommandBlock;
            finished->state = DVD_STATE_END;
            if (finished->callback) {
                (finished->callback)(result, finished);
            }
            stateReady();
        } else if (CurrCommand == DVD_COMMAND_INITSTREAM) {
            if (executing->currTransferSize == 0) {
                if (__DIRegs[8] & 1) {
                    finished = executing;
                    executing = &DummyCommandBlock;
                    finished->state = DVD_STATE_IGNORED;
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
                finished->state = DVD_STATE_END;
                if (finished->callback) {
                    (finished->callback)(0, finished);
                }
                stateReady();
            }
        } else {
            finished = executing;
            executing = &DummyCommandBlock;
            finished->state = DVD_STATE_END;
            if (finished->callback) {
                (finished->callback)(0, finished);
            }
            stateReady();
        }
    } else {
        if (CurrCommand == DVD_COMMAND_INQUIRY) {
            executing->state = DVD_STATE_FATAL_ERROR;
            stateError(0x01234567);
            return;
        }
        if ((CurrCommand == DVD_COMMAND_READ || CurrCommand == DVD_COMMAND_BSREAD || CurrCommand == DVD_COMMAND_READID ||
             CurrCommand == DVD_COMMAND_INQUIRY) &&
            (executing->transferredSize == executing->length)) {
            if (CheckCancel(0)) {
                return;
            }
            finished = executing;
            executing = &DummyCommandBlock;
            finished->state = DVD_STATE_END;
            if (finished->callback) {
                (finished->callback)((s32)finished->transferredSize, finished);
            }
            stateReady();
            return;
        }
        stateGettingErrorInline();
    }
}

static inline BOOL issueCommand(s32 prio, DVDCommandBlock *block) {
    BOOL level;
    BOOL result;

    if (autoInvalidation != 0 &&
        (block->command == DVD_COMMAND_READ || block->command == DVD_COMMAND_BSREAD || block->command == DVD_COMMAND_READID || block->command == 0xe)) {
        DCInvalidateRange(block->addr, block->length);
    }

    level = OSDisableInterrupts();
    block->state = DVD_STATE_WAITING;
    result = __DVDPushWaitingQueue(prio, block);

    if (executing == NULL && PauseFlag == 0) {
        stateReady();
    }

    OSRestoreInterrupts(level);
    return result;
}

u32 DVDReadAbsAsyncPrio(DVDCommandBlock *block, void *addr, u32 length, u32 offset, void *callback, u32 prio) {
    BOOL idle;

    block->command = 1;
    block->addr = addr;
    block->length = length;
    block->offset = offset;
    block->transferredSize = 0;
    block->callback = (DVDCBCallback)callback;

    idle = issueCommand(prio, block);
    return idle;
}

u32 DVDReadAbsAsyncForBS(DVDCommandBlock *block, void *addr, u32 length, u32 offset,
                void *callback) {
    BOOL idle;

    block->command = 4;
    block->addr = addr;
    block->length = length;
    block->offset = offset;
    block->transferredSize = 0;
    block->callback = (DVDCBCallback)callback;

    idle = issueCommand(2, block);
    return idle;
}

u32 DVDReadDiskID(DVDCommandBlock *block, void *addr, void *callback) {
    BOOL idle;

    block->command = 5;
    block->addr = addr;
    block->length = 0x20;
    block->offset = 0;
    block->transferredSize = 0;
    block->callback = (DVDCBCallback)callback;

    idle = issueCommand(2, block);
    return idle;
}

u32 DVDCancelStreamAsync(DVDCommandBlock *block, void *callback) {
    BOOL idle;

    block->command = 7;
    block->callback = (DVDCBCallback)callback;

    idle = issueCommand(1, block);
    return idle;
}

u32 DVDInquiryAsync(DVDCommandBlock *block, void *addr, void *callback) {
    BOOL idle;

    block->command = 0xe;
    block->addr = addr;
    block->length = 0x20;
    block->transferredSize = 0;
    block->callback = (DVDCBCallback)callback;

    idle = issueCommand(2, block);
    return idle;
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
    if (block->state == DVD_STATE_COVER_CLOSED) {
        retVal = 1;
    } else {
        retVal = block->state;
    }
    OSRestoreInterrupts(enabled);
    return retVal;
}

s32 DVDGetDriveStatus(void) {
    BOOL enabled;
    s32 retVal;

    enabled = OSDisableInterrupts();
    if (FatalErrorFlag) {
        retVal = -1;
    } else if (PausingFlag) {
        retVal = 8;
    } else {
        if (executing == NULL) {
            retVal = 0;
        } else if (executing == &DummyCommandBlock) {
            retVal = 0;
        } else {
            retVal = DVDGetCommandBlockStatus(executing);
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
    case DVD_STATE_FATAL_ERROR:
    case DVD_STATE_END:
    case DVD_STATE_CANCELED:
        if (callback)
            (*callback)(0, block);
        break;
    case DVD_STATE_BUSY:
        if (dvd_canceling) {
            OSRestoreInterrupts(enabled);
            return 0;
        }
        dvd_canceling = 1;
        dvd_cancel_callback = callback;
        if (block->command == DVD_COMMAND_BSREAD || block->command == DVD_COMMAND_READ) {
            DVDLowBreak();
        }
        break;
    case DVD_STATE_WAITING:
        __DVDDequeueWaitingQueue(block);
        block->state = DVD_STATE_CANCELED;
        if (block->callback)
            (block->callback)(-3, block);
        if (callback)
            (*callback)(0, block);
        break;
    case DVD_STATE_COVER_CLOSED:
        switch (block->command) {
        case DVD_COMMAND_READID:
        case DVD_COMMAND_BSREAD:
        case DVD_COMMAND_AUDIO_BUFFER_CONFIG:
        case DVD_COMMAND_BS_CHANGE_DISK:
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
    case DVD_STATE_NO_DISK:
    case DVD_STATE_COVER_OPEN:
    case DVD_STATE_WRONG_DISK:
    case DVD_STATE_MOTOR_STOPPED:
    case DVD_STATE_RETRY:
        old = DVDLowClearCallback();
        if (old != cbForStateMotorStopped) {
            OSRestoreInterrupts(enabled);
            return 0;
        }
        if (block->state == DVD_STATE_NO_DISK)
            ResumeFromHere = RESUME_NO_DISK;
        if (block->state == DVD_STATE_COVER_OPEN)
            ResumeFromHere = RESUME_COVER_OPEN;
        if (block->state == DVD_STATE_WRONG_DISK)
            ResumeFromHere = RESUME_WRONG_DISK;
        if (block->state == DVD_STATE_RETRY)
            ResumeFromHere = RESUME_RETRY;
        if (block->state == DVD_STATE_MOTOR_STOPPED)
            ResumeFromHere = RESUME_MOTOR_STOPPED;
        executing = &DummyCommandBlock;
        block->state = DVD_STATE_CANCELED;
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
        if ((u32)(state + 1) <= 1 || state == DVD_STATE_CANCELED) {
            break;
        }
        if (state == DVD_STATE_COVER_CLOSED) {
            command = block->command;
            if ((command - 4) <= 1 || command == DVD_COMMAND_AUDIO_BUFFER_CONFIG || command == DVD_COMMAND_BS_CHANGE_DISK) {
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
        state = DVD_STATE_FATAL_ERROR;
    } else if (PausingFlag) {
        state = DVD_STATE_PAUSING;
    } else {
        if (executing == (DVDCommandBlock *)0) {
            state = DVD_STATE_END;
        } else if (executing == &DummyCommandBlock) {
            state = DVD_STATE_END;
        } else {
            state = executing->state;
        }
    }
    switch (state) {
    case DVD_STATE_BUSY:
    case DVD_STATE_IGNORED:
    case DVD_STATE_CANCELED:
    case DVD_STATE_WAITING:
        retVal = 1;
        break;
    case DVD_STATE_FATAL_ERROR:
    case DVD_STATE_RETRY:
    case DVD_STATE_MOTOR_STOPPED:
    case DVD_STATE_COVER_CLOSED:
    case DVD_STATE_NO_DISK:
    case DVD_STATE_COVER_OPEN:
    case DVD_STATE_WRONG_DISK:
        retVal = 0;
        break;
    case DVD_STATE_END:
    case DVD_STATE_PAUSING:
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

BOOL __DVDTestAlarm(OSAlarm *alarm) {
    if (alarm == &ResetAlarm) {
        return TRUE;
    }
    return __DVDLowTestAlarm(alarm);
}
#endif
