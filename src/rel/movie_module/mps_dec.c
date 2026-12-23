#include "types.h"
#include "byte_order.h"

typedef struct MovieValues {
    s32 value_00;
    s32 value_04;
    s32 value_08;
    s32 value_0c;
    s32 value_10;
    s32 value_14;
    s32 value_18;
    s32 value_1c;
} MovieValues;

typedef struct MovieModule {
    u8 pad00[0x10];
    int field10;
    u8 field14[0x0c];
    MovieValues values;
    MovieValues slots[3];
    u8 fielda0[0x20];
} MovieModule;

typedef struct {
    u32 flag;
    u32 packed;
    u32 value;
} movie_bitstream_out;

struct fn_12_5810_Arg0 {
    u32 unk_0;
    u32 unk_4;
    u32 unk_8;
    u32 unk_C;
    u8 pad_10[0xC];
    u32 unk_1C;
};
extern s32 MPS_ClassifyStartCode(const u8 *data);
extern intptr_t mps_check_handle_invalid(uintptr_t arg0);
extern s32 mps_set_error(void *movie, s32 value);
extern void mps_parse_pack_header(movie_bitstream_out *out, const u8 *data, u32 *kind);
extern void mps_parse_system_header(void *, const void *, int *);
extern void mps_parse_packet_header();


/* --- rel/movie_module/mps_parse_packet_header.c --- */

#undef READ_BITS
#define READ_BITS(n, dst) \
    if ((intptr_t)v5 >= 32 - (n)) { \
        v5 -= 32 - (n); \
        if (v5 != 0) { \
            v10 |= v7 >> ((n) - v5); \
            (dst) = v10 >> (32 - (n)); \
            v10 = v7 << v5; \
        } else { \
            (dst) = v10 >> (32 - (n)); \
            v10 = v7; \
        } \
        v7 = BE32(*(u32 *)v8); \
        v8 += 4; \
    } else { \
        (dst) = v10 >> (32 - (n)); \
        v10 <<= (n); \
        v5 += (n); \
    }
#undef SKIP_BITS
#define SKIP_BITS(n) \
    v5 += (n); \
    if ((intptr_t)v5 >= 32) { \
        v5 -= 32; \
        v10 = v7 << v5; \
        v7 = BE32(*(u32 *)v8); \
        v8 += 4; \
    } else { \
        v10 <<= (n); \
    }
#define PEEK_BITS(n, dst) \
    (dst) = v10 >> (32 - (n)); \
    if ((intptr_t)v5 > 32 - (n)) { \
        (dst) |= v7 >> (64 - (n) - v5); \
    }

