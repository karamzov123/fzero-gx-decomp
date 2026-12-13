#include "types.h"
#include "sofdec/sj.h"

typedef struct AdxSjdHandle AdxSjdHandle;
typedef struct ADXStream ADXStream;
typedef struct AXRNAHandle AXRNAHandle;
typedef struct LSCObject LSCObject;
typedef struct ADX_AMP ADX_AMP;

typedef struct ADXTHandle {
    s8 used;
    s8 status;
    s8 stream_type;
    s8 maximum_channels;
    AdxSjdHandle *decoder;
    ADXStream *stream;
    AXRNAHandle *rna;
    SJ *stream_sj;
    SJ *input_sj;
    SJ *output_sj[2];
    u8 *input_buffer;
    s32 input_buffer_size;
    s32 input_extra_size;
    u8 *output_buffer;
    s32 output_buffer_size;
    s32 output_buffer_distance;
    s32 server_frequency;
    s16 stream_buffer_sectors;
    s16 minimum_buffer_sectors;
    s16 output_volume;
    s16 output_pan[2];
    s16 field_46;
    s32 maximum_decode_samples;
    s32 loop_count;
    s32 link_data_length;
    s32 field_54;
    s32 field_58;
    s32 field_5C;
    s16 error_code;
    u8 reserved_62[2];
    s32 field_64;
    s16 field_68;
    s16 field_6A;
    s8 stream_loop_enabled;
    s8 auto_receiver;
    u8 reserved_6E[2];
    s8 suppress_playback;
    s8 decoder_ready;
    s8 paused;
    u8 reserved_73;
    ADX_AMP *amplifier;
    SJ *amplifier_input[2];
    SJ *amplifier_output[2];
    s32 time_offset;
    s32 eos_sector;
    s32 loop_sample_count;
    LSCObject *linked_stream_controller;
    s8 link_enabled;
    u8 reserved_99[3];
    u32 playback_time;
    s32 playback_start_vsync;
    s32 linked_decoded_samples;
    s8 pending_stream_start;
    u8 reserved_A9[3];
    u8 *work_end;
    const char *pending_filename;
    void *pending_directory;
    s32 pending_file_offset;
    s32 pending_file_sectors;
} ADXTHandle;

