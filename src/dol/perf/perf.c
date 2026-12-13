/* dol/perf is built with the default flags: no per-unit extra_cflags. */
#include "types.h"
#include "dolphin/hw_regs.h"

typedef struct PerfColor {
    u8 r, g, b, a;
} PerfColor;

typedef struct PerfEvent {
    u32 unk00;
    s32 unk04;
    s32 unk08;
    PerfColor unk0C;
} PerfEvent;

typedef struct PerfEntry {
    u8 unk00;
    u8 pad01[3];
    u32 unk04;
    u32 unk08;
    u32 unk0C;
    u32 unk10;
    u32 unk14;
    u32 unk18;
    u32 unk1C;
    u32 unk20;
    u32 unk24;
    u32 unk28;
    u32 unk2C;
    u32 unk30;
    u32 unk34;
    u32 unk38;
    u32 unk3C;
    u32 cpReq[2];
    u32 tcReq[2];
    u32 cpuRdReq[2];
    u32 cpuWrReq[2];
    u32 dspReq[2];
    u32 ioReq[2];
    u32 viReq[2];
    u32 peReq[2];
    u32 rfReq[2];
    u32 fiReq[2];
    u32 xfWaitIn[2];
    u32 xfWaitOut[2];
    u32 rasBusy[2];
    u32 rasClocks[2];
} PerfEntry;

typedef struct PerfFrame {
    PerfEntry *entries;
    u32 unk04;
    u32 unk08;
    u32 unk0C;
} PerfFrame;

typedef struct PerfMemReg {
    u8 pad_0[0x32];
    u16 unk_32;
    u16 unk_34;
    u16 unk_36;
    u16 unk_38;
    u16 unk_3A;
    u16 unk_3C;
    u16 unk_3E;
    u16 unk_40;
    u16 unk_42;
    u16 unk_44;
    u16 unk_46;
    u16 unk_48;
    u16 unk_4A;
    u16 unk_4C;
    u16 unk_4E;
    u16 unk_50;
    u16 unk_52;
    u16 unk_54;
    u16 unk_56;
    u16 unk_58;
} PerfMemReg;

typedef u32 (*PerfAllocFn)(u32);

extern PerfMemReg *__memReg;
#ifdef VERSION_GFZP01
const char *__PERFVersion = "<< Dolphin SDK - PERF\trelease build: Apr 17 2003 12:34:30 (0x2301) >>";
#else
const char *__PERFVersion = "<< Dolphin SDK - PERF\trelease build: Sep  5 2002 05:35:44 (0x2301) >>";
#endif
/* Shared with token/timer interrupt handlers; written then re-read. */
static volatile s32 CurrAutoSample = -1;
/* Pending token is sampled separately for its index and generation. */
static volatile u32 CurrToken = 0xFFFF;
/* Frame counter shared with the timer handler. */
/* Shared with token/timer handlers; counter rereads are observable. */
u32 lbl_801A6C58[2];
u32 lbl_801A6C54;
u32 lbl_801A6C50;
PerfFrame *lbl_801A6C4C;
PerfEvent *lbl_801A6C48;
u32 lbl_801A6C44;
volatile u32 lbl_801A6C40; /* fzgx-allow: S2 SDK asynchronous state */
void (*lbl_801A6C3C)(u32);
u32 lbl_801A6C38;
PerfAllocFn lbl_801A6C34;
volatile u8 lbl_801A6C30; /* fzgx-allow: S2 SDK asynchronous state */
u8 lbl_80178BF0[40];

extern void GXReadXfRasMetric(u32 *, u32 *, u32 *, u32 *);
extern void GXClearGPMetric(void);
extern void PPCMtpmc1(u32 value);
extern void PPCMtpmc2(u32 value);
extern void PPCMtpmc3(u32 value);
extern void PPCMtpmc4(u32 value);
extern void PPCMtmmcr0(u32 value);
extern void PPCMtmmcr1(u32 value);
extern u32 PPCMfpmc1(void);
extern u32 PPCMfpmc3(void);
extern u32 PPCMfpmc4(void);
extern void OSRegisterVersion(const char *);
extern void GXSetDrawSyncCallback(void (*func)(u32));
extern s32 GXSetDrawSync(u32);
extern void GXInitXfRasMetric(void);
extern u32 OSDisableInterrupts(void);
extern void OSRestoreInterrupts(u32 level);
extern void OSReport(const char *, ...);
extern void *memcpy(void *, const void *, u32);
extern u64 OSGetTime(void);
extern void OSSetPeriodicAlarm(void *, u64, u32, u32, void (*)(void));
extern void OSCancelAlarm(void *);
extern void __PERFDrawInit(u32 arg0);

