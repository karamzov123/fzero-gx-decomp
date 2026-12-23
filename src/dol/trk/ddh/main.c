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

extern BOOL EXI2_Init(u8 **flag, void (*callback)(s32));
extern void EXI2_EnableInterrupts(void);
extern s32 EXI2_Poll(void);
extern s32 EXI2_ReadN(void *data, s32 size);
extern s32 EXI2_WriteN(u8 *dst, s32 size);
extern void EXI2_Reserve(void);
extern void EXI2_Unreserve(void);

s32 lbl_801A6E08 __attribute__((aligned(8)));
extern u8 lbl_801A5658[0x800];
extern CircleBuffer lbl_801A5E58;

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
        CircleBufferWriteBytes(&lbl_801A5E58, data, value);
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

    if (!lbl_801A6E08) {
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

s32 ddh_cc_read(uintptr_t arg0, s32 arg1) {
    u8 buffer[0x800];
    s32 len;
    u32 result;
    u32 chunk;

    len = arg1;
    result = 0;
    if (lbl_801A6E08 == 0) {
        return -10001;
    }

    MWTRACE(1, "Expected packet size : 0x%08x (%ld)\n", len, len);
    while (CBGetBytesAvailableForRead(&lbl_801A5E58) < len) {
        result = 0;
        chunk = EXI2_Poll();
        if (chunk != 0) {
            result = EXI2_ReadN(buffer, chunk);
            if (result == 0) {
                CircleBufferWriteBytes(&lbl_801A5E58, buffer, chunk);
            }
        }
    }

    if (result == 0) {
        CircleBufferReadBytes(&lbl_801A5E58, arg0, arg1);
    } else {
        MWTRACE(8, "cc_read : error reading bytes from EXI2 %ld\n", result);
    }
    return result;
}

int ddh_cc_close(void) {
    return 0;
}

s32 ddh_cc_open(u32 arg0) {
    u32 v0;
    v0 = arg0;
    if ((s32)lbl_801A6E08 != 0) {
        v0 = -10005;
        return v0;
    }
    v0 = 0;
    lbl_801A6E08 = 1;
    return v0;
}

int ddh_cc_shutdown(void) {
    return 0;
}

s32 ddh_cc_initialize(u32 arg0, u32 arg1) {
    MWTRACE(1, "CALLING EXI2_Init\n");
    EXI2_Init((void *)arg0, (void *)arg1);
    MWTRACE(1, "DONE CALLING EXI2_Init\n");
    CircleBufferInitialize(&lbl_801A5E58, (uintptr_t)lbl_801A5658, 2048);
    return 0;
}

CircleBuffer lbl_801A5E58;
u8 lbl_801A5658[0x800];
