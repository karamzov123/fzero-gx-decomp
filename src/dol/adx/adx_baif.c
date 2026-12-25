#include "sofdec/adx_status.h"
#include "types.h"
#include "msl/string.h"
#include "sofdec/adx_basic.h"

void ADXB_ExecOneAiff8(AdxBasicDecoder *d);
void ADXB_ExecOneAiff16(AdxBasicDecoder *d);
u8 *AIFF_GetInfo(u8 *header, s32 *rate, s32 *channels, s32 *bits,
                           s32 *samples);

void ADXB_ExecOneAiff(AdxBasicDecoder *decoder) {
    if (decoder->codec_type == 1) {
        ADXB_ExecOneAiff8(decoder);
    } else {
        ADXB_ExecOneAiff16(decoder);
    }
}

void ADXB_ExecOneAiff8(AdxBasicDecoder *d) {
    AdxDecodeParams *dp;
    u8 *input;
    u16 *pcm, *left, *right;
    s32 i, count;
    dp = &d->decode;
    input = (u8 *)dp->input;
    if (d->status == ADXB_STATUS_START && ADXPD_GetStat(d->expander) == ADXPD_STATUS_STOP) {
        d->get_write_info(d->get_write_object, &dp->write_position, &dp->room, &dp->loop_samples);
        count = dp->pcm_size - dp->write_position;
        if (count > dp->room)
            count = dp->room;
        if (count > dp->input_blocks)
            count = dp->input_blocks;
        pcm = (u16 *)dp->pcm_buffer;
        left = &pcm[dp->write_position];
        if (d->channel_count == 2) {
            right = &pcm[dp->pcm_distance + dp->write_position];
            for (i = 0; i < count; i++) {
                left[i] = input[i * 2] * 256;
                right[i] = input[i * 2 + 1] * 256;
            }
        } else {
            for (i = 0; i < count; i++)
                left[i] = input[i] * 256;
        }
        d->decoded_samples = count;
        d->decoded_data_length = count * d->channel_count;
        d->status = ADXB_STATUS_DECODING;
    }
    if (d->status == ADXB_STATUS_DECODING) {
        d->add_write_info(d->add_write_object, d->decoded_data_length, d->decoded_samples);
        d->status = ADXB_STATUS_DONE;
    }
}

void ADXB_ExecOneAiff16(AdxBasicDecoder *d) {
    AdxDecodeParams *dp;
    u16 *pcm, *left, *right;
    u16 *input;
    u16 sample;
    s32 i, count;
    dp = &d->decode;
    input = (u16 *)dp->input;
    if (d->status == ADXB_STATUS_START && ADXPD_GetStat(d->expander) == ADXPD_STATUS_STOP) {
        d->get_write_info(d->get_write_object, &dp->write_position, &dp->room, &dp->loop_samples);
        count = dp->pcm_size - dp->write_position;
        if (count > dp->room)
            count = dp->room;
        if (count > dp->input_blocks)
            count = dp->input_blocks;
        pcm = (u16 *)dp->pcm_buffer;
        left = &pcm[dp->write_position];
        if (d->channel_count == 2) {
            right = &pcm[dp->pcm_distance + dp->write_position];
            for (i = 0; i < count; i++) {
                sample = input[i * 2];
                left[i] = (sample << 8) | (sample >> 8);
                sample = input[i * 2 + 1];
                right[i] = (sample << 8) | (sample >> 8);
            }
        } else {
            for (i = 0; i < count; i++) {
                left[i] = input[i] >> 8 | input[i] << 8;
            }
        }
        d->decoded_samples = count;
        d->decoded_data_length = d->channel_count * (count * 2);
        d->status = ADXB_STATUS_DECODING;
    }
    if (d->status == ADXB_STATUS_DECODING) {
        d->add_write_info(d->add_write_object, d->decoded_data_length, d->decoded_samples);
        d->status = ADXB_STATUS_DONE;
    }
}

s32 ADXB_DecodeHeaderAiff(AdxBasicDecoder *d, u8 *input, s32 length) {
    s16 data_length;
    s32 samples, bits, channels, rate, result;
    u8 *data;
    d->header_decoded = 1;
    if (length < 4096) {
        data_length = 0;
        result = -1;
    } else {
        data = AIFF_GetInfo(input, &rate, &channels, &bits, &samples);
        if (data == ((void *)0)) {
            result = -1;
        } else {
            data_length = data - input;
            if (data_length <= 0) {
                result = -1;
            } else {
                d->sample_rate = rate;
                d->channel_count = channels;
                d->bits_per_sample = bits;
                d->total_samples = samples;
                d->encoding = -1;
                d->block_length = d->channel_count * d->bits_per_sample / 8;
                d->samples_per_block = 1;
                result = 0;
            }
        }
    }
    if (result < 0)
        return 0;
    d->coefficient = 0;
    d->loop_count = d->loop_type = 0;
    d->loop_insert_samples = d->loop_start_sample = d->loop_start_offset = d->loop_end_sample =
        d->loop_end_offset = 0;
    d->decode.channel_count = d->channel_count;
    d->decode.block_size = d->block_length;
    d->decode.samples_per_block = d->samples_per_block;
    d->decode.pcm_buffer = d->pcm_buffer;
    d->decode.pcm_size = d->pcm_size;
    d->decode.pcm_distance = d->pcm_distance;
    d->total_decoded_samples = d->current_write_position = 0;
    d->format_type = ADX_FORMAT_AIFF;
    if (d->bits_per_sample == 8)
        d->codec_type = 1;
    else
        d->codec_type = 0;
    return data_length;
}

