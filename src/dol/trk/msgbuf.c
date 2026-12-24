/* Built with -use_lmw_stmw on (MetroTRK's library setting, on every C unit in src/dol/trk). */
#include "dol/trk_memory.h"

enum {
    DS_NoError = 0x0,
    DS_StepError = 0x1,
    DS_ParameterError = 0x2,
    DS_EventQueueFull = 0x100,
    DS_NoMessageBufferAvailable = 0x300,
    DS_MessageBufferOverflow = 0x301,
    DS_MessageBufferReadError = 0x302,
    DS_DispatchError = 0x500,
    DS_InvalidMemory = 0x700,
    DS_InvalidRegister = 0x701,
    DS_CWDSException = 0x702,
    DS_UnsupportedError = 0x703,
    DS_InvalidProcessID = 0x704,
    DS_InvalidThreadID = 0x705,
    DS_OSError = 0x706,
    DS_Error800 = 0x800,
};

typedef int DSError;

typedef struct TRKBuffer {
    u32 mutex;
    BOOL isInUse;
    u32 length;
    u32 position;
    u8 data[(0x800 + 0x80)];
} TRKBuffer;

extern BOOL gTRKBigEndian;
TRKBuffer gTRKMsgBufs[3] __attribute__((aligned(8)));
const char trk_str_no_buffer_available[29] = "ERROR : No buffer available\n";
extern u32 lbl_80095678[];
extern void MWTRACE(u32 level, ...);
extern s32 TRKWriteUARTN(const void *data, u32 size);
extern int TRKReleaseMutex(void *);
extern int TRKAcquireMutex(void *);
extern void usr_puts_serial(const char *);

DSError TRKReadBuffer(TRKBuffer *msg, void *data, size_t length);
DSError TRKAppendBuffer(TRKBuffer *msg, const void *data, size_t length);

s32 TRKMessageSend(TRKBuffer *buffer);

static inline DSError TRKReadBuffer_inline(TRKBuffer *msg, void *data, size_t length) {
    DSError error = DS_NoError;
    unsigned int bytesLeft;
    if (length == 0) {
        return DS_NoError;
    }
    bytesLeft = msg->length - msg->position;
    if (length > bytesLeft) {
        error = DS_MessageBufferReadError;
        length = bytesLeft;
    }
    TRK_memcpy(data, msg->data + msg->position, length);
    msg->position += length;
    return error;
}

static inline DSError TRKReadBuffer1_ui32(TRKBuffer *buffer, u32 *data) {
    DSError err;
    u8 *bigEndianData;
    u8 *byteData;
    u8 swapBuffer[sizeof(data)];
    if (gTRKBigEndian) {
        bigEndianData = (u8 *)data;
    } else {
        bigEndianData = swapBuffer;
    }
    err = TRKReadBuffer_inline(buffer, (void *)bigEndianData, sizeof(*data));
    if (!gTRKBigEndian && err == DS_NoError) {
        byteData = (u8 *)data;
        byteData[0] = bigEndianData[3];
        byteData[1] = bigEndianData[2];
        byteData[2] = bigEndianData[1];
        byteData[3] = bigEndianData[0];
    }
    return err;
}

DSError TRKReadBuffer_ui32(TRKBuffer *buffer, u32 *data, int count) {
    DSError err;
    s32 i;
    for (i = 0, err = DS_NoError; err == DS_NoError && i < count; i++) {
        err = TRKReadBuffer1_ui32(buffer, &(data[i]));
    }
    return err;
}

static inline DSError TRKReadBuffer1_ui8(TRKBuffer *buffer, u8 *data) {
    return TRKReadBuffer_inline(buffer, (void *)data, 1);
}

DSError TRKReadBuffer_ui8(TRKBuffer *buffer, u8 *data, int count) {
    DSError err;
    int i;
    for (i = 0, err = DS_NoError; err == DS_NoError && i < count; i++) {
        err = TRKReadBuffer1_ui8(buffer, &(data[i]));
    }
    return err;
}

