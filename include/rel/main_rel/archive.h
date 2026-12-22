#ifndef REL_MAIN_REL_ARCHIVE_H
#define REL_MAIN_REL_ARCHIVE_H

#include "types.h"
#include "dolphin/arc.h"
#include "rel/main_rel/globals.h"

// Each 0x6C-byte slot embeds the handle initialized by ARCInitHandle.
typedef struct ArchiveEntry {
    s32 active;
    u8 pad_4[0x48];
    ARCHandle handle;
    void *data;
} ArchiveEntry;

typedef struct {
    ArchiveEntry entries[64];
    u8 pad_1B00[0x14];
} ArchiveTable;
extern ArchiveTable lbl_1_bss_897AC;


extern uintptr_t lbl_1_bss_897A0;
extern u8 lbl_1_bss_8B2C0[0x20];
extern u32 lbl_1_data_40600;

#endif  // REL_MAIN_REL_ARCHIVE_H
