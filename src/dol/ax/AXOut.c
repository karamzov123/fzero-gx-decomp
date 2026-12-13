#include "types.h"
#include "version.h"
#include "dolphin/os/OSTime.h"
#include "dolphin/os/OSThread.h"
#include <dolphin/ax.h>

/* The C follows zeldaret/tp (CC0, state/sdkimports/licenses/tp.txt). The PAL library can triple
   buffer the output (__AXOutputBufferMode). */

typedef struct DSPTaskInfo DSPTaskInfo;
typedef void (*DSPCallback)(DSPTaskInfo *__AXDSPTask);

struct DSPTaskInfo {
    /* Hardware or OS state can change asynchronously. */
    volatile unsigned long state;
    /* Hardware or OS state can change asynchronously. */
    volatile unsigned long priority;
    /* Hardware or OS state can change asynchronously. */
    volatile unsigned long flags;
    unsigned short *iramMemoryAddress;
    unsigned long iramLength;
    unsigned long iramAddress;
    unsigned short *dramMemoryAddress;
    unsigned long dramLength;
    unsigned long dramAddress;
    unsigned short initVector;
    unsigned short resumeVector;
    DSPCallback initCallback;
    DSPCallback resumeCallback;
    DSPCallback doneCallback;
    DSPCallback requestCallback;
    struct DSPTaskInfo *next;
    struct DSPTaskInfo *previous;
    OSTime contextTime;
    OSTime taskTime;
};

typedef void (*AXCallback)(void);

extern u16 axDspSlave[];
extern u16 axDspSlaveLength;

extern OSTime OSGetTime(void);
extern u32 DSPCheckMailToDSP(void);
extern void DSPSendMailToDSP(u32);
extern s32 DSPCheckInit(void);
extern void DSPInit(void);
extern void DSPAddTask(DSPTaskInfo *__AXDSPTask);
extern void DSPAssertTask(DSPTaskInfo *__AXDSPTask);
extern void DSPCancelTask(DSPTaskInfo *__AXDSPTask);
extern void AIInitDMA(u32, u32);
extern void AIStartDMA(void);
extern void AIStopDMA(void);
extern void *AIRegisterDMACallback(void (*callback)(void));
extern BOOL OSDisableInterrupts(void);
extern BOOL OSRestoreInterrupts(BOOL);
extern void OSInitThreadQueue(OSThreadQueue *queue);
extern void OSSleepThread(OSThreadQueue *queue);
extern void OSWakeupThread(OSThreadQueue *queue);
extern void DCFlushRange(void *, u32);
extern void __AXSyncPBs(u32);
extern void __AXPrintStudio(void);
extern u32 __AXGetCommandListAddress(void);
extern void __AXServiceCallbackStack(void);
extern void __AXProcessAux(void);
extern void __AXNextFrame(void *sbuffer, void *buffer);
extern u32 __AXGetNumVoices(void);
extern AXPROFILE *__AXGetCurrentProfile(void);

static s16 __AXOutBuffer[VERSION_SELECT(2, 3, 2)][320];
static s32 __AXOutSBuffer[160];
#if VERSION != VERSION_PAL
static DSPTaskInfo __AXDSPTask;
#endif
static u16 __AXDramImage[8192];
#if VERSION == VERSION_PAL
static DSPTaskInfo __AXDSPTask;
#endif
static AXPROFILE __AXLocalProfile;

/* The AI and DSP interrupt callbacks change these while the main thread reads them. */
static volatile u32 __AXOutFrame; /* fzgx-allow: S2 SDK asynchronous state */
#if VERSION == VERSION_PAL
static volatile u32 __AXAiDmaFrame; /* fzgx-allow: S2 SDK asynchronous state */
#endif
static volatile u32 __AXOutDspReady; /* fzgx-allow: S2 SDK asynchronous state */
static volatile OSTime __AXOsTime; /* fzgx-allow: S2 SDK asynchronous state */
static AXCallback __AXUserFrameCallback;
static volatile s32 __AXDSPInitFlag; /* fzgx-allow: S2 SDK asynchronous state */
static s32 __AXDSPDoneFlag;
static volatile u32 __AXDebugSteppingMode; /* fzgx-allow: S2 SDK asynchronous state */
static OSThreadQueue __AXOutThreadQueue;
#if VERSION == VERSION_PAL
static u32 __AXOutputBufferMode;
#endif

