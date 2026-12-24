/* Built with -use_lmw_stmw on (MetroTRK's library setting, on every C unit in src/dol/trk). */
#include "types.h"
#include "msl/string.h"
#include "version.h"

typedef int DSError;

typedef struct TRKBuffer {
    u32 mutex;
    BOOL isInUse;
    u32 length;
    u32 position;
    u8 data[0x880];
} TRKBuffer;

typedef struct TRKReplyBuffer {
    u32 length;
    u8 flag;
    u8 pad_5[3];
    u8 status;
    u8 pad_9[0x37];
} TRKReplyBuffer;

extern s32 TRKTargetStop(void);
extern s32 TRKWriteUARTN(const void *data, u32 size);
extern s32 TRKSetBufferPosition(TRKBuffer *, u32);
extern uintptr_t TRKResetBuffer(TRKBuffer *, u32);
extern s32 TRKMessageSend(TRKBuffer *);
extern s32 TRKTargetStopped(void);
extern s32 TRKTargetContinue(void);
extern u32 TRKTargetGetPC(void);
extern s32 TRKTargetSingleStep(u32, u32);
extern s32 TRKTargetStepOutOfRange(u32, u32, u32);
extern DSError TRKTargetAccessDefault(u32, u32, TRKBuffer *, size_t *, BOOL);
extern DSError TRKTargetAccessExtended1(u32, u32, TRKBuffer *, size_t *, BOOL);
extern s32 TRKTargetAccessFP(u32 buffer, u32 lastRegister, TRKBuffer *message, size_t *registersLengthPtr, s32 read);
extern s32 TRKTargetAccessExtended2(u32 firstRegister, u32 lastRegister, TRKBuffer *buffer, size_t *bytesReadOrWritten, BOOL readRegisters);
extern DSError TRKAppendBuffer(TRKBuffer *, const void *, size_t);
extern DSError TRKAppendBuffer_ui8(TRKBuffer *, const u8 *, int);
extern DSError TRKReadBuffer(TRKBuffer *, void *, size_t);
extern s32 TRKTargetAccessMemory(uintptr_t buffer, u32 lastRegister, u32 *message, u32 registersLengthPtr, s32 read);
extern void MWTRACE(u32, ...);
extern s32 usr_puts_serial(const char *message);
extern void SetUseSerialIO(u32 serialIO);

#if VERSION == VERSION_PAL
/* The PAL SDK's debugger also reads and writes audio RAM, which needs a 32-byte aligned buffer. */
extern DSError TRKTargetAccessARAM(uintptr_t data, u32 start, u32 *length, BOOL read);
#define MEMORY_BUFFER(name) u8 name[0x820] __attribute__((aligned(32)))
#else
#define MEMORY_BUFFER(name) u8 name[0x800]
#endif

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
    reply.flag = 0x80;
    reply.length = sizeof(reply);
    reply.status = 0;
    TRKWriteUARTN(&reply, sizeof(reply));
    return 0;
}

s32 TRKDoStop(TRKBuffer *message) {
    TRKReplyBuffer buffer;
    s32 type;

    type = TRKTargetStop();
    switch (type) {
    case 0:
        type = 0;
        break;
    case 0x704:
        type = 0x21;
        break;
    case 0x705:
        type = 0x22;
        break;
    case 0x706:
        type = 0x20;
        break;
    default:
        type = 1;
        break;
    }

    memset(&buffer, 0, 0x40);
    buffer.flag = 0x80;
    buffer.length = 0x40;
    buffer.status = type;
    TRKWriteUARTN(&buffer, 0x40);
    return 0;
}

