#include "types.h"
#include "dol/avfile.h"
#include "msl/string.h"
#include "dolphin/os/OSError.h"

#define FILE_RESIDENT 1

extern s32 DVDReadPrio(DVDFileInfo *info, void *addr, s32 length, s32 offset, s32 prio);
extern BOOL DVDOpen(const char *path, DVDFileInfo *info);
extern BOOL DVDFastOpen(s32 entry, DVDFileInfo *info);
extern BOOL DVDClose(DVDFileInfo *info);
extern BOOL DVDReadAsyncPrio(DVDFileInfo *info, void *addr, s32 length, s32 offset, DVDCallback callback, s32 prio);
extern BOOL DVDChangeDir(char *);
extern s32 DVDConvertPathToEntrynum(const char *);
u8 av_file_current_dir[256];

AvReadCallback av_file_read_func;
u32 av_file_entrynum_buffer;
char **av_file_entry_paths;
u32 av_file_entry_count;
u32 av_file_entrynum_buffer_enabled;

s32 av_file_default_read(DVDFileInfo *info, void *addr, s32 length, s32 offset);
void av_file_debug_print(const char *fmt, ...);
BOOL av_file_open_entrynum(s32 entry, AvFile *file);

void av_file_init(void) {
    strcpy((char *)av_file_current_dir, "/");
    av_file_set_read_func(0);
}

void av_file_set_read_func(AvReadCallback callback) {
    av_file_read_func = callback != 0 ? callback : av_file_default_read;
}

s32 av_file_default_read(DVDFileInfo *info, void *addr, s32 length, s32 offset) {
    return DVDReadPrio(info, addr, length, offset, 2);
}

BOOL av_file_open(const char *path, AvFile *file) {
    av_file_debug_print("file:%s\n", path);
    av_file_debug_print("open from DVD...");
    file->kind = 0;
    return DVDOpen(path, &file->info);
}

void av_file_debug_print(const char *fmt, ...) {
}

BOOL av_file_fast_open(s32 entry, AvFile *file) {
    return av_file_open_entrynum(entry, file);
}

BOOL av_file_open_entrynum(s32 entry, AvFile *file) {
    BOOL result = 0;

    if (entry < 0) {
        return 0;
    }

    av_file_debug_print("entry num:%08x\n", entry);
    if ((entry & 0x7fff0000) == 0) {
        av_file_debug_print("open from DVD...");
        result = DVDFastOpen(entry, &file->info);
        if (result != 0) {
            file->kind = 0;
        }
    }

    return result;
}

s32 av_file_close(AvFile *file) {
    s32 result;

    if ((s32)file->kind != FILE_RESIDENT) {
        result = DVDClose(&file->info);
    }
    return result;
}

s32 av_file_read(AvFile *file, void *addr, s32 length, s32 offset) {
    s32 result;

    if ((s32)file->kind != FILE_RESIDENT) {
        av_file_debug_print("reading from DVD...", addr);
        result = av_file_read_func(&file->info, addr, length, offset);
    }
    av_file_debug_print("done(%x bytes).\n", result);
    return result;
}

/* The result is kept in the unused `done` parameter: retail holds it in r8. */
s32 av_file_read_async(AvFile *file, void *addr, s32 length, s32 offset, DVDCallback callback, void *done, s32 prio) {
    if ((s32)file->kind != FILE_RESIDENT) {
        done = (void *)DVDReadAsyncPrio(&file->info, addr, length, offset, callback, 2);
    }
    return (s32)done;
}

u32 av_file_get_size(AvFile *file) {
    u32 length;

    if ((s32)file->kind != FILE_RESIDENT) {
        length = file->info.length;
    }
    return length;
}

u32 av_file_get_start_addr(AvFile *file) {
    u32 start;

    if ((s32)file->kind != FILE_RESIDENT) {
        start = file->info.startAddr;
    }
    return start;
}

void av_file_change_dir(const char *path) {
    u8 *currentDir;
    u8 *path_cursor;
    s32 i;

    path_cursor = (u8 *)path;
    DVDChangeDir((char *)path);
    currentDir = av_file_current_dir;
    while (*path_cursor != 0) {
        if (*path_cursor == '/') {
            for (i = 1; i < strlen((const char *)path_cursor) + 1; i++) {
                if (path_cursor[i] != '/') {
                    strcpy((char *)av_file_current_dir, (const char *)&path_cursor[i - 1]);
                    path_cursor += i;
                    break;
                }
            }
        } else if (strncmp((const char *)path_cursor, "..", 2) == 0) {
            for (i = strlen((const char *)av_file_current_dir) - 1; i >= 0; i--) {
                if (av_file_current_dir[i] == '/') {
                    av_file_current_dir[i] = 0;
                    path_cursor += 2;
                    break;
                }
            }
            if (av_file_current_dir[0] == 0) {
                strcpy((char *)av_file_current_dir, "/");
            }
        } else {
            if (av_file_current_dir[0] != '/' || currentDir[1] != 0) {
                strcat((char *)av_file_current_dir, "/");
            }
            strcat((char *)av_file_current_dir, (const char *)path_cursor);
            path_cursor += strlen((const char *)path_cursor);
        }
        if (currentDir[0] != '/' || currentDir[1] != 0) {
            i = strlen((const char *)av_file_current_dir) - 1;
            if (av_file_current_dir[i] == '/') {
                av_file_current_dir[i] = 0;
            }
        }
    }
}

void av_file_get_current_dir(char *buf, u32 size) {
    strncpy(buf, (const char *)av_file_current_dir, size);
}

/* The file name and a message of a function the linker removed (FileReadAsync). */
char av_file_str_avfile_c[] = "avfile.c";
char av_file_str_read_buffer_over[] = "FileReadAsync Buffer Over.\n";

s32 av_file_path_to_entrynum(const char *path) {
    char buf[0x88];
    s32 result;
    s32 i;
    const u8 *p = (const u8 *)path;

    if (av_file_entrynum_buffer_enabled == 0) {
        result = DVDConvertPathToEntrynum(path);
    } else {
        if (av_file_entrynum_buffer == 0) {
            OSPanic(av_file_str_avfile_c, 749, "no initialize entrynum_buffer");
        }
        if (p[0] == '/') {
            for (i = 1; i < strlen(path) + 1; i++) {
                if (p[i] != '/') {
                    strcpy(buf, &path[i - 1]);
                    break;
                }
            }
        } else {
            strcpy(buf, (const char *)av_file_current_dir);
            if (av_file_current_dir[0] != '/' || av_file_current_dir[1] != 0) {
                strcat(buf, "/");
            }
            strcat(buf, path);
        }
        av_file_debug_print("filename:%s\n", path);
        av_file_debug_print("nowdir  :%s\n", av_file_current_dir);
        av_file_debug_print("fullname:%s\n", buf);
        i = 0;
        result = -1;
        for (; i < (s32)av_file_entry_count; i++) {
            if (strcmp(av_file_entry_paths[i], buf) == 0) {
                result = i | 0x7FFF0000;
                break;
            }
        }
        av_file_debug_print("%s -> %08x\n", buf, result | 0x7FFF0000);
    }
    return result;
}
