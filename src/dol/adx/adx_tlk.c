#include "sofdec/adx_status.h"
#include "sofdec/lsc.h"
#include "types.h"
#include "byte_order.h"
#include "msl/string.h"
#include "sofdec/adxt.h"
#include "sofdec/adx_basic.h"

enum {
    ADXT_MAX_HANDLES = 16,
    ADXT_STREAM_TYPE_MEMORY = 2,
    ADXT_STREAM_TYPE_SJ = 3,
    ADXT_STREAM_TYPE_LINKED = 4,
    ADXT_SECTOR_SIZE = 0x800,
    ADXT_INPUT_EXTRA_SIZE = 0x24,
    ADXT_OUTPUT_SIZE = 0x2000,
    ADXT_OUTPUT_DISTANCE = 0x2060,
    ADXT_DEFAULT_PAN = -128
};

/* CRI's own globals, names and zero initializers from the MK Deception decomp (CC0, adx_tlk.c). Only the
 * explicit "= 0" puts them in .bss in this order, ahead of adx_tlk_unused_four_words, which has no initializer. The six
 * adxt_svrcnt counters have no reader in this build. */
s32 adxt_time_mode = 0;
s32 adxt_tsvr_enter_cnt = 0;
s32 adxt_resync_cnt = 0;
u32 adxt_svrcnt = 0;
u32 adxt_svrcnt_sjd = 0;
u32 adxt_svrcnt_rna = 0;
u32 adxt_svrcnt_adxf = 0;
u32 adxt_svrcnt_adxstm = 0;
u32 adxt_svrcnt_hndl = 0;
void (*adxt_destroy_cbf)(ADXTHandle *handle) = 0;
f32 adxt_time_diff = 0.0f;
s32 adxt_time_unit = 0;
u32 adx_tlk_unused_four_words[4];

extern ADXTHandle adxt_obj[16];
extern s32 adxt_vsync_cnt;
u32 adxt_resync_switch[2] = { 1, 0 };

extern void ADXCRS_Lock(void);
extern void ADXCRS_Unlock(void);
extern void ADXSJD_ExecServer(void);
extern void ADXRNA_ExecServer(void);
extern s32 ADXRNA_DiscardData(AXRNAHandle *rna, s32 samples);
extern void ADXT_ExecHndl(ADXTHandle *adxt);
extern void ADXERR_EntryErrFunc(void (*callback)(void *, const char *), void *object);
extern void ADXERR_CallErrFunc1(const char *message);
extern void ADXRNA_SetPlaySw(AXRNAHandle *rna, s32 enabled);
extern void ADXRNA_SetTransSw(AXRNAHandle *rna, s32 enabled);
extern void ADXRNA_Destroy(AXRNAHandle *rna);
extern s32 ADXRNA_GetNumData(AXRNAHandle *rna);
extern AXRNAHandle *ADXRNA_Create(SJ **inputs, s32 max_channels, void *work);
extern s32 ADXSJD_GetDefOutVol(AdxSjdHandle *handle);
extern void ADXRNA_SetOutVol(AXRNAHandle *rna, s32 volume);
#ifdef __MWERKS__
extern s16 ADXSJD_GetDefPan(AdxSjdHandle *decoder, s32 channel);
#else
extern s32 ADXSJD_GetDefPan(AdxSjdHandle *decoder, s32 channel);
#endif
extern void ADXRNA_SetOutPan(AXRNAHandle *rna, s32 channel, s32 pan);
extern s32 ADXSJD_GetNumChan(AdxSjdHandle *handle);
extern s32 ADXSJD_GetSfreq(AdxSjdHandle *handle);
extern s32 ADXSJD_GetTotalNumSmpl(AdxSjdHandle *handle);
extern s32 ADXSJD_GetOutBps(AdxSjdHandle *handle);
extern s32 ADXSJD_GetDecNumSmpl(AdxSjdHandle *handle);
extern void ADXSJD_Stop(AdxSjdHandle *handle);
extern void ADXSJD_Start(AdxSjdHandle *handle);
extern void ADXSJD_SetInSj(AdxSjdHandle *handle, SJ *input);
extern void ADXSJD_Destroy(AdxSjdHandle *handle);
extern AdxSjdHandle *ADXSJD_Create(SJ *input, s32 channel_count, SJ **output);
extern void ADXSTM_ReleaseFileNw(ADXStream *stream);
extern void ADXSTM_Destroy(ADXStream *stream);
extern ADXStream *ADXSTM_Create(SJ *sj, s32 priority);
extern s32 ADXSTM_SetBufSize(ADXStream *stream, s32 minimum_size, s32 maximum_size);
extern void ADXSTM_SetEos(ADXStream *stream, s32 sector_count);
extern void ADXSTM_EntryEosFunc(ADXStream *, void (*)(void *), ADXTHandle *);
extern u32 ADXSTM_Seek(ADXStream *stream, u32 position);
extern void ADXSTM_StopNw(ADXStream *stream);
extern void ADXSTM_BindFileNw(ADXStream *stream, const char *filename, void *directory, s32 file_offset, s32 file_sectors);
extern s32 ADXSTM_Start(ADXStream *stream);
extern s32 ADXSTM_GetNumSctIbuf(ADXStream *stream);
extern void ADXAMP_Stop(ADX_AMP *amplifier);
extern void ADXAMP_Start(ADX_AMP *amplifier);
extern void ADXAMP_Destroy(ADX_AMP *amplifier);
void ADXT_GetTime(ADXTHandle *handle, s32 *count, s32 *scale);
void ADXT_Stop(ADXTHandle *handle);
extern int ADXT_GetStat(ADXTHandle *adxt);
extern int ADXT_GetNumChan(ADXTHandle *adxt);
extern int ADXT_GetSfreq(ADXTHandle *adxt);
void ADXT_Destroy(ADXTHandle *adxt);

