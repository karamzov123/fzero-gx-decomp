#include "sofdec/adx_status.h"
#include "sofdec/sj.h"
#include "sofdec/adx_lib.h"
#include "types.h"
#include "byte_order.h"
#include "msl/string.h"
#include "sofdec/adx_basic.h"

enum {
    ADXSJD_MAX_HANDLES = 16,
    ADXSJD_MAX_HEADER_SIZE = 0xC800,
    ADXSJD_MAX_OUTPUT_CHUNK = 0x4000
};

AdxSjdHandle adxsjd_obj[ADXSJD_MAX_HANDLES];


void adxsjd_decexec_start(AdxSjdHandle *handle);
void adxsjd_decode_prep(AdxSjdHandle *adxt);
void adxsjd_get_wr(void *object, s32 *write_position, s32 *writable_samples, s32 *limit_samples);

void ADXSJD_RestoreSnapshot(AdxSjdHandle *handle) {
    ADXB_RestoreSnapshot(handle->decoder);
}

void ADXSJD_TakeSnapshot(AdxSjdHandle *handle) {
    ADXB_TakeSnapshot(handle->decoder);
}

void *ADXSJD_GetSpsdInfo(AdxSjdHandle *handle) {
    return handle->spsd_info;
}

s32 ADXSJD_GetDefPan(AdxSjdHandle *handle, s32 channel) {
    s32 result;
    s32 ainf_length, default_pan;
    ainf_length = ADXB_GetAinfLen(handle->decoder);
    if (ainf_length > 0 && (handle->status == ADXSJD_STATUS_DECODING || handle->status == ADXSJD_STATUS_INPUT_END)) {
        default_pan = ADXB_GetDefPan(handle->decoder, channel);
        result = default_pan;
    } else {
        result = -128;
    }
    return result;
}

s32 ADXSJD_GetDefOutVol(AdxSjdHandle *handle) {
    s32 result;
    s32 ainf_length, default_volume;
    ainf_length = ADXB_GetAinfLen(handle->decoder);
    if (ainf_length > 0 && (handle->status == ADXSJD_STATUS_DECODING || handle->status == ADXSJD_STATUS_INPUT_END)) {
        default_volume = ADXB_GetDefOutVol(handle->decoder);
        result = default_volume;
    } else {
        result = 0;
    }
    return result;
}

s32 ADXSJD_GetLpEndOfst(AdxSjdHandle *handle) {
    return ADXB_GetLpEndOfst(handle->decoder);
}

s32 ADXSJD_GetLpEndPos(AdxSjdHandle *handle) {
    return ADXB_GetLpEndPos(handle->decoder);
}

s32 ADXSJD_GetLpStartOfst(AdxSjdHandle *handle) {
    u32 offset;
    if (handle == 0) {
        offset = 0;
    } else {
        offset = ADXB_GetLpStartOfst(handle->decoder);
    }
    return offset;
}

s32 ADXSJD_GetLpStartPos(AdxSjdHandle *handle) {
    return ADXB_GetLpStartPos(handle->decoder);
}

s32 ADXSJD_GetNumLoop(AdxSjdHandle *handle) {
    return ADXB_GetNumLoop(handle->decoder);
}

s32 ADXSJD_GetTotalNumSmpl(AdxSjdHandle *handle) {
    return ADXB_GetTotalNumSmpl(handle->decoder);
}

s32 ADXSJD_GetBlkSmpl(AdxSjdHandle *handle) {
    return ADXB_GetBlkSmpl(handle->decoder);
}

s32 ADXSJD_GetOutBps(AdxSjdHandle *handle) {
    return ADXB_GetOutBps(handle->decoder);
}

s32 ADXSJD_GetNumChan(AdxSjdHandle *handle) {
    return ADXB_GetNumChan(handle->decoder);
}

s32 ADXSJD_GetSfreq(AdxSjdHandle *handle) {
    return ADXB_GetSfreq(handle->decoder);
}

s32 ADXSJD_GetFormat(AdxSjdHandle *handle) {
    return ADXB_GetFormat(handle->decoder);
}

void ADXSJD_SetTrapDtLen(AdxSjdHandle *handle, s32 data_length) {
    handle->trap_data_length = data_length;
}

void ADXSJD_SetTrapCnt(AdxSjdHandle *handle, s32 count) {
    handle->trap_count = count;
}

void ADXSJD_SetTrapNumSmpl(AdxSjdHandle *handle, s32 num_samples) {
    handle->trap_num_samples = num_samples;
}

void ADXSJD_EntryTrapFunc(AdxSjdHandle *handle, AdxSjdTrapCallback function, void *object) {
    handle->trap_callback = function;
    handle->trap_object = object;
}

void ADXSJD_SetDecPos(AdxSjdHandle *handle, s32 position) {
    handle->decode_position = position;
}

s32 ADXSJD_GetDecNumSmpl(AdxSjdHandle *handle) {
    return handle->decoded_samples;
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

    if (handle->status == ADXSJD_STATUS_DECODING) {
        decoder = handle->decoder;
        if (ADXB_GetStat(decoder) == ADXB_STATUS_STOP) {
            adxsjd_decexec_start(handle);
        }
        ADXB_ExecHndl(decoder);
        if (ADXB_GetStat(decoder) == ADXB_STATUS_DONE) {
            adxsjd_decexec_end(handle);
        }
        if (decoder->format_type == ADX_FORMAT_AHX || decoder->format_type == 20 ||
            decoder->format_type == 11 || decoder->format_type == 15) {
            adxsjd_rawexec_end(handle);
        }
    } else if (handle->status == ADXSJD_STATUS_HEADER) {
        adxsjd_decode_prep(handle);
    }
}

