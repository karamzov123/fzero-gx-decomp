#include "sofdec/sfd_handle.h"

/* sfd_ply.c (CRI SFD): the player state machine. The library is compiled with deferred inlining, so
 * this file is in the opposite order of the retail code. */

typedef void (*SfdPictureCountFn)(SfdHandle *handle, int picture_type, SfdPlaybackRuntime *runtime);

extern unsigned int UTY_MulDiv(int multiplicand, int multiplier, int divisor);
extern void SFTMR_AddTsum(SfdTimerSummary *summary, long long elapsed);
extern int SFBUF_RingGetDataSiz(SfdHandle *handle, int buffer);                          /* SFBUF_RingGetDataSiz */
extern int SFBUF_GetWTot(SfdHandle *handle, int buffer);                          /* SFBUF_GetWTot */
extern int SFBUF_GetRTot(SfdHandle *handle, int buffer);                          /* SFBUF_GetRTot */
extern int SFBUF_SetSupplySj(SfdHandle *handle, SfdBufferSupply *supply);             /* SFBUF_SetSupplySj */
extern void SFBUF_DestroySj(SfdHandle *handle);                                     /* SFBUF_DestroySj */
extern int SFBUF_InitHn(SfdHandle *handle, SfdBufferState *buffers, SfdBufferCreateConfig *create); /* SFBUF_InitHn */
extern void sfhds_ResetHeaderState(SfdHeaderState *state);                                 /* SFHDS_FinishFhd */
extern void sfhds_ClearHeaderState(SfdHeaderState *state);                                 /* SFHDS_InitFhd */
extern int SFPL2_Standby(SfdHandle *handle);                                      /* SFPL2_Standby */
extern int SFPL2_Pause(SfdHandle *handle, int paused);                          /* SFPL2_Pause */
extern void SFSEE_ExecServer(SfdHandle *handle);                                     /* SFSEE_ExecServer */
extern void SFSEE_FixAvPlay(SfdHandle *handle, int video, int audio);               /* SFSEE_FixAvPlay */
extern void SFSEE_InitHn(SfdSeekState *state);                                   /* SFSEE_InitHn */
extern int SFD_CmpTime(int lhs_value, int lhs_scale, int rhs_value, int rhs_scale); /* SFD_CmpTime */
extern s32 SFTIM_GetTime(SfdHandle *handle, s32 *value, s32 *scale);              /* SFTIM_GetTime */
extern s32 SFTIM_GetTimeSub(SfdHandle *handle, s32 *value, s32 *scale);              /* SFTIM_GetTimeSub */
extern s32 SFTIM_IsStagnant(SfdHandle *handle);                                      /* SFTIM_IsStagnant */
extern void SFTIM_VbIn(void);                                                  /* SFTIM_VbIn */
extern void SFTIM_InitHn(SfdHandle *handle, SfdTimerState *state);               /* SFTIM_InitHn */
extern int SFTRN_InitHn(SfdHandle *handle, SfdTransportState *transports, SfdBufferCreateConfig *create, const void *setup); /* SFTRN_InitHn */
extern void SFD_ResetTimerSummary(SfdTimerSummary *summary);                              /* SFTMR_InitTsum */
extern int UTY_CmpTime(int lhs_value, int lhs_scale, int rhs_value, int rhs_scale); /* UTY_CmpTime */
extern void UTY_MemsetD(u32 *destination, u32 value, u32 count);                /* UTY_MemsetDword */
extern s64 UTY_TmrGetTick(void);                                                   /* UTY_GetTmr */
extern void *MEM_Copy(void *destination, const void *source, u32 size);       /* MEM_Copy */

const u32 lbl_12_rodata_C78[102] = { /* SFPLY_cond_dfl */
    1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 1, 1, 0, 1, 0, 1, 0xFFFFFFFD, 1, 0xFFFFFFFC, 1, 0, 3,
    0x1000, 0, 1, 60, 1, 0xFFFFFFFF, 0xFFFFFFFF, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0xFFFF8AD0, 0xFFFFC950,
    8000, 59940, 4000, 4000, 0x29, 0, 0, 0, 0, 5, 0, 5, 0x022291E0, 0, 0, 0, 0x7FFFFFFF, 0, 0, 1,
    10, 0x412B, 200000, 0xFFFFBED5, 0xFFFFBED5, 1, 0x104AC, 0x20958, 0x7D000, 1, 1, 0x5A5A5A5A
};

