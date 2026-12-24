#include "msl/file_callbacks.h"
#include "types.h"

#include "msl/file.h"

extern u8 GetUseSerialIO(void);
extern s32 GetTRKConnected();
extern u8 TRKPositionFile(u32 command, u32 handle, void *position, u8 mode);
extern u32 TRKCloseFile(u32, u32);
extern u32 TRKOpenFile(u32, const void *, u32, void *);
extern u32 TRKAccessFile(u32, u32, u32 *, void *);

int __position_file(u32 handle, u32 *position, int origin, void (*idle)(void)) {
    s32 mode;
    u8 value;

    mode = 0;
    if (GetTRKConnected(handle) == 0) {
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

int __close_file(u32 handle) {
    u32 scratch_word;
    u32 error;
    u32 connect_status, close_result;
    connect_status = GetTRKConnected(handle);
    scratch_word = connect_status;
    if ((s32)connect_status == 0) {
        scratch_word = 1;
    } else {
        scratch_word = 211;
        close_result = TRKCloseFile(scratch_word, handle);
        scratch_word = close_result;
        error = (scratch_word & 0xFF);
        switch (error) {
        case 0:
            scratch_word = 0;
            break;
        case 2:
            scratch_word = 2;
            break;
        default:
            scratch_word = 1;
        }
    }
    return scratch_word;
}

int __open_file(const char *name, FileMode *mode, FILE *file) {
    u32 scratch_word;
    u8 modeByte;
    u32 openMode;
    u32 ioMode;
    u32 error;
    u32 connect_status;
    u32 open_result;

    connect_status = GetTRKConnected(name);
    scratch_word = connect_status;
    if ((s32)connect_status == 0) {
        scratch_word = 1;
    } else {
        u8 flags;
        modeByte = *(u8 *)(mode);
        scratch_word = *((u8 *)mode + 1);
        openMode = ((modeByte >> 6) & 0x3);
        ioMode = ((modeByte >> 3) & 0x7);
        scratch_word = ((scratch_word >> 3) & 0x1);
        flags = 0;
        switch (openMode) {
        case 0:
            flags |= 1;
            break;
        case 2:
            flags |= 2;
            break;
        case 1:
            flags |= 4;
            break;
        }
        switch (ioMode) {
        case 1:
            flags |= 1;
            break;
        case 2:
            flags |= 2;
            break;
        case 6:
            flags |= 4;
            break;
        case 3:
            flags |= 18;
            break;
        case 7:
            flags |= 7;
            break;
        }
        if (scratch_word == 1) {
            flags |= 8;
        }
        scratch_word = 210;
        open_result = TRKOpenFile(scratch_word, name, flags, file);
        scratch_word = open_result;
        error = (scratch_word & 0xFF);
        switch (error) {
        case 0:
            scratch_word = 0;
            break;
        case 2:
            scratch_word = 2;
            break;
        default:
            scratch_word = 1;
            break;
        }
    }
    return scratch_word;
}

int __write_file(u32 handle, u8 *buffer, size_t *count, void (*idle)(void)) {
    u32 length;
    u32 error;

    if (GetTRKConnected(handle) == 0) {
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

int __read_file(u32 handle, u8 *buffer, size_t *count, void (*idle)(void)) {
    u32 length;
    u32 error;

    if (GetTRKConnected(handle) == 0) {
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



/* --- dol/__read_console.c --- */
/* --- dol/__read_console.c --- */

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
