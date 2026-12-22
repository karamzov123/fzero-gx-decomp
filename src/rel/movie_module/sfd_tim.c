#include "sofdec/sfd_tim.h"
#include "sofdec/sfd_handle.h"

/* sfd_tim.c (CRI SFD): playback time. The library is compiled with deferred inlining, so this file is in
 * the opposite order of the retail code. */

typedef void (*SfdTimeCodeFn)(int rate, SfdTimeCode *timecode, int *value, int *scale);

typedef struct SfdFrameTime {
    u8 unknown_00[0x14];
    int value;
    int scale;
} SfdFrameTime;

extern unsigned int UTY_MulDiv(int multiplicand, int multiplier, int divisor);
extern int UTY_CmpTime(int lhs_value, int lhs_scale, int rhs_value, int rhs_scale); /* UTY_CmpTime */

void sftim_Tc2Time59D(int rate, SfdTimeCode *timecode, int *value, int *scale);
void sftim_Tc2Time29D(int rate, SfdTimeCode *timecode, int *value, int *scale);
void sftim_Tc2Time23D(int rate, SfdTimeCode *timecode, int *value, int *scale);
void sftim_Tc2Time59N(int rate, SfdTimeCode *timecode, int *value, int *scale);
void sftim_Tc2Time29N(int rate, SfdTimeCode *timecode, int *value, int *scale);
void sftim_Tc2Time23N(int rate, SfdTimeCode *timecode, int *value, int *scale);
void sftim_Tc2TimeN(int rate, SfdTimeCode *timecode, int *value, int *scale);
int SFD_CmpTime(int lhs_value, int lhs_scale, int rhs_value, int rhs_scale);
int SFTIM_ChkRegularTime(SfdHandle *handle, int *value, int *scale);
int sftim_GetTimeExtClock(SfdHandle *handle, int *value, int *scale);
int sftim_GetTimeUfrm(SfdHandle *handle, int *value, int *scale);
int sftim_GetTimeVsync(SfdHandle *handle, int *value, int *scale);
int sftim_GetTimeNone(SfdHandle *handle, int *value, int *scale);
int SFTIM_GetTime(SfdHandle *handle, int *value, int *scale);
int SFTIM_GetTimeSub(SfdHandle *handle, int *value, int *scale);
int SFTIM_IsGetFrmTimeTunit(SfdHandle *handle, int value, int scale);
void sftim_IsGetFrmTime(SfdHandle *handle, int value, int scale, int *ready, int adjustment);
void SFTIM_InitTtu(SfdTimeUnit *unit, int value);

const int lbl_12_rodata_E10[9] = { /* SFTIM_prate */
    1, 23976, 24000, 25000, 29970, 30000, 50000, 59940, 60000
};
const SfdTimeCodeFn lbl_12_rodata_E34[9][2] = { /* sftim_tc2time */
    {0, 0},
    {sftim_Tc2Time23N, sftim_Tc2Time23D},
    {sftim_Tc2TimeN, sftim_Tc2TimeN},
    {sftim_Tc2TimeN, sftim_Tc2TimeN},
    {sftim_Tc2Time29N, sftim_Tc2Time29D},
    {sftim_Tc2TimeN, sftim_Tc2TimeN},
    {sftim_Tc2TimeN, sftim_Tc2TimeN},
    {sftim_Tc2Time59N, sftim_Tc2Time59D},
    {sftim_Tc2TimeN, sftim_Tc2TimeN}
};

int lbl_12_bss_1B73C; /* sftim_as_pts */
int lbl_12_bss_1B738; /* sftim_a_sample */
int lbl_12_bss_1B734; /* sftim_v_time */
int lbl_12_bss_1B730; /* sftim_v_sample */

void SFTIM_Init(SfdTimerLibraryWork *work, int source) {
    work->vsync_count = 0;
    work->field_04 = 0;
    work->source = source;
}

void SFTIM_Finish(SfdTimerLibraryWork *work) {
}

