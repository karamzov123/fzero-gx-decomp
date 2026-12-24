#include "types.h"
#include "byte_order.h"
#include "msl/string.h"
#include "sofdec/adx_basic.h"

char *adxb_wav_fmt_id = "fmt ";
char *adxb_wav_data_id = "data";

typedef struct {
    u16 formatTag;
    u16 channels;
    u32 sampleRate;
    u32 byteRate;
    u16 blockAlign;
    u16 bitsPerSample;
} WavFormat;

void ADXB_ExecOneWav4(AdxBasicDecoder *decoder);
void ADXB_ExecOneWav8(AdxBasicDecoder *decoder);
void ADXB_ExecOneWav16(AdxBasicDecoder *decoder);
s32 ADX_DecodeInfoWav(u8 *buf, s32 size, s16 *dataOffset, s8 *encoding, s8 *bits, s8 *blockAlign,
                s8 *channels, s32 *sampleRate, s32 *sampleCount, s32 *samplesPerBlock,
                s16 *codec);

void ADXB_ExecOneWav(AdxBasicDecoder *decoder) {
    if (decoder->codec_type == 2) {
        ADXB_ExecOneWav4(decoder);
    } else if (decoder->codec_type == 1) {
        ADXB_ExecOneWav8(decoder);
    } else if (decoder->codec_type == 0) {
        ADXB_ExecOneWav16(decoder);
    }
}

s32 ADXB_CheckWav(const u8 *input) {
    u32 is_match;
    if (memcmp(input, "RIFF", 4) == 0 &&
        memcmp((const u8 *)input + 8, "WAVE", 4) == 0) {
        is_match = 1;
    } else {
        is_match = 0;
    }
    return is_match;
}

void ADXB_ExecOneWav4(AdxBasicDecoder *decoder) {
    AdxDecodeParams *params;
    u16 *pcm;
    u16 *left;
    u16 *right;
    const u8 *input;
    s32 i;
    s32 count;
    params = &decoder->decode;
    input = (const u8 *)params->input;
    if (decoder->status == 1 && ADXPD_GetStat(decoder->expander) == 0) {
        decoder->get_write_info(decoder->get_write_object, &params->write_position, &params->room,
                                &params->loop_samples);
        count = params->pcm_size - params->write_position;
        if (count > params->room) {
            count = params->room;
        }
        if (count > params->input_blocks) {
            count = params->input_blocks;
        }
        pcm = (u16 *)params->pcm_buffer;
        left = &pcm[params->write_position];
        if (decoder->channel_count == 2) {
            right = &pcm[params->pcm_distance + params->write_position];
            for (i = 0; i < count; i++) {
                left[i] = input[i * 4] | input[i * 4 + 2] * 256;
                right[i] = input[i * 4 + 1] | input[i * 4 + 3] * 256;
            }
        } else {
            for (i = 0; i < count; i++) {
                left[i] = input[i * 2] | input[i * 2 + 1] * 256;
            }
        }
        decoder->decoded_samples = count;
        decoder->decoded_data_length = count * 2 * decoder->channel_count;
        decoder->status = 2;
    }
    if (decoder->status == 2) {
        decoder->add_write_info(decoder->add_write_object, decoder->decoded_data_length,
                                decoder->decoded_samples);
        decoder->status = 3;
    }
}

void ADXB_ExecOneWav8(AdxBasicDecoder *decoder) {
    AdxDecodeParams *params;
    u16 *pcm;
    u16 *left;
    u16 *right;
    const u8 *input;
    s32 i;
    s32 count;
    params = &decoder->decode;
    input = (const u8 *)params->input;
    if (decoder->status == 1 && ADXPD_GetStat(decoder->expander) == 0) {
        decoder->get_write_info(decoder->get_write_object, &params->write_position, &params->room,
                                &params->loop_samples);
        count = params->pcm_size - params->write_position;
        if (count > params->room) {
            count = params->room;
        }
        if (count > params->input_blocks) {
            count = params->input_blocks;
        }
        pcm = (u16 *)params->pcm_buffer;
        left = &pcm[params->write_position];
        if (decoder->channel_count == 2) {
            right = &pcm[params->pcm_distance + params->write_position];
            for (i = 0; i < count; i++) {
                left[i] = (input[i * 2] - 128) * 256;
                right[i] = (input[i * 2 + 1] - 128) * 256;
            }
        } else {
            for (i = 0; i < count; i++) {
                left[i] = (input[i] - 128) * 256;
            }
        }
        decoder->decoded_samples = count;
        decoder->decoded_data_length = count * decoder->channel_count;
        decoder->status = 2;
    }
    if (decoder->status == 2) {
        decoder->add_write_info(decoder->add_write_object, decoder->decoded_data_length,
                                decoder->decoded_samples);
        decoder->status = 3;
    }
}

