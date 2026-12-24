#ifndef DOL_TRK_CIRCLE_BUFFER_H
#define DOL_TRK_CIRCLE_BUFFER_H

#include "types.h"

/* The ring buffer of the debugger's serial drivers. */
typedef struct CircleBuffer {
    uintptr_t read_ptr;
    uintptr_t write_ptr;
    uintptr_t start_ptr;
    u32 size;
    u32 bytes_to_read;
    u32 bytes_to_write;
    u32 cs;
} CircleBuffer;

#endif
