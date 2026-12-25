#ifndef DOL_TRK_CIRCLE_BUFFER_H
#define DOL_TRK_CIRCLE_BUFFER_H

#include "types.h"

struct MWCriticalSection {
    u32 interrupt_state;
};

/* The ring buffer of the debugger's serial drivers. */
typedef struct CircleBuffer {
    uintptr_t read_ptr;
    uintptr_t write_ptr;
    uintptr_t start_ptr;
    u32 size;
    u32 bytes_to_read;
    u32 bytes_to_write;
    struct MWCriticalSection cs;
} CircleBuffer;

#endif
