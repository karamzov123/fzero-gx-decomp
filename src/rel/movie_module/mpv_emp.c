#include "types.h"
#include "byte_order.h"

s16 mpv_empty_mb_codes[36] = {
    0, 257, 771, 515, 772, 516, 773, 517, 1799, 1543, 2824,
    2568, 2312, 2056, 1800, 1544, 5898, 5642, 5386, 5130, 4874, 4618,
    8971, 8715, 8459, 8203, 7947, 7691, 7435, 7179, 6923, 6667, 6411,
    6155, 3851, 2059,
};

/* --- rel/movie_module/MPV_CheckEmptyMacroblocks.c --- */
#define PEEK_BITS(value, count)                                                \
    do {                                                                       \
        (value) = bits >> (32 - (count));                                      \
        if (bit_offset > 32 - (count)) {                                       \
            (value) |= next_bits >> (64 - (count) - bit_offset);               \
        }                                                                      \
    } while (0)

#define SKIP_BITS(count)                                                       \
    do {                                                                       \
        bit_offset += (count);                                                 \
        if (bit_offset >= 32) {                                                \
            bit_offset -= 32;                                                  \
            bits = next_bits << bit_offset;                                    \
            next_bits = BE32(*words++);                                              \
        } else {                                                               \
            bits <<= (count);                                                  \
        }                                                                      \
    } while (0)

#define READ_BITS(value, count)                                                \
    do {                                                                       \
        PEEK_BITS(value, count);                                               \
        SKIP_BITS(count);                                                      \
    } while (0)

#define READ_WORD(value)                                                       \
    do {                                                                       \
        if (bit_offset != 0) {                                                 \
            (value) = bits | (next_bits >> (32 - bit_offset));                 \
            bits = next_bits << bit_offset;                                    \
        } else {                                                               \
            (value) = bits;                                                    \
            bits = next_bits;                                                  \
        }                                                                      \
        next_bits = BE32(*words++);                                                  \
    } while (0)

#define READ_CODE(value, count)                                                \
    do {                                                                       \
        int split = 32 - (count);                                              \
        if (bit_offset >= split) {                                             \
            bit_offset -= split;                                               \
            if (bit_offset != 0) {                                             \
                bits |= next_bits >> ((count) - bit_offset);                   \
                (value) = bits >> split;                                       \
                bits = next_bits << bit_offset;                                \
            } else {                                                           \
                (value) = bits >> split;                                       \
                bits = next_bits;                                              \
            }                                                                  \
            next_bits = BE32(*words++);                                              \
        } else {                                                               \
            (value) = bits >> split;                                           \
            bit_offset += (count);                                             \
            bits <<= (count);                                                  \
        }                                                                      \
    } while (0)

#define SKIP_HEADER_BITS()                                                     \
    do {                                                                       \
        if (bit_offset >= 27) {                                                \
            bit_offset -= 27;                                                  \
            bits = next_bits;                                                  \
            if (bit_offset != 0) {                                             \
                bits <<= bit_offset;                                           \
            }                                                                  \
            next_bits = BE32(*words++);                                              \
        } else {                                                               \
            bits <<= 5;                                                        \
            bit_offset += 5;                                                   \
        }                                                                      \
    } while (0)

#define READ_FLAG(value)                                                       \
    do {                                                                       \
        (value) = bits >> 31;                                                  \
        if (bit_offset == 31) {                                                \
            bits = next_bits;                                                  \
            next_bits = BE32(*words++);                                              \
            bit_offset = 0;                                                    \
        } else {                                                               \
            bits <<= 1;                                                        \
            bit_offset += 1;                                                   \
        }                                                                      \
    } while (0)

s32 MPV_CheckEmptyMacroblocks(const u8 *data, intptr_t length, s32 macroblock_count) {
    u32 bits;
    u32 next_bits;
    u32 value;
    int bit_offset;
    int remaining;
    s16 code;
    const u8 *cursor;
    const u32 *words;

    words = (const u32 *)((uintptr_t)data & ~3);
    bit_offset = (data - (const u8 *)words) * 8;
    bits = BE32(*words++);
    bits <<= bit_offset;
    next_bits = BE32(*words++);
    READ_WORD(value);
    if (value != 0x101) {
        return 0;
    }
    SKIP_HEADER_BITS();
    READ_FLAG(value);
    if (value != 0) {
        return 0;
    }
    READ_FLAG(value);
    if (value == 0) {
        return 0;
    }
    PEEK_BITS(value, 6);
    switch (value) {
    case 22:
    case 23:
        SKIP_BITS(5);
        break;
    case 11:
        SKIP_BITS(6);
        break;
    default:
        return 0;
    }

    remaining = macroblock_count - 1;
    do {
        PEEK_BITS(value, 11);
        if (value != 8) {
            break;
        }
        SKIP_BITS(11);
        remaining -= 33;
    } while (remaining > 33);
    if (remaining <= 0 || remaining > 33) {
        return 0;
    }
    code = mpv_empty_mb_codes[remaining];
    READ_CODE(value, (u8)code);
    if (value != (u32)code >> 8) {
        return 0;
    }
    PEEK_BITS(value, 6);
    switch (value) {
    case 22:
    case 23:
        bit_offset += 5;
        if (bit_offset >= 32) {
            bit_offset -= 32;
            words++;
        }
        break;
    case 11:
        bit_offset += 6;
        if (bit_offset >= 32) {
            bit_offset -= 32;
            words++;
        }
        break;
    default:
        return 0;
    }
    cursor = (const u8 *)(words - 2) + ((bit_offset + 7) >> 3);
    return length >= cursor - data;
}
