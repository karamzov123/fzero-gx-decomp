#include "dol/sound_mode.h"
#include "types.h"
#include "dolphin/os/OSCache.h"
#include "dolphin/ax.h"

static u32 __AXBufferAuxA[3][480] __attribute__((aligned(32)));
static u32 __AXBufferAuxB[3][480] __attribute__((aligned(32)));
u32 __AXAuxCpuReadWritePosition;
u32 __AXAuxDspReadPositionDPL2;
u32 __AXAuxDspWritePositionDPL2;
u32 __AXAuxDspReadPosition;
u32 __AXAuxDspWritePosition;
uintptr_t __AXAuxBDspRead;
u8 *__AXAuxBDspWrite;
u8 *__AXAuxADspRead;
u8 *__AXAuxADspWrite;
void *__AXContextAuxB;
void *__AXContextAuxA;
void (*__AXCallbackAuxB)(void *, void *);
void (*__AXCallbackAuxA)(void *, void *);


struct AXAuxBufferBlockA {
    u32 sample0;
    u32 sample1;
    u32 sample2;
    u32 sample3;
    u32 sample4;
    u32 sample5;
    u32 sample6;
    u32 sample7;
    u32 sample8;
    u32 sample9;
    u32 sample10;
    u32 sample11;
    u32 sample12;
    u32 sample13;
    u32 sample14;
    u32 sample15;
};

struct AXAuxBufferBlockB {
    u32 sample0;
    u32 sample1;
    u32 sample2;
    u32 sample3;
    u32 sample4;
    u32 sample5;
    u32 sample6;
    u32 sample7;
    u32 sample8;
    u32 sample9;
    u32 sample10;
    u32 sample11;
    u32 sample12;
    u32 sample13;
    u32 sample14;
    u32 sample15;
};

void __AXAuxInit(void) {
    struct AXAuxBufferBlockA *entry_a;
    struct AXAuxBufferBlockB *entry_b;
    u32 i;

    __AXCallbackAuxA = 0;
    __AXCallbackAuxB = 0;
    __AXContextAuxA = 0;
    __AXContextAuxB = 0;
    __AXAuxDspWritePosition = 0;
    __AXAuxDspReadPosition = 1;
    __AXAuxDspWritePositionDPL2 = 0;
    __AXAuxDspReadPositionDPL2 = 1;
    __AXAuxCpuReadWritePosition = 2;
    entry_a = (struct AXAuxBufferBlockA *)__AXBufferAuxA;
    entry_b = (struct AXAuxBufferBlockB *)__AXBufferAuxB;
    for (i = 0; i < 30; i++) {
        entry_a->sample0 = 0;
        entry_b->sample0 = 0;
        entry_a->sample1 = 0;
        entry_b->sample1 = 0;
        entry_a->sample2 = 0;
        entry_b->sample2 = 0;
        entry_a->sample3 = 0;
        entry_b->sample3 = 0;
        entry_a->sample4 = 0;
        entry_b->sample4 = 0;
        entry_a->sample5 = 0;
        entry_b->sample5 = 0;
        entry_a->sample6 = 0;
        entry_b->sample6 = 0;
        entry_a->sample7 = 0;
        entry_b->sample7 = 0;
        entry_a->sample8 = 0;
        entry_b->sample8 = 0;
        entry_a->sample9 = 0;
        entry_b->sample9 = 0;
        entry_a->sample10 = 0;
        entry_b->sample10 = 0;
        entry_a->sample11 = 0;
        entry_b->sample11 = 0;
        entry_a->sample12 = 0;
        entry_b->sample12 = 0;
        entry_a->sample13 = 0;
        entry_b->sample13 = 0;
        entry_a->sample14 = 0;
        entry_b->sample14 = 0;
        entry_a->sample15 = 0;
        entry_b->sample15 = 0;
        entry_a++;
        entry_b++;
    }
}

void __AXAuxQuit(void) {
    __AXCallbackAuxA = 0;
    __AXCallbackAuxB = 0;
}

void __AXGetAuxAInput(uintptr_t *address) {
    if (__AXCallbackAuxA != 0) {
        *address = (uintptr_t)((u8 *)__AXBufferAuxA + (__AXAuxDspWritePosition * 1920));
        return;
    }
    *address = 0;
}

void __AXGetAuxAInputDpl2(uintptr_t *address) {
    *address = (uintptr_t)((u8 *)__AXBufferAuxB + __AXAuxDspWritePosition * 0x780 + 0x500);
}


void __AXGetAuxAOutput(uintptr_t *address) {
    *address = (uintptr_t)((u8 *)__AXBufferAuxA + (__AXAuxDspReadPosition * 1920));
}


void __AXGetAuxAOutputDpl2R(uintptr_t *address) {
    *address = (uintptr_t)(((u8 *)__AXBufferAuxA + (__AXAuxDspReadPosition * 1920)) + 640);
}


void __AXGetAuxAOutputDpl2Ls(uintptr_t *address) {
    *address = (uintptr_t)(((u8 *)__AXBufferAuxA + (__AXAuxDspReadPosition * 1920)) + 1280);
}


void __AXGetAuxAOutputDpl2Rs(uintptr_t *address) {
    *address = (uintptr_t)(((u8 *)__AXBufferAuxB + (__AXAuxDspReadPosition * 1920)) + 1280);
}