void SFTIM_InitHn(SfdHandle *handle, SfdTimerState *state) {
    long i;

    handle->timer_state.time_sources[0] = sftim_GetTimeNone;
    handle->timer_state.time_sources[1] = sftim_GetTimeVsync;
    handle->timer_state.time_sources[2] = 0;
    handle->timer_state.time_sources[3] = sftim_GetTimeUfrm;
    handle->timer_state.time_sources[4] = 0;
    handle->timer_state.time_sources[5] = sftim_GetTimeExtClock;
    state->is_skip = 0;
    SFTIM_InitTtu(&state->current_time, 0);
    SFTIM_InitTtu(&state->initial_time, 0x7FFFFFFF);
    SFTIM_InitTtu(&state->maximum_time, -1);
    SFTIM_InitTtu(&state->stream_time, -1);
    SFTIM_InitTtu(&state->video_start_time, -1);
    SFTIM_InitTtu(&state->elapsed_time, 0x7FFFFFFF);
    state->start_time_value = 0;
    state->start_time_scale = 0;
    state->field_114 = -1;
    state->audio_start_pts = -1;
    state->history_fields[0] = 0;
    state->history_fields[1] = 0;
    state->history_fields[2] = 0;
    for (i = 0; i < 32; i++) {
        state->history_samples[i] = 0;
    }
    state->window_enabled = 1;
    state->window_fields[0] = 0;
    state->window_fields[1] = 0;
    state->window_fields[2] = 0;
    for (i = 0; i < 32; i++) {
        state->window_samples[i] = 0;
    }
    state->video_end_value = -5;
    state->video_end_scale = 1;
    state->field_240 = -5;
    state->field_244 = 1;
    state->current_time_value = -5;
    state->current_time_scale = 1;
    state->interval_last = -5;
    state->interval_estimate = 0x7FFFFFFF;
    state->interval_max = 0;
    state->interval_min = 0x7FFFFFFF;
    state->field_260 = 0;
    state->video_clock_sample = 0;
    state->speed = 1000;
    state->field_26C = 0;
    state->field_270 = 0;
    state->field_274 = 1;
    state->frame_time_repeat_count = 100;
    state->previous_frame_time = -1.0f;
    state->previous_frame_ready = 0;
    state->last_frame_time = -1.0f;
    state->frame_clock = -1;
    state->previous_clock_sample = state->video_clock_sample;
    state->external_clock = 0;
    state->previous_external_sample = -5;
    state->current_clock_sample = 0;
    state->clock_sample_scale = 1;
}

/* SFTIM_InitTtu */
void SFTIM_InitTtu(SfdTimeUnit *unit, int value) {
    unit->active = 0;
    unit->timecode.frame_rate_code = 0;
    unit->timecode.drop_frame = 0;
    unit->timecode.hours = 0;
    unit->timecode.minutes = 0;
    unit->timecode.seconds = 0;
    unit->timecode.frames = 0;
    unit->timecode.frame_offset = 0;
    unit->value = value;
    unit->scale = 1;
}

void SFTIM_UpdateItime(SfdTimerState *state, int time) {
    int delta;
    int estimate;
    int step;

    if (state->interval_last == -5) {
        state->interval_last = time;
        return;
    }
    delta = time - state->interval_last;
    if (delta == 0) {
        return;
    }
    state->interval_last = time;
    state->interval_max = state->interval_max > delta ? state->interval_max : delta;
    state->interval_min = state->interval_min < delta ? state->interval_min : delta;
    estimate = state->interval_estimate;
    if (estimate == 0x7FFFFFFF) {
        state->interval_estimate = delta;
        return;
    }
    if (estimate <= delta) {
        state->interval_estimate = delta;
        return;
    }
    step = (estimate - delta) / 8;
    if (step != 0) {
        state->interval_estimate = estimate - step;
        return;
    }
    state->interval_estimate = delta;
}

int SFTIM_GetNextItime(SfdTimerState *state, int time) {
    int last = state->interval_last;
    int minimum = last + state->interval_estimate;
    int maximum = last + state->interval_max;
    int result;

    if (time < minimum) {
        result = minimum;
    } else if (time < maximum) {
        result = maximum;
    } else {
        result = 0x7FFFFFFF;
    }
    return result;
}

