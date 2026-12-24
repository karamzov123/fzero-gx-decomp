#include "sofdec/sfd_handle.h"

/* sfd_see.c (CRI SFD): the byte rate that a seek uses. The library is compiled with deferred inlining, so
 * this file is in the opposite order of the retail code. */

extern int SFCON_IsEndcodeSkip(SfdHandle *handle); /* SFCON_IsEndcodeSkip */
extern int SFHDS_GetMuxVerNum(SfdHandle *handle);
extern int UTY_MulDiv(int value, int multiplier, int divisor);

void SFSEE_InitHn(SfdSeekState *state) {
    state->work = 0;
    state->request.cleared_word = 0;
    state->request.position = -3;
    state->request.position_scale = 1;
}

void SFSEE_FixAvPlay(SfdHandle *handle, int video_enabled, int audio_enabled) {
    SfdSeeWork *work = handle->seek_state.work;

    if (work == 0) {
        return;
    }
    if (work->timing.video_enabled < 0) {
        work->timing.video_enabled = video_enabled;
    }
    if (work->timing.audio_enabled < 0) {
        work->timing.audio_enabled = audio_enabled;
    }
}

void sfsee_ExecHeadAnaly(SfdHandle *handle);
static void sfsee_UpdateByteRate(SfdHandle *handle);

static int sfsee_GetInputEndPosition(SfdHandle *handle) {
    SfdTransportState *transports = handle->transports;
    SfdTransportState *output = &transports[handle->buffers[transports[0].output_buffer].output_transport];
    int position = output->end_position;

    if (position >= 0) {
        return position;
    }
    return -1;
}

static void sfsee_ExecEstimate(SfdHandle *handle, SfdSeekState *seek) {
    int changed;
    int position;
    int end;
    SfdSeeWork *work;
    SfdTimeUnit *time;
    SfdSeekRequest *request;

    work = seek->work;
    request = &seek->request;
    if (SFCON_IsEndcodeSkip(handle) != 0) {
        return;
    }
    changed = 0;
    if (work->timing.discovered_file_size <= 0) {
        if (request->position == -3) {
            position = 0;
        } else {
            position = work->timing.seek_position;
        }
        if (position >= 0) {
            end = sfsee_GetInputEndPosition(handle);
            if (end != -1) {
                work->timing.discovered_file_size = position + end;
                changed = 1;
            }
        }
    }
    if (work->timing.discovered_time_value <= 0) {
        time = &handle->timer_state.stream_time;
        if (time->value > 0) {
            work->timing.discovered_time_value = time->value;
            changed = 1;
            work->timing.discovered_time_scale = time->scale;
        }
    }
    if (changed != 0) {
        sfsee_UpdateByteRate(handle);
    }
}

void SFSEE_ExecServer(SfdHandle *handle) {
    SfdSeekState *seek = &handle->seek_state;

    if (seek->work == 0) {
        return;
    }
    sfsee_ExecHeadAnaly(handle);
    sfsee_ExecEstimate(handle, seek);
}

void sfsee_ExecHeadAnaly(SfdHandle *handle) {
    SfdSeeWork *work = handle->seek_state.work;
    int audio_ready;
    int video_ready;
    int system_ready;
    int pending;
    int byte_rate;
    int fixed_flag;
    int file_size;
    int duration;

    if (work->analyzed != 0) {
        return;
    }
    if (SFTRN_IsSetup(handle, 3) != 0 && SFSET_GetCond(handle, 6) == 1) {
        audio_ready = 1;
        if (work->audio.active == 0) {
            pending = 1;
        } else {
            pending = 0;
        }
    } else {
        audio_ready = 0;
        pending = 0;
    }
    if (pending != 0) {
        return;
    }
    if (SFTRN_IsSetup(handle, 2) != 0 && SFSET_GetCond(handle, 5) == 1) {
        video_ready = 1;
        if (work->video.active == 0) {
            pending = 1;
        } else {
            pending = 0;
        }
    } else {
        video_ready = 0;
        pending = 0;
    }
    if (pending != 0) {
        return;
    }
    system_ready = SFTRN_IsSetup(handle, 1) != 0;
    if (system_ready != 0) {
        work->system.active = 1;
        if (work->header.processed != 0 && work->header.byte_rate > 0) {
            file_size = work->timing.file_size;
            duration = work->header.maximum_video_length;
            if (file_size > 0 && duration > 0) {
                byte_rate = UTY_MulDiv(file_size, 1000, duration);
            } else {
                byte_rate = work->header.byte_rate;
            }
        } else if (work->header.processed != 0 && SFHDS_GetMuxVerNum(handle) < 108) {
            byte_rate = (work->system.byte_rate * 2048) / 2018;
        } else {
            byte_rate = work->system.byte_rate;
        }
        fixed_flag = work->system.fixed_flag;
    } else if (video_ready != 0) {
        byte_rate = work->video.byte_rate;
        fixed_flag = work->video.fixed_flag;
    } else if (audio_ready != 0) {
        byte_rate = work->audio.byte_rate;
        fixed_flag = work->audio.fixed_flag;
    } else {
        return;
    }
    work->byte_rate = byte_rate;
    work->fixed_flag = fixed_flag;
    work->analyzed = 1;
    sfsee_UpdateByteRate(handle);
}

static void sfsee_UpdateByteRate(SfdHandle *handle) {
    SfdSeeWork *work = handle->seek_state.work;
    SfdSeeTiming *timing = &work->timing;
    int file_size;
    int time_value;
    int time_scale;

    if (timing->requested_byte_rate > 0) {
        timing->byte_rate = timing->requested_byte_rate;
        return;
    }
    file_size = timing->file_size;
    time_value = timing->total_time_value;
    time_scale = timing->total_time_scale;
    if (file_size > 0 && time_value > 0) {
        timing->byte_rate = UTY_MulDiv(file_size, time_scale, time_value);
        return;
    }
    if (work->byte_rate > 0) {
        timing->byte_rate = work->byte_rate;
        return;
    }
    if (file_size <= 0) {
        file_size = timing->discovered_file_size;
    }
    if (time_value <= 0) {
        time_value = timing->discovered_time_value;
        time_scale = timing->discovered_time_scale;
    }
    if (file_size > 0 && time_value > 0) {
        timing->byte_rate = UTY_MulDiv(file_size, time_scale, time_value);
    } else {
        SfdSeeWork *fallback = handle->seek_state.work;

        timing->byte_rate = fallback->byte_rate;
    }
}
