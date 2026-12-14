#ifndef REL_MAIN_REL_SELECTION_STATE_H
#define REL_MAIN_REL_SELECTION_STATE_H

#include "types.h"
#include "version.h"

/* Selection display state from the module BSS base at lbl_1_bss_8E518.
 * Field suffixes use USA offsets. PAL inserts four pointers after unk_0. */
typedef struct {
    u32 unk_0;
#if VERSION == VERSION_PAL
    void *name_tables[4]; /* full-width and ASCII letters of the language, upper and lower case */
#endif
    u8 unk_4;
    u8 unk_5;
    u8 pad_6[6];
    u8 unk_C;
    u8 pad_D[3];
    u32 unk_10;
    u8 unk_14;
    f32 unk_18;
    f32 unk_1c;
    s32 unk_20;
    u32 unk_24;
    u32 unk_28;
    u32 unk_2c;
    u8 unk_30;
    u8 pad_31[0xF];
    u8 unk_40;
    u8 unk_41;
    u8 pad_42[2];
    u32 unk_44;
    u32 unk_48;
} SelectionState;

extern SelectionState lbl_1_bss_8E518;

static inline s32 clampSelectionTop(s32 value, u8 visibleCount) {
    if (value < 0) {
        return 0;
    }
    if (value > 10 - visibleCount) {
        value = 10 - visibleCount;
    }
    return value;
}

#endif
