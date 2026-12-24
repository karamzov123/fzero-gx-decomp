#include "sofdec/sfd_tim.h"
#include "sofdec/sfd_handle.h"

/* sfd_tim.c (CRI SFD): playback time. The library is compiled with deferred inlining, so this file is in
 * the opposite order of the retail code. */

typedef void (*SfdTimeCodeFn)(s32 rate, SfdTimeCode *timecode, s32 *value, s32 *scale);

typedef struct SfdFrameTime {
    u8 width_to_picture_type[0x14];
    s32 value;
    s32 scale;
} SfdFrameTime;

extern unsigned int UTY_MulDiv(int multiplicand, int multiplier, int divisor);
extern int UTY_CmpTime(int lhs_value, int lhs_scale, int rhs_value, int rhs_scale); /* UTY_CmpTime */

void sftim_Tc2Time59D(s32 rate, SfdTimeCode *timecode, s32 *value, s32 *scale);
void sftim_Tc2Time29D(s32 rate, SfdTimeCode *timecode, s32 *value, s32 *scale);
void sftim_Tc2Time23D(s32 rate, SfdTimeCode *timecode, s32 *value, s32 *scale);
void sftim_Tc2Time59N(s32 rate, SfdTimeCode *timecode, s32 *value, s32 *scale);
void sftim_Tc2Time29N(s32 rate, SfdTimeCode *timecode, s32 *value, s32 *scale);
void sftim_Tc2Time23N(s32 rate, SfdTimeCode *timecode, s32 *value, s32 *scale);
void sftim_Tc2TimeN(s32 rate, SfdTimeCode *timecode, s32 *value, s32 *scale);
s32 SFD_CmpTime(s32 lhs_value, s32 lhs_scale, s32 rhs_value, s32 rhs_scale);
s32 SFTIM_ChkRegularTime(SfdHandle *handle, s32 *value, s32 *scale);
s32 sftim_GetTimeExtClock(SfdHandle *handle, s32 *value, s32 *scale);
s32 sftim_GetTimeUfrm(SfdHandle *handle, s32 *value, s32 *scale);
s32 sftim_GetTimeVsync(SfdHandle *handle, s32 *value, s32 *scale);
s32 sftim_GetTimeNone(SfdHandle *handle, s32 *value, s32 *scale);
s32 SFTIM_GetTime(SfdHandle *handle, s32 *value, s32 *scale);
s32 SFTIM_GetTimeSub(SfdHandle *handle, s32 *value, s32 *scale);
s32 SFTIM_IsGetFrmTimeTunit(SfdHandle *handle, s32 value, s32 scale);
void sftim_IsGetFrmTime(SfdHandle *handle, s32 value, s32 scale, s32 *ready, s32 adjustment);
void SFTIM_InitTtu(SfdTimeUnit *unit, s32 value);