int sfply_IsBpaOn(SfdHandle *handle);
int sfply_StatPlay(SfdHandle *handle);
int sfply_StatPrep(SfdHandle *handle);
void sfply_ExecOne(SfdHandle *handle);
SfdHandle *sfply_InitHn(SfdCreateConfig *create, const void *setup);

void SFPLY_Init(void) {
    if (lbl_12_rodata_C78[73] != 0x5A5A5A5A) {
        sflib_RecordError(0, 0xFF000201);
    }
}

void SFD_VbIn(void) {
    SFTIM_VbIn();
}

int SFD_IsHnSvrWait(SfdHandle *handle) {
    if ((u32)(handle->playback_state - 1) > 3) {
        return 1;
    }
    return handle->server_request == 0;
}

int SFD_IsSvrWait(void) {
    SfdHandle **handles = lbl_12_bss_7C64.handles;
    int i;
    SfdHandle *handle;
    int waiting;

    for (i = 0; i < 8; i++) {
        handle = *handles;
        if (handle != 0) {
            if ((u32)(handle->playback_state - 1) > 3) {
                waiting = 1;
            } else if (handle->server_request != 0) {
                waiting = 0;
            } else {
                waiting = 1;
            }
            if (waiting == 0) {
                return 0;
            }
        }
        handles++;
    }
    return 1;
}

int SFD_ExecOne(SfdHandle *handle) {
    if (sflib_CheckHandle(handle) != 0) {
        return sflib_RecordError(0, 0xFF000138);
    }
    handle->server_request = 1;
    sfply_ExecOne(handle);
    return 0;
}

static int sfply_IsTermAll(SfdHandle *handle) {
    int video_terminated;
    int audio_terminated;
    int terminated;

    if (handle->conditions_primary[6] == 0 && handle->conditions_primary[5] == 0) {
        return 1;
    }
    terminated = 0;
    video_terminated = SFTRN_GetTermFlg(handle, 6);
    audio_terminated = SFTRN_GetTermFlg(handle, 7);
    switch (SFSET_GetCond(handle, 0x19)) {
    case 1:
        terminated = audio_terminated;
        break;
    case 2:
        terminated = video_terminated;
        break;
    case 3:
        terminated = audio_terminated | video_terminated;
        break;
    case 0:
        terminated = audio_terminated & video_terminated;
        break;
    }
    return terminated;
}

static int sfply_IsStartable(SfdHandle *handle) {
    if (handle->conditions_primary[14] == 0) {
        return 1;
    }
    if (handle->conditions_primary[5] == 0) {
        return 1;
    }
    if (handle->timer_state.field_26C != 0) {
        return 1;
    }
    if (handle->timer_state.frame_clock >= handle->conditions_primary[45]) {
        return 1;
    }
    if (sfply_IsTermAll(handle) != 0) {
        return 1;
    }
    return 0;
}

static int sfply_StatStby(SfdHandle *handle, int state) {
    switch (handle->requested_state) {
    case 2:
        state = 2;
        break;
    case 3:
        state = 3;
        break;
    case 4:
    case 6:
        if (sfply_IsStartable(handle) != 0) {
            SFTRN_CallTrtTrif(handle, 7, 6, 0, 0);
            state = 4;
        }
        break;
    }
    return state;
}

void sfply_ExecOne(SfdHandle *handle) {
    int state;
    u64 start;

    state = handle->playback_state;
    if ((u32)(state - 1) > 3) {
        return;
    }
    if (handle->server_request == 0) {
        return;
    }
    handle->server_request = 0;
    start = UTY_TmrGetTick();
    if ((u32)(state - 2) <= 1 || state == 4) {
        SFTRN_CallTrSetup(handle, 2);
        SFSEE_ExecServer(handle);
    }

    state = handle->playback_state;
    switch (state) {
    case 0:
        break;
    case 1:
        switch (handle->requested_state) {
        case 2:
        case 3:
        case 4:
        case 6:
            state = 2;
            break;
        }
        break;
    case 2:
        state = sfply_StatPrep(handle);
        break;
    case 3:
        state = sfply_StatStby(handle, state);
        break;
    case 4:
        state = sfply_StatPlay(handle);
        break;
    case 5:
        state = handle->playback_state;
        break;
    case 6:
        state = handle->playback_state;
        break;
    }
    handle->playback_state = state;
    SFTMR_AddTsum(&handle->timer_summaries[5], UTY_TmrGetTick() - start);
}

