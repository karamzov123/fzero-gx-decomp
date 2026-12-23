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

extern void MWTRACE(u32 arg0, ...);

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
extern void DBInitComm(u32 *arg0, u32 arg1);

s32 lbl_801A6E10 __attribute__((aligned(16)));
extern u8 lbl_801A5E78[0x500];
extern CircleBuffer lbl_801A6378;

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
        CircleBufferWriteBytes(&lbl_801A6378, buf, value);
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

    if (0 == lbl_801A6E10) {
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
    if (lbl_801A6E10 == 0) {
        return -10001;
    }
    MWTRACE(1, "Expected packet size : 0x%08x (%ld)\n", size, size);
    original_size = size;
    expected_size = size;
    while (CBGetBytesAvailableForRead(&lbl_801A6378) < expected_size) {
        result = 0;
        polled_size = DBQueryData();
        if (polled_size != 0) {
            result = DBRead(buffer, expected_size);
            if (result == 0) {
                CircleBufferWriteBytes(&lbl_801A6378, buffer, polled_size);
            }
        }
    }
    if (result == 0) {
        CircleBufferReadBytes(&lbl_801A6378, data, original_size);
    } else {
        MWTRACE(8, "cc_read : error reading bytes from EXI2 %ld\n", result);
    }
    return result;
}

int gdev_cc_close(void) {
    return 0;
}

s32 gdev_cc_open(u32 arg0) {
    u32 v0;
    v0 = arg0;
    if ((s32)lbl_801A6E10 != 0) {
        v0 = -10005;
        return v0;
    }
    v0 = 0;
    lbl_801A6E10 = 1;
    return v0;
}

int gdev_cc_shutdown(void) {
    return 0;
}

s32 gdev_cc_initialize(u32 arg0, u32 arg1) {
    MWTRACE(1, "CALLING EXI2_Init\n");
    DBInitComm((void *)arg0, arg1);
    MWTRACE(1, "DONE CALLING EXI2_Init\n");
    CircleBufferInitialize(&lbl_801A6378, (uintptr_t)lbl_801A5E78, 1280);
    return 0;
}

CircleBuffer lbl_801A6378;
u8 lbl_801A5E78[0x500];
