#include "msl/math.h"
#include "sofdec/sfd_handle.h"

/* sfd_adxt.c (CRI SFD): the transport that plays the ADX audio. The library is compiled with deferred
 * inlining, so this file is in the opposite order of the retail code. */

typedef struct ADXTHandle ADXTHandle;

/* The start of an ADXT handle (adx_tlk.c of the game executable). */
struct ADXTHandle {
    s8 used;
    s8 status;
    s8 stream_type;
    s8 maximum_channels;
    void *decoder;
    void *stream;
    void *rna;
};

typedef struct SfdAdxtParameters {
    int stream_buffer_size;
    int stream_buffer_extra_size;
    void *stream_buffer;
    int maximum_channels;
    int decoder_work_size;
    int decoder_buffer_size;
    void *decoder_buffer;
} SfdAdxtParameters;

typedef void (*SfadxtCopyFn)(SfdHandle *handle, const u8 *data, int size, int *consumed);

typedef struct SfadxtWork {
    ADXTHandle *decoder;
    SJ *stream_joint;
    SfdAdxtParameters parameters;
    int maximum_time_value;
    int maximum_time_scale;
    int paused;
    int discarded_samples;
    int header_inserted;
    int sample_offset;
    SfadxtCopyFn copy;
    int seek_depth;
    int server_frequency;
    int copied_bytes;
} SfadxtWork;

#define SFADXT_WORK(handle) ((SfadxtWork *)(handle)->transports[3].context)
#define SFADXT_TEST(handle) (&(handle)->timer_state.test_work)

void ADXT_Init(void);                                                   /* ADXT_Init */
void ADXT_Finish(void);
ADXTHandle *ADXT_Create(int maximum_channels, void *work, int work_size); /* ADXT_Create */
void ADXT_Destroy(ADXTHandle *adxt);                                       /* ADXT_Destroy */
void ADXT_StartSj(ADXTHandle *adxt, SJ *sj);                               /* ADXT_StartSj */
void ADXT_Stop(ADXTHandle *adxt);
void ADXT_Pause(ADXTHandle *adxt, int paused);
void ADXT_SetAutoRcvr(ADXTHandle *adxt, int enabled);                          /* ADXT_SetAutoRcvr */
void ADXGC_SetAdjsfreqFlg(ADXTHandle *adxt, int enabled);                          /* ADXGC_SetAdjsfreqFlg */
int ADXT_GetStat(ADXTHandle *adxt);                                        /* ADXT_GetStat */
int ADXT_GetErrCode(ADXTHandle *adxt);                                        /* ADXT_GetErrCode */
int ADXT_GetSfreq(ADXTHandle *adxt);                                        /* ADXT_GetSfreq */
int ADXT_GetNumSmpl(ADXTHandle *adxt);                                        /* ADXT_GetNumSmpl */
int ADXT_GetNumChan(ADXTHandle *adxt);                                        /* ADXT_GetNumChan */
void ADXT_GetTime(ADXTHandle *adxt, s32 *value, s32 *scale);               /* ADXT_GetTime */
int ADXT_DiscardSmpl(ADXTHandle *adxt, int samples);                           /* ADXT_DiscardSmpl */
void ADXT_SetSvrFreq(ADXTHandle *adxt, int frequency);                        /* ADXT_SetSvrFreq */
int ADXT_IsHeader(const u8 *data, int size, int *header_size);
int ADXT_IsEndcode(const u8 *data, int size, int *end_size);
void ADXT_InsertHdrSfa(ADXTHandle *adxt, int channels, int sample_rate, int samples);
void ADXT_SetTimeOfst(ADXTHandle *adxt, int offset);
int ADXT_InsertSilence(ADXTHandle *adxt, int channels, int samples);
void ADXT_SetTranspose(ADXTHandle *adxt, int semitones, int cents);             /* ADXT_SetTranspose */
int ADXT_GetOutVol(ADXTHandle *adxt);                                        /* ADXT_GetOutVol */
void ADXT_SetOutVol(ADXTHandle *adxt, int volume);                           /* ADXT_SetOutVol */
int ADXT_GetOutPan(ADXTHandle *adxt, int channel);                           /* ADXT_GetOutPan */
void ADXT_SetOutPan(ADXTHandle *adxt, int channel, int pan);
void SFA_Init(void);                                                   /* SFA_Init */
void SFA_Finish(void);                                                   /* SFA_Finish */
SJ *SJRBF_Create(void *buffer, int buffer_size, int extra_size);           /* SJRBF_Create */
void SJ_SplitChunk(SJCK *chunk, int size, SJCK *first, SJCK *second);       /* SJ_SplitChunk */
double fn_80088558(double value);                                         /* log */
int strncmp(const char *a, const char *b, u32 size);
int memcmp(const void *a, const void *b, u32 size);
unsigned int UTY_MulDiv(int multiplicand, int multiplier, int divisor);