static int sfply_IsPrepared(SfdHandle *handle) {
    int audio_ready;
    int prepared;
    int terminated;
    int video_ready;

    if (SFSET_GetCond(handle, 5) == 0) {
        video_ready = 1;
    } else {
        prepared = SFTRN_GetPrepFlg(handle, 6);
        terminated = SFTRN_GetTermFlg(handle, 6);
        video_ready = prepared | terminated;
    }
    if (SFSET_GetCond(handle, 6) == 0) {
        audio_ready = 1;
    } else {
        prepared = SFTRN_GetPrepFlg(handle, 7);
        terminated = SFTRN_GetTermFlg(handle, 7);
        audio_ready = prepared | terminated;
    }
    if (video_ready == 0 || audio_ready == 0) {
        return 0;
    }
    return 1;
}

int sfply_StatPrep(SfdHandle *handle) {
    int mode;
    int request;
    int selector;
    int state;

    state = handle->playback_state;
    request = handle->requested_state;
    if (sfply_IsPrepared(handle) == 0) {
        return state;
    }

    if (handle->conditions_primary[5] == 1 && SFBUF_GetWTot(handle, 1) == 0 && SFBUF_GetRTot(handle, 1) == 0) {
        handle->conditions_primary[5] = 0;
    }
    if (handle->conditions_primary[6] == 1 && SFBUF_GetWTot(handle, 2) == 0 && SFBUF_GetRTot(handle, 2) == 0) {
        handle->conditions_primary[6] = 0;
    }
    SFSEE_FixAvPlay(handle, handle->conditions_primary[5], handle->conditions_primary[6]);
    if (handle->conditions_primary[6] == 0 && handle->conditions_primary[15] == 2) {
        SFSET_SetCond(handle, 0x0F, 1);
    }
    if (handle->conditions_primary[5] == 0 && handle->conditions_primary[15] == 1) {
        SFSET_SetCond(handle, 0x0F, 2);
    }

    selector = 0;
    if (handle->conditions_primary[6] == 1) {
        selector |= 1;
    }
    if (handle->conditions_primary[5] == 1) {
        selector |= 2;
    }
    switch (selector) {
    case 1:
        mode = 1;
        break;
    case 2:
        mode = 2;
        break;
    case 3:
        mode = SFSET_GetCond(handle, 0x19);
        break;
    default:
        mode = 3;
        break;
    }
    SFSET_SetCond(handle, 0x19, mode);

    switch (request) {
    case 2:
        state = 2;
        break;
    case 3:
        state = 3;
        break;
    case 4:
    case 6:
        if (sfply_IsStartable(handle) != 0) {
            SFTRN_CallTrtTrif(handle, 7, 6, 0, 0);
            state = 4;
        } else {
            state = 3;
        }
        break;
    }
    return state;
}

static int sfply_StopTr(SfdHandle *handle) {
    int result;

    if (handle->playback_state == 4) {
        result = SFTRN_CallTrtTrif(handle, 7, 7, 0, 0);
        if (result != 0) {
            return result;
        }
    }
    handle->playback_state = 1;
    handle->requested_state = 1;
    return 0;
}

static int sfply_IsVidBufFull(SfdHandle *handle) {
    int buffer = handle->transports[2].parameter_10;
    SfdBufferRing *ring = &handle->buffers[buffer].work.ring;
    int data_size = ring->supply.stream_joint->interface->get_num_data(ring->supply.stream_joint, 1);

    if (data_size >= (ring->supply.buffer_size * 80) / 100 || data_size >= SFSET_GetCond(handle, 0x46)) {
        return 1;
    }
    return 0;
}

static int sfply_IsEndTime(SfdHandle *handle) {
    s32 value;
    s32 scale;
    int end_value = handle->conditions_primary[20];
    int end_scale = handle->conditions_primary[21];

    if (end_value == -4) {
        return 0;
    }
    SFTIM_GetTime(handle, &value, &scale);
    if (value < 0) {
        return 0;
    }
    if (UTY_CmpTime(value, scale, end_value, end_scale) != 0) {
        return 0;
    }
    return 1;
}

