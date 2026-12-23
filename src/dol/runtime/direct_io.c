/* MSL direct_io.c, written in library order (from zeldaret/tp, CC0, state/sdkimports/licenses/tp.txt). */
#include "types.h"

#include "msl/file.h"

void __stdio_atexit(void);
void __prep_buffer(FILE *file);
int __flush_buffer(FILE *file, size_t *bytes_flushed);
int fseek(FILE *file, long offset, int origin);
int fwide(FILE *file, int mode);
#include "msl/string.h"
extern void *__memrchr(const void *memory, int character, size_t count);
extern void __begin_critical_region(int);
extern void __end_critical_region(int);
extern s32 __flush_line_buffered_output_files(void);
extern int __load_buffer(FILE *file, size_t *bytes_loaded, int alignment);

size_t __fwrite(const void *data, size_t member_size, size_t member_count, FILE *file);
size_t fwrite(const void *ptr, size_t size, size_t count, FILE *file);
size_t __fread(void *buffer, size_t size, size_t count, FILE *file);
size_t fread(void *buffer, size_t size, size_t count, FILE *file);

size_t fread(void *dst, size_t size, size_t count, FILE *file) {
    size_t result;

    __begin_critical_region(2);
    result = __fread(dst, size, count, file);
    __end_critical_region(2);
    return result;
}

size_t __fread(void *buffer, size_t size, size_t count, FILE *file) {
    u8 *read_ptr;
    size_t num_bytes;
    size_t bytes_to_go;
    size_t bytes_read;
    int io_result;
    int always_buffer;

    if (fwide(file, 0) == 0) {
        fwide(file, -1);
    }

    bytes_to_go = size * count;

    if (!bytes_to_go || file->state.error || file->mode.bits.file_kind == 0) {
        return 0;
    }

    always_buffer = !file->mode.bits.binary_io || file->mode.bits.buffer_mode == 2;

    if (file->state.io_state == 0) {
        if (file->mode.bits.io_mode & 1) {
            file->state.io_state = 2;
            file->buffer_length = 0;
        }
    }

    if (file->state.io_state < 2) {
        file->state.error = 1;
        file->buffer_length = 0;
        return 0;
    }

    if (file->mode.bits.buffer_mode & 1) {
        if (__flush_line_buffered_output_files() != 0) {
            file->state.error = 1;
            file->buffer_length = 0;
            return 0;
        }
    }

    read_ptr = (u8 *)buffer;
    bytes_read = 0;

    if (bytes_to_go && file->state.io_state >= 3) {
        do {
            if (fwide(file, 0) == 1) {
                bytes_read += 2;
                bytes_to_go -= 2;
                *(u16 *)read_ptr = file->ungetc_wide_buffer[file->state.io_state - 3];
                read_ptr += 2;
            } else {
                ++bytes_read;
                --bytes_to_go;
                *read_ptr++ = file->ungetc_buffer[file->state.io_state - 3];
            }

            file->state.io_state--;
        } while (bytes_to_go && file->state.io_state >= 3);

        if (file->state.io_state == 2) {
            file->buffer_length = file->saved_buffer_length;
        }
    }

    if (bytes_to_go && (file->buffer_length || always_buffer)) {
        do {
            if (!file->buffer_length) {
                if ((io_result = __load_buffer(file, 0, 0)) != 0) {
                    if (io_result == 1) {
                        file->state.error = 1;
                        file->buffer_length = 0;
                    } else {
                        file->state.io_state = 0;
                        file->state.eof = 1;
                        file->buffer_length = 0;
                    }

                    bytes_to_go = 0;
                    break;
                }
            }

            num_bytes = file->buffer_length;

            if (num_bytes > bytes_to_go) {
                num_bytes = bytes_to_go;
            }

            memcpy(read_ptr, file->buffer_ptr, num_bytes);

            read_ptr += num_bytes;
            bytes_read += num_bytes;
            bytes_to_go -= num_bytes;
            file->buffer_ptr += num_bytes;
            file->buffer_length -= num_bytes;
        } while (bytes_to_go && always_buffer);
    }

    if (bytes_to_go && !always_buffer) {
        u8 *save_buffer = file->buffer;
        size_t save_size = file->buffer_size;

        file->buffer = read_ptr;
        file->buffer_size = bytes_to_go;

        if ((io_result = __load_buffer(file, &num_bytes, 1)) != 0) {
            if (io_result == 1) {
                file->state.error = 1;
                file->buffer_length = 0;
            } else {
                file->state.io_state = 0;
                file->state.eof = 1;
                file->buffer_length = 0;
            }
        }

        bytes_read += num_bytes;

        file->buffer = save_buffer;
        file->buffer_size = save_size;

        __prep_buffer(file);

        file->buffer_length = 0;
    }

    return bytes_read / size;
}

