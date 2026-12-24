#include "types.h"
#include "byte_order.h"

/* --- rel/movie_module/mpv_find_start_code_fwd.c --- */
int MPV_CheckDelim(const u8 *data);

/* --- rel/movie_module/mpv_classify_start_code.c --- */
/* --- rel/movie_module/mpv_classify_start_code.c --- */
int MPV_CheckDelim(const u8 *data) {
    s32 value = (data[0] << 8) | data[1];
    u32 result;

    value <<= 8;
    value |= data[2];
    value <<= 8;
    value |= data[3];

    if (value == 0x100) {
        result = 4;
    } else if (value == 0x101) {
        result = 3;
    } else if (value > 0x101 && value <= 0x1AF) {
        result = 1;
    } else if (value == 0x1B2) {
        result = 0x20;
    } else if (value == 0x1B3) {
        result = 0x40;
    } else if (value == 0x1B5) {
        result = 0x10;
    } else if (value == 0x1B7) {
        result = 0x80;
    } else if (value == 0x1B8) {
        result = 8;
    } else {
        result = 0;
    }
    return result;
}

/* --- rel/movie_module/MPV_BsearchDelim.c --- */
char *MPV_BsearchDelim(char *end, s32 length, u32 mask) {
    char *limit = end - length;
    char c;
    s32 state = 0;

    while (limit < end) {
        c = *--end;

        switch (state) {
        case 0:
            state = 1;
            break;
        case 1:
            if (c == 1) {
                state = 2;
            }
            break;
        case 2:
            if (c == 0) {
                state = 3;
            } else if (c != 1) {
                state = 1;
            }
            break;
        case 3:
            if (c == 0) {
                if (mask & MPV_CheckDelim((const unsigned char *)end)) {
                    return end;
                }
                state = 0;
            } else if (c != 1) {
                state = 1;
            } else {
                state = 2;
            }
            break;
        }
    }

    return 0;
}

u8 *MPV_SearchDelim(const u8 *data, s32 size, u32 mask) {
    const u8 *end = data + size;
    int c;
    s32 state = 0;

    while (data < end) {
        c = *data++;
        switch (state) {
        case 0:
            if ((s8)c == 0) {
                state = 1;
            }
            break;
        case 1:
            if ((s8)c == 0) {
                state = 2;
            } else {
                state = 0;
            }
            break;
        case 2:
            if ((s8)c == 1) {
                state = 3;
            } else if ((s8)c != 0) {
                state = 0;
            }
            break;
        case 3:
            if (MPV_CheckDelim(data - 4) & mask) {
                return (u8 *)data - 4;
            }
            state = 0;
            break;
        default:
            break;
        }
    }
    return 0;
}

#define SKIP(n) do { bits += (n); if (bits >= 32) { bits -= 32; current = next << bits; next = BE32(*p++); } else current <<= (n); } while(0)
#define PEEK(n, dst) do { dst = current >> (32-(n)); if (bits > 32-(n)) dst |= next >> (64-(n)-bits); } while(0)
#define ONE(dst) do { dst = current >> 31; if (bits == 31) { current = next; next = BE32(*p++); bits = 0; } else { current <<= 1; bits++; } } while(0)
