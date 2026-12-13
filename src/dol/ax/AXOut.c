#include "types.h"
#include "dolphin/os/OSTime.h"
#include "dolphin/os/OSThread.h"

typedef struct DSPTaskInfo DSPTaskInfo;
typedef void (*DSPCallback)(DSPTaskInfo *task);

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

typedef u32 (*fn_80021930_Fn0)(void);

typedef struct AXPROFILE {
    OSTime axFrameStart;
    OSTime auxProcessingStart;
    OSTime auxProcessingEnd;
    OSTime userCallbackStart;
    OSTime userCallbackEnd;
    OSTime axFrameEnd;
    u32 axNumVoices;
} AXPROFILE;

extern u16 axDspSlave[3984];

static u32 __AXOutBuffer[2][160];
static u32 __AXOutSBuffer[160];
static DSPTaskInfo task;
static u16 __AXDramImage[8192];
static AXPROFILE __AXLocalProfile;

extern u16 axDspSlaveLength;
/* AI/DSP interrupt callbacks read and update this AXOut state variable asynchronously. */
/* AI/DSP interrupt callbacks read and update this AXOut state variable asynchronously. */
/* AI/DSP interrupt callbacks read and update this AXOut state variable asynchronously. */
/* The DSP callback updates this flag asynchronously while the wait spins. */
/* AI/DSP interrupt callbacks update this AXOut state variable asynchronously. */
OSThreadQueue __AXOutThreadQueue;
volatile u32 lbl_801A6B2C; /* fzgx-allow: S2 SDK asynchronous state */
u32 lbl_801A6B28;
volatile s32 lbl_801A6B24; /* fzgx-allow: S2 SDK asynchronous state */
u32 lbl_801A6B20;
volatile OSTime lbl_801A6B18; /* fzgx-allow: S2 SDK asynchronous state */
volatile u32 lbl_801A6B14; /* fzgx-allow: S2 SDK asynchronous state */
volatile u32 lbl_801A6B10; /* fzgx-allow: S2 SDK asynchronous state */

extern OSTime OSGetTime(void);
extern u32 DSPCheckMailToDSP(void);
extern void DSPSendMailToDSP(u32);
extern void AIInitDMA(u32, u32);
extern void AIStartDMA(void);
extern u32 __AXSyncPBs(u32);
extern u32 __AXPrintStudio(void);
extern u8 *__AXGetCommandListAddress(void);
extern void __AXServiceCallbackStack(void);
extern u32 __AXProcessAux(void);
extern u32 __AXNextFrame(u32, u32);
extern u32 __AXGetNumVoices(void);
extern u32 __AXGetCurrentProfile(void);
extern void DSPAssertTask(void *);
extern void OSWakeupThread(OSThreadQueue *queue);
extern void OSInitThreadQueue(OSThreadQueue *queue);
extern s32 DSPCheckInit(void);
extern void DSPInit(void);
extern void DSPAddTask(void *);
extern void DCFlushRange(void *, u32);
extern s32 AIRegisterDMACallback(u32);


void __AXOutNewFrame(u32 arg0) {
    u8 *ptr;
    u8 *dst;
    u8 *src;
    u32 i;

    __AXLocalProfile.axFrameStart = OSGetTime();
    __AXSyncPBs(arg0);
    __AXPrintStudio();
    ptr = __AXGetCommandListAddress();
    DSPSendMailToDSP(0xBABE0180);
    while (DSPCheckMailToDSP())
        ;
    DSPSendMailToDSP((u32)ptr);
    while (DSPCheckMailToDSP())
        ;
    __AXServiceCallbackStack();
    __AXLocalProfile.auxProcessingStart = OSGetTime();
    __AXProcessAux();
    __AXLocalProfile.auxProcessingEnd = OSGetTime();
    __AXLocalProfile.userCallbackStart = OSGetTime();
    if (lbl_801A6B20 != 0) {
        ((fn_80021930_Fn0)lbl_801A6B20)();
    }
    __AXLocalProfile.userCallbackEnd = OSGetTime();
    __AXNextFrame((u32)__AXOutSBuffer, (u32)__AXOutBuffer[lbl_801A6B10]);
    lbl_801A6B10 = lbl_801A6B10 + 1;
    lbl_801A6B10 &= 1;
    AIInitDMA((u32)__AXOutBuffer[lbl_801A6B10], sizeof(__AXOutBuffer[0]));
    __AXLocalProfile.axFrameEnd = OSGetTime();
    __AXLocalProfile.axNumVoices = __AXGetNumVoices();
    dst = (u8 *)__AXGetCurrentProfile();
    if (dst != 0) {
        i = sizeof(AXPROFILE);
        src = (u8 *)&__AXLocalProfile;
        while (i != 0) {
            *dst = *src;
            dst++;
            src++;
            i--;
        }
    }
}

