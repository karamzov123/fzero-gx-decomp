#include "msl/file_io.h"
#include "dol/runtime.h"
#include "types.h"
#include "version.h"

#include "msl/file.h"

#include "msl/errno.h"

static int _ftell(FILE *file) {
    int charsInUndoBuffer = 0;
    int position;
    u8 file_kind = file->mode.bits.file_kind;

    if (!(file_kind == FILE_KIND_DISK || file_kind == FILE_KIND_CONSOLE) || file->state.error) {
        errno = EFPOS;
        return -1;
    }

    if (file->state.io_state == IO_STATE_NEUTRAL) {
        return file->position;
    }

    position = file->buffer_position + (file->buffer_ptr - file->buffer);

    if (file->state.io_state >= IO_STATE_REREADING) {
        charsInUndoBuffer = file->state.io_state - IO_STATE_REREADING + 1;
        position -= charsInUndoBuffer;
    }

#if VERSION == VERSION_PAL
    if (!file->mode.bits.binary_io) {
        int n = file->buffer_ptr - file->buffer - charsInUndoBuffer;
        u8 *p = file->buffer;

        while (n--) {
            if (*p++ == '\n') {
                position++;
            }
        }
    }
#endif

    return position;
}

long ftell(FILE *file) {
    int retval;

    __begin_critical_region(2);
    retval = _ftell(file);
    __end_critical_region(2);
    return retval;
}

int _fseek(FILE *file, u32 offset, int file_mode) {
    file_position position;
    PositionProc position_proc;
    u8 file_kind = file->mode.bits.file_kind;

    if (file_kind != FILE_KIND_DISK || file->state.error != 0) {
        errno = EFPOS;
        return -1;
    }

    if (file->state.io_state == IO_STATE_WRITING) {
        if (__flush_buffer(file, 0) != 0) {
            file->state.error = 1;
            file->buffer_length = 0;
            errno = EFPOS;
            return -1;
        }
    }

    if (file_mode == 1) {
        file_mode = 0;
        if ((position = _ftell(file)) < 0) { /* never true: file_position is unsigned */
            position = 0;
        }
        offset += position;
    }

    if (file_mode != 2 && file->mode.bits.io_mode != IO_MODE_READ_WRITE &&
        (file->state.io_state == IO_STATE_READING || file->state.io_state == IO_STATE_REREADING)) {
        if (offset >= file->position || !(offset >= file->buffer_position)) {
            file->state.io_state = IO_STATE_NEUTRAL;
        } else {
            file->buffer_ptr = file->buffer + (offset - file->buffer_position);
            file->buffer_length = file->position - offset;
            file->state.io_state = IO_STATE_READING;
        }
    } else {
        file->state.io_state = IO_STATE_NEUTRAL;
    }

    if (file->state.io_state == IO_STATE_NEUTRAL) {
        if ((position_proc = file->position_proc) != 0 &&
            position_proc(file->handle, &offset, file_mode, file->idle_proc) != 0) {
            file->state.error = 1;
            file->buffer_length = 0;
            errno = EFPOS;
            return -1;
        } else {
            file->state.eof = 0;
            file->position = offset;
            file->buffer_length = 0;
        }
    }

    return 0;
}

int fseek(FILE *file, long offset, int file_mode) {
    file_position position = offset;
    int retval;

    __begin_critical_region(2);
    retval = _fseek(file, position, file_mode);
    __end_critical_region(2);
    return retval;
}
