#ifndef REL_SEL_SLOT_KIND_H
#define REL_SEL_SLOT_KIND_H

#include "types.h"

/* What each of the four selection slots holds. */
typedef struct SelSlotKind {
    u8 pad_0[0x12];
    s8 kind;
    u8 pad_13[0x1];
} SelSlotKind;
extern SelSlotKind lbl_10_bss_5560C[4];

#endif
