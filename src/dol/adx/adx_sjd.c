#include "types.h"

typedef struct AdxXpndParams {
    int channel_count;
    const signed char *input;
    int num_blocks;
    short *output_left;
    short *output_right;
} AdxXpndParams;

typedef struct AdxXpnd {
    int used;
    int index;
    int mode;
    int status;
    int num_decoded_blocks;
    AdxXpndParams params;
    short delay[2][2];
    short coefficients[2];
    short random_state;
    short random_multiplier;
    short random_increment;
    short reserved;
} AdxXpnd;

typedef struct AdxDecodeParams {
    const unsigned short *input;
    int input_blocks;
    int channel_count;
    int block_size;
    int samples_per_block;
    short *pcm_buffer;
    int pcm_size;
    int pcm_distance;
    int write_position;
    int room;
    int loop_samples;
} AdxDecodeParams;

typedef void (*AdxGetWriteInfo)(void *, int *, int *, int *);
typedef void (*AdxAddWriteInfo)(void *, int, int);

typedef struct AdxBasicDecoder {
    short used;
    short header_decoded;
    int status;
    AdxXpnd *expander;
    signed char encoding;
    signed char bits_per_sample;
    signed char channel_count;
    signed char block_length;
    int samples_per_block;
    int sample_rate;
    int total_samples;
    short coefficient;
    short field_1E;
    int loop_insert_samples;
    short loop_count;
    short loop_type;
    int loop_start_sample;
    int loop_start_offset;
    int loop_end_sample;
    int loop_end_offset;
    int max_channels;
    short *pcm_buffer;
    int pcm_size;
    int pcm_distance;
    AdxDecodeParams decode;
    short field_74;
    short field_76;
    AdxGetWriteInfo get_write_info;
    void *get_write_object;
    AdxAddWriteInfo add_write_info;
    void *add_write_object;
    int total_decoded_samples;
    int current_write_position;
    int decoded_samples;
    int decoded_data_length;
    short format_type;
    short field_9A;
    short codec_type;
} AdxBasicDecoder;

typedef struct SJCK {
    unsigned char *data;
    s32 len;
} SJCK;

typedef struct SJ SJ;
typedef struct SJInterface SJInterface;
typedef void (*SJErrorCallback)(void *object, int error);

struct SJInterface {
    void *reserved[3];
    void (*destroy)(SJ *sj);
    const void *(*get_uuid)(SJ *sj);
    void (*reset)(SJ *sj);
    void (*get_chunk)(SJ *sj, int channel, int max_size, SJCK *chunk);
    void (*unget_chunk)(SJ *sj, int channel, SJCK *chunk);
    void (*put_chunk)(SJ *sj, int channel, SJCK *chunk);
    int (*get_num_data)(SJ *sj, int channel);
    int (*is_get_chunk)(SJ *sj, int channel, int size, int *available);
    void (*entry_error_func)(SJ *sj, SJErrorCallback callback, void *object);
};

struct SJ {
    const SJInterface *interface;
};

enum {
    ADXSJD_MAX_HANDLES = 16,
    ADXSJD_MAX_CHANNELS = 2,
    ADXSJD_MAX_HEADER_SIZE = 0xC800,
    ADXSJD_MAX_OUTPUT_CHUNK = 0x4000
};

typedef struct AhxDecoder AhxDecoder;

typedef struct AdxBasicDecoderExt {
    AdxBasicDecoder base;
    s16 default_key[3];
    s16 snapshot_key[3];
    s16 delay_left[2];
    s16 delay_right[2];
    AhxDecoder *ahx_decoder;
    s32 ahx_max_decoded_samples;
    s32 ahx_max_decoded_blocks;
    s32 ainf_length;
    u8 ainf[16];
    s16 default_out_volume;
    s16 default_pan[2];
    u8 reserved_DA[2];
    void *pl2_context;
    u8 reserved_E0[8];
    s32 last_notified_data_length;
    s32 field_EC;
    void (*notify)(void *, s32, s32);
    void *notify_object;
} AdxBasicDecoderExt;

