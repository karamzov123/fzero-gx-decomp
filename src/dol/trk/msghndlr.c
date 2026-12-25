#include "dol/trk/messages.h"
#include "dol/trk/nub_event.h"
#include "dol/trk/ds_error.h"
#include "dol/trk.h"
#include "types.h"
#include "msl/string.h"
#include "version.h"


#include "dol/trk/trk_buffer.h"

typedef struct TRKReplyBuffer {
    u32 length;
    u8 flag;
    u8 pad_5[3];
    u8 status;
    u8 pad_9[0x37];
} TRKReplyBuffer;

extern DSError TRKTargetAccessDefault(u32, u32, TRKBuffer *, size_t *, BOOL);
extern DSError TRKTargetAccessExtended1(u32, u32, TRKBuffer *, size_t *, BOOL);
extern DSError TRKAppendBuffer(TRKBuffer *, const void *, size_t);
extern DSError TRKAppendBuffer_ui8(TRKBuffer *, const u8 *, int);
extern DSError TRKReadBuffer(TRKBuffer *, void *, size_t);

#if VERSION == VERSION_PAL
/* The PAL SDK's debugger also reads and writes audio RAM, which needs a 32-byte aligned buffer. */
extern DSError TRKTargetAccessARAM(uintptr_t data, u32 start, u32 *length, BOOL read);
#define MEMORY_BUFFER(name) u8 name[0x820] __attribute__((aligned(32)))
#else
#define MEMORY_BUFFER(name) u8 name[0x800]
#endif

static inline s32 TRKStandardACK(TRKBuffer *buffer, u32 command, u32 replyError) {
    TRKReplyBuffer reply;

    memset(&reply, 0, sizeof(reply));
    reply.flag = command;
    reply.length = sizeof(reply);
    reply.status = replyError;
    TRKWriteUARTN(&reply, sizeof(reply));
    return 0;
}

typedef struct TRKMemoryRequest {
    u32 length;
    u8 command;
    u8 reserved[3];
    u8 options;
    u8 padding[3];
    u16 count;
    u16 reserved2;
    u32 address;
} TRKMemoryRequest;

extern void __TRK_reset(void);

static u32 trkConnected;

static inline DSError TRKSendACK(TRKBuffer *message) {
    DSError result;
    MWTRACE(1, "SendACK : Calling MessageSend\n");
    result = TRKMessageSend(message);
    MWTRACE(1, "MessageSend err : %ld\n", result);
    return result;
}

static inline void TRKReplyOK(void) {
    TRKReplyBuffer reply;

    memset(&reply, 0, sizeof(reply));
    reply.flag = TRK_MSG_REPLY_ACK;
    reply.length = sizeof(reply);
    reply.status = 0;
    TRKWriteUARTN(&reply, sizeof(reply));
}

void OutputData(const u8 *data, u32 length) {
    s32 i;

    for (i = 0; i < (s32)length; i++) {
        MWTRACE(8, "%02x ", data[i]);
        if (i % 16 == 15) {
            MWTRACE(8, "\n");
        }
    }
    MWTRACE(8, "\n");
}

s32 GetTRKConnected(void) {
    return trkConnected;
}

void SetTRKConnected(u32 connected) {
    trkConnected = connected;
}

s32 TRKDoConnect(TRKBuffer *message) {
    trkConnected = 1;
    TRKReplyOK();
    return 0;
}

s32 TRKDoDisconnect(TRKBuffer *message) {
    TRKEvent event;

    trkConnected = 0;
    TRKReplyOK();
    TRKConstructEvent(&event, NUBEVENT_Shutdown);
    TRKPostEvent(&event);
    return 0;
}

s32 TRKDoReset(TRKBuffer *message) {
    TRKReplyOK();
    __TRK_reset();
    return 0;
}

s32 TRKDoOverride(TRKBuffer *message) {
    TRKReplyOK();
    __TRK_copy_vectors();
    return 0;
}

s32 TRKDoVersions(TRKBuffer *message) {
    return 0;
}

s32 TRKDoSupportMask(TRKBuffer *message) {
    return 0;
}

