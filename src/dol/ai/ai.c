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
OSTime ai_src_wait_buffer;
OSTime ai_src_max_wait;
OSTime ai_src_min_wait;
OSTime ai_src_bound_48KHz;
OSTime ai_src_bound_32KHz;
volatile s32 __AID_Active; /* fzgx-allow: S2 SDK asynchronous state */
volatile s32 __AI_init_flag; /* fzgx-allow: S2 SDK asynchronous state */
u8 *__OldStack;
u8 *__CallbackStack;
AIDCallback __AID_Callback;
AISCallback __AIS_Callback;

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
    s32 dspFreqBit;
    if (rate == AIGetStreamSampleRate()) {
        return;
    }
    state = AIGetStreamPlayState_inline();
    left = AIGetStreamVolLeft();
    right = AIGetStreamVolRight();
    AISetStreamVolRight(0);
    AISetStreamVolLeft(0);
    dspFreqBit = __AIRegs[0] & 0x40;
    __AIRegs[0] &= ~0x40;
    oldInts = OSDisableInterrupts();
    __AI_SRC_INIT();
    __AIRegs[0] |= dspFreqBit;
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
    if (__AI_init_flag == 1) {
        return;
    }
    OSRegisterVersion(__AIVersion);
    ai_src_bound_32KHz = (((31524) * (((u32)__OSBusClock / 4) / 125000)) / 8000);
    ai_src_bound_48KHz = (((42024) * (((u32)__OSBusClock / 4) / 125000)) / 8000);
    ai_src_min_wait = (((42000) * (((u32)__OSBusClock / 4) / 125000)) / 8000);
    ai_src_max_wait = (((63000) * (((u32)__OSBusClock / 4) / 125000)) / 8000);
    ai_src_wait_buffer = (((3000) * (((u32)__OSBusClock / 4) / 125000)) / 8000);
    AISetStreamVolRight_inline(0);
    AISetStreamVolLeft_inline(0);
    AISetStreamTrigger(0);
    AIResetStreamSampleCount();
    __AI_set_stream_sample_rate(1);
    AISetDSPSampleRate(0);
    __AIS_Callback = 0;
    __AID_Callback = 0;
    __CallbackStack = stack;
    __OSSetInterruptHandler(5, __AIDHandler);
    __OSUnmaskInterrupts(0x04000000);
    __OSSetInterruptHandler(8, __AISHandler);
    __OSUnmaskInterrupts(0x800000);
    __AI_init_flag = 1;
}
void __AISHandler(s16 interrupt, OSContext *context) {
    OSContext tmpContext;
    __AIRegs[0] |= 8;
    OSClearContext(&tmpContext);
    OSSetCurrentContext(&tmpContext);
    if (__AIS_Callback != ((void *)0)) {
        __AIS_Callback(__AIRegs[2]);
    }
    OSClearContext(&tmpContext);
    OSSetCurrentContext(context);
}
void __AIDHandler(s16 interrupt, OSContext *context) {
    OSContext tempContext;
    u32 dsp_control = __DSPRegs[5];
    __DSPRegs[5] = (dsp_control & ~0xA0) | 8;
    OSClearContext(&tempContext);
    OSSetCurrentContext(&tempContext);
    if (__AID_Callback && !__AID_Active) {
        __AID_Active = 1;
        if (__CallbackStack) {
            __AICallbackStackSwitch(__AID_Callback);
        } else {
            __AID_Callback();
        }
        __AID_Active = 0;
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
    lis r5, __OldStack@ha
    addi r5, r5, __OldStack@l
    stw r1, 0(r5)
    lis r5, __CallbackStack@ha
    addi r5, r5, __CallbackStack@l
    lwz r1, 0(r5)
    subi r1, r1, 8
    mtlr cb
    blrl
    lis r5, __OldStack@ha
    addi r5, r5, __OldStack@l
    lwz r1, 0(r5)
    frfree
    blr
}
#else
void __AICallbackStackSwitch(AIDCallback cb) {
    if (cb) {
        cb();
    }
}
#endif

void __AI_SRC_INIT(void) {
    OSTime rising_32khz = 0;
    OSTime rising_48khz = 0;
    OSTime diff = 0;
    OSTime t1 = 0; /* only the debug build of the SDK uses it, for its profile */
    OSTime wait_ticks = 0;
    u32 start_count_32khz = 0;
    u32 start_count_48khz = 0;
    u32 done = 0;
    u32 volume = 0;
    u32 Init_Cnt = 0;
    u32 walking = 0;
    walking = 0;
    Init_Cnt = 0;
    wait_ticks = 0;
    while (!done) {
        __AIRegs[0] = (__AIRegs[0] & ~0x20) | 0x20;
        __AIRegs[0] &= ~2;
        __AIRegs[0] = (__AIRegs[0] & ~1) | 1;
        start_count_32khz = __AIRegs[2];
        while (start_count_32khz == __AIRegs[2])
            ;
        rising_32khz = OSGetTime();
        __AIRegs[0] = (__AIRegs[0] & ~2) | 2;
        __AIRegs[0] = (__AIRegs[0] & ~1) | 1;
        start_count_48khz = __AIRegs[2];
        while (start_count_48khz == __AIRegs[2])
            ;
        rising_48khz = OSGetTime();
        diff = rising_48khz - rising_32khz;
        __AIRegs[0] &= ~2;
        __AIRegs[0] &= ~1;
        if (diff < (ai_src_bound_32KHz - ai_src_wait_buffer)) {
            wait_ticks = ai_src_min_wait;
            done = 1;
            ++Init_Cnt;
        } else if (diff >= (ai_src_bound_32KHz + ai_src_wait_buffer) && diff < (ai_src_bound_48KHz - ai_src_wait_buffer)) {
            wait_ticks = ai_src_max_wait;
            done = 1;
            ++Init_Cnt;
        } else {
            done = 0;
            walking = 1;
            ++Init_Cnt;
        }
    }
    while ((rising_48khz + wait_ticks) > OSGetTime())
        ;
}
