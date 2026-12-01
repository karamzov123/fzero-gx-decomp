#include "sofdec/sfd_handle.h"

/* sfd_ply.c (CRI SFD): the player state machine. The library is compiled with deferred inlining, so
 * this file is in the opposite order of the retail code. */

typedef void (*SfdPictureCountFn)(SfdHandle *handle, void *object, SfdPlaybackRuntime *runtime);

extern unsigned int UTY_MulDiv(int multiplicand, int multiplier, int divisor);
extern void SFTMR_AddTsum(SfdTimerSummary *summary, s64 elapsed);
extern int fn_12_21C00(SfdHandle *handle, int buffer);                          /* SFBUF_RingGetDataSiz */
extern int fn_12_21E94(SfdHandle *handle, int buffer);                          /* SFBUF_GetWTot */
extern int fn_12_21F28(SfdHandle *handle, int buffer);                          /* SFBUF_GetRTot */
extern int fn_12_226D0(SfdHandle *handle, SfdBufferSupply *supply);             /* SFBUF_SetSupplySj */
extern void fn_12_22888(SfdHandle *handle);                                     /* SFBUF_DestroySj */
extern int fn_12_22954(SfdHandle *handle, SfdBufferState *buffers, SfdBufferCreateConfig *create); /* SFBUF_InitHn */
extern void fn_12_248D4(SfdHeaderState *state);                                 /* SFHDS_FinishFhd */
extern void fn_12_248E8(SfdHeaderState *state);                                 /* SFHDS_InitFhd */
extern int fn_12_2AD78(SfdHandle *handle);                                      /* SFPL2_Standby */
extern int fn_12_2ADDC(SfdHandle *handle, int paused);                          /* SFPL2_Pause */
extern void fn_12_2D288(SfdHandle *handle);                                     /* SFSEE_ExecServer */
extern void fn_12_2D420(SfdHandle *handle, int video, int audio);               /* SFSEE_FixAvPlay */
extern void fn_12_2D450(SfdSeekState *state);                                   /* SFSEE_InitHn */
extern int fn_12_2E42C(int lhs_value, int lhs_scale, int rhs_value, int rhs_scale); /* SFD_CmpTime */
extern int fn_12_2E714(SfdHandle *handle, int *value, int *scale);              /* SFTIM_GetTime */
extern int fn_12_2E7C8(SfdHandle *handle, int *value, int *scale);              /* SFTIM_GetTimeSub */
extern int fn_12_2EAC4(SfdHandle *handle);                                      /* SFTIM_IsStagnant */
extern void fn_12_2EBAC(void);                                                  /* SFTIM_VbIn */
extern void fn_12_2EE7C(SfdHandle *handle, SfdTimerState *state);               /* SFTIM_InitHn */
extern int fn_12_2F63C(SfdHandle *handle, SfdTransportState *transports, SfdBufferCreateConfig *create, const void *setup); /* SFTRN_InitHn */
extern void fn_12_2FE30(SfdTimerSummary *summary);                              /* SFTMR_InitTsum */
extern int fn_12_332DC(int lhs_value, int lhs_scale, int rhs_value, int rhs_scale); /* UTY_CmpTime */
extern void fn_12_33428(u32 *destination, u32 value, u32 count);                /* UTY_MemsetDword */
extern s64 fn_12_335B8(void);                                                   /* UTY_GetTmr */
extern void *fn_12_57F0(void *destination, const void *source, u32 size);       /* MEM_Copy */

const u32 lbl_12_rodata_C78[102] = { /* SFPLY_cond_dfl */
    1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 1, 1, 0, 1, 0, 1, 0xFFFFFFFD, 1, 0xFFFFFFFC, 1, 0, 3,
    0x1000, 0, 1, 60, 1, 0xFFFFFFFF, 0xFFFFFFFF, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0xFFFF8AD0, 0xFFFFC950,
    8000, 59940, 4000, 4000, 0x29, 0, 0, 0, 0, 5, 0, 5, 0x022291E0, 0, 0, 0, 0x7FFFFFFF, 0, 0, 1,
    10, 0x412B, 200000, 0xFFFFBED5, 0xFFFFBED5, 1, 0x104AC, 0x20958, 0x7D000, 1, 1, 0x5A5A5A5A
};

int fn_12_2BE3C(SfdHandle *handle);
int fn_12_2C0F8(SfdHandle *handle);
int fn_12_2C640(SfdHandle *handle);
void fn_12_2C9C4(SfdHandle *handle);
SfdHandle *fn_12_2BAE0(SfdCreateConfig *create, const void *setup);

