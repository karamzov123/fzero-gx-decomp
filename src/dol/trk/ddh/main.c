/* Built with -use_lmw_stmw on (MetroTRK's library setting, on every C unit in src/dol/trk). */
#include "types.h"

typedef struct CircleBuffer {
    uintptr_t read_ptr;
    uintptr_t write_ptr;
    uintptr_t start_ptr;
    u32 size;
    u32 bytes_to_read;
    u32 bytes_to_write;
    u32 cs;
} CircleBuffer;

extern void MWTRACE(u32 level, ...);

extern s32 CircleBufferReadBytes(CircleBuffer *cb, uintptr_t data, u32 size);
extern s32 CircleBufferWriteBytes(CircleBuffer *cb, void *data, u32 size);
extern void CircleBufferInitialize(CircleBuffer *cb, uintptr_t buffer, u32 size);
extern u32 CBGetBytesAvailableForRead(CircleBuffer *cb);

extern BOOL EXI2_Init(u8 **flag, void (*callback)(s32));
extern void EXI2_EnableInterrupts(void);
extern s32 EXI2_Poll(void);
extern s32 EXI2_ReadN(void *data, s32 size);
extern s32 EXI2_WriteN(u8 *dst, s32 size);
extern void EXI2_Reserve(void);
extern void EXI2_Unreserve(void);

s32 ddh_cc_initialized __attribute__((aligned(8)));
extern u8 ddh_recv_buffer[0x800];
extern CircleBuffer ddh_recv_circle;

s32 ddh_cc_initinterrupts(void) {
    EXI2_EnableInterrupts();
    return 0;
}

s32 ddh_cc_peek(void) {
    u8 data[0x800];
    s32 value;

    value = EXI2_Poll();
    if (value <= 0) {
        return 0;
    }
    if (EXI2_ReadN(data, value) == 0) {
        CircleBufferWriteBytes(&ddh_recv_circle, data, value);
    } else {
        return -0x2719;
    }
    return value;
}

s32 ddh_cc_post_stop(void) {
    EXI2_Reserve();
    return 0;
}

s32 ddh_cc_pre_continue(void) {
    EXI2_Unreserve();
    return 0;
}

s32 ddh_cc_write(u8 *dst, s32 size) {
    s32 left = size;
    u8 *current = dst;

    if (!ddh_cc_initialized) {
        MWTRACE(8, "cc not initialized\n");
        return -10001;
    }

    MWTRACE(8, "cc_write : Output data 0x%08x %ld bytes\n", dst, size);
    while (left > 0) {
        s32 written;

        MWTRACE(1, "cc_write sending %ld bytes\n", left);
        written = EXI2_WriteN(current, left);
        if (written == 0) {
            break;
        }
        current += written;
        left -= written;
    }

    return 0;
}

s32 ddh_cc_read(uintptr_t dest, s32 length) {
    u8 buffer[0x800];
    s32 len;
    u32 result;
    u32 chunk;

    len = length;
    result = 0;
    if (ddh_cc_initialized == 0) {
        return -10001;
    }

    MWTRACE(1, "Expected packet size : 0x%08x (%ld)\n", len, len);
    while (CBGetBytesAvailableForRead(&ddh_recv_circle) < len) {
        result = 0;
        chunk = EXI2_Poll();
        if (chunk != 0) {
            result = EXI2_ReadN(buffer, chunk);
            if (result == 0) {
                CircleBufferWriteBytes(&ddh_recv_circle, buffer, chunk);
            }
        }
    }

    if (result == 0) {
        CircleBufferReadBytes(&ddh_recv_circle, dest, length);
    } else {
        MWTRACE(8, "cc_read : error reading bytes from EXI2 %ld\n", result);
    }
    return result;
}

int ddh_cc_close(void) {
    return 0;
}

s32 ddh_cc_open(u32 overwritten_value) {
    u32 result;
    result = overwritten_value;
    if ((s32)ddh_cc_initialized != 0) {
        result = -10005;
        return result;
    }
    result = 0;
    ddh_cc_initialized = 1;
    return result;
}

int ddh_cc_shutdown(void) {
    return 0;
}

s32 ddh_cc_initialize(u32 inputPendingPtr, u32 callback) {
    MWTRACE(1, "CALLING EXI2_Init\n");
    EXI2_Init((void *)inputPendingPtr, (void *)callback);
    MWTRACE(1, "DONE CALLING EXI2_Init\n");
    CircleBufferInitialize(&ddh_recv_circle, (uintptr_t)ddh_recv_buffer, 2048);
    return 0;
}

CircleBuffer ddh_recv_circle;
u8 ddh_recv_buffer[0x800];
