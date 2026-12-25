#ifndef DOL_AVFILE_H
#define DOL_AVFILE_H

#include "dolphin/os/OSModule.h"
#include "types.h"
#include "dolphin/dvd.h"

/* A file opened through avfile.c. Kind 0 is a file on the disc; kind 1 is a resident file, which no code here opens. */
typedef struct AvFile {
    u32 kind;
    DVDFileInfo info;
    u8 pad_40[8];
} AvFile;

typedef s32 (*AvReadCallback)(DVDFileInfo *info, void *addr, s32 length, s32 offset);

void av_file_init(void);
void av_file_set_read_func(AvReadCallback callback);
BOOL av_file_open(const char *path, AvFile *file);
BOOL av_file_fast_open(s32 entry, AvFile *file);
/* The next five leave their result unset for a resident file, as the original does. */
s32 av_file_close(AvFile *file);
s32 av_file_read(AvFile *file, OSModuleHeader *addr, s32 length, s32 offset);
s32 av_file_read_async(AvFile *file, void *addr, s32 length, s32 offset, DVDCallback callback, void *done, s32 prio);
u32 av_file_get_size(AvFile *file);
u32 av_file_get_start_addr(AvFile *file);
void av_file_change_dir(const char *path);
void av_file_get_current_dir(char *buf, u32 size);
s32 av_file_path_to_entrynum(const char *path);

#endif