void PERFGetAllMemMetrics(PerfEntry *s, u32 i);
void PERFTokenCallback(u32 arg0);
void PERFStartAutoSample(void);
void PERFEndAutoSample(void);

void PERFResetAllMemMetrics(void) {
    __memReg->unk_32 = 0;
    __memReg->unk_34 = 0;
    __memReg->unk_36 = 0;
    __memReg->unk_38 = 0;
    __memReg->unk_3C = 0;
    __memReg->unk_3A = 0;
    __memReg->unk_40 = 0;
    __memReg->unk_3E = 0;
    __memReg->unk_44 = 0;
    __memReg->unk_42 = 0;
    __memReg->unk_48 = 0;
    __memReg->unk_46 = 0;
    __memReg->unk_4C = 0;
    __memReg->unk_4A = 0;
    __memReg->unk_50 = 0;
    __memReg->unk_4E = 0;
    __memReg->unk_54 = 0;
    __memReg->unk_52 = 0;
    __memReg->unk_58 = 0;
    __memReg->unk_56 = 0;
}

void PERFGetAllMemMetrics(PerfEntry *s, u32 i) {
    u32 ctrl;
    u32 ctrh;

    GXReadXfRasMetric(&s->xfWaitIn[i], &s->xfWaitOut[i], &s->rasBusy[i], &s->rasClocks[i]);

    ctrl = ((u16 *)__memReg)[26];
    ctrh = ((u16 *)__memReg)[25];
    s->cpReq[i] = ((ctrh << 16) | ctrl);

    ctrl = ((u16 *)__memReg)[28];
    ctrh = ((u16 *)__memReg)[27];
    s->tcReq[i] = ((ctrh << 16) | ctrl);

    ctrl = ((u16 *)__memReg)[30];
    ctrh = ((u16 *)__memReg)[29];
    s->cpuRdReq[i] = ((ctrh << 16) | ctrl);

    ctrl = ((u16 *)__memReg)[32];
    ctrh = ((u16 *)__memReg)[31];
    s->cpuWrReq[i] = ((ctrh << 16) | ctrl);

    ctrl = ((u16 *)__memReg)[34];
    ctrh = ((u16 *)__memReg)[33];
    s->dspReq[i] = ((ctrh << 16) | ctrl);

    ctrl = ((u16 *)__memReg)[36];
    ctrh = ((u16 *)__memReg)[35];
    s->ioReq[i] = ((ctrh << 16) | ctrl);

    ctrl = ((u16 *)__memReg)[38];
    ctrh = ((u16 *)__memReg)[37];
    s->viReq[i] = ((ctrh << 16) | ctrl);

    ctrl = ((u16 *)__memReg)[40];
    ctrh = ((u16 *)__memReg)[39];
    s->peReq[i] = ((ctrh << 16) | ctrl);

    ctrl = ((u16 *)__memReg)[42];
    ctrh = ((u16 *)__memReg)[41];
    s->rfReq[i] = ((ctrh << 16) | ctrl);

    ctrl = ((u16 *)__memReg)[44];
    ctrh = ((u16 *)__memReg)[43];
    s->fiReq[i] = ((ctrh << 16) | ctrl);
}

void PERFSetDrawSyncCallback(void (*arg0)(u32)) {
    lbl_801A6C3C = arg0;
}

