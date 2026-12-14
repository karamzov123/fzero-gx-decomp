#include "types.h"

extern u8 lbl_12_data_68[72];



#pragma explicit_zero_data on
__declspec(section ".data") u8 lbl_12_data_68[72] __attribute__((aligned(8))) = {
    0x00U, 0x00U, 0x01U, 0x01U, 0x03U, 0x03U, 0x02U, 0x03U, 0x03U, 0x04U, 0x02U, 0x04U, 0x03U, 0x05U, 0x02U, 0x05U, 0x07U, 0x07U, 0x06U, 0x07U, 0x0BU, 0x08U, 0x0AU, 0x08U, 0x09U, 0x08U, 0x08U, 0x08U, 0x07U, 0x08U, 0x06U, 0x08U, 0x17U, 0x0AU, 0x16U, 0x0AU, 0x15U, 0x0AU, 0x14U, 0x0AU, 0x13U, 0x0AU, 0x12U, 0x0AU, 0x23U, 0x0BU, 0x22U, 0x0BU, 0x21U, 0x0BU, 0x20U, 0x0BU, 0x1FU, 0x0BU, 0x1EU, 0x0BU, 0x1DU, 0x0BU, 0x1CU, 0x0BU, 0x1BU, 0x0BU, 0x1AU, 0x0BU, 0x19U, 0x0BU, 0x18U, 0x0BU, 0x0FU, 0x0BU, 0x08U, 0x0BU
};
#pragma explicit_zero_data reset

/* --- rel/movie_module/fn_12_A374.c --- */
extern u8 lbl_12_data_68[72];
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
            next_bits = *words++;                                              \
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
        next_bits = *words++;                                                  \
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
            next_bits = *words++;                                              \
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
            next_bits = *words++;                                              \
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
            next_bits = *words++;                                              \
            bit_offset = 0;                                                    \
        } else {                                                               \
            bits <<= 1;                                                        \
            bit_offset += 1;                                                   \
        }                                                                      \
    } while (0)

s32 fn_12_A374(const u8 *data, s32 length, s32 macroblock_count) {
    u32 bits;
    u32 next_bits;
    u32 value;
    int bit_offset;
    int remaining;
    s16 code;
    const u8 *cursor;
    const u32 *words;

    words = (const u32 *)((u32)data & ~3);
    bit_offset = (data - (const u8 *)words) * 8;
    bits = *words++;
    bits <<= bit_offset;
    next_bits = *words++;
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
    code = ((s16 *)lbl_12_data_68)[remaining];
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
