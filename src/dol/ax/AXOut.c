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

extern u8 lbl_80126240[7968];

static u32 __AXOutBuffer[2][160];
static u32 __AXOutSBuffer[160];
static DSPTaskInfo task;
static u16 __AXDramImage[8192];
static AXPROFILE __AXLocalProfile;

extern u16 lbl_801A64F0[4];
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
extern u32 fn_80022BF4(u32);
extern u32 fn_80022028(void);
extern u8 *fn_80021200(void);
extern void fn_80020800(void);
extern u32 fn_80020FA4(void);
extern u32 fn_8002123C(u32, u32);
extern u32 fn_800224E4(void);
extern u32 fn_800235D4(void);
extern void fn_80028E88(void *);
extern void OSWakeupThread(OSThreadQueue *queue);
extern void OSInitThreadQueue(OSThreadQueue *queue);
extern s32 fn_80028DD0(void);
extern void DSPInit(void);
extern void DSPAddTask(void *);
extern void DCFlushRange(void *, u32);
extern s32 fn_8001DF00(u32);


void fn_80021930(u32 arg0) {
    u8 *ptr;
    u8 *dst;
    u32 v;
    u32 i;

    __AXLocalProfile.axFrameStart = OSGetTime();
    fn_80022BF4(arg0);
    fn_80022028();
    ptr = fn_80021200();
    DSPSendMailToDSP(0xBABE0180);
    while (DSPCheckMailToDSP())
        ;
    DSPSendMailToDSP((u32)ptr);
    while (DSPCheckMailToDSP())
        ;
    fn_80020800();
    __AXLocalProfile.auxProcessingStart = OSGetTime();
    fn_80020FA4();
    __AXLocalProfile.auxProcessingEnd = OSGetTime();
    __AXLocalProfile.userCallbackStart = OSGetTime();
    if (lbl_801A6B20 != 0) {
        ((fn_80021930_Fn0)lbl_801A6B20)();
    }
    __AXLocalProfile.userCallbackEnd = OSGetTime();
    fn_8002123C((u32)__AXOutSBuffer, (u32)__AXOutBuffer[lbl_801A6B10]);
    v = lbl_801A6B10;
    lbl_801A6B10 = v + 1;
    lbl_801A6B10 &= 1;
    AIInitDMA((u32)__AXOutBuffer[lbl_801A6B10], sizeof(__AXOutBuffer[0]));
    __AXLocalProfile.axFrameEnd = OSGetTime();
    __AXLocalProfile.axNumVoices = fn_800224E4();
    dst = (u8 *)fn_800235D4();
    if (dst != 0) {
        u8 *s = (u8 *)&__AXLocalProfile;
        for (i = 0; i < sizeof(AXPROFILE); i++) {
            *dst++ = *s++;
        }
    }
}

void fn_80021AB8(void) {
    if (lbl_801A6B14 == 0) {
        lbl_801A6B18 = OSGetTime();
    }

    if (lbl_801A6B14 == 1) {
        lbl_801A6B14 = 0;
        fn_80021930(0);
    } else {
        lbl_801A6B14 = 2;
        fn_80028E88(&task);
    }
}

void fn_80021B20(void) {
    lbl_801A6B24 = 1;
}

void fn_80021B2C(DSPTaskInfo *task) {
    if (lbl_801A6B14 == 2) {
        lbl_801A6B14 = 0;
        fn_80021930((u32)(OSGetTime() - lbl_801A6B18) / 4);
        return;
    }
    lbl_801A6B14 = 1;
}

void cbForCancelAllSync(void) {
    lbl_801A6B28 = 1;
    OSWakeupThread(&__AXOutThreadQueue);
}

void fn_80021BB0(void) {
    task.iramMemoryAddress = (unsigned short *)lbl_80126240;
    task.iramLength = lbl_801A64F0[0];
    task.iramAddress = 0;
    task.dramMemoryAddress = __AXDramImage;
    task.dramLength = 0x2000;
    task.dramAddress = 0;
    task.initVector = 0x10;
    task.resumeVector = 0x30;
    task.initCallback = (DSPCallback)fn_80021B20;
    task.resumeCallback = fn_80021B2C;
    task.doneCallback = (DSPCallback)cbForCancelAllSync;
    task.requestCallback = 0;
    task.priority = 0;

    lbl_801A6B24 = 0;
    lbl_801A6B28 = 0;
    OSInitThreadQueue(&__AXOutThreadQueue);
    if (!fn_80028DD0()) {
        DSPInit();
    }
    DSPAddTask(&task);
    while (!lbl_801A6B24) {
    }
}


/* WARNING: compiler-diff device, not original code: this unit builds with -opt nodeadstore (config/GFZE01/units.json) and this pragma turns dead-store elimination back on for fn_80021C7C only. Without the pragma fn_80021C7C frame 32 -> 16 (10 diff lines); without both the flag and the pragma fn_80021930 frame 24 -> 32 (14 diff lines; ++ on the frame counter instead of the v copy is the same) */
#pragma opt_dead_assignments on
void fn_80021C7C(void) {
    u32 i;
    u32 *p;

    lbl_801A6B10 = 0;
    lbl_801A6B2C = 0;
    p = (u32 *)__AXOutBuffer;
    for (i = 0; i < 320; i++) {
        *p = 0;
        p++;
    }
    DCFlushRange(__AXOutBuffer, sizeof(__AXOutBuffer));
    p = __AXOutSBuffer;
    for (i = 0; i < 160; i++) {
        *p = 0;
        p++;
    }
    DCFlushRange(__AXOutSBuffer, sizeof(__AXOutSBuffer));
    fn_80021BB0();
    fn_8001DF00((u32)fn_80021AB8);
    fn_8002123C((u32)__AXOutSBuffer, (u32)__AXOutBuffer[1]);
    lbl_801A6B14 = 1;
    lbl_801A6B20 = 0;
    AIInitDMA((u32)__AXOutBuffer[lbl_801A6B10], sizeof(__AXOutBuffer[0]));
    AIStartDMA();
}
#pragma opt_dead_assignments reset

extern u32 AIStopDMA(void);
extern u32 OSDisableInterrupts(void);
extern u32 OSRestoreInterrupts(u32);
extern void OSSleepThread(OSThreadQueue *queue);
extern u32 fn_80028E48(u32);

void fn_80021FBC(void) {
    u32 v0;
    u32 t0;
    t0 = OSDisableInterrupts();
    lbl_801A6B20 = 0;
    v0 = t0;
    fn_80028E48((u32)&task);
    OSSleepThread(&__AXOutThreadQueue);
    AIStopDMA();
    OSRestoreInterrupts(v0);
}

void fn_80022014(u32 arg0) {
    lbl_801A6B20 = arg0;
}