void __AXOutNewFrame(u32 lessDspCycles) {
    u32 cl;
    AXPROFILE* profile;
    u8* src;
    u8* dest;
    u32 i;

    __AXLocalProfile.axFrameStart = OSGetTime();
    __AXSyncPBs(lessDspCycles);
    __AXPrintStudio();
    cl = __AXGetCommandListAddress();

    DSPSendMailToDSP(0xBABE0180);
    while (DSPCheckMailToDSP() != 0) {
    }

    DSPSendMailToDSP(cl);
    while (DSPCheckMailToDSP() != 0) {
    }

    __AXServiceCallbackStack();
    __AXLocalProfile.auxProcessingStart = OSGetTime();
    __AXProcessAux();
    __AXLocalProfile.auxProcessingEnd = OSGetTime();
    __AXLocalProfile.userCallbackStart = OSGetTime();

    if (__AXUserFrameCallback) {
        __AXUserFrameCallback();
    }

    __AXLocalProfile.userCallbackEnd = OSGetTime();
    __AXNextFrame(__AXOutSBuffer, &__AXOutBuffer[__AXOutFrame][0]);
    __AXOutFrame += 1;

#if VERSION == VERSION_PAL
    if (__AXOutputBufferMode == 1) {
        __AXOutFrame %= 3;
    } else
#endif
    {
        __AXOutFrame &= 1;
        AIInitDMA((u32)&__AXOutBuffer[__AXOutFrame][0], sizeof(__AXOutBuffer[0]));
    }

    __AXLocalProfile.axFrameEnd = OSGetTime();
    __AXLocalProfile.axNumVoices = __AXGetNumVoices();
    profile = (void*)__AXGetCurrentProfile();

    if (profile) {
        i = sizeof(AXPROFILE);
        dest = (u8*)profile;
        src = (u8*)&__AXLocalProfile;

        while (i != 0) {
            *dest = *src;
            dest++;
            src++;
            i--;
        }
    }
}

void __AXOutAiCallback(void) {
    if (__AXOutDspReady == 0) {
        __AXOsTime = OSGetTime();
    }

    if (__AXOutDspReady == 1) {
        __AXOutDspReady = 0;
        __AXOutNewFrame(0);
    } else {
        __AXOutDspReady = 2;
        DSPAssertTask(&__AXDSPTask);
    }

#if VERSION == VERSION_PAL
    if (__AXOutputBufferMode == 1) {
        AIInitDMA((u32)__AXOutBuffer[__AXAiDmaFrame], sizeof(__AXOutBuffer[0]));
        __AXAiDmaFrame++;
        __AXAiDmaFrame %= 3;
    }
#endif
}

static void __AXDSPInitCallback(DSPTaskInfo* __AXDSPTask) {
    __AXDSPInitFlag = 1;
}

static void __AXDSPResumeCallback(DSPTaskInfo* __AXDSPTask) {

    if (__AXOutDspReady == 2) {
        __AXOutDspReady = 0;
        __AXOutNewFrame((u32)(OSGetTime() - __AXOsTime) / 4);
        return;
    }
    __AXOutDspReady = 1;
}

static void __AXDSPDoneCallback(DSPTaskInfo* __AXDSPTask) {
    __AXDSPDoneFlag = 1;
    OSWakeupThread(&__AXOutThreadQueue);
}

