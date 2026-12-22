#include "types.h"
#include "dolphin/os/OSError.h"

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

typedef struct InitData {
    u32 unk0;
    u32 unk4;
    s32 unk8;
} InitData;

enum {
    kDSConnect = 0x01,
    kDSDisconnect = 0x02,
    kDSReset = 0x03,
    kDSVersions = 0x04,
    kDSSupportMask = 0x05,
    kDSOverride = 0x07,
    kDSReadMemory = 0x10,
    kDSWriteMemory = 0x11,
    kDSReadRegisters = 0x12,
    kDSWriteRegisters = 0x13,
    kDSSetOption = 0x17,
    kDSContinue = 0x18,
    kDSStep = 0x19,
    kDSStop = 0x1A
};

extern TRKBuffer lbl_801A36E8[3];
u32 lbl_801A5098[6] __attribute__((aligned(8)));
void *gTRKInputPendingPtr;
extern char lbl_80095850[];
extern char lbl_8009586C[];

extern DSError TRKInitializeMutex(void *);
extern DSError TRKAcquireMutex(void *);
extern DSError TRKReleaseMutex(void *);
extern void MWTRACE(u32, ...);
extern void TRKConstructEvent(InitData *data, int value);
extern void TRKPostEvent(InitData *data);
extern void *TRKGetBuffer(s32 index);
extern s32 TRKPollUART(void);
extern s32 TRKGetFreeBuffer(u32 *out_a, u32 *out_b);
extern s32 TRKSetBufferPosition(void *value, u32 arg1);
extern s32 TRKReadUARTN(void *dst, u32 size);
extern s32 TRKAppendBuffer_ui8(void *buffer, const void *data, u32 length);
extern void TRKReleaseBuffer(void *value);
extern u32 GetTRKConnected(void);
extern void SetTRKConnected(u32);
extern s32 TRKDoConnect(TRKBuffer *);
extern s32 TRKDoDisconnect(TRKBuffer *);
extern s32 TRKDoReset(TRKBuffer *);
extern s32 TRKDoOverride(TRKBuffer *);
extern s32 TRKDoVersions(TRKBuffer *);
extern s32 TRKDoSupportMask(TRKBuffer *);
extern s32 TRKDoReadMemory(TRKBuffer *);
extern s32 TRKDoWriteMemory(TRKBuffer *);
extern s32 TRKDoReadRegisters(TRKBuffer *);
extern s32 TRKDoWriteRegisters(TRKBuffer *);
extern s32 TRKDoContinue(TRKBuffer *);
extern s32 TRKDoStep(TRKBuffer *);
extern s32 TRKDoStop(TRKBuffer *);
extern s32 TRKDoSetOption(TRKBuffer *);

s32 TRKTestForPacket(void);

static inline void TRKSetBufferUsed(TRKBuffer *msg, BOOL state);
DSError TRKInitializeMessageBuffers(void);

int TRKTerminateSerialHandler(void) {
    return 0;
}

s32 TRKInitializeSerialHandler(void) {
    lbl_801A5098[0] = (u32)-1;
    lbl_801A5098[2] = 0;
    lbl_801A5098[3] = 0;

    MWTRACE(1, "TRK_Packet_Header \t    %ld bytes\n", 64);
    MWTRACE(1, "TRK_CMD_ReadMemory     %ld bytes\n", 64);
    MWTRACE(1, "TRK_CMD_WriteMemory    %ld bytes\n", 64);
    MWTRACE(1, "TRK_CMD_Connect \t    %ld bytes\n", 64);
    MWTRACE(1, "TRK_CMD_ReplyAck\t    %ld bytes\n", 64);
    MWTRACE(1, "TRK_CMD_ReadRegisters\t%ld bytes\n", 64);
    return 0;
}

void TRKProcessInput(u32 value) {
    InitData data;
    TRKConstructEvent(&data, 2);
    data.unk8 = value;
    lbl_801A5098[0] = (u32)-1;
    TRKPostEvent(&data);
}

void TRKGetInput(void) {
    InitData buffer;
    s32 result;

    result = TRKTestForPacket();
    if (result != -1) {
        TRKGetBuffer(result);
        TRKConstructEvent(&buffer, 2);
        lbl_801A5098[0] = -1;
        buffer.unk8 = result;
        TRKPostEvent(&buffer);
    }
}

s32 TRKTestForPacket(void) {
    u8 local_50[0x888];
    s32 local_10[0x10];
    u32 local_C;
    s32 diff;
    u32 local_8;
    s32 result;

    if (TRKPollUART() <= 0) {
        return -1;
    }
    result = TRKGetFreeBuffer(&local_C, &local_8);
    MWTRACE(4, "TestForPacket : FreeBuffer is  %ld\n", result);
    TRKSetBufferPosition((void *)local_8, 0);
    if (TRKReadUARTN(local_10, 0x40) == 0) {
        TRKAppendBuffer_ui8((void *)local_8, local_10, 0x40);
        result = local_C;
        if ((diff = local_10[0] - 0x40) > 0) {
            MWTRACE(1, "Reading payload %ld bytes\n", diff);
            if (TRKReadUARTN(local_50, local_10[0] - 0x40) == 0) {
                TRKAppendBuffer_ui8((void *)local_8, local_50, local_10[0]);
            } else {
                MWTRACE(8, "TestForPacket : Invalid size of packet hdr.size\n");
                TRKReleaseBuffer((void *)result);
                result = -1;
            }
        }
    } else {
        MWTRACE(8, "TestForPacket : Invalid size of packet\n");
        TRKReleaseBuffer((void *)result);
        result = -1;
    }
    MWTRACE(1, "TestForPacket returning %ld\n", result);
    return result;
}
void usr_put_initialize(void);
s32 usr_puts_serial(const char *arg0);
s32 TRKDispatchMessage(TRKBuffer *arg0);