typedef void (*AdxSjdTrapCallback)(void *object);
typedef void (*AdxSjdOutputCallback)(void *object, s32 channel, u8 *data, s32 length);

typedef struct AdxSjdHandle {
    s8 used;
    s8 status;
    s8 channel_count;
    s8 wait_for_input;
    AdxBasicDecoderExt *decoder;
    SJ *input;
    SJ *output[ADXSJD_MAX_CHANNELS];
    SJCK input_chunk;
    SJCK output_chunk[ADXSJD_MAX_CHANNELS];
    s32 decoded_samples;
    s32 decoded_data_length;
    s32 decode_position;
    s32 max_decode_samples;
    s32 trap_num_samples;
    s32 trap_count;
    s32 trap_data_length;
    AdxSjdTrapCallback trap_callback;
    void *trap_object;
    AdxSjdOutputCallback output_callback;
    void *output_object;
    u8 spsd_info[0x40];
    s32 header_length;
} AdxSjdHandle;

AdxSjdHandle lbl_801798C0[ADXSJD_MAX_HANDLES];

extern void *memset(void *, int, u32);
extern void *memcpy(void *, const void *, u32);
extern u32 ADXB_RestoreSnapshot(void *);
extern u32 ADXB_TakeSnapshot(void *);
extern u32 ADXB_GetDefPan(void *, u32);
extern u32 ADXB_GetDefOutVol(void *);
extern u32 ADXB_GetAinfLen(void *);
extern u32 ADXB_GetLpEndOfst(void *);
extern u32 ADXB_GetLpEndPos(void *);
extern u32 ADXB_GetLpStartOfst(void *);
extern u32 ADXB_GetLpStartPos(void *);
extern u32 ADXB_GetNumLoop(void *);
extern u32 ADXB_GetTotalNumSmpl(void *);
extern u32 ADXB_GetBlkSmpl(void *);
extern u32 ADXB_GetOutBps(void *);
extern s32 ADXB_GetNumChan(void *);
extern u32 ADXB_GetSfreq(void *);
extern s32 ADXB_GetFormat(void *);
extern s16 *ADXB_GetPcmBuf(void *);
extern void ADXB_EntryGetWrFunc(AdxBasicDecoderExt *decoder, AdxGetWriteInfo function, void *object);
extern s32 ADXB_DecodeHeader(void *adxb, u8 *data, s32 len);
extern s32 ADXB_GetStat(void *);
extern void ADXB_ExecHndl(void *);
extern u32 ADXB_GetDecDtLen(void *);
extern u32 ADXB_GetDecNumSmpl(void *);
extern void ADXB_Reset(void *);
extern void ADXB_Stop(void *);
extern void ADXB_Start(void *);
extern void ADXB_EntryData(void *, void *, s32);
extern u32 fn_80045D3C(void *);
extern u32 ADXB_Init(void);
extern AdxBasicDecoderExt *ADXB_Create(s32 max_channels, s16 *pcm_buffer, s32 pcm_size,
                                       s32 pcm_distance);
extern u32 SJ_SplitChunk(void *, u32, SJCK *, SJCK *);
extern u8 *SJRBF_GetBufPtr(SJ *sj);
extern s32 SJRBF_GetBufSize(SJ *sj);
extern s32 SJRBF_GetXtrSize(SJ *sj);
extern void ADXERR_CallErrFunc2(const char *msg1, const char *msg2);
extern u32 ADXB_SetAhxDecSmpl(void *, u32);
extern u32 ADXB_SetAhxInSj(void *, u32);
extern void ADXCRS_Unlock(void);
extern void ADXCRS_Lock(void);

void adxsjd_decexec_start(AdxSjdHandle *arg0);
void adxsjd_decode_prep(AdxSjdHandle *adxt);
void adxsjd_get_wr(void *object, int *write_position, int *writable_samples, int *limit_samples);

