#include "types.h"
#include "msl/string.h"
#include "msl/file_callbacks.h"

#include "msl/file.h"

u8 lbl_801A35B8[256] __attribute__((aligned(8)));
u8 lbl_801A34B8[256] __attribute__((aligned(8)));
u8 lbl_801A33B8[256] __attribute__((aligned(8)));

/* The retail table contains the three console streams and a zeroed spare. */
FILE __files[4] __attribute__((aligned(8))) = {
    {0, {{0, 1, 1, 2, 0, 0}}, {0}, 0, 0, 0, {0}, {0}, 0,
     lbl_801A35B8, sizeof(lbl_801A35B8), lbl_801A35B8, 0, 0, 0, 0,
     0, __read_console, __write_console, __close_console, 0, &__files[1]},
    {1, {{0, 2, 1, 2, 0, 0}}, {0}, 0, 0, 0, {0}, {0}, 0,
     lbl_801A34B8, sizeof(lbl_801A34B8), lbl_801A34B8, 0, 0, 0, 0,
     0, __read_console, __write_console, __close_console, 0, &__files[2]},
    {2, {{0, 2, 0, 2, 0, 0}}, {0}, 0, 0, 0, {0}, {0}, 0,
     lbl_801A33B8, sizeof(lbl_801A33B8), lbl_801A33B8, 0, 0, 0, 0,
     0, __read_console, __write_console, __close_console, 0, &__files[3]},
    {0}
};

extern void __begin_critical_region(s32);
extern void __end_critical_region(s32);
extern void fclose(FILE *);
extern s32 fflush(FILE *);
extern void *malloc(size_t);
extern void free(void *);
extern int setvbuf(FILE *, char *, int, size_t);

s32 __flush_line_buffered_output_files(void);
s32 __flush_all(void);
void __close_all(void);
void __init_file(FILE *file, FileMode mode, char *buf, size_t size);
FILE *__find_unopened_file(void);

FILE *__find_unopened_file(void) {
    FILE *file;
    FILE *last;

    file = __files[2].next_file;
    while (file != 0) {
        if (file->mode.bits.file_kind == 0) {
            return file;
        }
        last = file;
        file = file->next_file;
    }
    file = malloc(sizeof(FILE));
    if (file != 0) {
        memset(file, 0, sizeof(FILE));
        file->is_dynamically_allocated = 1;
        last->next_file = file;
        return file;
    }
    return 0;
}

void __init_file(FILE *file, FileMode mode, char *buf, size_t size) {
    file->handle = 0;
    file->mode.bits = mode;
    file->state.io_state = 0;
    file->state.free_buffer = 0;
    file->state.eof = 0;
    file->state.error = 0;
    file->position = 0;
    if (size != 0) {
        setvbuf(file, buf, 2, size);
    } else {
        setvbuf(file, 0, 0, 0);
    }
    file->buffer_ptr = file->buffer;
    file->buffer_length = 0;
    if (file->mode.bits.file_kind == 1) {
        file->position_proc = __position_file;
        file->read_proc = __read_file;
        file->write_proc = __write_file;
        file->close_proc = __close_file;
    }
    file->idle_proc = 0;
}

void __close_all(void) {
    FILE *file;

    file = __files;
    __begin_critical_region(2);
    while (file != 0) {
        if (file->mode.bits.file_kind != 0) {
            fclose(file);
        }
        {
            FILE *current;

            current = file;
            file = file->next_file;
            if (current->is_dynamically_allocated != 0) {
                free(current);
            } else {
                current->mode.bits.file_kind = 3;
                if (file != 0 && file->is_dynamically_allocated != 0) {
                    current->next_file = 0;
                }
            }
        }
    }
    __end_critical_region(2);
}

s32 __flush_all(void) {
    s32 result;
    FILE *file;

    result = 0;
    file = __files;
    while (file != 0) {
        if (file->mode.bits.file_kind != 0) {
            if (fflush(file) != 0) {
                result = -1;
            }
        }
        file = file->next_file;
    }
    return result;
}

s32 __flush_line_buffered_output_files(void) {
    s32 result;
    FILE *file;

    file = __files;
    result = 0;
    while (file != 0) {
        if (file->mode.bits.file_kind != 0 && (file->mode.bits.buffer_mode & 1) && file->state.io_state == 1) {
            if (fflush(file) != 0) {
                result = -1;
            }
        }
        file = file->next_file;
    }
    return result;
}
