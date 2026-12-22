#include <types.h>
#include <dolphin/os.h>
#include <dolphin/os/OSContext.h>
#include <dolphin/os/OSInterrupt.h>
#include <dolphin/os/OSTime.h>
#include <dolphin/types.h>
#include "dolphin/hw_regs.h"

typedef void (*AISCallback)(u32 count);
typedef void (*AIDCallback)();


void OSRegisterVersion(const char *id);
__OSInterruptHandler __OSSetInterruptHandler(__OSInterrupt interrupt, __OSInterruptHandler handler);
void __AI_SRC_INIT(void);
void __AICallbackStackSwitch(register AIDCallback cb);

#ifdef VERSION_GFZP01
const char *__AIVersion = "<< Dolphin SDK - AI\trelease build: Apr 17 2003 12:33:54 (0x2301) >>";
#else
const char *__AIVersion = "<< Dolphin SDK - AI\trelease build: Sep  5 2002 05:34:25 (0x2301) >>";
#endif
OSTime lbl_801A69D8;
OSTime lbl_801A69D0;
OSTime lbl_801A69C8;
OSTime lbl_801A69C0;
OSTime lbl_801A69B8;
volatile s32 lbl_801A69B4; /* fzgx-allow: S2 SDK asynchronous state */
volatile s32 lbl_801A69B0; /* fzgx-allow: S2 SDK asynchronous state */
u8 *lbl_801A69AC;
u8 *lbl_801A69A8;
AIDCallback lbl_801A69A4;
AISCallback lbl_801A69A0;

u32 AIGetDSPSampleRate(void);
u32 AIGetStreamPlayState(void);
u32 AIGetStreamSampleRate(void);
void AISetStreamVolLeft(u8 volume);
void AISetStreamVolRight(u8 volume);
u8 AIGetStreamVolLeft(void);
u8 AIGetStreamVolRight(void);
void __AI_set_stream_sample_rate(u32 rate);
void __AISHandler(s16 interrupt, OSContext *context);
void __AIDHandler(s16 interrupt, OSContext *context);

void AIInitDMA(uintptr_t addr, u32 length) {
    s32 oldInts;
    oldInts = OSDisableInterrupts();
    __DSPRegs[24] = (u16)((__DSPRegs[24] & ~0x3FF) | (addr >> 16));
    __DSPRegs[25] = (u16)((__DSPRegs[25] & ~0xFFE0) | (0xffff & addr));
    __DSPRegs[27] = (u16)((__DSPRegs[27] & ~0x7FFF) | (u16)((length >> 5) & 0xFFFF));
    OSRestoreInterrupts(oldInts);
}

void AIStartDMA(void) {
    __DSPRegs[27] |= 0x8000;
}

void AIStopDMA(void) { __DSPRegs[27] &= ~0x8000; }

void AISetStreamPlayState(u32 state) {
    s32 oldInts;
    u8 volRight;
    u8 volLeft;
    if (state == AIGetStreamPlayState()) {
        return;
    }
    if ((AIGetStreamSampleRate() == 0U) && (state == 1)) {
        volRight = AIGetStreamVolRight();
        volLeft = AIGetStreamVolLeft();
        AISetStreamVolRight(0);
        AISetStreamVolLeft(0);
        oldInts = OSDisableInterrupts();
        __AI_SRC_INIT();
        __AIRegs[0] = (__AIRegs[0] & ~0x20) | 0x20;
        __AIRegs[0] = (__AIRegs[0] & ~1) | 1;
        OSRestoreInterrupts(oldInts);
        AISetStreamVolLeft(volRight);
        AISetStreamVolRight(volLeft);
    } else {
        __AIRegs[0] = (__AIRegs[0] & ~1) | state;
    }
}

u32 AIGetStreamPlayState(void) {
    return __AIRegs[0] & 1;
}

static inline u32 AIGetStreamPlayState_inline(void) { return __AIRegs[0] & 1; }

