#include "sofdec/sfd_handle.h"

/* sfd_tim.c (CRI SFD): playback time. The library is compiled with deferred inlining, so this file is in
 * the opposite order of the retail code. */

typedef struct SfdTimeCode {
    int frame_rate_code;
    int drop_frame;
    int hours;
    int minutes;
    int seconds;
    int frames;
    int frame_offset;
} SfdTimeCode;

typedef void (*SfdTimeCodeFn)(int rate, SfdTimeCode *timecode, int *value, int *scale);

typedef struct SfdFrameTime {
    u8 unknown_00[0x14];
    int value;
    int scale;
} SfdFrameTime;

extern unsigned int UTY_MulDiv(int multiplicand, int multiplier, int divisor);
extern int fn_12_332DC(int lhs_value, int lhs_scale, int rhs_value, int rhs_scale); /* UTY_CmpTime */

void fn_12_2E0B0(int rate, SfdTimeCode *timecode, int *value, int *scale);
void fn_12_2E128(int rate, SfdTimeCode *timecode, int *value, int *scale);
void fn_12_2E1A0(int rate, SfdTimeCode *timecode, int *value, int *scale);
void fn_12_2E218(int rate, SfdTimeCode *timecode, int *value, int *scale);
void fn_12_2E284(int rate, SfdTimeCode *timecode, int *value, int *scale);
void fn_12_2E2DC(int rate, SfdTimeCode *timecode, int *value, int *scale);
void fn_12_2E334(int rate, SfdTimeCode *timecode, int *value, int *scale);
int fn_12_2E42C(int lhs_value, int lhs_scale, int rhs_value, int rhs_scale);
int fn_12_2E44C(SfdHandle *handle, int *value, int *scale);
int fn_12_2E490(SfdHandle *handle, int *value, int *scale);
int fn_12_2E5E4(SfdHandle *handle, int *value, int *scale);
int fn_12_2E63C(SfdHandle *handle, int *value, int *scale);
int fn_12_2E6AC(SfdHandle *handle, int *value, int *scale);
int fn_12_2E714(SfdHandle *handle, int *value, int *scale);
int fn_12_2E7C8(SfdHandle *handle, int *value, int *scale);
int fn_12_2DEB0(SfdHandle *handle, int value, int scale);
void fn_12_2DBD4(SfdHandle *handle, int value, int scale, int *ready, int adjustment);
void fn_12_2EE48(SfdTimeUnit *unit, int value);

const int lbl_12_rodata_E10[9] = { /* SFTIM_prate */
    1, 23976, 24000, 25000, 29970, 30000, 50000, 59940, 60000
};
const SfdTimeCodeFn lbl_12_rodata_E34[9][2] = { /* sftim_tc2time */
    {0, 0},
    {fn_12_2E2DC, fn_12_2E1A0},
    {fn_12_2E334, fn_12_2E334},
    {fn_12_2E334, fn_12_2E334},
    {fn_12_2E284, fn_12_2E128},
    {fn_12_2E334, fn_12_2E334},
    {fn_12_2E334, fn_12_2E334},
    {fn_12_2E218, fn_12_2E0B0},
    {fn_12_2E334, fn_12_2E334}
};

int lbl_12_bss_1B73C; /* sftim_as_pts */
int lbl_12_bss_1B738; /* sftim_a_sample */
int lbl_12_bss_1B734; /* sftim_v_time */
int lbl_12_bss_1B730; /* sftim_v_sample */

/* SFTIM_Init */
void fn_12_2F1A0(SfdTimerLibraryWork *work, int source) {
    work->vsync_count = 0;
    work->field_04 = 0;
    work->source = source;
}

/* SFTIM_Finish */
void fn_12_2F19C(SfdTimerLibraryWork *work) {
}

