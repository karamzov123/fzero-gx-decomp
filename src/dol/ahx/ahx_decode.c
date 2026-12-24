#include "types.h"
#include "msl/string.h"
#include "ppc_intrinsics.h"
#include "dol/ahx.h"

typedef struct AhxHeader {
    u8 encoding;
    u8 block_size;
    u8 bits_per_sample;
    s8 channel_count;
    u32 sample_rate;
    u32 total_samples;
    s16 cutoff_frequency;
    s16 loop_count;
    u8 pad_10[0x14];
    AhxPair channel0_info_head;
    u32 channel0_info_tail;
    AhxPair channel1_info_head;
    u32 channel1_info_tail;
    u8 version;
    u8 revision;
} AhxHeader;

extern s32 ahxStereoBounds[3][4];
extern s32 ahxSampleRates[2][4];
extern s8 ahxUngroup3[];
extern s8 ahxUngroup5[];
extern s8 ahxUngroup9[];
extern u32 ahxBitsReadCount;
extern s32 ahxDecoderRefs;
extern u32 ahx_decode_cleared_u32;
extern u32 ahxDecoderTimes[6];
extern u8 ahxStreamHeader[512];
extern AhxDecoder *ahxDecoderSlots[16];

extern s32 AhxGetBitAllocTable(s32, MpaAllocEntry (**)[16]);

s32 AhxDecoderParseStreamHeader(u8 *, u32, u32 *, AhxHeader *);

