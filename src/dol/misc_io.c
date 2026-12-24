#include "types.h"

void __stdio_atexit(void);

extern void (*__stdio_exit)(void);

void __close_all(void);

#include "msl/file.h"

void clearerr(FILE *file) {
    file->state.eof = 0;
    file->state.error = 0;
}

void __stdio_atexit(void) { __stdio_exit = __close_all; }