const s32 SFTIM_prate[9] = { /* SFTIM_prate */
    1, 23976, 24000, 25000, 29970, 30000, 50000, 59940, 60000
};
const SfdTimeCodeFn sftim_tc2time[9][2] = { /* sftim_tc2time */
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

s32 sftim_as_pts; /* sftim_as_pts */
s32 sftim_a_sample; /* sftim_a_sample */
s32 sftim_v_time; /* sftim_v_time */
s32 sftim_v_sample; /* sftim_v_sample */

void SFTIM_Init(SfdTimerLibraryWork *work, s32 vsync_frequency) {
    work->vsync_count = 0;
    work->cleared_word = 0;
    work->vsync_frequency = vsync_frequency;
}

void SFTIM_Finish(SfdTimerLibraryWork *work) {
}

void SFTIM_InitHn(SfdHandle *handle, SfdTimerState *state) {
    s32 i;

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
    SFTIM_InitTtu(&state->output_start_time, 0x7FFFFFFF);
    state->start_time_value = 0;
    state->start_time_scale = 0;
    state->scr_base = -1;
    state->audio_start_pts = -1;
    state->concat_fields[0] = 0;
    state->concat_fields[1] = 0;
    state->concat_fields[2] = 0;
    for (i = 0; i < 32; i++) {
        state->concat_times[i] = 0;
    }
    state->total_sample_rate = 1;
    state->total_fields[0] = 0;
    state->total_fields[1] = 0;
    state->total_fields[2] = 0;
    for (i = 0; i < 32; i++) {
        state->total_samples[i] = 0;
    }
    state->video_end_value = -5;
    state->video_end_scale = 1;
    state->max_frame_time_value = -5;
    state->max_frame_time_scale = 1;
    state->current_time_value = -5;
    state->current_time_scale = 1;
    state->interval_last = -5;
    state->interval_estimate = 0x7FFFFFFF;
    state->interval_max = 0;
    state->interval_min = 0x7FFFFFFF;
    state->cleared_word_after_interval_min = 0;
    state->video_clock_sample = 0;
    state->speed = 1000;
    state->force_startable = 0;
    state->cleared_word_after_force_startable = 0;
    state->unread_one = 1;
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
void SFTIM_InitTtu(SfdTimeUnit *unit, s32 value) {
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

void SFTIM_UpdateItime(SfdTimerState *state, s32 time) {
    s32 delta;
    s32 estimate;
    s32 step;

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

s32 SFTIM_GetNextItime(SfdTimerState *state, s32 time) {
    s32 last = state->interval_last;
    s32 minimum = last + state->interval_estimate;
    s32 maximum = last + state->interval_max;
    s32 result;

    if (time < minimum) {
        result = minimum;
    } else if (time < maximum) {
        result = maximum;
    } else {
        result = 0x7FFFFFFF;
    }
    return result;
}

static s32 sftim_IsClockOn(SfdHandle *handle) {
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

static s32 sftim_IsFrameClockOn(SfdHandle *handle) {
    if (handle->timer_state.frame_clock == -1) {
        return 0;
    }
    if (handle->requested_state != 4) {
        return 0;
    }
    return 1;
}

static s32 sftim_CallTimeFn(SfdHandle *handle, s32 *value, s32 *scale) {
    SfdTimerState *timer = &handle->timer_state;
    SfdTimeSourceFn get_time;
    int token;
    s32 source;
    s32 result;

    SFLIB_LockCs(&token);
    source = SFSET_GetCond(handle, 15);
    get_time = timer->time_sources[source];
    if (get_time == 0) {
        get_time = sftim_GetTimeNone;
    }
    result = get_time(handle, value, scale);
    SFLIB_UnlockCs(&token);
    return result;
}

static void sftim_VbInHn(SfdHandle *handle) {
    s32 value;
    s32 scale;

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
    SfdHandle **handles = SFLIB_libwork.handles;
    s32 i;
    SfdHandle *handle;

    SFLIB_libwork.timer_work.vsync_count++;
    for (i = 0; i < 8; i++) {
        handle = handles[i];
        if (handle != 0) {
            sftim_VbInHn(handle);
        }
    }
}

static s32 sftim_CheckStagnant(SfdHandle *handle) {
    SfdTimerState *timer = &handle->timer_state;
    SfdTimerLibraryWork *library;
    s32 threshold;
    s32 elapsed;
    s32 scale;

    if (SFSET_GetCond(handle, 6) == 0) {
        return 0;
    }
    threshold = SFSET_GetCond(handle, 0x33);
    if (threshold == 0) {
        return 0;
    }
    library = &SFLIB_libwork.timer_work;
    if (SFSET_GetCond(handle, 0x47) == 1) {
        elapsed = timer->video_clock_sample - timer->previous_clock_sample;
        scale = library->vsync_frequency;
    } else {
        elapsed = timer->current_clock_sample - timer->previous_clock_sample;
        scale = timer->clock_sample_scale;
    }
    if (elapsed / scale > threshold) {
        return 1;
    }
    return 0;
}

s32 SFTIM_IsStagnant(SfdHandle *handle) {
    if (sftim_CheckStagnant(handle) != 0) {
        SFLIB_SetErr(handle, 0xFF000222);
        return 1;
    }
    return 0;
}

s32 SFTIM_GetAudioStartSample(SfdTimerState *state, s32 sample_rate) {
    s32 sample;

    if (state->audio_start_pts < 0) {
        return -1;
    }
    sample = UTY_MulDiv(state->audio_start_pts, sample_rate, 22500);
    sftim_as_pts = state->audio_start_pts;
    sftim_a_sample = sample;
    return sample;
}

s32 SFTIM_GetVideoStartSample(SfdTimerState *state, s32 sample_rate, s32 *active) {
    s32 value;
    s32 scale;
    s32 sample;

    *active = state->output_start_time.active;
    if (*active != 0) {
        value = state->output_start_time.value;
        scale = state->output_start_time.scale;
    } else if (state->video_start_time.value >= 0) {
        value = state->video_start_time.value;
        scale = state->video_start_time.scale;
    } else {
        return -1;
    }
    sample = UTY_MulDiv(value, sample_rate, scale);
    sftim_v_time = value;
    sftim_v_sample = sample;
    return sample;
}

void SFTIM_SetStartTime(SfdTimerState *state, s32 value, s32 scale) {
    state->start_time_value = value;
    state->start_time_scale = scale;
}

s32 SFD_GetTime(SfdHandle *handle, s32 *value, s32 *scale) {
    if (SFLIB_CheckHn(handle) != 0) {
        return SFLIB_SetErr(0, 0xFF000121);
    }
    return SFTIM_GetTimeSub(handle, value, scale);
}

s32 SFTIM_GetTimeSub(SfdHandle *handle, s32 *value, s32 *scale) {
    SfdTimerState *timer = &handle->timer_state;
    SfdTimeUnit *output_start = &timer->output_start_time;
    s32 result;

    result = SFTIM_GetTime(handle, value, scale);
    if (*scale == 1) {
        return result;
    }
    if (*scale == timer->start_time_scale) {
        *value += timer->start_time_value;
    } else if (output_start->active != 0) {
        *value += UTY_MulDiv(output_start->value, *scale, output_start->scale);
    }
    return result;
}

s32 SFTIM_GetTime(SfdHandle *handle, s32 *value, s32 *scale) {
    SfdTimerState *timer = &handle->timer_state;
    s32 result;

    if (timer->current_time_value == -5) {
        result = sftim_CallTimeFn(handle, value, scale);
    } else {
        *value = timer->current_time_value;
        *scale = timer->current_time_scale;
        result = 0;
    }
    return result;
}

s32 sftim_GetTimeNone(SfdHandle *handle, s32 *value, s32 *scale) {
    if (SFTIM_ChkRegularTime(handle, value, scale) == 0) {
        return 0;
    }
    *value = -2;
    *scale = 1;
    return 0;
}

s32 sftim_GetTimeVsync(SfdHandle *handle, s32 *value, s32 *scale) {
    if (SFTIM_ChkRegularTime(handle, value, scale) == 0) {
        return 0;
    }
    *value = handle->timer_state.video_clock_sample;
    *scale = SFLIB_libwork.timer_work.vsync_frequency;
    return 0;
}

s32 sftim_GetTimeUfrm(SfdHandle *handle, s32 *value, s32 *scale) {
    if (SFTIM_ChkRegularTime(handle, value, scale) == 0) {
        return 0;
    }
    return 0;
}

s32 sftim_GetTimeExtClock(SfdHandle *handle, s32 *value, s32 *scale) {
    s32 sample;
    s32 sample_scale;
    s32 result;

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

s32 SFTIM_ChkRegularTime(SfdHandle *handle, s32 *value, s32 *scale) {
    s32 state = handle->playback_state;

    if (state != 4 && state != -4 && state != 6 && state != -6) {
        *value = -1;
        *scale = 1;
        return 0;
    }
    return 1;
}

s32 SFD_CmpTime(s32 lhs_value, s32 lhs_scale, s32 rhs_value, s32 rhs_scale) {
    return UTY_CmpTime(lhs_value, lhs_scale, rhs_value, rhs_scale);
}

void SFTIM_SetTimeFn(SfdHandle *handle, SfdTimeSourceFn callback, s32 index) {
    handle->timer_state.time_sources[index] = callback;
}

void SFTIM_Tc2Time(SfdTimeCode *timecode, s32 *value, s32 *scale) {
    s32 code = timecode->frame_rate_code;
    s32 rate = SFTIM_prate[code];
    SfdTimeCodeFn convert = sftim_tc2time[code][timecode->drop_frame];

    if (convert == 0) {
        SFLIB_SetErr(0, 0xFF000221);
        *value = 0;
        *scale = 1;
        return;
    }
    convert(rate, timecode, value, scale);
}

void sftim_Tc2TimeN(s32 rate, SfdTimeCode *timecode, s32 *value, s32 *scale) {
    s32 frames = (timecode->frames + timecode->frame_offset) * 1000;
    s32 seconds = timecode->minutes * 60 + timecode->hours * 3600 + timecode->seconds;

    *value = seconds * rate + frames;
    *scale = rate;
}

void sftim_Tc2Time23N(s32 rate, SfdTimeCode *timecode, s32 *value, s32 *scale) {
    s32 minutes = timecode->minutes * 1440000;
    s32 hours = timecode->hours * 86400000;
    s32 seconds = timecode->seconds * 24000;
    s32 frames = (timecode->frames + timecode->frame_offset) * 1000;

    *value = minutes + hours + seconds + frames;
    *scale = 24000;
    *scale = rate;
}

void sftim_Tc2Time29N(s32 rate, SfdTimeCode *timecode, s32 *value, s32 *scale) {
    s32 minutes = timecode->minutes * 1800000;
    s32 hours = timecode->hours * 108000000;
    s32 seconds = timecode->seconds * 30000;
    s32 frames = (timecode->frames + timecode->frame_offset) * 1000;

    *value = minutes + hours + seconds + frames;
    *scale = 30000;
    *scale = rate;
}

void sftim_Tc2Time59N(s32 rate, SfdTimeCode *timecode, s32 *value, s32 *scale) {
    s32 minutes = timecode->minutes * 3600000;
    s32 hours = timecode->hours * 216000000;
    s32 seconds = timecode->seconds * 60000;
    s32 frames = (timecode->frames + timecode->frame_offset) * 1000;

    *value = minutes + hours + seconds + frames;
    *scale = 60000;
    *scale = rate;
}

void sftim_Tc2Time23D(s32 rate, SfdTimeCode *timecode, s32 *value, s32 *scale) {
    *value = (timecode->hours * 86292 + timecode->minutes * 1438 + timecode->minutes / 10 * 2 +
              timecode->seconds * 24 + (timecode->frames + timecode->frame_offset)) * 1000;
    *scale = rate;
}

void sftim_Tc2Time29D(s32 rate, SfdTimeCode *timecode, s32 *value, s32 *scale) {
    *value = (timecode->hours * 107892 + timecode->minutes * 1798 + timecode->minutes / 10 * 2 +
              timecode->seconds * 30 + (timecode->frames + timecode->frame_offset)) * 1000;
    *scale = rate;
}

void sftim_Tc2Time59D(s32 rate, SfdTimeCode *timecode, s32 *value, s32 *scale) {
    *value = (timecode->hours * 215892 + timecode->minutes * 3598 + timecode->minutes / 10 * 2 +
              timecode->seconds * 60 + (timecode->frames + timecode->frame_offset)) * 1000;
    *scale = rate;
}

void SFTIM_GetTimeOneFrmVideo(SfdHandle *handle, s32 *value, s32 *scale);

void SFTIM_Pause(SfdHandle *handle, s32 state) {
    s32 value;
    s32 scale;
    s32 increment;

    switch (state) {
    case 0:
    case 1:
        break;
    case 2:
        SFTIM_GetTimeOneFrmVideo(handle, &value, &scale);
        increment = UTY_MulDiv(SFLIB_libwork.timer_work.vsync_frequency, value, scale);
        handle->timer_state.video_clock_sample += increment;
        handle->timer_state.frame_clock += increment;
        increment = UTY_MulDiv(handle->timer_state.clock_sample_scale, value, scale);
        handle->timer_state.current_clock_sample += increment;
        break;
    }
}

void SFTIM_GetTimeOneFrmVideo(SfdHandle *handle, s32 *value, s32 *scale) {
    s32 code = handle->playback_settings.frame_rate_code;

    if (code == 0) {
        *value = 0;
        *scale = 29970;
    } else {
        *value = 1000;
        *scale = SFTIM_prate[code];
    }
}

s32 SFD_GetFps(SfdHandle *handle, s32 *frame_rate) {
    s32 code;

    *frame_rate = -1;
    if (SFLIB_CheckHn(handle) != 0) {
        return SFLIB_SetErr(0, 0xFF00011B);
    }
    code = handle->playback_settings.frame_rate_code;
    if (code == 0) {
        return 0;
    }
    *frame_rate = SFTIM_prate[code];
    return 0;
}

s32 SFTIM_IsGetFrmTime(SfdHandle *handle, const SfdFrameTime *frame_time) {
    if (frame_time == 0) {
        return 0;
    }
    return SFTIM_IsGetFrmTimeTunit(handle, frame_time->value, frame_time->scale);
}

s32 SFTIM_IsGetFrmTimeTunit(SfdHandle *handle, s32 value, s32 scale) {
    s32 ready;

    if (handle->conditions[14] != 0) {
        return 1;
    }
    sftim_IsGetFrmTime(handle, value, scale, &ready, handle->conditions[44]);
    return ready;
}

static s32 sftim_IsNtscFilm(SfdHandle *handle);
static void sftim_JudgeFrmTime(SfdHandle *handle, float target_time, float current_time, s32 *ready);

void sftim_IsGetFrmTime(SfdHandle *handle, s32 value, s32 scale, s32 *ready, s32 adjustment) {
    SfdTimerLibraryWork *library;
    SfdTimerState *timer = &handle->timer_state;
    s32 clock_value;
    s32 clock_scale;
    s32 frame_clock;
    s32 clock_rate;
    float target_time;
    float current_time;

    library = &SFLIB_libwork.timer_work;
    SFTIM_GetTime(handle, &clock_value, &clock_scale);
    if (clock_scale == 1) {
        if (clock_value == -2) {
            *ready = 1;
        } else if (timer->frame_clock < 0) {
            timer->frame_clock = 0;
            *ready = 1;
        } else {
            frame_clock = timer->frame_clock;
            if (SFD_CmpTime(value, scale, frame_clock, library->vsync_frequency) != 0) {
                *ready = 1;
            } else {
                *ready = 0;
            }
        }
        return;
    }
    clock_rate = library->vsync_frequency;
    clock_value += (clock_scale * adjustment) / clock_rate;
    target_time = 10000.0f * (float)value / (float)scale;
    current_time = 10000.0f * (float)clock_value / (float)clock_scale;
    if (handle->conditions[15] != 1) {
        sftim_JudgeFrmTime(handle, target_time, current_time, ready);
    } else if (target_time <= current_time) {
        *ready = 1;
    } else {
        *ready = 0;
    }
}

static void sftim_JudgeFrmTime(SfdHandle *handle, float target_time, float current_time, s32 *ready) {
    SfdTimerState *timer = &handle->timer_state;
    float tolerance;
    s32 repeat_count;

    tolerance = handle->conditions[46];
    if (current_time + tolerance < target_time) {
        *ready = 0;
    } else if (current_time - tolerance >= target_time) {
        *ready = 1;
        if (timer->last_frame_time != target_time && timer->previous_frame_time != target_time) {
            timer->previous_frame_time = target_time;
            timer->frame_time_repeat_count++;
        }
    } else {
        repeat_count = timer->frame_time_repeat_count;
        if (repeat_count <= (sftim_IsNtscFilm(handle) != 0)) {
            *ready = timer->previous_frame_ready;
        } else if (current_time < target_time) {
            *ready = 0;
        } else {
            *ready = 1;
        }
        timer->frame_time_repeat_count = 0;
        timer->previous_frame_ready = *ready;
        timer->last_frame_time = target_time;
    }
}

static s32 sftim_IsNtscFilm(SfdHandle *handle) {
    return SFLIB_libwork.timer_work.vsync_frequency == 59940 && handle->playback_settings.frame_rate_code <= 2 &&
           handle->timer_state.speed == 1000;
}

s32 SFTIM_IsVideoTerm(SfdHandle *handle) {
    s32 end_value = handle->timer_state.video_end_value;
    s32 end_scale = handle->timer_state.video_end_scale;
    s32 value;
    s32 scale;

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

s32 SFTIM_GetSpeed(SfdHandle *handle) {
    return handle->timer_state.speed;
}