s32 TRKDoReadMemory(TRKBuffer *buffer) {
    MEMORY_BUFFER(data);
    u32 transferred;
    s32 result;
    s32 replyError;
    s32 options;
    u32 length;
    u32 start;
    TRKMemoryRequest *request = (TRKMemoryRequest *)buffer->data;

    start = request->address;
    length = request->count;
    options = request->options;
    MWTRACE(1, "ReadMemory (0x%02x) : 0x%08x 0x%08x 0x%08x\n", request->command, start, length, options);

    if (options & 2) {
        return TRKStandardACK(buffer, TRK_MSG_REPLY_ACK, TRK_REPLY_UnsupportedOptionError);
    }

    transferred = length;
#if VERSION == VERSION_PAL
    if (options & 0x40) {
        result = TRKTargetAccessARAM((uintptr_t)data, start, &transferred, 1);
    } else
#endif
    {
        result = TRKTargetAccessMemory((uintptr_t)data, start, &transferred, (options & 8) == 0, 1);
    }
    TRKResetBuffer(buffer, 0);

    if (result == 0) {
        TRKReplyBuffer reply;

        memset(&reply, 0, sizeof(reply));
        reply.status = result;
        reply.length = transferred + sizeof(reply);
        reply.flag = TRK_MSG_REPLY_ACK;
        TRKAppendBuffer(buffer, &reply, sizeof(reply));
#if VERSION == VERSION_PAL
        if (options & 0x40) {
            result = TRKAppendBuffer(buffer, data + (start & 0x1F), transferred);
        } else
#endif
        {
            result = TRKAppendBuffer(buffer, data, transferred);
        }
    }

    if (result) {
        switch (result) {
        case DS_CWDSException:
            replyError = TRK_REPLY_CWDSException;
            break;
        case DS_InvalidMemory:
            replyError = TRK_REPLY_InvalidMemoryRange;
            break;
        case DS_InvalidProcessID:
            replyError = TRK_REPLY_InvalidProcessID;
            break;
        case DS_InvalidThreadID:
            replyError = TRK_REPLY_InvalidThreadID;
            break;
        case DS_OSError:
            replyError = TRK_REPLY_OSError;
            break;
        default:
            replyError = TRK_REPLY_CWDSError;
            break;
        }
        return TRKStandardACK(buffer, TRK_MSG_REPLY_ACK, replyError);
    }
    return TRKSendACK(buffer);
}

s32 TRKDoWriteMemory(TRKBuffer *buffer) {
    MEMORY_BUFFER(data);
    u32 transferred;
    s32 options;
    s32 result;
    s32 replyError;
    u32 length;
    u32 start;
    TRKMemoryRequest *request = (TRKMemoryRequest *)buffer->data;

    start = request->address;
    length = request->count;
    options = request->options;
    MWTRACE(1, "WriteMemory (0x%02x) : 0x%08x 0x%08x 0x%08x\n", request->command, start, length, options);

    if (options & 2) {
        return TRKStandardACK(buffer, TRK_MSG_REPLY_ACK, TRK_REPLY_UnsupportedOptionError);
    }

    transferred = length;
    TRKSetBufferPosition(buffer, 0x40);
#if VERSION == VERSION_PAL
    if (options & 0x40) {
        TRKReadBuffer(buffer, data + (start & 0x1F), transferred);
        result = TRKTargetAccessARAM((uintptr_t)data, start, &transferred, 0);
    } else
#endif
    {
        TRKReadBuffer(buffer, data, transferred);
        result = TRKTargetAccessMemory((uintptr_t)data, start, &transferred, (options & 8) == 0, 0);
    }
    TRKResetBuffer(buffer, 0);

    if (result == 0) {
        TRKReplyBuffer reply;

        memset(&reply, 0, sizeof(reply));
        reply.length = sizeof(reply);
        reply.flag = TRK_MSG_REPLY_ACK;
        reply.status = result;
        result = TRKAppendBuffer(buffer, &reply, sizeof(reply));
    }

    if (result) {
        switch (result) {
        case DS_CWDSException:
            replyError = TRK_REPLY_CWDSException;
            break;
        case DS_InvalidMemory:
            replyError = TRK_REPLY_InvalidMemoryRange;
            break;
        case DS_InvalidProcessID:
            replyError = TRK_REPLY_InvalidProcessID;
            break;
        case DS_InvalidThreadID:
            replyError = TRK_REPLY_InvalidThreadID;
            break;
        case DS_OSError:
            replyError = TRK_REPLY_OSError;
            break;
        default:
            replyError = TRK_REPLY_CWDSError;
            break;
        }
        return TRKStandardACK(buffer, TRK_MSG_REPLY_ACK, replyError);
    }
    return TRKSendACK(buffer);
}

