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
double log(double value);                                         /* log */
int strncmp(const char *a, const char *b, u32 size);
int memcmp(const void *a, const void *b, u32 size);
unsigned int UTY_MulDiv(int multiplicand, int multiplier, int divisor);

int SFBUF_RingGetSj(SfdHandle *handle, int index, SJ **output);              /* SFBUF_RingGetSj */
int SFBUF_RingAddRead(SfdHandle *handle, int index, int amount);               /* SFBUF_RingAddRead */
int SFBUF_RingGetRead(SfdHandle *handle, int index, SfdBufferTransfer *transfer); /* SFBUF_RingGetRead */
int SFCON_WriteTotSmplQue(SfdHandle *handle, int samples, int sample_rate);        /* SFCON_WriteTotSmplQue */
int sfhds_GetMuxVersion(SfdHandle *handle);                                      /* SFHDS_GetMuxVerNum */
int SFPLY_GetResetFlg(void);                                                   /* SFPLY_GetResetFlg */
void SFTIM_GetTimeOneFrmVideo(SfdHandle *handle, int *value, int *scale);
void SFTIM_SetTimeFn(SfdHandle *handle, SfdTimeSourceFn callback, int index); /* SFTIM_SetTimeFn */
int SFTIM_ChkRegularTime(SfdHandle *handle, int *value, int *scale);              /* SFTIM_ChkRegularTime */
void SFTIM_SetStartTime(SfdTimerState *state, int value, int scale);            /* SFTIM_SetStartTime */
int SFTIM_GetVideoStartSample(SfdTimerState *state, int sample_rate, int *active);     /* SFTIM_GetVideoStartSample */
int SFTIM_GetAudioStartSample(SfdTimerState *state, int sample_rate);                  /* SFTIM_GetAudioStartSample */
void SFTST_Calc(SFTST_Work *work, SFTST_Time *master, SFTST_Time *sample, SFTST_Time *output); /* SFTST_Calc */
void SFTST_GoNextFrame(SFTST_Work *work, SFTST_Time *elapsed);                 /* SFTST_GoNextFrame */
void SFTST_SetAdjFlg(SFTST_Work *work, int value);                           /* SFTST_SetAdjFlg */
void SFTST_Pause(SFTST_Work *work, int value);                           /* SFTST_Pause */
void SFTST_SetMovaveRange(SFTST_Work *work, int value);                           /* SFTST_SetMovaveRange */
void SFTST_SetAdjPoff(SFTST_Work *work, SFTST_Time *value);                   /* SFTST_SetAdjPoff */
void SFTST_SetAdjStart(SFTST_Work *work, SFTST_Time *value);                   /* SFTST_SetAdjStart */
void SFTST_SetExcessErr(SFTST_Work *work, SFTST_Time *value);                   /* SFTST_SetExcessErr */
void SFTST_SetTolerance(SFTST_Work *work, SFTST_Time *value);                   /* SFTST_SetTolerance */
void SFTST_SetTstFlg(SFTST_Work *work, int value);                           /* SFTST_SetTstFlg */
s64 UTY_TmrGetFreq(void);                                                   /* UTY_GetTmrUnit */
s64 UTY_TmrGetTick(void);                                                   /* UTY_GetTmr */
void UTY_TmrSetMovieId(int kind);                                              /* UTY_InitTmr */
void UTY_MemsetD(u32 *destination, u32 value, u32 count);                /* UTY_MemsetDword */
void *MEM_Copy(void *destination, const void *source, u32 size);       /* MEM_Copy */