s32 ADXT_InsertSilence(ADXTHandle *handle, s32 channels, s32 samples) {
    s32 requested_bytes;
    SJ *sj;
    s32 block_bytes;
    s32 usable_bytes;
    s32 written_bytes;
    SJCK chunk;
    SJCK remainder;
    sj = handle->input_sj;
    if (handle->input_sj == 0) {
        return 0;
    }
    block_bytes = channels * 18;
    requested_bytes = (samples / 32) * block_bytes;
    sj->interface->get_chunk(sj, 0, requested_bytes, &chunk);
    usable_bytes = (chunk.len / block_bytes) * block_bytes;
    memset(chunk.data, 0, usable_bytes);
    SJ_SplitChunk(&chunk, usable_bytes, &chunk, &remainder);
    written_bytes = usable_bytes;
    sj->interface->put_chunk(sj, 1, &chunk);
    sj->interface->unget_chunk(sj, 0, &remainder);
    requested_bytes -= written_bytes;
    sj->interface->get_chunk(sj, 0, requested_bytes, &chunk);
    usable_bytes = (chunk.len / block_bytes) * block_bytes;
    memset(chunk.data, 0, usable_bytes);
    SJ_SplitChunk(&chunk, usable_bytes, &chunk, &remainder);
    sj->interface->put_chunk(sj, 1, &chunk);
    sj->interface->unget_chunk(sj, 0, &remainder);
    return ((written_bytes + usable_bytes) / block_bytes) * 32;
}

s32 ADXT_IsEndcode(const u8 *data, s32 size, s32 *end_size) {
    if (size < 2) {
        return 0;
    }
    if (BE16(*(const u16 *)data) != 0x8001) {
        return 0;
    }
    *end_size = size;
    return 1;
}

s32 ADXT_IsHeader(const u8 *data, s32 size, s32 *header_size) {
    s32 sample_rate;
    s32 total_samples;
    s32 samples_per_block;
    s16 data_length;
    s8 encoding;
    s8 bits_per_sample;
    s8 block_length;
    s8 channel_count;

    if (size < 2) {
        return 0;
    }
    if (BE16(*(const u16 *)data) != 0x8000) {
        return 0;
    }
    if (ADX_DecodeInfo(data, size, &data_length, &encoding, &bits_per_sample, &block_length, &channel_count,
                       &sample_rate, &total_samples, &samples_per_block) < 0) {
        return 0;
    }
    *header_size = data_length;
    return 1;
}

void ADXT_SetTimeOfst(ADXTHandle *adxt, s32 time_offset) {
    adxt->time_offset = time_offset;
}