int fn_12_21E40(SfdHandle *handle, int index, SJ **output);              /* SFBUF_RingGetSj */
int fn_12_22008(SfdHandle *handle, int index, int amount);               /* SFBUF_RingAddRead */
int fn_12_22390(SfdHandle *handle, int index, SfdBufferTransfer *transfer); /* SFBUF_RingGetRead */
int fn_12_23078(SfdHandle *handle, int samples, int sample_rate);        /* SFCON_WriteTotSmplQue */
int fn_12_23F34(SfdHandle *handle);                                      /* SFHDS_GetMuxVerNum */
int fn_12_2B348(void);                                                   /* SFPLY_GetResetFlg */
void SFTIM_GetTimeOneFrmVideo(SfdHandle *handle, int *value, int *scale);
void fn_12_2E41C(SfdHandle *handle, SfdTimeSourceFn callback, int index); /* SFTIM_SetTimeFn */
int fn_12_2E44C(SfdHandle *handle, int *value, int *scale);              /* SFTIM_ChkRegularTime */
void fn_12_2E9E4(SfdTimerState *state, int value, int scale);            /* SFTIM_SetStartTime */
int fn_12_2E9F0(SfdTimerState *state, int sample_rate, int *active);     /* SFTIM_GetVideoStartSample */
int fn_12_2EA6C(SfdTimerState *state, int sample_rate);                  /* SFTIM_GetAudioStartSample */
void fn_12_2FE60(SFTST_Work *work, SFTST_Time *master, SFTST_Time *sample, SFTST_Time *output); /* SFTST_Calc */
void fn_12_30930(SFTST_Work *work, SFTST_Time *elapsed);                 /* SFTST_GoNextFrame */
void fn_12_309B0(SFTST_Work *work, int value);                           /* SFTST_SetAdjFlg */
void fn_12_309B8(SFTST_Work *work, int value);                           /* SFTST_Pause */
void fn_12_309C0(SFTST_Work *work, int value);                           /* SFTST_SetMovaveRange */
void fn_12_309D0(SFTST_Work *work, SFTST_Time *value);                   /* SFTST_SetAdjPoff */
void fn_12_309E4(SFTST_Work *work, SFTST_Time *value);                   /* SFTST_SetAdjStart */
void fn_12_309F8(SFTST_Work *work, SFTST_Time *value);                   /* SFTST_SetExcessErr */
void fn_12_30A0C(SFTST_Work *work, SFTST_Time *value);                   /* SFTST_SetTolerance */
void fn_12_30A20(SFTST_Work *work, int value);                           /* SFTST_SetTstFlg */
s64 fn_12_335A4(void);                                                   /* UTY_GetTmrUnit */
s64 fn_12_335B8(void);                                                   /* UTY_GetTmr */
void fn_12_33604(int kind);                                              /* UTY_InitTmr */
void fn_12_33428(u32 *destination, u32 value, u32 count);                /* UTY_MemsetDword */
void *fn_12_57F0(void *destination, const void *source, u32 size);       /* MEM_Copy */

int fn_12_21420(SfdHandle *handle);
int fn_12_213F8(SfdHandle *handle);
int fn_12_213D8(SfdHandle *handle);
int fn_12_208C4(SfdHandle *handle);
int fn_12_204DC(SfdHandle *handle);
int fn_12_204D4(SfdHandle *handle);
int fn_12_20474(SfdHandle *handle);
int fn_12_20448(SfdHandle *handle);
int fn_12_202FC(SfdHandle *handle, int state);
int fn_12_202D4(SfdHandle *handle, void *transfer);
int fn_12_202AC(SfdHandle *handle, int parameter, int value);
int fn_12_20284(SfdHandle *handle, void *transfer);
int fn_12_2025C(SfdHandle *handle, int parameter, int value);
int fn_12_2018C(SfdHandle *handle, int parameter, int value);

/* SFD_tr_ad_adxt */
const SfdTransportInterface lbl_12_rodata_A18 = {
    fn_12_21420, fn_12_213F8, fn_12_213D8, fn_12_208C4, fn_12_204DC, fn_12_204D4, fn_12_20474,
    fn_12_20448, fn_12_202FC, fn_12_202D4, fn_12_202AC, fn_12_20284, fn_12_2025C, fn_12_2018C,
};

