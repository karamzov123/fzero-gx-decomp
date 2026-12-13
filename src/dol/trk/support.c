/* Built with -use_lmw_stmw on (MetroTRK's library setting, on every C unit in src/dol/trk). */
#include "types.h"

typedef int DSError;
typedef int MessageBufferID;
typedef int DSIOResult;

typedef enum TRKFileCommand {
    TRK_MSG_WRITE_FILE = 0xD0,
    TRK_MSG_READ_FILE = 0xD1,
    TRK_MSG_OPEN_FILE = 0xD2,
    TRK_MSG_CLOSE_FILE = 0xD3,
    TRK_MSG_POSITION_FILE = 0xD4
} TRKFileCommand;

typedef struct MessageBuffer {
    u32 mutex;
    BOOL is_in_use;
    u32 length;
    u32 position;
    u8 data[0x880];
} MessageBuffer;

struct RequestBuffer {
    u32 length;
    u8 type;
    u8 unk_5[3];
    u32 unk_8;
    u32 unk_C;
    u8 arg;
    u8 unk_11[0x2f];
};

struct fn_8008A91C_buffer {
    u32 unk_0;
    u8 unk_4;
    u8 unk_5[3];
    void *unk_8;
    u8 unk_c[0x34];
};

struct Request {
    u32 length;
    u8 type;
    u8 unk_5[3];
    u8 arg;
    u8 unk_9[3];
    u16 string_length;
    u8 unk_E[0x32];
};

struct TRKAccessFileRequest {
    u32 length;
    u8 command;
    u8 field_0x05[3];
    u32 handle;
    u16 data_length;
    u8 field_0x0E[0x32];
};

struct TRKFileSupportReply {
    u32 length;
    u8 command;
    u8 field_0x05[3];
    u32 handle;
    u8 field_0x0C[4];
    u32 io_result;
    u16 data_length;
    u8 field_0x16[2];
    u32 position;
};

enum {
    TRK_READ_FILE_TIMEOUT = 5,
    TRK_WRITE_FILE_TIMEOUT = 5,
};

extern void OutputData(const u8 *data, u32 length);
extern void MWTRACE(u32, ...);
extern void *memset(void *dst, int value, u32 size);
extern u32 strlen(const char *str);
extern DSError TRKGetFreeBuffer(MessageBufferID *buffer_id, MessageBuffer **buffer);
extern MessageBuffer *TRKGetBuffer(MessageBufferID buffer_id);
extern void TRKReleaseBuffer(MessageBufferID buffer_id);
extern DSError TRKSetBufferPosition(MessageBuffer *buffer, u32 position);
extern DSError TRKAppendBuffer_ui8(MessageBuffer *buffer, const u8 *data, int count);
extern DSError TRKReadBuffer_ui8(MessageBuffer *buffer, u8 *data, int count);
extern DSError TRKMessageSend(MessageBuffer *message);
extern s32 TRKTestForPacket(void);
extern void TRKProcessInput(u32);

DSError TRKRequestSend(MessageBuffer *request, MessageBufferID *reply_id, int timeout, int retries,
                    BOOL useTimeout);

u32 HandlePositionFileSupportRequest(u32 arg0, u32 *arg1, u8 arg2, u32 *arg3) {
    MessageBufferID local_10;
    MessageBufferID local_c;
    MessageBuffer *local_8;
    struct RequestBuffer request;
    s32 result;
    void *buf;

    memset(&request, 0, 0x40);
    request.type = 0xd4;
    request.length = 0x40;
    request.unk_8 = arg0;
    request.unk_C = *arg1;
    request.arg = arg2;
    result = TRKGetFreeBuffer(&local_c, &local_8);
    if (!result) {
        result = (u32)TRKAppendBuffer_ui8(local_8, (const u8 *)&request, 0x40);
    }
    if (!result) {
        *arg3 = 0;
        *arg1 = 0xffffffff;
        result = TRKRequestSend(local_8, &local_10, 3, 3, 0);
        if (!result) {
            buf = TRKGetBuffer(local_10);
            if (buf) {
                *arg3 = *(u32 *)((u8 *)buf + 0x20);
                *arg1 = *(u32 *)((u8 *)buf + 0x28);
            }
        }
        TRKReleaseBuffer(local_10);
    }
    TRKReleaseBuffer(local_c);
    return result;
}