void AhxDecoderReadSamples(AhxBits *bits, AhxStreamInfo *info, void *allocation, void *scale_factors, s32 part, void *samples) {
    void *channel_alloc, *channel_scale, *channel_samples;
    void *alloc_column, *scale_column, *sample_column;
    MpaAllocEntry (*subband_table)[16];
    s32 subband;
    s32 channel;
    s32 bit_count;
    s32 channel_count, subband_limit, stereo_bound;
    MpaAllocEntry (*alloc_table)[16];
    void *part_scale_factors;
    s32 alloc_index;
    MpaAllocEntry *quantizer;
    f32 scale_factor, sample_scale, offset;
    u32 mask;
    s32 level_count;
    f32 zero, silence;
    void *silent_samples, *silent_column;
    s32 silent_subband, silent_channel;
    s32 packed_codes, sample_code, second_code, third_code, group_code;
    s8 *tp;
    s32 b;
    s32 k;
    alloc_table = info->alloc;
    channel_count = info->channels;
    subband_limit = info->subbands;
    stereo_bound = info->joint_bound;
    ahx_decode_cleared_u32 = 0;
    part_scale_factors = (u8 *)scale_factors + (part << 7);
    ahxBitsReadCount = 0;
    subband = 0;
    subband_table = alloc_table;
    alloc_column = allocation;
    sample_column = samples;
    scale_column = part_scale_factors;
    while (subband < subband_limit) {
        channel_alloc = alloc_column;
        channel_scale = scale_column;
        channel_samples = sample_column;
        channel = 0;
        while (channel < (subband < stereo_bound ? channel_count : 1)) {
            alloc_index = *(s32 *)channel_alloc;
            if (alloc_index != 0) {
                quantizer = &(*subband_table)[alloc_index];
                scale_factor = ahxScaleFactors[*(u32 *)channel_scale];
                sample_scale = quantizer->scale * scale_factor;
                offset = quantizer->offset * scale_factor;
                if ((s32)quantizer->group == 3) {
                    bit_count = quantizer->bits;
                    if (bit_count <= 8) {
                        packed_codes = AhxBitsRead(bits, bit_count + (bit_count + bit_count));
                        mask = ahxSampleMasks[bit_count];
                        *(f32 *)((u8 *)channel_samples + 256) = sample_scale * (f32)(s32)(packed_codes & mask) + offset;
                        packed_codes >>= bit_count;
                        *(f32 *)((u8 *)channel_samples + 128) = sample_scale * (f32)(s32)(packed_codes & mask) + offset;
                        packed_codes >>= bit_count;
                        *(f32 *)channel_samples = (f32)packed_codes * sample_scale + offset;
                    } else {
                        sample_code = AhxBitsRead(bits, bit_count);
                        *(f32 *)channel_samples = (f32)sample_code * sample_scale + offset;
                        second_code = AhxBitsRead(bits, bit_count);
                        *(f32 *)((u8 *)channel_samples + 128) = (f32)second_code * sample_scale + offset;
                        third_code = AhxBitsRead(bits, bit_count);
                        *(f32 *)((u8 *)channel_samples + 256) = (f32)third_code * sample_scale + offset;
                    }
                } else {
                    level_count = quantizer->steps;
                    group_code = AhxBitsRead(bits, quantizer->bits);
                    if (level_count == 3) {
                        tp = &ahxUngroup3[group_code];
                        b = tp[0];
                        *(f32 *)channel_samples = (f32)b * sample_scale + offset;
                        b = tp[32];
                        *(f32 *)((u8 *)channel_samples + 128) = (f32)b * sample_scale + offset;
                        b = tp[64];
                        *(f32 *)((u8 *)channel_samples + 256) = (f32)b * sample_scale + offset;
                    } else if (level_count == 5) {
                        tp = &ahxUngroup5[group_code];
                        b = tp[0];
                        *(f32 *)channel_samples = (f32)b * sample_scale + offset;
                        b = tp[128];
                        *(f32 *)((u8 *)channel_samples + 128) = (f32)b * sample_scale + offset;
                        b = tp[256];
                        *(f32 *)((u8 *)channel_samples + 256) = (f32)b * sample_scale + offset;
                    } else if (level_count == 9) {
                        tp = &ahxUngroup9[group_code];
                        b = tp[0];
                        *(f32 *)channel_samples = (f32)b * sample_scale + offset;
                        b = tp[1024];
                        *(f32 *)((u8 *)channel_samples + 128) = (f32)b * sample_scale + offset;
                        b = tp[2048];
                        *(f32 *)((u8 *)channel_samples + 256) = (f32)b * sample_scale + offset;
                    } else {
                        sample_code = group_code % level_count;
                        *(f32 *)channel_samples = (f32)sample_code * sample_scale + offset;
                        group_code /= level_count;
                        sample_code = group_code % level_count;
                        *(f32 *)((u8 *)channel_samples + 128) = (f32)sample_code * sample_scale + offset;
                        group_code /= level_count;
                        sample_code = group_code % level_count;
                        *(f32 *)((u8 *)channel_samples + 256) = (f32)sample_code * sample_scale + offset;
                    }
                }
            } else {
                zero = 0.0f;
                *(f32 *)channel_samples = zero;
                *(f32 *)((u8 *)channel_samples + 128) = zero;
                *(f32 *)((u8 *)channel_samples + 256) = zero;
            }
            if (channel_count == 2 && subband >= stereo_bound) {
                *(f32 *)((u8 *)sample_column + 384) = *(f32 *)sample_column;
                *(f32 *)((u8 *)sample_column + 512) = *(f32 *)((u8 *)sample_column + 128);
                *(f32 *)((u8 *)sample_column + 640) = *(f32 *)((u8 *)sample_column + 256);
            }
            channel_alloc = (u8 *)channel_alloc + 128;
            channel_scale = (u8 *)channel_scale + 384;
            channel_samples = (u8 *)channel_samples + 384;
            channel++;
        }
        alloc_column = (u8 *)alloc_column + 4;
        scale_column = (u8 *)scale_column + 4;
        sample_column = (u8 *)sample_column + 4;
        subband_table++;
        subband++;
    }
    silence = 0.0f;
    silent_column = (u8 *)samples + subband_limit * 4;
    for (silent_subband = subband_limit; silent_subband < 32; silent_subband++) {
        silent_samples = silent_column;
        for (silent_channel = 0; silent_channel < channel_count; silent_channel++) {
            for (k = 0; k < 3; k++) {
                ((f32 *)silent_samples)[k * 32] = silence;
            }
            silent_samples = (u8 *)silent_samples + 384;
        }
        silent_column = (u8 *)silent_column + 4;
    }
}

