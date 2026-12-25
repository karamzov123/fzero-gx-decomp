#ifndef GAME_PLAYER_WAIT_H
#define GAME_PLAYER_WAIT_H

#include "types.h"
#include "layout_check.h"

/* PlayerWait.state */
enum {
    PLAYER_CHOOSING = 0,
    PLAYER_DECIDING = 1, /* the pilot moves; A skips it */
    PLAYER_READY = 2,
};

/* what a player's selection is waiting for: once wait_test passes, wait_done runs */
typedef struct PlayerWait {
    s16 state;
    u32 wait_frames;
    u8 waiting;
    u8 pad_9[3];
    u8 (*wait_test)(struct PlayerWait *, uintptr_t);
    uintptr_t wait_test_arg;
    s32 (*wait_done)(struct PlayerWait *, uintptr_t);
    uintptr_t wait_done_arg;
} PlayerWait;

CHECK_SIZE(PlayerWait, 0x1C);

#endif