void ADXB_ExecOneWav16(AdxBasicDecoder *decoder) {
    const u16 *input;
    u16 *left;
    u16 *right;
    s32 i;
    s32 count;
    input = decoder->decode.input;
    if (decoder->status == 1 && ADXPD_GetStat(decoder->expander) == 0) {
        decoder->get_write_info(decoder->get_write_object, &decoder->decode.write_position,
                                &decoder->decode.room, &decoder->decode.loop_samples);
        count = decoder->decode.pcm_size - decoder->decode.write_position;
        if (count > decoder->decode.room) {
            count = decoder->decode.room;
        }
        if (count > decoder->decode.input_blocks) {
            count = decoder->decode.input_blocks;
        }
        left = (u16 *)decoder->decode.pcm_buffer + decoder->decode.write_position;
        if (decoder->channel_count == 2) {
            right = (u16 *)decoder->decode.pcm_buffer +
                    (decoder->decode.pcm_distance + decoder->decode.write_position);
            for (i = 0; i < count; i++) {
                left[i] = ((((input[i * 2]) >> 8) & 0xFF) | (((input[i * 2]) & 0xFF) << 8));
                right[i] =
                    ((((input[i * 2 + 1]) >> 8) & 0xFF) | (((input[i * 2 + 1]) & 0xFF) << 8));
            }
        } else {
            for (i = 0; i < count; i++) {
                left[i] = ((((input[i]) >> 8) & 0xFF) | (((input[i]) & 0xFF) << 8));
            }
        }
        decoder->decoded_samples = count;
        decoder->decoded_data_length = count * 2 * decoder->channel_count;
        decoder->status = 2;
    }
    if (decoder->status == 2) {
        decoder->add_write_info(decoder->add_write_object, decoder->decoded_data_length,
                                decoder->decoded_samples);
        decoder->status = 3;
    }
}

s32 ADXB_DecodeHeaderWav(AdxBasicDecoder *decoder, u8 *input, s32 length) {
    s16 local;
    s32 result;

    decoder->header_decoded = 1;
    result = ADX_DecodeInfoWav(input, length, &local, &decoder->encoding, &decoder->bits_per_sample,
                         &decoder->block_length, &decoder->channel_count, (s32 *)&decoder->sample_rate,
                         (s32 *)&decoder->total_samples, (s32 *)&decoder->samples_per_block,
                         &decoder->codec_type);
    if (result < 0) {
        return 0;
    }
    decoder->coefficient = 0;
    decoder->loop_type = 0;
    decoder->loop_count = 0;
    decoder->loop_end_offset = 0;
    decoder->loop_end_sample = 0;
    decoder->loop_start_offset = 0;
    decoder->loop_start_sample = 0;
    decoder->loop_insert_samples = 0;
    decoder->decode.channel_count = decoder->channel_count;
    decoder->decode.block_size = decoder->block_length;
    decoder->decode.samples_per_block = decoder->samples_per_block;
    decoder->decode.pcm_buffer = decoder->pcm_buffer;
    decoder->decode.pcm_size = decoder->pcm_size;
    decoder->decode.pcm_distance = decoder->pcm_distance;
    decoder->current_write_position = 0;
    decoder->total_decoded_samples = 0;
    decoder->format_type = 1;
    return local;
}

#define WAV_SWAP16(x) LE_SWAPPED(x, (((x) >> 8) & 0xFF) | (((x) & 0xFF) << 8))

#define WAV_SWAP32(x) \
    LE_SWAPPED(x, (((x) >> 24) & 0xFF) | (((x) >> 8) & 0xFF00) | (((x) << 8) & 0xFF0000) | ((x) << 24))

/* WARNING: compiler-diff device, not original code (suspected CRI compiler difference, docs/CRI_COMPILER.md):
 * keeps the dead address compares below alive until register allocation. */
#pragma opt_dead_assignments off
s32 ADX_DecodeInfoWav(u8 *buf, s32 size, s16 *dataOffset, s8 *encoding, s8 *bits, s8 *blockAlign,
                s8 *channels, s32 *sampleRate, s32 *sampleCount, s32 *samplesPerBlock,
                s16 *codec) {
    WavFormat *fmt;
    s32 i;
    s32 dataSize;
    s16 *cd;
    s32 *perBlock;
    s32 *count;
    s32 escaped;

    /* WARNING: compiler-diff device, not original code (suspected CRI compiler difference, docs/CRI_COMPILER.md):
     * copies of the stack parameters, needed by the address compares below. */
    count = sampleCount;
    perBlock = samplesPerBlock;
    cd = codec;
    /* WARNING: compiler-diff device, not original code (suspected CRI compiler difference, docs/CRI_COMPILER.md):
     * dead compares of the stack-parameter addresses. They mark the slots as escaped, which gives retail's load
     * order, and emit nothing. */
    escaped = &sampleCount == &samplesPerBlock;
    escaped = (void *)&samplesPerBlock == &codec;
    for (i = 0; i < size; i++) {
        if (memcmp(&buf[i], adxb_wav_fmt_id, 4) == 0) {
            break;
        }
    }
    if (i == size) {
        return -1;
    }
    if (i % 4 != 0) {
        return -1;
    }
    fmt = (WavFormat *)&buf[i + 8];
    if ((s16)WAV_SWAP16(fmt->formatTag) > 1) {
        return -1;
    }
    for (i = 0; i < size; i++) {
        if (memcmp(&buf[i], adxb_wav_data_id, 4) == 0) {
            break;
        }
    }
    if (i == size) {
        return -1;
    }
    dataSize = WAV_SWAP32(*(u32 *)&buf[i + 4]);
    *dataOffset = i + 8;
    *encoding = -1;
    *sampleRate = WAV_SWAP32(fmt->sampleRate);
    *channels = WAV_SWAP16(fmt->channels);
    *bits = WAV_SWAP16(fmt->bitsPerSample);
    *blockAlign = WAV_SWAP16(fmt->blockAlign);
    *count = dataSize / *blockAlign;
    *perBlock = 1;
    if (*bits == 16) {
        *cd = 0;
    } else if (*bits == 8) {
        *cd = 1;
    } else if (*bits == 4) {
        *blockAlign = *channels * 2;
        *perBlock = 4;
        *count = dataSize / 2 / *channels;
        *bits = 16;
        *cd = 2;
    }
    if (*bits == 0) {
        return -1;
    }
    if (*blockAlign == 0) {
        return -1;
    }
    if (*channels <= 0 || *channels > 2) {
        return -1;
    }
    return *sampleRate == 0 ? -1 : 0;
}
#pragma opt_dead_assignments reset