void ADXSJD_RestoreSnapshot(AdxSjdHandle *arg0) {
    ADXB_RestoreSnapshot(arg0->decoder);
}

void ADXSJD_TakeSnapshot(AdxSjdHandle *arg0) {
    ADXB_TakeSnapshot(arg0->decoder);
}

void *ADXSJD_GetSpsdInfo(void *ptr) {
    return (u8 *)ptr + 0x58;
}

s32 ADXSJD_GetDefPan(AdxSjdHandle *arg0, u32 arg1) {
    u32 v0;
    u32 t0, t1;
    t0 = ADXB_GetAinfLen(arg0->decoder);
    v0 = t0;
    if ((s32)t0 > 0 && (arg0->status == 2 || arg0->status == 3)) {
        t1 = ADXB_GetDefPan(arg0->decoder, arg1);
        v0 = t1;
    } else {
        v0 = -128;
    }
    return v0;
}

s32 ADXSJD_GetDefOutVol(AdxSjdHandle *arg0) {
    u32 v0;
    u32 t0, t1;
    t0 = ADXB_GetAinfLen(arg0->decoder);
    v0 = t0;
    if ((s32)t0 > 0 && (arg0->status == 2 || arg0->status == 3)) {
        t1 = ADXB_GetDefOutVol(arg0->decoder);
        v0 = t1;
    } else {
        v0 = 0;
    }
    return v0;
}

void ADXSJD_GetLpEndOfst(AdxSjdHandle *arg0) {
    ADXB_GetLpEndOfst(arg0->decoder);
}

void ADXSJD_GetLpEndPos(AdxSjdHandle *arg0) {
    ADXB_GetLpEndPos(arg0->decoder);
}

u32 ADXSJD_GetLpStartOfst(AdxSjdHandle *arg0) {
    u32 v0;
    if (arg0 == 0) {
        v0 = 0;
    } else {
        v0 = ADXB_GetLpStartOfst(arg0->decoder);
    }
    return v0;
}

void ADXSJD_GetLpStartPos(AdxSjdHandle *arg0) {
    ADXB_GetLpStartPos(arg0->decoder);
}

void ADXSJD_GetNumLoop(AdxSjdHandle *arg0) {
    ADXB_GetNumLoop(arg0->decoder);
}

void ADXSJD_GetTotalNumSmpl(AdxSjdHandle *arg0) {
    ADXB_GetTotalNumSmpl(arg0->decoder);
}

void ADXSJD_GetBlkSmpl(AdxSjdHandle *arg0) {
    ADXB_GetBlkSmpl(arg0->decoder);
}

void ADXSJD_GetOutBps(AdxSjdHandle *arg0) {
    ADXB_GetOutBps(arg0->decoder);
}

void ADXSJD_GetNumChan(AdxSjdHandle *arg0) {
    ADXB_GetNumChan(arg0->decoder);
}

void ADXSJD_GetSfreq(AdxSjdHandle *arg0) {
    ADXB_GetSfreq(arg0->decoder);
}

void ADXSJD_GetFormat(AdxSjdHandle *arg0) {
    ADXB_GetFormat(arg0->decoder);
}

void ADXSJD_SetTrapDtLen(AdxSjdHandle *arg0, u32 arg1) {
    arg0->trap_data_length = arg1;
}

void ADXSJD_SetTrapCnt(AdxSjdHandle *arg0, u32 arg1) {
    arg0->trap_count = arg1;
}

void ADXSJD_SetTrapNumSmpl(AdxSjdHandle *arg0, u32 arg1) {
    arg0->trap_num_samples = arg1;
}

void ADXSJD_EntryTrapFunc(AdxSjdHandle *arg0, AdxSjdTrapCallback arg1, void *arg2) {
    arg0->trap_callback = arg1;
    arg0->trap_object = arg2;
}

void ADXSJD_SetLnkSw(AdxSjdHandle *arg0, u32 arg1) {
    arg0->decode_position = arg1;
}

