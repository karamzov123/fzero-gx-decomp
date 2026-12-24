#include "msl/file_io.h"
#include "types.h"

void __stdio_atexit(void);

extern void (*__stdio_exit)(void);


#include "msl/file.h"

void clearerr(FILE *file) {
    file->state.eof = 0;
    file->state.error = 0;
}

void __stdio_atexit(void) { __stdio_exit = __close_all; }