void PERFTokenCallback(u32 arg0) {
    s32 idx;
    s32 cur;

    if (((arg0 & 0xFFFF) < 0xe000) ||
        (((s32)((arg0 & 0xFFFF) >> 8) & 0xf) != lbl_801A6C30) || (s32)lbl_801A6C40 == 0) {
        if (lbl_801A6C3C != 0) {
            lbl_801A6C3C(arg0);
        }
        return;
    }
    if ((arg0 & 0xFFFF) >= 0xf000) {
        if (CurrToken == 0xffff) {
            PERFEndAutoSample();
            PERFStartAutoSample();
            return;
        }
        idx = (u8)(arg0 & 0xFFFF);
        if ((u8)CurrToken != idx) {
            idx = (u8)CurrToken;
        }
        lbl_801A6C4C[lbl_801A6C44].entries[idx].unk10 = PPCMfpmc4();
        lbl_801A6C4C[lbl_801A6C44].entries[idx].unk24 = PPCMfpmc3();
        lbl_801A6C4C[lbl_801A6C44].entries[idx].unk34 = PPCMfpmc1();
        PERFGetAllMemMetrics(&lbl_801A6C4C[lbl_801A6C44].entries[idx], 1);
        if (CurrAutoSample >= 0) {
            PERFEndAutoSample();
        }
        CurrToken = 0xffff;
        PERFStartAutoSample();
    } else {
        if (CurrToken < 0xffff) {
            cur = (u8)CurrToken;
            lbl_801A6C4C[lbl_801A6C44].entries[cur].unk10 = PPCMfpmc4();
            lbl_801A6C4C[lbl_801A6C44].entries[cur].unk24 = PPCMfpmc3();
            lbl_801A6C4C[lbl_801A6C44].entries[cur].unk34 = PPCMfpmc1();
            PERFGetAllMemMetrics(&lbl_801A6C4C[lbl_801A6C44].entries[cur], 1);
        } else {
            PERFEndAutoSample();
        }
        cur = (u8)(arg0 & 0xFFFF);
        lbl_801A6C4C[lbl_801A6C44].entries[cur].unk20 = PPCMfpmc3();
        lbl_801A6C4C[lbl_801A6C44].entries[cur].unk30 = PPCMfpmc1();
        lbl_801A6C4C[lbl_801A6C44].entries[cur].unk0C =
            lbl_801A6C4C[lbl_801A6C44].entries[cur].unk1C = PPCMfpmc4();
        PERFGetAllMemMetrics(&lbl_801A6C4C[lbl_801A6C44].entries[cur], 0);
        CurrToken = (u16)arg0;
    }
}

u32 PERFInit(u32 arg0, u32 arg1, u32 arg2, PerfAllocFn arg3, u32 arg4, u32 arg5) {
    u32 size;
    u32 i;

    OSRegisterVersion(__PERFVersion);
    lbl_801A6C34 = arg3;
    lbl_801A6C38 = arg4;
    lbl_801A6C58[0] = arg1;
    lbl_801A6C54 = arg2;
    lbl_801A6C50 = arg0;
    size = arg1 * 16 + arg1 * (arg0 * 0xb0);
    size += arg2 * 16;
    lbl_801A6C4C = (PerfFrame *)arg3(arg1 * 16);
    for (i = 0; i < lbl_801A6C58[0]; i++) {
        lbl_801A6C4C[i].entries = (PerfEntry *)lbl_801A6C34(arg0 * 0xb0);
        lbl_801A6C4C[i].unk04 = 0;
    }
    lbl_801A6C48 = (PerfEvent *)lbl_801A6C34(arg2 * 16);
    for (i = 0; i < arg2; i++) {
        lbl_801A6C48[i].unk00 = 0;
        lbl_801A6C48[i].unk08 = -1;
    }
    __PERFDrawInit(arg5);
    GXSetDrawSyncCallback(PERFTokenCallback);
    GXInitXfRasMetric();
    return size;
}

void PERFSetEvent(u8 arg0, u32 arg1, s32 arg2) {
    PerfColor c = {255, 25, 0, 200};

    lbl_801A6C48[arg0].unk00 = arg1;
    lbl_801A6C48[arg0].unk04 = arg2;
    lbl_801A6C48[arg0].unk08 = -1;
    lbl_801A6C48[arg0].unk0C = c;
}

void PERFStartFrame(void) {
    u32 level;

    level = OSDisableInterrupts();
    lbl_801A6C40 = 0;
    CurrToken = 0xffff;
    GXSetDrawSyncCallback(PERFTokenCallback);
    lbl_801A6C4C[lbl_801A6C44].unk04 = 0;
    PERFResetAllMemMetrics();
    GXClearGPMetric();
    PPCMtpmc1(0);
    PPCMtpmc2(0);
    PPCMtpmc3(0);
    PPCMtpmc4(0);
    PPCMtmmcr0(0x8b);
    PPCMtmmcr1(0x78400000);
    PERFStartAutoSample();
    OSRestoreInterrupts(level);
}