static int sftim_IsClockOn(SfdHandle *handle) {
    if (handle->playback_state != 4) {
        return 0;
    }
    if (handle->paused != 0) {
        return 0;
    }
    if (handle->playback_runtime.buffer_pause != 0) {
        return 0;
    }
    return 1;
}

static int sftim_IsFrameClockOn(SfdHandle *handle) {
    if (handle->timer_state.frame_clock == -1) {
        return 0;
    }
    if (handle->requested_state != 4) {
        return 0;
    }
    return 1;
}

static int sftim_CallTimeFn(SfdHandle *handle, int *value, int *scale) {
    SfdTimeSourceFn get_time;
    int token;
    int result;

    sflib_Unlock(&token);
    get_time = handle->timer_state.time_sources[SFSET_GetCond(handle, 15)];
    if (get_time == 0) {
        get_time = sftim_GetTimeNone;
    }
    result = get_time(handle, value, scale);
    sflib_Lock(&token);
    return result;
}

static void sftim_VbInHn(SfdHandle *handle) {
    int value;
    int scale;

    if (sftim_IsClockOn(handle) != 0) {
        handle->timer_state.video_clock_sample += handle->timer_state.speed;
    }
    if (sftim_IsFrameClockOn(handle) != 0) {
        handle->timer_state.frame_clock += handle->timer_state.speed;
    }
    if (SFSET_GetCond(handle, 0x47) == 1) {
        sftim_CallTimeFn(handle, &value, &scale);
        if (handle->timer_state.current_time_value != value || handle->timer_state.current_time_scale != scale) {
            if (SFSET_GetCond(handle, 0x47) == 1) {
                handle->timer_state.previous_clock_sample = handle->timer_state.video_clock_sample;
            } else {
                handle->timer_state.previous_clock_sample = handle->timer_state.current_clock_sample;
            }
            handle->timer_state.current_time_value = value;
            handle->timer_state.current_time_scale = scale;
        }
        handle->server_request = 1;
    }
}

void SFTIM_VbIn(void) {
    SfdHandle **handles = lbl_12_bss_7C64.handles;
    int i;
    SfdHandle *handle;

    lbl_12_bss_7C64.timer_work.vsync_count++;
    for (i = 0; i < 8; i++) {
        handle = handles[i];
        if (handle != 0) {
            sftim_VbInHn(handle);
        }
    }
}

static int sftim_CheckStagnant(SfdHandle *handle) {
    SfdTimerState *timer = &handle->timer_state;
    SfdTimerLibraryWork *library;
    int threshold;
    int elapsed;
    int scale;

    if (SFSET_GetCond(handle, 6) == 0) {
        return 0;
    }
    threshold = SFSET_GetCond(handle, 0x33);
    if (threshold == 0) {
        return 0;
    }
    library = &lbl_12_bss_7C64.timer_work;
    if (SFSET_GetCond(handle, 0x47) == 1) {
        elapsed = timer->video_clock_sample - timer->previous_clock_sample;
        scale = library->source;
    } else {
        elapsed = timer->current_clock_sample - timer->previous_clock_sample;
        scale = timer->clock_sample_scale;
    }
    if (elapsed / scale > threshold) {
        return 1;
    }
    return 0;
}

int SFTIM_IsStagnant(SfdHandle *handle) {
    if (sftim_CheckStagnant(handle) != 0) {
        sflib_RecordError(handle, 0xFF000222);
        return 1;
    }
    return 0;
}

int SFTIM_GetAudioStartSample(SfdTimerState *state, int sample_rate) {
    int sample;

    if (state->audio_start_pts < 0) {
        return -1;
    }
    sample = UTY_MulDiv(state->audio_start_pts, sample_rate, 22500);
    lbl_12_bss_1B73C = state->audio_start_pts;
    lbl_12_bss_1B738 = sample;
    return sample;
}

int SFTIM_GetVideoStartSample(SfdTimerState *state, int sample_rate, int *active) {
    int value;
    int scale;
    int sample;

    *active = state->elapsed_time.active;
    if (*active != 0) {
        value = state->elapsed_time.value;
        scale = state->elapsed_time.scale;
    } else if (state->video_start_time.value >= 0) {
        value = state->video_start_time.value;
        scale = state->video_start_time.scale;
    } else {
        return -1;
    }
    sample = UTY_MulDiv(value, sample_rate, scale);
    lbl_12_bss_1B734 = value;
    lbl_12_bss_1B730 = sample;
    return sample;
}