DSError TRKReadBuffer1_ui64(TRKBuffer *buffer, u64 *data) {
    DSError err;
    u8 *bigEndianData;
    u8 *byteData;
    u8 swapBuffer[sizeof(data)];
    if (gTRKBigEndian) {
        bigEndianData = (u8 *)data;
    } else {
        bigEndianData = swapBuffer;
    }
    err = TRKReadBuffer_inline(buffer, (void *)bigEndianData, sizeof(*data));
    if (!gTRKBigEndian && err == 0) {
        byteData = (u8 *)data;
        byteData[0] = bigEndianData[7];
        byteData[1] = bigEndianData[6];
        byteData[2] = bigEndianData[5];
        byteData[3] = bigEndianData[4];
        byteData[4] = bigEndianData[3];
        byteData[5] = bigEndianData[2];
        byteData[6] = bigEndianData[1];
        byteData[7] = bigEndianData[0];
    }
    return err;
}

static inline DSError TRKAppendBuffer_inline(TRKBuffer *msg, const void *data, size_t length) {
    DSError error = DS_NoError;
    u32 bytesLeft;
    if (length == 0) {
        return DS_NoError;
    }
    bytesLeft = 0x880 - msg->position;
    if (bytesLeft < length) {
        error = DS_MessageBufferOverflow;
        length = bytesLeft;
    }
    if (length == 1) {
        msg->data[msg->position] = ((u8 *)data)[0];
    } else {
        TRK_memcpy(msg->data + msg->position, data, length);
    }
    msg->position += length;
    msg->length = msg->position;
    return error;
}

static inline DSError TRKAppendBuffer1_ui32(TRKBuffer *buffer, const u32 data) {
    u8 *bigEndianData;
    u8 *byteData;
    u8 swapBuffer[sizeof(data)];
    if (gTRKBigEndian) {
        bigEndianData = (u8 *)&data;
    } else {
        byteData = (u8 *)&data;
        bigEndianData = swapBuffer;
        bigEndianData[0] = byteData[3];
        bigEndianData[1] = byteData[2];
        bigEndianData[2] = byteData[1];
        bigEndianData[3] = byteData[0];
    }
    return TRKAppendBuffer_inline(buffer, (const void *)bigEndianData, sizeof(data));
}

DSError TRKAppendBuffer_ui32(TRKBuffer *buffer, const u32 *data, int count) {
    DSError err;
    int i;
    for (i = 0, err = DS_NoError; err == DS_NoError && i < count; i++) {
        err = TRKAppendBuffer1_ui32(buffer, data[i]);
    }
    return err;
}

static inline DSError TRKAppendBuffer1_ui8(TRKBuffer *buffer, const u8 data) {
    if (buffer->position >= (0x800 + 0x80)) {
        return DS_MessageBufferOverflow;
    }
    buffer->data[buffer->position++] = data;
    buffer->length++;
    return DS_NoError;
}

DSError TRKAppendBuffer_ui8(TRKBuffer *buffer, const u8 *data, int count) {
    DSError err;
    int i;
    for (i = 0, err = DS_NoError; err == DS_NoError && i < count; i++) {
        err = TRKAppendBuffer1_ui8(buffer, data[i]);
    }
    return err;
}

DSError TRKAppendBuffer1_ui64(TRKBuffer *buffer, const u64 data) {
    u8 *bigEndianData;
    u8 *byteData;
    u8 swapBuffer[sizeof(data)];
    if (gTRKBigEndian) {
        bigEndianData = (u8 *)&data;
    } else {
        byteData = (u8 *)&data;
        bigEndianData = swapBuffer;
        bigEndianData[0] = byteData[7];
        bigEndianData[1] = byteData[6];
        bigEndianData[2] = byteData[5];
        bigEndianData[3] = byteData[4];
        bigEndianData[4] = byteData[3];
        bigEndianData[5] = byteData[2];
        bigEndianData[6] = byteData[1];
        bigEndianData[7] = byteData[0];
    }
    return TRKAppendBuffer_inline(buffer, (const void *)bigEndianData, sizeof(data));
}

