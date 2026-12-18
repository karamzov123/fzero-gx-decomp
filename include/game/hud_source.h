#ifndef GAME_HUD_SOURCE_H
#define GAME_HUD_SOURCE_H

#include "types.h"

/* Values a story mission hands to the HUD and the background: mission action 17 sets one member at a time and the
 * readers skip the members that are still null. */
typedef struct HudSource {
    s32 *unk_0;   /* a mission timer */
    f32 *unk_4;   /* a car's unk_17C */
    u8 *unk_8;    /* a car's unk_49C */
    u8 *unk_C;    /* the mission's course */
    u32 unk_10;
    f32 *unk_14;
} HudSource;

extern HudSource lbl_1_bss_84;

#endif