s32 HandleCloseFileSupportRequest(void *arg0, u32 *arg1) {
    MessageBufferID unk_10;
    MessageBufferID unk_c;
    MessageBuffer *unk_8;
    struct fn_8008A91C_buffer buffer;
    s32 result;
    void *buffer_ptr;

    memset(&buffer, 0, 0x40);
    buffer.unk_4 = 0xd3;
    buffer.unk_0 = 0x40;
    buffer.unk_8 = arg0;
    result = TRKGetFreeBuffer(&unk_c, &unk_8);
    if (!result) {
        result = (s32)TRKAppendBuffer_ui8(unk_8, (const u8 *)&buffer, 0x40);
    }
    if (!result) {
        *arg1 = 0;
        result = TRKRequestSend(unk_8, &unk_10, 3, 3, 0);
        if (!result) {
            buffer_ptr = TRKGetBuffer(unk_10);
        }
        if (!result) {
            *arg1 = *(u32 *)((u8 *)buffer_ptr + 0x20);
        }
        TRKReleaseBuffer(unk_10);
    }
    TRKReleaseBuffer(unk_c);
    return result;
}

u32 HandleOpenFileSupportRequest(const char *name, u8 type, u32 *status, u32 *length, void *buffer) {
    MessageBufferID local_10;
    MessageBufferID local_c;
    MessageBuffer *local_8;
    struct Request request;
    s32 result;
    void *buf;

    memset(&request, 0, 0x40);
    *status = 0;
    request.type = 0xd2;
    request.length = strlen(name) + 0x41;
    request.arg = type;
    request.string_length = strlen(name) + 1;
    TRKGetFreeBuffer(&local_c, &local_8);
    result = (u32)TRKAppendBuffer_ui8(local_8, (const u8 *)&request, 0x40);
    if (!result) {
        result = strlen(name);
        result = (u32)TRKAppendBuffer_ui8(local_8, (const u8 *)name, result + 1);
    }
    if (!result) {
        *length = 0;
        result = TRKRequestSend(local_8, &local_10, 7, 3, 0);
        if (!result) {
            buf = TRKGetBuffer(local_10);
        }
        *length = *(u32 *)((u8 *)buf + 0x20);
        *status = *(u32 *)((u8 *)buf + 0x18);
        TRKReleaseBuffer(local_10);
    }
    TRKReleaseBuffer(local_c);
    return result;
}

DSError TRKRequestSend(MessageBuffer *request, MessageBufferID *reply_id, int timeout, int retries,
                    BOOL useTimeout) {
    s32 error;
    MessageBuffer *reply;
    u32 polls;
    s32 attemptsLeft;
    u16 command;
    u32 replyError;
    MessageBufferID bufferID;
    s32 badReply;

    attemptsLeft = retries + 1;
    error = 0;
    badReply = 1;
    *reply_id = -1;
    while (attemptsLeft != 0 && *reply_id == -1 && error == 0) {
        MWTRACE(1, "Calling MessageSend\n");
        error = TRKMessageSend(request);
        if (error == 0) {
            if (useTimeout != 0) polls = 0;
            for (;;) {
                do {
                    *reply_id = TRKTestForPacket();
                    bufferID = *reply_id;
                    if (bufferID != -1) break;
                    if (useTimeout == 0) continue;
                    polls++;
                    if (polls >= 0x4C4B3EC) break;
                } while (1);
                if (bufferID == -1) break;
                badReply = 0;
                reply = TRKGetBuffer(bufferID);
                TRKSetBufferPosition(reply, 0);
                OutputData(reply->data, reply->length);
                command = reply->data[4];
                MWTRACE(1, "msg_command : 0x%02x hdr->cmdID 0x%02x\n", command, command);
                if (command >= 128) break;
                TRKProcessInput((u32)*reply_id);
                *reply_id = -1;
            }
            if (*reply_id != -1) {
                if (reply->length < 64) badReply = 1;
                if (error == 0 && badReply == 0) {
                    replyError = reply->data[8];
                    MWTRACE(1, "msg_error : 0x%02x\n", replyError);
                }
                if (error == 0 && badReply == 0 && ((s32)command != 128 || (s32)replyError != 0)) {
                    MWTRACE(8, "RequestSend : Bad ack or non ack received msg_command : 0x%02x msg_error 0x%02x\n", command, replyError);
                    badReply = 1;
                }
                if (error != 0 || badReply != 0) {
                    TRKReleaseBuffer(*reply_id);
                    *reply_id = -1;
                }
            }
        }
        attemptsLeft--;
    }
    if (*reply_id == -1) error = 2048;
    return error;
}

