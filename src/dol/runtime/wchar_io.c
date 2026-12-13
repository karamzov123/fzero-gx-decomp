#include "types.h"
#include <types.h>


/* --- dol/__close_console.c --- */
/* --- dol/__close_console.c --- */
/* --- dol/__close_console.c --- */
// __close_console: returns a constant.

/* --- dol/__write_console.c --- */
extern u32 OSGetConsoleType(void *arg);
extern s32 InitializeUART(u32 arg);
extern s32 WriteUARTN(void *arg0, u32 arg1);
extern void __TRK_write_console(void *arg0, void *arg1, u32 *arg2, void *arg3);


/* --- dol/wchar_io.c --- */
typedef unsigned long __file_handle;

typedef unsigned long fpos_t;

typedef unsigned short wchar_t;

enum __file_kinds {
    __closed_file,
    __disk_file,
    __console_file,
    __unavailable_file,
};

enum __file_orientation {
    UNORIENTED,
    CHAR_ORIENTED,
    WIDE_ORIENTED,
};

typedef struct _file_modes {
    unsigned int open_mode : 2;
    unsigned int io_mode : 3;
    unsigned int buffer_mode : 2;
    unsigned int file_kind : 3;
    unsigned int file_orientation : 2;
    unsigned int binary_io : 1;
} file_modes;

typedef struct _file_states {
    unsigned int io_state : 3;
    unsigned int free_buffer : 1;
    unsigned char eof;
    unsigned char error;
} file_states;

typedef void (*__idle_proc)(void);

typedef int (*__pos_proc)(__file_handle file, fpos_t *position, int mode, __idle_proc idle_proc);

typedef int (*__io_proc)(__file_handle file, unsigned char *buff, size_t *count,
                         __idle_proc idle_proc);

typedef int (*__close_proc)(__file_handle file);

typedef struct _FILE {
    __file_handle handle;
    file_modes file_mode;
    file_states file_state;
    unsigned char is_dynamically_allocated;
    char char_buffer;
    char char_buffer_overflow;
    char ungetc_buffer[2];
    wchar_t ungetc_wide_buffer[2];
    unsigned long position;
    unsigned char *buffer;
    unsigned long buffer_size;
    unsigned char *buffer_ptr;
    unsigned long buffer_length;
    unsigned long buffer_alignment;
    unsigned long save_buffer_length;
    unsigned long buffer_position;
    __pos_proc position_fn;
    __io_proc read_fn;
    __io_proc write_fn;
    __close_proc close_fn;
    __idle_proc idle_fn;
    struct _FILE *next_file;
} FILE;

int fwide(FILE *file, int mode);

int fwide(FILE *file, int mode) {
    int orientation;
    int result;

    if (file == 0 || file->file_mode.file_kind == __closed_file) {
        return 0;
    }

    orientation = file->file_mode.file_orientation;
    switch (orientation) {
    case UNORIENTED:
        if (mode > 0) {
            file->file_mode.file_orientation = WIDE_ORIENTED;
        } else if (mode < 0) {
            file->file_mode.file_orientation = CHAR_ORIENTED;
        }
        result = mode;
        break;
    case WIDE_ORIENTED:
        result = 1;
        break;
    case CHAR_ORIENTED:
        result = -1;
        break;
    }

    return result;
}
