#ifndef DOLPHIN_ARC_H
#define DOLPHIN_ARC_H

#include "types.h"

typedef struct ARCHandle {
    void *archiveStartAddr;
    void *FSTStart;
    void *fileStart;
    u32 entryNum;
    char *FSTStringStart;
    u32 FSTLength;
    u32 currDir;
} ARCHandle;

typedef struct ARCFileInfo {
    ARCHandle *handle;
    u32 startOffset;
    u32 length;
} ARCFileInfo;

typedef struct ARCHeader ARCHeader;

s32 fn_8006A3DC(ARCHeader *src, ARCHandle *dst);
s32 fn_8006A480(ARCHandle *handle, const char *path, ARCFileInfo *info);
void *fn_8006A998(ARCFileInfo *info);
u32 fn_8006A9AC(ARCFileInfo *info);
s32 fn_8006A9B4(ARCHandle *handle, const char *dirName);

#endif
