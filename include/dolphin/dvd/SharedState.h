#ifndef DOLPHIN_DVD_SHARED_STATE_H
#define DOLPHIN_DVD_SHARED_STATE_H

#include <dolphin/dvd.h>
#include <dolphin/os/OSAlarm.h>

typedef struct DVDLowBuffer {
    void *addr;
    u32 length;
    u32 offset;
} DVDLowBuffer;

/* The drive block is shared with OS initialization. */
extern DVDCommandBlock __OSDriveBlock;

#endif