void ADXSJD_ExecServer(void) {
    s32 i;
    AdxSjdHandle *handle;

    for (i = 0; i < ADXSJD_MAX_HANDLES; i++) {
        handle = &adxsjd_obj[i];
        if (handle->used == 1) {
            adxsjd_decode(handle);
        }
    }
}

void ADXSJD_ExecHndl(AdxSjdHandle *ch) {
    adxsjd_decode(ch);
}

void adxsjd_decexec_start(AdxSjdHandle *handle) {
    AdxBasicDecoder *decoder;
    SJ *input_stream;
    s32 s;
    s32 t;
    s32 n;

    t = handle->trap_num_samples;
    decoder = handle->decoder;
    input_stream = handle->input;
    if (t >= 0 && handle->trap_count >= t) {
        if (handle->trap_callback != NULL) {
            handle->trap_callback(handle->trap_object);
        }
    }
    if (handle->wait_for_input == 1) {
        if (input_stream->interface->get_num_data(input_stream, 1) == 0) {
            handle->status = ADXSJD_STATUS_INPUT_END;
            return;
        }
    }
    input_stream->interface->get_chunk(input_stream, 1, 0x7FFFFFFF, &handle->input_chunk);
    if (ADXB_GetFormat(decoder) == ADX_FORMAT_ADX && handle->input_chunk.len >= 2 &&
        (u16)BE_S16(*(s16 *)handle->input_chunk.data) == 0x8001) {
        handle->status = ADXSJD_STATUS_INPUT_END;
        input_stream->interface->unget_chunk(input_stream, 1, &handle->input_chunk);
        return;
    }
    if (handle->decode_position >= ADXB_GetTotalNumSmpl(handle->decoder)) {
        handle->status = ADXSJD_STATUS_INPUT_END;
        input_stream->interface->unget_chunk(input_stream, 1, &handle->input_chunk);
        return;
    }
    s = ADXB_GetBlkSmpl(handle->decoder);
    {
        SJ *output_stream = handle->output[0];
        n = output_stream->interface->get_num_data(output_stream, 0);
    }
    if (n / 2 < s) {
        input_stream->interface->unget_chunk(input_stream, 1, &handle->input_chunk);
        return;
    }
    if (ADXB_GetFormat(decoder) == ADX_FORMAT_AHX) {
        input_stream->interface->unget_chunk(input_stream, 1, &handle->input_chunk);
    }
    ADXB_EntryData(decoder, handle->input_chunk.data, handle->input_chunk.len);
    ADXB_Start(decoder);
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
        adxt->status = ADXSJD_STATUS_ERROR;
        return;
    }
    adxt->header_length = hdrlen;
    if (ADXB_GetFormat(adxb) == ADX_FORMAT_AU) {
        adxt->wait_for_input = 1;
    }
    if (ADXB_GetFormat(adxb) == ADX_FORMAT_SPSD) {
        memcpy(adxt->spsd_info, ck.data, (ck.len < 0x40) ? ck.len : 0x40);
    }
    fmt = ADXB_GetFormat(adxb);
    if (fmt == ADX_FORMAT_AHX || fmt == 11 || fmt == 20 || fmt == 15) {
        sj->interface->unget_chunk(sj, 1, &ck);
    } else {
        SJ_SplitChunk(&ck, hdrlen, &ck, &ck2);
        sj->interface->put_chunk(sj, 0, &ck);
        sj->interface->unget_chunk(sj, 1, &ck2);
    }
    adxt->status = ADXSJD_STATUS_DECODING;
}

void ADXSJD_Stop(AdxSjdHandle *handle) {
    ADXB_Stop(handle->decoder);
    handle->status = ADXSJD_STATUS_STOP;
}

void ADXSJD_Start(AdxSjdHandle *handle) {
    handle->header_length = 0;
    handle->decoded_samples = 0;
    handle->decoded_data_length = 0;
    handle->decode_position = 0;
    handle->max_decode_samples = (0x80000000 - 1);
    handle->trap_num_samples = -1;
    handle->trap_count = 0;
    handle->trap_data_length = 0;
    handle->wait_for_input = 0;
    handle->status = ADXSJD_STATUS_HEADER;
}

// ADXSJD_TermSupply: empty in retail (single blr).
void ADXSJD_TermSupply(AdxSjdHandle *handle) {
}

void ADXSJD_SetMaxDecSmpl(AdxSjdHandle *handle, s32 num_samples) {
    handle->max_decode_samples = num_samples;
    ADXB_SetAhxDecSmpl(handle->decoder, num_samples);
}

void ADXSJD_SetInSj(AdxSjdHandle *handle, SJ *input) {
    handle->input = input;
    ADXB_SetAhxInSj(handle->decoder, input);
}

s32 ADXSJD_GetStat(AdxSjdHandle *handle) {
    return handle->status;
}

void ADXSJD_Destroy(AdxSjdHandle *handle) {
    AdxBasicDecoder *decoder;
    if (handle != 0) {
        decoder = handle->decoder;
        if (decoder != 0) {
            handle->decoder = 0;
            ADXB_Destroy(decoder);
        }
        ADXCRS_Lock();
        memset(handle, 0, sizeof(AdxSjdHandle));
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
        if (adxsjd_obj[index].used == 0) {
            break;
        }
    }
    if (index == ADXSJD_MAX_HANDLES) {
        return 0;
    }
    handle = &adxsjd_obj[index];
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
    handle->status = ADXSJD_STATUS_STOP;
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
    memset(adxsjd_obj, 0, sizeof(adxsjd_obj));
}

void ADXSJD_Init(void) {
    ADXB_Init();
    memset(adxsjd_obj, 0, sizeof(adxsjd_obj));
}