enum {
    ADXT_MAX_HANDLES = 16,
    ADXT_STATUS_STOP = 0,
    ADXT_STATUS_DECODING_HEADER = 1,
    ADXT_STATUS_BUFFERING = 2,
    ADXT_STATUS_PLAYING = 3,
    ADXT_STATUS_DRAINING = 4,
    ADXT_STATUS_PLAY_END = 5,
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
 * explicit "= 0" puts them in .bss in this order, ahead of lbl_8017E598, which has no initializer. The six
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
u32 lbl_8017E598[4];

extern ADXTHandle lbl_80178CBC[16];
extern s32 lbl_80178CB8[];
u32 lbl_8012B910[2] = { 1, 0 };

extern void SJ_SplitChunk(const SJCK *source, int nbyte, SJCK *first, SJCK *remainder);
extern void *memset(void *destination, int value, unsigned long size);
extern s32 ADX_DecodeInfo(u32 arg0, u32 arg1, s16 *arg2, u8 *arg3, u8 *arg4, u8 *arg5, u8 *arg6, u32 *arg7, u32 *arg8, u32 *arg9);
extern void ADXCRS_Lock(void);
extern void ADXCRS_Unlock(void);
extern void ADXSJD_ExecServer(void);
extern void ADXRNA_ExecServer(void);
extern s32 ADXRNA_DiscardData(AXRNAHandle *rna, s32 samples);
extern void ADXT_ExecHndl(ADXTHandle *handle);
extern u32 fn_80047548(void);
extern void ADXERR_CallErrFunc1(const char *message);
extern void ADXRNA_SetPlaySw(AXRNAHandle *rna, s32 enabled);
extern void ADXRNA_SetTransSw(AXRNAHandle *rna, s32 enabled);
extern void ADXRNA_Destroy(AXRNAHandle *rna);
extern s32 ADXRNA_GetNumData(AXRNAHandle *rna);
extern AXRNAHandle *ADXRNA_Create(SJ **, s32, void *);
extern s32 ADXSJD_GetDefOutVol(AdxSjdHandle *decoder);
extern void ADXRNA_SetOutVol(AXRNAHandle *rna, s32 vol);
extern s16 ADXSJD_GetDefPan(AdxSjdHandle *decoder, s32 channel);
extern void ADXRNA_SetOutPan(AXRNAHandle *rna, s32 channel, s32 pan);
extern s32 ADXSJD_GetNumChan(AdxSjdHandle *decoder);
extern s32 ADXSJD_GetSfreq(AdxSjdHandle *decoder);
extern s32 ADXSJD_GetTotalNumSmpl(AdxSjdHandle *decoder);
extern s32 ADXSJD_GetOutBps(AdxSjdHandle *decoder);
extern s32 ADXSJD_SetDecPos(AdxSjdHandle *decoder);
extern void ADXSJD_Stop(AdxSjdHandle *decoder);
extern void ADXSJD_Start(AdxSjdHandle *decoder);
extern void ADXSJD_SetInSj(AdxSjdHandle *decoder, SJ *input);
extern void ADXSJD_Destroy(AdxSjdHandle *decoder);
extern AdxSjdHandle *ADXSJD_Create(SJ *, s32, SJ **);
extern void ADXSTM_ReleaseFileNw(ADXStream *stream);
extern void ADXSTM_Destroy(ADXStream *stream);
extern ADXStream *ADXSTM_Create(SJ *, s32);
extern void fn_8004A550(ADXStream *, s32, s32);
extern u32 ADXSTM_SetEos(ADXStream *, u32);
extern u32 ADXSTM_EntryEosFunc(ADXStream *, u32, u32);
extern u32 ADXSTM_Seek(ADXStream *, u32);
extern void ADXSTM_StopNw(ADXStream *);
extern void ADXSTM_BindFileNw(ADXStream *, u32, u32, u32, u32);
extern s32 ADXSTM_Start(ADXStream *);
extern s32 ADXSTM_GetNumSctIbuf(ADXStream *stream);
extern void fn_80056CD0(LSCObject *controller);
extern void LSC_SetStmHndl(LSCObject *, ADXStream *);
extern u32 LSC_Destroy(LSCObject *);
extern LSCObject *LSC_Create(SJ *);
extern void ADXAMP_Stop(ADX_AMP *amplifier);
extern void ADXAMP_Start(ADX_AMP *amplifier);
extern u32 ADXAMP_Destroy(ADX_AMP *);
extern SJ *SJRBF_Create(void *, s32, s32);
extern void strcpy(void *, void *);


void ADXT_GetTime(ADXTHandle *handle, s32 *count, s32 *scale);
void ADXT_Stop(ADXTHandle *handle);
s32 ADXT_GetStat(ADXTHandle *handle);
s32 ADXT_GetNumChan(ADXTHandle *handle);
s32 ADXT_GetSfreq(ADXTHandle *handle);
void ADXT_Destroy(ADXTHandle *arg0);

#pragma readonly_strings on
#pragma section sconst_type ".rodata" ".rodata" data_mode=far_abs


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

s32 ADXT_IsEndcode(u32 arg0, u32 arg1, u32 *arg2) {
    u32 v0;
    v0 = arg0;
    if ((s32)arg1 < 2) {
        v0 = 0;
        return v0;
    }
    if (*(u16 *)(v0) != 32769) {
        v0 = 0;
        return v0;
    }
    *arg2 = arg1;
    v0 = 1;
    return v0;
}

s32 ADXT_IsHeader(u32 arg0, s32 arg1, s32 *arg2) {
    u32 local_20;
    u32 local_1c;
    u32 local_18;
    s16 local_14;
    u8 local_13;
    u8 local_12;
    u8 local_11;
    u8 local_10;

    if (arg1 < 2) {
        return 0;
    }
    if (*(u16 *)arg0 != 32768) {
        return 0;
    }
    if (ADX_DecodeInfo(arg0, arg1, &local_14, &local_13, &local_12, &local_11, &local_10, &local_20, &local_1c, &local_18) < 0) {
        return 0;
    }
    *arg2 = local_14;
    return 1;
}

void ADXT_SetTimeOfst(ADXTHandle *arg0, s32 arg1) {
    arg0->time_offset = arg1;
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
    entry = lbl_80178CBC;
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
    handle->playback_start_vsync = lbl_80178CB8[0];
    return discarded;
}

void fn_8004BBA4(void) {
    fn_80047548();
}

void ADXT_GetTranspose(void) {
}

void ADXT_SetTranspose(void) {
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
            handle->playback_start_vsync = lbl_80178CB8[0];
        }
        saved_time_mode = adxt_time_mode;
        adxt_time_mode = 0;
        ADXT_GetTime(handle, &count, &scale);
        adxt_time_mode = saved_time_mode;
        handle->playback_time = (u32)((f32)adxt_time_unit * ((f32)count / (f32)scale));
    }
    ADXCRS_Unlock();
}