void mps_parse_packet_header(arg0, arg1, arg2, arg3)
struct fn_12_5810_Arg0 *arg0;
const void *arg1;
int *arg2;
int arg3;
{
    void *v0;
    u32 *v1;
    u32 v2;
    u32 v3;
    u32 v4;
    intptr_t v5;
    u32 v10;
    u32 v7;
    uintptr_t v8;
    u32 v6;
    u32 v12;
    u32 v11;
    u32 v9;
    u32 v13;
    u32 v14;
    u32 v15;
    u32 v16;
    u32 v17;
    u32 v18;
    u32 v19;
    u32 v20;
    u32 v21;
    u32 v22;
    u32 v23;
    u32 v24;
    v0 = (u8 *)arg1 + 3;
    v1 = (u32 *)((uintptr_t)v0 & ~3);
    v2 = ((u8 *)v0 - (u8 *)v1) << 3;
    v10 = BE32(*v1);
    v5 = v2;
    v7 = BE32(v1[1]);
    v8 = (uintptr_t)(v1 + 2);
    v10 <<= v5;
    READ_BITS(8, v6);
    arg0->unk_0 = v6;
    if ((s32)v6 >= 224 && (s32)v6 <= 239) {
        v11 = v6 - 224;
        v12 = 1;
    } else if ((s32)v6 >= 192 && (s32)v6 <= 223) {
        v11 = v6 - 192;
        v12 = 0;
    } else if ((s32)v6 == 189) {
        v12 = 2;
        v11 = 1;
    } else if ((s32)v6 == 191) {
        v12 = 2;
        v11 = 2;
    } else if ((s32)v6 == 190) {
        v12 = 3;
        v11 = 0;
    } else {
        v12 = 4;
        v11 = 0;
    }
    arg0->unk_4 = v12;
    arg0->unk_8 = v11;
    if (arg3 == 2) {
        READ_BITS(16, arg0->unk_C);
        v14 = 6;
    } else {
        if (v5 != 0) {
            arg0->unk_C = v10 | (v7 >> (32 - v5));
            v10 = v7 << v5;
        } else {
            arg0->unk_C = v10;
            v10 = v7;
        }
        v7 = BE32(*(u32 *)v8);
        v14 = 8;
        v8 += 4;
    }
    if ((s32)v6 == 191 || (s32)v6 == 190) {
        *arg2 = v14;
        arg0->unk_1C = arg0->unk_C;
    } else {
        for (;;) {
            PEEK_BITS(8, v12);
            if (v12 != 255) break;
            SKIP_BITS(8);
        }
        PEEK_BITS(2, v12);
        if (v12 == 1) {
            SKIP_BITS(2);
            v12 = v10 >> 31;
            if (v5 == 31) {
                v10 = v7;
                v7 = BE32(*(u32 *)v8);
                v5 = 0;
                v8 += 4;
            } else {
                v10 <<= 1;
                v5 += 1;
            }
            READ_BITS(13, v11);
            v11 <<= 7;
            if ((s32)v12 != 0) v11 <<= 3;
            *(u32 *)&arg0->pad_10[0] = v11;
        }
        PEEK_BITS(4, v12);
        if (v12 == 2) {
            SKIP_BITS(4);
            READ_BITS(3, v11);
            SKIP_BITS(1);
            READ_BITS(15, v12);
            SKIP_BITS(1);
            READ_BITS(15, v13);
            SKIP_BITS(1);
            *(u32 *)&arg0->pad_10[4] = (v11 << 28) | (v12 << 13) | (v13 >> 2);
            *(u32 *)&arg0->pad_10[8] = -1;
        } else if (v12 == 3) {
            SKIP_BITS(4);
            READ_BITS(3, v12);
            SKIP_BITS(1);
            READ_BITS(15, v11);
            SKIP_BITS(1);
            READ_BITS(15, v13);
            SKIP_BITS(1);
            *(u32 *)&arg0->pad_10[4] = (v12 << 28) | (v11 << 13) | (v13 >> 2);
            SKIP_BITS(4);
            READ_BITS(3, v11);
            SKIP_BITS(1);
            READ_BITS(15, v12);
            SKIP_BITS(1);
            READ_BITS(15, v13);
            SKIP_BITS(1);
            *(u32 *)&arg0->pad_10[8] = (v11 << 28) | (v12 << 13) | (v13 >> 2);
        } else {
            SKIP_BITS(8);
            *(u32 *)&arg0->pad_10[4] = -1;
            *(u32 *)&arg0->pad_10[8] = -1;
        }
        v5 = v8 + ((v5 + 7) >> 3);
        *arg2 = (int)((v5 - 8) - (uintptr_t)arg1);
        arg0->unk_1C = arg0->unk_C + v14 - *arg2;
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

void mps_parse_pack_header(movie_bitstream_out *out, const u8 *data, u32 *kind)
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
    out->flag = (a == 0) ? 1 : 0;
    out->packed = (c << 28) | (e << 13) | (g >> 2);
    out->value = j;
    *kind = 12;
}

/* --- rel/movie_module/mps_decode_stream.c --- */



int mps_decode_stream(MovieModule *movie, const u8 *data, int size, int *offset, int *flags) {
    int count;
    int processed;
    int kind;

    *offset = 0;
    *flags = 0;
    if (mps_check_handle_invalid( (uintptr_t)(MovieModule *)(movie))) {
        return mps_set_error(0, 0xff020301);
    }

    while (size >= 4) {
        count = processed = 0;
        kind = MPS_ClassifyStartCode( (const u8 *)(const void *)(data));
        switch (kind) {
        case 0x10000:
            mps_parse_pack_header( (movie_bitstream_out *)(void *)(&movie->field14), (const u8 *)(const void *)(data), (u32 *)(int *)(&count));
            processed = 1;
            break;
        case 0x20000:
            mps_parse_system_header(&movie->values, data, &count);
            processed = 1;
            break;
        case 0x40000:
            mps_parse_packet_header(&movie->fielda0, data, &count, movie->field10);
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
        if (movie->values.value_08 != 0)
            index = 0;
        else if (movie->values.value_0c != 0)
            index = 1;
        else
            index = 2;
        movie->slots[index] = movie->values;
    }
    return 0;
}

/* --- rel/movie_module/mps_dec_noop_6704.c --- */
/* --- rel/movie_module/mps_dec_noop_6704.c --- */
// mps_dec_noop_6704: empty in retail (single blr).
void mps_dec_noop_6704(void) {
}

/* --- rel/movie_module/mps_dec_noop_6708.c --- */
// mps_dec_noop_6708: empty in retail (single blr).
void mps_dec_noop_6708(void) {
}
