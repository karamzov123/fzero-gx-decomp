#ifndef GAME_SEL_CAR_H
#define GAME_SEL_CAR_H

#include "types.h"
#include "layout_check.h"

typedef struct SelCarModel {
    void *unk_0;
    void *unk_4;
    u32 unk_8;
} SelCarModel;

/* One machine of the selection screen's preload table: 41 entries, allocated by sel.c. The object
 * that is on screen has the same layout (ghost.c GCar). */
typedef struct SelCarEntry {
    u8 pad_0[0x324];
    s32 unk_324;
    u8 pad_328[0x334 - 0x328];
    SelCarModel models[3];      /* 0x334 */
    u8 pad_358[0x37C - 0x358];
    void *unk_37C[4];           /* one per light setting */
    u8 light_mask;              /* 0x38C */
    u8 pad_38D[0x3B8 - 0x38D];
    s16 light_param;            /* 0x3B8 */
    u8 pad_3BA[0x440 - 0x3BA];
} SelCarEntry;

CHECK_SIZE(SelCarEntry, 0x440);

extern SelCarEntry *lbl_10_bss_49380;

#endif