void AISetDSPSampleRate(u32 rate) {
    u32 state;
    s32 oldInts;
    u8 left;
    u8 right;
    u32 sampleRate;
    if (rate == AIGetDSPSampleRate()) {
        return;
    }
    __AIRegs[0] &= ~0x40;
    if (rate == 0) {
        left = AIGetStreamVolLeft();
        right = AIGetStreamVolRight();
        state = AIGetStreamPlayState_inline();
        sampleRate = AIGetStreamSampleRate();
        AISetStreamVolLeft(0);
        AISetStreamVolRight(0);
        oldInts = OSDisableInterrupts();
        __AI_SRC_INIT();
        __AIRegs[0] = (__AIRegs[0] & ~0x20) | 0x20;
        __AIRegs[0] = (__AIRegs[0] & ~2) | (sampleRate * 2);
        __AIRegs[0] = (__AIRegs[0] & ~1) | state;
        __AIRegs[0] |= 0x40;
        OSRestoreInterrupts(oldInts);
        AISetStreamVolLeft(left);
        AISetStreamVolRight(right);
    }
}

u32 AIGetDSPSampleRate(void) {
    return ((__AIRegs[0] >> 6) & 1) ^ 1;
}

void __AI_set_stream_sample_rate(u32 rate) {
    s32 oldInts;
    s32 state;
    u8 left;
    u8 right;
    s32 temp_r26;
    if (rate == AIGetStreamSampleRate()) {
        return;
    }
    state = AIGetStreamPlayState_inline();
    left = AIGetStreamVolLeft();
    right = AIGetStreamVolRight();
    AISetStreamVolRight(0);
    AISetStreamVolLeft(0);
    temp_r26 = __AIRegs[0] & 0x40;
    __AIRegs[0] &= ~0x40;
    oldInts = OSDisableInterrupts();
    __AI_SRC_INIT();
    __AIRegs[0] |= temp_r26;
    __AIRegs[0] = (__AIRegs[0] & ~0x20) | 0x20;
    __AIRegs[0] = (__AIRegs[0] & ~2) | (rate * 2);
    OSRestoreInterrupts(oldInts);
    AISetStreamPlayState(state);
    AISetStreamVolLeft(left);
    AISetStreamVolRight(right);
}

/* --- dol/AIGetStreamSampleRate.c --- */
u32 AIGetStreamSampleRate(void) {
    return (__AIRegs[0] >> 1) & 1;
}

/* --- dol/AISetStreamVolLeft.c --- */
void AISetStreamVolLeft(u8 volume) { __AIRegs[1] = (__AIRegs[1] & ~0xFF) | (volume & 0xFF); }

/* --- dol/AIGetStreamVolLeft.c --- */
u8 AIGetStreamVolLeft(void) {
    return __AIRegs[1];
}

/* --- dol/AISetStreamVolRight.c --- */
void AISetStreamVolRight(u8 volume) {
    __AIRegs[1] = (__AIRegs[1] & ~0xFF00) | ((volume & 0xFF) << 8);
}

u8 AIGetStreamVolRight(void) {
    return (__AIRegs[1] >> 8) & 0xFF;
}

static inline void AIResetStreamSampleCount(void) { __AIRegs[0] = (__AIRegs[0] & ~0x20) | 0x20; }
static inline void AISetStreamTrigger(u32 trigger) { __AIRegs[3] = trigger; }
static inline void AISetStreamVolLeft_inline(u8 volume) { __AIRegs[1] = (__AIRegs[1] & ~0xFF) | (volume & 0xFF); }
static inline void AISetStreamVolRight_inline(u8 volume) { __AIRegs[1] = (__AIRegs[1] & ~0xFF00) | ((volume & 0xFF) << 8); }

