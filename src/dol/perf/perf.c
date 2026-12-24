/* dol/perf is built with the default flags: no per-unit extra_cflags. */
#include "dolphin/gx/GXStruct.h"
#include "types.h"
#include "dolphin/os/OSTime.h"
#include "dolphin/os/OSInterrupt.h"
#include "msl/string.h"
#include "dolphin/os/OSError.h"
#include "dolphin/hw_regs.h"


#include "dolphin/perf_event.h"

typedef struct PerfEntry {
    u8 id;
    u8 pad01[3];
    u32 start;
    u32 end;
    u32 gpStart;
    u32 gpEnd;
    u32 split;
    u32 firstStart;
    u32 firstGpStart;
    u32 gpStartCacheMissCycles;
    u32 gpEndCacheMissCycles;
    u32 startCacheMissCycles;
    u32 endCacheMissCycles;
    u32 gpStartInstructions;
    u32 gpEndInstructions;
    u32 startInstructions;
    u32 endInstructions;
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
    u32 count;
    u32 ticks;
    u32 cacheMissCycles;
} PerfFrame;

typedef struct PerfMemReg {
    u8 pad_0[0x32];
    u16 cpReqHi;
    u16 cpReqLo;
    u16 tcReqHi;
    u16 tcReqLo;
    u16 cpuRdReqHi;
    u16 cpuRdReqLo;
    u16 cpuWrReqHi;
    u16 cpuWrReqLo;
    u16 dspReqHi;
    u16 dspReqLo;
    u16 ioReqHi;
    u16 ioReqLo;
    u16 viReqHi;
    u16 viReqLo;
    u16 peReqHi;
    u16 peReqLo;
    u16 rfReqHi;
    u16 rfReqLo;
    u16 fiReqHi;
    u16 fiReqLo;
} PerfMemReg;

typedef void *(*PerfAllocFn)(u32);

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
/* Number of frames in the ring. */
u32 perf_num_frames[2];
u32 perf_num_events;
u32 perf_max_samples;
PerfFrame *perf_frames;
PerfEvent *perf_events;
u32 perf_current_frame;
volatile u32 perf_sample_count; /* fzgx-allow: S2 SDK asynchronous state */
void (*perf_draw_sync_callback)(u32);
u32 perf_unread_init_argument;
PerfAllocFn perf_alloc_func;
volatile u8 perf_frame_sync_id; /* fzgx-allow: S2 SDK asynchronous state */
u8 perf_sampling_alarm[40];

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
extern void GXSetDrawSync(u16 token);
extern void GXInitXfRasMetric(void);
extern void OSSetPeriodicAlarm(void *, u64, u64, void (*)(void));
extern void OSCancelAlarm(void *);
extern void __PERFDrawInit(void (*callback)(void));

void PERFGetAllMemMetrics(PerfEntry *s, u32 i);
void PERFTokenCallback(u32 token);
void PERFStartAutoSample(void);
void PERFEndAutoSample(void);

