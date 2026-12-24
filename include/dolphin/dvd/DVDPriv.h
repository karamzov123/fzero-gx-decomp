#ifndef DOLPHIN_DVD_DVDPRIV_H
#define DOLPHIN_DVD_DVDPRIV_H

#include "types.h"

/* What the disc library shares between its files, OS.c and the file system loader. */
typedef struct DVDBB2 {
    u32 bootFilePosition;
    u32 FSTPosition;
    u32 FSTLength;
    u32 FSTMaxLength;
    void *FSTAddress;
    u32 userPosition;
    u32 userLength;
    u32 padding0;
} DVDBB2;

typedef struct DVDDriveInfo {
    u16 revisionLevel;
    u16 deviceCode;
    u32 releaseDate;
    u8 padding[24];
} DVDDriveInfo;

#endif
