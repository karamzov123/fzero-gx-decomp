#include "types.h"
#include "byte_order.h"
#include "sofdec/sfh.h"

typedef struct SFHObjectInfo {
    s32 capacity;
    s32 active_count;
    SFHHandle *objects;
} SFHObjectInfo;

#ifdef __MWERKS__
void *memset(void *destination, s32 value, u32 size);
#else
void *memset(void *destination, s32 value, unsigned long size);
#endif
void *memcpy(void *destination, const void *source, u32 size);
#ifdef __MWERKS__
s32 memcmp(const void *a, const void *b, u32 size);
#else
s32 memcmp(const void *a, const void *b, unsigned long size);
#endif
const char *strstr(const char *text, const char *pattern);

const char lbl_12_rodata_10A8[] = "\nCRI SFH/GC Ver.1.14 Build:May  9 2003 15:19:31\n";

s32 lbl_12_bss_1B758 = 0;
SFHObjectInfo lbl_12_bss_1B75C;
const char *lbl_12_bss_1B768;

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

/* fzgx:begin fn_12_30BF8 */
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

s32 fn_12_30BF8(SFHHandle *handle, u8 stream_id, s32 *result) {
    const SFHStreamRecord *stream;
    stream = sfh_find_handle_stream(handle, stream_id);
    if (stream == 0) return 0;
    if (!sfh_is_effective_video(stream, stream_id)) return 0;
    *result = stream->gop_m;
    if (*result > 0x3F) *result = -1;
    return 1;
}
/* fzgx:end fn_12_30BF8 */

/* fzgx:begin fn_12_30D8C */
s32 fn_12_30D8C(SFHHandle *handle, u8 stream_id, s32 *result) {
    const SFHStreamRecord *stream;
    stream = sfh_find_handle_stream(handle, stream_id);
    if (stream == 0) return 0;
    if (!sfh_is_effective_video(stream, stream_id)) return 0;
    *result = stream->gop_n;
    if (*result > 0x3F) *result = -1;
    return 1;
}
/* fzgx:end fn_12_30D8C */

/* fzgx:begin fn_12_30F20 */
s32 fn_12_30F20(SFHHandle *handle, u8 stream_id, s32 *result) {
    const SFHStreamRecord *stream;
    stream = sfh_find_handle_stream(handle, stream_id);
    if (stream == 0) return 0;
    if (!sfh_is_effective_video(stream, stream_id)) return 0;
    *result = stream->expand;
    return 1;
}
/* fzgx:end fn_12_30F20 */

/* fzgx:begin fn_12_310A0 */
s32 fn_12_310A0(SFHHandle *handle, u8 stream_id, s32 *result) {
    const SFHStreamRecord *stream;
    stream = sfh_find_handle_stream(handle, stream_id);
    if (stream == 0)
        return 0;
    if (!sfh_is_effective_video(stream, stream_id))
        return 0;
    *result = (stream->flags >> 4) & 1;
    return 1;
}
/* fzgx:end fn_12_310A0 */

/* fzgx:begin fn_12_31224 */
s32 fn_12_31224(SFHHandle *handle, u8 stream_id, s32 *result) {
    const SFHStreamRecord *stream;
    stream = sfh_find_handle_stream(handle, stream_id);
    if (stream == 0) return 0;
    if (!sfh_is_effective_video(stream, stream_id)) return 0;
    *result = stream->flags & 1;
    return 1;
}
/* fzgx:end fn_12_31224 */

/* fzgx:begin fn_12_313A8 */
s32 fn_12_313A8(SFHHandle *handle, u8 stream_id, s32 *result) {
    const SFHStreamRecord *stream;
    stream = sfh_find_handle_stream(handle, stream_id);
    if (stream == 0) return 0;
    if (!sfh_is_effective_video(stream, stream_id)) return 0;
    *result = stream->picture_type;
    return 1;
}
/* fzgx:end fn_12_313A8 */

/* fzgx:begin fn_12_31528 */
s32 fn_12_31528(SFHHandle *handle, u8 stream_id, s32 *result) {
    const SFHStreamRecord *stream;
    stream = sfh_find_handle_stream(handle, stream_id);
    if (stream == 0) return 0;
    if (!sfh_is_effective_video(stream, stream_id)) return 0;
    *result = stream->color_type;
    return 1;
}
/* fzgx:end fn_12_31528 */

/* fzgx:begin fn_12_316A8 */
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
s32 fn_12_316A8(SFHHandle *handle, u8 stream_id, s32 *result) {
    const SFHStreamRecord *stream;
    stream = sfh_find_handle_stream(handle, stream_id);
    if (stream == 0) return 0;
    if (sfh_stream_class(stream_id) != 0xE0) return 0;
    *result = sfh_picture_rate(stream->media_bytes[3]);
    return 1;
}
/* fzgx:end fn_12_316A8 */

