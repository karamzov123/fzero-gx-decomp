#ifndef GAME_REPLAY_EVENT_NAMES_H
#define GAME_REPLAY_EVENT_NAMES_H

/* The names of the replay events, in the order of their ids. Twelve files own a copy of this table and none of them reads
 * it: in the original a shared header defined it. */
#define REPLAY_EVENT_NAMES {"OVERTAKE", "JUMP", "ENEMYHIT", "WALLHIT", "SIDEBYSIDE", "START", "GOAL", "LAP"}

/* ReplayEvent.kind */
enum {
    REPLAY_EVENT_OVERTAKE = 0,
    REPLAY_EVENT_JUMP = 1,
    REPLAY_EVENT_CAR_HIT = 2,
    REPLAY_EVENT_WALL_HIT = 3,
    REPLAY_EVENT_SIDE_BY_SIDE = 4,
    REPLAY_EVENT_START = 5,
    REPLAY_EVENT_GOAL = 6,
    REPLAY_EVENT_LAP = 7,
};

#endif