s32 TRKDoStep(TRKBuffer *buffer) {
    u8 option;
    u8 count;
    u32 pc_or_result;
    u32 rangeStart;
    u32 rangeEnd;
    struct { u8 a[64]; } countReply;
    struct { u8 a[64]; } rangeReply;
    struct { u8 a[64]; } optionReply;
    struct { u8 a[64]; } runningReply;
    struct { u8 a[64]; } ackReply;
    TRKSetBufferPosition(buffer, 0);
    option = buffer->data[8];
    rangeStart = *(u32 *)((u8 *)buffer + 32);
    rangeEnd = *(u32 *)((u8 *)buffer + 36);
    switch (option) {
    case 0:
    case 16:
        count = buffer->data[12];
        if (count < 1) {
            memset(&countReply, 0, 64);
            countReply.a[4] = 128;
            *(u32 *)&countReply = 64;
            countReply.a[8] = 17;
            TRKWriteUARTN(&countReply, 64);
            return 0;
        }
        break;
    case 1:
    case 17:
        pc_or_result = TRKTargetGetPC();
        if (pc_or_result < rangeStart || pc_or_result > rangeEnd) {
            memset(&rangeReply, 0, 64);
            rangeReply.a[4] = 128;
            *(u32 *)&rangeReply = 64;
            rangeReply.a[8] = 17;
            TRKWriteUARTN(&rangeReply, 64);
            return 0;
        }
        break;
    default:
        memset(&optionReply, 0, 64);
        optionReply.a[4] = 128;
        *(u32 *)&optionReply = 64;
        optionReply.a[8] = 18;
        TRKWriteUARTN(&optionReply, 64);
        return 0;
    }
    if (!TRKTargetStopped()) {
        memset(&runningReply, 0, 64);
        runningReply.a[4] = 128;
        *(u32 *)&runningReply = 64;
        runningReply.a[8] = 22;
        TRKWriteUARTN(&runningReply, 64);
        return 0;
    }
    memset(&ackReply, 0, 64);
    ackReply.a[4] = 128;
    *(u32 *)&ackReply = 64;
    ackReply.a[8] = 0;
    TRKWriteUARTN(&ackReply, 64);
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

s32 TRKDoContinue(TRKBuffer *message) {
    TRKReplyBuffer buffer0;
    TRKReplyBuffer buffer1;

    MWTRACE(1, "DoContinue\n");
    if (!TRKTargetStopped()) {
        memset(&buffer0, 0, 0x40);
        buffer0.flag = 0x80;
        buffer0.length = 0x40;
        buffer0.status = 0x16;
        TRKWriteUARTN(&buffer0, 0x40);
        return 0;
    }

    memset(&buffer1, 0, 0x40);
    buffer1.flag = 0x80;
    buffer1.length = 0x40;
    buffer1.status = 0;
    TRKWriteUARTN(&buffer1, 0x40);
    return TRKTargetContinue();
}

/* The link drops this handler. Its trace survives between DoContinue and SendACK. */
DSError TRKDoFlushCache(TRKBuffer *message) {
    MWTRACE(1, "DoFlushCache unimplemented!!!\n");
    return 0;
}

static inline s32 TRKStandardACK(TRKBuffer *buffer, u32 command, u32 replyError) {
    TRKReplyBuffer reply;

    memset(&reply, 0, sizeof(reply));
    reply.flag = command;
    reply.length = sizeof(reply);
    reply.status = replyError;
    TRKWriteUARTN(&reply, sizeof(reply));
    return 0;
}

static inline DSError TRKSendACK(TRKBuffer *message) {
    DSError result;
    MWTRACE(1, "SendACK : Calling MessageSend\n");
    result = TRKMessageSend(message);
    MWTRACE(1, "MessageSend err : %ld\n", result);
    return result;
}

s32 TRKDoWriteRegisters(TRKBuffer *buffer) {
    TRKBuffer *self;
    TRKReplyBuffer ack_reply;
    TRKReplyBuffer range_error_reply;
    TRKReplyBuffer error_reply;
    size_t size;
    s32 result;
    u16 first_register;
    u16 last_register;

    self = buffer;
    result = self->data[8];
    first_register = *(u16 *)((u8 *)self + 0x1C);
    last_register = *(u16 *)((u8 *)self + 0x20);

    TRKSetBufferPosition(self, 0);

    if (first_register > last_register) {
        memset(&range_error_reply, 0, 0x40);
        range_error_reply.flag = 0x80;
        range_error_reply.length = 0x40;
        range_error_reply.status = 0x14;
        TRKWriteUARTN(&range_error_reply, 0x40);
        return 0;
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
        result = 0x703;
        break;
    }

    TRKResetBuffer(self, 0);

    if (result == 0) {
        memset(&ack_reply, 0, 0x40);
        ack_reply.length = 0x40;
        ack_reply.flag = 0x80;
        ack_reply.status = result;
        result = TRKAppendBuffer(self, &ack_reply, 0x40);
    }

    if (result != 0) {
        switch (result) {
        case 0x703:
            result = 0x12;
            break;
        case 0x701:
            result = 0x14;
            break;
        case 0x302:
            result = 2;
            break;
        case 0x702:
            result = 0x15;
            break;
        case 0x704:
            result = 0x21;
            break;
        case 0x705:
            result = 0x22;
            break;
        case 0x706:
            result = 0x20;
            break;
        default:
            result = 3;
            break;
        }

        memset(&error_reply, 0, 0x40);
        error_reply.flag = 0x80;
        error_reply.length = 0x40;
        error_reply.status = result;
        TRKWriteUARTN(&error_reply, 0x40);
        return 0;
    }

    return TRKSendACK(self);
}

s32 TRKDoReadRegisters(TRKBuffer *buffer) {
    s32 error;
    s32 replyError;
    TRKReplyBuffer reply;
    TRKReplyBuffer rangeReply;
    TRKReplyBuffer errorReply;
    size_t access_length;
    if (*(u16 *)((u8 *)buffer + 28) > *(u16 *)((u8 *)buffer + 32)) {
        memset(&rangeReply, 0, 64);
        rangeReply.flag = 128;
        rangeReply.length = 64;
        rangeReply.status = 20;
        TRKWriteUARTN(&rangeReply, 64);
        return 0;
    }
    reply.flag = 128;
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
        case 1795: replyError = 18; break;
        case 1793: replyError = 20; break;
        case 1794: replyError = 21; break;
        case 1796: replyError = 33; break;
        case 1797: replyError = 34; break;
        case 1798: replyError = 32; break;
        default: replyError = 3; break;
        }
        memset(&errorReply, 0, 64);
        errorReply.flag = 128;
        errorReply.length = 64;
        errorReply.status = replyError;
        TRKWriteUARTN(&errorReply, 64);
        return 0;
    }
    return TRKSendACK(buffer);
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
        return TRKStandardACK(buffer, 0x80, 0x12);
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
        reply.flag = 0x80;
        reply.status = result;
        result = TRKAppendBuffer(buffer, &reply, sizeof(reply));
    }

    if (result) {
        switch (result) {
        case 0x702:
            replyError = 0x15;
            break;
        case 0x700:
            replyError = 0x13;
            break;
        case 0x704:
            replyError = 0x21;
            break;
        case 0x705:
            replyError = 0x22;
            break;
        case 0x706:
            replyError = 0x20;
            break;
        default:
            replyError = 3;
            break;
        }
        return TRKStandardACK(buffer, 0x80, replyError);
    }
    return TRKSendACK(buffer);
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
        return TRKStandardACK(buffer, 0x80, 0x12);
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
        reply.flag = 0x80;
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
        case 0x702:
            replyError = 0x15;
            break;
        case 0x700:
            replyError = 0x13;
            break;
        case 0x704:
            replyError = 0x21;
            break;
        case 0x705:
            replyError = 0x22;
            break;
        case 0x706:
            replyError = 0x20;
            break;
        default:
            replyError = 3;
            break;
        }
        return TRKStandardACK(buffer, 0x80, replyError);
    }
    return TRKSendACK(buffer);
}