void AhxDecoderReadScaleFactors(AhxBits *bits, AhxStreamInfo *info,
                 u32 allocation[][32], s32 scfsi[][32], s32 scale_factors[][3][32]) {
    s32 subband_limit;
    s32 channel_count;
    s32 subband;
    s32 channel;

    subband_limit = info->subbands;
    channel_count = info->channels;
    for (subband = 0; subband < subband_limit; subband++) {
        for (channel = 0; channel < channel_count; channel++) {
            if (allocation[channel][subband] != 0) {
                scfsi[channel][subband] = AhxBitsRead(bits, 2);
            }
        }
    }
    for (subband = subband_limit; subband < 32; subband++) {
        for (channel = 0; channel < channel_count; channel++) {
            scfsi[channel][subband] = 0;
        }
    }
    for (subband = 0; subband < subband_limit; subband++) {
        for (channel = 0; channel < channel_count; channel++) {
            if (allocation[channel][subband] != 0) {
                switch (scfsi[channel][subband]) {
                case 0:
                    scale_factors[channel][0][subband] = AhxBitsRead(bits, 6);
                    scale_factors[channel][1][subband] = AhxBitsRead(bits, 6);
                    scale_factors[channel][2][subband] = AhxBitsRead(bits, 6);
                    break;
                case 1:
                    scale_factors[channel][0][subband] = scale_factors[channel][1][subband] = AhxBitsRead(bits, 6);
                    scale_factors[channel][2][subband] = AhxBitsRead(bits, 6);
                    break;
                case 3:
                    scale_factors[channel][0][subband] = AhxBitsRead(bits, 6);
                    scale_factors[channel][1][subband] = scale_factors[channel][2][subband] = AhxBitsRead(bits, 6);
                    break;
                case 2:
                    scale_factors[channel][0][subband] = scale_factors[channel][1][subband] = scale_factors[channel][2][subband] = AhxBitsRead(bits, 6);
                    break;
                }
            } else {
                scale_factors[channel][0][subband] = scale_factors[channel][1][subband] = scale_factors[channel][2][subband] = 63;
            }
        }
    }
    for (subband = subband_limit; subband < 32; subband++) {
        for (channel = 0; channel < channel_count; channel++) {
            scale_factors[channel][0][subband] = scale_factors[channel][1][subband] = scale_factors[channel][2][subband] = 63;
        }
    }
}


int AhxDecoderGetSamplesPerGranule(AhxDecoder *decoder) {
    return 96;
}

int AhxDecoderGetBitsPerSample(AhxDecoder *decoder) {
    return 16;
}

s32 AhxDecoderGetChannelCount(AhxDecoder *decoder) {
    if ((s8)decoder->frame_ready == 0) {
        return 0;
    }
    return decoder->info.channels;
}

s32 AhxDecoderDecodeGranule(AhxDecoder *decoder, s16 *left, s16 *right, s32 count) {
    int channels = decoder->info.channels;
    int i;

    if (decoder->granule == 12) {
        return 0;
    }

    ahxDecoderTimes[0] = AhxGetTimeStub();
    AhxDecoderReadSamples(decoder->bits, &decoder->info, decoder->subband_tables, decoder->subband_tables[4], decoder->granule >> 2, decoder->samples);

    ahxDecoderTimes[3] = AhxGetTimeStub();
    for (i = 0; i < 3; i++) {
        AhxSynthFilter(decoder->synth, decoder->samples + i * 32, 0, left + i * 32);
    }

    ahxDecoderTimes[4] = AhxGetTimeStub();
    if (channels >= 2) {
        for (i = 0; i < 3; i++) {
            AhxSynthFilter(decoder->synth, decoder->samples + 96 + i * 32, 1, right + i * 32);
        }
    }

    ahxDecoderTimes[5] = AhxGetTimeStub();
    decoder->granule++;
    return 0x60;
}

s32 AhxDecoderIsFrameEnd(AhxDecoder *decoder) {
    return (u32)PPC_CNTLZW(12 - decoder->granule) >> 5;
}

/* the column pointers step through obj itself: unk_3B8[j][i] is read as col->unk_3B8[j][0] */
#define COL_STEP(p, bytes) ((AhxDecoder *)((u8 *)(p) + (bytes)))

