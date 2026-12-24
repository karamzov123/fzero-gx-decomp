#include "types.h"
#include "byte_order.h"
#include "sofdec/sfh.h"

typedef struct SFHObjectInfo {
    s32 capacity;
    s32 active_count;
    SFHHandle *objects;
} SFHObjectInfo;

#include "msl/string.h"

const char sfh_build_str[] = "\nCRI SFH/GC Ver.1.14 Build:May  9 2003 15:19:31\n";

s32 sfh_init_cnt = 0;
SFHObjectInfo sfh_libwork;
const char *sfh_version_str;

typedef struct SFHStreamRecord {
    u8 reserved[0x18];
    u8 id;
    u8 codec;
    union {
        u8 codec_bytes[2];
        u16 codec_word;
    };
    union {
        u8 media_bytes[4];
        u32 media_word;
    };
    u8 effective_features;
    u8 color_type;
    u8 picture_type;
    u8 flags;
    u8 expand;
    u8 gop_n;
    u8 gop_m;
    u8 fx_type;
    u8 trailing[0x18];
} SFHStreamRecord;

/* fzgx:begin SFH_AnlyFtrGopM */
static inline s32 sfh_is_valid(const SFHHandle *handle) {
    s32 valid;
    switch (handle->state) {
    case -1:
    case 0:
    case 1:
        valid = 0;
        break;
    default:
        valid = 1;
        break;
    }
    return valid;
}

static inline s32 sfh_is_version_ok(const SFHHandle *handle) {
    return handle->version == 0x6B || handle->version >= 0x6E;
}

static inline s32 sfh_is_analyzable(const SFHHandle *handle) {
    if (!sfh_is_valid(handle))
        return 0;
    if (!sfh_is_version_ok(handle))
        return 0;
    return 1;
}

static inline u32 sfh_stream_class(u8 stream_id) {
    u32 type = stream_id;
    if (type >= 0xC0 && type <= 0xDF) {
        type = 0xC0;
    } else if (type >= 0xE0 && type <= 0xEF) {
        type = 0xE0;
    } else if (type == 0xBD || type == 0xBF) {
        type = 0xBD;
    } else {
        type = 0;
    }
    return type;
}

static inline s32 sfh_is_effective_video(const SFHStreamRecord *stream, u8 stream_id) {
    s32 valid;
    if (sfh_stream_class(stream_id) != 0xE0) {
        valid = 0;
    } else if (stream->effective_features > 1) {
        valid = 0;
    } else if (stream->effective_features == 0) {
        valid = 0;
    } else {
        valid = 1;
    }
    return valid;
}

static inline const SFHStreamRecord *sfh_find_handle_stream(const SFHHandle *handle,
                                                            u32 stream_id) {
    const u8 *header = handle->header;
    s32 i;
    const SFHStreamRecord *candidate;
    const SFHStreamRecord *stream;
    if (!sfh_is_analyzable(handle))
        return 0;
    stream = 0;
    i = 0;
    for (; i < 26; i++) {
        candidate = (const SFHStreamRecord *)(header + 0x180);
        if (candidate->id == stream_id) {
            stream = candidate;
            break;
        }
        header += sizeof(SFHStreamRecord);
    }
    return stream;
}

s32 SFH_AnlyFtrGopM(SFHHandle *handle, u8 stream_id, s32 *result) {
    const SFHStreamRecord *stream;
    stream = sfh_find_handle_stream(handle, stream_id);
    if (stream == 0) return 0;
    if (!sfh_is_effective_video(stream, stream_id)) return 0;
    *result = stream->gop_m;
    if (*result > 0x3F) *result = -1;
    return 1;
}
/* fzgx:end SFH_AnlyFtrGopM */

/* fzgx:begin SFH_AnlyFtrGopN */
s32 SFH_AnlyFtrGopN(SFHHandle *handle, u8 stream_id, s32 *result) {
    const SFHStreamRecord *stream;
    stream = sfh_find_handle_stream(handle, stream_id);
    if (stream == 0) return 0;
    if (!sfh_is_effective_video(stream, stream_id)) return 0;
    *result = stream->gop_n;
    if (*result > 0x3F) *result = -1;
    return 1;
}
/* fzgx:end SFH_AnlyFtrGopN */

