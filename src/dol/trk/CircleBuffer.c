#include "types.h"
#include "msl/string.h"

typedef struct CircleBuffer {
    uintptr_t read_ptr;
    uintptr_t write_ptr;
    uintptr_t start_ptr;
    u32 size;
    u32 bytes_to_read;
    u32 bytes_to_write;
    u32 cs;
} CircleBuffer;

extern void MWEnterCriticalSection(void *);
extern void MWExitCriticalSection(void *);
extern void MWInitializeCriticalSection(void *section);

s32 CircleBufferReadBytes(CircleBuffer *cb, uintptr_t dest, u32 length) {
    uintptr_t to_end;

    if (length > cb->bytes_to_read) {
        return -1;
    }
    MWEnterCriticalSection(&cb->cs);
    to_end = cb->size - (cb->read_ptr - cb->start_ptr);
    if (length < to_end) {
        memcpy((void *)dest, (const void *)cb->read_ptr, length);
        cb->read_ptr += length;
    } else {
        memcpy((void *)dest, (const void *)cb->read_ptr, to_end);
        memcpy((void *)(dest + to_end), (const void *)cb->start_ptr, length - to_end);
        cb->read_ptr = cb->start_ptr + length - to_end;
    }
    if (cb->size == cb->read_ptr - cb->start_ptr) {
        cb->read_ptr = cb->start_ptr;
    }
    cb->bytes_to_write += length;
    cb->bytes_to_read -= length;
    MWExitCriticalSection(&cb->cs);
    return 0;
}

s32 CircleBufferWriteBytes(CircleBuffer *cb, void *src, u32 length) {
    u32 scratch_word;
    u32 to_end;
    uintptr_t start;
    if (length > cb->bytes_to_write) {
        scratch_word = -1;
    } else {
        MWEnterCriticalSection(&cb->cs);
        to_end = cb->size - (u32)(cb->write_ptr - cb->start_ptr);
        if (to_end >= length) {
            memcpy((void *)cb->write_ptr, src, length);
            cb->write_ptr += length;
        } else {
            memcpy((void *)cb->write_ptr, src, to_end);
            memcpy((void *)cb->start_ptr, (u8 *)src + to_end, length - to_end);
            cb->write_ptr = cb->start_ptr + length - to_end;
        }
        start = cb->start_ptr;
        scratch_word = cb->size;
        if (scratch_word == cb->write_ptr - start) {
            cb->write_ptr = start;
        }
        cb->bytes_to_write -= length;
        cb->bytes_to_read += length;
        MWExitCriticalSection(&cb->cs);
        scratch_word = 0;
    }
    return scratch_word;
}

void CircleBufferInitialize(CircleBuffer *cb, uintptr_t buffer, u32 size) {
    uintptr_t start;
    cb->start_ptr = buffer;
    cb->size = size;
    cb->read_ptr = cb->start_ptr;
    start = cb->start_ptr;
    cb->write_ptr = start;
    cb->bytes_to_read = 0;
    cb->bytes_to_write = cb->size;
    MWInitializeCriticalSection(&cb->cs);
}

u32 CBGetBytesAvailableForRead(CircleBuffer *cb) {
    return cb->bytes_to_read;
}
