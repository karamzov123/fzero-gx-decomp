#include "types.h"
#include "byte_order.h"

typedef struct MovieValues {
    s32 header_length;
    s32 rate_bound;
    s32 audio_bound;
    s32 video_bound;
    s32 fixed_flag;
    s32 csps_flag;
    s32 audio_lock_flag;
    s32 video_lock_flag;
} MovieValues;

typedef struct MpsHandleView {
    u8 pad00[0x10];
    int packet_length_bytes;
    u8 pack_header[0x0c];
    MovieValues values;
    MovieValues slots[3];
    u8 packet_header[0x20];
} MpsHandleView;

typedef struct {
    u32 is_mpeg1;
    u32 scr;
    u32 mux_rate;
} MpsPackHeaderView;

struct MpsPacketHeaderView {
    u32 stream_id;
    u32 stream_type;
    u32 stream_index;
    u32 packet_length;
    u32 std_buffer_size;
    u32 pts;
    u32 dts;
    u32 payload_length;
};
extern s32 MPS_ClassifyStartCode(const u8 *data);
extern intptr_t mps_check_handle_invalid(uintptr_t packet_header);
extern s32 mps_set_error(void *movie, s32 value);
extern void mps_parse_pack_header(MpsPackHeaderView *out, const u8 *data, u32 *kind);
extern void mps_parse_system_header(void *, const void *, int *);
extern void mps_parse_packet_header();


/* --- rel/movie_module/mps_parse_packet_header.c --- */

#undef READ_BITS
#define READ_BITS(n, dst) \
    if ((intptr_t)pos >= 32 - (n)) { \
        pos -= 32 - (n); \
        if (pos != 0) { \
            current |= next >> ((n) - pos); \
            (dst) = current >> (32 - (n)); \
            current = next << pos; \
        } else { \
            (dst) = current >> (32 - (n)); \
            current = next; \
        } \
        next = BE32(*(u32 *)words); \
        words += 4; \
    } else { \
        (dst) = current >> (32 - (n)); \
        current <<= (n); \
        pos += (n); \
    }
#undef SKIP_BITS
#define SKIP_BITS(n) \
    pos += (n); \
    if ((intptr_t)pos >= 32) { \
        pos -= 32; \
        current = next << pos; \
        next = BE32(*(u32 *)words); \
        words += 4; \
    } else { \
        current <<= (n); \
    }
#define PEEK_BITS(n, dst) \
    (dst) = current >> (32 - (n)); \
    if ((intptr_t)pos > 32 - (n)) { \
        (dst) |= next >> (64 - (n) - pos); \
    }