static int sfply_IsStagnant(SfdHandle *handle) {
    if (handle->playback_state != 4 || handle->paused == 1 || handle->playback_runtime.buffer_pause == 1) {
        return 0;
    }
    if (SFTIM_IsStagnant(handle) != 0) {
        return 1;
    }
    return 0;
}

static int sfply_IsOverTime(SfdHandle *handle) {
    s32 value;
    s32 scale;
    int stop_value;

    if (handle->playback_state != 4 || handle->paused == 1 || handle->playback_runtime.buffer_pause == 1) {
        return 0;
    }
    if (SFTIM_GetTimeSub(handle, &value, &scale) != 0) {
        return 0;
    }
    if (value < 0) {
        return 0;
    }
    stop_value = SFSET_GetCond(handle, 0x36);
    if (SFD_CmpTime(stop_value, 1000, value, scale) != 0) {
        return 1;
    }
    return 0;
}

static int sfply_StopPlay(SfdHandle *handle) {
    int result = sfply_StopTr(handle);

    if (result != 0) {
        return result;
    }
    handle->requested_state = 6;
    return 0;
}

static int sfply_IsTermAny(SfdHandle *handle) {
    int buffer;

    if (SFSET_GetCond(handle, 5) != 0 && SFTRN_GetTermFlg(handle, 6) != 0) {
        return 1;
    }
    if (SFSET_GetCond(handle, 6) != 0 && SFTRN_GetTermFlg(handle, 7) != 0) {
        return 1;
    }
    for (buffer = 0; buffer < 8; buffer++) {
        if (SFBUF_GetTermFlg(handle, buffer) != 0) {
            return 1;
        }
    }
    return 0;
}

static int sfply_IsAudBufFull(SfdHandle *handle) {
    int buffer = handle->transports[3].parameter_10;
    SfdBufferRing *ring = &handle->buffers[buffer].work.ring;
    int data_size = ring->supply.stream_joint->interface->get_num_data(ring->supply.stream_joint, 1);

    return data_size >= (ring->supply.buffer_size * 80) / 100;
}

static int sfply_IsBpaOff(SfdHandle *handle) {
    s32 value;
    s32 scale;
    int end_value;
    int end_scale;

    if (sfply_IsTermAny(handle) != 0) {
        return 1;
    }
    if (SFSET_GetCond(handle, 5) == 1) {
        if (sfply_IsVidBufFull(handle) != 0) {
            return 1;
        }
    }
    if (SFSET_GetCond(handle, 6) == 1) {
        if (sfply_IsAudBufFull(handle) != 0) {
            return 1;
        }
    }
    SFTIM_GetTime(handle, &value, &scale);
    end_value = handle->timer_state.field_240;
    end_scale = handle->timer_state.field_244;
    end_value -= UTY_MulDiv(SFSET_GetCond(handle, 0x45), end_scale, 1000000);
    if (SFD_CmpTime(value, scale, end_value, end_scale) != 0) {
        return 1;
    }
    return 0;
}

int sfply_StatPlay(SfdHandle *handle) {
    int result;
    int state;
    int token;

    if (sfply_IsEndTime(handle) != 0 || sfply_IsTermAll(handle) != 0 || sfply_IsStagnant(handle) != 0 ||
        sfply_IsOverTime(handle) != 0) {
        result = sfply_StopPlay(handle);
    } else {
        result = 0;
    }
    if (result != 0) {
        return handle->playback_state;
    }
    sflib_Unlock(&token);
    result = 0;
    if (handle->playback_runtime.buffer_pause == 0) {
        if (sfply_IsBpaOn(handle) != 0) {
            handle->playback_runtime.buffer_pause = 1;
            handle->playback_runtime.buffer_pause_count++;
            result = SFPL2_Pause(handle, 1);
        }
    } else {
        if (sfply_IsBpaOff(handle) != 0) {
            handle->playback_runtime.buffer_pause = 0;
            result = SFPL2_Pause(handle, 0);
        }
    }
    sflib_Lock(&token);
    if (result != 0) {
        return handle->playback_state;
    }
    state = handle->playback_state;
    if (handle->requested_state != 5) {
        if (handle->requested_state < 5) {
            return state;
        }
        if (handle->requested_state < 7) {
            state = 6;
        }
    }
    return state;
}

