#ifndef FZGX_TRK_BUFFER_H
#define FZGX_TRK_BUFFER_H

#include "types.h"

/* A MetroTRK message buffer. The debugger library has three (gTRKMsgBufs). */
typedef struct TRKBuffer {
    u32 mutex;
    BOOL isInUse;
    u32 length;
    u32 position;
    u8 data[0x800 + 0x80];
} TRKBuffer;

#endif
