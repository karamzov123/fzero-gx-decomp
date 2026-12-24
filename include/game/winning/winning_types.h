#ifndef GAME_WINNING_WINNING_TYPES_H
#define GAME_WINNING_WINNING_TYPES_H

#include "types.h"

typedef struct WinningTimeline {
    u32 unread_word;
    s32 thanks_frame;
    s32 unlock_notice_frame;
    s32 unlock_notice_shown_frame;
    s32 exit_at;
} WinningTimeline;

#endif
