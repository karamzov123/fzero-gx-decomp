#ifndef GAME_SEL_CAR_H
#define GAME_SEL_CAR_H

#include "types.h"
#include "layout_check.h"

typedef struct SelCarModel {
    void *unread_ptr;
    void *archive;
    u32 unread_word;
} SelCarModel;

/* One machine of the selection screen's preload table: 41 entries, allocated by sel.c. The object
 * that is on screen has the same layout (ghost.c GCar). */
typedef struct SelCarEntry {
    u8 pad_0[0x324];
    s32 archive_id;
    u8 pad_328[0x334 - 0x328];
    SelCarModel models[3];      /* 0x334 */
    u8 pad_358[0x37C - 0x358];
    void *color_textures[4];           /* by sel_car_color */
    u8 lod_mask;              /* 0x38C */
    u8 pad_38D[0x3B8 - 0x38D];
    s16 cv;            /* 0x3B8 */
    u8 pad_3BA[0x440 - 0x3BA];
} SelCarEntry;

CHECK_SIZE(SelCarEntry, 0x440);

extern SelCarEntry *sel_car_models;

#endif
