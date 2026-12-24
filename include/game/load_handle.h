#ifndef GAME_LOAD_HANDLE_H
#define GAME_LOAD_HANDLE_H

#include "types.h"
#include "dol/avfile.h"

/* An ARAM slot. flags: 0x80000000 being loaded, 0x40000000 file, 0x10000000 locked, 0x08000000 unnamed,
 * 0x04000000 archive. */
typedef struct LoadSlot {
    u32 flags;
    s32 id;
    u32 addr;
    u32 size;
} LoadSlot;

/* A file opened with load_open: kind 1 is a file already in ARAM (slot), any other kind a file on the disc. */
typedef struct LoadHandle {
    s32 kind;
    AvFile file;
    LoadSlot slot;
} LoadHandle; /* 0x5C */

#endif
