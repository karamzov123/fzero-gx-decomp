#ifndef GAME_STORY_PROGRESS_H
#define GAME_STORY_PROGRESS_H

/* Story mode progress (main_rel .bss, defined in _prolog.c): story_mode.c drives it; the race code reads the
   chapter and difficulty, sel.c sets the port and mode when it starts a story race. Hand-owned. */
#include "types.h"

typedef struct StoryProgress {
    s8 chapter;
    s8 difficulty;
    s8 port;
    s8 save_state;
    s16 car;
    s8 rival_car;
    s8 show_rank_tags;
    s32 return_submode;
} StoryProgress;

extern StoryProgress story_progress;

#endif