/* sfadxt_silence */
const u8 lbl_12_rodata_A50[0x12] = {0};

int lbl_12_bss_6988 = 0;             /* sfadxt_stat */
int lbl_12_bss_698C = 0;             /* sfadxt_adxterr */
SfdAdxtParameters lbl_12_bss_6990;   /* sfadxt_para */

int fn_12_215F4(const u8 *data, int size, int *header_size) {
    *header_size = 0x120;
    if (size < 0x120) {
        return 0;
    }
    if (data[0] != 0x80) {
        return 0;
    }
    if (data[1] != 0) {
        return 0;
    }
    return strncmp((const char *)data + 0x11A, "(c)CRI", 6) == 0;
}

/* SFADXT_SetOutPan */
void fn_12_215CC(SfdHandle *handle, int channel, int pan, SfdAudioOutput *output) {
    ADXT_SetOutPan(SFADXT_WORK(handle)->decoder, channel, pan);
}

/* SFADXT_GetOutPan */
int fn_12_215A4(SfdHandle *handle, int channel, SfdAudioOutput *output) {
    return ADXT_GetOutPan(SFADXT_WORK(handle)->decoder, channel);
}

/* SFADXT_SetOutVol */
void fn_12_2157C(SfdHandle *handle, int volume, SfdAudioOutput *output) {
    ADXT_SetOutVol(SFADXT_WORK(handle)->decoder, volume);
}

/* SFADXT_GetOutVol */
int fn_12_21554(SfdHandle *handle, SfdAudioOutput *output) {
    return ADXT_GetOutVol(SFADXT_WORK(handle)->decoder);
}

/* SFADXT_SetSpeed */
void fn_12_214B0(SfdHandle *handle, int speed) {
    float transpose;
    int semitones;
    int cents;

    transpose = 1731.234f * ((float)fn_80088558(speed) - 6.9077554f);
    semitones = 0.01f * transpose;
    cents = (int)transpose - semitones * 100;
    ADXT_SetTranspose(SFADXT_WORK(handle)->decoder, semitones, cents);
}

/* SFD_SetAdxtPara */
void fn_12_2145C(SfdAdxtParameters *parameters) {
    lbl_12_bss_6990.stream_buffer_size = parameters->stream_buffer_size;
    lbl_12_bss_6990.stream_buffer_extra_size = parameters->stream_buffer_extra_size;
    lbl_12_bss_6990.stream_buffer = (void *)(((u32)parameters->stream_buffer + 0x1F) & ~0x1F);
    lbl_12_bss_6990.maximum_channels = parameters->maximum_channels;
    lbl_12_bss_6990.decoder_work_size = parameters->decoder_work_size;
    lbl_12_bss_6990.decoder_buffer_size = parameters->decoder_buffer_size;
    lbl_12_bss_6990.decoder_buffer = (void *)(((u32)parameters->decoder_buffer + 0x1F) & ~0x1F);
}

/* SFADXT_Init */
int fn_12_21420(SfdHandle *handle) {
    ADXT_Init();
    SFA_Init();
    fn_12_33428((u32 *)&lbl_12_bss_6990, 0, sizeof(lbl_12_bss_6990) / sizeof(u32));
    return 0;
}

/* SFADXT_Finish */
int fn_12_213F8(SfdHandle *handle) {
    SFA_Finish();
    ADXT_Finish();
    return 0;
}

int fn_12_2105C(SfdHandle *handle);

/* SFADXT_ExecServer */
int fn_12_213D8(SfdHandle *handle) {
    return fn_12_2105C(handle);
}

static int sfadxt_Transfer(SfdHandle *handle, int *input_size) {
    SfadxtWork *work = SFADXT_WORK(handle);
    SfdBufferTransfer transfer;
    const u8 *data;
    int size;
    int consumed;
    int result;
    int error;

    *input_size = 0;
    result = fn_12_22390(handle, handle->transports[3].parameter_10, &transfer);
    data = transfer.chunks[0].data;
    size = transfer.chunks[0].len;
    if (result != 0) {
        return result;
    }
    *input_size = size;
    work->copy(handle, data, size, &consumed);
    result = fn_12_22008(handle, handle->transports[3].parameter_10, consumed);
    error = 0;
    if (result != 0) {
        error = result;
    }
    if (error != 0) {
        return error;
    }
    return error;
}