void __AXGetAuxBInput(uintptr_t *address) {
    if (__AXCallbackAuxB != 0) {
        *address = (uintptr_t)((u8 *)__AXBufferAuxB + (__AXAuxDspWritePosition * 1920));
        return;
    }
    *address = 0;
}

void __AXGetAuxBOutput(uintptr_t *address) {
    *address = (uintptr_t)((u8 *)__AXBufferAuxB + (__AXAuxDspReadPosition * 1920));
}


void __AXGetAuxBForDPL2(uintptr_t *address) {
    *address = (uintptr_t)((u8 *)__AXBufferAuxB + (__AXAuxDspWritePositionDPL2 * 1920));
}


void __AXGetAuxBOutputDPL2(uintptr_t *address) {
    *address = (uintptr_t)((u8 *)__AXBufferAuxB + (__AXAuxDspReadPositionDPL2 * 1920));
}

typedef struct AX_AUX_DATA { s32 *l; s32 *r; s32 *s; } AX_AUX_DATA;
typedef struct AX_AUX_DATA_DPL2 { s32 *l; s32 *r; s32 *ls; s32 *rs; } AX_AUX_DATA_DPL2;

void __AXProcessAux(void) {
    __AXAuxADspWrite = (u8 *)&__AXBufferAuxA[__AXAuxDspWritePosition][0];
    __AXAuxADspRead = (u8 *)&__AXBufferAuxA[__AXAuxDspReadPosition][0];
    __AXAuxBDspWrite = (u8 *)&__AXBufferAuxB[__AXAuxDspWritePosition][0];
    __AXAuxBDspRead = (uintptr_t)&__AXBufferAuxB[__AXAuxDspReadPosition][0];

    if (__AXCallbackAuxA) {
        if (__AXClMode == AX_MODE_DPL2) {
            AX_AUX_DATA_DPL2 auxData;
            auxData.l = (s32 *)&__AXBufferAuxA[__AXAuxCpuReadWritePosition][0];
            auxData.r = (s32 *)&__AXBufferAuxA[__AXAuxCpuReadWritePosition][160];
            auxData.ls = (s32 *)&__AXBufferAuxA[__AXAuxCpuReadWritePosition][320];
            auxData.rs = (s32 *)&__AXBufferAuxB[__AXAuxCpuReadWritePosition][320];
            DCInvalidateRange(auxData.l, sizeof(__AXBufferAuxA[0]));
            DCInvalidateRange(auxData.rs, sizeof(__AXBufferAuxB[0]) / 3);
            __AXCallbackAuxA(&auxData, __AXContextAuxA);
            DCFlushRangeNoSync(auxData.l, sizeof(__AXBufferAuxA[0]));
            DCFlushRangeNoSync(auxData.rs, sizeof(__AXBufferAuxB[0]) / 3);
        } else {
            AX_AUX_DATA auxData;
            auxData.l = (s32 *)&__AXBufferAuxA[__AXAuxCpuReadWritePosition][0];
            auxData.r = (s32 *)&__AXBufferAuxA[__AXAuxCpuReadWritePosition][160];
            auxData.s = (s32 *)&__AXBufferAuxA[__AXAuxCpuReadWritePosition][320];
            DCInvalidateRange(auxData.l, sizeof(__AXBufferAuxA[0]));
            __AXCallbackAuxA(&auxData, __AXContextAuxA);
            DCFlushRangeNoSync(auxData.l, sizeof(__AXBufferAuxA[0]));
        }
    }

    if (__AXCallbackAuxB && __AXClMode != AX_MODE_DPL2) {
        AX_AUX_DATA auxData;
        auxData.l = (s32 *)&__AXBufferAuxB[__AXAuxCpuReadWritePosition][0];
        auxData.r = (s32 *)&__AXBufferAuxB[__AXAuxCpuReadWritePosition][160];
        auxData.s = (s32 *)&__AXBufferAuxB[__AXAuxCpuReadWritePosition][320];
        DCInvalidateRange(auxData.l, sizeof(__AXBufferAuxB[0]));
        __AXCallbackAuxB(&auxData, __AXContextAuxB);
        DCFlushRangeNoSync(auxData.l, sizeof(__AXBufferAuxB[0]));
    }

    __AXAuxDspWritePosition += 1;
    __AXAuxDspWritePosition %= 3;
    __AXAuxDspReadPosition += 1;
    __AXAuxDspReadPosition %= 3;
    __AXAuxDspWritePositionDPL2 += 1;
    __AXAuxDspWritePositionDPL2 &= 1;
    __AXAuxDspReadPositionDPL2 += 1;
    __AXAuxDspReadPositionDPL2 &= 1;
    __AXAuxCpuReadWritePosition += 1;
    __AXAuxCpuReadWritePosition %= 3;
}

void AXRegisterAuxACallback(void (*callback)(void *data, void *context), void *context) {
    __AXCallbackAuxA = callback;
    __AXContextAuxA = context;
}

void AXRegisterAuxBCallback(void (*callback)(void *data, void *context), void *context) {
    __AXCallbackAuxB = callback;
    __AXContextAuxB = context;
}
