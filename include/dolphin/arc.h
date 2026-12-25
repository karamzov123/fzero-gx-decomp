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

/* An archive starts with this header; the entries (12 bytes each) and the name table follow. */
struct ARCHeader {
    u32 magic;
    u32 fstStart;
    u32 fstSize;
    u32 fileStart;
};

typedef struct ARCEntry {
    u32 isDirAndStringOff;
    u32 parentOrPosition;
    u32 nextEntryOrLength;
} ARCEntry;

s32 ARCInitHandle(ARCHeader *src, ARCHandle *dst);
s32 ARCOpen(ARCHandle *handle, const char *path, ARCFileInfo *info);
void *ARCGetStartAddrInMem(ARCFileInfo *info);
u32 ARCGetLength(ARCFileInfo *info);
s32 ARCChangeDir(ARCHandle *handle, const char *dirName);

#endif
