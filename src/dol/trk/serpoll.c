#include "dol/trk/ds_error.h"
#include "dol/trk/nub_event.h"
#include "dol/trk.h"
#include "types.h"
#include "dolphin/os/OSError.h"

#include "dol/trk/trk_buffer.h"

u32 gTRKFramingState[6] __attribute__((aligned(8)));
void *gTRKInputPendingPtr;
extern char trk_str_dispatch_command[];
extern char trk_str_dispatch_complete[];

extern void TRKConstructEvent(TRKEvent *event, NubEventType type);
extern DSError TRKPostEvent(TRKEvent *event);
extern DSError TRKAppendBuffer_ui8(TRKBuffer *buffer, const u8 *data, int count);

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
        TRKAppendBuffer_ui8(msg_buffer, (u8 *)packet_header, 0x40);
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
    TRKEvent buffer;
    s32 result;

    result = TRKTestForPacket();
    if (result != -1) {
        TRKGetBuffer(result);
        TRKConstructEvent(&buffer, NUBEVENT_Request);
        gTRKFramingState[0] = -1;
        buffer.msgBufID = result;
        TRKPostEvent(&buffer);
    }
}

void TRKProcessInput(u32 value) {
    TRKEvent data;
    TRKConstructEvent(&data, NUBEVENT_Request);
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
