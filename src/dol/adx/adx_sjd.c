#include "types.h"
#include "byte_order.h"
#include "msl/string.h"
#include "sofdec/adx_basic.h"

enum {
    ADXSJD_MAX_HANDLES = 16,
    ADXSJD_MAX_HEADER_SIZE = 0xC800,
    ADXSJD_MAX_OUTPUT_CHUNK = 0x4000
};

AdxSjdHandle lbl_801798C0[ADXSJD_MAX_HANDLES];

extern void SJ_SplitChunk(const SJCK *source, int nbyte, SJCK *first, SJCK *remainder);
extern u8 *SJRBF_GetBufPtr(SJ *sj);
extern s32 SJRBF_GetBufSize(SJ *sj);
extern s32 SJRBF_GetXtrSize(SJ *sj);
extern void ADXERR_CallErrFunc2(const char *msg1, const char *msg2);
extern void ADXCRS_Unlock(void);
extern void ADXCRS_Lock(void);

void adxsjd_decexec_start(AdxSjdHandle *arg0);
void adxsjd_decode_prep(AdxSjdHandle *adxt);
void adxsjd_get_wr(void *object, s32 *write_position, s32 *writable_samples, s32 *limit_samples);

void ADXSJD_RestoreSnapshot(AdxSjdHandle *arg0) {
    ADXB_RestoreSnapshot(arg0->decoder);
}

void ADXSJD_TakeSnapshot(AdxSjdHandle *arg0) {
    ADXB_TakeSnapshot(arg0->decoder);
}

void *ADXSJD_GetSpsdInfo(void *ptr) {
    return (u8 *)ptr + 0x58;
}

s32 ADXSJD_GetDefPan(AdxSjdHandle *arg0, s32 arg1) {
    s32 v0;
    s32 t0, t1;
    t0 = ADXB_GetAinfLen(arg0->decoder);
    v0 = t0;
    if (t0 > 0 && (arg0->status == 2 || arg0->status == 3)) {
        t1 = ADXB_GetDefPan(arg0->decoder, arg1);
        v0 = t1;
    } else {
        v0 = -128;
    }
    return v0;
}

s32 ADXSJD_GetDefOutVol(AdxSjdHandle *arg0) {
    s32 v0;
    s32 t0, t1;
    t0 = ADXB_GetAinfLen(arg0->decoder);
    v0 = t0;
    if (t0 > 0 && (arg0->status == 2 || arg0->status == 3)) {
        t1 = ADXB_GetDefOutVol(arg0->decoder);
        v0 = t1;
    } else {
        v0 = 0;
    }
    return v0;
}

s32 ADXSJD_GetLpEndOfst(AdxSjdHandle *arg0) {
    return ADXB_GetLpEndOfst(arg0->decoder);
}

