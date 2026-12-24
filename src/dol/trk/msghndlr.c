/* Built with -use_lmw_stmw on (MetroTRK's library setting, on every C unit in src/dol/trk). */
#include "types.h"
#include "msl/string.h"
#include "version.h"

typedef int DSError;

#include "dol/trk/trk_buffer.h"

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
extern s32 TRKTargetSingleStep(u32, BOOL);
extern s32 TRKTargetStepOutOfRange(u32, u32, BOOL);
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

static inline s32 TRKStandardACK(TRKBuffer *buffer, u32 command, u32 replyError) {
    TRKReplyBuffer reply;

    memset(&reply, 0, sizeof(reply));
    reply.flag = command;
    reply.length = sizeof(reply);
    reply.status = replyError;
    TRKWriteUARTN(&reply, sizeof(reply));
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
    reply.flag = 0x80;
    reply.length = sizeof(reply);
    reply.status = 0;
    TRKWriteUARTN(&reply, sizeof(reply));
    return 0;
}

s32 TRKDoStop(TRKBuffer *message) {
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

    TRKStandardACK(message, 0x80, type);
    return 0;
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
            return TRKStandardACK(buffer, 0x80, 0x11);
        }
        break;
    case 1:
    case 17:
        pc_or_result = TRKTargetGetPC();
        if (pc_or_result < rangeStart || pc_or_result > rangeEnd) {
            return TRKStandardACK(buffer, 0x80, 0x11);
        }
        break;
    default:
        return TRKStandardACK(buffer, 0x80, 0x12);
    }
    if (!TRKTargetStopped()) {
        return TRKStandardACK(buffer, 0x80, 0x16);
    }
    TRKStandardACK(buffer, 0x80, 0);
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

    MWTRACE(1, "DoContinue\n");
    if (!TRKTargetStopped()) {
        return TRKStandardACK(message, 0x80, 0x16);
    }

    TRKStandardACK(message, 0x80, 0);
    return TRKTargetContinue();
}

/* The link drops this handler. Its trace survives between DoContinue and SendACK. */
DSError TRKDoFlushCache(TRKBuffer *message) {
    MWTRACE(1, "DoFlushCache unimplemented!!!\n");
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
        return TRKStandardACK(buffer, 0x80, 0x14);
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

        return TRKStandardACK(buffer, 0x80, result);
    }

    return TRKSendACK(self);
}

s32 TRKDoReadRegisters(TRKBuffer *buffer) {
    s32 error;
    s32 replyError;
    TRKReplyBuffer reply;
    size_t access_length;
    if (*(u16 *)&buffer->data[12] > *(u16 *)&buffer->data[16]) {
        return TRKStandardACK(buffer, 0x80, 0x14);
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
        return TRKStandardACK(buffer, 0x80, replyError);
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
