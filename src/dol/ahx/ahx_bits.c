#include "types.h"
#include "msl/string.h"
#include "sofdec/sj.h"

/* A bit reader over an SJ stream. The buffer holds up to 32 bits and refills from the current chunk. */
typedef struct AhxBits {
    s32 used;
    SJ *sj;
    s32 buffer;
    s32 bits_left;
    s32 bit_pos;
    s32 sj_size;
    s32 chunk_size;
    SJCK chunk;
    s32 remaining;
    u8 *cursor;
} AhxBits;

extern u32 ahxBitMasks[];
AhxBits ahxBitsSlots[8];
u32 ahxBitsReadCount;
extern u32 ahxSubbandLimits[];
extern u8 ahxAllocTables[];

extern void SJ_SplitChunk(SJCK *, s32, SJCK *, SJCK *);

s32 AhxBitsIsEnd(AhxBits *bits);
s32 AhxBitsRead(AhxBits *bits, s32 count);
void AhxBitsRefill(AhxBits *bits);

u32 AhxGetBitAllocTable(u32 index, u8 **table) {
    *table = ahxAllocTables + index * 12288;
    return ahxSubbandLimits[index];
}

AhxBits *AhxBitsCreate(SJ *sj) {
    AhxBits *bits;
    s32 i;
    u32 free_bytes;
    u32 data_bytes;

    for (i = 0; i < 8; i++) {
        if (ahxBitsSlots[i].used == 0) {
            break;
        }
    }
    if (i >= 8) {
        return 0;
    }

    bits = &ahxBitsSlots[i];
    memset(bits, 0, sizeof(AhxBits));
    bits->sj = sj;
    bits->bit_pos = 0;
    free_bytes = sj->interface->get_num_data(sj, 0);
    data_bytes = sj->interface->get_num_data(sj, 1);
    bits->sj_size = data_bytes + free_bytes;
    bits->chunk_size = bits->sj_size / 4;
    bits->remaining = 0;
    bits->chunk.data = 0;
    bits->chunk.len = 0;
    bits->cursor = 0;
    bits->used = 1;
    return bits;
}

void AhxBitsDestroy(AhxBits *bits) {
    if (bits != 0) {
        memset(bits, 0, sizeof(AhxBits));
    }
}

void AhxBitsRefill(AhxBits *bits) {
    u32 v;
    SJ *sj;
    s32 count;
    s32 amount;
    SJCK first;
    SJCK second;
    u8 *p;

    count = (32 - bits->bits_left) / 8;
    if (bits->remaining < 4) {
        first = bits->chunk;
        if (first.len != 0) {
            SJ_SplitChunk(&first, first.len - bits->remaining, &first, &second);
            bits->sj->interface->put_chunk(bits->sj, 0, &first);
            bits->sj->interface->unget_chunk(bits->sj, 1, &second);
        }
        sj = bits->sj;
        sj->interface->get_chunk(sj, 1, bits->chunk_size, &bits->chunk);
        bits->cursor = bits->chunk.data;
        bits->remaining = bits->chunk.len;
    }
    amount = bits->remaining;
    if (count < amount) amount = count;
    if (amount == 3) {
        p = bits->cursor;
        v = bits->buffer;
        v = (v << 8) | *p++;
        v = (v << 8) | *p++;
        v = (v << 8) | *p++;
        bits->cursor = p;
        bits->buffer = v;
        bits->bits_left += 24;
        bits->remaining -= 3;
    } else if (amount == 2) {
        p = bits->cursor;
        v = bits->buffer;
        v = (v << 8) | *p++;
        v = (v << 8) | *p++;
        bits->cursor = p;
        bits->buffer = v;
        bits->bits_left += 16;
        bits->remaining -= 2;
    } else if (amount == 1) {
        p = bits->cursor;
        v = bits->buffer;
        v = (v << 8) | *p++;
        bits->cursor = p;
        bits->buffer = v;
        bits->bits_left += 8;
        bits->remaining -= 1;
    } else if (amount == 4) {
        p = bits->cursor;
        v = bits->buffer;
        v = (v << 8) | *p++;
        v = (v << 8) | *p++;
        v = (v << 8) | *p++;
        v = (v << 8) | *p++;
        bits->cursor = p;
        bits->buffer = v;
        bits->bits_left += 32;
        bits->remaining -= 4;
    }
}

s32 AhxBitsRead(AhxBits *bits, s32 count) {
    u32 counter;
    s32 result;
    s32 shift;
    u32 *table;

    {
        u32 *counter_p;

        counter_p = &ahxBitsReadCount;
        counter = *counter_p;
        *counter_p = counter + 1;
    }
    if (bits->bits_left < count) {
        AhxBitsRefill(bits);
    }
    if (count > bits->bits_left) {
        bits->bit_pos += bits->bits_left;
        bits->bits_left = 0;
        return 0;
    }
    table = ahxBitMasks;
    shift = bits->bits_left - count;
    result = bits->buffer;
    result >>= shift;
    result &= table[count];
    bits->bits_left = shift;
    bits->bit_pos += count;
    return result;
}

s32 AhxBitsGetBitPos(AhxBits *bits) {
    return bits->bit_pos;
}

s32 AhxBitsIsEnd(AhxBits *bits) {
    if (bits->sj->interface->get_num_data(bits->sj, 1) == 0 && bits->bits_left == 0 && bits->remaining == 0) {
        return 1;
    }
    return 0;
}

s32 AhxBitsSearchSync(AhxBits *bits) {
    u32 window;
    u32 mask = ahxBitMasks[12];

    if (bits->bit_pos & 7) {
        AhxBitsRead(bits, 8 - (bits->bit_pos & 7));
    }
    window = AhxBitsRead(bits, 12);
    while (!AhxBitsIsEnd(bits)) {
        if ((window & mask) == 0xFFF) {
            return 1;
        }
        if (window == 0x8001000C) { /* fzgx-allow: A1 bit pattern of the scan window, not an address */
            return 2;
        }
        window <<= 4;
        window |= AhxBitsRead(bits, 4);
    }
    return 0;
}