/* fzgx:begin fn_12_31860 */
s32 fn_12_31860(SFHHandle *handle, u8 stream_id, s32 *width, s32 *height) {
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
/* fzgx:end fn_12_31860 */

/* fzgx:begin fn_12_319EC */
s32 fn_12_319EC(SFHHandle *handle, u8 stream_id, s32 *result) {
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
/* fzgx:end fn_12_319EC */

/* fzgx:begin fn_12_31B5C */
s32 fn_12_31B5C(SFHHandle *handle, u8 stream_id, s32 *result) {
    const SFHStreamRecord *stream;
    stream = sfh_find_handle_stream(handle, stream_id);
    if (stream == 0) return 0;
    if (sfh_stream_class(stream_id) != 0xE0) return 0;
    *result = stream->codec;
    return 1;
}
/* fzgx:end fn_12_31B5C */

/* fzgx:begin fn_12_31CA4 */
/* The .sfd header is little-endian. */
static inline u32 sfh_swap_word(u32 value) {
    u32 low = (u16)value;

    return LE_SWAPPED(value, (low << 24) | ((low << 8) & 0xFF0000) | ((value >> 8) & 0xFF00) | (value >> 24));
}

s32 fn_12_31CA4(SFHHandle *handle, u8 stream_id, s32 *result) {
    const SFHStreamRecord *stream;
    stream = sfh_find_handle_stream(handle, stream_id);
    if (stream == 0) return 0;
    if (sfh_stream_class(stream_id) != 0xC0) return 0;
    *result = sfh_swap_word(stream->media_word);
    return 1;
}
/* fzgx:end fn_12_31CA4 */

/* fzgx:begin fn_12_31DFC */
s32 fn_12_31DFC(SFHHandle *handle, u8 stream_id, s32 *result) {
    const SFHStreamRecord *stream;
    stream = sfh_find_handle_stream(handle, stream_id);
    if (stream == 0) return 0;
    if (sfh_stream_class(stream_id) != 0xC0) return 0;
    *result = stream->codec_bytes[1];
    return 1;
}
/* fzgx:end fn_12_31DFC */

/* fzgx:begin fn_12_31F44 */
s32 fn_12_31F44(SFHHandle *handle, u8 stream_id, s32 *result) {
    const SFHStreamRecord *stream;
    stream = sfh_find_handle_stream(handle, stream_id);
    if (stream == 0) return 0;
    if (sfh_stream_class(stream_id) != 0xC0) return 0;
    if (stream->codec != 1) return 0;
    *result = stream->codec_bytes[0];
    return 1;
}
/* fzgx:end fn_12_31F44 */

/* fzgx:begin fn_12_320A0 */
s32 fn_12_320A0(SFHHandle *handle, u8 stream_id, s32 *result) {
    const SFHStreamRecord *stream;
    stream = sfh_find_handle_stream(handle, stream_id);
    if (stream == 0) return 0;
    if (sfh_stream_class(stream_id) != 0xC0) return 0;
    *result = stream->codec;
    return 1;
}
/* fzgx:end fn_12_320A0 */

/* fzgx:begin fn_12_321E8 */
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

s32 fn_12_321E8(SFHHandle *handle, s32 *result) {
    return sfh_read_header_u32(handle, 0xc0, result);
}
/* fzgx:end fn_12_321E8 */

/* fzgx:begin fn_12_32280 */
s32 fn_12_32280(SFHHandle *handle, s32 *result) {
    return sfh_read_header_u32(handle, 0xbc, result);
}
/* fzgx:end fn_12_32280 */

/* fzgx:begin fn_12_32318 */
s32 fn_12_32318(SFHHandle *handle, s32 *result) {
    return sfh_read_header_u32(handle, 0xb8, result);
}
/* fzgx:end fn_12_32318 */

/* fzgx:begin fn_12_323B0 */
static inline s32 sfh_read_header_u32_version(SFHHandle *handle, s32 offset, s32 minimum_version, s32 *result) {
    const u8 *header = handle->header;

    if (!sfh_is_analyzable(handle)) return 0;
    if (handle->version < minimum_version) return 0;
    *result = sfh_swap_word(*(const u32 *)(header + offset));
    return 1;
}

s32 fn_12_323B0(SFHHandle *handle, s32 *result) {
    return sfh_read_header_u32_version(handle, 0xB4, 0x6E, result);
}
/* fzgx:end fn_12_323B0 */

/* fzgx:begin fn_12_3245C */
s32 fn_12_3245C(SFHHandle *handle, s32 *result) {
    return sfh_read_header_u8(handle, 0xb3, result);
}
/* fzgx:end fn_12_3245C */

/* fzgx:begin fn_12_324E4 */
s32 fn_12_324E4(SFHHandle *handle, s32 *result) {
    return sfh_read_header_u8(handle, 0xb2, result);
}
/* fzgx:end fn_12_324E4 */

/* fzgx:begin fn_12_3256C */
s32 fn_12_3256C(SFHHandle *handle, s32 *result) {
    return sfh_read_header_u8(handle, 0xb1, result);
}
/* fzgx:end fn_12_3256C */

/* fzgx:begin fn_12_325F4 */
s32 fn_12_325F4(SFHHandle *handle, s32 *result) {
    return sfh_read_header_u8(handle, 0xb0, result);
}
/* fzgx:end fn_12_325F4 */

/* fzgx:begin fn_12_3267C */
s32 fn_12_3267C(SFHHandle *handle, s32 *result) {
    return sfh_read_header_u32(handle, 0x8c, result);
}
/* fzgx:end fn_12_3267C */

/* fzgx:begin fn_12_32714 */
s32 fn_12_32714(SFHHandle *handle, s32 *result) {
    typedef struct {
        u8 pad_0[0x88];
        s16 unk_88;
    } SFHHeader_88;
    const SFHHeader_88 *header = (const SFHHeader_88 *)handle->header;

    if (!sfh_is_analyzable(handle)) return 0;
    *result = sfh_swap_half(header->unk_88);
    return 1;
}
/* fzgx:end fn_12_32714 */

/* fzgx:begin fn_12_327AC */
s32 fn_12_327AC(SFHHandle *handle, s32 *result) {
    return sfh_read_header_u8(handle, 0x84, result);
}
/* fzgx:end fn_12_327AC */

/* fzgx:begin fn_12_32834 */
s32 fn_12_32834(SFHHandle *handle, s32 *result) {
    return sfh_read_header_u32(handle, 0x80, result);
}
/* fzgx:end fn_12_32834 */

/* fzgx:begin fn_12_328CC */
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

s32 fn_12_328CC(SFHHandle *handle, s32 *major, s32 *minor) {
    const u8 *header;
    const u8 *tool_string;
    char tool_version[33];

    header = handle->header;
    tool_string = header + 0x60;
    if (!sfh_get_tool_str(handle, tool_string, tool_version)) return 0;
    if (!sfh_get_str_ver(tool_version, major, minor)) return 0;
    return 1;
}
/* fzgx:end fn_12_328CC */

/* fzgx:begin fn_12_32A70 */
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

s32 fn_12_32A70(SFHHandle *handle, u8 stream_id, s32 *result) {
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
/* fzgx:end fn_12_32A70 */

/* fzgx:begin fn_12_32DBC */
s32 fn_12_32DBC(SFHHandle *handle, u8 stream_id, s32 *result) {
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
/* fzgx:end fn_12_32DBC */

/* fzgx:begin fn_12_32EAC */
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

s32 fn_12_32EAC(SFHHandle *handle, s32 *result) {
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
/* fzgx:end fn_12_32EAC */

/* fzgx:begin fn_12_330E0 */
void fn_12_330E0(SFHHandle *handle) {
    handle->state = 0;
    handle->header = 0;
    handle->header_size = 0;
    handle->version = 0;
    lbl_12_bss_1B75C.active_count--;
}
/* fzgx:end fn_12_330E0 */

/* fzgx:begin fn_12_3310C */
SFHHandle *fn_12_3310C(const void *header, s32 header_size) {
    s32 capacity = lbl_12_bss_1B75C.capacity;
    SFHHandle *objects = lbl_12_bss_1B75C.objects;
    SFHHandle *handle = 0;
    s32 i;

    if (lbl_12_bss_1B75C.active_count >= capacity) {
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
    lbl_12_bss_1B75C.active_count++;
    return handle;
}
/* fzgx:end fn_12_3310C */

/* fzgx:begin fn_12_33178 */
void fn_12_33178(void) {
    lbl_12_bss_1B758--;
    if (lbl_12_bss_1B758 <= 0) {
        lbl_12_bss_1B75C.capacity = 0;
        lbl_12_bss_1B75C.active_count = 0;
        lbl_12_bss_1B75C.objects = 0;
    }
}
/* fzgx:end fn_12_33178 */

/* fzgx:begin fn_12_331A8 */
static inline void sfh_ClearHn(SFHHandle *objects, s32 capacity) {
    s32 i;

    for (i = 0; i < capacity; i++) {
        objects[i].state = 0;
        objects[i].header = 0;
        objects[i].header_size = 0;
        objects[i].version = 0;
    }
}

void fn_12_331A8(s32 capacity, SFHHandle *objects) {
    if (lbl_12_bss_1B758 > 0) {
        return;
    }
    lbl_12_bss_1B758++;
    lbl_12_bss_1B768 = lbl_12_rodata_10A8;
    sfh_ClearHn(objects, capacity);
    lbl_12_bss_1B75C.capacity = capacity;
    lbl_12_bss_1B75C.active_count = 0;
    lbl_12_bss_1B75C.objects = objects;
}
/* fzgx:end fn_12_331A8 */