DSError TRKReadBuffer(TRKBuffer *msg, void *data, size_t length) {
    DSError error = DS_NoError;
    unsigned int bytesLeft;
    if (length == 0) {
        return DS_NoError;
    }
    bytesLeft = msg->length - msg->position;
    if (length > bytesLeft) {
        error = DS_MessageBufferReadError;
        length = bytesLeft;
    }
    TRK_memcpy(data, msg->data + msg->position, length);
    msg->position += length;
    return error;
}

DSError TRKAppendBuffer(TRKBuffer *msg, const void *data, size_t length) {
    DSError error = DS_NoError;
    u32 bytesLeft;
    if (length == 0) {
        return DS_NoError;
    }
    bytesLeft = 0x880 - msg->position;
    if (bytesLeft < length) {
        error = DS_MessageBufferOverflow;
        length = bytesLeft;
    }
    if (length == 1) {
        msg->data[msg->position] = ((u8 *)data)[0];
    } else {
        TRK_memcpy(msg->data + msg->position, data, length);
    }
    msg->position += length;
    msg->length = msg->position;
    return error;
}

s32 TRKSetBufferPosition(TRKBuffer *buffer, u32 position) {
    s32 error;
    error = 0;
    if (position > 2176) {
        error = 769;
    } else {
        buffer->position = position;
        if (position > buffer->length) {
            buffer->length = position;
        }
    }
    return error;
}

uintptr_t TRKResetBuffer(TRKBuffer *buffer, u32 keepData) {
    buffer->length = 0;
    buffer->position = 0;
    if ((s32)keepData == 0) {
        return (uintptr_t)TRK_memset(buffer->data, 0, sizeof(buffer->data));
    }
    return (uintptr_t)buffer;
}

uintptr_t TRKReleaseBuffer(u32 index) {
    uintptr_t scratch_word;
    s32 offset;
    u32 acquire_result, release_result;
    scratch_word = index;
    if ((s32)index != -1) {
        if ((intptr_t)scratch_word >= 0) {
            if ((intptr_t)scratch_word < 3) {
                offset = (scratch_word * 2192);
                scratch_word = (uintptr_t)((u8 *)&gTRKMsgBufs + offset);
                acquire_result = TRKAcquireMutex((void *)scratch_word);
                scratch_word = acquire_result;
                scratch_word = (uintptr_t)((u8 *)&gTRKMsgBufs + offset);
                *(u32 *)((u8 *)((u8 *)&gTRKMsgBufs + offset) + 4) = 0;
                release_result = TRKReleaseMutex((void *)scratch_word);
                scratch_word = release_result;
            }
        }
    }
    return scratch_word;
}

void *TRKGetBuffer(s32 index) {
    void *buffer;

    buffer = 0;
    if (index >= 0 && index < 3) {
        buffer = (void *)((u8 *)&gTRKMsgBufs + index * 0x890);
    }
    return buffer;
}

int TRKGetFreeBuffer(int *id, TRKBuffer **buffer) {
    TRKBuffer *candidate;
    s32 error;
    s32 i;

    *buffer = 0;
    error = 0x300;
    i = 0;
    while (i < 3) {
        candidate = 0;
        if (i >= 0 && i < 3) {
            candidate = (TRKBuffer *)((u8 *)&gTRKMsgBufs + i * 0x890);
        }
        TRKAcquireMutex((void *)candidate);
        if (candidate->isInUse == 0) {
            candidate->length = 0;
            error = 0;
            candidate->position = 0;
            candidate->isInUse = 1;
            *buffer = candidate;
            *id = i;
            i = 3;
        }
        TRKReleaseMutex((void *)candidate);
        i++;
    }
    if (error == 0x300) {
        usr_puts_serial(trk_str_no_buffer_available);
    }
    return error;
}

extern int TRKInitializeMutex(void *mutex);

static inline void TRKSetBufferUsed(TRKBuffer *msg, BOOL state) { msg->isInUse = state; }

DSError TRKInitializeMessageBuffers(void) {
    int i;
    for (i = 0; i < 3; i++) {
        TRKInitializeMutex(&gTRKMsgBufs[i]);
        TRKAcquireMutex(&gTRKMsgBufs[i]);
        TRKSetBufferUsed(&gTRKMsgBufs[i], 0);
        TRKReleaseMutex(&gTRKMsgBufs[i]);
    }
    return 0;
}