#define BUFFER_MEMSET(buffer, size)    \
    {                                  \
        u32* p = (u32*)&buffer;        \
        int i;                         \
        for (i = 0; i < size; i++) {   \
            *p = 0;                    \
            p++;                       \
        }                              \
    }

void __AXOutInitDSP(void) {
    __AXDSPTask.iramMemoryAddress = axDspSlave;
    __AXDSPTask.iramLength = axDspSlaveLength;
    __AXDSPTask.iramAddress = 0;
    __AXDSPTask.dramMemoryAddress = __AXDramImage;
    __AXDSPTask.dramLength = 0x2000;
    __AXDSPTask.dramAddress = 0;
    __AXDSPTask.initVector = 0x10;
    __AXDSPTask.resumeVector = 0x30;
    __AXDSPTask.initCallback = __AXDSPInitCallback;
    __AXDSPTask.resumeCallback = __AXDSPResumeCallback;
    __AXDSPTask.doneCallback = __AXDSPDoneCallback;
    __AXDSPTask.requestCallback = NULL;
    __AXDSPTask.priority = 0;
    __AXDSPInitFlag = 0;
    __AXDSPDoneFlag = 0;

    OSInitThreadQueue(&__AXOutThreadQueue);
    if (DSPCheckInit() == 0) {
        DSPInit();
    }

    DSPAddTask(&__AXDSPTask);
    while (__AXDSPInitFlag == 0) {
    }
}

#if VERSION == VERSION_PAL
void __AXOutInit(u32 outputBufferMode)
#else
void __AXOutInit(void)
#endif
{
#if VERSION == VERSION_PAL
    __AXOutputBufferMode = outputBufferMode;
#endif
    __AXOutFrame = 0;
#if VERSION == VERSION_PAL
    __AXAiDmaFrame = 0;
#endif
    __AXDebugSteppingMode = 0;

    BUFFER_MEMSET(__AXOutBuffer, VERSION_SELECT(320, 480, 320));
    DCFlushRange(__AXOutBuffer, sizeof(__AXOutBuffer));

    BUFFER_MEMSET(__AXOutSBuffer, 160);
    DCFlushRange(__AXOutSBuffer, sizeof(__AXOutSBuffer));

    __AXOutInitDSP();
    AIRegisterDMACallback(__AXOutAiCallback);

#if VERSION == VERSION_PAL
    if (__AXOutputBufferMode == 1) {
        __AXNextFrame(__AXOutSBuffer, &__AXOutBuffer[2][0]);
    } else
#endif
    {
        __AXNextFrame(__AXOutSBuffer, &__AXOutBuffer[1][0]);
    }

    __AXOutDspReady = 1;
    __AXUserFrameCallback = NULL;

#if VERSION == VERSION_PAL
    if (__AXOutputBufferMode == 1) {
        AIInitDMA((u32)&__AXOutBuffer[__AXAiDmaFrame][0], sizeof(__AXOutBuffer[0]));
        __AXAiDmaFrame++;
        __AXAiDmaFrame &= 1;
    } else
#endif
    {
        AIInitDMA((u32)&__AXOutBuffer[__AXOutFrame][0], sizeof(__AXOutBuffer[0]));
    }

    AIStartDMA();
}

void __AXOutQuit(void) {
    BOOL old;
    old = OSDisableInterrupts();
    __AXUserFrameCallback = NULL;
    DSPCancelTask(&__AXDSPTask);
    OSSleepThread(&__AXOutThreadQueue);
    AIStopDMA();
    OSRestoreInterrupts(old);
}

#if VERSION == VERSION_PAL
AXCallback AXRegisterCallback(AXCallback callback) {
    BOOL enabled;
    AXCallback oldCB;

    oldCB = __AXUserFrameCallback;
    enabled = OSDisableInterrupts();
    __AXUserFrameCallback = callback;

    OSRestoreInterrupts(enabled);
    return oldCB;
}
#else
void AXRegisterCallback(AXCallback callback) {
    __AXUserFrameCallback = callback;
}
#endif
