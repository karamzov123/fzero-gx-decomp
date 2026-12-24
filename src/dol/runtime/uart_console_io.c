#include "types.h"
#include "msl/file_callbacks.h"


/* --- dol/__close_console.c --- */
/* --- dol/__close_console.c --- */
/* --- dol/__close_console.c --- */
/* --- dol/__write_console.c --- */
extern u32 OSGetConsoleType(void);
s32 uart_console_initialized __attribute__((aligned(8)));
extern s32 InitializeUART(u32 baud_rate);
extern s32 WriteUARTN(const void *buf, unsigned long len);
extern s32 __TRK_write_console(void *handle, void *buffer, size_t *count, void *idle);

static int __init_uart_console(void);

int __write_console(u32 handle, u8 *buffer, size_t *count, void (*idle)(void)) {
    if ((OSGetConsoleType() & 0x20000000) == 0) {
        if (__init_uart_console() != 0) {
            return 1;
        }

        if (WriteUARTN(buffer, *count) != 0) {
            *count = 0;
            return 1;
        }
    }

    __TRK_write_console((void *)handle, buffer, count, (void *)idle);
    return 0;
}

// __close_console: returns a constant.
int __close_console(u32 handle) {
    return 0;
}

static int __init_uart_console(void) {
    int result = 0;

    if (uart_console_initialized == 0) {
        result = InitializeUART(0xE100);

        if (result == 0) {
            uart_console_initialized = 1;
        }
    }

    return result;
}