static int sfadxt_IsPlaying(SfdHandle *handle) {
    return ADXT_GetStat(SFADXT_WORK(handle)->decoder) == 3;
}

static void sfadxt_PrepOut(SfdHandle *handle) {
    int input = handle->transports[3].parameter_10;
    int output = handle->transports[3].parameter_14;

    if (fn_12_21D50(handle, output) != 1 && fn_12_21D50(handle, input) == 1) {
        int playing = sfadxt_IsPlaying(handle);

        if (playing) {
            fn_12_21D60(handle, output, 1);
        }
    }
}

static void sfadxt_CheckStat(SfdHandle *handle, int input_size) {
    SfadxtWork *work;
    ADXTHandle *decoder;
    int status;
    int error;
    SFTST_Work *test;

    work = SFADXT_WORK(handle);
    test = SFADXT_TEST(handle);
    decoder = work->decoder;
    status = ADXT_GetStat(decoder);
    error = ADXT_GetErrCode(decoder);

    if (error != 0) {
        lbl_12_bss_698C = error;
    }
    if (fn_12_2D73C(handle, 0x1A) == 0) {
        error = 0;
    }
    switch (error) {
    case -1:
        fn_12_24A88(handle, 0xFF000C08);
        break;
    case -2:
        fn_12_24A88(handle, 0xFF000C09);
        break;
    case 0:
        break;
    default:
        fn_12_24A88(handle, 0xFF000C07);
        break;
    }
    if (status == 4 || status == 5) {
        fn_12_309B0(test, 0);
    }
    if (status == 5 || error != 0) {
        fn_12_21D40(handle, handle->transports[3].parameter_14, 1);
    }
    if (fn_12_21D30(handle, handle->transports[3].parameter_10) == 1 && input_size == 0 && work->copied_bytes == 0) {
        fn_12_21D40(handle, handle->transports[3].parameter_14, 1);
    }
}

static SfdSeeAudio *sfadxt_GetSeek(SfdHandle *handle, SfadxtWork *work) {
    SfdSeeWork *see = handle->seek_state.work;

    if (see == 0) {
        return 0;
    }
    if (work->seek_depth > 0) {
        return 0;
    }
    return &see->audio;
}

static int sfadxt_IsDecoded(ADXTHandle *decoder) {
    int status = ADXT_GetStat(decoder);

    if (status == 0 || status == 1) {
        return 0;
    }
    return 1;
}

static void sfadxt_AnalyAhdr(SfdHandle *handle) {
    SfdSeeAudio *seek = sfadxt_GetSeek(handle, SFADXT_WORK(handle));
    SfadxtWork *work = SFADXT_WORK(handle);

    if (seek != 0 && seek->active == 0) {
        ADXTHandle *decoder = work->decoder;

        if (sfadxt_IsDecoded(decoder)) {
            seek->sample_rate = ADXT_GetSfreq(decoder);
            seek->sample_count = ADXT_GetNumSmpl(decoder);
            seek->channel_count = ADXT_GetNumChan(decoder);
            seek->byte_rate = seek->sample_rate * seek->channel_count * 9 / 16;
            seek->field_08 = 1;
            seek->active = 1;
        }
    }
}

static void sfadxt_UpdateSvrFreq(SfdHandle *handle) {
    SfadxtWork *work = SFADXT_WORK(handle);
    ADXTHandle *decoder = work->decoder;
    int frequency = fn_12_2D73C(handle, 0x1B);

    if (work->server_frequency != frequency) {
        work->server_frequency = frequency;
        ADXT_SetSvrFreq(decoder, frequency);
    }
}

static void sfadxt_WriteTotSmpl(SfdHandle *handle) {
    ADXTHandle *decoder = SFADXT_WORK(handle)->decoder;

    if (handle->timer_state.window_fields[1] == handle->timer_state.window_fields[2]) {
        int samples = ADXT_GetNumSmpl(decoder);
        int sample_rate = ADXT_GetSfreq(decoder);

        if (samples > 0 && sample_rate > 0) {
            fn_12_23078(handle, samples, sample_rate);
        }
    }
}

/* sfadxt_ExecServerSub */
int fn_12_2105C(SfdHandle *handle) {
    int result;
    int input_size;

    if (fn_12_2D73C(handle, 6) == 0) {
        return 0;
    }
    if (fn_12_21D30(handle, handle->transports[3].parameter_14) == 1) {
        return 0;
    }
    result = sfadxt_Transfer(handle, &input_size);
    sfadxt_PrepOut(handle);
    sfadxt_CheckStat(handle, input_size);
    sfadxt_AnalyAhdr(handle);
    sfadxt_UpdateSvrFreq(handle);
    sfadxt_WriteTotSmpl(handle);
    return result;
}

