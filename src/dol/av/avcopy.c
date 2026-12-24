/* Block copies and fills, through the locked cache when it is available. */
#include "types.h"
#include "dolphin/os/OSCache.h"
#include "msl/string.h"

s32 av_copy_lc_enabled;
u8 av_copy_lc_block_count;
u8 *av_copy_lc_buffer;

extern u32 LCQueueWait(u32);
extern void LCStoreBlocks(void *destAddr, void *srcTag, u32 numBlocks);
extern u8 *av_system_alloc_lc_blocks(u32 blocks);
extern u32 av_system_count_free_lc_blocks(void);

void av_copy_memcpy_words(u8 *dst, u8 *src, s32 len);

void av_copy_init(void) {
    av_copy_lc_block_count = av_system_count_free_lc_blocks();
    av_copy_lc_buffer = av_system_alloc_lc_blocks(av_copy_lc_block_count);
    if (av_copy_lc_block_count != 0) {
        av_copy_lc_enabled = 1;
    }
}

void av_copy_memcpy_lc(u8 *dst, u8 *src, u32 nBytes) {
    u32 numBlocks;
    u32 i;
    u32 numLines;
    u32 numBlockLoops;
    u32 j;
    u8 *q;
    u8 *p;
    u32 remBytes;

    if (av_copy_lc_enabled == 0) {
        av_copy_memcpy_words(dst, src, nBytes);
        return;
    }
    numBlocks = nBytes >> 10;
    remBytes = nBytes & 0x1F;
    numBlockLoops = numBlocks / av_copy_lc_block_count;
    numLines = ((nBytes - (numBlocks << 10)) - remBytes) >> 5;
    numBlocks = numBlocks % av_copy_lc_block_count;
    DCFlushRange(src, nBytes);
    DCFlushRangeNoSync(dst, nBytes);
    for (i = 0; i < numBlockLoops; i++) {
        q = p = av_copy_lc_buffer;
        for (j = 0; j < av_copy_lc_block_count; j++) {
            LCQueueWait(14);
            LCLoadBlocks(p, src, 0x20);
            p += 0x400;
            src += 0x400;
        }
        for (j = 0; j < av_copy_lc_block_count; j++) {
            LCQueueWait(14);
            LCStoreBlocks(dst, q, 0x20);
            dst += 0x400;
            q += 0x400;
        }
    }
    q = p = av_copy_lc_buffer;
    for (j = 0; j < numBlocks; j++) {
        LCQueueWait(14);
        LCLoadBlocks(p, src, 0x20);
        p += 0x400;
        src += 0x400;
    }
    for (j = 0; j < numBlocks; j++) {
        LCQueueWait(14);
        LCStoreBlocks(dst, q, 0x20);
        dst += 0x400;
        q += 0x400;
    }
    if (numLines != 0) {
        LCQueueWait(14);
        LCLoadBlocks(p, src, numLines);
        src += numLines << 5;
        LCQueueWait(14);
        LCStoreBlocks(dst, q, numLines);
        dst += numLines << 5;
    }
    if (remBytes != 0) {
        av_copy_memcpy_words(dst, src, remBytes);
    }
    LCQueueWait(0);
}

void *av_copy_memset_lc(u8 *dest, u32 fill_byte, u32 size) {
    u32 i;
    u32 blocks;
    u32 tail;
    u32 chunks;
    s32 did;

    did = 0;
    if (av_copy_lc_enabled == 0) {
        return memset(dest, fill_byte & 0xFF, size);
    }
    tail = size & 0x1F;
    blocks = size >> 10;
    chunks = ((size - (size & ~0x3FF)) - tail) >> 5;
    DCFlushRangeNoSync(dest, size);
    if (blocks != 0) {
        memset(av_copy_lc_buffer, fill_byte & 0xFF, 0x400);
        did = 1;
        for (i = 0; i < blocks; i++) {
            LCQueueWait(0xE);
            LCStoreBlocks(dest, av_copy_lc_buffer, 0x20);
            dest += 0x400;
        }
    }
    if (chunks != 0) {
        if (did == 0) {
            memset(av_copy_lc_buffer, fill_byte & 0xFF, chunks << 5);
        }
        LCQueueWait(0xE);
        LCStoreBlocks(dest, av_copy_lc_buffer, chunks);
        dest += chunks << 5;
    }
    if (tail != 0) {
        memset(dest, fill_byte & 0xFF, tail);
    }
    return (void *)(uintptr_t)LCQueueWait(0);
}

void av_copy_memcpy_words(u8 *dst, u8 *src, s32 len) {
    s32 n = len >> 4;
    s32 m;
    while (n > 0) {
        ((u32 *)dst)[0] = ((u32 *)src)[0];
        ((u32 *)dst)[1] = ((u32 *)src)[1];
        ((u32 *)dst)[2] = ((u32 *)src)[2];
        ((u32 *)dst)[3] = ((u32 *)src)[3];
        dst += 16;
        src += 16;
        n--;
    }
    m = len & 15;
    while (m > 0) {
        *dst++ = *src++;
        m--;
    }
}