static inline void adxt_ExecServers(void) {
    ADXTHandle *entry;
    s32 index;

    ADXCRS_Lock();
    if (adxt_tsvr_enter_cnt != 0) {
        ADXCRS_Unlock();
        return;
    }
    adxt_tsvr_enter_cnt = 1;
    ADXCRS_Unlock();
    ADXCRS_Lock();
    ADXSJD_ExecServer();
    adxt_tsvr_enter_cnt = 2;
    entry = adxt_obj;
    for (index = 0; index < ADXT_MAX_HANDLES; index++, entry++) {
        if (entry->used == 1) {
            ADXT_ExecHndl(entry);
        }
    }
    adxt_tsvr_enter_cnt = 3;
    ADXRNA_ExecServer();
    adxt_tsvr_enter_cnt = 0;
    ADXCRS_Unlock();
}

/* REVIEW NOTE: the link dropped the ADXT functions this game does not call, but their messages stay in .rodata
 * between those of the functions it kept. They are declared here, and before the other functions below, at the
 * places retail has them, as the MK Deception decomp (CC0, adx_tlk.c) declares them. */
static const char adxt_set_key_error[] = "E02080860 ADXT_SetKeyString: parameter error";
static const char adxt_get_dec_samples_error[] = "E02080818 ADXT_GetDecNumSmpl: parameter error";

s32 ADXT_DiscardSmpl(ADXTHandle *handle, s32 samples) {
    s32 discarded;
    s32 count;
    s32 scale;
    s32 saved_time_mode;
    if (handle->paused == 0) {
        return 0;
    }
    discarded = ADXRNA_DiscardData(handle->rna, samples);
    adxt_ExecServers();
    saved_time_mode = adxt_time_mode;
    adxt_time_mode = 0;
    ADXT_GetTime(handle, &count, &scale);
    adxt_time_mode = saved_time_mode;
    handle->playback_time = (adxt_time_unit * ((f32)count / scale));
    handle->playback_start_vsync = adxt_vsync_cnt;
    return discarded;
}

/* ADXT_EntryErrFunc */
void ADXT_EntryErrFunc(void (*callback)(void *object, const char *message), void *object) {
    ADXERR_EntryErrFunc(callback, object);
}

void ADXT_GetTranspose(ADXTHandle *handle, s32 *semitones, s32 *cents) {
}

void ADXT_SetTranspose(ADXTHandle *handle, int semitones, int cents) {
}

s32 ADXT_GetStatPause(ADXTHandle *object) {
    if (object == 0) {
        ADXERR_CallErrFunc1("E02080847 ADXT_GetStatPause: parameter error");
        return 0;
    }
    return object->paused;
}

void ADXT_Pause(ADXTHandle *handle, s32 paused) {
    s32 status;
    s32 count;
    s32 scale;
    s32 saved_time_mode;
    if (handle == 0) {
        ADXERR_CallErrFunc1("E02080846 ADXT_Pause: parameter error");
        return;
    }
    status = handle->status;
    if (paused == handle->paused) {
        return;
    }
    ADXCRS_Lock();
    handle->paused = paused;
    if (status == ADXT_STATUS_PLAYING || status == ADXT_STATUS_DRAINING) {
        if (paused == 1) {
            ADXRNA_SetPlaySw(handle->rna, 0);
        } else {
            ADXRNA_SetPlaySw(handle->rna, 1);
            handle->playback_start_vsync = adxt_vsync_cnt;
        }
        saved_time_mode = adxt_time_mode;
        adxt_time_mode = 0;
        ADXT_GetTime(handle, &count, &scale);
        adxt_time_mode = saved_time_mode;
        handle->playback_time = (u32)((f32)adxt_time_unit * ((f32)count / (f32)scale));
    }
    ADXCRS_Unlock();
}

s32 ADXT_IsReadyPlayStart(ADXTHandle *adxt) {
    if (adxt == 0) {
        ADXERR_CallErrFunc1("E02080831 ADXT_IsReadyPlayStart: parameter error");
        return -1;
    }
    return adxt->play_start_ready;
}