int SFADXT_Init(SfdHandle *handle);
int SFADXT_Finish(SfdHandle *handle);
int SFADXT_ExecServer(SfdHandle *handle);
int SFADXT_Create(SfdHandle *handle);
int SFADXT_Destroy(SfdHandle *handle);
int SFADXT_Standby(SfdHandle *handle);
int SFADXT_Start(SfdHandle *handle);
int SFADXT_Stop(SfdHandle *handle);
int SFADXT_Pause(SfdHandle *handle, int state);
int SFADXT_GetWrite(SfdHandle *handle, void *transfer);
int SFADXT_AddWrite(SfdHandle *handle, int parameter, int value);
int SFADXT_GetRead(SfdHandle *handle, void *transfer);
int SFADXT_AddRead(SfdHandle *handle, int parameter, int value);
int SFADXT_Seek(SfdHandle *handle, int parameter, int value);

/* SFD_tr_ad_adxt */
const SfdTransportInterface lbl_12_rodata_A18 = {
    SFADXT_Init, SFADXT_Finish, SFADXT_ExecServer, SFADXT_Create, SFADXT_Destroy, SFADXT_Standby, SFADXT_Start,
    SFADXT_Stop, SFADXT_Pause, SFADXT_GetWrite, SFADXT_AddWrite, SFADXT_GetRead, SFADXT_AddRead, SFADXT_Seek,
};

/* sfadxt_silence */
const u8 lbl_12_rodata_A50[0x12] = {0};

int lbl_12_bss_6988 = 0;             /* sfadxt_stat */
int lbl_12_bss_698C = 0;             /* sfadxt_adxterr */
SfdAdxtParameters lbl_12_bss_6990;   /* sfadxt_para */

