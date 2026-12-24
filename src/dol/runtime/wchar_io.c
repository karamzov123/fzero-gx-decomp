#include "types.h"
#include <types.h>


/* --- dol/__close_console.c --- */
/* --- dol/__close_console.c --- */
/* --- dol/__close_console.c --- */
// __close_console: returns a constant.

/* --- dol/__write_console.c --- */
extern u32 OSGetConsoleType(void);


/* --- dol/wchar_io.c --- */
#include "msl/file.h"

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

int fwide(FILE *file, int mode);

int fwide(FILE *file, int mode) {
    int orientation;
    int result;

    if (file == 0 || file->mode.bits.file_kind == __closed_file) {
        return 0;
    }

    orientation = file->mode.bits.file_orientation;
    switch (orientation) {
    case UNORIENTED:
        if (mode > 0) {
            file->mode.bits.file_orientation = WIDE_ORIENTED;
        } else if (mode < 0) {
            file->mode.bits.file_orientation = CHAR_ORIENTED;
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
