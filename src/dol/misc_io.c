#include "types.h"

void __stdio_atexit(void);

extern void (*__stdio_exit)(void);

void __close_all(void);

struct fn_8008068C_Arg0 {
    u8 pad_0[0x9];
    u8 unk_9;
    u8 unk_A;
};

void clearerr(struct fn_8008068C_Arg0 *arg0) {
    arg0->unk_9 = 0;
    arg0->unk_A = 0;
}

void __stdio_atexit(void) { __stdio_exit = __close_all; }
