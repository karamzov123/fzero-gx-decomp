#ifndef REL_MAIN_REL_RANK_ENTRIES_H
#define REL_MAIN_REL_RANK_ENTRIES_H

#include "types.h"

typedef struct {
    u32 unk_0;
    u32 unk_4;
    char name[0x10];
    u16 unk_18;
    u8 unk_1A;
    u8 unk_1B;
    u8 unk_1C;
    u8 unk_1D;
    u8 unk_1E;
    u8 unk_1F;
    u8 unk_20;
    u8 pad_21[7];
    f64 pad_28;
    u8 flag;
    u8 pad_31[7];
} RankEntry;

typedef struct {
    RankEntry entries[10];
    /* The remaining retail storage has no recovered field layout. */
    u8 unrecovered[0x248];
} Obj_1_bss_8EF68;

extern Obj_1_bss_8EF68 lbl_1_bss_8EF68;

#endif
