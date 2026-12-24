#include "types.h"
#include "byte_order.h"
#include "msl/string.h"
#include "msl/math.h"
#include "sofdec/adx_basic.h"

s32 ADX_CalcHdrInfoLen(s32 flag, s32 subtrahend, s32 value, s32 divisor) {
    if (flag == 0) {
        return (0x1b + subtrahend + strlen("(c)CRI") + value + divisor) / divisor * divisor - value;
    }
    return (0x33 + subtrahend + strlen("(c)CRI") + value + divisor) / divisor * divisor - value;
}

s32 ADX_DecodeFooter(const u8 *buffer, s32 length, s16 *data_length) {
    if (length < 16) {
        return -1;
    }
    if (BE16(*(const u16 *)buffer) != 0x8001) {
        return -2;
    }
    *data_length = BE_S16(*(const s16 *)(buffer + 2)) + 4;
    return 0;
}

typedef union AdxHeaderMagic {
    u16 value;
    struct {
        u8 high;
        u8 low;
    } bytes;
} AdxHeaderMagic;

typedef union AdxHeaderOffset {
    s16 value;
} AdxHeaderOffset;

typedef struct AdxHeader {
    AdxHeaderMagic magic;
    AdxHeaderOffset copyright_offset;
    u8 encoding;
    u8 block_size;
    u8 bits_per_sample;
    u8 channel_count;
    u8 sample_rate_0;
    u8 sample_rate_1;
    u8 sample_rate_2;
    u8 sample_rate_3;
    u8 total_samples_0;
    u8 total_samples_1;
    u8 total_samples_2;
    u8 total_samples_3;
    u16 highpass_frequency;
    u8 version;
    u8 flags;
    u8 reserved[2];
} AdxHeader;

static inline s32 decode_info_header(const AdxHeader *header, s32 length, u32 *version) {
    s32 result = 0;
    if (length < 0x14) {
        result = -1;
    } else if (BE16(header->magic.value) != 0x8000) {
        result = -2;
    } else if (BE_S16(header->copyright_offset.value) < 0x10) {
        result = -1;
    } else {
        *version = header->version;
    }
    return result;
}

s32 ADX_DecodeInfoAinf(const u8 *buffer, s32 length, s32 *ainf_length, u8 *ainf, s16 *default_out_volume,
                       s16 *default_pan) {
    u32 version;
    s32 result;
    s32 required_len;
    s32 ainf_offset;
    u32 tag;
    const u8 *base;

    base = buffer;
    *ainf_length = 0;
    result = decode_info_header((const AdxHeader *)base, length, &version);
    if (result != 0) {
        return result;
    }
    required_len = version == 4 ? 0x48 : 0x3C;
    if (length < required_len) {
        return -1;
    }
    if (BE16(*(u16 *)base) != 0x8000) {
        return -2;
    }
    if (BE_S16(*(s16 *)(base + 2)) < required_len - 4) {
        return -1;
    }
    ainf_offset = version == 4 ? 0x20 : 0x14;
    {
        const u8 *q = (const u8 *)(ainf_offset + (uintptr_t)base);
        tag = (q[4] << 24) | (q[5] << 16) | (q[6] << 8) | q[7];
    }
    if (tag != 0x41494E46) {
        return -2;
    }
    *ainf_length = BE32(*(u32 *)((((8) + (ainf_offset)) + (base))));
    memcpy(ainf, ((base) + ((ainf_offset) + (0xc))), 16);
    *default_out_volume = BE_S16(*(s16 *)(base + (ainf_offset + 0x1c)));
    default_pan[0] = BE_S16(*(s16 *)(base + (ainf_offset + 0x20)));
    default_pan[1] = BE_S16(*(s16 *)(base + (ainf_offset + 0x22)));
    return 0;
}

s32 ADX_DecodeInfoExLoop(const u8 *buffer, s32 length, s32 *insert_samples, s16 *loop_count, s16 *loop_type,
                         s32 *start_sample, s32 *start_offset, s32 *end_sample, s32 *end_offset) {
    u32 version;
    s32 result;
    s32 required_len;
    s32 loop_offset;
    *loop_count = 0;
    result = decode_info_header((const AdxHeader *)buffer, length, &version);
    if (result != 0) {
        return result;
    }
    required_len = version == 4 ? 0x3C : 0x30;
    if (length < required_len) {
        return -1;
    }
    if (BE16(*(const u16 *)buffer) != 0x8000) {
        return -2;
    }
    if (BE_S16(*(const s16 *)(buffer + 2)) < required_len - 4) {
        return -1;
    }
    loop_offset = 0x14;
    if (version == 4) {
        loop_offset = 0x20;
    }
    *insert_samples = BE_S16(*(const s16 *)(buffer + loop_offset));
    loop_offset += 2;
    *loop_count = BE_S16(*(const s16 *)(buffer + loop_offset));
    loop_offset += 2;
    if (*loop_count != 1) {
        return -2;
    }
    loop_offset += 2;
    *loop_type = BE_S16(*(const s16 *)(buffer + loop_offset));
    loop_offset += 2;
    *start_sample = BE_S32(*(const s32 *)(buffer + loop_offset));
    loop_offset += 4;
    *start_offset = BE_S32(*(const s32 *)(buffer + loop_offset));
    loop_offset += 4;
    *end_sample = BE_S32(*(const s32 *)(buffer + loop_offset));
    loop_offset += 4;
    *end_offset = BE_S32(*(const s32 *)(buffer + loop_offset));
    return 0;
}

