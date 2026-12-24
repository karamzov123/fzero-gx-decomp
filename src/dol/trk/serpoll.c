#include "types.h"
#include "dolphin/os/OSError.h"

typedef struct TRKBuffer {
    u32 mutex;
    BOOL isInUse;
    u32 length;
    u32 position;
    u8 data[(0x800 + 0x80)];
} TRKBuffer;

typedef struct InitData {
    u32 eventType;
    u32 eventID;
    s32 msgBufID;
} InitData;

extern TRKBuffer gTRKMsgBufs[3];
u32 gTRKFramingState[6] __attribute__((aligned(8)));
void *gTRKInputPendingPtr;
extern char trk_str_dispatch_command[];
extern char trk_str_dispatch_complete[];

extern void MWTRACE(u32, ...);
extern void TRKConstructEvent(void *event, u32 type);
extern void TRKPostEvent(InitData *data);
extern void *TRKGetBuffer(s32 index);
extern s32 TRKPollUART(void);
extern int TRKGetFreeBuffer(int *id, TRKBuffer **buffer);
extern s32 TRKSetBufferPosition(void *value, u32 position);
extern s32 TRKReadUARTN(void *data, u32 size);
extern s32 TRKAppendBuffer_ui8(void *buffer, const void *data, u32 length);
extern uintptr_t TRKReleaseBuffer(u32 index);
extern u32 GetTRKConnected(void);
extern void SetTRKConnected(u32);
extern s32 TRKDoConnect(void);
extern s32 TRKDoDisconnect(void);
extern int TRKDoReset(void);
extern int TRKDoOverride(void);
extern int TRKDoVersions(void);
extern int TRKDoSupportMask(void);
extern s32 TRKDoReadMemory(TRKBuffer *);
extern s32 TRKDoWriteMemory(TRKBuffer *);
extern s32 TRKDoReadRegisters(TRKBuffer *);
extern s32 TRKDoWriteRegisters(TRKBuffer *);
extern s32 TRKDoContinue(void);
extern s32 TRKDoStep(TRKBuffer *);
extern s32 TRKDoStop(void);
extern u32 TRKDoSetOption(void *message);

s32 TRKTestForPacket(void);

static inline void TRKSetBufferUsed(TRKBuffer *msg, BOOL state);

s32 TRKTestForPacket(void) {
    u8 body_bytes[0x888];
    s32 packet_header[0x10];
    int buffer_id;
    s32 diff;
    TRKBuffer *msg_buffer;
    s32 result;

    if (TRKPollUART() <= 0) {
        return -1;
    }
    result = TRKGetFreeBuffer(&buffer_id, &msg_buffer);
    MWTRACE(4, "TestForPacket : FreeBuffer is  %ld\n", result);
    TRKSetBufferPosition(msg_buffer, 0);
    if (TRKReadUARTN(packet_header, 0x40) == 0) {
        TRKAppendBuffer_ui8(msg_buffer, packet_header, 0x40);
        result = buffer_id;
        if ((diff = packet_header[0] - 0x40) > 0) {
            MWTRACE(1, "Reading payload %ld bytes\n", diff);
            if (TRKReadUARTN(body_bytes, packet_header[0] - 0x40) == 0) {
                TRKAppendBuffer_ui8(msg_buffer, body_bytes, packet_header[0]);
            } else {
                MWTRACE(8, "TestForPacket : Invalid size of packet hdr.size\n");
                TRKReleaseBuffer(result);
                result = -1;
            }
        }
    } else {
        MWTRACE(8, "TestForPacket : Invalid size of packet\n");
        TRKReleaseBuffer(result);
        result = -1;
    }
    MWTRACE(1, "TestForPacket returning %ld\n", result);
    return result;
}

void TRKGetInput(void) {
    InitData buffer;
    s32 result;

    result = TRKTestForPacket();
    if (result != -1) {
        TRKGetBuffer(result);
        TRKConstructEvent(&buffer, 2);
        gTRKFramingState[0] = -1;
        buffer.msgBufID = result;
        TRKPostEvent(&buffer);
    }
}

void TRKProcessInput(u32 value) {
    InitData data;
    TRKConstructEvent(&data, 2);
    data.msgBufID = value;
    gTRKFramingState[0] = (u32)-1;
    TRKPostEvent(&data);
}

s32 TRKInitializeSerialHandler(void) {
    gTRKFramingState[0] = (u32)-1;
    gTRKFramingState[2] = 0;
    gTRKFramingState[3] = 0;

    MWTRACE(1, "TRK_Packet_Header \t    %ld bytes\n", 64);
    MWTRACE(1, "TRK_CMD_ReadMemory     %ld bytes\n", 64);
    MWTRACE(1, "TRK_CMD_WriteMemory    %ld bytes\n", 64);
    MWTRACE(1, "TRK_CMD_Connect \t    %ld bytes\n", 64);
    MWTRACE(1, "TRK_CMD_ReplyAck\t    %ld bytes\n", 64);
    MWTRACE(1, "TRK_CMD_ReadRegisters\t%ld bytes\n", 64);
    return 0;
}

int TRKTerminateSerialHandler(void) {
    return 0;
}
void usr_put_initialize(void);
s32 usr_puts_serial(const char *str);
s32 TRKDispatchMessage(TRKBuffer *buffer);
