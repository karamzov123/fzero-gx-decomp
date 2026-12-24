#include "types.h"
#include "byte_order.h"
#include "msl/string.h"

/* --- rel/movie_module/MEM_Copy.c --- */
void *MEM_Copy(void *dst, const void *src, u32 size) {
    return memcpy(dst, src, size);
}

#define READ_BITS(n, dst) \
    if ((s32)bit_count >= 32 - (n)) { \
        bit_count -= 32 - (n); \
        if (bit_count != 0) { \
            bit_buffer |= next_word >> ((n) - bit_count); \
            (dst) = bit_buffer >> (32 - (n)); \
            bit_buffer = next_word << bit_count; \
        } else { \
            (dst) = bit_buffer >> (32 - (n)); \
            bit_buffer = next_word; \
        } \
        next_word = BE32(*(u32 *)stream); \
        stream += 4; \
    } else { \
        (dst) = bit_buffer >> (32 - (n)); \
        bit_buffer <<= (n); \
        bit_count += (n); \
    }
#define SKIP_BITS(n) \
    bit_count += (n); \
    if ((s32)bit_count >= 32) { \
        bit_count -= 32; \
        bit_buffer = next_word << bit_count; \
        next_word = BE32(*(u32 *)stream); \
        stream += 4; \
    } else { \
        bit_buffer <<= (n); \
    }
#define PEEK_BITS(n, dst) \
    (dst) = bit_buffer >> (32 - (n)); \
    if ((s32)bit_count > 32 - (n)) { \
        (dst) |= next_word >> (64 - (n) - bit_count); \
    }