/* fzgx:begin SFH_AnlyFtrExpand */
s32 SFH_AnlyFtrExpand(SFHHandle *handle, u8 stream_id, s32 *result) {
    const SFHStreamRecord *stream;
    stream = sfh_find_handle_stream(handle, stream_id);
    if (stream == 0) return 0;
    if (!sfh_is_effective_video(stream, stream_id)) return 0;
    *result = stream->expand;
    return 1;
}
/* fzgx:end SFH_AnlyFtrExpand */

/* fzgx:begin SFH_AnlyFtrSeqHdrFix */
s32 SFH_AnlyFtrSeqHdrFix(SFHHandle *handle, u8 stream_id, s32 *result) {
    const SFHStreamRecord *stream;
    stream = sfh_find_handle_stream(handle, stream_id);
    if (stream == 0)
        return 0;
    if (!sfh_is_effective_video(stream, stream_id))
        return 0;
    *result = (stream->flags >> 4) & 1;
    return 1;
}
/* fzgx:end SFH_AnlyFtrSeqHdrFix */

/* fzgx:begin SFH_AnlyFtrFixFlag */
s32 SFH_AnlyFtrFixFlag(SFHHandle *handle, u8 stream_id, s32 *result) {
    const SFHStreamRecord *stream;
    stream = sfh_find_handle_stream(handle, stream_id);
    if (stream == 0) return 0;
    if (!sfh_is_effective_video(stream, stream_id)) return 0;
    *result = stream->flags & 1;
    return 1;
}
/* fzgx:end SFH_AnlyFtrFixFlag */

/* fzgx:begin SFH_AnlyFtrPicType */
s32 SFH_AnlyFtrPicType(SFHHandle *handle, u8 stream_id, s32 *result) {
    const SFHStreamRecord *stream;
    stream = sfh_find_handle_stream(handle, stream_id);
    if (stream == 0) return 0;
    if (!sfh_is_effective_video(stream, stream_id)) return 0;
    *result = stream->picture_type;
    return 1;
}
/* fzgx:end SFH_AnlyFtrPicType */

/* fzgx:begin SFH_AnlyFtrColType */
s32 SFH_AnlyFtrColType(SFHHandle *handle, u8 stream_id, s32 *result) {
    const SFHStreamRecord *stream;
    stream = sfh_find_handle_stream(handle, stream_id);
    if (stream == 0) return 0;
    if (!sfh_is_effective_video(stream, stream_id)) return 0;
    *result = stream->color_type;
    return 1;
}
/* fzgx:end SFH_AnlyFtrColType */

/* fzgx:begin SFH_AnlyVideoPicRate */
static inline s32 sfh_picture_rate(u32 code) {
    switch (code) {
    case 1: return 23976;
    case 2: return 24000;
    case 3: return 25000;
    case 4: return 29970;
    case 5: return 30000;
    case 6: return 50000;
    case 7: return 59940;
    case 8: return 60000;
    default: return 0;
    }
}
s32 SFH_AnlyVideoPicRate(SFHHandle *handle, u8 stream_id, s32 *result) {
    const SFHStreamRecord *stream;
    stream = sfh_find_handle_stream(handle, stream_id);
    if (stream == 0) return 0;
    if (sfh_stream_class(stream_id) != 0xE0) return 0;
    *result = sfh_picture_rate(stream->media_bytes[3]);
    return 1;
}
/* fzgx:end SFH_AnlyVideoPicRate */

/* fzgx:begin SFH_AnlyVideoSize */
s32 SFH_AnlyVideoSize(SFHHandle *handle, u8 stream_id, s32 *width, s32 *height) {
    const SFHStreamRecord *stream;
    const u8 *dimensions;
    stream = sfh_find_handle_stream(handle, stream_id);
    if (stream == 0) return 0;
    if (sfh_stream_class(stream_id) != 0xE0) return 0;
    dimensions = stream->media_bytes;
    *width = dimensions[0];
    *width = (*width << 4) | ((dimensions[1] >> 4) & 0xF);
    *width &= 0xFFF;
    *height = dimensions[1];
    *height = (*height << 8) | dimensions[2];
    *height &= 0xFFF;
    return 1;
}
/* fzgx:end SFH_AnlyVideoSize */