static const char adxt_set_wait_error[] = "E02080830 ADXT_SetWaitPlayStart: parameter error";
static const char adxt_get_input_error[] = "E02080833 ADXT_GetInputSj: parameter error";
static const char adxt_set_loop_error[] = "E02080828 ADXT_SetLpFlg: parameter error";
static const char adxt_get_loop_error[] = "E02080829 ADXT_GetLpCnt: parameter error";
static const char adxt_clear_error[] = "E02080844 ADXT_ClearErrCode: parameter error";

s32 ADXT_GetErrCode(ADXTHandle *adxt) {
    if (adxt == 0) {
        ADXERR_CallErrFunc1("E02080843 ADXT_GetErrCode: parameter error");
        return -1;
    }
    return adxt->error_code;
}

static const char adxt_completed_error[] = "E02080802 ADXT_IsCompleted: parameter error";
static const char adxt_input_safety_error[] = "E02080836 ADXT_IsIbufSafety: parameter error";

/* Body from the MK Deception decomp (CC0, adx_tlk.c). Nothing in this build calls it, so the link strips it; its
 * 0.0f, message and -1.0f stay in .rodata, in that order. */
f32 ADXT_GetIbufRemainTime(ADXTHandle *handle) {
    f32 remaining_time = 0.0f;
    s32 status;
    s32 channels;
    s32 frequency;

    if (handle == 0) {
        ADXERR_CallErrFunc1("E02080835 ADXT_GetIbufRemainTime: parameter error");
        return -1.0f;
    }
    status = ADXT_GetStat(handle);
    channels = ADXT_GetNumChan(handle);
    frequency = ADXT_GetSfreq(handle);
    if (status >= ADXT_STATUS_BUFFERING && channels > 0 && frequency > 0) {
        remaining_time = (f32)(ADXSTM_GetNumSctIbuf(handle->stream) * ADXT_SECTOR_SIZE / (channels * 18) * 32) /
                         (f32)frequency;
    }
    return remaining_time;
}

static const char adxt_get_status_error[] = "E02080814 ADXT_GetStat: parameter error";
static const char adxt_get_channels_error[] = "E02080820 ADXT_GetNumChan: parameter error";
static const char adxt_get_frequency_error[] = "E02080819 ADXT_GetSfreq: parameter error";
static const char adxt_get_output_samples_error[] = "E02080837 ADXT_GetNumSmplObuf: parameter error";
static const char adxt_get_input_sectors_error[] = "E02080834 ADXT_GetNumSctIbuf: parameter error";
static const char adxt_set_reload_sectors_error[] = "E02080839 ADXT_SetReloadSct: parameter error";
static const char adxt_set_reload_time_error[] = "E02080838 ADXT_SetReloadTime: parameter error";

void ADXT_ExecServer(void) {
    s32 index;

    ADXCRS_Lock();
    if (adxt_tsvr_enter_cnt != 0) {
        ADXCRS_Unlock();
    } else {
        adxt_tsvr_enter_cnt = 1;
        ADXCRS_Unlock();
        ADXCRS_Lock();
        ADXSJD_ExecServer();
        adxt_tsvr_enter_cnt = 2;
        for (index = 0; index < 16; index++) {
            if (adxt_obj[index].used == 1) {
                ADXT_ExecHndl(&adxt_obj[index]);
            }
        }
        adxt_tsvr_enter_cnt = 3;
        ADXRNA_ExecServer();
        adxt_tsvr_enter_cnt = 0;
        ADXCRS_Unlock();
    }
}

void ADXT_SetAutoRcvr(ADXTHandle *adxt, s32 auto_recover) {
    adxt->auto_recover = auto_recover;
}

void ADXT_SetSvrFreq(ADXTHandle *adxt, s32 frequency) {
    if (adxt == 0) {
        ADXERR_CallErrFunc1("E02080840 ADXT_SetSvrFreq: parameter error");
    } else {
        adxt->server_frequency = frequency;
    }
}

s32 ADXT_GetOutVol(ADXTHandle *adxt) {
    if (adxt == 0) {
        ADXERR_CallErrFunc1("E02080824 ADXT_GetOutVol: parameter error");
        return 0;
    }
    return adxt->output_volume;
}

void ADXT_SetOutVol(ADXTHandle *adxt, s32 volume) {
    if (adxt == 0) {
        ADXERR_CallErrFunc1("E02080823 ADXT_SetOutVol: parameter error");
    } else {
        s16 def_vol;
        adxt->output_volume = volume;
        def_vol = ADXSJD_GetDefOutVol(adxt->decoder);
        ADXRNA_SetOutVol(adxt->rna, adxt->output_volume + def_vol);
    }
}

