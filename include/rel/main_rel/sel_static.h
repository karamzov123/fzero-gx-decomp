#ifndef REL_MAIN_REL_SEL_STATIC_H
#define REL_MAIN_REL_SEL_STATIC_H

#include "types.h"
#include "rel/main_rel/globals.h"

typedef struct {
    u8 pad_0[0x4];
    s16 needed;
    u8 pad_6[0x8];
    s16 id;
    u8 pad_10[4];
    u8 selection;
    u8 pad_15[0xB];
} MachineMenuSlot;

typedef struct {
    MachineMenuSlot slots[4];
    u8 pad_80[0x14];
    u32 flags;
    u32 mask;
    u8 pad_9C[0x3];
    u8 level[4];
} MachineMenu;

typedef struct {
    s16 state;
    u8 pad_2[0x1A];
} MachinePlayerState;

// Registered by fn_1_12D354 and cleared by the archive handle lookup code.
typedef struct {
    void *key;
    s32 handle;
} ArchiveHandleEntry;

typedef struct {
    ArchiveHandleEntry entries[12];
} Obj_1_bss_8B56C;
extern Obj_1_bss_8B56C lbl_1_bss_8B56C;

typedef struct {
    u32 colors[4][4][3];
} Obj_1_bss_8B2E0;

extern Obj_1_bss_8B2E0 lbl_1_bss_8B2E0;
extern struct MachineRecord *lbl_1_bss_8B5EC;
extern const char *lbl_1_data_407BC[3];
extern char lbl_1_data_40A7C[23];
extern char lbl_1_data_40BC0[19];

#endif  // REL_MAIN_REL_SEL_STATIC_H