/* fzgx:begin SFH_AnlyVideoBitRate */
s32 SFH_AnlyVideoBitRate(SFHHandle *handle, u8 stream_id, s32 *result) {
    const SFHStreamRecord *stream;
    s32 encoded_rate;
    s32 bit_rate;
    s32 value;
    stream = sfh_find_handle_stream(handle, stream_id);
    if (stream == 0) return 0;
    if (sfh_stream_class(stream_id) != 0xE0) return 0;
    encoded_rate = stream->codec_word;
    bit_rate = (s16)(u16)(
        ((encoded_rate << 8) & 0xFF00) |
        (u8)(encoded_rate >> 8));
    value = bit_rate;
    if (bit_rate == 0xFFFF) value = 0;
    *result = value;
    return 1;
}
/* fzgx:end SFH_AnlyVideoBitRate */

/* fzgx:begin SFH_AnlyVideoCodec */
s32 SFH_AnlyVideoCodec(SFHHandle *handle, u8 stream_id, s32 *result) {
    const SFHStreamRecord *stream;
    stream = sfh_find_handle_stream(handle, stream_id);
    if (stream == 0) return 0;
    if (sfh_stream_class(stream_id) != 0xE0) return 0;
    *result = stream->codec;
    return 1;
}
/* fzgx:end SFH_AnlyVideoCodec */

/* fzgx:begin SFH_AnlyAudioSmplRate */
/* The .sfd header is little-endian. */
static inline u32 sfh_swap_word(u32 value) {
    u32 low = (u16)value;

    return LE_SWAPPED(value, (low << 24) | ((low << 8) & 0xFF0000) | ((value >> 8) & 0xFF00) | (value >> 24));
}

s32 SFH_AnlyAudioSmplRate(SFHHandle *handle, u8 stream_id, s32 *result) {
    const SFHStreamRecord *stream;
    stream = sfh_find_handle_stream(handle, stream_id);
    if (stream == 0) return 0;
    if (sfh_stream_class(stream_id) != 0xC0) return 0;
    *result = sfh_swap_word(stream->media_word);
    return 1;
}
/* fzgx:end SFH_AnlyAudioSmplRate */

/* fzgx:begin SFH_AnlyAudioChNum */
s32 SFH_AnlyAudioChNum(SFHHandle *handle, u8 stream_id, s32 *result) {
    const SFHStreamRecord *stream;
    stream = sfh_find_handle_stream(handle, stream_id);
    if (stream == 0) return 0;
    if (sfh_stream_class(stream_id) != 0xC0) return 0;
    *result = stream->codec_bytes[1];
    return 1;
}
/* fzgx:end SFH_AnlyAudioChNum */

/* fzgx:begin SFH_AnlyAudioLayer */
s32 SFH_AnlyAudioLayer(SFHHandle *handle, u8 stream_id, s32 *result) {
    const SFHStreamRecord *stream;
    stream = sfh_find_handle_stream(handle, stream_id);
    if (stream == 0) return 0;
    if (sfh_stream_class(stream_id) != 0xC0) return 0;
    if (stream->codec != 1) return 0;
    *result = stream->codec_bytes[0];
    return 1;
}
/* fzgx:end SFH_AnlyAudioLayer */

/* fzgx:begin SFH_AnlyAudioCodec */
s32 SFH_AnlyAudioCodec(SFHHandle *handle, u8 stream_id, s32 *result) {
    const SFHStreamRecord *stream;
    stream = sfh_find_handle_stream(handle, stream_id);
    if (stream == 0) return 0;
    if (sfh_stream_class(stream_id) != 0xC0) return 0;
    *result = stream->codec;
    return 1;
}
/* fzgx:end SFH_AnlyAudioCodec */

/* fzgx:begin SFH_AnlyMaxFrmNum */
static inline s32 sfh_read_header_u32(SFHHandle *handle, s32 offset, s32 *result) {
    const u8 *header = handle->header;

    if (!sfh_is_analyzable(handle)) return 0;
    *result = sfh_swap_word(*(const u32 *)(header + offset));
    return 1;
}

