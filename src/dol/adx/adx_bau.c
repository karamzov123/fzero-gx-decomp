#include "sofdec/adx_status.h"
#include "types.h"
#include "msl/string.h"
#include "sofdec/adx_basic.h"

s16 adxb_ulaw_table[256] = {
    -32124, -31100, -30076, -29052, -28028, -27004, -25980, -24956,
    -23932, -22908, -21884, -20860, -19836, -18812, -17788, -16764,
    -15996, -15484, -14972, -14460, -13948, -13436, -12924, -12412,
    -11900, -11388, -10876, -10364, -9852, -9340, -8828, -8316,
    -7932, -7676, -7420, -7164, -6908, -6652, -6396, -6140,
    -5884, -5628, -5372, -5116, -4860, -4604, -4348, -4092,
    -3900, -3772, -3644, -3516, -3388, -3260, -3132, -3004,
    -2876, -2748, -2620, -2492, -2364, -2236, -2108, -1980,
    -1884, -1820, -1756, -1692, -1628, -1564, -1500, -1436,
    -1372, -1308, -1244, -1180, -1116, -1052, -988, -924,
    -876, -844, -812, -780, -748, -716, -684, -652,
    -620, -588, -556, -524, -492, -460, -428, -396,
    -372, -356, -340, -324, -308, -292, -276, -260,
    -244, -228, -212, -196, -180, -164, -148, -132,
    -120, -112, -104, -96, -88, -80, -72, -64,
    -56, -48, -40, -32, -24, -16, -8, 0,
    32124, 31100, 30076, 29052, 28028, 27004, 25980, 24956,
    23932, 22908, 21884, 20860, 19836, 18812, 17788, 16764,
    15996, 15484, 14972, 14460, 13948, 13436, 12924, 12412,
    11900, 11388, 10876, 10364, 9852, 9340, 8828, 8316,
    7932, 7676, 7420, 7164, 6908, 6652, 6396, 6140,
    5884, 5628, 5372, 5116, 4860, 4604, 4348, 4092,
    3900, 3772, 3644, 3516, 3388, 3260, 3132, 3004,
    2876, 2748, 2620, 2492, 2364, 2236, 2108, 1980,
    1884, 1820, 1756, 1692, 1628, 1564, 1500, 1436,
    1372, 1308, 1244, 1180, 1116, 1052, 988, 924,
    876, 844, 812, 780, 748, 716, 684, 652,
    620, 588, 556, 524, 492, 460, 428, 396,
    372, 356, 340, 324, 308, 292, 276, 260,
    244, 228, 212, 196, 180, 164, 148, 132,
    120, 112, 104, 96, 88, 80, 72, 64,
    56, 48, 40, 32, 24, 16, 8, 0,
};
void ADXB_ExecOneAuUlaw(AdxBasicDecoder *d);
void ADXB_ExecOneAu8(AdxBasicDecoder *d);
void ADXB_ExecOneAu16(AdxBasicDecoder *d);
void *AU_GetInfo(void *header, s32 length, s32 *rate, s32 *channels, s32 *bits, s32 *samples,
                  s32 *codec);

void ADXB_ExecOneAu(AdxBasicDecoder *decoder) {
    if (decoder->codec_type == 2) {
        ADXB_ExecOneAuUlaw(decoder);
    } else if (decoder->codec_type == 1) {
        ADXB_ExecOneAu8(decoder);
    } else {
        ADXB_ExecOneAu16(decoder);
    }
}

void ADXB_ExecOneAuUlaw(AdxBasicDecoder *d) {
    AdxDecodeParams *dp = &d->decode;
    u8 *input = (u8 *)dp->input;
    u16 *pcm, *left, *right;
    s32 i, count;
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
                left[i] = adxb_ulaw_table[input[i * 2]];
                right[i] = adxb_ulaw_table[input[i * 2 + 1]];
            }
        } else {
            for (i = 0; i < count; i++)
                left[i] = adxb_ulaw_table[input[i]];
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

void ADXB_ExecOneAu8(AdxBasicDecoder *d) {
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

void ADXB_ExecOneAu16(AdxBasicDecoder *d) {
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

s32 ADXB_DecodeHeaderAu(AdxBasicDecoder *d, u8 *input, s32 length) {
    s16 data_length;
    s32 codec, samples, bits, channels, rate, result;
    u8 *data;
    d->header_decoded = 1;
    if (length < 8) {
        data_length = 0;
        result = -1;
    } else {
        data = AU_GetInfo(input, length, &rate, &channels, &bits, &samples, &codec);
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
    d->format_type = ADX_FORMAT_AU;
    d->codec_type = codec;
    return data_length;
}

s32 ADXB_CheckAu(const u8 *input) {
    u32 is_match;
    if (memcmp(input, ".snd", 4) == 0 ||
        memcmp(input, ".sd", 4) == 0) {
        is_match = 1;
    } else {
        is_match = 0;
    }
    return is_match;
}

#define LE32(p)                                                         \
    ((u32)(p)[0] | ((u32)(p)[1] << 8) |               \
     ((u32)(p)[2] << 16) | ((u32)(p)[3] << 24))
#define SWAP32(x)                                                       \
    ((((x) >> 24) & 0xFF) | (((x) >> 8) & 0xFF00) |                    \
     (((x) << 8) & 0xFF0000) | ((x) << 24))

void *AU_GetInfo(void *header, s32 length, s32 *rate, s32 *channels, s32 *bits, s32 *samples,
    s32 *codec) {
    u8 *hdr = header;
    u32 magic;
    s32 header_size;
    u32 data_size;
    u32 encoding;

    magic = LE32(hdr);
    if (magic != 0x64732E && magic != 0x646E732E)
        return ((void *)0);
    header_size = LE32(hdr + 4);
    header_size = SWAP32(header_size);
    if (header_size > length)
        return ((void *)0);
    data_size = LE32(hdr + 8);
    data_size = SWAP32(data_size);
    encoding = LE32(hdr + 12);
    encoding = SWAP32(encoding);
    switch (encoding) {
    case 1:
        *codec = 2;
        *bits = 8;
        break;
    case 2:
        *codec = 1;
        *bits = 8;
        break;
    case 3:
        *codec = 0;
        *bits = 16;
        break;
    default: return ((void *)0);
    }
    *rate = LE32(hdr + 16);
    *rate = SWAP32(*rate);
    *channels = LE32(hdr + 20);
    *channels = SWAP32(*channels);
    if (*codec == 2)
        *samples = (s32)data_size / *channels;
    else if (*codec == 1)
        *samples = (s32)data_size / *channels;
    else if (*codec == 0)
        *samples = ((s32)data_size / 2) / *channels;
    else
        *samples = 0x7FFF0000;
    return hdr + header_size;
}