u32 ADXSJD_SetDecPos(AdxSjdHandle *arg0) {
    return arg0->decoded_samples;
}

static inline void adxsjd_decexec_end(AdxSjdHandle *handle) {
    SJCK decoded_chunk;
    SJCK remainder;
    s32 output_samples;
    AdxBasicDecoderExt *decoder;
    s32 decoded_length;
    SJ *input;
    s32 decoded_samples;
    s32 channel;

    decoder = handle->decoder;
    input = handle->input;
    output_samples = ADXB_GetTotalNumSmpl(decoder);
    decoded_length = ADXB_GetDecDtLen(decoder);
    decoded_samples = ADXB_GetDecNumSmpl(decoder);
    output_samples -= handle->decode_position;
    if (decoded_samples < output_samples) {
        output_samples = decoded_samples;
    }
    SJ_SplitChunk(&handle->input_chunk, decoded_length, &decoded_chunk, &remainder);
    input->interface->put_chunk(input, 0, &decoded_chunk);
    input->interface->unget_chunk(input, 1, &remainder);
    for (channel = 0; channel < ADXB_GetNumChan(handle->decoder); channel++) {
        SJ_SplitChunk(&handle->output_chunk[channel], output_samples * 2, &decoded_chunk, &remainder);
        if (handle->output_callback != NULL) {
            handle->output_callback(handle->output_object, channel, decoded_chunk.data, decoded_chunk.len);
        }
        handle->output[channel]->interface->put_chunk(handle->output[channel], 1, &decoded_chunk);
        handle->output[channel]->interface->unget_chunk(handle->output[channel], 0, &remainder);
    }
    handle->decoded_samples += output_samples;
    handle->decoded_data_length += decoded_length;
    handle->decode_position += output_samples;
    handle->trap_count += output_samples;
    handle->trap_data_length += decoded_length;
    ADXB_Reset(decoder);
}

static inline void adxsjd_rawexec_end(AdxSjdHandle *handle) {
    AdxBasicDecoderExt *decoder;
    s32 output_samples;
    s32 decoded_length;
    s32 decoded_samples;

    decoder = handle->decoder;
    output_samples = ADXB_GetTotalNumSmpl(decoder);
    decoded_length = ADXB_GetDecDtLen(decoder);
    decoded_samples = ADXB_GetDecNumSmpl(decoder);
    output_samples -= handle->decode_position;
    if (decoded_samples < output_samples) {
        output_samples = decoded_samples;
    }
    handle->decoded_samples += output_samples;
    handle->decoded_data_length += decoded_length;
    handle->decode_position += output_samples;
}

static inline void adxsjd_decode(AdxSjdHandle *handle) {
    AdxBasicDecoderExt *decoder;

    if (handle->status == 2) {
        decoder = handle->decoder;
        if (ADXB_GetStat(decoder) == 0) {
            adxsjd_decexec_start(handle);
        }
        ADXB_ExecHndl(decoder);
        if (ADXB_GetStat(decoder) == 3) {
            adxsjd_decexec_end(handle);
        }
        if (decoder->base.format_type == 10 || decoder->base.format_type == 20 ||
            decoder->base.format_type == 11 || decoder->base.format_type == 15) {
            adxsjd_rawexec_end(handle);
        }
    } else if (handle->status == 1) {
        adxsjd_decode_prep(handle);
    }
}

