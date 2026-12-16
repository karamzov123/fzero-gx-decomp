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
    u32 data;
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
extern u32 OSAllocFromHeap(u32, u32);
extern u32 OSFreeToHeap(u32, u32);
extern u32 DVDOpen(void);
extern u32 DVDReadPrio(u32, u32, u32, u32, u32);
extern u32 DVDClose(void);

void fn_80071C04(AvDispTexObject *obj, AvDispTexEntry *entry) {
    if (obj->flags & 0x00200000) {
        obj->value = 0;
    } else if (entry == 0) {
        obj->value = 0;
    } else {
        fn_800718BC(obj, (u8 *)entry->data + obj->index * 16, entry);
    }
}

void fn_80071C64(u32 arg0) {
    OSAllocFromHeap(__OSCurrHeap, arg0);
}

void fn_80071C8C(u32 arg0) {
    OSFreeToHeap(__OSCurrHeap, arg0);
}

DVDFileInfo *fn_80071CB4(void) {
    return &lbl_8019E210;
}

void fn_80071CC0(void) {
    DVDOpen();
}

u32 fn_80071CE0(DVDFileInfo *file) {
    return file->length;
}

void fn_80071CE8(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    DVDReadPrio(arg0, arg1, arg2, arg3, 2);
}

void fn_80071D0C(void) {
    DVDClose();
}

void fn_80071D2C(void) {
}