void __AXOutAiCallback(void) {
    if (lbl_801A6B14 == 0) {
        lbl_801A6B18 = OSGetTime();
    }

    if (lbl_801A6B14 == 1) {
        lbl_801A6B14 = 0;
        __AXOutNewFrame(0);
    } else {
        lbl_801A6B14 = 2;
        DSPAssertTask(&task);
    }
}

void __AXDSPInitCallback(void) {
    lbl_801A6B24 = 1;
}

void __AXDSPResumeCallback(DSPTaskInfo *task) {
    if (lbl_801A6B14 == 2) {
        lbl_801A6B14 = 0;
        __AXOutNewFrame((u32)(OSGetTime() - lbl_801A6B18) / 4);
        return;
    }
    lbl_801A6B14 = 1;
}

void cbForCancelAllSync(void) {
    lbl_801A6B28 = 1;
    OSWakeupThread(&__AXOutThreadQueue);
}

void __AXOutInitDSP(void) {
    task.iramMemoryAddress = axDspSlave;
    task.iramLength = axDspSlaveLength;
    task.iramAddress = 0;
    task.dramMemoryAddress = __AXDramImage;
    task.dramLength = 0x2000;
    task.dramAddress = 0;
    task.initVector = 0x10;
    task.resumeVector = 0x30;
    task.initCallback = (DSPCallback)__AXDSPInitCallback;
    task.resumeCallback = __AXDSPResumeCallback;
    task.doneCallback = (DSPCallback)cbForCancelAllSync;
    task.requestCallback = 0;
    task.priority = 0;

    lbl_801A6B24 = 0;
    lbl_801A6B28 = 0;
    OSInitThreadQueue(&__AXOutThreadQueue);
    if (!DSPCheckInit()) {
        DSPInit();
    }
    DSPAddTask(&task);
    while (!lbl_801A6B24) {
    }
}


void __AXOutInit(void) {
    lbl_801A6B10 = 0;
    lbl_801A6B2C = 0;
    {
        u32 *p = (u32 *)__AXOutBuffer;
        int i;
        for (i = 0; i < 320; i++) {
            *p = 0;
            p++;
        }
    }
    DCFlushRange(__AXOutBuffer, sizeof(__AXOutBuffer));
    {
        u32 *p = __AXOutSBuffer;
        int i;
        for (i = 0; i < 160; i++) {
            *p = 0;
            p++;
        }
    }
    DCFlushRange(__AXOutSBuffer, sizeof(__AXOutSBuffer));
    __AXOutInitDSP();
    AIRegisterDMACallback((u32)__AXOutAiCallback);
    __AXNextFrame((u32)__AXOutSBuffer, (u32)__AXOutBuffer[1]);
    lbl_801A6B14 = 1;
    lbl_801A6B20 = 0;
    AIInitDMA((u32)__AXOutBuffer[lbl_801A6B10], sizeof(__AXOutBuffer[0]));
    AIStartDMA();
}

extern u32 AIStopDMA(void);
extern u32 OSDisableInterrupts(void);
extern u32 OSRestoreInterrupts(u32);
extern void OSSleepThread(OSThreadQueue *queue);
extern u32 DSPCancelTask(u32);

void __AXOutQuit(void) {
    u32 v0;
    u32 t0;
    t0 = OSDisableInterrupts();
    lbl_801A6B20 = 0;
    v0 = t0;
    DSPCancelTask((u32)&task);
    OSSleepThread(&__AXOutThreadQueue);
    AIStopDMA();
    OSRestoreInterrupts(v0);
}

void AXRegisterCallback(u32 arg0) {
    lbl_801A6B20 = arg0;
}
