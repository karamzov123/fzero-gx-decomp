#include "types.h"

void __stdio_atexit(void);

extern void (*__stdio_exit)(void);

void __close_all(void);

struct FILE {
    u8 pad_0[0x9];
    u8 eof;
    u8 error;
};

void clearerr(struct FILE *file) {
    file->eof = 0;
    file->error = 0;
}

void __stdio_atexit(void) { __stdio_exit = __close_all; }