/* sfadxt_CopyData */
void fn_12_20F4C(SfdHandle *handle, const u8 *data, int size, int *consumed) {
    SfadxtWork *work = SFADXT_WORK(handle);
    SJ *sj = work->stream_joint;
    SJCK chunk;
    SJCK rest;
    u8 *destination;
    int copy_size;

    sj->interface->get_chunk(sj, 0, work->parameters.stream_buffer_size, &chunk);
    destination = chunk.data;
    copy_size = size < chunk.len ? size : chunk.len;
    copy_size = copy_size < 0x19000 ? copy_size : 0x19000;
    fn_12_57F0(destination, data, copy_size);
    if (copy_size == 0) {
        sj->interface->unget_chunk(sj, 0, &chunk);
    } else {
        SJ_SplitChunk(&chunk, copy_size, &chunk, &rest);
        sj->interface->put_chunk(sj, 1, &chunk);
        sj->interface->unget_chunk(sj, 0, &rest);
    }
    work->copied_bytes += copy_size;
    *consumed = copy_size;
}

static int sfadxt_GetAudioInf(SfdHandle *handle, int *channels, int *sample_rate) {
    SfadxtWork *work = SFADXT_WORK(handle);
    SfdSeeAudio *seek = sfadxt_GetSeek(handle, work);

    if (seek == 0) {
        return -1;
    }
    *channels = seek->channel_count;
    *sample_rate = seek->sample_rate;
    return 0;
}

static int sfadxt_SearchEndcode(const u8 *data, int limit, int *found) {
    const u8 *position;
    int scanned;
    int end_size;

    position = data;
    *found = 0;
    for (scanned = 0; scanned < limit; scanned += 0x12) {
        if (ADXT_IsEndcode(position, 0x12, &end_size) != 0) {
            *found = 1;
            break;
        }
        position += 0x12;
    }
    return scanned;
}

/* sfadxt_AdjustSync */
void fn_12_20CE8(SfdHandle *handle, const u8 *data, int size, int *consumed) {
    int block_size;
    int bytes_per_frame;
    int excluded;
    int bytes_remaining;
    int channels;
    int found;
    SfdTimerState *timer;
    int video_start;
    int audio_start;
    int sample_rate;
    int scanned;
    int available;
    int end_size;
    int active;
    int difference;
    SfadxtWork *work;
    int inserted;
    int samples;

    *consumed = 0;
    timer = &handle->timer_state;
    work = SFADXT_WORK(handle);
    if (sfadxt_GetAudioInf(handle, &channels, &sample_rate) != 0) {
        work->copy = fn_12_20F4C;
        return;
    }
    audio_start = fn_12_2EA6C(timer, sample_rate);
    if (audio_start < 0) {
        return;
    }
    if (fn_12_2D73C(handle, 5) == 0) {
        fn_12_2E9E4(timer, audio_start, sample_rate);
        work->copy = fn_12_20F4C;
        return;
    }
    video_start = fn_12_2E9F0(timer, sample_rate, &active);
    if (video_start < 0) {
        return;
    }
    fn_12_2E9E4(timer, video_start, sample_rate);
    excluded = 0;
    difference = (video_start - audio_start) - work->sample_offset;
    if (difference >= 0) {
        found = 0;
        bytes_remaining = difference / 32 * channels * 0x12;
        if (bytes_remaining > 0) {
            bytes_per_frame = channels * 0x12;
            block_size = bytes_remaining;
            available = size / bytes_per_frame * channels * 0x12;
            if (available < bytes_remaining) {
                block_size = available;
            }
            scanned = sfadxt_SearchEndcode(data, block_size, &found);
            work->sample_offset = work->sample_offset + scanned / bytes_per_frame * 32;
            excluded = scanned;
            bytes_remaining -= block_size;
        }
        if (bytes_remaining <= 0 && active != 0) {
            work->copy = fn_12_20F4C;
            found = ADXT_IsEndcode(data, size, &end_size);
        }
        if (found != 0) {
            fn_12_2D7DC(handle, 6, 0);
        }
    } else {
        if (active != 0) {
            samples = (-difference) / 32 * 32;
            if (samples > 0) {
                inserted = ADXT_InsertSilence(SFADXT_WORK(handle)->decoder, channels, samples);
                samples -= inserted;
                work->sample_offset -= inserted;
            }
            if (samples <= 0) {
                work->copy = fn_12_20F4C;
            }
        }
    }
    *consumed = excluded;
}

