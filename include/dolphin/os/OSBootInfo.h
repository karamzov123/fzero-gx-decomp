#ifndef DOLPHIN_OS_OSBOOTINFO_H
#define DOLPHIN_OS_OSBOOTINFO_H

#include "types.h"
#include "dolphin/dvd.h"

/* What the boot ROM leaves at the start of memory. */
typedef struct OSBootInfo {
    DVDDiskID DVDDiskID;
    u32 magic;
    u32 version;
    u32 memorySize;
    u32 consoleType;
    void *arenaLo;
    void *arenaHi;
    void *FSTLocation;
    u32 FSTMaxLength;
} OSBootInfo;

#endif