s32 TRKDoReadRegisters(TRKBuffer *buffer) {
    s32 error;
    s32 replyError;
    TRKReplyBuffer reply;
    size_t access_length;
    if (*(u16 *)&buffer->data[12] > *(u16 *)&buffer->data[16]) {
        return TRKStandardACK(buffer, TRK_MSG_REPLY_ACK, TRK_REPLY_InvalidRegisterRange);
    }
    reply.flag = TRK_MSG_REPLY_ACK;
    *(u32 *)&reply = 1128;
    TRKResetBuffer(buffer, 0);
    MWTRACE(4, "DoReadRegisters : Buffer length 0x%08x\n", buffer->length);
    TRKAppendBuffer_ui8(buffer, (const u8 *)&reply, 64);
    MWTRACE(4, "DoReadRegisters : Buffer length 0x%08x\n", buffer->length);
    error = TRKTargetAccessDefault(0, 36, buffer, &access_length, 1);
    MWTRACE(4, "DoReadRegisters : Error reading  default regs 0x%08x\n", error);
    MWTRACE(4, "DoReadRegisters : Buffer length 0x%08x\n", buffer->length);
    if (!error) error = TRKTargetAccessFP(0, 33, buffer, &access_length, 1);
    MWTRACE(4, "DoReadRegisters : Error FP regs 0x%08x\n", error);
    MWTRACE(4, "DoReadRegisters : Buffer length 0x%08x\n", buffer->length);
    if (!error) error = TRKTargetAccessExtended1(0, 96, buffer, &access_length, 1);
    MWTRACE(4, "DoReadRegisters : Error extended1 regs 0x%08x\n", error);
    MWTRACE(4, "DoReadRegisters : Buffer length 0x%08x\n", buffer->length);
    if (!error) error = TRKTargetAccessExtended2(0, 31, buffer, &access_length, 1);
    MWTRACE(4, "DoReadRegisters : Error extended2 regs 0x%08x\n", error);
    MWTRACE(4, "DoReadRegisters : Buffer length 0x%08x\n", buffer->length);
    if (error) {
        switch (error) {
        case 1795: replyError = TRK_REPLY_UnsupportedOptionError; break;
        case 1793: replyError = TRK_REPLY_InvalidRegisterRange; break;
        case 1794: replyError = TRK_REPLY_CWDSException; break;
        case 1796: replyError = TRK_REPLY_InvalidProcessID; break;
        case 1797: replyError = TRK_REPLY_InvalidThreadID; break;
        case 1798: replyError = TRK_REPLY_OSError; break;
        default: replyError = TRK_REPLY_CWDSError; break;
        }
        return TRKStandardACK(buffer, TRK_MSG_REPLY_ACK, replyError);
    }
    return TRKSendACK(buffer);
}

s32 TRKDoWriteRegisters(TRKBuffer *buffer) {
    TRKBuffer *self;
    TRKReplyBuffer ack_reply;
    size_t size;
    s32 result;
    u16 first_register;
    u16 last_register;

    self = buffer;
    result = self->data[8];
    first_register = *(u16 *)&self->data[12];
    last_register = *(u16 *)&self->data[16];

    TRKSetBufferPosition(self, 0);

    if (first_register > last_register) {
        return TRKStandardACK(buffer, TRK_MSG_REPLY_ACK, TRK_REPLY_InvalidRegisterRange);
    }

    TRKSetBufferPosition(self, 0x40);

    switch (result) {
    case 0:
        result = TRKTargetAccessDefault(first_register, last_register, self, &size, 0);
        break;
    case 1:
        result = TRKTargetAccessFP(first_register, last_register, self, &size, 0);
        break;
    case 2:
        result = TRKTargetAccessExtended1(first_register, last_register, self, &size, 0);
        break;
    case 3:
        result = TRKTargetAccessExtended2(first_register, last_register, self, &size, 0);
        break;
    default:
        result = DS_UnsupportedError;
        break;
    }

    TRKResetBuffer(self, 0);

    if (result == 0) {
        memset(&ack_reply, 0, 0x40);
        ack_reply.length = 0x40;
        ack_reply.flag = TRK_MSG_REPLY_ACK;
        ack_reply.status = result;
        result = TRKAppendBuffer(self, &ack_reply, 0x40);
    }

    if (result != 0) {
        switch (result) {
        case DS_UnsupportedError:
            result = TRK_REPLY_UnsupportedOptionError;
            break;
        case DS_InvalidRegister:
            result = TRK_REPLY_InvalidRegisterRange;
            break;
        case DS_MessageBufferReadError:
            result = TRK_REPLY_PacketSizeError;
            break;
        case DS_CWDSException:
            result = TRK_REPLY_CWDSException;
            break;
        case DS_InvalidProcessID:
            result = TRK_REPLY_InvalidProcessID;
            break;
        case DS_InvalidThreadID:
            result = TRK_REPLY_InvalidThreadID;
            break;
        case DS_OSError:
            result = TRK_REPLY_OSError;
            break;
        default:
            result = TRK_REPLY_CWDSError;
            break;
        }

        return TRKStandardACK(buffer, TRK_MSG_REPLY_ACK, result);
    }

    return TRKSendACK(self);
}