void mps_parse_packet_header(packet_header, stream, header_length, length_format)
struct MpsPacketHeaderView *packet_header;
const void *stream;
int *header_length;
int length_format;
{
    void *start;
    u32 *base;
    u32 bit_offset;
    intptr_t pos;
    u32 current;
    u32 next;
    uintptr_t words;
    u32 stream_id;
    u32 type_or_bits;
    u32 index_or_bits;
    u32 ts_low;
    u32 prefix_len;
    start = (u8 *)stream + 3;
    base = (u32 *)((uintptr_t)start & ~3);
    bit_offset = ((u8 *)start - (u8 *)base) << 3;
    current = BE32(*base);
    pos = bit_offset;
    next = BE32(base[1]);
    words = (uintptr_t)(base + 2);
    current <<= pos;
    READ_BITS(8, stream_id);
    packet_header->stream_id = stream_id;
    if ((s32)stream_id >= 224 && (s32)stream_id <= 239) {
        index_or_bits = stream_id - 224;
        type_or_bits = 1;
    } else if ((s32)stream_id >= 192 && (s32)stream_id <= 223) {
        index_or_bits = stream_id - 192;
        type_or_bits = 0;
    } else if ((s32)stream_id == 189) {
        type_or_bits = 2;
        index_or_bits = 1;
    } else if ((s32)stream_id == 191) {
        type_or_bits = 2;
        index_or_bits = 2;
    } else if ((s32)stream_id == 190) {
        type_or_bits = 3;
        index_or_bits = 0;
    } else {
        type_or_bits = 4;
        index_or_bits = 0;
    }
    packet_header->stream_type = type_or_bits;
    packet_header->stream_index = index_or_bits;
    if (length_format == 2) {
        READ_BITS(16, packet_header->packet_length);
        prefix_len = 6;
    } else {
        if (pos != 0) {
            packet_header->packet_length = current | (next >> (32 - pos));
            current = next << pos;
        } else {
            packet_header->packet_length = current;
            current = next;
        }
        next = BE32(*(u32 *)words);
        prefix_len = 8;
        words += 4;
    }
    if ((s32)stream_id == 191 || (s32)stream_id == 190) {
        *header_length = prefix_len;
        packet_header->payload_length = packet_header->packet_length;
    } else {
        for (;;) {
            PEEK_BITS(8, type_or_bits);
            if (type_or_bits != 255) break;
            SKIP_BITS(8);
        }
        PEEK_BITS(2, type_or_bits);
        if (type_or_bits == 1) {
            SKIP_BITS(2);
            type_or_bits = current >> 31;
            if (pos == 31) {
                current = next;
                next = BE32(*(u32 *)words);
                pos = 0;
                words += 4;
            } else {
                current <<= 1;
                pos += 1;
            }
            READ_BITS(13, index_or_bits);
            index_or_bits <<= 7;
            if ((s32)type_or_bits != 0) index_or_bits <<= 3;
            packet_header->std_buffer_size = index_or_bits;
        }
        PEEK_BITS(4, type_or_bits);
        if (type_or_bits == 2) {
            SKIP_BITS(4);
            READ_BITS(3, index_or_bits);
            SKIP_BITS(1);
            READ_BITS(15, type_or_bits);
            SKIP_BITS(1);
            READ_BITS(15, ts_low);
            SKIP_BITS(1);
            packet_header->pts = (index_or_bits << 28) | (type_or_bits << 13) | (ts_low >> 2);
            packet_header->dts = -1;
        } else if (type_or_bits == 3) {
            SKIP_BITS(4);
            READ_BITS(3, type_or_bits);
            SKIP_BITS(1);
            READ_BITS(15, index_or_bits);
            SKIP_BITS(1);
            READ_BITS(15, ts_low);
            SKIP_BITS(1);
            packet_header->pts = (type_or_bits << 28) | (index_or_bits << 13) | (ts_low >> 2);
            SKIP_BITS(4);
            READ_BITS(3, index_or_bits);
            SKIP_BITS(1);
            READ_BITS(15, type_or_bits);
            SKIP_BITS(1);
            READ_BITS(15, ts_low);
            SKIP_BITS(1);
            packet_header->dts = (index_or_bits << 28) | (type_or_bits << 13) | (ts_low >> 2);
        } else {
            SKIP_BITS(8);
            packet_header->pts = -1;
            packet_header->dts = -1;
        }
        pos = words + ((pos + 7) >> 3);
        *header_length = (int)((pos - 8) - (uintptr_t)stream);
        packet_header->payload_length = packet_header->packet_length + prefix_len - *header_length;
    }
}


#undef READ_BITS
#define READ_BITS(value, n) \
    if (bits >= 32-(n)) { \
        bits -= 32-(n); \
        if (bits != 0) { \
            current |= next >> ((n)-bits); \
            value = current >> (32-(n)); \
            current = next << bits; \
        } else { \
            value = current >> (32-(n)); \
            current = next; \
        } \
        next = BE32(*words++); \
    } else { \
        value = current >> (32-(n)); \
        current <<= (n); \
        bits += (n); \
    }
#undef READ_BIT
#define READ_BIT(value) \
    value = current >> 31; \
    if (bits == 31) { \
        current = next; \
        next = BE32(*words++); \
        bits = 0; \
    } else { \
        current <<= 1; \
        bits += 1; \
    }
#undef SKIP_BITS
#define SKIP_BITS(n) \
    bits += (n); \
    if (bits >= 32) { \
        bits -= 32; \
        current = next << bits; \
        next = BE32(*words++); \
    } else { \
        current <<= (n); \
    }

void mps_parse_system_header(void *output, const void *data, int *count) {
    int bits;
    u32 current;
    u32 next;
    const u32 *words;
    const u8 *end;
    u32 *out;
    uintptr_t address;

    out = (u32 *)output;
    address = (uintptr_t)data + 4;
    words = (const u32 *)(address & ~3);
    bits = (int)((address - (uintptr_t)words) * 8);
    current = BE32(*words++);
    next = BE32(*words++);
    current <<= bits;
    READ_BITS(out[0], 16);
    SKIP_BITS(1);
    READ_BITS(out[1], 22);
    SKIP_BITS(1);
    READ_BITS(out[2], 6);
    READ_BIT(out[4]);
    READ_BIT(out[5]);
    READ_BIT(out[6]);
    READ_BIT(out[7]);
    SKIP_BITS(1);
    READ_BITS(out[3], 5);
    SKIP_BITS(8);
    /* marker bit: skip 24-bit extension blocks while set */
    for (;;) {
        if (!(current >> 31))
            break;
        SKIP_BITS(24);
    }
    end = (const u8 *)(words - 2) + ((bits + 7) >> 3);
    *count = end - (const u8 *)data;
    if (MPS_ClassifyStartCode( (const u8 *)(const void *)(end)) == 0 && MPS_ClassifyStartCode( (const u8 *)(const void *)(end + 1)) == 0x40000) {
        (*count)++;
    }
}