void ADXSJD_ExecServer(void) {
    /* WARNING: compiler-diff device, not original code: one-field carriers voice/len/v/j/main/v2 (this loop body is the ADXSJD_ExecHndl body, copied: the call form needs -inline deferred, which reorders the whole object; a static inline helper placed before ADXSJD_ExecServer and called from both functions gives 196 diff lines, 210 without its carriers); plain voice 96 diff lines, len 260, v 80, j 26, main 10, v2 8 (v2 at every declaration position 8). Calling adxsjd_decode (above, exact for ADXSJD_ExecHndl) through a handle pointer local gives 88 diff lines: only handle and output_samples swap r28/r27 (10 loop/declaration spellings) */
    struct { AdxBasicDecoderExt *value; } voice;
    struct { s32 value; } len;
    struct { AdxBasicDecoderExt *value; } v;
    AdxSjdHandle *ch;
    s32 count;
    s32 i;
    struct { s32 value; } j;
    struct { SJ *value; } main;
    /* WARNING: compiler-diff device, not original code: one-field carrier (see above): plain v2 8 diff lines at every declaration position */
    struct { AdxBasicDecoderExt *value; } v2;
    s32 avail;
    s32 len2;
    s32 n;
    s32 lim;
    SJCK b;
    SJCK a;

    for (i = 0; i < 16; i++) {
        ch = &lbl_801798C0[i];
        if ((s32)(u8)ch->used != 1) {
            continue;
        }
        if (ch->status == 2) {
            voice.value = ch->decoder;
            if (ADXB_GetStat(voice.value) == 0) {
                adxsjd_decexec_start(ch);
            }
            ADXB_ExecHndl(voice.value);
            if (ADXB_GetStat(voice.value) == 3) {
                len.value = 0;
                v.value = ch->decoder;
                main.value = ch->input;
                count = ADXB_GetTotalNumSmpl(v.value);
                len.value = ADXB_GetDecDtLen(v.value);
                lim = ADXB_GetDecNumSmpl(v.value);
                count -= ch->decode_position;
                if (lim < count) {
                    count = lim;
                }
                SJ_SplitChunk(&ch->input_chunk, len.value, &a, &b);
                main.value->interface->put_chunk(main.value, 0, &a);
                main.value->interface->unget_chunk(main.value, 1, &b);
                for (j.value = 0; j.value < ADXB_GetNumChan(ch->decoder); j.value++) {
                    SJ_SplitChunk(&ch->output_chunk[j.value], count * 2, &a, &b);
                    if (ch->output_callback != NULL) {
                        ch->output_callback(ch->output_object, j.value, a.data, a.len);
                    }
                    ch->output[j.value]->interface->put_chunk(ch->output[j.value], 1, &a);
                    ch->output[j.value]->interface->unget_chunk(ch->output[j.value], 0, &b);
                }
                ch->decoded_samples += count;
                ch->decoded_data_length += len.value;
                ch->decode_position += count;
                ch->trap_count += count;
                ch->trap_data_length += len.value;
                ADXB_Reset(v.value);
            }
            if (voice.value->base.format_type == 10 || voice.value->base.format_type == 20 ||
                voice.value->base.format_type == 11 || voice.value->base.format_type == 15) {
                v2.value = ch->decoder;
                avail = ADXB_GetTotalNumSmpl(v2.value);
                len2 = ADXB_GetDecDtLen(v2.value);
                lim = ADXB_GetDecNumSmpl(v2.value);
                n = avail - ch->decode_position;
                if (lim < n) {
                    n = lim;
                }
                ch->decoded_samples += n;
                ch->decoded_data_length += len2;
                ch->decode_position += n;
            }
        } else if (ch->status == 1) {
            adxsjd_decode_prep(ch);
        }
    }
}

void ADXSJD_ExecHndl(AdxSjdHandle *ch) {
    adxsjd_decode(ch);
}