s32 ADXB_CheckAiff(const u8 *input) {
    u32 is_match;
    if (memcmp(input, "FORM", 4) == 0 &&
        memcmp(input + 8, "AIFF", 4) == 0) {
        is_match = 1;
    } else {
        is_match = 0;
    }
    return is_match;
}

u8 *AIFF_GetInfo(u8 *header, s32 *rate, s32 *channels, s32 *bits,
                           s32 *samples) {
    u8 *p;
    u8 *end;
    u8 *data;
    signed long id;
    s32 size;
    signed long form;
    s32 have_comm;
    s32 have_ssnd;
    u16 exp;
    u16 mant;
    unsigned long offset;
    p = header + 12;
    have_comm = 0;
    have_ssnd = 0;
    data = ((void *)0);
    id = ((u32)(header)[0] | ((u32)(header)[1] << 8) |
          ((u32)(header)[2] << 16) | ((u32)(header)[3] << 24));
    size = ((u32)(header + 4)[0] | ((u32)(header + 4)[1] << 8) |
            ((u32)(header + 4)[2] << 16) | ((u32)(header + 4)[3] << 24));
    size = ((((size) >> 24) & 0xFF) | (((size) >> 8) & 0xFF00) | (((size) << 8) & 0xFF0000) |
            ((size) << 24));
    form = ((u32)(header + 8)[0] | ((u32)(header + 8)[1] << 8) |
            ((u32)(header + 8)[2] << 16) | ((u32)(header + 8)[3] << 24));
    if (id != 0x4D524F46)
        return ((void *)0);
    if (form != 0x46464941)
        return ((void *)0);
    end = p + size - 4;
    while (p < end) {
        id = ((u32)(p)[0] | ((u32)(p)[1] << 8) | ((u32)(p)[2] << 16) |
              ((u32)(p)[3] << 24));
        size = ((u32)(p + 4)[0] | ((u32)(p + 4)[1] << 8) |
                ((u32)(p + 4)[2] << 16) | ((u32)(p + 4)[3] << 24));
        size = ((((size) >> 24) & 0xFF) | (((size) >> 8) & 0xFF00) | (((size) << 8) & 0xFF0000) |
                ((size) << 24));
        p += 8;
        switch (id) {
        case 0x4D4D4F43:
            if (have_comm != 0)
                break;
            if (size < 18)
                return ((void *)0);
            have_comm = 1;
            *channels = (p[0] & 0xFF) | ((p[1] & 0xFFFF) << 8);
            *channels = ((((*channels) >> 8) & 0xFF) | (((*channels) & 0xFF) << 8));
            *samples = ((u32)(p + 2)[0] | ((u32)(p + 2)[1] << 8) |
                        ((u32)(p + 2)[2] << 16) | ((u32)(p + 2)[3] << 24));
            *samples = ((((*samples) >> 24) & 0xFF) | (((*samples) >> 8) & 0xFF00) |
                        (((*samples) << 8) & 0xFF0000) | ((*samples) << 24));
            *bits = (p[6] & 0xFF) | ((p[7] & 0xFFFF) << 8);
            *bits = ((((*bits) >> 8) & 0xFF) | (((*bits) & 0xFF) << 8));
            exp = (((((u16)(p[8] | (p[9] << 8))) >> 8) & 0xFF) |
                   ((((u16)(p[8] | (p[9] << 8))) & 0xFF) << 8));
            mant = (((((u16)(p[10] | (p[11] << 8))) >> 8) & 0xFF) |
                    ((((u16)(p[10] | (p[11] << 8))) & 0xFF) << 8));
            p += 0x12;
            *rate = (signed long)mant >> (0x400E - exp);
            if (have_ssnd != 0)
                return data;
            break;
        case 0x444E5353:
            if (have_ssnd != 0)
                break;
            have_ssnd = 1;
            offset = ((u32)(p)[0] | ((u32)(p)[1] << 8) |
                      ((u32)(p)[2] << 16) | ((u32)(p)[3] << 24));
            offset = ((((offset) >> 24) & 0xFF) | (((offset) >> 8) & 0xFF00) |
                      (((offset) << 8) & 0xFF0000) | ((offset) << 24));
            p += 4;
            data = p + offset;
            if (have_comm != 0)
                return data;
            break;
        default:
            p += (size + 1) & ~1;
            break;
        }
    }
    return data;
}