s32 AhxDecoderReadFrameHeader(AhxDecoder *obj) {
    s32 count;
    s32 total;
    struct { AhxBits *value; } dec;
    struct {
        MpaAllocEntry (*entries)[16];
        s32 j;
        s32 i;
        AhxBits *src;
        AhxDecoder *row;
        AhxDecoder *col;
        MpaAllocEntry (*ent)[16];
        s32 n;
    } loops;
    MpaAllocEntry (*ent2)[16];
    AhxDecoder *col2;
    s32 read_bits;
    AhxDecoder *col3;
    s32 v;

    if (obj->bits == 0) {
        return 0;
    }
    if (AhxBitsSearchSync(obj->bits) != 1) {
        return 1;
    }
    dec.value = obj->bits;
    read_bits = AhxBitsRead(dec.value, 1);
    obj->mpeg_id = read_bits;
    read_bits = AhxBitsRead(dec.value, 2);
    obj->layer = 4 - read_bits;
    read_bits = AhxBitsRead(dec.value, 1);
    obj->has_crc = read_bits == 0;
    read_bits = AhxBitsRead(dec.value, 4);
    obj->bitrate_index = read_bits;
    read_bits = AhxBitsRead(dec.value, 2);
    obj->sample_rate_index = read_bits;
    read_bits = AhxBitsRead(dec.value, 1);
    obj->padding = read_bits;
    read_bits = AhxBitsRead(dec.value, 1);
    obj->private_bit = read_bits;
    read_bits = AhxBitsRead(dec.value, 2);
    obj->mode = read_bits;
    read_bits = AhxBitsRead(dec.value, 2);
    obj->mode_extension = read_bits;
    read_bits = AhxBitsRead(dec.value, 1);
    obj->copyright = read_bits;
    read_bits = AhxBitsRead(dec.value, 1);
    obj->original = read_bits;
    read_bits = AhxBitsRead(dec.value, 2);
    obj->emphasis = read_bits;

    if (obj->info.header_read == 0) {
        if (obj->mode == 3) {
            obj->info.channels = 1;
        } else {
            obj->info.channels = 2;
        }
    }
    if (obj->layer == 2) {
        obj->info.subbands = AhxGetBitAllocTable(0, &obj->info.alloc);
    } else {
        obj->info.subbands = 32;
    }
    if (obj->mode == 1) {
        obj->info.joint_bound = ahxStereoBounds[obj->layer][obj->mode_extension];
    } else {
        obj->info.joint_bound = obj->info.subbands;
    }
    if (obj->info.header_read == 0) {
        obj->info.sample_rate = ahxSampleRates[obj->mpeg_id][obj->sample_rate_index];
    }

    loops.entries = obj->info.alloc;
    loops.j = 0;
    loops.i = 0;
    loops.src = obj->bits;
    loops.row = obj;
    loops.col = obj;
    loops.ent = loops.entries;
    total = obj->info.subbands;
    count = obj->info.channels;
    loops.n = obj->info.joint_bound;
    for (; loops.i < loops.n; loops.i++) {
        loops.row = loops.col;
        for (loops.j = 0; loops.j < count; loops.j++) {
            read_bits = AhxBitsRead(loops.src, (*loops.ent)[0].bits);
            loops.row->subband_tables[0][0] = read_bits;
            loops.row = COL_STEP(loops.row, 0x80);
        }
        loops.col = COL_STEP(loops.col, 4);
        loops.ent++;
    }
    ent2 = loops.entries + loops.n;
    col2 = COL_STEP(obj, loops.n * 4);
    while (loops.n < total) {
        read_bits = AhxBitsRead(loops.src, (*ent2)[0].bits);
        v = read_bits;
        col2->subband_tables[1][0] = v;
        col2->subband_tables[0][0] = v;
        col2 = COL_STEP(col2, 4);
        ent2++;
        loops.n++;
    }
    col3 = COL_STEP(obj, total * 4);
    while (total < 32) {
        for (loops.n = 0; loops.n < count; loops.n++) {
            col3->subband_tables[loops.n][0] = 0;
        }
        col3 = COL_STEP(col3, 4);
        total++;
    }
    AhxDecoderReadScaleFactors(obj->bits, &obj->info, (u32 (*)[32])obj->subband_tables[0], (s32 (*)[32])obj->subband_tables[2], (s32 (*)[3][32])obj->subband_tables[4]);
    obj->frame_ready = 1;
    obj->granule = 0;
    return 0;
}