void PERFEndFrame(void) {
    u32 interrupts;
    u32 offset;
    u32 count;

    interrupts = OSDisableInterrupts();
    PERFEndAutoSample();
    GXSetDrawSyncCallback(lbl_801A6C3C);
    lbl_801A6C4C[lbl_801A6C44].unk08 = PPCMfpmc4();
    lbl_801A6C4C[lbl_801A6C44].unk04 = lbl_801A6C40;
    lbl_801A6C4C[lbl_801A6C44].unk0C = PPCMfpmc3();
    lbl_801A6C40 = offset = 0;
    count = 0;
    lbl_801A6C44 = (lbl_801A6C44 + 1) % lbl_801A6C58[0];
    while (count < lbl_801A6C54) {
        *(u32 *)((u8 *)lbl_801A6C48 + offset + 8) = -1;
        offset += 16;
        count++;
    }
    lbl_801A6C30++;
    if (lbl_801A6C30 >= 16) {
        lbl_801A6C30 = 0;
    }
    OSRestoreInterrupts(interrupts);
}

static inline s32 PERFGetNewSample(void) {
    if (lbl_801A6C40 >= lbl_801A6C50 - 1) {
        lbl_801A6C40 = lbl_801A6C50 - 1;
        return lbl_801A6C40;
    }
    return lbl_801A6C40++;
}

void PERFEventStart(u8 arg0) {
    BOOL enabled;
    s32 sample;

    enabled = OSDisableInterrupts();
    sample = lbl_801A6C48[arg0].unk08;
    if (sample < 0) {
        sample = PERFGetNewSample();
        lbl_801A6C48[arg0].unk08 = sample;
        lbl_801A6C4C[lbl_801A6C44].entries[sample].unk00 = arg0;
        lbl_801A6C4C[lbl_801A6C44].entries[sample].unk14 = 0;
        switch (lbl_801A6C48[arg0].unk04) {
        case 2:
            lbl_801A6C4C[lbl_801A6C44].entries[sample].unk20 = 0;
            lbl_801A6C4C[lbl_801A6C44].entries[sample].unk30 = 0;
            lbl_801A6C4C[lbl_801A6C44].entries[sample].unk0C = 0;
            lbl_801A6C4C[lbl_801A6C44].entries[sample].unk10 = 0;
            GXSetDrawSync((u16)sample + 0x10000 + ((lbl_801A6C30 << 8) & 0xFF00) - 0x2000);
            break;
        case 1:
            lbl_801A6C4C[lbl_801A6C44].entries[sample].unk0C = 0;
            lbl_801A6C4C[lbl_801A6C44].entries[sample].unk10 = 0;
            lbl_801A6C4C[lbl_801A6C44].entries[sample].unk20 = PPCMfpmc3();
            lbl_801A6C4C[lbl_801A6C44].entries[sample].unk30 = PPCMfpmc1();
            GXSetDrawSync((u16)sample + 0x10000 + ((lbl_801A6C30 << 8) & 0xFF00) - 0x2000);
        case 0:
            lbl_801A6C4C[lbl_801A6C44].entries[sample].unk28 = PPCMfpmc3();
            lbl_801A6C4C[lbl_801A6C44].entries[sample].unk38 = PPCMfpmc1();
            lbl_801A6C4C[lbl_801A6C44].entries[sample].unk18 = lbl_801A6C4C[lbl_801A6C44].entries[sample].unk04 = PPCMfpmc4();
            lbl_801A6C4C[lbl_801A6C44].entries[sample].unk08 = 0;
            break;
        default:
            OSReport("PERF : Unknown event type for ID %d - possibly out of memory\n", arg0);
        }
    } else {
        OSReport("PERF : event is still open for CPU!\n");
    }
    OSRestoreInterrupts(enabled);
}

void PERFEventEnd(u8 arg0) {
    BOOL enabled;
    s32 sample;

    enabled = OSDisableInterrupts();
    sample = lbl_801A6C48[arg0].unk08;
    if (sample < 0) {
        OSReport("PERF : ending an event that never started!\n");
        OSRestoreInterrupts(enabled);
        return;
    }
    switch (lbl_801A6C48[arg0].unk04) {
    case 2:
        GXSetDrawSync((u16)sample + 0x10000 + ((lbl_801A6C30 << 8) & 0xFF00) - 0x1000);
        break;
    case 1:
        GXSetDrawSync((u16)sample + 0x10000 + ((lbl_801A6C30 << 8) & 0xFF00) - 0x1000);
    case 0:
        lbl_801A6C4C[lbl_801A6C44].entries[sample].unk08 = PPCMfpmc4();
        lbl_801A6C4C[lbl_801A6C44].entries[sample].unk2C = PPCMfpmc3();
        lbl_801A6C4C[lbl_801A6C44].entries[sample].unk3C = PPCMfpmc1();
        break;
    }
    lbl_801A6C48[arg0].unk08 = -1;
    OSRestoreInterrupts(enabled);
}