size_t fwrite(const void *ptr, size_t size, size_t count, FILE *file) {
    size_t retval;
    __begin_critical_region(2);
    retval = __fwrite(ptr, size, count, file);
    __end_critical_region(2);
    return retval;
}

size_t __fwrite(const void *buffer, size_t size, size_t count, FILE *file) {
    u8 *write_ptr;
    size_t num_bytes;
    size_t bytes_to_go;
    size_t bytes_written;
    int io_result;
    int always_buffer;

    if (fwide(file, 0) == 0) {
        fwide(file, -1);
    }

    bytes_to_go = size * count;

    if (!bytes_to_go || file->state.error || file->mode.bits.file_kind == 0) {
        return 0;
    }

    if (file->mode.bits.file_kind == 2) {
        __stdio_atexit();
    }

    always_buffer = !file->mode.bits.binary_io || file->mode.bits.buffer_mode == 2 ||
                    file->mode.bits.buffer_mode == 1;

    if (file->state.io_state == 0) {
        if (file->mode.bits.io_mode & 2) {
            if (file->mode.bits.io_mode & 4) {
                if (fseek(file, 0, 2)) {
                    return 0;
                }
            }

            file->state.io_state = 1;
            __prep_buffer(file);
        }
    }

    if (file->state.io_state != 1) {
        file->state.error = 1;
        file->buffer_length = 0;
        return 0;
    }

    write_ptr = (u8 *)buffer;
    bytes_written = 0;

    if (bytes_to_go && (file->buffer_ptr != file->buffer || always_buffer)) {
        file->buffer_length = file->buffer_size - (file->buffer_ptr - file->buffer);

        do {
            u8 *newline = 0;

            num_bytes = file->buffer_length;

            if (num_bytes > bytes_to_go) {
                num_bytes = bytes_to_go;
            }

            if (file->mode.bits.buffer_mode == 1 && num_bytes) {
                if ((newline = (u8 *)__memrchr(write_ptr, '\n', num_bytes)) != 0) {
                    num_bytes = newline + 1 - write_ptr;
                }
            }

            if (num_bytes) {
                memcpy(file->buffer_ptr, write_ptr, num_bytes);

                write_ptr += num_bytes;
                bytes_written += num_bytes;
                bytes_to_go -= num_bytes;
                file->buffer_ptr += num_bytes;
                file->buffer_length -= num_bytes;
            }

            if (!file->buffer_length || newline != 0 || file->mode.bits.buffer_mode == 0) {
                io_result = __flush_buffer(file, 0);

                if (io_result) {
                    file->state.error = 1;
                    file->buffer_length = 0;
                    bytes_to_go = 0;
                    break;
                }
            }
        } while (bytes_to_go && always_buffer);
    }

    if (bytes_to_go && !always_buffer) {
        u8 *save_buffer = file->buffer;
        size_t save_size = file->buffer_size;

        file->buffer = write_ptr;
        file->buffer_size = bytes_to_go;
        file->buffer_ptr = write_ptr + bytes_to_go;

        if (__flush_buffer(file, &num_bytes) != 0) {
            file->state.error = 1;
            file->buffer_length = 0;
        }

        bytes_written += num_bytes;

        file->buffer = save_buffer;
        file->buffer_size = save_size;

        __prep_buffer(file);

        file->buffer_length = 0;
    }

    if (file->mode.bits.buffer_mode != 2) {
        file->buffer_length = 0;
    }

    return (bytes_written + size - 1) / size;
}
