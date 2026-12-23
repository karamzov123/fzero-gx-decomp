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
extern u32 MWInitializeCriticalSection(void *, uintptr_t, u32);

s32 CircleBufferReadBytes(CircleBuffer *arg0, uintptr_t arg1, u32 arg2) {
    uintptr_t v2;

    if (arg2 > arg0->bytes_to_read) {
        return -1;
    }
    MWEnterCriticalSection(&arg0->cs);
    v2 = arg0->size - (arg0->read_ptr - arg0->start_ptr);
    if (arg2 < v2) {
        memcpy((void *)arg1, (const void *)arg0->read_ptr, arg2);
        arg0->read_ptr += arg2;
    } else {
        memcpy((void *)arg1, (const void *)arg0->read_ptr, v2);
        memcpy((void *)(arg1 + v2), (const void *)arg0->start_ptr, arg2 - v2);
        arg0->read_ptr = arg0->start_ptr + arg2 - v2;
    }
    if (arg0->size == arg0->read_ptr - arg0->start_ptr) {
        arg0->read_ptr = arg0->start_ptr;
    }
    arg0->bytes_to_write += arg2;
    arg0->bytes_to_read -= arg2;
    MWExitCriticalSection(&arg0->cs);
    return 0;
}

s32 CircleBufferWriteBytes(CircleBuffer *arg0, void *arg1, u32 arg2) {
    uintptr_t v0;
    u32 v1;
    uintptr_t v2;
    if (arg2 > arg0->bytes_to_write) {
        v0 = -1;
    } else {
        MWEnterCriticalSection(&arg0->cs);
        v1 = arg0->size - (arg0->write_ptr - arg0->start_ptr);
        if (v1 >= arg2) {
            memcpy((void *)arg0->write_ptr, arg1, arg2);
            arg0->write_ptr += arg2;
        } else {
            memcpy((void *)arg0->write_ptr, arg1, v1);
            memcpy((void *)arg0->start_ptr, (u8 *)arg1 + v1, arg2 - v1);
            arg0->write_ptr = arg0->start_ptr + arg2 - v1;
        }
        v2 = arg0->start_ptr;
        v0 = arg0->size;
        if (v0 == arg0->write_ptr - v2) {
            arg0->write_ptr = v2;
        }
        arg0->bytes_to_write -= arg2;
        arg0->bytes_to_read += arg2;
        MWExitCriticalSection(&arg0->cs);
        v0 = 0;
    }
    return v0;
}

void CircleBufferInitialize(CircleBuffer *arg0, uintptr_t arg1, u32 arg2) {
    uintptr_t v0;
    arg0->start_ptr = arg1;
    arg0->size = arg2;
    arg0->read_ptr = arg0->start_ptr;
    v0 = arg0->start_ptr;
    arg0->write_ptr = v0;
    arg0->bytes_to_read = 0;
    arg0->bytes_to_write = arg0->size;
    MWInitializeCriticalSection(&arg0->cs, v0, arg2);
}

u32 CBGetBytesAvailableForRead(CircleBuffer *arg0) {
    return arg0->bytes_to_read;
}