void PERFStartAutoSample(void) {
    u32 max = lbl_801A6C50 - 1;
    u32 idx;

    if (lbl_801A6C40 >= max) {
        lbl_801A6C40 = max;
        idx = lbl_801A6C40;
    } else {
        idx = lbl_801A6C40;
        lbl_801A6C40 = idx + 1;
    }
    CurrAutoSample = idx;

    lbl_801A6C4C[lbl_801A6C44].entries[CurrAutoSample].unk00 = 0xff;
    lbl_801A6C4C[lbl_801A6C44].entries[CurrAutoSample].unk14 = 0;
    PERFGetAllMemMetrics(&lbl_801A6C4C[lbl_801A6C44].entries[CurrAutoSample], 0);
    lbl_801A6C4C[lbl_801A6C44].entries[CurrAutoSample].unk0C = PPCMfpmc4();
    lbl_801A6C4C[lbl_801A6C44].entries[CurrAutoSample].unk10 = 0;
    lbl_801A6C4C[lbl_801A6C44].entries[CurrAutoSample].unk20 = PPCMfpmc3();
    lbl_801A6C4C[lbl_801A6C44].entries[CurrAutoSample].unk30 = PPCMfpmc1();
}

void PERFEndAutoSample(void) {
    if (CurrAutoSample >= 0) {
        lbl_801A6C4C[lbl_801A6C44].entries[CurrAutoSample].unk10 = PPCMfpmc4();
        PERFGetAllMemMetrics(&lbl_801A6C4C[lbl_801A6C44].entries[CurrAutoSample], 1);
        lbl_801A6C4C[lbl_801A6C44].entries[CurrAutoSample].unk24 = PPCMfpmc3();
        lbl_801A6C4C[lbl_801A6C44].entries[CurrAutoSample].unk34 = PPCMfpmc1();
    }
    CurrAutoSample = -1;
}