static int sfadxt_SearchFrmTop(SfdHandle *handle, const u8 *data, int size) {
    const u8 *offset;
    const u8 *position;
    const u8 *end;
    const u8 *latest_offset;
    u32 latest_end;
    int found;
    const u8 *limit;

    found = 0;
    offset = data;
    latest_end = 0;
    end = data + size;
    latest_offset = 0;
    limit = data + 0x24;
    while (offset < limit) {
        position = offset;
        found = 0;
        while (position < end) {
            if ((s8)*position < 0) {
                int end_size;

                found = 1;
                if (ADXT_IsEndcode(position, 0x12, &end_size) != 0 && latest_end < (u32)position) {
                    latest_end = (u32)position;
                    latest_offset = offset;
                }
                break;
            }
            position += 0x12;
        }
        if (found == 0) {
            break;
        }
        offset += 2;
    }
    if (found != 0) {
        if (latest_offset == 0) {
            fn_12_24A88(handle, 0xFF000C0A);
            offset = data;
        } else {
            offset = latest_offset;
        }
    }
    return offset - data;
}

/* sfadxt_ExcludeHdr */
void fn_12_20B90(SfdHandle *handle, const u8 *data, int size, int *consumed) {
    SfadxtWork *work;
    int excluded;
    int header_size;

    *consumed = 0;
    work = SFADXT_WORK(handle);
    if (size < 0x120) {
        return;
    }
    if (ADXT_IsHeader(data, size, &header_size) != 0) {
        excluded = header_size;
    } else if (fn_12_23F34(handle) >= 108) {
        excluded = 0;
    } else {
        excluded = sfadxt_SearchFrmTop(handle, data, size);
    }
    work->copy = fn_12_20CE8;
    *consumed = excluded;
}

/* sfadxt_ExcludeSilence */
void fn_12_20A7C(SfdHandle *handle, const u8 *data, int size, int *consumed) {
    SfadxtWork *work;
    int excluded;
    const u8 *position;
    int channels;
    int sample_rate;

    *consumed = 0;
    work = SFADXT_WORK(handle);
    if (fn_12_23F34(handle) >= 108) {
        work->copy = fn_12_20B90;
        return;
    }
    position = data;
    excluded = 0;
    while (excluded < size - 0x12) {
        if (memcmp(position, lbl_12_rodata_A50, 0x12) != 0) {
            work->copy = fn_12_20B90;
            break;
        }
        position += 0x12;
        excluded += 0x12;
    }
    *consumed = excluded;
    if (sfadxt_GetAudioInf(handle, &channels, &sample_rate) == 0) {
        work->sample_offset += (excluded / (channels * 0x12)) * 32;
    }
}

/* SFADXT_PauseOn */
static void sfadxt_PauseOn(SfdHandle *handle) {
    SfadxtWork *work = SFADXT_WORK(handle);
    ADXTHandle *decoder = work->decoder;

    work->paused = 1;
    ADXT_Pause(decoder, 1);
    fn_12_309B8(SFADXT_TEST(handle), 1);
}

static ADXTHandle *sfadxt_CreateAdxt(SfadxtWork *work) {
    ADXTHandle *decoder;

    if (fn_12_2B348() != 1) {
        decoder = ADXT_Create(work->parameters.maximum_channels, work->parameters.decoder_buffer,
                              work->parameters.decoder_buffer_size);
    } else {
        decoder = (ADXTHandle *)lbl_12_bss_7C64.retained_adxt;
    }
    if (decoder == 0) {
        return 0;
    }
    ADXT_SetAutoRcvr(decoder, 0);
    ADXGC_SetAdjsfreqFlg(decoder, 1);
    return decoder;
}

int fn_12_206B8(SfdHandle *handle, SfadxtWork *work);
int fn_12_205BC(SfdHandle *handle, int *value, int *scale);