void AIInit(u8 *stack) {
    if (lbl_801A69B0 == 1) {
        return;
    }
    OSRegisterVersion(__AIVersion);
    lbl_801A69B8 = (((31524) * (((u32)__OSBusClock / 4) / 125000)) / 8000);
    lbl_801A69C0 = (((42024) * (((u32)__OSBusClock / 4) / 125000)) / 8000);
    lbl_801A69C8 = (((42000) * (((u32)__OSBusClock / 4) / 125000)) / 8000);
    lbl_801A69D0 = (((63000) * (((u32)__OSBusClock / 4) / 125000)) / 8000);
    lbl_801A69D8 = (((3000) * (((u32)__OSBusClock / 4) / 125000)) / 8000);
    AISetStreamVolRight_inline(0);
    AISetStreamVolLeft_inline(0);
    AISetStreamTrigger(0);
    AIResetStreamSampleCount();
    __AI_set_stream_sample_rate(1);
    AISetDSPSampleRate(0);
    lbl_801A69A0 = 0;
    lbl_801A69A4 = 0;
    lbl_801A69A8 = stack;
    __OSSetInterruptHandler(5, __AIDHandler);
    __OSUnmaskInterrupts(0x04000000);
    __OSSetInterruptHandler(8, __AISHandler);
    __OSUnmaskInterrupts(0x800000);
    lbl_801A69B0 = 1;
}
void __AISHandler(s16 interrupt, OSContext *context) {
    OSContext tmpContext;
    __AIRegs[0] |= 8;
    OSClearContext(&tmpContext);
    OSSetCurrentContext(&tmpContext);
    if (lbl_801A69A0 != ((void *)0)) {
        lbl_801A69A0(__AIRegs[2]);
    }
    OSClearContext(&tmpContext);
    OSSetCurrentContext(context);
}
void __AIDHandler(s16 interrupt, OSContext *context) {
    OSContext tempContext;
    u32 temp = __DSPRegs[5];
    __DSPRegs[5] = (temp & ~0xA0) | 8;
    OSClearContext(&tempContext);
    OSSetCurrentContext(&tempContext);
    if (lbl_801A69A4 && !lbl_801A69B4) {
        lbl_801A69B4 = 1;
        if (lbl_801A69A8) {
            __AICallbackStackSwitch(lbl_801A69A4);
        } else {
            lbl_801A69A4();
        }
        lbl_801A69B4 = 0;
    }
    OSClearContext(&tempContext);
    OSSetCurrentContext(context);
}

/* Dolphin SDK ai/ai.c: __AICallbackStackSwitch is a CodeWarrior asm function in the
 * original. It saves the stack pointer, switches r1 to the DMA callback stack, calls the
 * callback through LR and restores the old stack (fralloc builds the frame). */
#ifdef __MWERKS__
asm void __AICallbackStackSwitch(register AIDCallback cb) {
    fralloc
    lis r5, lbl_801A69AC@ha
    addi r5, r5, lbl_801A69AC@l
    stw r1, 0(r5)
    lis r5, lbl_801A69A8@ha
    addi r5, r5, lbl_801A69A8@l
    lwz r1, 0(r5)
    subi r1, r1, 8
    mtlr cb
    blrl
    lis r5, lbl_801A69AC@ha
    addi r5, r5, lbl_801A69AC@l
    lwz r1, 0(r5)
    frfree
    blr
}

void __AI_SRC_INIT(void) {
    OSTime rising_32khz = 0;
    OSTime rising_48khz = 0;
    OSTime diff = 0;
    OSTime t1 = 0;
    OSTime temp = 0;
    u32 temp0 = 0;
    u32 temp1 = 0;
    u32 done = 0;
    u32 volume = 0;
    u32 Init_Cnt = 0;
    u32 walking = 0;
    walking = 0;
    Init_Cnt = 0;
    temp = 0;
    while (!done) {
        __AIRegs[0] = (__AIRegs[0] & ~0x20) | 0x20;
        __AIRegs[0] &= ~2;
        __AIRegs[0] = (__AIRegs[0] & ~1) | 1;
        temp0 = __AIRegs[2];
        while (temp0 == __AIRegs[2])
            ;
        rising_32khz = OSGetTime();
        __AIRegs[0] = (__AIRegs[0] & ~2) | 2;
        __AIRegs[0] = (__AIRegs[0] & ~1) | 1;
        temp1 = __AIRegs[2];
        while (temp1 == __AIRegs[2])
            ;
        rising_48khz = OSGetTime();
        diff = rising_48khz - rising_32khz;
        __AIRegs[0] &= ~2;
        __AIRegs[0] &= ~1;
        if (diff < (lbl_801A69B8 - lbl_801A69D8)) {
            temp = lbl_801A69C8;
            done = 1;
            ++Init_Cnt;
        } else if (diff >= (lbl_801A69B8 + lbl_801A69D8) && diff < (lbl_801A69C0 - lbl_801A69D8)) {
            temp = lbl_801A69D0;
            done = 1;
            ++Init_Cnt;
        } else {
            done = 0;
            walking = 1;
            ++Init_Cnt;
        }
    }
    while ((rising_48khz + temp) > OSGetTime())
        ;
}
#else
void __AICallbackStackSwitch(AIDCallback cb) {
    if (cb) {
        cb();
    }
}
#endif