int sfply_IsBpaOn(SfdHandle *handle) {
    s32 value;
    s32 scale;
    int end_value;
    int end_scale;
    int buffer;
    int finished;

    if (SFSET_GetCond(handle, 0x43) == 0) {
        return 0;
    }
    if (SFSET_GetCond(handle, 0x0F) == 0) {
        return 0;
    }
    if (handle->paused != 0) {
        return 0;
    }
    if (handle->playback_state != 4) {
        return 0;
    }
    if (SFSET_GetCond(handle, 5) != 0 && SFTRN_GetTermFlg(handle, 6) != 0) {
        finished = 1;
    } else if (SFSET_GetCond(handle, 6) != 0 && SFTRN_GetTermFlg(handle, 7) != 0) {
        finished = 1;
    } else {
        buffer = 0;
        for (;;) {
            if (SFBUF_GetTermFlg(handle, buffer) != 0) {
                finished = 1;
                break;
            }
            if (++buffer >= 8) {
                finished = 0;
                break;
            }
        }
    }
    if (finished != 0) {
        return 0;
    }
    if (SFSET_GetCond(handle, 5) == 1 && handle->playback_runtime.field_20 == 0) {
        return 0;
    }
    if (SFSET_GetCond(handle, 6) == 1 && SFBUF_RingGetDataSiz(handle, 2) > 0) {
        return 0;
    }
    if (SFTRN_IsSetup(handle, 1) != 0 && SFBUF_RingGetDataSiz(handle, 0) > 0) {
        return 0;
    }
    if (SFSET_GetCond(handle, 5) == 1) {
        if (sfply_IsVidBufFull(handle) != 0) {
            return 0;
        }
    }
    SFTIM_GetTime(handle, &value, &scale);
    end_value = handle->timer_state.field_240;
    end_scale = handle->timer_state.field_244;
    end_value -= UTY_MulDiv(SFSET_GetCond(handle, 0x44), end_scale, 1000000);
    if (value <= 0 || end_value <= 0) {
        return 0;
    }
    return SFD_CmpTime(value, scale, end_value, end_scale) == 0;
}

static int sfply_ChkCrePara(SfdCreateConfig *create) {
    if (create->buffer.memory == 0) {
        return -1;
    }
    if (create->handle_memory_size < 0x29F8) {
        return -1;
    }
    return 0;
}

static int sfply_FindFreeHn(SfdHandle **handles) {
    int i;

    for (i = 0; i < 8; i++) {
        if (handles[i] == 0) {
            return i;
        }
    }
    return -1;
}

SfdHandle *SFD_Create(SfdCreateConfig *create, const void *setup) {
    SfdHandle **handles = lbl_12_bss_7C64.handles;
    SfdHandle *handle;
    int slot;

    if (sfply_ChkCrePara(create) != 0) {
        sflib_RecordError(0, 0xFF000203);
        return 0;
    }
    slot = sfply_FindFreeHn(handles);
    if (slot == -1) {
        return 0;
    }
    handle = sfply_InitHn(create, setup);
    handles[slot] = handle;
    return handle;
}

static void sfply_InitTsum(SfdTimerSummary *summaries) {
    int i;

    UTY_MemsetD((u32 *)summaries, 0, sizeof(SfdTimerSummary) * 6 / sizeof(u32));
    for (i = 0; i < 5; i++) {
        SFD_ResetTimerSummary(&summaries[i]);
    }
    SFD_ResetTimerSummary(&summaries[5]);
}

