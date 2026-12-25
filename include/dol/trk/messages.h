#ifndef DOL_TRK_MESSAGES_H
#define DOL_TRK_MESSAGES_H

/* messages to the debugger on the host */
typedef enum TRKFileCommand {
    TRK_MSG_WRITE_FILE = 0xD0,
    TRK_MSG_READ_FILE = 0xD1,
    TRK_MSG_OPEN_FILE = 0xD2,
    TRK_MSG_CLOSE_FILE = 0xD3,
    TRK_MSG_POSITION_FILE = 0xD4
} TRKFileCommand;

#define TRK_MSG_REPLY_ACK 0x80

/* type of a notification */
enum {
    TRK_NOTIFY_STOPPED = 0x90,
    TRK_NOTIFY_EXCEPTION = 0x91,
};

/* gTRKStepStatus.type; 16 more: steps over calls, which is unsupported */
enum {
    TRK_STEP_COUNT = 0, /* a number of instructions */
    TRK_STEP_OUT_OF_RANGE = 1,
};

/* error byte of a reply */
enum {
    TRK_REPLY_NoError = 0,
    TRK_REPLY_Error = 1,
    TRK_REPLY_PacketSizeError = 2,
    TRK_REPLY_CWDSError = 3,
    TRK_REPLY_ParameterError = 0x11,
    TRK_REPLY_UnsupportedOptionError = 0x12,
    TRK_REPLY_InvalidMemoryRange = 0x13,
    TRK_REPLY_InvalidRegisterRange = 0x14,
    TRK_REPLY_CWDSException = 0x15,
    TRK_REPLY_NotStopped = 0x16,
    TRK_REPLY_OSError = 0x20,
    TRK_REPLY_InvalidProcessID = 0x21,
    TRK_REPLY_InvalidThreadID = 0x22,
};

#endif