void adxsjd_decexec_start(AdxSjdHandle *arg0) {
    AdxBasicDecoderExt *obj4;
    SJ *obj8;
    s32 s;
    s32 t;
    s32 n;

    t = arg0->trap_num_samples;
    obj4 = arg0->decoder;
    obj8 = arg0->input;
    if (t >= 0 && arg0->trap_count >= t) {
        if (arg0->trap_callback != NULL) {
            arg0->trap_callback(arg0->trap_object);
        }
    }
    if (arg0->wait_for_input == 1) {
        if (obj8->interface->get_num_data(obj8, 1) == 0) {
            arg0->status = 3;
            return;
        }
    }
    obj8->interface->get_chunk(obj8, 1, 0x7FFFFFFF, &arg0->input_chunk);
    if (ADXB_GetFormat(obj4) == 0 && arg0->input_chunk.len >= 2 &&
        (u16)*(s16 *)arg0->input_chunk.data == 0x8001) {
        arg0->status = 3;
        obj8->interface->unget_chunk(obj8, 1, &arg0->input_chunk);
        return;
    }
    if (arg0->decode_position >= (s32)ADXB_GetTotalNumSmpl(arg0->decoder)) {
        arg0->status = 3;
        obj8->interface->unget_chunk(obj8, 1, &arg0->input_chunk);
        return;
    }
    s = ADXB_GetBlkSmpl(arg0->decoder);
    {
        SJ *objC = arg0->output[0];
        n = objC->interface->get_num_data(objC, 0);
    }
    if (n / 2 < s) {
        obj8->interface->unget_chunk(obj8, 1, &arg0->input_chunk);
        return;
    }
    if (ADXB_GetFormat(obj4) == 0xA) {
        obj8->interface->unget_chunk(obj8, 1, &arg0->input_chunk);
    }
    ADXB_EntryData(obj4, arg0->input_chunk.data, arg0->input_chunk.len);
    ADXB_Start(obj4);
}

void adxsjd_get_wr(void *object, int *write_position, int *writable_samples, int *limit_samples) {
    AdxSjdHandle *handle = object;
    SJ *first_output = handle->output[0];
    s32 channel;
    s32 samples;
    s32 available_samples;
    for (channel = 0; channel < ADXB_GetNumChan(handle->decoder); channel++) {
        handle->output[channel]->interface->get_chunk(
            handle->output[channel], 0, ADXSJD_MAX_OUTPUT_CHUNK, &handle->output_chunk[channel]);
    }
    *write_position = (handle->output_chunk[0].data - SJRBF_GetBufPtr(first_output)) / 2;
    samples = handle->max_decode_samples;
    available_samples = handle->output_chunk[0].len / 2;
    if (available_samples < samples) {
        samples = available_samples;
    }
    *writable_samples = samples;
    if (handle->trap_num_samples >= 0) {
        *limit_samples = handle->trap_num_samples - handle->trap_count;
    } else {
        *limit_samples = 0x1FFFFFFF;
    }
    (void)ADXB_GetPcmBuf(handle->decoder);
}

void adxsjd_decode_prep(AdxSjdHandle *adxt) {
    void *adxb;
    SJ *sj;
    SJCK ck;
    SJCK ck2;
    s32 hdrlen;
    s32 fmt;

    sj = adxt->input;
    adxb = adxt->decoder;
    sj->interface->get_chunk(sj, 1, 0x1000, &ck);
    if (ck.len < 0x10) {
        sj->interface->unget_chunk(sj, 1, &ck);
        return;
    }
    hdrlen = ADXB_DecodeHeader(adxb, ck.data, ck.len);
    if (hdrlen == 0 || hdrlen > ck.len) {
        sj->interface->unget_chunk(sj, 1, &ck);
        return;
    }
    if (hdrlen < 0) {
        sj->interface->unget_chunk(sj, 1, &ck);
        ADXERR_CallErrFunc2("E03010901 ADXB_DecodeHeader: ", "Can not decode this file format.");
        adxt->status = 4;
        return;
    }
    adxt->header_length = hdrlen;
    if (ADXB_GetFormat(adxb) == 4) {
        adxt->wait_for_input = 1;
    }
    if (ADXB_GetFormat(adxb) == 2) {
        memcpy(adxt->spsd_info, ck.data, (ck.len < 0x40) ? ck.len : 0x40);
    }
    fmt = ADXB_GetFormat(adxb);
    if (fmt == 10 || fmt == 11 || fmt == 20 || fmt == 15) {
        sj->interface->unget_chunk(sj, 1, &ck);
    } else {
        SJ_SplitChunk(&ck, hdrlen, &ck, &ck2);
        sj->interface->put_chunk(sj, 0, &ck);
        sj->interface->unget_chunk(sj, 1, &ck2);
    }
    adxt->status = 2;
}