extern void __TRK_copy_vectors(void);
extern void __TRK_reset(void);
extern void TRKConstructEvent(void *event, u32 type);
extern void TRKPostEvent(void *value);

static u32 trkConnected;

s32 TRKDoSupportMask(TRKBuffer *message) {
    return 0;
}

s32 TRKDoVersions(TRKBuffer *message) {
    return 0;
}

static inline void TRKReplyOK(void) {
    TRKReplyBuffer reply;

    memset(&reply, 0, sizeof(reply));
    reply.flag = 0x80;
    reply.length = sizeof(reply);
    reply.status = 0;
    TRKWriteUARTN(&reply, sizeof(reply));
}

s32 TRKDoOverride(TRKBuffer *message) {
    TRKReplyOK();
    __TRK_copy_vectors();
    return 0;
}

s32 TRKDoReset(TRKBuffer *message) {
    TRKReplyOK();
    __TRK_reset();
    return 0;
}

s32 TRKDoDisconnect(TRKBuffer *message) {
    u32 event[3];

    trkConnected = 0;
    TRKReplyOK();
    TRKConstructEvent(event, 1);
    TRKPostEvent(event);
    return 0;
}

s32 TRKDoConnect(TRKBuffer *message) {
    trkConnected = 1;
    TRKReplyOK();
    return 0;
}

void SetTRKConnected(u32 connected) {
    trkConnected = connected;
}

u32 GetTRKConnected(void) {
    return trkConnected;
}

static const char trkByteFormat[] = "%02x ";
static const char trkNewline[] = "\n";

void OutputData(const u8 *data, u32 length) {
    s32 i;

    for (i = 0; i < (s32)length; i++) {
        MWTRACE(8, trkByteFormat, data[i]);
        if (i % 16 == 15) {
            MWTRACE(8, trkNewline);
        }
    }
    MWTRACE(8, trkNewline);
}