s32 ADXSJD_GetLpEndPos(AdxSjdHandle *arg0) {
    return ADXB_GetLpEndPos(arg0->decoder);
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

s32 ADXSJD_GetLpStartPos(AdxSjdHandle *arg0) {
    return ADXB_GetLpStartPos(arg0->decoder);
}

s32 ADXSJD_GetNumLoop(AdxSjdHandle *arg0) {
    return ADXB_GetNumLoop(arg0->decoder);
}

s32 ADXSJD_GetTotalNumSmpl(AdxSjdHandle *arg0) {
    return ADXB_GetTotalNumSmpl(arg0->decoder);
}

s32 ADXSJD_GetBlkSmpl(AdxSjdHandle *arg0) {
    return ADXB_GetBlkSmpl(arg0->decoder);
}

s32 ADXSJD_GetOutBps(AdxSjdHandle *arg0) {
    return ADXB_GetOutBps(arg0->decoder);
}

s32 ADXSJD_GetNumChan(AdxSjdHandle *arg0) {
    return ADXB_GetNumChan(arg0->decoder);
}

s32 ADXSJD_GetSfreq(AdxSjdHandle *arg0) {
    return ADXB_GetSfreq(arg0->decoder);
}

s32 ADXSJD_GetFormat(AdxSjdHandle *arg0) {
    return ADXB_GetFormat(arg0->decoder);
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

#define MIN(a, b) ((a) < (b) ? (a) : (b))

static inline void adxsjd_decexec_end(AdxSjdHandle *handle) {
    SJCK decoded_chunk;
    SJCK remainder;
    s32 output_samples;
    AdxBasicDecoder *decoder;
    s32 decoded_length;
    SJ *input;
    s32 decoded_samples;
    s32 channel;

    decoder = handle->decoder;
    input = handle->input;
    output_samples = ADXB_GetTotalNumSmpl(decoder);
    decoded_length = ADXB_GetDecDtLen(decoder);
    decoded_samples = ADXB_GetDecNumSmpl(decoder);
    output_samples = MIN(decoded_samples, output_samples - handle->decode_position);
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
    AdxBasicDecoder *decoder;
    s32 output_samples;
    s32 decoded_length;
    s32 decoded_samples;

    decoder = handle->decoder;
    output_samples = ADXB_GetTotalNumSmpl(decoder);
    decoded_length = ADXB_GetDecDtLen(decoder);
    decoded_samples = ADXB_GetDecNumSmpl(decoder);
    output_samples = MIN(decoded_samples, output_samples - handle->decode_position);
    handle->decoded_samples += output_samples;
    handle->decoded_data_length += decoded_length;
    handle->decode_position += output_samples;
}

static inline void adxsjd_decode(AdxSjdHandle *handle) {
    AdxBasicDecoder *decoder;

    if (handle->status == 2) {
        decoder = handle->decoder;
        if (ADXB_GetStat(decoder) == 0) {
            adxsjd_decexec_start(handle);
        }
        ADXB_ExecHndl(decoder);
        if (ADXB_GetStat(decoder) == 3) {
            adxsjd_decexec_end(handle);
        }
        if (decoder->format_type == 10 || decoder->format_type == 20 ||
            decoder->format_type == 11 || decoder->format_type == 15) {
            adxsjd_rawexec_end(handle);
        }
    } else if (handle->status == 1) {
        adxsjd_decode_prep(handle);
    }
}

void ADXSJD_ExecServer(void) {
    s32 i;
    AdxSjdHandle *handle;

    for (i = 0; i < ADXSJD_MAX_HANDLES; i++) {
        handle = &lbl_801798C0[i];
        if (handle->used == 1) {
            adxsjd_decode(handle);
        }
    }
}

void ADXSJD_ExecHndl(AdxSjdHandle *ch) {
    adxsjd_decode(ch);
}

void adxsjd_decexec_start(AdxSjdHandle *arg0) {
    AdxBasicDecoder *obj4;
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
        (u16)BE_S16(*(s16 *)arg0->input_chunk.data) == 0x8001) {
        arg0->status = 3;
        obj8->interface->unget_chunk(obj8, 1, &arg0->input_chunk);
        return;
    }
    if (arg0->decode_position >= ADXB_GetTotalNumSmpl(arg0->decoder)) {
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

void adxsjd_get_wr(void *object, s32 *write_position, s32 *writable_samples, s32 *limit_samples) {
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
    AdxBasicDecoder *adxb;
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
void ADXSJD_TermSupply(AdxSjdHandle *handle) {
}

void ADXSJD_SetMaxDecSmpl(AdxSjdHandle *arg0, u32 arg1) {
    arg0->max_decode_samples = arg1;
    ADXB_SetAhxDecSmpl(arg0->decoder, arg1);
}

void ADXSJD_SetInSj(AdxSjdHandle *arg0, SJ *arg1) {
    arg0->input = arg1;
    ADXB_SetAhxInSj(arg0->decoder, arg1);
}

s32 ADXSJD_GetStat(AdxSjdHandle *arg0) {
    return arg0->status;
}

void ADXSJD_Destroy(AdxSjdHandle *arg0) {
    AdxBasicDecoder *v0;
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