void AhxDecoderReadStreamHeader(AhxDecoder *dec) {
    u8 *p;
    u8 *end;
    AhxBits *bits;
    u32 size;
    AhxHeader hdr;

    bits = dec->bits;
    if (dec->bits != 0) {
        memset(&hdr, 0, sizeof(AhxHeader));
        size = 0;
        p = ahxStreamHeader;
        end = p + 4;
        while (p != end) {
            *p = AhxBitsRead(bits, 8);
            p++;
        }
        AhxDecoderParseStreamHeader(ahxStreamHeader, 4, &size, 0);
        end += size;
        while (p != end) {
            *p = AhxBitsRead(bits, 8);
            p++;
        }
        if (AhxDecoderParseStreamHeader(ahxStreamHeader, 0x200, &size, &hdr) >= 0) {
            dec->info.channels = hdr.channel_count;
            dec->info.sample_rate = hdr.sample_rate;
            dec->info.total_samples = hdr.total_samples;
            dec->info.channel0_info_head = hdr.channel0_info_head;
            dec->info.channel0_info_tail = hdr.channel0_info_tail;
            dec->info.channel1_info_head = hdr.channel1_info_head;
            dec->info.channel1_info_tail = hdr.channel1_info_tail;
            dec->info.header_read = 1;
        }
    }
}

void AhxDecoderStart(AhxDecoder *decoder, AhxBits *bits) {
    AhxSynth *synth = decoder->synth;
    AhxSynth *v;

    memset(&decoder->mpeg_id, 0, 48);
    memset(&decoder->info, 0, sizeof(decoder->info));
    memset(decoder->subband_tables[0], 0, 256);
    memset(decoder->subband_tables[2], 0, 256);
    memset(decoder->subband_tables[4], 0, 768);
    memset(decoder->samples, 0, 768);
    memset(decoder->subband_tables[10], 0, 768);
    decoder->frame_ready = 0;
    decoder->granule = 0;
    v = decoder->synth;
    if (v != 0) {
        decoder->synth = 0;
        AhxSynthDestroy(v);
        decoder->synth = AhxSynthCreate(synth, sizeof(AhxSynth));
    }
    decoder->bits = bits;
}

void AhxDecoderStop(AhxDecoder *decoder) {
    AhxSynth *synth = decoder->synth;
    AhxSynth *v;

    memset(&decoder->mpeg_id, 0, 48);
    memset(&decoder->info, 0, sizeof(decoder->info));
    memset(decoder->subband_tables[0], 0, 256);
    memset(decoder->subband_tables[2], 0, 256);
    memset(decoder->subband_tables[4], 0, 768);
    memset(decoder->samples, 0, 768);
    memset(decoder->subband_tables[10], 0, 768);
    decoder->frame_ready = 0;
    decoder->granule = 0;
    v = decoder->synth;
    if (v != 0) {
        decoder->synth = 0;
        AhxSynthDestroy(v);
        decoder->synth = AhxSynthCreate(synth, sizeof(AhxSynth));
    }
}

void AhxDecoderDestroy(AhxDecoder *decoder) {
    AhxDecoder *obj;
    s32 index;
    AhxSynth *synth;

    obj = decoder;
    synth = obj->synth;
    index = obj->index;
    if (synth != 0) {
        obj->synth = 0;
        AhxSynthDestroy(synth);
    }
    memset(obj, 0, sizeof(AhxDecoder));
    ahxDecoderSlots[index] = 0;
}

AhxDecoder *AhxDecoderCreate(AhxDecoder *obj, u32 size) {
    AhxDecoder *entry;
    int i;
    AhxSynth *resource;

    for (i = 0; i < 16; i++) {
        if (ahxDecoderSlots[i] == 0) {
            break;
        }
    }
    if (i == 16) {
        return 0;
    }

    memset(obj, 0, size);
    ahxDecoderSlots[i] = obj;
    entry = ahxDecoderSlots[i];
    entry->index = i;
    resource = AhxSynthCreate((AhxSynth *)(entry + 1), sizeof(AhxSynth));
    entry->synth = resource;
    if (resource == 0) {
        return 0;
    }

    entry->samples = (f32 *)(((uintptr_t)entry->sample_buffer + 0x1F) & ~31);
    if ((uintptr_t)entry->samples & 0x1f) {
        for (;;) {
        }
    }
    entry->used = 1;
    return entry;
}

