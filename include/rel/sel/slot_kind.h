#ifndef REL_SEL_SLOT_KIND_H
#define REL_SEL_SLOT_KIND_H

#include "types.h"

/* What each of the four selection slots holds. */
typedef struct SelPilotViewLoadState {
    u8 pad_0[0x12];
    s8 load_state;
    u8 pad_13[0x1];
} SelPilotViewLoadState;
#define PILOT_VIEW_LOADED 4 /* load_state: the only value that is tested */
extern SelPilotViewLoadState sel_pilot_view_load_states[4];

#endif