void SFTIM_SetStartTime(SfdTimerState *state, int value, int scale) {
    state->start_time_value = value;
    state->start_time_scale = scale;
}

int SFD_GetTime(SfdHandle *handle, int *value, int *scale) {
    if (sflib_CheckHandle(handle) != 0) {
        return sflib_RecordError(0, 0xFF000121);
    }
    return SFTIM_GetTimeSub(handle, value, scale);
}

int SFTIM_GetTimeSub(SfdHandle *handle, int *value, int *scale) {
    SfdTimerState *timer = &handle->timer_state;
    SfdTimeUnit *elapsed = &timer->elapsed_time;
    int result;

    result = SFTIM_GetTime(handle, value, scale);
    if (*scale == 1) {
        return result;
    }
    if (*scale == timer->start_time_scale) {
        *value += timer->start_time_value;
    } else if (elapsed->active != 0) {
        *value += UTY_MulDiv(elapsed->value, *scale, elapsed->scale);
    }
    return result;
}

int SFTIM_GetTime(SfdHandle *handle, int *value, int *scale) {
    if (handle->timer_state.current_time_value == -5) {
        return sftim_CallTimeFn(handle, value, scale);
    }
    *value = handle->timer_state.current_time_value;
    *scale = handle->timer_state.current_time_scale;
    return 0;
}

int sftim_GetTimeNone(SfdHandle *handle, int *value, int *scale) {
    if (SFTIM_ChkRegularTime(handle, value, scale) == 0) {
        return 0;
    }
    *value = -2;
    *scale = 1;
    return 0;
}

int sftim_GetTimeVsync(SfdHandle *handle, int *value, int *scale) {
    if (SFTIM_ChkRegularTime(handle, value, scale) == 0) {
        return 0;
    }
    *value = handle->timer_state.video_clock_sample;
    *scale = lbl_12_bss_7C64.timer_work.source;
    return 0;
}

int sftim_GetTimeUfrm(SfdHandle *handle, int *value, int *scale) {
    if (SFTIM_ChkRegularTime(handle, value, scale) == 0) {
        return 0;
    }
    return 0;
}

int sftim_GetTimeExtClock(SfdHandle *handle, int *value, int *scale) {
    int sample;
    int sample_scale;
    int result;

    if (SFTIM_ChkRegularTime(handle, value, scale) == 0) {
        return 0;
    }
    if (handle->timer_state.external_clock == 0) {
        *value = -2;
        *scale = 1;
        return 0;
    }
    result = handle->timer_state.external_clock(handle, &sample, &sample_scale);
    if (sftim_IsClockOn(handle) != 0) {
        if (handle->timer_state.previous_external_sample != -5) {
            handle->timer_state.current_clock_sample += sample - handle->timer_state.previous_external_sample;
        }
    }
    handle->timer_state.previous_external_sample = sample;
    handle->timer_state.clock_sample_scale = sample_scale;
    *value = handle->timer_state.current_clock_sample;
    *scale = handle->timer_state.clock_sample_scale;
    return result;
}

int SFTIM_ChkRegularTime(SfdHandle *handle, int *value, int *scale) {
    int state = handle->playback_state;

    if (state != 4 && state != -4 && state != 6 && state != -6) {
        *value = -1;
        *scale = 1;
        return 0;
    }
    return 1;
}

int SFD_CmpTime(int lhs_value, int lhs_scale, int rhs_value, int rhs_scale) {
    return UTY_CmpTime(lhs_value, lhs_scale, rhs_value, rhs_scale);
}

void SFTIM_SetTimeFn(SfdHandle *handle, SfdTimeSourceFn callback, int index) {
    handle->timer_state.time_sources[index] = callback;
}

