#ifndef REL_MAIN_REL_SELECTION_ROW_H
#define REL_MAIN_REL_SELECTION_ROW_H
#include "types.h"

/* Partial physical view, not a claim about field semantics.
 * Retail 0x440 indexing and widths are independently witnessed by
 * car_test_update, sels_load_car_models and game_customize_exit. Unknown bytes are never initialized
 * or used to force compiler layout; preserve their storage in this view.
 */
typedef struct FZGXSelectionRow {
    u8 start_to_index[0x324];
    s32 archive_id;
    u8 kind_to_part_mtxs[0xC];
    u32 lod_0_models;
    u8 lod_0_info_to_tex[0x54];
    u8 lod_mask;
    u8 unused_after_lod_mask[3];
    u32 flags;
    u8 drivers_to_vtx_percent[0x24];
    s16 cv;
    u8 lod_to_end[0x86];
} FZGXSelectionRow;

typedef char FZGXSelectionRow_stride_check[(sizeof(FZGXSelectionRow) == 0x440) ? 1 : -1];
#endif
