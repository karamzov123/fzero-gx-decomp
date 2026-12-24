#ifndef GAME_HUD_SOURCE_H
#define GAME_HUD_SOURCE_H

#include "types.h"
#include "game/race_state.h"
#include "game/main_rel/car_progress.h"

struct CarProgress;

/* Values a story mission hands to the HUD and the background: mission action 17 sets one member at a time and the
 * readers skip the members that are still null. */
typedef struct HudSource {
    s32 *timer;   /* a mission timer */
    f32 *speed;   /* CarBody.speed of a car */
    CarProgress *progress;
    RaceState *race_state;
    u32 speed_target_or_slot;
    f32 *anim_time_offset;
} HudSource;

extern HudSource hud_story_source;

#endif