/* SFTIM_InitHn */
void fn_12_2EE7C(SfdHandle *handle, SfdTimerState *state) {
    long i;

    handle->timer_state.time_sources[0] = fn_12_2E6AC;
    handle->timer_state.time_sources[1] = fn_12_2E63C;
    handle->timer_state.time_sources[2] = 0;
    handle->timer_state.time_sources[3] = fn_12_2E5E4;
    handle->timer_state.time_sources[4] = 0;
    handle->timer_state.time_sources[5] = fn_12_2E490;
    state->is_skip = 0;
    fn_12_2EE48(&state->unit_094, 0);
    fn_12_2EE48(&state->unit_01C, 0x7FFFFFFF);
    fn_12_2EE48(&state->unit_044, -1);
    fn_12_2EE48(&state->stream_time, -1);
    fn_12_2EE48(&state->video_start_time, -1);
    fn_12_2EE48(&state->elapsed_time, 0x7FFFFFFF);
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
void fn_12_2EE48(SfdTimeUnit *unit, int value) {
    unit->active = 0;
    unit->fields_04[0] = 0;
    unit->fields_04[1] = 0;
    unit->fields_04[2] = 0;
    unit->fields_04[3] = 0;
    unit->fields_04[4] = 0;
    unit->fields_04[5] = 0;
    unit->fields_04[6] = 0;
    unit->value = value;
    unit->scale = 1;
}

/* SFTIM_UpdateItime */
void fn_12_2EDAC(SfdTimerState *state, int time) {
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

/* SFTIM_GetNextItime */
int fn_12_2ED74(SfdTimerState *state, int time) {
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

    fn_12_24970(&token);
    get_time = handle->timer_state.time_sources[fn_12_2D73C(handle, 15)];
    if (get_time == 0) {
        get_time = fn_12_2E6AC;
    }
    result = get_time(handle, value, scale);
    fn_12_24950(&token);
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
    if (fn_12_2D73C(handle, 0x47) == 1) {
        sftim_CallTimeFn(handle, &value, &scale);
        if (handle->timer_state.current_time_value != value || handle->timer_state.current_time_scale != scale) {
            if (fn_12_2D73C(handle, 0x47) == 1) {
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

/* SFTIM_VbIn */
void fn_12_2EBAC(void) {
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

    if (fn_12_2D73C(handle, 6) == 0) {
        return 0;
    }
    threshold = fn_12_2D73C(handle, 0x33);
    if (threshold == 0) {
        return 0;
    }
    library = &lbl_12_bss_7C64.timer_work;
    if (fn_12_2D73C(handle, 0x47) == 1) {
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

/* SFTIM_IsStagnant */
int fn_12_2EAC4(SfdHandle *handle) {
    if (sftim_CheckStagnant(handle) != 0) {
        fn_12_24A88(handle, 0xFF000222);
        return 1;
    }
    return 0;
}

/* SFTIM_GetAudioStartSample */
int fn_12_2EA6C(SfdTimerState *state, int sample_rate) {
    int sample;

    if (state->audio_start_pts < 0) {
        return -1;
    }
    sample = UTY_MulDiv(state->audio_start_pts, sample_rate, 22500);
    lbl_12_bss_1B73C = state->audio_start_pts;
    lbl_12_bss_1B738 = sample;
    return sample;
}

/* SFTIM_GetVideoStartSample */
int fn_12_2E9F0(SfdTimerState *state, int sample_rate, int *active) {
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

/* SFTIM_SetStartTime */
void fn_12_2E9E4(SfdTimerState *state, int value, int scale) {
    state->start_time_value = value;
    state->start_time_scale = scale;
}

/* SFD_GetTime */
int fn_12_2E8C8(SfdHandle *handle, int *value, int *scale) {
    if (fn_12_24990(handle) != 0) {
        return fn_12_24A88(0, 0xFF000121);
    }
    return fn_12_2E7C8(handle, value, scale);
}

/* SFTIM_GetTimeSub */
int fn_12_2E7C8(SfdHandle *handle, int *value, int *scale) {
    SfdTimerState *timer = &handle->timer_state;
    SfdTimeUnit *elapsed = &timer->elapsed_time;
    int result;

    result = fn_12_2E714(handle, value, scale);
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

/* SFTIM_GetTime */
int fn_12_2E714(SfdHandle *handle, int *value, int *scale) {
    if (handle->timer_state.current_time_value == -5) {
        return sftim_CallTimeFn(handle, value, scale);
    }
    *value = handle->timer_state.current_time_value;
    *scale = handle->timer_state.current_time_scale;
    return 0;
}

/* sftim_GetTimeNone */
int fn_12_2E6AC(SfdHandle *handle, int *value, int *scale) {
    if (fn_12_2E44C(handle, value, scale) == 0) {
        return 0;
    }
    *value = -2;
    *scale = 1;
    return 0;
}

/* sftim_GetTimeVsync */
int fn_12_2E63C(SfdHandle *handle, int *value, int *scale) {
    if (fn_12_2E44C(handle, value, scale) == 0) {
        return 0;
    }
    *value = handle->timer_state.video_clock_sample;
    *scale = lbl_12_bss_7C64.timer_work.source;
    return 0;
}

/* sftim_GetTimeUfrm */
int fn_12_2E5E4(SfdHandle *handle, int *value, int *scale) {
    if (fn_12_2E44C(handle, value, scale) == 0) {
        return 0;
    }
    return 0;
}

/* sftim_GetTimeExtClock */
int fn_12_2E490(SfdHandle *handle, int *value, int *scale) {
    int sample;
    int sample_scale;
    int result;

    if (fn_12_2E44C(handle, value, scale) == 0) {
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

/* SFTIM_ChkRegularTime */
int fn_12_2E44C(SfdHandle *handle, int *value, int *scale) {
    int state = handle->playback_state;

    if (state != 4 && state != -4 && state != 6 && state != -6) {
        *value = -1;
        *scale = 1;
        return 0;
    }
    return 1;
}

/* SFD_CmpTime */
int fn_12_2E42C(int lhs_value, int lhs_scale, int rhs_value, int rhs_scale) {
    return fn_12_332DC(lhs_value, lhs_scale, rhs_value, rhs_scale);
}

/* SFTIM_SetTimeFn */
void fn_12_2E41C(SfdHandle *handle, SfdTimeSourceFn callback, int index) {
    handle->timer_state.time_sources[index] = callback;
}

/* SFTIM_Tc2Time */
void fn_12_2E374(SfdTimeCode *timecode, int *value, int *scale) {
    int code = timecode->frame_rate_code;
    int rate = lbl_12_rodata_E10[code];
    SfdTimeCodeFn convert = lbl_12_rodata_E34[code][timecode->drop_frame];

    if (convert == 0) {
        fn_12_24A88(0, 0xFF000221);
        *value = 0;
        *scale = 1;
        return;
    }
    convert(rate, timecode, value, scale);
}

/* sftim_Tc2TimeN */
void fn_12_2E334(int rate, SfdTimeCode *timecode, int *value, int *scale) {
    int frames = (timecode->frames + timecode->frame_offset) * 1000;
    int seconds = timecode->minutes * 60 + timecode->hours * 3600 + timecode->seconds;

    *value = seconds * rate + frames;
    *scale = rate;
}

/* sftim_Tc2Time23N */
void fn_12_2E2DC(int rate, SfdTimeCode *timecode, int *value, int *scale) {
    int minutes = timecode->minutes * 1440000;
    int hours = timecode->hours * 86400000;
    int seconds = timecode->seconds * 24000;
    int frames = (timecode->frames + timecode->frame_offset) * 1000;

    *value = minutes + hours + seconds + frames;
    *scale = 24000;
    *scale = rate;
}

/* sftim_Tc2Time29N */
void fn_12_2E284(int rate, SfdTimeCode *timecode, int *value, int *scale) {
    int minutes = timecode->minutes * 1800000;
    int hours = timecode->hours * 108000000;
    int seconds = timecode->seconds * 30000;
    int frames = (timecode->frames + timecode->frame_offset) * 1000;

    *value = minutes + hours + seconds + frames;
    *scale = 30000;
    *scale = rate;
}

/* sftim_Tc2Time59N */
void fn_12_2E218(int rate, SfdTimeCode *timecode, int *value, int *scale) {
    int minutes = timecode->minutes * 3600000;
    int hours = timecode->hours * 216000000;
    int seconds = timecode->seconds * 60000;
    int frames = (timecode->frames + timecode->frame_offset) * 1000;

    *value = minutes + hours + seconds + frames;
    *scale = 60000;
    *scale = rate;
}

/* sftim_Tc2Time23D */
void fn_12_2E1A0(int rate, SfdTimeCode *timecode, int *value, int *scale) {
    *value = (timecode->hours * 86292 + timecode->minutes * 1438 + timecode->minutes / 10 * 2 +
              timecode->seconds * 24 + (timecode->frames + timecode->frame_offset)) * 1000;
    *scale = rate;
}

/* sftim_Tc2Time29D */
void fn_12_2E128(int rate, SfdTimeCode *timecode, int *value, int *scale) {
    *value = (timecode->hours * 107892 + timecode->minutes * 1798 + timecode->minutes / 10 * 2 +
              timecode->seconds * 30 + (timecode->frames + timecode->frame_offset)) * 1000;
    *scale = rate;
}

/* sftim_Tc2Time59D */
void fn_12_2E0B0(int rate, SfdTimeCode *timecode, int *value, int *scale) {
    *value = (timecode->hours * 215892 + timecode->minutes * 3598 + timecode->minutes / 10 * 2 +
              timecode->seconds * 60 + (timecode->frames + timecode->frame_offset)) * 1000;
    *scale = rate;
}

void SFTIM_GetTimeOneFrmVideo(SfdHandle *handle, int *value, int *scale);

/* SFTIM_Pause */
void fn_12_2DFF0(SfdHandle *handle, int state) {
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

/* SFD_GetFps */
int fn_12_2DF28(SfdHandle *handle, int *frame_rate) {
    int code;

    *frame_rate = -1;
    if (fn_12_24990(handle) != 0) {
        return fn_12_24A88(0, 0xFF00011B);
    }
    code = handle->playback_settings.frame_rate_code;
    if (code == 0) {
        return 0;
    }
    *frame_rate = lbl_12_rodata_E10[code];
    return 0;
}

/* SFTIM_IsGetFrmTime */
int fn_12_2DEF0(SfdHandle *handle, const SfdFrameTime *frame_time) {
    if (frame_time == 0) {
        return 0;
    }
    return fn_12_2DEB0(handle, frame_time->value, frame_time->scale);
}

/* WARNING: compiler-diff device, not original code: retail calls this function; without the pragma
 * -inline auto expands it in fn_12_2DEF0. */
#pragma dont_inline on
/* SFTIM_IsGetFrmTimeTunit */
int fn_12_2DEB0(SfdHandle *handle, int value, int scale) {
    int ready;

    if (handle->conditions_primary[14] != 0) {
        return 1;
    }
    fn_12_2DBD4(handle, value, scale, &ready, handle->conditions_primary[44]);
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
 * carrier callback and the expanded fn_12_2E714, the library pointer is in r27 and not in r31 (45 words).
 * A plain call of fn_12_2E714 with neither gives retail's instructions with only the registers different. */
#pragma opt_common_subs off
/* sftim_IsGetFrmTime */
void fn_12_2DBD4(SfdHandle *handle, int value, int scale, int *ready, int adjustment) {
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
        fn_12_24970(&token);
        callback.value = sftim_ReadTimeFn(handle->timer_state.time_sources, fn_12_2D73C(handle, 15));
        if (callback.value == 0) {
            callback.value = fn_12_2E6AC;
        }
        callback.value(handle, &clock_value, &clock_scale);
        fn_12_24950(&token);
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
        } else if (fn_12_332DC(value, scale, handle->timer_state.frame_clock, library->source) != 0) {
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

/* SFTIM_IsVideoTerm */
int fn_12_2DABC(SfdHandle *handle) {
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
    fn_12_2E714(handle, &value, &scale);
    end_value += (end_scale * 2000) / 59940;
    if (fn_12_332DC(end_value, end_scale, value, scale) != 0) {
        return 1;
    }
    return 0;
}

/* SFTIM_GetSpeed */
int fn_12_2DAB4(SfdHandle *handle) {
    return handle->timer_state.speed;
}
