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

extern void DBClose(void);
extern void DBOpen(void);
extern s32 DBWrite(void *, s32);
extern s32 DBRead(void *buf, u32 count);
extern s32 DBQueryData(void);
extern u32 DBInitInterrupts(void);
extern void DBInitComm(u32 *input_pending, u32 callback);

s32 gdev_cc_initialized __attribute__((aligned(16)));
extern u8 gdev_recv_buffer[0x500];
extern CircleBuffer gdev_recv_circle;

s32 gdev_cc_initinterrupts(void) {
    DBInitInterrupts();
    return 0;
}

s32 gdev_cc_peek(void) {
    u8 buf[0x500];
    s32 value;

    value = DBQueryData();
    if (value <= 0) {
        return 0;
    }
    if (DBRead(buf, value) == 0) {
        CircleBufferWriteBytes(&gdev_recv_circle, buf, value);
    } else {
        return -0x2719;
    }
    return value;
}

s32 gdev_cc_post_stop(void) {
    DBOpen();
    return 0;
}

s32 gdev_cc_pre_continue(void) {
    DBClose();
    return 0;
}

u32 gdev_cc_write(void *buffer, s32 size) {
    s32 current_size = size;
    void *current_buffer = buffer;

    if (0 == gdev_cc_initialized) {
        MWTRACE(8, "cc not initialized\n");
        return -10001;
    }

    MWTRACE(8, "cc_write : Output data 0x%08x %ld bytes\n", buffer, size);
    while (current_size > 0) {
        MWTRACE(1, "cc_write sending %ld bytes\n", current_size);
        {
            s32 written = DBWrite(current_buffer, current_size);
            if (written == 0) {
                break;
            }
            current_buffer = ((written) + ((u8 *)current_buffer));
            current_size -= written;
        }
    }
    return 0;
}

s32 gdev_cc_read(uintptr_t data, int size) {
    u8 buffer[0x500];
    int original_size;
    u32 result;
    int expected_size;
    s32 polled_size;

    result = 0;
    if (gdev_cc_initialized == 0) {
        return -10001;
    }
    MWTRACE(1, "Expected packet size : 0x%08x (%ld)\n", size, size);
    original_size = size;
    expected_size = size;
    while (CBGetBytesAvailableForRead(&gdev_recv_circle) < expected_size) {
        result = 0;
        polled_size = DBQueryData();
        if (polled_size != 0) {
            result = DBRead(buffer, expected_size);
            if (result == 0) {
                CircleBufferWriteBytes(&gdev_recv_circle, buffer, polled_size);
            }
        }
    }
    if (result == 0) {
        CircleBufferReadBytes(&gdev_recv_circle, data, original_size);
    } else {
        MWTRACE(8, "cc_read : error reading bytes from EXI2 %ld\n", result);
    }
    return result;
}

int gdev_cc_close(void) {
    return 0;
}

s32 gdev_cc_open(u32 overwritten_value) {
    u32 result;
    result = overwritten_value;
    if ((s32)gdev_cc_initialized != 0) {
        result = -10005;
        return result;
    }
    result = 0;
    gdev_cc_initialized = 1;
    return result;
}

int gdev_cc_shutdown(void) {
    return 0;
}

s32 gdev_cc_initialize(u32 inputPendingPtr, u32 callback) {
    MWTRACE(1, "CALLING EXI2_Init\n");
    DBInitComm((void *)inputPendingPtr, callback);
    MWTRACE(1, "DONE CALLING EXI2_Init\n");
    CircleBufferInitialize(&gdev_recv_circle, (uintptr_t)gdev_recv_buffer, 1280);
    return 0;
}

CircleBuffer gdev_recv_circle;
u8 gdev_recv_buffer[0x500];