static inline s32 sfh_read_header_u8(SFHHandle *handle, s32 offset, s32 *result) {
    const u8 *header = handle->header;

    if (!sfh_is_analyzable(handle)) return 0;
    *result = header[offset];
    return 1;
}

static inline s32 sfh_swap_half(s16 value) {
    return LE_SWAPPED(value, (s16)(u16)(((value << 8) & 0xFF00) | ((value >> 8) & 0xFF)));
}

s32 SFH_AnlyMaxFrmNum(SFHHandle *handle, s32 *result) {
    return sfh_read_header_u32(handle, 0xc0, result);
}
/* fzgx:end SFH_AnlyMaxFrmNum */

/* fzgx:begin SFH_AnlyMaxVideoLen */
s32 SFH_AnlyMaxVideoLen(SFHHandle *handle, s32 *result) {
    return sfh_read_header_u32(handle, 0xbc, result);
}
/* fzgx:end SFH_AnlyMaxVideoLen */

/* fzgx:begin SFH_AnlyMaxAudioLen */
s32 SFH_AnlyMaxAudioLen(SFHHandle *handle, s32 *result) {
    return sfh_read_header_u32(handle, 0xb8, result);
}
/* fzgx:end SFH_AnlyMaxAudioLen */

/* fzgx:begin SFH_AnlyByteRate */
static inline s32 sfh_read_header_u32_version(SFHHandle *handle, s32 offset, s32 minimum_version, s32 *result) {
    const u8 *header = handle->header;

    if (!sfh_is_analyzable(handle)) return 0;
    if (handle->version < minimum_version) return 0;
    *result = sfh_swap_word(*(const u32 *)(header + offset));
    return 1;
}

s32 SFH_AnlyByteRate(SFHHandle *handle, s32 *result) {
    return sfh_read_header_u32_version(handle, 0xB4, 0x6E, result);
}
/* fzgx:end SFH_AnlyByteRate */

/* fzgx:begin SFH_AnlyPrivateElemNum */
s32 SFH_AnlyPrivateElemNum(SFHHandle *handle, s32 *result) {
    return sfh_read_header_u8(handle, 0xb3, result);
}
/* fzgx:end SFH_AnlyPrivateElemNum */

/* fzgx:begin SFH_AnlyVideoElemNum */
s32 SFH_AnlyVideoElemNum(SFHHandle *handle, s32 *result) {
    return sfh_read_header_u8(handle, 0xb2, result);
}
/* fzgx:end SFH_AnlyVideoElemNum */

/* fzgx:begin SFH_AnlyAudioElemNum */
s32 SFH_AnlyAudioElemNum(SFHHandle *handle, s32 *result) {
    return sfh_read_header_u8(handle, 0xb1, result);
}
/* fzgx:end SFH_AnlyAudioElemNum */

/* fzgx:begin SFH_AnlyElemNum */
s32 SFH_AnlyElemNum(SFHHandle *handle, s32 *result) {
    return sfh_read_header_u8(handle, 0xb0, result);
}
/* fzgx:end SFH_AnlyElemNum */

/* fzgx:begin SFH_AnlyPackSize */
s32 SFH_AnlyPackSize(SFHHandle *handle, s32 *result) {
    return sfh_read_header_u32(handle, 0x8c, result);
}
/* fzgx:end SFH_AnlyPackSize */

/* fzgx:begin SFH_AnlyPketSizeLen */
s32 SFH_AnlyPketSizeLen(SFHHandle *handle, s32 *result) {
    typedef struct {
        u8 pad_0[0x88];
        s16 packet_size_length;
    } SFHHeader_88;
    const SFHHeader_88 *header = (const SFHHeader_88 *)handle->header;

    if (!sfh_is_analyzable(handle)) return 0;
    *result = sfh_swap_half(header->packet_size_length);
    return 1;
}
/* fzgx:end SFH_AnlyPketSizeLen */