static const char adxt_get_balance_error[] = "E02080871 ADXT_GetOutBalance: parameter error";
static const char adxt_set_balance_error[] = "E02080870 ADXT_SetOutBalance: parameter error";

s32 ADXT_GetOutPan(ADXTHandle *adxt, s32 channel) {
    if (adxt == 0) {
        ADXERR_CallErrFunc1("E02080826 ADXT_GetOutPan: parameter error");
        return 0;
    }
    return adxt->output_pan[channel];
}

void ADXT_SetOutPan(ADXTHandle *handle, s32 channel, s32 pan) {
    s16 default_pan;
    if (handle == 0) {
        ADXERR_CallErrFunc1("E02080825 ADXT_SetOutPan: parameter error");
        return;
    }
    default_pan = ADXSJD_GetDefPan(handle->decoder, channel);
    if (default_pan == ADXT_DEFAULT_PAN) {
        default_pan = 0;
    }
    handle->output_pan[channel] = pan + default_pan;
    if (channel < handle->maximum_channels) {
        ADXRNA_SetOutPan(handle->rna, channel, pan);
    } else {
        ADXERR_CallErrFunc1("E8101208 ADXT_SetOutPan: parameter error");
    }
}

int ADXT_GetNumChan(ADXTHandle *adxt) {
    if (adxt == 0) {
        ADXERR_CallErrFunc1(adxt_get_channels_error);
        return -1;
    }
    if (adxt->status >= ADXT_STATUS_BUFFERING) {
        return ADXSJD_GetNumChan(adxt->decoder);
    }
    return 0;
}

int ADXT_GetSfreq(ADXTHandle *adxt) {
    if (adxt == 0) {
        ADXERR_CallErrFunc1(adxt_get_frequency_error);
        return -1;
    }
    if (adxt->status >= ADXT_STATUS_BUFFERING) {
        return ADXSJD_GetSfreq(adxt->decoder);
    }
    return 0;
}

static const char adxt_get_bits_error[] = "E02080821 ADXT_GetFmtBps: parameter error";
static const char adxt_get_header_length_error[] = "E02080822 ADXT_GetHdrLen: parameter error";

s32 ADXT_GetNumSmpl(ADXTHandle *adxt) {
    if (adxt == 0) {
        ADXERR_CallErrFunc1("E02080817 ADXT_GetNumSmpl: parameter error");
        return -1;
    }
    if (adxt->status >= ADXT_STATUS_BUFFERING) {
        return ADXSJD_GetTotalNumSmpl(adxt->decoder);
    }
    return 0;
}

/* Body from the MK Deception decomp (CC0, adx_tlk.c). Nothing in this build calls it, so the link strips it; its
 * 100.0f stays in .rodata ahead of ADXT_GetTime's message. */
s32 ADXT_GetTimeReal(ADXTHandle *handle) {
    s32 sample_count;
    s32 scale;

    ADXT_GetTime(handle, &sample_count, &scale);
    return 100.0f * ((f32)sample_count / (f32)scale);
}

static inline s32 adxt_GetNumSmplObuf(ADXTHandle *handle) {
    SJ *sj;
    if (handle == 0) {
        ADXERR_CallErrFunc1(adxt_get_output_samples_error);
        return -1;
    }
    sj = handle->output_sj[0];
    if (sj != 0) {
        return sj->interface->get_num_data(sj, 1) / 2;
    }
    return 0;
}

static inline void adxt_GetTimeSub(ADXTHandle *handle, s32 *count, s32 *scale) {
    s32 status = handle->status;
    if (status == ADXT_STATUS_PLAYING || status == ADXT_STATUS_DRAINING) {
        s32 decoded;
        *scale = ADXSJD_GetSfreq(handle->decoder);
        decoded = ADXSJD_GetDecNumSmpl(handle->decoder);
        *count = handle->linked_decoded_samples + (decoded - (ADXRNA_GetNumData(handle->rna) + adxt_GetNumSmplObuf(handle)));
    } else if (status == ADXT_STATUS_PLAY_END) {
        *count = ADXSJD_GetTotalNumSmpl(handle->decoder);
        *scale = ADXSJD_GetSfreq(handle->decoder);
        *count = *count * (16 / ADXSJD_GetOutBps(handle->decoder));
        *count = *count + handle->linked_decoded_samples;
    } else {
        *count = 0;
        *scale = 1;
    }
    *count += handle->time_offset;
}

