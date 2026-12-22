#ifndef DOL_AVFILE_H
#define DOL_AVFILE_H

#include "types.h"
#include "dolphin/dvd.h"

/* A file opened through avfile.c. Kind 0 is a file on the disc; kind 1 is a resident file, which no code here opens. */
typedef struct AvFile {
    u32 kind;
    DVDFileInfo info;
    u8 pad_40[8];
} AvFile;

typedef s32 (*AvReadCallback)(DVDFileInfo *info, void *addr, s32 length, s32 offset);

void fn_80006AFC(void);
void fn_80006B30(AvReadCallback callback);
BOOL fn_80006B70(const char *path, AvFile *file);
BOOL fn_80006C2C(s32 entry, AvFile *file);
/* The next five leave their result unset for a resident file, as the original does. */
s32 fn_80006CE4(AvFile *file);
s32 fn_80006D1C(AvFile *file, void *addr, s32 length, s32 offset);
s32 fn_80006DAC(AvFile *file, void *addr, s32 length, s32 offset, DVDCallback callback, void *done, s32 prio);
u32 fn_80006DE8(AvFile *file);
u32 fn_80006DFC(AvFile *file);
void fn_80006E10(const char *path);
void fn_80006FE0(char *buf, u32 size);
s32 fn_8000700C(const char *path);

#endif