void SFTIM_Tc2Time(SfdTimeCode *timecode, int *value, int *scale) {
    int code = timecode->frame_rate_code;
    int rate = lbl_12_rodata_E10[code];
    SfdTimeCodeFn convert = lbl_12_rodata_E34[code][timecode->drop_frame];

    if (convert == 0) {
        sflib_RecordError(0, 0xFF000221);
        *value = 0;
        *scale = 1;
        return;
    }
    convert(rate, timecode, value, scale);
}

void sftim_Tc2TimeN(int rate, SfdTimeCode *timecode, int *value, int *scale) {
    int frames = (timecode->frames + timecode->frame_offset) * 1000;
    int seconds = timecode->minutes * 60 + timecode->hours * 3600 + timecode->seconds;

    *value = seconds * rate + frames;
    *scale = rate;
}

void sftim_Tc2Time23N(int rate, SfdTimeCode *timecode, int *value, int *scale) {
    int minutes = timecode->minutes * 1440000;
    int hours = timecode->hours * 86400000;
    int seconds = timecode->seconds * 24000;
    int frames = (timecode->frames + timecode->frame_offset) * 1000;

    *value = minutes + hours + seconds + frames;
    *scale = 24000;
    *scale = rate;
}

void sftim_Tc2Time29N(int rate, SfdTimeCode *timecode, int *value, int *scale) {
    int minutes = timecode->minutes * 1800000;
    int hours = timecode->hours * 108000000;
    int seconds = timecode->seconds * 30000;
    int frames = (timecode->frames + timecode->frame_offset) * 1000;

    *value = minutes + hours + seconds + frames;
    *scale = 30000;
    *scale = rate;
}

void sftim_Tc2Time59N(int rate, SfdTimeCode *timecode, int *value, int *scale) {
    int minutes = timecode->minutes * 3600000;
    int hours = timecode->hours * 216000000;
    int seconds = timecode->seconds * 60000;
    int frames = (timecode->frames + timecode->frame_offset) * 1000;

    *value = minutes + hours + seconds + frames;
    *scale = 60000;
    *scale = rate;
}

void sftim_Tc2Time23D(int rate, SfdTimeCode *timecode, int *value, int *scale) {
    *value = (timecode->hours * 86292 + timecode->minutes * 1438 + timecode->minutes / 10 * 2 +
              timecode->seconds * 24 + (timecode->frames + timecode->frame_offset)) * 1000;
    *scale = rate;
}

void sftim_Tc2Time29D(int rate, SfdTimeCode *timecode, int *value, int *scale) {
    *value = (timecode->hours * 107892 + timecode->minutes * 1798 + timecode->minutes / 10 * 2 +
              timecode->seconds * 30 + (timecode->frames + timecode->frame_offset)) * 1000;
    *scale = rate;
}

void sftim_Tc2Time59D(int rate, SfdTimeCode *timecode, int *value, int *scale) {
    *value = (timecode->hours * 215892 + timecode->minutes * 3598 + timecode->minutes / 10 * 2 +
              timecode->seconds * 60 + (timecode->frames + timecode->frame_offset)) * 1000;
    *scale = rate;
}

void SFTIM_GetTimeOneFrmVideo(SfdHandle *handle, int *value, int *scale);

void SFTIM_Pause(SfdHandle *handle, int state) {
    int value;
    int scale;
    int increment;

    switch (state) {
    case 0:
    case 1:
        break;
    case 2:
        SFTIM_GetTimeOneFrmVideo(handle, &value, &scale);
        increment = UTY_MulDiv(lbl_12_bss_7C64.timer_work.source, value, scale);
        handle->timer_state.video_clock_sample += increment;
        handle->timer_state.frame_clock += increment;
        increment = UTY_MulDiv(handle->timer_state.clock_sample_scale, value, scale);
        handle->timer_state.current_clock_sample += increment;
        break;
    }
}

void SFTIM_GetTimeOneFrmVideo(SfdHandle *handle, int *value, int *scale) {
    int code = handle->playback_settings.frame_rate_code;

    if (code == 0) {
        *value = 0;
        *scale = 29970;
    } else {
        *value = 1000;
        *scale = lbl_12_rodata_E10[code];
    }
}