void AhxDecoderFinish(void) {
    s32 *counter;
    u32 count;

    counter = &ahxDecoderRefs;
    count = *counter - 1;
    *counter = count;
    if (count == 0) {
        memset(ahxDecoderSlots, 0, sizeof(ahxDecoderSlots));
        AhxSynthFinish();
    }
}

u32 AhxDecoderInit(const char *version) {
    u32 count;

    if (ahxDecoderRefs == 0) {
        AhxSynthInit();
        memset(ahxDecoderSlots, 0, sizeof(ahxDecoderSlots));
    }
    count = ahxDecoderRefs;
    ahxDecoderRefs = count + 1;
    return count;
}

#define RD_U16(p) ((u16)(((u32)(p)[0] << 8) | (p)[1]))
#define RD_U32(p) (((u32)(p)[0] << 24) | ((u32)(p)[1] << 16) | ((u32)(p)[2] << 8) | (u32)(p)[3])

s32 AhxDecoderParseStreamHeader(u8 *data, u32 length, u32 *header_size, AhxHeader *header) {
    u32 value;
    s32 size;
    u8 *src;
    u8 *dst;
    s32 i;

    if (header_size != 0) {
        *header_size = 0;
    }
    if ((s32)length < 4) {
        return -1;
    }
    value = RD_U16(data);
    if (value != 0x8000) {
        return -4;
    }
    size = (data[2] << 8) | data[3];
    if (header_size != 0) {
        *header_size = size;
    }
    if (header == 0) {
        return 0;
    }
    if ((s32)length < size + 4) {
        return -2;
    }
    size -= 6;
    if (size < 16) {
        return -2;
    }
    header->encoding = data[4];
    size -= 16;
    header->block_size = data[5];
    header->bits_per_sample = data[6];
    header->channel_count = data[7];
    header->sample_rate = RD_U32(data + 8);
    header->total_samples = RD_U32(data + 12);
    header->cutoff_frequency = RD_U16(data + 16);
    header->version = data[18];
    header->revision = data[19];
    if (size < 4) {
        return -2;
    }
    header->loop_count = RD_U16(data + 22);
    src = data + 0x18;
    if (size < header->loop_count * 20) {
        return -3;
    }
    dst = (u8 *)header;
    for (i = 0; i < header->loop_count; i++) {
        *(u16 *)(dst + 0x10) = RD_U16(src + 0);
        *(u16 *)(dst + 0x12) = RD_U16(src + 2);
        *(u32 *)(dst + 0x14) = RD_U32(src + 4);
        *(u32 *)(dst + 0x18) = RD_U32(src + 8);
        *(u32 *)(dst + 0x1C) = RD_U32(src + 12);
        *(u32 *)(dst + 0x20) = RD_U32(src + 16);
        dst += 0x14;
    }
    size -= header->loop_count * 20;
    i = 0;
    dst = (u8 *)header;
    while (i < (s8)header->channel_count) {
        if (size < 12) {
            return 0;
        }
        *(u16 *)(dst + 0x24) = RD_U16(src);
        if (*(s16 *)(dst + 0x24) > 0) {
            *(u16 *)(dst + 0x26) = RD_U16(src + 2);
        }
        dst[0x28] = src[4];
        if ((s8)dst[0x28] > 0) {
            dst[0x29] = src[5];
        }
        dst[0x2A] = src[6];
        if ((s8)dst[0x2A] > 0) {
            dst[0x2B] = src[7];
        }
        dst[0x2C] = src[8];
        if ((s8)dst[0x2C] > 0) {
            dst[0x2D] = src[9];
        }
        dst[0x2E] = src[10];
        if ((s8)dst[0x2E] > 0) {
            dst[0x2F] = src[11];
        }
        src += 12;
        size -= 12;
        dst += 12;
        i++;
    }
    return 0;
}

AhxDecoder *ahxDecoderSlots[16];
u8 ahxStreamHeader[512];
u32 ahxDecoderTimes[6];
u32 ahx_decode_cleared_u32;
s32 ahxDecoderRefs;
