/* Small wrappers between the loader and the display code: texture binding, the heap and one DVD file. */
#include "types.h"
#include "dolphin/os/OSAlloc.h"

typedef struct AvDispTexObject {
    u32 flags;
    u16 index;
    u16 pad06;
    u32 value;
} AvDispTexObject;

typedef struct AvDispTexEntry {
    u32 pad00;
    void *data;
} AvDispTexEntry;

/* SDK DVDFileInfo. */
typedef struct DVDFileInfo {
    u8 block[0x30];
    u32 startAddr;
    u32 length;
    void *callback;
} DVDFileInfo;

DVDFileInfo lbl_8019E210;


extern void fn_800718BC(AvDispTexObject *, void *, AvDispTexEntry *);
extern BOOL DVDOpen(const char *path, DVDFileInfo *file);
extern s32 DVDReadPrio(DVDFileInfo *file, void *buffer, s32 length, s32 offset, s32 priority);
extern BOOL DVDClose(DVDFileInfo *file);

void fn_80071C04(AvDispTexObject *obj, AvDispTexEntry *entry) {
    if (obj->flags & 0x00200000) {
        obj->value = 0;
    } else if (entry == 0) {
        obj->value = 0;
    } else {
        fn_800718BC(obj, (u8 *)entry->data + obj->index * 16, entry);
    }
}

void *fn_80071C64(u32 size) {
    return OSAllocFromHeap(__OSCurrHeap, size);
}

void fn_80071C8C(void *ptr) {
    OSFreeToHeap(__OSCurrHeap, ptr);
}

DVDFileInfo *fn_80071CB4(void) {
    return &lbl_8019E210;
}

BOOL fn_80071CC0(const char *path, DVDFileInfo *file) {
    return DVDOpen(path, file);
}

u32 fn_80071CE0(DVDFileInfo *file) {
    return file->length;
}

s32 fn_80071CE8(DVDFileInfo *file, void *buffer, s32 length, s32 offset) {
    return DVDReadPrio(file, buffer, length, offset, 2);
}

BOOL fn_80071D0C(DVDFileInfo *file) {
    return DVDClose(file);
}

void fn_80071D2C(DVDFileInfo *file) {
}
