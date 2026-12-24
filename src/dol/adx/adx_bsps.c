#include "types.h"
#include "msl/string.h"
#include "sofdec/adx_basic.h"

typedef struct SpsdHeader {
    u8 pad_0[0x7];
    u8 data_offset;
    u8 bit_size;
    u8 channel_flags;
    u8 pad_A[0x2];
    s32 data_size;
    u8 pad_10[0x1A];
    u16 sample_rate;
} SpsdHeader;

s32 ADX_DecodeInfoSpsd(SpsdHeader *header, s32 size, s16 *data_offset, s8 *encoding, s8 *bits,
                s8 *block_align, s8 *channels, s32 *sample_rate, s32 *sample_count,
                s32 *samples_per_block, s16 *codec);

s32 ADXB_CheckSpsd(const u8 *input) {
    return memcmp(input, "SPSD", 4) == 0;
}

void ADXB_ExecOneSpsd(AdxBasicDecoder *decoder) {
    AdxDecodeParams *params;
    s16 *pcm;
    s16 *left;
    s16 *right;
    const u16 *input;
    s32 i;
    s32 count;

    params = &decoder->decode;
    input = params->input;
    if (decoder->status == 1 && ADXPD_GetStat(decoder->expander) == 0) {
        decoder->get_write_info(decoder->get_write_object, &params->write_position, &params->room,
                                &params->loop_samples);
        count = params->pcm_size - params->write_position;
        if (count > params->room) count = params->room;
        if (count > params->input_blocks) count = params->input_blocks;
        pcm = params->pcm_buffer;
        left = &pcm[params->write_position];
        if (decoder->channel_count == 2) {
            right = &pcm[params->pcm_distance + params->write_position];
            for (i = 0; i < count; i++) {
                left[i] = input[i * 2];
                right[i] = input[i * 2 + 1];
            }
        } else {
            for (i = 0; i < count; i++) left[i] = input[i];
        }
        decoder->decoded_samples = count;
        decoder->decoded_data_length = decoder->channel_count * (count << 1);
        decoder->status = 2;
    }
    if (decoder->status == 2) {
        decoder->add_write_info(decoder->add_write_object, decoder->decoded_data_length,
                                decoder->decoded_samples);
        decoder->status = 3;
    }
}

s32 ADXB_DecodeHeaderSpsd(AdxBasicDecoder *decoder, u8 *input, s32 input_length) {
    s16 data_length;

    decoder->header_decoded = 1;
    if (ADX_DecodeInfoSpsd((SpsdHeader *)input, input_length, &data_length, &decoder->encoding, &decoder->bits_per_sample,
                    &decoder->block_length, &decoder->channel_count, &decoder->sample_rate,
                    &decoder->total_samples, &decoder->samples_per_block, &decoder->codec_type) < 0) {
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
    decoder->format_type = 2;
    return data_length;
}

/* WARNING: compiler-diff device, not original code (suspected CRI compiler difference, docs/CRI_COMPILER.md):
 * keeps the dead address compares below alive until register allocation. */
#pragma opt_dead_assignments off
s32 ADX_DecodeInfoSpsd(SpsdHeader *header, s32 size, s16 *data_offset, s8 *encoding, s8 *bits,
                s8 *block_align, s8 *channels, s32 *sample_rate, s32 *sample_count,
                s32 *samples_per_block, s16 *codec) {
    u8 bit_size;
    s32 escaped;
    s16 *cd;
    s32 *per;
    s32 *count;

    /* WARNING: compiler-diff device, not original code (suspected CRI compiler difference, docs/CRI_COMPILER.md):
     * dead compares of the stack-parameter addresses give retail's load order. The copies keep the three loads
     * in the entry block. The honest form uses the parameters directly. */
    count = sample_count;
    per = samples_per_block;
    cd = codec;
    escaped = (intptr_t)&sample_count == size;
    escaped = (intptr_t)&samples_per_block == size;
    escaped = (intptr_t)&codec == size;
    *data_offset = header->data_offset * 16;
    *channels = (header->channel_flags & 3) + 1;
    *sample_rate = header->sample_rate;
    bit_size = header->bit_size;
    switch (bit_size) {
    case 0:
        *bits = 16;
        *block_align = *channels * 2;
        *per = 1;
        *count = header->data_size / 2;
        *cd = 0;
        break;
    case 1:
        *bits = 8;
        *block_align = *channels;
        *per = 1;
        *count = header->data_size;
        *cd = 1;
        break;
    case 2:
    case 3:
        *bits = 4;
        *block_align = *channels;
        *per = 2;
        *count = header->data_size * 2;
        *cd = 2;
        break;
    }
    *block_align = 2;
    *per = 1;
    *count = header->data_size / 2;
    *bits = 16;
    *encoding = -1;
    return 0;
}
#pragma opt_dead_assignments reset