#undef READ_BITS
#define READ_BITS(n, result) \
    if (bits >= 32 - (n)) { \
        bits -= 32 - (n); \
        if (bits) { \
            word |= next >> ((n) - bits); \
            result = word >> (32 - (n)); \
            word = next << bits; \
        } else { \
            result = word >> (32 - (n)); \
            word = next; \
        } \
        next = BE32(*p++); \
    } else { \
        result = word >> (32 - (n)); \
        word <<= (n); \
        bits += (n); \
    }
#undef SKIP_BITS
#define SKIP_BITS(n) \
    bits += (n); \
    if (bits >= 32) { \
        bits -= 32; \
        word = next << bits; \
        next = BE32(*p++); \
    } else { \
        word <<= (n); \
    }

void mps_parse_pack_header(MpsPackHeaderView *out, const u8 *data, u32 *length)
{
    const u8 *start = data + 4;
    const u32 *p = (const u32 *)((uintptr_t)start & ~3);
    int bits = ((u8 *)start - (u8 *)p) * 8;
    u32 word = BE32(*p++);
    u32 next = BE32(*p++);
    u32 a, c, e, g, j;
    word <<= bits;
    if (bits >= 30) {
        bits -= 30;
        if (bits) {
            word |= next >> 1;
            a = word >> 30;
            word = next << 1;
        } else {
            a = word >> 30;
            word = next;
        }
        next = BE32(*p++);
    } else {
        a = word >> 30;
        word <<= 2;
        bits += 2;
    }
    SKIP_BITS(2);
    READ_BITS(3, c);
    SKIP_BITS(1);
    READ_BITS(15, e);
    SKIP_BITS(1);
    READ_BITS(15, g);
    SKIP_BITS(1);
    SKIP_BITS(1);
    READ_BITS(22, j);
    out->is_mpeg1 = (a == 0) ? 1 : 0;
    out->scr = (c << 28) | (e << 13) | (g >> 2);
    out->mux_rate = j;
    *length = 12;
}

/* --- rel/movie_module/MPS_DecHd.c --- */



int MPS_DecHd(MpsHandleView *handle, const u8 *data, int size, int *offset, int *flags) {
    int count;
    int processed;
    int kind;

    *offset = 0;
    *flags = 0;
    if (mps_check_handle_invalid( (uintptr_t)(MpsHandleView *)(handle))) {
        return mps_set_error(0, 0xff020301);
    }

    while (size >= 4) {
        count = processed = 0;
        kind = MPS_ClassifyStartCode( (const u8 *)(const void *)(data));
        switch (kind) {
        case 0x10000:
            mps_parse_pack_header( (MpsPackHeaderView *)(void *)(&handle->pack_header), (const u8 *)(const void *)(data), (u32 *)(int *)(&count));
            processed = 1;
            break;
        case 0x20000:
            mps_parse_system_header(&handle->values, data, &count);
            processed = 1;
            break;
        case 0x40000:
            mps_parse_packet_header(&handle->packet_header, data, &count, handle->packet_length_bytes);
            break;
        case 0x80000:
            break;
        }
        *flags |= kind;
        data += count;
        size -= count;
        *offset += count;
        if (!processed)
            break;
    }

    if (*flags & 0x20000) {
        int index;
        if (handle->values.audio_bound != 0)
            index = 0;
        else if (handle->values.video_bound != 0)
            index = 1;
        else
            index = 2;
        handle->slots[index] = handle->values;
    }
    return 0;
}

/* --- rel/movie_module/mps_dec_finish_noop.c --- */
/* --- rel/movie_module/mps_dec_finish_noop.c --- */
// mps_dec_finish_noop: empty in retail (single blr).
void mps_dec_finish_noop(void) {
}

/* --- rel/movie_module/mps_dec_init_noop.c --- */
// mps_dec_init_noop: empty in retail (single blr).
void mps_dec_init_noop(void) {
}