int SFADXT_IsHeader(const u8 *data, int size, int *header_size) {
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

void SFADXT_SetOutPan(SfdHandle *handle, int channel, int pan, SfdAudioOutput *output) {
    ADXT_SetOutPan(SFADXT_WORK(handle)->decoder, channel, pan);
}

int SFADXT_GetOutPan(SfdHandle *handle, int channel, SfdAudioOutput *output) {
    return ADXT_GetOutPan(SFADXT_WORK(handle)->decoder, channel);
}

void SFADXT_SetOutVol(SfdHandle *handle, int volume, SfdAudioOutput *output) {
    ADXT_SetOutVol(SFADXT_WORK(handle)->decoder, volume);
}

int SFADXT_GetOutVol(SfdHandle *handle, SfdAudioOutput *output) {
    return ADXT_GetOutVol(SFADXT_WORK(handle)->decoder);
}

void SFADXT_SetSpeed(SfdHandle *handle, int speed) {
    float transpose;
    int semitones;
    int cents;

    transpose = 1731.234f * ((float)log(speed) - 6.9077554f);
    semitones = 0.01f * transpose;
    cents = (int)transpose - semitones * 100;
    ADXT_SetTranspose(SFADXT_WORK(handle)->decoder, semitones, cents);
}

void SFD_SetAdxtPara(SfdAdxtParameters *parameters) {
    lbl_12_bss_6990.stream_buffer_size = parameters->stream_buffer_size;
    lbl_12_bss_6990.stream_buffer_extra_size = parameters->stream_buffer_extra_size;
    lbl_12_bss_6990.stream_buffer = (void *)(((uintptr_t)parameters->stream_buffer + 0x1F) & ~0x1F);
    lbl_12_bss_6990.maximum_channels = parameters->maximum_channels;
    lbl_12_bss_6990.decoder_work_size = parameters->decoder_work_size;
    lbl_12_bss_6990.decoder_buffer_size = parameters->decoder_buffer_size;
    lbl_12_bss_6990.decoder_buffer = (void *)(((uintptr_t)parameters->decoder_buffer + 0x1F) & ~0x1F);
}

int SFADXT_Init(SfdHandle *handle) {
    ADXT_Init();
    SFA_Init();
    UTY_MemsetD((u32 *)&lbl_12_bss_6990, 0, sizeof(lbl_12_bss_6990) / sizeof(u32));
    return 0;
}

int SFADXT_Finish(SfdHandle *handle) {
    SFA_Finish();
    ADXT_Finish();
    return 0;
}

int sfadxt_ExecServerSub(SfdHandle *handle);

int SFADXT_ExecServer(SfdHandle *handle) {
    return sfadxt_ExecServerSub(handle);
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
    result = SFBUF_RingGetRead(handle, handle->transports[3].parameter_10, &transfer);
    data = transfer.chunks[0].data;
    size = transfer.chunks[0].len;
    if (result != 0) {
        return result;
    }
    *input_size = size;
    work->copy(handle, data, size, &consumed);
    result = SFBUF_RingAddRead(handle, handle->transports[3].parameter_10, consumed);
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

    if (SFBUF_GetPrepFlg(handle, output) != 1 && SFBUF_GetPrepFlg(handle, input) == 1) {
        int playing = sfadxt_IsPlaying(handle);

        if (playing) {
            SFBUF_SetPrepFlg(handle, output, 1);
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
    if (SFSET_GetCond(handle, 0x1A) == 0) {
        error = 0;
    }
    switch (error) {
    case -1:
        sflib_RecordError(handle, 0xFF000C08);
        break;
    case -2:
        sflib_RecordError(handle, 0xFF000C09);
        break;
    case 0:
        break;
    default:
        sflib_RecordError(handle, 0xFF000C07);
        break;
    }
    if (status == 4 || status == 5) {
        SFTST_SetAdjFlg(test, 0);
    }
    if (status == 5 || error != 0) {
        SFBUF_SetTermFlg(handle, handle->transports[3].parameter_14, 1);
    }
    if (SFBUF_GetTermFlg(handle, handle->transports[3].parameter_10) == 1 && input_size == 0 && work->copied_bytes == 0) {
        SFBUF_SetTermFlg(handle, handle->transports[3].parameter_14, 1);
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
    int frequency = SFSET_GetCond(handle, 0x1B);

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
            SFCON_WriteTotSmplQue(handle, samples, sample_rate);
        }
    }
}

int sfadxt_ExecServerSub(SfdHandle *handle) {
    int result;
    int input_size;

    if (SFSET_GetCond(handle, 6) == 0) {
        return 0;
    }
    if (SFBUF_GetTermFlg(handle, handle->transports[3].parameter_14) == 1) {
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

void sfadxt_CopyData(SfdHandle *handle, const u8 *data, int size, int *consumed) {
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
    MEM_Copy(destination, data, copy_size);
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

void sfadxt_AdjustSync(SfdHandle *handle, const u8 *data, int size, int *consumed) {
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
        work->copy = sfadxt_CopyData;
        return;
    }
    audio_start = SFTIM_GetAudioStartSample(timer, sample_rate);
    if (audio_start < 0) {
        return;
    }
    if (SFSET_GetCond(handle, 5) == 0) {
        SFTIM_SetStartTime(timer, audio_start, sample_rate);
        work->copy = sfadxt_CopyData;
        return;
    }
    video_start = SFTIM_GetVideoStartSample(timer, sample_rate, &active);
    if (video_start < 0) {
        return;
    }
    SFTIM_SetStartTime(timer, video_start, sample_rate);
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
            work->copy = sfadxt_CopyData;
            found = ADXT_IsEndcode(data, size, &end_size);
        }
        if (found != 0) {
            SFSET_SetCond(handle, 6, 0);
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
                work->copy = sfadxt_CopyData;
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
    uintptr_t latest_end;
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
                if (ADXT_IsEndcode(position, 0x12, &end_size) != 0 && latest_end < (uintptr_t)position) {
                    latest_end = (uintptr_t)position;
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
            sflib_RecordError(handle, 0xFF000C0A);
            offset = data;
        } else {
            offset = latest_offset;
        }
    }
    return offset - data;
}

void sfadxt_ExcludeHdr(SfdHandle *handle, const u8 *data, int size, int *consumed) {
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
    } else if (sfhds_GetMuxVersion(handle) >= 108) {
        excluded = 0;
    } else {
        excluded = sfadxt_SearchFrmTop(handle, data, size);
    }
    work->copy = sfadxt_AdjustSync;
    *consumed = excluded;
}

void sfadxt_ExcludeSilence(SfdHandle *handle, const u8 *data, int size, int *consumed) {
    SfadxtWork *work;
    int excluded;
    const u8 *position;
    int channels;
    int sample_rate;

    *consumed = 0;
    work = SFADXT_WORK(handle);
    if (sfhds_GetMuxVersion(handle) >= 108) {
        work->copy = sfadxt_ExcludeHdr;
        return;
    }
    position = data;
    excluded = 0;
    while (excluded < size - 0x12) {
        if (memcmp(position, lbl_12_rodata_A50, 0x12) != 0) {
            work->copy = sfadxt_ExcludeHdr;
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
    SFTST_Pause(SFADXT_TEST(handle), 1);
}

static ADXTHandle *sfadxt_CreateAdxt(SfadxtWork *work) {
    ADXTHandle *decoder;

    if (SFPLY_GetResetFlg() != 1) {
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

int sfadxt_InitInf(SfdHandle *handle, SfadxtWork *work);
int sfadxt_GetTime(SfdHandle *handle, int *value, int *scale);

static int sfadxt_CreateSub(SfdHandle *handle) {
    SfadxtWork *work = (SfadxtWork *)handle->adxt_work;
    ADXTHandle *decoder;
    SJ *sj;
    SfdAudioOutput *output;
    int result;

    handle->transports[3].context = work;
    result = sfadxt_InitInf(handle, work);
    if (result != 0) {
        return result;
    }
    decoder = sfadxt_CreateAdxt(work);
    if (decoder == 0) {
        return sflib_RecordError(handle, 0xFF000C04);
    }
    sj = SJRBF_Create(work->parameters.stream_buffer, work->parameters.stream_buffer_size,
                     work->parameters.stream_buffer_extra_size);
    if (sj == 0) {
        return sflib_RecordError(handle, 0xFF000C05);
    }
    work->decoder = decoder;
    work->stream_joint = sj;
    output = &handle->audio_output;
    handle->transports[7].context = output;
    output->context = decoder->rna;
    output->set_pan = SFADXT_SetOutPan;
    output->get_pan = SFADXT_GetOutPan;
    output->set_volume = SFADXT_SetOutVol;
    output->get_volume = SFADXT_GetOutVol;
    output->set_speed = SFADXT_SetSpeed;
    ADXT_StartSj(decoder, sj);
    sfadxt_PauseOn(handle);
    SFTIM_SetTimeFn(handle, sfadxt_GetTime, 2);
    SFSET_SetCond(handle, 15, 2);
    return 0;
}

int SFADXT_Create(SfdHandle *handle) {
    if (SFSET_GetCond(handle, 6) == 0) {
        return 0;
    }
    return sfadxt_CreateSub(handle);
}

int sfadxt_InitInf(SfdHandle *handle, SfadxtWork *work) {
    SFTST_Work *test;
    SFTST_Time tolerance;
    SFTST_Time excess_error;
    SFTST_Time adjustment_start;
    SFTST_Time adjustment_offset;

    if (lbl_12_bss_6990.stream_buffer == 0 || lbl_12_bss_6990.decoder_buffer == 0) {
        return sflib_RecordError(handle, 0xFF000C06);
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
    work->copy = sfadxt_CopyData;
    work->seek_depth = 0;
    work->server_frequency = -1;
    work->copied_bytes = 0;
    test = SFADXT_TEST(handle);
    tolerance.value = SFSET_GetCond(handle, 0x3F);
    tolerance.scale = 1000000;
    excess_error.value = SFSET_GetCond(handle, 0x40);
    excess_error.scale = 1000000;
    adjustment_start.value = SFSET_GetCond(handle, 0x41);
    adjustment_start.scale = 1000000;
    adjustment_offset.value = SFSET_GetCond(handle, 0x42);
    adjustment_offset.scale = 1000000;
    SFTST_Create(test);
    SFTST_SetTstFlg(test, SFSET_GetCond(handle, 0x48));
    SFTST_SetTolerance(test, &tolerance);
    SFTST_SetExcessErr(test, &excess_error);
    SFTST_SetAdjStart(test, &adjustment_start);
    SFTST_SetAdjPoff(test, &adjustment_offset);
    SFTST_SetMovaveRange(test, SFSET_GetCond(handle, 0x3E));
    UTY_TmrSetMovieId(SFSET_GetCond(handle, 0x3D));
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
    sample.value = UTY_TmrGetTick();
    sample.scale = UTY_TmrGetFreq();
    SFTST_Calc(test, &master, &sample, &output);
    count = output.value;
    unit = output.scale;
    if (work->maximum_time_value < count) {
        work->maximum_time_value = count;
        work->maximum_time_scale = unit;
    }
}

int sfadxt_GetTime(SfdHandle *handle, int *value, int *scale) {
    SfadxtWork *work = SFADXT_WORK(handle);
    ADXTHandle *decoder = work->decoder;
    SFTST_Work *test = SFADXT_TEST(handle);

    if (SFTIM_ChkRegularTime(handle, value, scale) == 0) {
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
    if (SFPLY_GetResetFlg() != 1) {
        ADXT_Destroy(decoder);
        return 0;
    }
    ADXT_Stop(SFADXT_WORK(handle)->decoder);
    lbl_12_bss_7C64.retained_adxt = (int)decoder;
    return 0;
}

int SFADXT_Destroy(SfdHandle *handle) {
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

int SFADXT_Standby(SfdHandle *handle) {
    return 0;
}

int SFADXT_Start(SfdHandle *handle) {
    ADXTHandle *decoder;
    SfadxtWork *work;
    SFTST_Work *test;

    work = SFADXT_WORK(handle);
    decoder = work->decoder;
    test = SFADXT_TEST(handle);
    work->paused = 0;
    if (handle->paused != 1) {
        ADXT_Pause(decoder, 0);
        SFTST_Pause(test, 0);
    }
    return 0;
}

int SFADXT_Stop(SfdHandle *handle) {
    ADXT_Stop(SFADXT_WORK(handle)->decoder);
    return 0;
}

static void sfadxt_PauseOff(SfdHandle *handle) {
    SfadxtWork *work = SFADXT_WORK(handle);
    ADXTHandle *decoder = work->decoder;
    SFTST_Work *test = SFADXT_TEST(handle);

    if (work->paused != 1) {
        ADXT_Pause(decoder, 0);
        SFTST_Pause(test, 0);
    }
}

int SFADXT_Pause(SfdHandle *handle, int state) {
    SfadxtWork *work = SFADXT_WORK(handle);
    ADXTHandle *decoder = work->decoder;

    switch (state) {
    case 0:
        work->discarded_samples = 0;
        sfadxt_PauseOff(handle);
        break;
    case 1:
        ADXT_Pause(decoder, 1);
        SFTST_Pause(SFADXT_TEST(handle), 1);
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
            SFTST_GoNextFrame(SFADXT_TEST(handle), &elapsed);
        }
        break;
    }
    return 0;
}

int SFADXT_GetWrite(SfdHandle *handle, void *transfer) {
    return sflib_RecordError(handle, 0xFF000C03);
}

int SFADXT_AddWrite(SfdHandle *handle, int parameter, int value) {
    return sflib_RecordError(handle, 0xFF000C03);
}

int SFADXT_GetRead(SfdHandle *handle, void *transfer) {
    return sflib_RecordError(handle, 0xFF000C03);
}

int SFADXT_AddRead(SfdHandle *handle, int parameter, int value) {
    return sflib_RecordError(handle, 0xFF000C03);
}

int SFADXT_Seek(SfdHandle *handle, int parameter, int value) {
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
    work->copy = sfadxt_ExcludeSilence;
    return 0;
}
