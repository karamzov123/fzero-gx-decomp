#ifndef GAME_STORY_PROGRESS_H
#define GAME_STORY_PROGRESS_H

/* Story mode progress (main_rel .bss, defined in _prolog.c): story_mode.c drives it; the race code reads the
   chapter and difficulty, sel.c sets the port and mode when it starts a story race. Hand-owned. */
#include "types.h"

typedef struct StoryProgress {
    s8 chapter;
    s8 difficulty;
    s8 port;
    s8 cleared;
    s16 unk_4;
    s8 unk_6;
    s8 unk_7;
    s32 mode;
} StoryProgress;

extern StoryProgress lbl_1_bss_9C;

#endif
