#include "types.h"
#include "msl/file_callbacks.h"


/* --- dol/__close_console.c --- */
/* --- dol/__close_console.c --- */
/* --- dol/__close_console.c --- */
// __close_console: returns a constant.
int __close_console(u32 handle) {
    return 0;
}

/* --- dol/__write_console.c --- */
extern u32 OSGetConsoleType(void *arg);
s32 lbl_801A6DE8 __attribute__((aligned(8)));
extern s32 InitializeUART(u32 arg);
extern s32 WriteUARTN(void *arg0, u32 arg1);
extern void __TRK_write_console(void *arg0, void *arg1, u32 *arg2, void *arg3);

int __write_console(u32 arg0, u8 *arg1, size_t *arg2, void (*arg3)(void)) {
    u32 flags = OSGetConsoleType((void *)arg0);
    if ((flags & 0x20000000) == 0) {
        s32 result = 0;
        if (lbl_801A6DE8 == 0) {
            result = InitializeUART(0xE100);
            if (result == 0) {
                lbl_801A6DE8 = 1;
            }
        }
        if (result != 0) {
            return 1;
        }
        if (WriteUARTN(arg1, *arg2) != 0) {
            *arg2 = 0;
            return 1;
        }
    }

    __TRK_write_console((void *)arg0, arg1, arg2, (void *)arg3);
    return 0;
}