void PERFResetAllMemMetrics(void) {
    __memReg->cpReqHi = 0;
    __memReg->cpReqLo = 0;
    __memReg->tcReqHi = 0;
    __memReg->tcReqLo = 0;
    __memReg->cpuRdReqLo = 0;
    __memReg->cpuRdReqHi = 0;
    __memReg->cpuWrReqLo = 0;
    __memReg->cpuWrReqHi = 0;
    __memReg->dspReqLo = 0;
    __memReg->dspReqHi = 0;
    __memReg->ioReqLo = 0;
    __memReg->ioReqHi = 0;
    __memReg->viReqLo = 0;
    __memReg->viReqHi = 0;
    __memReg->peReqLo = 0;
    __memReg->peReqHi = 0;
    __memReg->rfReqLo = 0;
    __memReg->rfReqHi = 0;
    __memReg->fiReqLo = 0;
    __memReg->fiReqHi = 0;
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

void PERFSetDrawSyncCallback(void (*callback)(u32)) {
    perf_draw_sync_callback = callback;
}

void PERFTokenCallback(u32 token) {
    s32 idx;
    s32 cur;

    if (((token & 0xFFFF) < 0xe000) ||
        (((s32)((token & 0xFFFF) >> 8) & 0xf) != perf_frame_sync_id) || (s32)perf_sample_count == 0) {
        if (perf_draw_sync_callback != 0) {
            perf_draw_sync_callback(token);
        }
        return;
    }
    if ((token & 0xFFFF) >= 0xf000) {
        if (CurrToken == 0xffff) {
            PERFEndAutoSample();
            PERFStartAutoSample();
            return;
        }
        idx = (u8)(token & 0xFFFF);
        if ((u8)CurrToken != idx) {
            idx = (u8)CurrToken;
        }
        perf_frames[perf_current_frame].entries[idx].gpEnd = PPCMfpmc4();
        perf_frames[perf_current_frame].entries[idx].gpEndCacheMissCycles = PPCMfpmc3();
        perf_frames[perf_current_frame].entries[idx].gpEndInstructions = PPCMfpmc1();
        PERFGetAllMemMetrics(&perf_frames[perf_current_frame].entries[idx], 1);
        if (CurrAutoSample >= 0) {
            PERFEndAutoSample();
        }
        CurrToken = 0xffff;
        PERFStartAutoSample();
    } else {
        if (CurrToken < 0xffff) {
            cur = (u8)CurrToken;
            perf_frames[perf_current_frame].entries[cur].gpEnd = PPCMfpmc4();
            perf_frames[perf_current_frame].entries[cur].gpEndCacheMissCycles = PPCMfpmc3();
            perf_frames[perf_current_frame].entries[cur].gpEndInstructions = PPCMfpmc1();
            PERFGetAllMemMetrics(&perf_frames[perf_current_frame].entries[cur], 1);
        } else {
            PERFEndAutoSample();
        }
        cur = (u8)(token & 0xFFFF);
        perf_frames[perf_current_frame].entries[cur].gpStartCacheMissCycles = PPCMfpmc3();
        perf_frames[perf_current_frame].entries[cur].gpStartInstructions = PPCMfpmc1();
        perf_frames[perf_current_frame].entries[cur].gpStart =
            perf_frames[perf_current_frame].entries[cur].firstGpStart = PPCMfpmc4();
        PERFGetAllMemMetrics(&perf_frames[perf_current_frame].entries[cur], 0);
        CurrToken = (u16)token;
    }
}

u32 PERFInit(u32 max_samples, u32 num_frames, u32 num_events, PerfAllocFn alloc, u32 unread_fifth_arg, void (*draw_callback)(void)) {
    u32 size;
    u32 i;

    OSRegisterVersion(__PERFVersion);
    perf_alloc_func = alloc;
    perf_unread_init_argument = unread_fifth_arg;
    perf_num_frames[0] = num_frames;
    perf_num_events = num_events;
    perf_max_samples = max_samples;
    size = num_frames * 16 + num_frames * (max_samples * 0xb0);
    size += num_events * 16;
    perf_frames = (PerfFrame *)alloc(num_frames * sizeof(PerfFrame));
    for (i = 0; i < perf_num_frames[0]; i++) {
        perf_frames[i].entries = (PerfEntry *)perf_alloc_func(max_samples * 0xb0);
        perf_frames[i].count = 0;
    }
    perf_events = (PerfEvent *)perf_alloc_func(num_events * 16);
    for (i = 0; i < num_events; i++) {
        perf_events[i].unread_event_word = 0;
        perf_events[i].sample = -1;
    }
    __PERFDrawInit(draw_callback);
    GXSetDrawSyncCallback(PERFTokenCallback);
    GXInitXfRasMetric();
    return size;
}

void PERFSetEvent(u8 id, u32 unread_event_word, s32 type) {
    GXColor c = {255, 25, 0, 200};

    perf_events[id].unread_event_word = unread_event_word;
    perf_events[id].type = type;
    perf_events[id].sample = -1;
    perf_events[id].color = c;
}

void PERFStartFrame(void) {
    u32 level;

    level = OSDisableInterrupts();
    perf_sample_count = 0;
    CurrToken = 0xffff;
    GXSetDrawSyncCallback(PERFTokenCallback);
    perf_frames[perf_current_frame].count = 0;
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
    GXSetDrawSyncCallback(perf_draw_sync_callback);
    perf_frames[perf_current_frame].ticks = PPCMfpmc4();
    perf_frames[perf_current_frame].count = perf_sample_count;
    perf_frames[perf_current_frame].cacheMissCycles = PPCMfpmc3();
    perf_sample_count = offset = 0;
    count = 0;
    perf_current_frame = (perf_current_frame + 1) % perf_num_frames[0];
    while (count < perf_num_events) {
        ((PerfEvent *)((u8 *)perf_events + offset))->sample = -1;
        offset += 16;
        count++;
    }
    perf_frame_sync_id++;
    if (perf_frame_sync_id >= 16) {
        perf_frame_sync_id = 0;
    }
    OSRestoreInterrupts(interrupts);
}

static inline s32 PERFGetNewSample(void) {
    if (perf_sample_count >= perf_max_samples - 1) {
        perf_sample_count = perf_max_samples - 1;
        return perf_sample_count;
    }
    return perf_sample_count++;
}

void PERFEventStart(u8 id) {
    BOOL enabled;
    s32 sample;

    enabled = OSDisableInterrupts();
    sample = perf_events[id].sample;
    if (sample < 0) {
        sample = PERFGetNewSample();
        perf_events[id].sample = sample;
        perf_frames[perf_current_frame].entries[sample].id = id;
        perf_frames[perf_current_frame].entries[sample].split = 0;
        switch (perf_events[id].type) {
        case 2:
            perf_frames[perf_current_frame].entries[sample].gpStartCacheMissCycles = 0;
            perf_frames[perf_current_frame].entries[sample].gpStartInstructions = 0;
            perf_frames[perf_current_frame].entries[sample].gpStart = 0;
            perf_frames[perf_current_frame].entries[sample].gpEnd = 0;
            GXSetDrawSync((u16)sample + 0x10000 + ((perf_frame_sync_id << 8) & 0xFF00) - 0x2000);
            break;
        case 1:
            perf_frames[perf_current_frame].entries[sample].gpStart = 0;
            perf_frames[perf_current_frame].entries[sample].gpEnd = 0;
            perf_frames[perf_current_frame].entries[sample].gpStartCacheMissCycles = PPCMfpmc3();
            perf_frames[perf_current_frame].entries[sample].gpStartInstructions = PPCMfpmc1();
            GXSetDrawSync((u16)sample + 0x10000 + ((perf_frame_sync_id << 8) & 0xFF00) - 0x2000);
        case 0:
            perf_frames[perf_current_frame].entries[sample].startCacheMissCycles = PPCMfpmc3();
            perf_frames[perf_current_frame].entries[sample].startInstructions = PPCMfpmc1();
            perf_frames[perf_current_frame].entries[sample].firstStart = perf_frames[perf_current_frame].entries[sample].start = PPCMfpmc4();
            perf_frames[perf_current_frame].entries[sample].end = 0;
            break;
        default:
            OSReport("PERF : Unknown event type for ID %d - possibly out of memory\n", id);
        }
    } else {
        OSReport("PERF : event is still open for CPU!\n");
    }
    OSRestoreInterrupts(enabled);
}

void PERFEventEnd(u8 id) {
    BOOL enabled;
    s32 sample;

    enabled = OSDisableInterrupts();
    sample = perf_events[id].sample;
    if (sample < 0) {
        OSReport("PERF : ending an event that never started!\n");
        OSRestoreInterrupts(enabled);
        return;
    }
    switch (perf_events[id].type) {
    case 2:
        GXSetDrawSync((u16)sample + 0x10000 + ((perf_frame_sync_id << 8) & 0xFF00) - 0x1000);
        break;
    case 1:
        GXSetDrawSync((u16)sample + 0x10000 + ((perf_frame_sync_id << 8) & 0xFF00) - 0x1000);
    case 0:
        perf_frames[perf_current_frame].entries[sample].end = PPCMfpmc4();
        perf_frames[perf_current_frame].entries[sample].endCacheMissCycles = PPCMfpmc3();
        perf_frames[perf_current_frame].entries[sample].endInstructions = PPCMfpmc1();
        break;
    }
    perf_events[id].sample = -1;
    OSRestoreInterrupts(enabled);
}

void PERFStartAutoSample(void) {
    u32 max = perf_max_samples - 1;
    u32 idx;

    if (perf_sample_count >= max) {
        perf_sample_count = max;
        idx = perf_sample_count;
    } else {
        idx = perf_sample_count;
        perf_sample_count = idx + 1;
    }
    CurrAutoSample = idx;

    perf_frames[perf_current_frame].entries[CurrAutoSample].id = 0xff;
    perf_frames[perf_current_frame].entries[CurrAutoSample].split = 0;
    PERFGetAllMemMetrics(&perf_frames[perf_current_frame].entries[CurrAutoSample], 0);
    perf_frames[perf_current_frame].entries[CurrAutoSample].gpStart = PPCMfpmc4();
    perf_frames[perf_current_frame].entries[CurrAutoSample].gpEnd = 0;
    perf_frames[perf_current_frame].entries[CurrAutoSample].gpStartCacheMissCycles = PPCMfpmc3();
    perf_frames[perf_current_frame].entries[CurrAutoSample].gpStartInstructions = PPCMfpmc1();
}

void PERFEndAutoSample(void) {
    if (CurrAutoSample >= 0) {
        perf_frames[perf_current_frame].entries[CurrAutoSample].gpEnd = PPCMfpmc4();
        PERFGetAllMemMetrics(&perf_frames[perf_current_frame].entries[CurrAutoSample], 1);
        perf_frames[perf_current_frame].entries[CurrAutoSample].gpEndCacheMissCycles = PPCMfpmc3();
        perf_frames[perf_current_frame].entries[CurrAutoSample].gpEndInstructions = PPCMfpmc1();
    }
    CurrAutoSample = -1;
}

void PERFTimerCallback(void) {
    u32 scratch_word;
    u32 sample;
    struct { u32 source; } pending;
    if ((s32)perf_sample_count != 0) {
        if (CurrToken < 65535) {
            pending.source = (u8)CurrToken;
            scratch_word = CurrToken;
            if ((s32)((scratch_word >> 8) & 0xF) != perf_frame_sync_id) {
                if (CurrAutoSample >= 0) {
                    perf_frames[perf_current_frame].entries[CurrAutoSample].gpEnd = PPCMfpmc4();
                    PERFGetAllMemMetrics(&perf_frames[perf_current_frame].entries[CurrAutoSample], 1);
                    perf_frames[perf_current_frame].entries[CurrAutoSample].gpEndCacheMissCycles = PPCMfpmc3();
                    perf_frames[perf_current_frame].entries[CurrAutoSample].gpEndInstructions = PPCMfpmc1();
                }
                CurrAutoSample = -1;
                scratch_word = perf_max_samples - 1;
                if (perf_sample_count >= scratch_word) {
                    perf_sample_count = scratch_word;
                    scratch_word = perf_sample_count;
                } else {
                    scratch_word = perf_sample_count;
                    perf_sample_count = scratch_word + 1;
                }
                CurrAutoSample = scratch_word;
                perf_frames[perf_current_frame].entries[CurrAutoSample].id = 255;
                perf_frames[perf_current_frame].entries[CurrAutoSample].split = 0;
                PERFGetAllMemMetrics(&perf_frames[perf_current_frame].entries[CurrAutoSample], 0);
                perf_frames[perf_current_frame].entries[CurrAutoSample].gpStart = PPCMfpmc4();
                perf_frames[perf_current_frame].entries[CurrAutoSample].gpEnd = 0;
                perf_frames[perf_current_frame].entries[CurrAutoSample].gpStartCacheMissCycles = PPCMfpmc3();
                perf_frames[perf_current_frame].entries[CurrAutoSample].gpStartInstructions = PPCMfpmc1();
            } else {
                scratch_word = perf_max_samples - 1;
                if (perf_sample_count >= scratch_word) {
                    perf_sample_count = scratch_word;
                    sample = perf_sample_count;
                } else {
                    sample = perf_sample_count;
                    perf_sample_count = sample + 1;
                }
                memcpy(&perf_frames[perf_current_frame].entries[sample],
                       &perf_frames[perf_current_frame].entries[pending.source], 176);
                perf_frames[perf_current_frame].entries[sample].gpEnd = PPCMfpmc4();
                perf_frames[perf_current_frame].entries[sample].gpEndCacheMissCycles = PPCMfpmc3();
                perf_frames[perf_current_frame].entries[sample].gpEndInstructions = PPCMfpmc1();
                PERFGetAllMemMetrics(&perf_frames[perf_current_frame].entries[sample], 1);
                perf_frames[perf_current_frame].entries[sample].id = 255;
                perf_frames[perf_current_frame].entries[pending.source].gpStart = PPCMfpmc4();
                perf_frames[perf_current_frame].entries[pending.source].gpStartCacheMissCycles = PPCMfpmc3();
                perf_frames[perf_current_frame].entries[pending.source].gpStartInstructions = PPCMfpmc1();
                PERFGetAllMemMetrics(&perf_frames[perf_current_frame].entries[pending.source], 0);
                perf_frames[perf_current_frame].entries[pending.source].split = 1;
                CurrAutoSample = -1;
            }
        } else {
            if (CurrAutoSample < 0) {
                OSReport("PERF : AUTOSAMPLE < 0!!!! SHOULD NEVER HAPPEN!\n");
            } else {
                if (CurrAutoSample >= 0) {
                    perf_frames[perf_current_frame].entries[CurrAutoSample].gpEnd = PPCMfpmc4();
                    PERFGetAllMemMetrics(&perf_frames[perf_current_frame].entries[CurrAutoSample], 1);
                    perf_frames[perf_current_frame].entries[CurrAutoSample].gpEndCacheMissCycles = PPCMfpmc3();
                    perf_frames[perf_current_frame].entries[CurrAutoSample].gpEndInstructions = PPCMfpmc1();
                }
                CurrAutoSample = -1;
                scratch_word = perf_max_samples - 1;
                if (perf_sample_count >= scratch_word) {
                    perf_sample_count = scratch_word;
                    scratch_word = perf_sample_count;
                } else {
                    scratch_word = perf_sample_count;
                    perf_sample_count = scratch_word + 1;
                }
                CurrAutoSample = scratch_word;
                perf_frames[perf_current_frame].entries[CurrAutoSample].id = 255;
                perf_frames[perf_current_frame].entries[CurrAutoSample].split = 0;
                PERFGetAllMemMetrics(&perf_frames[perf_current_frame].entries[CurrAutoSample], 0);
                perf_frames[perf_current_frame].entries[CurrAutoSample].gpStart = PPCMfpmc4();
                perf_frames[perf_current_frame].entries[CurrAutoSample].gpEnd = 0;
                perf_frames[perf_current_frame].entries[CurrAutoSample].gpStartCacheMissCycles = PPCMfpmc3();
                perf_frames[perf_current_frame].entries[CurrAutoSample].gpStartInstructions = PPCMfpmc1();
            }
        }
    }
}

void PERFStartAutoSampling(f32 interval_ms) {
    u32 bus_clock;
    u32 period;

    bus_clock = OS_BUS_CLOCK;
    period = (interval_ms * ((bus_clock >> 2) / 1000));
    OSSetPeriodicAlarm(perf_sampling_alarm, OSGetTime(), (u64)period, PERFTimerCallback);
}

void PERFStopAutoSampling(void) {
    u32 level;

    level = OSDisableInterrupts();
    if (CurrAutoSample >= 0) {
        perf_frames[perf_current_frame].entries[CurrAutoSample].gpEnd = PPCMfpmc4();
        PERFGetAllMemMetrics(&perf_frames[perf_current_frame].entries[CurrAutoSample], 1);
    }
    OSCancelAlarm(perf_sampling_alarm);
    OSRestoreInterrupts(level);
}