void ADXSJD_Stop(AdxSjdHandle *arg0) {
    ADXB_Stop(arg0->decoder);
    arg0->status = 0;
}

void ADXSJD_Start(AdxSjdHandle *arg0) {
    arg0->header_length = 0;
    arg0->decoded_samples = 0;
    arg0->decoded_data_length = 0;
    arg0->decode_position = 0;
    arg0->max_decode_samples = (0x80000000 - 1);
    arg0->trap_num_samples = -1;
    arg0->trap_count = 0;
    arg0->trap_data_length = 0;
    arg0->wait_for_input = 0;
    arg0->status = 1;
}

// ADXSJD_TermSupply: empty in retail (single blr).
void ADXSJD_TermSupply(void) {
}

void ADXSJD_SetMaxDecSmpl(AdxSjdHandle *arg0, u32 arg1) {
    arg0->max_decode_samples = arg1;
    ADXB_SetAhxDecSmpl(arg0->decoder, arg1);
}

void ADXSJD_SetInSj(AdxSjdHandle *arg0, u32 arg1) {
    arg0->input = (SJ *)arg1;
    ADXB_SetAhxInSj(arg0->decoder, arg1);
}

s32 ADXSJD_GetStat(AdxSjdHandle *arg0) {
    return arg0->status;
}

void ADXSJD_Destroy(AdxSjdHandle *arg0) {
    AdxBasicDecoderExt *v0;
    if (arg0 != 0) {
        v0 = arg0->decoder;
        if (v0 != 0) {
            arg0->decoder = 0;
            fn_80045D3C(v0);
        }
        ADXCRS_Lock();
        memset(arg0, 0, 156);
        ADXCRS_Unlock();
    }
}

AdxSjdHandle *ADXSJD_Create(SJ *input, s32 channel_count, SJ **output) {
    u8 *pcm_buffer;
    s32 pcm_size;
    s32 index;
    SJ *first_output;
    s32 pcm_extra;
    AdxSjdHandle *handle;
    first_output = output[0];
    for (index = 0; index < ADXSJD_MAX_HANDLES; index++) {
        if (lbl_801798C0[index].used == 0) {
            break;
        }
    }
    if (index == ADXSJD_MAX_HANDLES) {
        return 0;
    }
    handle = &lbl_801798C0[index];
    pcm_buffer = SJRBF_GetBufPtr(first_output);
    pcm_size = SJRBF_GetBufSize(first_output) / 2;
    pcm_extra = SJRBF_GetXtrSize(first_output) / 2;
    handle->decoder =
        ADXB_Create(channel_count, (s16 *)pcm_buffer, pcm_size, pcm_size + pcm_extra);
    if (handle->decoder == 0) {
        return 0;
    }
    ADXB_EntryGetWrFunc(handle->decoder, adxsjd_get_wr, handle);
    handle->input = input;
    handle->channel_count = channel_count;
    for (index = 0; index < channel_count; index++) {
        handle->output[index] = output[index];
    }
    handle->status = 0;
    handle->header_length = 0;
    handle->decoded_samples = 0;
    handle->decoded_data_length = 0;
    handle->decode_position = 0;
    handle->max_decode_samples = 0x7FFFFFFF;
    handle->trap_num_samples = -1;
    handle->trap_count = 0;
    handle->trap_data_length = 0;
    handle->wait_for_input = 0;
    handle->trap_callback = 0;
    handle->trap_object = 0;
    handle->output_callback = 0;
    handle->output_object = 0;
    handle->used = 1;
    return handle;
}

void ADXSJD_Finish(void) {
    memset(&lbl_801798C0, 0, 2496);
}

void ADXSJD_Init(void) {
    ADXB_Init();
    memset(&lbl_801798C0, 0, 2496);
}
