#ifndef REL_MAIN_REL_LOAD_HANDLE_H
#define REL_MAIN_REL_LOAD_HANDLE_H

#include "dol/avfile.h"

/* An ARAM slot. flags: 0x80000000 being loaded, 0x40000000 file, 0x10000000 locked, 0x08000000 unnamed,
 * 0x04000000 archive. */
typedef struct LoadSlot {
    u32 flags;
    s32 id;
    u32 addr;
    u32 size;
} LoadSlot;

/* An opened file: kind 1 is a file already in ARAM (slot), else a DOL file */
typedef struct LoadHandle {
    s32 kind;
    AvFile file;
    LoadSlot slot;
} LoadHandle;

#endif
