#include "types.h"
#include "version.h"

typedef u32 file_handle;
typedef u32 file_position;

typedef struct FileMode {
    u32 open_mode : 2;
    u32 io_mode : 3;
    u32 buffer_mode : 2;
    u32 file_kind : 3;
    u32 file_orientation : 2;
    u32 binary_io : 1;
} FileMode;

typedef union FileModeWord {
    u32 value;
    FileMode bits;
    u16 half[2];
} FileModeWord;

typedef struct FileState {
    u32 io_state : 3;
    u32 free_buffer : 1;
    u8 eof;
    u8 error;
} FileState;

typedef void (*IdleProc)(void);
typedef int (*PositionProc)(file_handle handle, file_position *position, int mode, IdleProc idle);
typedef int (*IOProc)(file_handle handle, u8 *buffer, size_t *count, IdleProc idle);
typedef int (*CloseProc)(file_handle handle);

typedef struct FILE {
    file_handle handle;
    FileModeWord mode;
    FileState state;
    u8 is_dynamically_allocated;
    u8 char_buffer;
    u8 char_buffer_overflow;
    u8 ungetc_buffer[2];
    u16 ungetc_wide_buffer[2];
    u32 position;
    u8 *buffer;
    u32 buffer_size;
    u8 *buffer_ptr;
    u32 buffer_length;
    u32 buffer_alignment;
    u32 saved_buffer_length;
    u32 buffer_position;
    PositionProc position_proc;
    IOProc read_proc;
    IOProc write_proc;
    CloseProc close_proc;
    IdleProc idle_proc;
    struct FILE *next_file;
} FILE;

extern int fflush(FILE *file);
extern void *malloc(unsigned long size);
extern void free(void *allocation);
extern u8 __lower_map[256];

void __begin_critical_region(int region);
void __end_critical_region(int region);

int setvbuf(FILE *file, char *buffer, int mode, size_t size);
int __flush_buffer(FILE *file, size_t *bytes_flushed);
int __load_buffer(FILE *file, size_t *bytes_loaded, int alignment);
void __prep_buffer(FILE *file);

static void __convert_from_newlines(u8 *buffer, size_t *length) {}

static void __convert_to_newlines(u8 *buffer, size_t *length) {}

void __prep_buffer(FILE *file) {
    file->buffer_ptr = file->buffer;
    file->buffer_length = file->buffer_size;
    file->buffer_length -= file->position & file->buffer_alignment;
    file->buffer_position = file->position;
}

int __load_buffer(FILE *file, size_t *bytes_loaded, int alignment) {
    int io_result;

    __prep_buffer(file);

    if (alignment == 1) {
        file->buffer_length = file->buffer_size;
    }

    io_result = file->read_proc(file->handle, file->buffer, &file->buffer_length, file->idle_proc);

    if (io_result == 2) {
        file->buffer_length = 0;
    }

    if (bytes_loaded) {
        *bytes_loaded = file->buffer_length;
    }

    if (io_result) {
        return io_result;
    }

    file->position += file->buffer_length;

    if (!file->mode.bits.binary_io) {
#if VERSION == VERSION_PAL
        int n = file->buffer_length;
        u8 *p = file->buffer;

        while (n--) {
            if (*p++ == '\n') {
                file->position++;
            }
        }
#else
        __convert_to_newlines(file->buffer, &file->buffer_length);
#endif
    }

    return 0;
}

int __flush_buffer(FILE *file, size_t *bytes_flushed) {
    size_t buffer_len;
    int io_result;

    buffer_len = file->buffer_ptr - file->buffer;

    if (buffer_len) {
        file->buffer_length = buffer_len;

        if (!file->mode.bits.binary_io) {
            __convert_from_newlines(file->buffer, &file->buffer_length);
        }

        io_result =
            file->write_proc(file->handle, file->buffer, &file->buffer_length, file->idle_proc);

        if (bytes_flushed) {
            *bytes_flushed = file->buffer_length;
        }

        if (io_result) {
            return io_result;
        }

        file->position += file->buffer_length;
    }

    __prep_buffer(file);

    return 0;
}

int setvbuf(FILE *file, char *buffer, int mode, size_t size) {
    int file_kind = file->mode.bits.file_kind;

    if (mode == 0) {
        fflush(file);
    }

    if (file->state.io_state != 0 || file_kind == 0) {
        return -1;
    }

    if (mode != 0 && mode != 1 && mode != 2) {
        return -1;
    }

    if (file->buffer && file->state.free_buffer) {
        free(file->buffer);
    }

    __begin_critical_region(2);

    file->mode.bits.buffer_mode = mode;
    file->state.free_buffer = 0;
    file->buffer = &file->char_buffer;
    file->buffer_ptr = &file->char_buffer;
    file->buffer_size = 1;
    file->buffer_length = 0;
    file->buffer_alignment = 0;

    if (mode == 0 || size < 1) {
        *file->buffer_ptr = 0;
        __end_critical_region(2);
        return 0;
    }

    if (!buffer) {
        if (!(buffer = malloc(size))) {
            __end_critical_region(2);
            return -1;
        }
        file->state.free_buffer = 1;
    }

    file->buffer = (u8 *)buffer;
    file->buffer_ptr = file->buffer;
    file->buffer_size = size;
    file->buffer_alignment = 0;

    __end_critical_region(2);
    return 0;
}