void PERFTimerCallback(void) {
    u32 v0;
    u32 v16;
    struct { u32 source; } v18;
    if ((s32)lbl_801A6C40 != 0) {
        if (CurrToken < 65535) {
            v18.source = (u8)CurrToken;
            v0 = CurrToken;
            if ((s32)((v0 >> 8) & 0xF) != lbl_801A6C30) {
                if (CurrAutoSample >= 0) {
                    lbl_801A6C4C[lbl_801A6C44].entries[CurrAutoSample].unk10 = PPCMfpmc4();
                    PERFGetAllMemMetrics(&lbl_801A6C4C[lbl_801A6C44].entries[CurrAutoSample], 1);
                    lbl_801A6C4C[lbl_801A6C44].entries[CurrAutoSample].unk24 = PPCMfpmc3();
                    lbl_801A6C4C[lbl_801A6C44].entries[CurrAutoSample].unk34 = PPCMfpmc1();
                }
                CurrAutoSample = -1;
                v0 = lbl_801A6C50 - 1;
                if (lbl_801A6C40 >= v0) {
                    lbl_801A6C40 = v0;
                    v0 = lbl_801A6C40;
                } else {
                    v0 = lbl_801A6C40;
                    lbl_801A6C40 = v0 + 1;
                }
                CurrAutoSample = v0;
                lbl_801A6C4C[lbl_801A6C44].entries[CurrAutoSample].unk00 = 255;
                lbl_801A6C4C[lbl_801A6C44].entries[CurrAutoSample].unk14 = 0;
                PERFGetAllMemMetrics(&lbl_801A6C4C[lbl_801A6C44].entries[CurrAutoSample], 0);
                lbl_801A6C4C[lbl_801A6C44].entries[CurrAutoSample].unk0C = PPCMfpmc4();
                lbl_801A6C4C[lbl_801A6C44].entries[CurrAutoSample].unk10 = 0;
                lbl_801A6C4C[lbl_801A6C44].entries[CurrAutoSample].unk20 = PPCMfpmc3();
                lbl_801A6C4C[lbl_801A6C44].entries[CurrAutoSample].unk30 = PPCMfpmc1();
            } else {
                v0 = lbl_801A6C50 - 1;
                if (lbl_801A6C40 >= v0) {
                    lbl_801A6C40 = v0;
                    v16 = lbl_801A6C40;
                } else {
                    v16 = lbl_801A6C40;
                    lbl_801A6C40 = v16 + 1;
                }
                memcpy(&lbl_801A6C4C[lbl_801A6C44].entries[v16],
                       &lbl_801A6C4C[lbl_801A6C44].entries[v18.source], 176);
                lbl_801A6C4C[lbl_801A6C44].entries[v16].unk10 = PPCMfpmc4();
                lbl_801A6C4C[lbl_801A6C44].entries[v16].unk24 = PPCMfpmc3();
                lbl_801A6C4C[lbl_801A6C44].entries[v16].unk34 = PPCMfpmc1();
                PERFGetAllMemMetrics(&lbl_801A6C4C[lbl_801A6C44].entries[v16], 1);
                lbl_801A6C4C[lbl_801A6C44].entries[v16].unk00 = 255;
                lbl_801A6C4C[lbl_801A6C44].entries[v18.source].unk0C = PPCMfpmc4();
                lbl_801A6C4C[lbl_801A6C44].entries[v18.source].unk20 = PPCMfpmc3();
                lbl_801A6C4C[lbl_801A6C44].entries[v18.source].unk30 = PPCMfpmc1();
                PERFGetAllMemMetrics(&lbl_801A6C4C[lbl_801A6C44].entries[v18.source], 0);
                lbl_801A6C4C[lbl_801A6C44].entries[v18.source].unk14 = 1;
                CurrAutoSample = -1;
            }
        } else {
            if (CurrAutoSample < 0) {
                OSReport("PERF : AUTOSAMPLE < 0!!!! SHOULD NEVER HAPPEN!\n");
            } else {
                if (CurrAutoSample >= 0) {
                    lbl_801A6C4C[lbl_801A6C44].entries[CurrAutoSample].unk10 = PPCMfpmc4();
                    PERFGetAllMemMetrics(&lbl_801A6C4C[lbl_801A6C44].entries[CurrAutoSample], 1);
                    lbl_801A6C4C[lbl_801A6C44].entries[CurrAutoSample].unk24 = PPCMfpmc3();
                    lbl_801A6C4C[lbl_801A6C44].entries[CurrAutoSample].unk34 = PPCMfpmc1();
                }
                CurrAutoSample = -1;
                v0 = lbl_801A6C50 - 1;
                if (lbl_801A6C40 >= v0) {
                    lbl_801A6C40 = v0;
                    v0 = lbl_801A6C40;
                } else {
                    v0 = lbl_801A6C40;
                    lbl_801A6C40 = v0 + 1;
                }
                CurrAutoSample = v0;
                lbl_801A6C4C[lbl_801A6C44].entries[CurrAutoSample].unk00 = 255;
                lbl_801A6C4C[lbl_801A6C44].entries[CurrAutoSample].unk14 = 0;
                PERFGetAllMemMetrics(&lbl_801A6C4C[lbl_801A6C44].entries[CurrAutoSample], 0);
                lbl_801A6C4C[lbl_801A6C44].entries[CurrAutoSample].unk0C = PPCMfpmc4();
                lbl_801A6C4C[lbl_801A6C44].entries[CurrAutoSample].unk10 = 0;
                lbl_801A6C4C[lbl_801A6C44].entries[CurrAutoSample].unk20 = PPCMfpmc3();
                lbl_801A6C4C[lbl_801A6C44].entries[CurrAutoSample].unk30 = PPCMfpmc1();
            }
        }
    }
}

void PERFStartAutoSampling(f32 arg0) {
    u32 v0;
    u32 period;

    v0 = OS_BUS_CLOCK;
    period = (arg0 * ((v0 >> 2) / 1000));
    OSSetPeriodicAlarm(lbl_80178BF0, OSGetTime(), 0, period, PERFTimerCallback);
}

void PERFStopAutoSampling(void) {
    u32 level;

    level = OSDisableInterrupts();
    if (CurrAutoSample >= 0) {
        lbl_801A6C4C[lbl_801A6C44].entries[CurrAutoSample].unk10 = PPCMfpmc4();
        PERFGetAllMemMetrics(&lbl_801A6C4C[lbl_801A6C44].entries[CurrAutoSample], 1);
    }
    OSCancelAlarm(lbl_80178BF0);
    OSRestoreInterrupts(level);
}
