#include "dol/trk/messages.h"
#include "dol/trk.h"
#include "msl/file_callbacks.h"
#include "types.h"

/* how TRKOpenFile opens a file */
#define FILE_READ 0x1
#define FILE_WRITE 0x2
#define FILE_APPEND 0x4
#define FILE_BINARY 0x8
#define FILE_CREATE 0x10

#include "msl/file.h"

extern u8 TRKPositionFile(u32 command, u32 handle, void *position, u8 mode);
extern u32 TRKCloseFile(u32, u32);
extern u32 TRKOpenFile(u32, const void *, u32, void *);
extern u32 TRKAccessFile(u32, u32, u32 *, void *);

int __read_console(u32 handle, u8 *buffer, size_t *count, void (*idle)(void)) {
    u32 length;
    u32 error;

    if (GetUseSerialIO() == 0) {
        return 1;
    }
    if (GetTRKConnected() == 0) {
        return 1;
    }
    length = *count;
    error = TRKAccessFile(0xd1, 0, &length, buffer);
    *count = length;
    switch ((error & 0xff)) {
    case 0:
        return 0;
    case 2:
        return 2;
    default:
        return 1;
    }
}

s32 __TRK_write_console(void *handle, void *buffer, size_t *count, void *idle) {
    u32 length;
    u32 error;

    if (!GetUseSerialIO()) {
        return 1;
    }
    if (GetTRKConnected() == 0) {
        return 1;
    }
    length = *count;
    error = TRKAccessFile(0xd0, 1, &length, buffer);
    *count = length;
    switch ((error & 0xff)) {
    case 0:
        return 0;
    case 2:
        return 2;
    default:
        return 1;
    }
}

int __read_file(u32 handle, u8 *buffer, size_t *count, void (*idle)(void)) {
    u32 length;
    u32 error;

    if (GetTRKConnected() == 0) {
        return 1;
    }
    length = *count;
    error = TRKAccessFile(0xd1, handle, &length, buffer);
    *count = length;
    switch ((error & 0xff)) {
    case 0:
        return 0;
    case 2:
        return 2;
    default:
        return 1;
    }
}

int __write_file(u32 handle, u8 *buffer, size_t *count, void (*idle)(void)) {
    u32 length;
    u32 error;

    if (GetTRKConnected() == 0) {
        return 1;
    }
    length = *count;
    error = TRKAccessFile(0xd0, handle, &length, buffer);
    *count = length;
    switch ((error & 0xff)) {
    case 0:
        return 0;
    case 2:
        return 2;
    default:
        return 1;
    }
}

int __open_file(const char *name, FileMode *mode, FILE *file) {
    u8 result;
    u8 flags;
    u32 open_mode;
    u32 io_mode;
    u32 binary_io;

    if (GetTRKConnected() == 0) {
        return 1;
    }
    open_mode = mode->open_mode;
    io_mode = mode->io_mode;
    binary_io = mode->binary_io;
    flags = 0;
    switch (open_mode) {
    case 0:
        flags |= FILE_READ;
        break;
    case 2:
        flags |= FILE_WRITE;
        break;
    case 1:
        flags |= FILE_APPEND;
        break;
    }
    switch (io_mode) {
    case 1:
        flags |= FILE_READ;
        break;
    case 2:
        flags |= FILE_WRITE;
        break;
    case 6:
        flags |= FILE_APPEND;
        break;
    case 3:
        flags |= FILE_WRITE | FILE_CREATE;
        break;
    case 7:
        flags |= FILE_READ | FILE_WRITE | FILE_APPEND;
        break;
    }
    if (binary_io == 1) {
        flags |= FILE_BINARY;
    }
    result = TRKOpenFile(TRK_MSG_OPEN_FILE, name, flags, file);
    switch (result) {
    case 0:
        return 0;
    case 2:
        return 2;
    default:
        return 1;
    }
}

int __close_file(u32 handle) {
    u8 result;

    if (GetTRKConnected() == 0) {
        return 1;
    }
    result = TRKCloseFile(TRK_MSG_CLOSE_FILE, handle);
    switch (result) {
    case 0:
        return 0;
    case 2:
        return 2;
    default:
        return 1;
    }
}

int __position_file(u32 handle, u32 *position, int origin, void (*idle)(void)) {
    s32 mode;
    u8 value;

    mode = 0;
    if (GetTRKConnected() == 0) {
        return 1;
    }

    if (origin == 0) {
        mode = 0;
    } else if (origin == 1) {
        mode = 1;
    } else if (origin == 2) {
        mode = 2;
    }

    value = TRKPositionFile(0xD4, handle, position, mode);
    switch (value) {
    case 0:
        return 0;
    case 2:
        return 2;
    case 1:
    default:
        return 1;
    }
}
