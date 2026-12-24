#ifndef GAME_HUD_SOURCE_H
#define GAME_HUD_SOURCE_H

#include "types.h"

struct CarProgress;

/* Values a story mission hands to the HUD and the background: mission action 17 sets one member at a time and the
 * readers skip the members that are still null. */
typedef struct HudSource {
    s32 *timer;   /* a mission timer */
    f32 *speed;   /* a car's unk_17C */
    struct CarProgress *progress;    /* a car's progress record */
    u8 *race_state;    /* the mission's course */
    u32 speed_target_or_slot;
    f32 *anim_time_offset;
} HudSource;

extern HudSource hud_story_source;

#endif