void ADXT_GetTime(ADXTHandle *handle, s32 *count, s32 *scale) {
    s32 now_count;
    s32 now_scale;
    s32 status;
    f32 diff;

    if (handle == 0 || count == 0 || scale == 0) {
        ADXERR_CallErrFunc1("E02080815 ADXT_GetTime: parameter error");
        return;
    }
    if (adxt_time_mode == 0) {
        adxt_GetTimeSub(handle, count, scale);
        return;
    }
    adxt_time_diff = 0.0f;
    status = handle->status;
    if (status == ADXT_STATUS_PLAYING || status == ADXT_STATUS_DRAINING) {
        if (handle->paused == 0) {
            *count = handle->playback_time + (adxt_vsync_cnt - handle->playback_start_vsync) * 100;
        } else {
            *count = handle->playback_time;
        }
        adxt_GetTimeSub(handle, &now_count, &now_scale);
        diff = 1000.0f * ((f32)now_count / now_scale - (f32)*count / adxt_time_unit);
        adxt_time_diff = diff;
        if (diff > 60.0f || diff < -60.0f) {
            if (adxt_resync_switch[0] == 1) {
                s32 saved = adxt_time_mode;
                adxt_time_mode = 0;
                ADXT_GetTime(handle, &now_count, &now_scale);
                adxt_time_mode = saved;
                adxt_resync_cnt++;
            }
            handle->playback_time = (adxt_time_unit * ((f32)now_count / now_scale));
            handle->playback_start_vsync = adxt_vsync_cnt;
        }
    } else if (status == ADXT_STATUS_PLAY_END) {
        now_count = ADXSJD_GetTotalNumSmpl(handle->decoder);
        now_scale = ADXSJD_GetSfreq(handle->decoder);
        now_count = now_count * (16 / ADXSJD_GetOutBps(handle->decoder));
        *count = (s32)((f32)adxt_time_unit * ((f32)now_count / (f32)now_scale));
        *count = ((*count) + ((handle->playback_time) + 1));
    } else {
        *count = 0;
    }
    *count += handle->time_offset;
    *scale = adxt_time_unit;
}

int ADXT_GetStat(ADXTHandle *adxt) {
    if (!adxt) {
        ADXERR_CallErrFunc1(adxt_get_status_error);
        return -1;
    }
    return adxt->status;
}

static inline void ADXT_Stop_inline(ADXTHandle *handle) {
    SJ *input;
    if (handle == 0) {
        ADXERR_CallErrFunc1("E02080813 ADXT_Stop: parameter error");
        return;
    }
#ifndef __MWERKS__
    /* From TheMrIron2/fzgx-ps3: stop the stream under ADXCRS_Lock so the server thread cannot start a pending stream in between. */
    ADXCRS_Lock();
#endif
    if (handle->stream != 0) {
        ADXSTM_ReleaseFileNw(handle->stream);
    }
    ADXCRS_Lock();
    if (handle->stream_type == ADXT_STREAM_TYPE_LINKED) {
        LSC_Stop(handle->linked_stream_controller);
        if (handle->input_sj != 0) {
            handle->input_sj->interface->reset(handle->input_sj);
        }
    }
    ADXCRS_Lock();
    ADXRNA_SetTransSw(handle->rna, 0);
    ADXRNA_SetPlaySw(handle->rna, 0);
    ADXSJD_Stop(handle->decoder);
    if (handle->stream_type == ADXT_STREAM_TYPE_MEMORY && handle->input_sj != 0) {
        input = handle->input_sj;
        handle->input_sj = 0;
        input->interface->destroy(input);
    }
    if (handle->amp != 0) {
        ADXAMP_Stop(handle->amp);
    }
    handle->input_sj = 0;
    handle->status = ADXT_STATUS_STOP;
    handle->pending_stream_start = 0;
    ADXCRS_Unlock();
    ADXCRS_Unlock();
#ifndef __MWERKS__
    ADXCRS_Unlock();
#endif
}

