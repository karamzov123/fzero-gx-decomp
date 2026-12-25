#ifndef GAME_LOAD_HANDLE_H
#define GAME_LOAD_HANDLE_H

#include "types.h"
#include "dol/avfile.h"

/* LoadSlot.flags */
#define LOAD_SLOT_ARCHIVE 0x4000000
#define LOAD_SLOT_NO_NAME 0x8000000  /* id is a number, not a file */
#define LOAD_SLOT_LOCKED 0x10000000
#define LOAD_SLOT_UNUSED_KIND 0x20000000  /* only the debug view knows it */
#define LOAD_SLOT_FILE 0x40000000
#define LOAD_SLOT_LOADING 0x80000000

/* An ARAM slot */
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