s32 ADXT_IsReadyPlayStart(ADXTHandle *arg0) {
    if (arg0 == 0) {
        ADXERR_CallErrFunc1("E02080831 ADXT_IsReadyPlayStart: parameter error");
        return -1;
    }
    return arg0->decoder_ready;
}

static const char adxt_set_wait_error[] = "E02080830 ADXT_SetWaitPlayStart: parameter error";
static const char adxt_get_input_error[] = "E02080833 ADXT_GetInputSj: parameter error";
static const char adxt_set_loop_error[] = "E02080828 ADXT_SetLpFlg: parameter error";
static const char adxt_get_loop_error[] = "E02080829 ADXT_GetLpCnt: parameter error";
static const char adxt_clear_error[] = "E02080844 ADXT_ClearErrCode: parameter error";

s32 ADXT_GetErrCode(ADXTHandle *arg0) {
    if (arg0 == 0) {
        ADXERR_CallErrFunc1("E02080843 ADXT_GetErrCode: parameter error");
        return -1;
    }
    return arg0->error_code;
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
            if (lbl_80178CBC[index].used == 1) {
                ADXT_ExecHndl(&lbl_80178CBC[index]);
            }
        }
        adxt_tsvr_enter_cnt = 3;
        ADXRNA_ExecServer();
        adxt_tsvr_enter_cnt = 0;
        ADXCRS_Unlock();
    }
}

void ADXT_SetAutoRcvr(ADXTHandle *arg0, u32 arg1) {
    arg0->auto_receiver = arg1;
}

void ADXT_SetSvrFreq(ADXTHandle *arg0, s32 arg1) {
    if (arg0 == 0) {
        ADXERR_CallErrFunc1("E02080840 ADXT_SetSvrFreq: parameter error");
    } else {
        arg0->server_frequency = arg1;
    }
}

s32 ADXT_GetOutVol(ADXTHandle *arg0) {
    if (arg0 == 0) {
        ADXERR_CallErrFunc1("E02080824 ADXT_GetOutVol: parameter error");
        return 0;
    }
    return arg0->output_volume;
}

void ADXT_SetOutVol(ADXTHandle *arg0, s32 arg1) {
    if (arg0 == 0) {
        ADXERR_CallErrFunc1("E02080823 ADXT_SetOutVol: parameter error");
    } else {
        s16 def_vol;
        arg0->output_volume = arg1;
        def_vol = ADXSJD_GetDefOutVol(arg0->decoder);
        ADXRNA_SetOutVol(arg0->rna, arg0->output_volume + def_vol);
    }
}

static const char adxt_get_balance_error[] = "E02080871 ADXT_GetOutBalance: parameter error";
static const char adxt_set_balance_error[] = "E02080870 ADXT_SetOutBalance: parameter error";