/* The predictor history of the two channels, stored from version 4 on. */
s32 ADX_DecodeInfoExIdly(const u8 *buffer, s32 length, s16 *delay_left, s16 *delay_right) {
    const AdxHeader *header = (const AdxHeader *)buffer;
    u32 version;
    s32 result;

    if (length < 20) {
        result = -1;
    } else if (BE16(header->magic.value) != 0x8000) {
        result = -2;
    } else if (BE_S16(header->copyright_offset.value) < 16) {
        result = -1;
    } else {
        version = header->version;
        result = 0;
    }
    if (result != 0) {
        return -1;
    }
    if (version >= 4) {
        if (length < 32) {
            return -1;
        }
        if (BE16(*(const u16 *)buffer) != 0x8000) {
            return -2;
        }
        if (BE_S16(*(const s16 *)(buffer + 2)) < 28) {
            return -1;
        }
        delay_left[0] = BE16(*(const u16 *)(buffer + 0x18));
        delay_right[0] = BE16(*(const u16 *)(buffer + 0x1A));
        delay_left[1] = BE16(*(const u16 *)(buffer + 0x1C));
        delay_right[1] = BE16(*(const u16 *)(buffer + 0x1E));
    } else {
        delay_right[1] = 0;
        delay_left[1] = 0;
        delay_right[0] = 0;
        delay_left[0] = 0;
    }
    return 0;
}

s32 ADX_DecodeInfoExVer(const u8 *buffer, s32 length, u8 *version, u8 *revision) {
    const AdxHeader *header = (const AdxHeader *)buffer;

    if (length < 20) {
        return -1;
    }
    if (BE16(header->magic.value) != 0x8000) {
        return -2;
    }
    if (BE_S16(header->copyright_offset.value) < 16) {
        return -1;
    }
    *version = header->version;
    *revision = header->flags;
    return 0;
}

s32 ADX_DecodeInfoExADPCM2(const u8 *buffer, s32 length, s16 *coefficient) {
    const AdxHeader *header = (const AdxHeader *)buffer;

    if (length < 18) {
        return -1;
    }
    if (BE16(header->magic.value) != 0x8000) {
        return -2;
    }
    if (BE_S16(header->copyright_offset.value) < 14) {
        return -1;
    }
    *coefficient = BE16(header->highpass_frequency);
    return 0;
}

s32 ADX_DecodeInfo(const u8 *buffer, s32 length, s16 *data_length, s8 *encoding, s8 *bits_per_sample,
                   s8 *block_length, s8 *channel_count, s32 *sample_rate, s32 *total_samples,
                   s32 *samples_per_block) {
    if (length < 16) {
        return -1;
    }
    if ((u16)((buffer[0] << 8) | buffer[1]) != 0x8000) {
        return -2;
    }
    *data_length = ((buffer[2] << 8) | buffer[3]) + 4;
    *encoding = buffer[4];
    *block_length = buffer[5];
    *bits_per_sample = buffer[6];
    *channel_count = buffer[7];
    *sample_rate = (buffer[8] << 24) | (buffer[9] << 16) | (buffer[10] << 8) | buffer[11];
    *total_samples = (buffer[12] << 24) | (buffer[13] << 16) | (buffer[14] << 8) | buffer[15];
    if (*bits_per_sample == 0) {
        *samples_per_block = 0;
    } else {
        *samples_per_block = ((*block_length - 2) << 3) / *bits_per_sample;
    }
    return 0;
}

s32 ADX_ScanInfoCode(const u8 *buffer, s32 length, s16 *data_length) {
    s16 code;
    s32 offset;
    s32 minimum;

    minimum = 0x7FFFFFFF;
    code = (s16)0x8000;
    for (offset = 0; offset < length - 1; offset += 2) {
        if (BE_S16(*(const s16 *)&buffer[offset]) == code) {
            minimum = offset < minimum ? offset : minimum;
            break;
        }
    }
    if (minimum != 0x7FFFFFFF) {
        *data_length = (s16)minimum;
        return 0;
    } else {
        *data_length = 0;
        return -1;
    }
}

/* ADX_GetCoefficient (adx_dcd.c, CRI ADX): IIR prediction coefficients for a cutoff. */

extern f64 cos_double(f64 value);

void ADX_GetCoefficient(s32 cutoff, s32 sample_rate, s16 *coefficient0, s16 *coefficient1) {
    f32 v;
    f32 ang;
    f32 d;
    f32 e;
    f32 t;
    ang = (f32)cos_double(6.28318548f * (f32)cutoff / (f32)sample_rate);
    d = sqrtf(2.0f) - ang;
    e = sqrtf(2.0f) - 1.0f;
    v = sqrtf((d + e) * (d - e));
    t = (d - v) / e;
    *coefficient0 = 4096.0f * (2.0f * t);
    *coefficient1 = 4096.0f * (-t * t);
}

/* ADX_SetDecodeSteAsMonoSw */
s32 adx_decode_ste_as_mono_sw;

void ADX_SetDecodeSteAsMonoSw(u32 value) {
    adx_decode_ste_as_mono_sw = value;
}