SfdHandle *sfply_InitHn(SfdCreateConfig *create, const void *setup) {
    SfdHandle *handle;
    u8 *work;

    work = create->handle_memory;
    UTY_MemsetD((u32 *)work, 0, create->handle_memory_size >> 2);
    handle = (SfdHandle *)(((uintptr_t)work + 0x1F) & ~0x1F);
    handle->requested_state = 0;
    handle->playback_state = 0;
    create->buffer.memory = (u8 *)(((uintptr_t)create->buffer.memory + 0x1F) & ~0x1F);
    handle->create_config = *create;
    handle->server_request = 1;
    handle->paused = 0;
    handle->pause_count = 0;
    sfhds_ClearHeaderState(&handle->header_state);

    UTY_MemsetD((u32 *)&handle->playback_settings, 0, sizeof(handle->playback_settings) / sizeof(u32));
    handle->playback_settings.values_00[0] = 0;
    handle->playback_settings.values_00[1] = 0;
    handle->playback_settings.values_00[2] = 0;
    handle->playback_settings.values_00[3] = 0;
    handle->playback_settings.values_00[4] = 0;
    handle->playback_settings.frame_rate_code = 0;
    handle->playback_settings.values_18[0] = 0;
    handle->playback_settings.values_18[1] = 1;
    handle->playback_settings.values_18[2] = 0;
    handle->playback_settings.values_18[3] = -1;
    handle->playback_settings.values_18[4] = -1;
    handle->playback_settings.values_18[5] = -1;

    UTY_MemsetD((u32 *)&handle->playback_runtime, 0, sizeof(handle->playback_runtime) / sizeof(u32));
    handle->playback_runtime.decoded_pictures = 0;
    handle->playback_runtime.skipped_pictures = 0;
    handle->playback_runtime.field_08 = 0;
    handle->playback_runtime.field_0C = 0;
    handle->playback_runtime.field_10 = 0;
    handle->playback_runtime.frame_outstanding = 0;
    handle->playback_runtime.buffer_pause = 0;
    handle->playback_runtime.buffer_pause_count = 0;
    handle->playback_runtime.field_20 = 0;
    handle->playback_runtime.field_24 = 0;

    sfply_InitTsum(handle->timer_summaries);
    sflib_ClearErrorInfo(&handle->error_info);
    MEM_Copy(handle->conditions_primary, lbl_12_bss_7C64.default_conditions, sizeof(handle->conditions_primary));
    MEM_Copy(handle->conditions_secondary, lbl_12_bss_7C64.default_conditions, sizeof(handle->conditions_secondary));
    SFTIM_InitHn(handle, &handle->timer_state);
    if (SFBUF_InitHn(handle, handle->buffers, &create->buffer) != 0) {
        return 0;
    }
    SFTRN_InitHn(handle, handle->transports, &create->buffer, setup);
    SFSEE_InitHn(&handle->seek_state);
    if (SFTRN_CallTrSetup(handle, 3) != 0) {
        return 0;
    }
    handle->requested_state = 1;
    handle->playback_state = 1;
    return handle;
}

void SFPLY_AddDecPic(SfdHandle *handle, int count, int picture_type) {
    SfdPlaybackRuntime *runtime = &handle->playback_runtime;
    SfdPictureCountFn callback;

    runtime->decoded_pictures += count;
    callback = (SfdPictureCountFn)SFSET_GetCond(handle, 0x24);
    if (callback != 0) {
        callback(handle, picture_type, runtime);
    }
}

void SFPLY_AddSkipPic(SfdHandle *handle, int count, int picture_type) {
    SfdPlaybackRuntime *runtime = &handle->playback_runtime;
    SfdPictureCountFn callback;

    runtime->skipped_pictures += count;
    callback = (SfdPictureCountFn)SFSET_GetCond(handle, 0x25);
    if (callback != 0) {
        callback(handle, picture_type, runtime);
    }
}

static int sfply_StopHn(SfdHandle *handle);

int SFD_Destroy(SfdHandle *handle) {
    SfdHandle **slot;
    int result;
    int i;

    if (sflib_CheckHandle(handle) != 0) {
        return sflib_RecordError(0, 0xFF000131);
    }
    sfply_StopHn(handle);
    sfhds_ResetHeaderState(&handle->header_state);
    SFBUF_DestroySj(handle);
    handle->playback_state = 0;
    handle->requested_state = 0;
    result = SFTRN_CallTrSetup(handle, 4);
    slot = lbl_12_bss_7C64.handles;
    for (i = 0; i < 8; i++) {
        if (*slot == handle) {
            *slot = 0;
        }
        slot++;
    }
    return result;
}

int SFD_Start(SfdHandle *handle) {
    int result;

    if (sflib_CheckHandle(handle) != 0) {
        return sflib_RecordError(0, 0xFF000132);
    }
    if (SFSET_GetCond(handle, 0x2F) == 1) {
        result = SFPL2_Standby(handle);
    } else {
        result = 0;
        handle->requested_state = 4;
    }
    handle->server_request = 1;
    return result;
}

int SFD_Stop(SfdHandle *handle) {
    int result;

    if (sflib_CheckHandle(handle) != 0) {
        return sflib_RecordError(0, 0xFF000133);
    }
    result = sfply_StopHn(handle);
    handle->server_request = 1;
    return result;
}

static int sfply_ResetHn(SfdHandle *handle);