DSError TRKSuppAccessFile(u32 file_handle, u8 *data, u32 *count, DSIOResult *io_result, BOOL need_reply,
                    BOOL read) {
    DSError error;
    MessageBufferID reply_id;
    MessageBuffer *reply_buffer;
    u32 length;
    MessageBufferID request_id;
    MessageBuffer *request_buffer;
    u32 done;
    u8 reply_io_result;
    u32 reply_length;
    BOOL exit;
    struct TRKAccessFileRequest request;
    if (data == 0 || *count == 0) {
        return 2;
    }
    exit = 0;
    *io_result = 0;
    done = 0;
    error = 0;
    while (!exit && done < *count && error == 0 && *io_result == 0) {
        memset(&request, 0, sizeof(request));
        if (*count - done <= 0x800) {
            length = *count - done;
        } else {
            length = 0x800;
        }
        request.command = read ? TRK_MSG_READ_FILE : TRK_MSG_WRITE_FILE;
        if (read) {
            request.length = sizeof(request);
        } else {
            request.length = length + sizeof(request);
        }
        request.handle = file_handle;
        request.data_length = length;
        TRKGetFreeBuffer(&request_id, &request_buffer);
        error = TRKAppendBuffer_ui8(request_buffer, (u8 *)&request, sizeof(request));
        if (!read && error == 0) {
            error = TRKAppendBuffer_ui8(request_buffer, data + done, length);
        }
        if (error == 0) {
            if (need_reply) {
                BOOL poll = read && file_handle == 0;
                struct TRKFileSupportReply *reply;
                error =
                    TRKRequestSend(request_buffer, &reply_id,
                                read ? TRK_READ_FILE_TIMEOUT : TRK_WRITE_FILE_TIMEOUT, 3, !poll);
                if (error == 0) {
                    reply_buffer = TRKGetBuffer(reply_id);
                }
                reply = (struct TRKFileSupportReply *)reply_buffer->data;
                reply_io_result = (u8)reply->io_result;
                reply_length = reply->data_length;
                if (read && error == 0 && reply_length <= length) {
                    TRKSetBufferPosition(reply_buffer, sizeof(request));
                    error = TRKReadBuffer_ui8(reply_buffer, data + done, reply_length);
                    if (error == 0x302) {
                        error = 0;
                    }
                }
                if (reply_length != length) {
#ifndef VERSION_GFZP01
                    if ((!read || reply_length >= length) && reply_io_result == 0) {
                        reply_io_result = 1;
                    }
#endif
                    length = reply_length;
                    exit = 1;
                }
                *io_result = reply_io_result;
                TRKReleaseBuffer(reply_id);
            } else {
                error = TRKMessageSend(request_buffer);
            }
        }
        TRKReleaseBuffer(request_id);
        done += length;
    }
    *count = done;
    return error;
}