/* The link drops this handler. Its trace survives between DoContinue and SendACK. */
DSError TRKDoFlushCache(TRKBuffer *message) {
    MWTRACE(1, "DoFlushCache unimplemented!!!\n");
    return 0;
}

s32 TRKDoContinue(TRKBuffer *message) {

    MWTRACE(1, "DoContinue\n");
    if (!TRKTargetStopped()) {
        return TRKStandardACK(message, TRK_MSG_REPLY_ACK, TRK_REPLY_NotStopped);
    }

    TRKStandardACK(message, TRK_MSG_REPLY_ACK, TRK_REPLY_NoError);
    return TRKTargetContinue();
}

s32 TRKDoStep(TRKBuffer *buffer) {
    u8 option;
    u8 count;
    u32 pc_or_result;
    u32 rangeStart;
    u32 rangeEnd;
    TRKSetBufferPosition(buffer, 0);
    option = buffer->data[8];
    rangeStart = *(u32 *)&buffer->data[16];
    rangeEnd = *(u32 *)&buffer->data[20];
    switch (option) {
    case 0:
    case 16:
        count = buffer->data[12];
        if (count < 1) {
            return TRKStandardACK(buffer, TRK_MSG_REPLY_ACK, TRK_REPLY_ParameterError);
        }
        break;
    case 1:
    case 17:
        pc_or_result = TRKTargetGetPC();
        if (pc_or_result < rangeStart || pc_or_result > rangeEnd) {
            return TRKStandardACK(buffer, TRK_MSG_REPLY_ACK, TRK_REPLY_ParameterError);
        }
        break;
    default:
        return TRKStandardACK(buffer, TRK_MSG_REPLY_ACK, TRK_REPLY_UnsupportedOptionError);
    }
    if (!TRKTargetStopped()) {
        return TRKStandardACK(buffer, TRK_MSG_REPLY_ACK, TRK_REPLY_NotStopped);
    }
    TRKStandardACK(buffer, TRK_MSG_REPLY_ACK, TRK_REPLY_NoError);
    pc_or_result = 0;
    switch (option) {
    case 0:
    case 16:
        pc_or_result = TRKTargetSingleStep(count, option == 16);
        break;
    case 1:
    case 17:
        pc_or_result = TRKTargetStepOutOfRange(rangeStart, rangeEnd, option == 17);
        break;
    }
    return pc_or_result;
}

s32 TRKDoStop(TRKBuffer *message) {
    s32 type;

    type = TRKTargetStop();
    switch (type) {
    case 0:
        type = TRK_REPLY_NoError;
        break;
    case DS_InvalidProcessID:
        type = TRK_REPLY_InvalidProcessID;
        break;
    case DS_InvalidThreadID:
        type = TRK_REPLY_InvalidThreadID;
        break;
    case DS_OSError:
        type = TRK_REPLY_OSError;
        break;
    default:
        type = TRK_REPLY_Error;
        break;
    }

    TRKStandardACK(message, TRK_MSG_REPLY_ACK, type);
    return 0;
}

DSError TRKDoSetOption(TRKBuffer *message) {
    TRKReplyBuffer reply;
    u8 enable = message->data[0x0C];

    if (message->data[0x08] == 1) {
        usr_puts_serial("\nMetroTRK Option : SerialIO - ");
        if (enable) {
            usr_puts_serial("Enable\n");
        } else {
            usr_puts_serial("Disable\n");
        }
        SetUseSerialIO(enable);
    }
    memset(&reply, 0, sizeof(reply));
    reply.flag = TRK_MSG_REPLY_ACK;
    reply.length = sizeof(reply);
    reply.status = 0;
    TRKWriteUARTN(&reply, sizeof(reply));
    return 0;
}