int SFD_GetFps(SfdHandle *handle, int *frame_rate) {
    int code;

    *frame_rate = -1;
    if (sflib_CheckHandle(handle) != 0) {
        return sflib_RecordError(0, 0xFF00011B);
    }
    code = handle->playback_settings.frame_rate_code;
    if (code == 0) {
        return 0;
    }
    *frame_rate = lbl_12_rodata_E10[code];
    return 0;
}

int SFTIM_IsGetFrmTime(SfdHandle *handle, const SfdFrameTime *frame_time) {
    if (frame_time == 0) {
        return 0;
    }
    return SFTIM_IsGetFrmTimeTunit(handle, frame_time->value, frame_time->scale);
}

/* WARNING: compiler-diff device, not original code: retail calls this function; without the pragma
 * -inline auto expands it in SFTIM_IsGetFrmTime (18 diff lines). The file does need automatic inlining: retail
 * expands public functions such as SFTIM_GetTime, SFTIM_GetTimeSub and SFTIM_ChkRegularTime in their callers, and
 * with it off nine functions differ. MWCC expands a function automatically when it has at most 30 statements, at
 * most 1024 bytes of locals and no variable arguments (CInline.c of the CC0 MWCC decompilation; the limit on locals
 * confirmed with GC/1.3.2). This function passes all three. Measured, no effect: an implicit or unprototyped
 * declaration at the caller, a K&R definition, the call in a `?:` arm or through a result variable, `-inline
 * level=1..8`, `all`, `smart`. So the original had a pragma here too, or a callee over those limits in a way that
 * left no code; nothing shows which.
 * Also measured 2026-12-15: putting the callee above its caller, `int ready = 0;` in it (18 and 8 lines) change
 * nothing useful. A file boundary between this function and SFTIM_IsGetFrmTime is ruled out by .rodata order: the
 * frame-rate table at E10 (read by SFD_GetFps, after the boundary) lies before the float pool at E80 (read by
 * sftim_IsGetFrmTime, before it), and one object's pool follows its tables. The CC0 MK Deception sfd_tim.c has no
 * pragma here, but its structure differs (a static inline helper with three parameters shared by this entry and by
 * a full second copy in the record entry), so it does not show what this build did. CRI's own ADX source there
 * (lsc.c) does carry `#pragma auto_inline off`, so CRI code did use inline pragmas. */
#pragma dont_inline on
int SFTIM_IsGetFrmTimeTunit(SfdHandle *handle, int value, int scale) {
    int ready;

    if (handle->conditions_primary[14] != 0) {
        return 1;
    }
    sftim_IsGetFrmTime(handle, value, scale, &ready, handle->conditions_primary[44]);
    return ready;
}

#pragma dont_inline reset

static int sftim_IsNtscFilm(SfdHandle *handle) {
    int special_timing = 0;

    if (lbl_12_bss_7C64.timer_work.source == 59940 && handle->playback_settings.frame_rate_code <= 2 &&
        handle->timer_state.speed == 1000) {
        special_timing = 1;
    }
    return special_timing != 0;
}

static float sftim_ToFloat(int value);

static inline SfdTimeSourceFn sftim_ReadTimeFn(SfdTimeSourceFn *sources, int index) {
    return sources[index];
}

/* WARNING: compiler-diff device, not original code: with opt_common_subs on, and without the one-field
 * carrier callback and the expanded SFTIM_GetTime, the library pointer is in r27 and not in r31 (45 words).
 * A plain call of SFTIM_GetTime with neither gives retail's instructions with only the registers different:
 * one rotation of five registers (retail: library r31, handle, value, scale, ready r27..r30; plain: library r27,
 * the four parameters r28..r31). The pragma with a plain call, and the carrier and the expansion without the
 * pragma, each leave the same 45 words.
 * Measured on the plain form, no effect: the pointer declared last, initialised at its declaration, typed as the
 * whole work area, read through an inline getter, `register`, -O4,p, `-opt nocse`, GC/1.3.2r and GC/2.0.
 * Measured with tools/capture/capture_native.py (GC/1.3.2): CSE creates two named temps < v46 (@376 for
 * current_time_value, @377 for clock_scale), dropping &lbl_12_bss_7C64 from p1deg=29 (Pass 2, r31) to
 * p1deg=27 (< K=29, Pass 1, r27).
 * Measured 2026-12-15, one change at a time on the hand-expanded form: the callback as a plain local
 * `SfdTimeSourceFn callback;` instead of the one-field carrier is 158 lines (with and without the pragma); carrier
 * without the pragma 90; an explicit local for current_time_value 90; the three locals of sftim_CallTimeFn in any
 * of the six orders, with the plain call, 90; the library assignment after the time read, a `timer` local, or a local
 * for `library->source`, 90 to 176. Only pragma, carrier and hand expansion together give 0. */