/* SFPLY_Init */
void fn_12_2CD8C(void) {
    if (lbl_12_rodata_C78[73] != 0x5A5A5A5A) {
        fn_12_24A88(0, 0xFF000201);
    }
}

/* SFD_VbIn */
void fn_12_2CD6C(void) {
    fn_12_2EBAC();
}

/* SFD_IsHnSvrWait */
int fn_12_2CD44(SfdHandle *handle) {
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

/* SFD_ExecOne */
int fn_12_2CC24(SfdHandle *handle) {
    if (fn_12_24990(handle) != 0) {
        return fn_12_24A88(0, 0xFF000138);
    }
    handle->server_request = 1;
    fn_12_2C9C4(handle);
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
    video_terminated = fn_12_2F1D0(handle, 6);
    audio_terminated = fn_12_2F1D0(handle, 7);
    switch (fn_12_2D73C(handle, 0x19)) {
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
            fn_12_2F210(handle, 7, 6, 0, 0);
            state = 4;
        }
        break;
    }
    return state;
}

/* sfply_ExecOne */
void fn_12_2C9C4(SfdHandle *handle) {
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
    start = fn_12_335B8();
    if ((u32)(state - 2) <= 1 || state == 4) {
        fn_12_2F264(handle, 2);
        fn_12_2D288(handle);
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
        state = fn_12_2C640(handle);
        break;
    case 3:
        state = sfply_StatStby(handle, state);
        break;
    case 4:
        state = fn_12_2C0F8(handle);
        break;
    case 5:
        state = handle->playback_state;
        break;
    case 6:
        state = handle->playback_state;
        break;
    }
    handle->playback_state = state;
    SFTMR_AddTsum(&handle->timer_summaries[5], fn_12_335B8() - start);
}

static int sfply_IsPrepared(SfdHandle *handle) {
    int audio_ready;
    int prepared;
    int terminated;
    int video_ready;

    if (fn_12_2D73C(handle, 5) == 0) {
        video_ready = 1;
    } else {
        prepared = fn_12_2F1F0(handle, 6);
        terminated = fn_12_2F1D0(handle, 6);
        video_ready = prepared | terminated;
    }
    if (fn_12_2D73C(handle, 6) == 0) {
        audio_ready = 1;
    } else {
        prepared = fn_12_2F1F0(handle, 7);
        terminated = fn_12_2F1D0(handle, 7);
        audio_ready = prepared | terminated;
    }
    if (video_ready == 0 || audio_ready == 0) {
        return 0;
    }
    return 1;
}

/* sfply_StatPrep */
int fn_12_2C640(SfdHandle *handle) {
    int mode;
    int request;
    int selector;
    int state;

    state = handle->playback_state;
    request = handle->requested_state;
    if (sfply_IsPrepared(handle) == 0) {
        return state;
    }

    if (handle->conditions_primary[5] == 1 && fn_12_21E94(handle, 1) == 0 && fn_12_21F28(handle, 1) == 0) {
        handle->conditions_primary[5] = 0;
    }
    if (handle->conditions_primary[6] == 1 && fn_12_21E94(handle, 2) == 0 && fn_12_21F28(handle, 2) == 0) {
        handle->conditions_primary[6] = 0;
    }
    fn_12_2D420(handle, handle->conditions_primary[5], handle->conditions_primary[6]);
    if (handle->conditions_primary[6] == 0 && handle->conditions_primary[15] == 2) {
        fn_12_2D7DC(handle, 0x0F, 1);
    }
    if (handle->conditions_primary[5] == 0 && handle->conditions_primary[15] == 1) {
        fn_12_2D7DC(handle, 0x0F, 2);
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
        mode = fn_12_2D73C(handle, 0x19);
        break;
    default:
        mode = 3;
        break;
    }
    fn_12_2D7DC(handle, 0x19, mode);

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
            fn_12_2F210(handle, 7, 6, 0, 0);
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
        result = fn_12_2F210(handle, 7, 7, 0, 0);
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

    if (data_size >= (ring->supply.buffer_size * 80) / 100 || data_size >= fn_12_2D73C(handle, 0x46)) {
        return 1;
    }
    return 0;
}