void ADXT_Stop(ADXTHandle *handle) {
    ADXT_Stop_inline(handle);
}

static inline void adxt_start_sj(ADXTHandle *adxt, SJ *sj) {
    s32 i;

    for (i = 0; i < adxt->maximum_channels; i++) {
        adxt->output_sj[i]->interface->reset(adxt->output_sj[i]);
    }
    ADXSJD_SetInSj(adxt->decoder, sj);
    adxt->input_sj = sj;
    ADXSJD_Start(adxt->decoder);
    adxt->status = ADXT_STATUS_DECODING_HEADER;
    adxt->loop_count = 0;
    adxt->play_start_ready = 0;
    adxt->eos_sector = 0x7FFFFFFF;
    adxt->trap_num_samples = -1;
    adxt->playback_time = 0;
    adxt->linked_decoded_samples = 0;
    adxt->playback_start_vsync = adxt_vsync_cnt;
    if (adxt->amp != 0) {
        ADXAMP_Start(adxt->amp);
    }
}

void ADXT_StartSj(ADXTHandle *handle, SJ *input) {
    if (handle == 0 || input == 0) {
        ADXERR_CallErrFunc1("E02080812 ADXT_StartSj: parameter error");
        return;
    }
    ADXT_Stop_inline(handle);
    ADXCRS_Lock();
    adxt_start_sj(handle, input);
    handle->stream_type = ADXT_STREAM_TYPE_SJ;
    handle->link_enabled = 1;
    if (handle->decoder != 0) {
    }
    ADXCRS_Unlock();
}

void adxt_start_stm(ADXTHandle *adxt, const char *filename, void *directory, s32 file_offset, s32 file_sectors) {
    ADXSTM_SetBufSize(adxt->stream, adxt->minimum_buffer_sectors << 11, adxt->stream_buffer_sectors << 11);
    ADXSTM_SetEos(adxt->stream, 25);
    ADXSTM_EntryEosFunc(adxt->stream, 0, 0);
    ADXSTM_Seek(adxt->stream, 0);
    ADXSTM_StopNw(adxt->stream);
    ADXSTM_ReleaseFileNw(adxt->stream);
    ADXSTM_BindFileNw(adxt->stream, filename, directory, file_offset, file_sectors);
    ADXSTM_Start(adxt->stream);
    adxt_start_sj(adxt, adxt->stream_sj);
}

void ADXT_Destroy(ADXTHandle *adxt) {
    ADXStream *stream;
    s32 i;
    if (adxt == 0) {
        ADXERR_CallErrFunc1("E02080805 ADXT_Destroy: parameter error");
    } else {
        if (adxt_destroy_cbf != 0) {
            adxt_destroy_cbf(adxt);
        }
        if (adxt->used == 1) {
            ADXT_Stop_inline(adxt);
        }
        if (adxt->rna != 0) {
            AXRNAHandle *rna = adxt->rna;
            adxt->rna = 0;
            ADXRNA_Destroy(rna);
        }
        if (adxt->decoder != 0) {
            AdxSjdHandle *dec = adxt->decoder;
            adxt->decoder = 0;
            ADXSJD_Destroy(dec);
        }
        stream = adxt->stream;
        if (stream != 0) {
            adxt->stream = 0;
            ADXSTM_EntryEosFunc(stream, 0, 0);
            ADXSTM_Destroy(stream);
        }
        if (adxt->linked_stream_controller != 0) {
            LSCObject *lsc = adxt->linked_stream_controller;
            adxt->linked_stream_controller = 0;
            LSC_Destroy(lsc);
        }
        ADXCRS_Lock();
        if (adxt->stream_sj != 0) {
            SJ *sj = adxt->stream_sj;
            adxt->stream_sj = 0;
            sj->interface->destroy(sj);
        }
        for (i = 0; i < adxt->maximum_channels; i++) {
            if (adxt->output_sj[i] != 0) {
                SJ *sj = adxt->output_sj[i];
                adxt->output_sj[i] = 0;
                sj->interface->destroy(sj);
            }
            if (adxt->amp_input[i] != 0) {
                SJ *sj = adxt->amp_input[i];
                adxt->amp_input[i] = 0;
                sj->interface->destroy(sj);
            }
            if (adxt->amp_output[i] != 0) {
                SJ *sj = adxt->amp_output[i];
                adxt->amp_output[i] = 0;
                sj->interface->destroy(sj);
            }
        }
        if (adxt->amp != 0) {
            ADX_AMP *amp = adxt->amp;
            adxt->amp = 0;
            ADXAMP_Destroy(amp);
        }
        memset(adxt, 0, sizeof(ADXTHandle));
        adxt->used = 0;
        ADXCRS_Unlock();
    }
}