static int sfadxt_CreateSub(SfdHandle *handle) {
    SfadxtWork *work = (SfadxtWork *)handle->adxt_work;
    ADXTHandle *decoder;
    SJ *sj;
    SfdAudioOutput *output;
    int result;

    handle->transports[3].context = work;
    result = fn_12_206B8(handle, work);
    if (result != 0) {
        return result;
    }
    decoder = sfadxt_CreateAdxt(work);
    if (decoder == 0) {
        return fn_12_24A88(handle, 0xFF000C04);
    }
    sj = SJRBF_Create(work->parameters.stream_buffer, work->parameters.stream_buffer_size,
                     work->parameters.stream_buffer_extra_size);
    if (sj == 0) {
        return fn_12_24A88(handle, 0xFF000C05);
    }
    work->decoder = decoder;
    work->stream_joint = sj;
    output = &handle->audio_output;
    handle->transports[7].context = output;
    output->context = decoder->rna;
    output->set_pan = fn_12_215CC;
    output->get_pan = fn_12_215A4;
    output->set_volume = fn_12_2157C;
    output->get_volume = fn_12_21554;
    output->set_speed = fn_12_214B0;
    ADXT_StartSj(decoder, sj);
    sfadxt_PauseOn(handle);
    fn_12_2E41C(handle, fn_12_205BC, 2);
    fn_12_2D7DC(handle, 15, 2);
    return 0;
}

/* SFADXT_Create */
int fn_12_208C4(SfdHandle *handle) {
    if (fn_12_2D73C(handle, 6) == 0) {
        return 0;
    }
    return sfadxt_CreateSub(handle);
}

/* sfadxt_InitInf */
int fn_12_206B8(SfdHandle *handle, SfadxtWork *work) {
    SFTST_Work *test;
    SFTST_Time tolerance;
    SFTST_Time excess_error;
    SFTST_Time adjustment_start;
    SFTST_Time adjustment_offset;

    if (lbl_12_bss_6990.stream_buffer == 0 || lbl_12_bss_6990.decoder_buffer == 0) {
        return fn_12_24A88(handle, 0xFF000C06);
    }
    work->parameters = lbl_12_bss_6990;
    work->decoder = 0;
    work->stream_joint = 0;
    work->maximum_time_value = -1;
    work->maximum_time_scale = 1;
    work->paused = 0;
    work->discarded_samples = 0;
    work->header_inserted = 0;
    work->sample_offset = 0;
    work->copy = fn_12_20F4C;
    work->seek_depth = 0;
    work->server_frequency = -1;
    work->copied_bytes = 0;
    test = SFADXT_TEST(handle);
    tolerance.value = fn_12_2D73C(handle, 0x3F);
    tolerance.scale = 1000000;
    excess_error.value = fn_12_2D73C(handle, 0x40);
    excess_error.scale = 1000000;
    adjustment_start.value = fn_12_2D73C(handle, 0x41);
    adjustment_start.scale = 1000000;
    adjustment_offset.value = fn_12_2D73C(handle, 0x42);
    adjustment_offset.scale = 1000000;
    SFTST_Create(test);
    fn_12_30A20(test, fn_12_2D73C(handle, 0x48));
    fn_12_30A0C(test, &tolerance);
    fn_12_309F8(test, &excess_error);
    fn_12_309E4(test, &adjustment_start);
    fn_12_309D0(test, &adjustment_offset);
    fn_12_309C0(test, fn_12_2D73C(handle, 0x3E));
    fn_12_33604(fn_12_2D73C(handle, 0x3D));
    return 0;
}

static void sfadxt_UpdateTime(SfadxtWork *work, ADXTHandle *decoder, SFTST_Work *test) {
    s32 value;
    s32 scale;
    SFTST_Time master;
    SFTST_Time sample;
    SFTST_Time output;
    int count;
    int unit;

    lbl_12_bss_6988 = ADXT_GetStat(decoder);
    ADXT_GetTime(decoder, &value, &scale);
    master.value = value;
    master.scale = scale;
    sample.value = fn_12_335B8();
    sample.scale = fn_12_335A4();
    fn_12_2FE60(test, &master, &sample, &output);
    count = output.value;
    unit = output.scale;
    if (work->maximum_time_value < count) {
        work->maximum_time_value = count;
        work->maximum_time_scale = unit;
    }
}

/* sfadxt_GetTime */
int fn_12_205BC(SfdHandle *handle, int *value, int *scale) {
    SfadxtWork *work = SFADXT_WORK(handle);
    ADXTHandle *decoder = work->decoder;
    SFTST_Work *test = SFADXT_TEST(handle);

    if (fn_12_2E44C(handle, value, scale) == 0) {
        return 0;
    }
    if (handle->playback_state == 4) {
        sfadxt_UpdateTime(work, decoder, test);
    }
    *value = work->maximum_time_value;
    *scale = work->maximum_time_scale;
    return 0;
}