/* fzgx:begin SFH_AnlyPackType */
s32 SFH_AnlyPackType(SFHHandle *handle, s32 *result) {
    return sfh_read_header_u8(handle, 0x84, result);
}
/* fzgx:end SFH_AnlyPackType */

/* fzgx:begin SFH_AnlyHdrSize */
s32 SFH_AnlyHdrSize(SFHHandle *handle, s32 *result) {
    return sfh_read_header_u32(handle, 0x80, result);
}
/* fzgx:end SFH_AnlyHdrSize */

/* fzgx:begin SFH_AnlyMuxVerNum */
static inline s32 sfh_get_tool_str(SFHHandle *handle, const u8 *source, char *output) {
    if (!sfh_is_valid(handle)) return 0;
    memset(output, 0, 0x21);
    memcpy(output, source, 0x20);
    return 1;
}

static inline s32 sfh_is_digit(s32 character) {
    s32 valid = 0;
    if (character >= '0' && character <= '9') valid = 1;
    return valid;
}

static inline s32 sfh_atoi(const char **text) {
    const char *digit = *text;
    s32 character;
    s32 value = 0;

    for (;;) {
        character = *digit;
        if (character == '.' || character == ' ' || character == 0) break;
        if (!sfh_is_digit(character)) break;
        value = value * 10 + character;
        value -= '0';
        digit++;
    }
    *text = digit;
    return value;
}

static inline s32 sfh_get_str_ver(const char *text, s32 *major, s32 *minor) {
    const char *digit = strstr(text, "Ver.");

    if (digit == 0) return 0;
    digit += 4;
    *major = sfh_atoi(&digit);
    digit++;
    *minor = sfh_atoi(&digit);
    return 1;
}

s32 SFH_AnlyMuxVerNum(SFHHandle *handle, s32 *major, s32 *minor) {
    const u8 *header;
    const u8 *tool_string;
    char tool_version[33];

    header = handle->header;
    tool_string = header + 0x60;
    if (!sfh_get_tool_str(handle, tool_string, tool_version)) return 0;
    if (!sfh_get_str_ver(tool_version, major, minor)) return 0;
    return 1;
}
/* fzgx:end SFH_AnlyMuxVerNum */

/* fzgx:begin SFH_IsEffFtrInf */
static inline const SFHStreamRecord *sfh_find_stream(const u8 *header,
                                                     u32 stream_id) {
    s32 i;
    const SFHStreamRecord *candidate;
    const SFHStreamRecord *stream;
    stream = 0;
    for (i = 0; i < 26; i++) {
        candidate = (const SFHStreamRecord *)(header + 0x180 + i * 0x40);
        if (candidate->id == stream_id) {
            stream = candidate;
            break;
        }
    }
    return stream;
}

static inline const SFHStreamRecord *sfh_feature_stream(const SFHHandle *handle,
                                                        u32 stream_id) {
    const u8 *header = handle->header;
    const SFHStreamRecord *stream;
    stream = !sfh_is_analyzable(handle) ? 0 : sfh_find_stream(header, stream_id);
    return stream;
}

static inline s32 sfh_effective_features(const SFHStreamRecord *stream, u32 stream_id,
                                         u32 expected_class) {
    s32 valid;
    if (sfh_stream_class(stream_id) != expected_class) {
        valid = 0;
    } else if (stream->effective_features > 1) {
        valid = 0;
    } else if (stream->effective_features == 0) {
        valid = 0;
    } else {
        valid = 1;
    }
    return valid;
}

s32 SFH_IsEffFtrInf(SFHHandle *handle, u8 stream_id, s32 *result) {
    const SFHStreamRecord *stream;
    s32 stream_class;
    u32 stream_id_value;
    if (handle->version < 0x6E)
        return 0;
    stream_id_value = stream_id;
    stream_class = sfh_stream_class(stream_id_value);
    switch (stream_class) {
    case 0xC0:
        stream = sfh_feature_stream(handle, stream_id_value);
        if (stream == 0)
            return 0;
        *result = sfh_effective_features(stream, stream_id_value, 0xC0);
        break;
    case 0xE0:
        stream = sfh_feature_stream(handle, stream_id_value);
        if (stream == 0)
            return 0;
        *result = sfh_effective_features(stream, stream_id_value, 0xE0);
        break;
    default:
        return 0;
    }
    return 1;
}
/* fzgx:end SFH_IsEffFtrInf */