s16 ADXT_GetOutPan(ADXTHandle *arg0, s32 arg1) {
    if (arg0 == 0) {
        ADXERR_CallErrFunc1("E02080826 ADXT_GetOutPan: parameter error");
        return 0;
    }
    return arg0->output_pan[arg1];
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

s32 ADXT_GetNumChan(ADXTHandle *arg0) {
    if (arg0 == 0) {
        ADXERR_CallErrFunc1(adxt_get_channels_error);
        return -1;
    }
    if (arg0->status >= 2) {
        return ADXSJD_GetNumChan(arg0->decoder);
    }
    return 0;
}

s32 ADXT_GetSfreq(ADXTHandle *arg0) {
    if (arg0 == 0) {
        ADXERR_CallErrFunc1(adxt_get_frequency_error);
        return -1;
    }
    if (arg0->status >= 2) {
        return ADXSJD_GetSfreq(arg0->decoder);
    }
    return 0;
}

static const char adxt_get_bits_error[] = "E02080821 ADXT_GetFmtBps: parameter error";
static const char adxt_get_header_length_error[] = "E02080822 ADXT_GetHdrLen: parameter error";

s32 ADXT_GetNumSmpl(ADXTHandle *arg0) {
    if (arg0 == 0) {
        ADXERR_CallErrFunc1("E02080817 ADXT_GetNumSmpl: parameter error");
        return -1;
    }
    if (arg0->status >= 2) {
        return ADXSJD_GetTotalNumSmpl(arg0->decoder);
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
    if (status == 3 || status == 4) {
        s32 decoded;
        *scale = ADXSJD_GetSfreq(handle->decoder);
        decoded = ADXSJD_SetDecPos(handle->decoder);
        *count = handle->linked_decoded_samples + (decoded - (ADXRNA_GetNumData(handle->rna) + adxt_GetNumSmplObuf(handle)));
    } else if (status == 5) {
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
    s32 count2;
    s32 scale2;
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
    if (status == 3 || status == 4) {
        if (handle->paused == 0) {
            *count = handle->playback_time + (lbl_80178CB8[0] - handle->playback_start_vsync) * 100;
        } else {
            *count = handle->playback_time;
        }
        adxt_GetTimeSub(handle, &count2, &scale2);
        diff = 1000.0f * ((f32)count2 / scale2 - (f32)*count / adxt_time_unit);
        adxt_time_diff = diff;
        if (diff > 60.0f || diff < -60.0f) {
            if (lbl_8012B910[0] == 1) {
                s32 saved = adxt_time_mode;
                adxt_time_mode = 0;
                ADXT_GetTime(handle, &count2, &scale2);
                adxt_time_mode = saved;
                adxt_resync_cnt++;
            }
            handle->playback_time = (adxt_time_unit * ((f32)count2 / scale2));
            handle->playback_start_vsync = lbl_80178CB8[0];
        }
    } else if (status == 5) {
        count2 = ADXSJD_GetTotalNumSmpl(handle->decoder);
        scale2 = ADXSJD_GetSfreq(handle->decoder);
        count2 = count2 * (16 / ADXSJD_GetOutBps(handle->decoder));
        *count = (s32)((f32)adxt_time_unit * ((f32)count2 / (f32)scale2));
        *count = ((*count) + ((handle->playback_time) + (1)));
    } else {
        *count = 0;
    }
    *count += handle->time_offset;
    *scale = adxt_time_unit;
}

s32 ADXT_GetStat(ADXTHandle *arg0) {
    if (!arg0) {
        ADXERR_CallErrFunc1(adxt_get_status_error);
        return -1;
    }
    return arg0->status;
}

static inline void ADXT_Stop_inline(ADXTHandle *handle) {
    SJ *input;
    if (handle == 0) {
        ADXERR_CallErrFunc1("E02080813 ADXT_Stop: parameter error");
        return;
    }
    if (handle->stream != 0) {
        ADXSTM_ReleaseFileNw(handle->stream);
    }
    ADXCRS_Lock();
    if (handle->stream_type == ADXT_STREAM_TYPE_LINKED) {
        fn_80056CD0(handle->linked_stream_controller);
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
    if (handle->amplifier != 0) {
        ADXAMP_Stop(handle->amplifier);
    }
    handle->input_sj = 0;
    handle->status = ADXT_STATUS_STOP;
    handle->pending_stream_start = 0;
    ADXCRS_Unlock();
    ADXCRS_Unlock();
}

void ADXT_Stop(ADXTHandle *handle) {
    ADXT_Stop_inline(handle);
}

void ADXT_StartSj(ADXTHandle *handle, SJ *input) {
    s32 channel;
    ADXTHandle *cursor;
    if (handle == 0 || input == 0) {
        ADXERR_CallErrFunc1("E02080812 ADXT_StartSj: parameter error");
        return;
    }
    ADXT_Stop_inline(handle);
    ADXCRS_Lock();
    cursor = handle;
    for (channel = 0; channel < handle->maximum_channels; channel++) {
        cursor->output_sj[0]->interface->reset(cursor->output_sj[0]);
        cursor = (ADXTHandle *)((u8 *)cursor + 4);
    }
    ADXSJD_SetInSj(handle->decoder, input);
    handle->input_sj = input;
    ADXSJD_Start(handle->decoder);
    handle->status = ADXT_STATUS_DECODING_HEADER;
    handle->loop_count = 0;
    handle->decoder_ready = 0;
    handle->eos_sector = 0x7FFFFFFF;
    handle->loop_sample_count = -1;
    handle->playback_time = 0;
    handle->linked_decoded_samples = 0;
    handle->playback_start_vsync = lbl_80178CB8[0];
    if (handle->amplifier != 0) {
        ADXAMP_Start(handle->amplifier);
    }
    handle->stream_type = ADXT_STREAM_TYPE_SJ;
    handle->link_enabled = 1;
    if (handle->decoder != 0) {
    }
    ADXCRS_Unlock();
}

void adxt_start_stm(ADXTHandle *arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    s32 v2;
    SJ *v0;
    ADXTHandle *v1;
    u32 v3;
    ADX_AMP *v4;

    fn_8004A550(arg0->stream, arg0->minimum_buffer_sectors << 11, arg0->stream_buffer_sectors << 11);
    ADXSTM_SetEos(arg0->stream, 25);
    ADXSTM_EntryEosFunc(arg0->stream, 0, 0);
    ADXSTM_Seek(arg0->stream, 0);
    ADXSTM_StopNw(arg0->stream);
    ADXSTM_ReleaseFileNw(arg0->stream);
    ADXSTM_BindFileNw(arg0->stream, arg1, arg2, arg3, arg4);
    ADXSTM_Start(arg0->stream);
    v0 = arg0->stream_sj;
    v1 = arg0;
    v2 = 0;
    while (v2 < arg0->maximum_channels) {
        v1->output_sj[0]->interface->reset(v1->output_sj[0]);
        v1 = (ADXTHandle *)((u8 *)v1 + 4);
        v2++;
    }
    ADXSJD_SetInSj(arg0->decoder, v0);
    arg0->input_sj = v0;
    ADXSJD_Start(arg0->decoder);
    arg0->status = 1;
    v3 = (0x80000000 - 1);
    arg0->loop_count = 0;
    arg0->decoder_ready = 0;
    arg0->eos_sector = v3;
    arg0->loop_sample_count = -1;
    arg0->playback_time = 0;
    arg0->linked_decoded_samples = 0;
    arg0->playback_start_vsync = lbl_80178CB8[0];
    v4 = arg0->amplifier;
    if (v4 != 0) {
        ADXAMP_Start(v4);
    }
}

void ADXT_Destroy(ADXTHandle *arg0) {
    ADXTHandle *v7;
    ADXStream *v4;
    s32 v6;
    if (arg0 == 0) {
        ADXERR_CallErrFunc1("E02080805 ADXT_Destroy: parameter error");
    } else {
        if (adxt_destroy_cbf != 0) {
            adxt_destroy_cbf(arg0);
        }
        if (arg0->used == 1) {
            ADXT_Stop_inline(arg0);
        }
        if (arg0->rna != 0) {
            AXRNAHandle *rna = arg0->rna;
            arg0->rna = 0;
            ADXRNA_Destroy(rna);
        }
        if (arg0->decoder != 0) {
            AdxSjdHandle *dec = arg0->decoder;
            arg0->decoder = 0;
            ADXSJD_Destroy(dec);
        }
        v4 = arg0->stream;
        if (v4 != 0) {
            arg0->stream = 0;
            ADXSTM_EntryEosFunc(v4, 0, 0);
            ADXSTM_Destroy(v4);
        }
        if (arg0->linked_stream_controller != 0) {
            LSCObject *lsc = arg0->linked_stream_controller;
            arg0->linked_stream_controller = 0;
            LSC_Destroy(lsc);
        }
        ADXCRS_Lock();
        if (arg0->stream_sj != 0) {
            SJ *sj = arg0->stream_sj;
            arg0->stream_sj = 0;
            sj->interface->destroy(sj);
        }
        v6 = 0;
        v7 = arg0;
        while (v6 < arg0->maximum_channels) {
            if (v7->output_sj[0] != 0) {
                SJ *sj = v7->output_sj[0];
                v7->output_sj[0] = 0;
                sj->interface->destroy(sj);
            }
            if (v7->amplifier_input[0] != 0) {
                SJ *sj = v7->amplifier_input[0];
                v7->amplifier_input[0] = 0;
                sj->interface->destroy(sj);
            }
            if (v7->amplifier_output[0] != 0) {
                SJ *sj = v7->amplifier_output[0];
                v7->amplifier_output[0] = 0;
                sj->interface->destroy(sj);
            }
            v7 = (ADXTHandle *)((u8 *)v7 + 4);
            v6++;
        }
        if (arg0->amplifier != 0) {
            ADX_AMP *amp = arg0->amplifier;
            arg0->amplifier = 0;
            ADXAMP_Destroy(amp);
        }
        memset(arg0, 0, 192);
        arg0->used = 0;
        ADXCRS_Unlock();
    }
}

ADXTHandle *ADXT_Create(s32 arg0, void *arg1, s32 arg2) {
    ADXTHandle *v2;
    u8 *v0 = (u8 *)(((u32)arg1 + 63) & ~0x3F);
    s32 v1 = arg2 - (v0 - (u8 *)arg1);
    s32 channels = arg0;
    s32 v5;
    s32 v17;
    if (channels < 0 || arg1 == 0 || arg2 < 0) {
        ADXERR_CallErrFunc1("E02080804 ADXT_Create: parameter error");
        return 0;
    }
    for (v5 = 0; v5 < 16; v5++) {
        if (lbl_80178CBC[v5].used == 0) break;
    }
    if (v5 == 16) return 0;
    v2 = &lbl_80178CBC[v5];
    memset(v2, 0, 192);
    v2->maximum_channels = channels;
    v2->input_buffer = v0 + ((channels * 12384) << 1);
    v2->input_buffer_size = ((v1 - ((channels * 12384) << 1) - 292) / 2048) << 11;
    v2->input_extra_size = 36;
    {
        u8 *base = v2->input_buffer;
        s32 extra = v2->input_extra_size;
        s32 size = v2->input_buffer_size;
        v2->work_end = (size + extra + base);
    }
    v2->output_buffer = v0;
    v2->output_buffer_size = 8192;
    v2->output_buffer_distance = 8288;
    v2->input_sj = 0;
    v2->stream_sj = SJRBF_Create(v2->input_buffer, v2->input_buffer_size, v2->input_extra_size);
    if (v2->stream_sj == 0) { ADXT_Destroy(v2); return 0; }
    if ((v2->stream = ADXSTM_Create(v2->stream_sj, 0)) == 0) { ADXT_Destroy(v2); return 0; }
    for (v17 = 0; v17 < channels; v17++) {
        v2->output_sj[v17] = SJRBF_Create(v2->output_buffer + ((v2->output_buffer_distance * v17) << 1),
                                         v2->output_buffer_size << 1, (v2->output_buffer_distance - v2->output_buffer_size) << 1);
        if (v2->output_sj[v17] == 0) { ADXT_Destroy(v2); return 0; }
    }
    if ((v2->decoder = ADXSJD_Create(v2->stream_sj, channels, v2->output_sj)) == 0) { ADXT_Destroy(v2); return 0; }
    if ((v2->rna = ADXRNA_Create(v2->output_sj, channels, v0 + channels * 16576)) == 0) { ADXT_Destroy(v2); return 0; }
    if ((v2->linked_stream_controller = LSC_Create(v2->stream_sj)) == 0) { ADXT_Destroy(v2); return 0; }
    LSC_SetStmHndl(v2->linked_stream_controller, v2->stream);
    v2->server_frequency = 60;
    v2->stream_buffer_sectors = v2->input_buffer_size / 2048;
    v2->minimum_buffer_sectors = (0.85f * v2->stream_buffer_sectors);
    v2->output_volume = 0;
    for (v17 = 0; v17 < channels; v17++) v2->output_pan[v17] = -128;
    v2->field_46 = 0;
    v2->stream_loop_enabled = 1;
    v2->field_54 = 0;
    v2->field_58 = 0;
    v2->field_5C = 0;
    v2->error_code = 0;
    v2->field_64 = 0;
    v2->field_68 = 0;
    v2->field_6A = 0;
    v2->auto_receiver = 1;
    v2->paused = 0;
    v2->time_offset = 0;
    v2->link_enabled = 0;
    v2->used = 1;
    return v2;
}