static int sfadxt_ReleaseAdxt(SfdHandle *handle, ADXTHandle *decoder) {
    if (fn_12_2B348() != 1) {
        ADXT_Destroy(decoder);
        return 0;
    }
    ADXT_Stop(SFADXT_WORK(handle)->decoder);
    lbl_12_bss_7C64.retained_adxt = (int)decoder;
    return 0;
}

/* SFADXT_Destroy */
int fn_12_204DC(SfdHandle *handle) {
    SfadxtWork *work = SFADXT_WORK(handle);
    ADXTHandle *decoder = work->decoder;
    SJ *sj = work->stream_joint;
    int result;

    if (decoder == 0) {
        return 0;
    }
    lbl_12_bss_6990 = work->parameters;
    result = sfadxt_ReleaseAdxt(handle, decoder);
    sj->interface->destroy(sj);
    return result;
}

/* SFADXT_Standby */
int fn_12_204D4(SfdHandle *handle) {
    return 0;
}

/* SFADXT_Start */
int fn_12_20474(SfdHandle *handle) {
    ADXTHandle *decoder;
    SfadxtWork *work;
    SFTST_Work *test;

    work = SFADXT_WORK(handle);
    decoder = work->decoder;
    test = SFADXT_TEST(handle);
    work->paused = 0;
    if (handle->paused != 1) {
        ADXT_Pause(decoder, 0);
        fn_12_309B8(test, 0);
    }
    return 0;
}

/* SFADXT_Stop */
int fn_12_20448(SfdHandle *handle) {
    ADXT_Stop(SFADXT_WORK(handle)->decoder);
    return 0;
}

static void sfadxt_PauseOff(SfdHandle *handle) {
    SfadxtWork *work = SFADXT_WORK(handle);
    ADXTHandle *decoder = work->decoder;
    SFTST_Work *test = SFADXT_TEST(handle);

    if (work->paused != 1) {
        ADXT_Pause(decoder, 0);
        fn_12_309B8(test, 0);
    }
}

/* SFADXT_Pause */
int fn_12_202FC(SfdHandle *handle, int state) {
    SfadxtWork *work = SFADXT_WORK(handle);
    ADXTHandle *decoder = work->decoder;

    switch (state) {
    case 0:
        work->discarded_samples = 0;
        sfadxt_PauseOff(handle);
        break;
    case 1:
        ADXT_Pause(decoder, 1);
        fn_12_309B8(SFADXT_TEST(handle), 1);
        break;
    case 2:
        if (sfadxt_IsDecoded(decoder)) {
            int sample_rate = ADXT_GetSfreq(decoder);
            int scale;
            int value;
            int samples;
            int requested;
            SFTST_Time elapsed;

            SFTIM_GetTimeOneFrmVideo(handle, &value, &scale);
            samples = UTY_MulDiv(sample_rate, value, scale);
            requested = samples + work->discarded_samples;
            work->discarded_samples = requested - ADXT_DiscardSmpl(decoder, requested);
            elapsed.value = samples;
            elapsed.scale = sample_rate;
            fn_12_30930(SFADXT_TEST(handle), &elapsed);
        }
        break;
    }
    return 0;
}

/* SFADXT_GetWrite */
int fn_12_202D4(SfdHandle *handle, void *transfer) {
    return fn_12_24A88(handle, 0xFF000C03);
}

/* SFADXT_AddWrite */
int fn_12_202AC(SfdHandle *handle, int parameter, int value) {
    return fn_12_24A88(handle, 0xFF000C03);
}

/* SFADXT_GetRead */
int fn_12_20284(SfdHandle *handle, void *transfer) {
    return fn_12_24A88(handle, 0xFF000C03);
}

/* SFADXT_AddRead */
int fn_12_2025C(SfdHandle *handle, int parameter, int value) {
    return fn_12_24A88(handle, 0xFF000C03);
}

/* SFADXT_Seek */
int fn_12_2018C(SfdHandle *handle, int parameter, int value) {
    SfadxtWork *work = SFADXT_WORK(handle);
    SfdSeeAudio *seek = sfadxt_GetSeek(handle, work);
    ADXTHandle *decoder;

    if (seek == 0) {
        return 0;
    }
    decoder = work->decoder;
    if (work->header_inserted != 0) {
        return 0;
    }
    if (seek->active == 0) {
        return 0;
    }
    ADXT_InsertHdrSfa(decoder, seek->channel_count, seek->sample_rate, seek->sample_count);
    ADXT_SetTimeOfst(decoder, 0);
    work->header_inserted = 1;
    work->copy = fn_12_20A7C;
    return 0;
}
