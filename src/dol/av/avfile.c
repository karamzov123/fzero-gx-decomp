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
u8 lbl_8015BD40[256];

AvReadCallback lbl_801A6708;
u32 lbl_801A6704;
char **lbl_801A6700;
u32 lbl_801A66FC;
u32 lbl_801A66F8;

s32 fn_80006B4C(DVDFileInfo *info, void *addr, s32 length, s32 offset);
void fn_80006BDC(const char *fmt, ...);
BOOL fn_80006C4C(s32 entry, AvFile *file);

void fn_80006AFC(void) {
    strcpy((char *)lbl_8015BD40, "/");
    fn_80006B30(0);
}

void fn_80006B30(AvReadCallback callback) {
    lbl_801A6708 = callback != 0 ? callback : fn_80006B4C;
}

s32 fn_80006B4C(DVDFileInfo *info, void *addr, s32 length, s32 offset) {
    return DVDReadPrio(info, addr, length, offset, 2);
}

BOOL fn_80006B70(const char *path, AvFile *file) {
    fn_80006BDC("file:%s\n", path);
    fn_80006BDC("open from DVD...");
    file->kind = 0;
    return DVDOpen(path, &file->info);
}

void fn_80006BDC(const char *fmt, ...) {
}

BOOL fn_80006C2C(s32 entry, AvFile *file) {
    return fn_80006C4C(entry, file);
}

BOOL fn_80006C4C(s32 entry, AvFile *file) {
    BOOL result = 0;

    if (entry < 0) {
        return 0;
    }

    fn_80006BDC("entry num:%08x\n", entry);
    if ((entry & 0x7fff0000) == 0) {
        fn_80006BDC("open from DVD...");
        result = DVDFastOpen(entry, &file->info);
        if (result != 0) {
            file->kind = 0;
        }
    }

    return result;
}

s32 fn_80006CE4(AvFile *file) {
    s32 result;

    if ((s32)file->kind != FILE_RESIDENT) {
        result = DVDClose(&file->info);
    }
    return result;
}

s32 fn_80006D1C(AvFile *file, void *addr, s32 length, s32 offset) {
    s32 result;

    if ((s32)file->kind != FILE_RESIDENT) {
        fn_80006BDC("reading from DVD...", addr);
        result = lbl_801A6708(&file->info, addr, length, offset);
    }
    fn_80006BDC("done(%x bytes).\n", result);
    return result;
}

/* The result is kept in the unused `done` parameter: retail holds it in r8. */
s32 fn_80006DAC(AvFile *file, void *addr, s32 length, s32 offset, DVDCallback callback, void *done, s32 prio) {
    if ((s32)file->kind != FILE_RESIDENT) {
        done = (void *)DVDReadAsyncPrio(&file->info, addr, length, offset, callback, 2);
    }
    return (s32)done;
}

u32 fn_80006DE8(AvFile *file) {
    u32 length;

    if ((s32)file->kind != FILE_RESIDENT) {
        length = file->info.length;
    }
    return length;
}

u32 fn_80006DFC(AvFile *file) {
    u32 start;

    if ((s32)file->kind != FILE_RESIDENT) {
        start = file->info.startAddr;
    }
    return start;
}

void fn_80006E10(const char *path) {
    u8 *p_lbl_8015BD40;
    u8 *v0;
    s32 v2;

    v0 = (u8 *)path;
    DVDChangeDir((char *)path);
    p_lbl_8015BD40 = lbl_8015BD40;
    while (*v0 != 0) {
        if (*v0 == '/') {
            for (v2 = 1; v2 < strlen((const char *)v0) + 1; v2++) {
                if (v0[v2] != '/') {
                    strcpy((char *)lbl_8015BD40, (const char *)&v0[v2 - 1]);
                    v0 += v2;
                    break;
                }
            }
        } else if (strncmp((const char *)v0, "..", 2) == 0) {
            for (v2 = strlen((const char *)lbl_8015BD40) - 1; v2 >= 0; v2--) {
                if (lbl_8015BD40[v2] == '/') {
                    lbl_8015BD40[v2] = 0;
                    v0 += 2;
                    break;
                }
            }
            if (lbl_8015BD40[0] == 0) {
                strcpy((char *)lbl_8015BD40, "/");
            }
        } else {
            if (lbl_8015BD40[0] != '/' || p_lbl_8015BD40[1] != 0) {
                strcat((char *)lbl_8015BD40, "/");
            }
            strcat((char *)lbl_8015BD40, (const char *)v0);
            v0 += strlen((const char *)v0);
        }
        if (p_lbl_8015BD40[0] != '/' || p_lbl_8015BD40[1] != 0) {
            v2 = strlen((const char *)lbl_8015BD40) - 1;
            if (lbl_8015BD40[v2] == '/') {
                lbl_8015BD40[v2] = 0;
            }
        }
    }
}

void fn_80006FE0(char *buf, u32 size) {
    strncpy(buf, (const char *)lbl_8015BD40, size);
}

/* The file name and a message of a function the linker removed (FileReadAsync). */
char lbl_80122118[] = "avfile.c";
char lbl_80122124[] = "FileReadAsync Buffer Over.\n";

s32 fn_8000700C(const char *path) {
    char buf[0x88];
    s32 result;
    s32 i;
    const u8 *p = (const u8 *)path;

    if (lbl_801A66F8 == 0) {
        result = DVDConvertPathToEntrynum(path);
    } else {
        if (lbl_801A6704 == 0) {
            OSPanic(lbl_80122118, 749, "no initialize entrynum_buffer");
        }
        if (p[0] == '/') {
            for (i = 1; i < strlen(path) + 1; i++) {
                if (p[i] != '/') {
                    strcpy(buf, &path[i - 1]);
                    break;
                }
            }
        } else {
            strcpy(buf, (const char *)lbl_8015BD40);
            if (lbl_8015BD40[0] != '/' || lbl_8015BD40[1] != 0) {
                strcat(buf, "/");
            }
            strcat(buf, path);
        }
        fn_80006BDC("filename:%s\n", path);
        fn_80006BDC("nowdir  :%s\n", lbl_8015BD40);
        fn_80006BDC("fullname:%s\n", buf);
        i = 0;
        result = -1;
        for (; i < (s32)lbl_801A66FC; i++) {
            if (strcmp(lbl_801A6700[i], buf) == 0) {
                result = i | 0x7FFF0000;
                break;
            }
        }
        fn_80006BDC("%s -> %08x\n", buf, result | 0x7FFF0000);
    }
    return result;
}
