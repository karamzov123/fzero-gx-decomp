#ifndef REL_STORY_STORY_MODE_B_API_H
#define REL_STORY_STORY_MODE_B_API_H

#include "types.h"
#include "game/race_state.h"
#include "game/story/story_mode_types.h"

/* rel/story/story_mode_b.c */
void Scenario_Init(StoryContext *context, StoryTrigger *triggers, RaceState *race);
void Scenario_Main(StoryContext *context);
void Scenario_Disp(void *context);

#endif