static int sfply_IsEndTime(SfdHandle *handle) {
    int value;
    int scale;
    int end_value = handle->conditions_primary[20];
    int end_scale = handle->conditions_primary[21];

    if (end_value == -4) {
        return 0;
    }
    fn_12_2E714(handle, &value, &scale);
    if (value < 0) {
        return 0;
    }
    if (fn_12_332DC(value, scale, end_value, end_scale) != 0) {
        return 0;
    }
    return 1;
}

static int sfply_IsStagnant(SfdHandle *handle) {
    if (handle->playback_state != 4 || handle->paused == 1 || handle->playback_runtime.buffer_pause == 1) {
        return 0;
    }
    if (fn_12_2EAC4(handle) != 0) {
        return 1;
    }
    return 0;
}

static int sfply_IsOverTime(SfdHandle *handle) {
    int value;
    int scale;
    int stop_value;

    if (handle->playback_state != 4 || handle->paused == 1 || handle->playback_runtime.buffer_pause == 1) {
        return 0;
    }
    if (fn_12_2E7C8(handle, &value, &scale) != 0) {
        return 0;
    }
    if (value < 0) {
        return 0;
    }
    stop_value = fn_12_2D73C(handle, 0x36);
    if (fn_12_2E42C(stop_value, 1000, value, scale) != 0) {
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

    if (fn_12_2D73C(handle, 5) != 0 && fn_12_2F1D0(handle, 6) != 0) {
        return 1;
    }
    if (fn_12_2D73C(handle, 6) != 0 && fn_12_2F1D0(handle, 7) != 0) {
        return 1;
    }
    for (buffer = 0; buffer < 8; buffer++) {
        if (fn_12_21D30(handle, buffer) != 0) {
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
    int value;
    int scale;
    int end_value;
    int end_scale;

    if (sfply_IsTermAny(handle) != 0) {
        return 1;
    }
    if (fn_12_2D73C(handle, 5) == 1) {
        if (sfply_IsVidBufFull(handle) != 0) {
            return 1;
        }
    }
    if (fn_12_2D73C(handle, 6) == 1) {
        if (sfply_IsAudBufFull(handle) != 0) {
            return 1;
        }
    }
    fn_12_2E714(handle, &value, &scale);
    end_value = handle->timer_state.field_240;
    end_scale = handle->timer_state.field_244;
    end_value -= UTY_MulDiv(fn_12_2D73C(handle, 0x45), end_scale, 1000000);
    if (fn_12_2E42C(value, scale, end_value, end_scale) != 0) {
        return 1;
    }
    return 0;
}

/* sfply_StatPlay */
int fn_12_2C0F8(SfdHandle *handle) {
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
    fn_12_24970(&token);
    result = 0;
    if (handle->playback_runtime.buffer_pause == 0) {
        if (fn_12_2BE3C(handle) != 0) {
            handle->playback_runtime.buffer_pause = 1;
            handle->playback_runtime.buffer_pause_count++;
            result = fn_12_2ADDC(handle, 1);
        }
    } else {
        if (sfply_IsBpaOff(handle) != 0) {
            handle->playback_runtime.buffer_pause = 0;
            result = fn_12_2ADDC(handle, 0);
        }
    }
    fn_12_24950(&token);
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

/* sfply_IsBpaOn */
int fn_12_2BE3C(SfdHandle *handle) {
    int value;
    int scale;
    int end_value;
    int end_scale;
    int buffer;
    int finished;

    if (fn_12_2D73C(handle, 0x43) == 0) {
        return 0;
    }
    if (fn_12_2D73C(handle, 0x0F) == 0) {
        return 0;
    }
    if (handle->paused != 0) {
        return 0;
    }
    if (handle->playback_state != 4) {
        return 0;
    }
    if (fn_12_2D73C(handle, 5) != 0 && fn_12_2F1D0(handle, 6) != 0) {
        finished = 1;
    } else if (fn_12_2D73C(handle, 6) != 0 && fn_12_2F1D0(handle, 7) != 0) {
        finished = 1;
    } else {
        buffer = 0;
        for (;;) {
            if (fn_12_21D30(handle, buffer) != 0) {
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
    if (fn_12_2D73C(handle, 5) == 1 && handle->playback_runtime.field_20 == 0) {
        return 0;
    }
    if (fn_12_2D73C(handle, 6) == 1 && fn_12_21C00(handle, 2) > 0) {
        return 0;
    }
    if (fn_12_2F1B4(handle, 1) != 0 && fn_12_21C00(handle, 0) > 0) {
        return 0;
    }
    if (fn_12_2D73C(handle, 5) == 1) {
        if (sfply_IsVidBufFull(handle) != 0) {
            return 0;
        }
    }
    fn_12_2E714(handle, &value, &scale);
    end_value = handle->timer_state.field_240;
    end_scale = handle->timer_state.field_244;
    end_value -= UTY_MulDiv(fn_12_2D73C(handle, 0x44), end_scale, 1000000);
    if (value <= 0 || end_value <= 0) {
        return 0;
    }
    return fn_12_2E42C(value, scale, end_value, end_scale) == 0;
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

/* SFD_Create */
SfdHandle *fn_12_2BCF4(SfdCreateConfig *create, const void *setup) {
    SfdHandle **handles = lbl_12_bss_7C64.handles;
    SfdHandle *handle;
    int slot;

    if (sfply_ChkCrePara(create) != 0) {
        fn_12_24A88(0, 0xFF000203);
        return 0;
    }
    slot = sfply_FindFreeHn(handles);
    if (slot == -1) {
        return 0;
    }
    handle = fn_12_2BAE0(create, setup);
    handles[slot] = handle;
    return handle;
}

static void sfply_InitTsum(SfdTimerSummary *summaries) {
    int i;

    fn_12_33428((u32 *)summaries, 0, sizeof(SfdTimerSummary) * 6 / sizeof(u32));
    for (i = 0; i < 5; i++) {
        fn_12_2FE30(&summaries[i]);
    }
    fn_12_2FE30(&summaries[5]);
}

/* sfply_InitHn */
SfdHandle *fn_12_2BAE0(SfdCreateConfig *create, const void *setup) {
    SfdHandle *handle;
    u8 *work;

    work = create->handle_memory;
    fn_12_33428((u32 *)work, 0, create->handle_memory_size >> 2);
    handle = (SfdHandle *)(((u32)work + 0x1F) & ~0x1F);
    handle->requested_state = 0;
    handle->playback_state = 0;
    create->buffer.memory = (u8 *)(((u32)create->buffer.memory + 0x1F) & ~0x1F);
    handle->create_config = *create;
    handle->server_request = 1;
    handle->paused = 0;
    handle->pause_count = 0;
    fn_12_248E8(&handle->header_state);

    fn_12_33428((u32 *)&handle->playback_settings, 0, sizeof(handle->playback_settings) / sizeof(u32));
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

    fn_12_33428((u32 *)&handle->playback_runtime, 0, sizeof(handle->playback_runtime) / sizeof(u32));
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
    fn_12_24B64(&handle->error_info);
    fn_12_57F0(handle->conditions_primary, lbl_12_bss_7C64.default_conditions, sizeof(handle->conditions_primary));
    fn_12_57F0(handle->conditions_secondary, lbl_12_bss_7C64.default_conditions, sizeof(handle->conditions_secondary));
    fn_12_2EE7C(handle, &handle->timer_state);
    if (fn_12_22954(handle, handle->buffers, &create->buffer) != 0) {
        return 0;
    }
    fn_12_2F63C(handle, handle->transports, &create->buffer, setup);
    fn_12_2D450(&handle->seek_state);
    if (fn_12_2F264(handle, 3) != 0) {
        return 0;
    }
    handle->requested_state = 1;
    handle->playback_state = 1;
    return handle;
}

/* SFPLY_AddDecPic */
void fn_12_2BA6C(SfdHandle *handle, int count, void *object) {
    SfdPlaybackRuntime *runtime = &handle->playback_runtime;
    SfdPictureCountFn callback;

    runtime->decoded_pictures += count;
    callback = (SfdPictureCountFn)fn_12_2D73C(handle, 0x24);
    if (callback != 0) {
        callback(handle, object, runtime);
    }
}

/* SFPLY_AddSkipPic */
void fn_12_2B9F8(SfdHandle *handle, int count, void *object) {
    SfdPlaybackRuntime *runtime = &handle->playback_runtime;
    SfdPictureCountFn callback;

    runtime->skipped_pictures += count;
    callback = (SfdPictureCountFn)fn_12_2D73C(handle, 0x25);
    if (callback != 0) {
        callback(handle, object, runtime);
    }
}

static int sfply_StopHn(SfdHandle *handle);

/* SFD_Destroy */
int fn_12_2B6B0(SfdHandle *handle) {
    SfdHandle **slot;
    int result;
    int i;

    if (fn_12_24990(handle) != 0) {
        return fn_12_24A88(0, 0xFF000131);
    }
    sfply_StopHn(handle);
    fn_12_248D4(&handle->header_state);
    fn_12_22888(handle);
    handle->playback_state = 0;
    handle->requested_state = 0;
    result = fn_12_2F264(handle, 4);
    slot = lbl_12_bss_7C64.handles;
    for (i = 0; i < 8; i++) {
        if (*slot == handle) {
            *slot = 0;
        }
        slot++;
    }
    return result;
}

/* SFD_Start */
int fn_12_2B634(SfdHandle *handle) {
    int result;

    if (fn_12_24990(handle) != 0) {
        return fn_12_24A88(0, 0xFF000132);
    }
    if (fn_12_2D73C(handle, 0x2F) == 1) {
        result = fn_12_2AD78(handle);
    } else {
        result = 0;
        handle->requested_state = 4;
    }
    handle->server_request = 1;
    return result;
}

/* SFD_Stop */
int fn_12_2B358(SfdHandle *handle) {
    int result;

    if (fn_12_24990(handle) != 0) {
        return fn_12_24A88(0, 0xFF000133);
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
    fn_12_24970(&token);
    lbl_12_bss_7C64.reset_in_progress = 1;
    result = sfply_ResetHn(handle);
    lbl_12_bss_7C64.reset_in_progress = 0;
    fn_12_24950(&token);
    if (result != 0) {
        return result;
    }
    return 0;
}

static int sfply_GetSupply(SfdHandle *handle, SfdBufferTransfer *transfer);
static int sfply_SetSupply(SfdHandle *handle, int parameter, int value);
int fn_12_2B2E4(SfdHandle *handle);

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
    fn_12_248D4(&handle->header_state);
    fn_12_22888(handle);
    handle->playback_state = 0;
    handle->requested_state = 0;
    error = fn_12_2F264(handle, 4);
    if (error != 0) {
        return error;
    }
    fn_12_57F0(conditions, handle->conditions_secondary, sizeof(conditions));
    handle = fn_12_2BAE0(&create, 0);
    if (handle == 0) {
        return fn_12_24A88(0, 0xFF000202);
    }
    fn_12_57F0(handle->conditions_primary, conditions, sizeof(conditions));
    fn_12_57F0(handle->conditions_secondary, conditions, sizeof(conditions));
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
        fn_12_2B2E4(handle);
    }
    return 0;
}

/* SFPLY_GetResetFlg */
int fn_12_2B348(void) {
    return lbl_12_bss_7C64.reset_in_progress;
}

/* SFD_TermSupply */
int fn_12_2B2E4(SfdHandle *handle) {
    if (fn_12_24990(handle) != 0) {
        return fn_12_24A88(0, 0xFF000135);
    }
    fn_12_21D40(handle, handle->transports[0].parameter_14, 1);
    handle->server_request = 1;
    return 0;
}

static int sfply_SetSupply(SfdHandle *handle, int parameter, int value) {
    if (fn_12_24990(handle) != 0) {
        return fn_12_24A88(0, 0xFF000135);
    }
    return fn_12_2F210(handle, 0, 10, parameter, value);
}

static int sfply_GetSupply(SfdHandle *handle, SfdBufferTransfer *transfer) {
    int result;

    if (fn_12_24990(handle) != 0) {
        return fn_12_24A88(0, 0xFF000134);
    }
    result = fn_12_2F210(handle, 0, 9, (int)transfer, 0);
    return result;
}

/* SFD_GetFrm */
int fn_12_2B25C(SfdHandle *handle, void **frame) {
    int result;

    *frame = 0;
    if (fn_12_24990(handle) != 0) {
        return fn_12_24A88(0, 0xFF000136);
    }
    result = fn_12_2F210(handle, 6, 11, (int)frame, 0);
    if (*frame != 0) {
        handle->playback_runtime.frame_outstanding = 1;
    }
    return result;
}

/* SFD_RelFrm */
int fn_12_2B1E8(SfdHandle *handle, void *frame) {
    if (fn_12_24990(handle) != 0) {
        return fn_12_24A88(0, 0xFF000137);
    }
    handle->playback_runtime.frame_outstanding = 0;
    return fn_12_2F210(handle, 6, 12, (int)frame, 0);
}

/* SFD_SetSupplySj */
int fn_12_2B188(SfdHandle *handle, SfdBufferSupply *supply) {
    if (fn_12_24990(handle) != 0) {
        return fn_12_24A88(0, 0xFF000139);
    }
    return fn_12_226D0(handle, supply);
}