/* fzgx:begin SFH_IsExistStmId */
s32 SFH_IsExistStmId(SFHHandle *handle, u8 stream_id, s32 *result) {
    const u8 *header;
    *result = 0;
    header = handle->header;
    if (!sfh_is_analyzable(handle))
        return 0;
    if (sfh_find_stream(header, stream_id) != 0) {
        *result = 1;
    } else {
        *result = 0;
    }
    return 1;
}
/* fzgx:end SFH_IsExistStmId */

/* fzgx:begin SFH_IsSfdHeader */
static s32 sfh_is_free(SFHHandle *handle) {
    return handle->state == 0 ? 1 : 0;
}

static inline s32 sfh_anly_tool_ver(SFHHandle *handle, s32 *major, s32 *minor) {
    const u8 *header;
    const u8 *tool_string;
    char tool_version[33];

    header = handle->header;
    tool_string = header + 0x60;
    if (!sfh_get_tool_str(handle, tool_string, tool_version)) return 0;
    if (!sfh_get_str_ver(tool_version, major, minor)) return 0;
    return 1;
}

s32 SFH_IsSfdHeader(SFHHandle *handle, s32 *result) {
    const u8 *identifier;
    s32 major;
    s32 minor;

    *result = 0;
    identifier = handle->header + 0x20;
    if (sfh_is_free(handle) == 1) return 0;
    if ((u32)handle->header_size < 0x800) {
        handle->state = -1;
        return 0;
    }
    if (memcmp(identifier, "SofdecStream            ", 0x18) != 0) {
        handle->state = -1;
        return 0;
    }
    handle->state = 2;
    if (!sfh_anly_tool_ver(handle, &major, &minor)) return 0;
    handle->version = major * 100 + minor;
    *result = 1;
    return 1;
}
/* fzgx:end SFH_IsSfdHeader */

/* fzgx:begin SFH_Destroy */
void SFH_Destroy(SFHHandle *handle) {
    handle->state = 0;
    handle->header = 0;
    handle->header_size = 0;
    handle->version = 0;
    sfh_libwork.active_count--;
}
/* fzgx:end SFH_Destroy */

/* fzgx:begin SFH_Create */
SFHHandle *SFH_Create(const void *header, s32 header_size) {
    s32 capacity = sfh_libwork.capacity;
    SFHHandle *objects = sfh_libwork.objects;
    SFHHandle *handle = 0;
    s32 i;

    if (sfh_libwork.active_count >= capacity) {
        return 0;
    }
    for (i = 0; i < capacity; i++) {
        handle = &objects[i];
        if (handle->state == 0) {
            break;
        }
    }
    handle->state = 1;
    handle->header = header;
    handle->header_size = header_size;
    sfh_libwork.active_count++;
    return handle;
}
/* fzgx:end SFH_Create */

/* fzgx:begin SFH_Finish */
void SFH_Finish(void) {
    sfh_init_cnt--;
    if (sfh_init_cnt <= 0) {
        sfh_libwork.capacity = 0;
        sfh_libwork.active_count = 0;
        sfh_libwork.objects = 0;
    }
}
/* fzgx:end SFH_Finish */

/* fzgx:begin SFH_Init */
static inline void sfh_ClearHn(SFHHandle *objects, s32 capacity) {
    s32 i;

    for (i = 0; i < capacity; i++) {
        objects[i].state = 0;
        objects[i].header = 0;
        objects[i].header_size = 0;
        objects[i].version = 0;
    }
}

void SFH_Init(s32 capacity, SFHHandle *objects) {
    if (sfh_init_cnt > 0) {
        return;
    }
    sfh_init_cnt++;
    sfh_version_str = sfh_build_str;
    sfh_ClearHn(objects, capacity);
    sfh_libwork.capacity = capacity;
    sfh_libwork.active_count = 0;
    sfh_libwork.objects = objects;
}
/* fzgx:end SFH_Init */