static int sfply_StopHn(SfdHandle *handle) {
    int result;
    int token;

    if (handle->playback_state == 1) {
        return 0;
    }
    result = sfply_StopTr(handle);
    if (result != 0) {
        return result;
    }
    sflib_Unlock(&token);
    lbl_12_bss_7C64.reset_in_progress = 1;
    result = sfply_ResetHn(handle);
    lbl_12_bss_7C64.reset_in_progress = 0;
    sflib_Lock(&token);
    if (result != 0) {
        return result;
    }
    return 0;
}

static int sfply_GetSupply(SfdHandle *handle, SfdBufferTransfer *transfer);
static int sfply_SetSupply(SfdHandle *handle, intptr_t parameter, int value);
int SFD_TermSupply(SfdHandle *handle);

static int sfply_ResetHn(SfdHandle *handle) {
    int conditions[100];
    SfdCreateConfig create;
    SfdBufferTransfer supply;
    int preserve_supply;
    int new_total;
    int error;
    int old_total = 0;

    create = handle->create_config;
    preserve_supply = handle->conditions_primary[8];
    if (preserve_supply != 0) {
        sfply_GetSupply(handle, &supply);
        old_total = supply.total;
    }
    sfhds_ResetHeaderState(&handle->header_state);
    SFBUF_DestroySj(handle);
    handle->playback_state = 0;
    handle->requested_state = 0;
    error = SFTRN_CallTrSetup(handle, 4);
    if (error != 0) {
        return error;
    }
    MEM_Copy(conditions, handle->conditions_secondary, sizeof(conditions));
    handle = sfply_InitHn(&create, 0);
    if (handle == 0) {
        return sflib_RecordError(0, 0xFF000202);
    }
    MEM_Copy(handle->conditions_primary, conditions, sizeof(conditions));
    MEM_Copy(handle->conditions_secondary, conditions, sizeof(conditions));
    if (preserve_supply != 0) {
        error = sfply_GetSupply(handle, &supply);
        if (error != 0) {
            return error;
        }
        new_total = supply.total;
        error = sfply_SetSupply(handle, old_total, new_total);
        if (error != 0) {
            return error;
        }
        SFD_TermSupply(handle);
    }
    return 0;
}

int SFPLY_GetResetFlg(void) {
    return lbl_12_bss_7C64.reset_in_progress;
}

int SFD_TermSupply(SfdHandle *handle) {
    if (sflib_CheckHandle(handle) != 0) {
        return sflib_RecordError(0, 0xFF000135);
    }
    SFBUF_SetTermFlg(handle, handle->transports[0].parameter_14, 1);
    handle->server_request = 1;
    return 0;
}

static int sfply_SetSupply(SfdHandle *handle, intptr_t parameter, int value) {
    if (sflib_CheckHandle(handle) != 0) {
        return sflib_RecordError(0, 0xFF000135);
    }
    return SFTRN_CallTrtTrif(handle, 0, 10, parameter, value);
}

static int sfply_GetSupply(SfdHandle *handle, SfdBufferTransfer *transfer) {
    int result;

    if (sflib_CheckHandle(handle) != 0) {
        return sflib_RecordError(0, 0xFF000134);
    }
    result = SFTRN_CallTrtTrif(handle, 0, 9, (intptr_t)transfer, 0);
    return result;
}

int SFD_GetFrm(SfdHandle *handle, void **frame) {
    int result;

    *frame = 0;
    if (sflib_CheckHandle(handle) != 0) {
        return sflib_RecordError(0, 0xFF000136);
    }
    result = SFTRN_CallTrtTrif(handle, 6, 11, (intptr_t)frame, 0);
    if (*frame != 0) {
        handle->playback_runtime.frame_outstanding = 1;
    }
    return result;
}

int SFD_RelFrm(SfdHandle *handle, void *frame) {
    if (sflib_CheckHandle(handle) != 0) {
        return sflib_RecordError(0, 0xFF000137);
    }
    handle->playback_runtime.frame_outstanding = 0;
    return SFTRN_CallTrtTrif(handle, 6, 12, (intptr_t)frame, 0);
}

int SFD_SetSupplySj(SfdHandle *handle, SfdBufferSupply *supply) {
    if (sflib_CheckHandle(handle) != 0) {
        return sflib_RecordError(0, 0xFF000139);
    }
    return SFBUF_SetSupplySj(handle, supply);
}
