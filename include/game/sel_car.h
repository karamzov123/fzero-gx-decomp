#ifndef GAME_SEL_CAR_H
#define GAME_SEL_CAR_H

#include "types.h"
#include "layout_check.h"

/* One machine of the selection screen's preload table: 41 entries, allocated by sel.c. */
typedef struct SelCarEntry {
    u8 pad_0[0x324];
    s32 unk_324;
    u8 pad_328[0x440 - 0x328];
} SelCarEntry;

CHECK_SIZE(SelCarEntry, 0x440);

extern SelCarEntry *lbl_10_bss_49380;

#endif