ADXTHandle *ADXT_Create(s32 maximum_channels, void *work, s32 work_size) {
    ADXTHandle *adxt;
    u8 *aligned_work = (u8 *)(((uintptr_t)work + 63) & ~0x3F);
    s32 aligned_size = work_size - (aligned_work - (u8 *)work);
    s32 channels = maximum_channels;
    s32 handle_index;
    s32 channel;
    if (channels < 0 || work == 0 || work_size < 0) {
        ADXERR_CallErrFunc1("E02080804 ADXT_Create: parameter error");
        return 0;
    }
    for (handle_index = 0; handle_index < 16; handle_index++) {
        if (adxt_obj[handle_index].used == 0) break;
    }
    if (handle_index == 16) return 0;
    adxt = &adxt_obj[handle_index];
    memset(adxt, 0, sizeof(ADXTHandle));
    adxt->maximum_channels = channels;
    adxt->input_buffer = aligned_work + ((channels * 12384) << 1);
    adxt->input_buffer_size = ((aligned_size - ((channels * 12384) << 1) - 292) / 2048) << 11;
    adxt->input_extra_size = 36;
    {
        u8 *base = adxt->input_buffer;
        s32 extra = adxt->input_extra_size;
        s32 size = adxt->input_buffer_size;
        adxt->filename_buffer = (size + extra + base);
    }
    adxt->output_buffer = aligned_work;
    adxt->output_buffer_size = 8192;
    adxt->output_buffer_distance = 8288;
    adxt->input_sj = 0;
    adxt->stream_sj = SJRBF_Create(adxt->input_buffer, adxt->input_buffer_size, adxt->input_extra_size);
    if (adxt->stream_sj == 0) { ADXT_Destroy(adxt); return 0; }
    if ((adxt->stream = ADXSTM_Create(adxt->stream_sj, 0)) == 0) { ADXT_Destroy(adxt); return 0; }
    for (channel = 0; channel < channels; channel++) {
        adxt->output_sj[channel] = SJRBF_Create(adxt->output_buffer + ((adxt->output_buffer_distance * channel) << 1),
                                         adxt->output_buffer_size << 1, (adxt->output_buffer_distance - adxt->output_buffer_size) << 1);
        if (adxt->output_sj[channel] == 0) { ADXT_Destroy(adxt); return 0; }
    }
    if ((adxt->decoder = ADXSJD_Create(adxt->stream_sj, channels, adxt->output_sj)) == 0) { ADXT_Destroy(adxt); return 0; }
    if ((adxt->rna = ADXRNA_Create(adxt->output_sj, channels, aligned_work + channels * 16576)) == 0) { ADXT_Destroy(adxt); return 0; }
    if ((adxt->linked_stream_controller = LSC_Create(adxt->stream_sj)) == 0) { ADXT_Destroy(adxt); return 0; }
    LSC_SetStmHndl(adxt->linked_stream_controller, adxt->stream);
    adxt->server_frequency = 60;
    adxt->stream_buffer_sectors = adxt->input_buffer_size / 2048;
    adxt->minimum_buffer_sectors = (0.85f * adxt->stream_buffer_sectors);
    adxt->output_volume = 0;
    for (channel = 0; channel < channels; channel++) adxt->output_pan[channel] = -128;
    adxt->cleared_46 = 0;
    adxt->stream_loop_enabled = 1;
    adxt->cleared_54 = 0;
    adxt->cleared_58 = 0;
    adxt->cleared_5C = 0;
    adxt->error_code = 0;
    adxt->cleared_64 = 0;
    adxt->cleared_68 = 0;
    adxt->cleared_6A = 0;
    adxt->auto_recover = 1;
    adxt->paused = 0;
    adxt->time_offset = 0;
    adxt->link_enabled = 0;
    adxt->used = 1;
    return adxt;
}