#pragma opt_common_subs off
void sftim_IsGetFrmTime(SfdHandle *handle, int value, int scale, int *ready, int adjustment) {
    SfdTimerLibraryWork *library;
    int clock_value;
    int clock_scale;
    int token;
    struct {
        SfdTimeSourceFn value;
    } callback;
    float target_time;
    float tolerance;
    float current_time;
    int repeat_count;

    library = &lbl_12_bss_7C64.timer_work;
    if (handle->timer_state.current_time_value == -5) {
        sflib_Unlock(&token);
        callback.value = sftim_ReadTimeFn(handle->timer_state.time_sources, SFSET_GetCond(handle, 15));
        if (callback.value == 0) {
            callback.value = sftim_GetTimeNone;
        }
        callback.value(handle, &clock_value, &clock_scale);
        sflib_Lock(&token);
    } else {
        clock_value = handle->timer_state.current_time_value;
        clock_scale = handle->timer_state.current_time_scale;
    }
    if (clock_scale == 1) {
        if (clock_value == -2) {
            *ready = 1;
        } else if (handle->timer_state.frame_clock < 0) {
            handle->timer_state.frame_clock = 0;
            *ready = 1;
        } else if (UTY_CmpTime(value, scale, handle->timer_state.frame_clock, library->source) != 0) {
            *ready = 1;
        } else {
            *ready = 0;
        }
        return;
    }
    clock_value += (clock_scale * adjustment) / library->source;
    target_time = 10000.0f * sftim_ToFloat(value) / sftim_ToFloat(scale);
    current_time = 10000.0f * sftim_ToFloat(clock_value) / sftim_ToFloat(clock_scale);
    if (handle->conditions_primary[15] != 1) {
        tolerance = handle->conditions_primary[46];
        if (current_time + tolerance < target_time) {
            *ready = 0;
        } else if (current_time - tolerance >= target_time) {
            *ready = 1;
            if (handle->timer_state.last_frame_time != target_time &&
                handle->timer_state.previous_frame_time != target_time) {
                handle->timer_state.previous_frame_time = target_time;
                handle->timer_state.frame_time_repeat_count++;
            }
        } else {
            repeat_count = handle->timer_state.frame_time_repeat_count;
            if (repeat_count <= sftim_IsNtscFilm(handle)) {
                *ready = handle->timer_state.previous_frame_ready;
            } else if (current_time < target_time) {
                *ready = 0;
            } else {
                *ready = 1;
            }
            handle->timer_state.frame_time_repeat_count = 0;
            handle->timer_state.previous_frame_ready = *ready;
            handle->timer_state.last_frame_time = target_time;
        }
    } else if (target_time <= current_time) {
        *ready = 1;
    } else {
        *ready = 0;
    }
}
#pragma opt_common_subs reset

static float sftim_ToFloat(int value) {
    return (float)value;
}

int SFTIM_IsVideoTerm(SfdHandle *handle) {
    int end_value = handle->timer_state.video_end_value;
    int end_scale = handle->timer_state.video_end_scale;
    int value;
    int scale;

    if (handle->playback_runtime.decoded_pictures == 0) {
        return 1;
    }
    if (end_value == -5) {
        return 0;
    }
    SFTIM_GetTime(handle, &value, &scale);
    end_value += (end_scale * 2000) / 59940;
    if (UTY_CmpTime(end_value, end_scale, value, scale) != 0) {
        return 1;
    }
    return 0;
}

int SFTIM_GetSpeed(SfdHandle *handle) {
    return handle->timer_state.speed;
}
