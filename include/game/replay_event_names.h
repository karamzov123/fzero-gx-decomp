#ifndef GAME_REPLAY_EVENT_NAMES_H
#define GAME_REPLAY_EVENT_NAMES_H

/* The names of the replay events, in the order of their ids. Twelve files own a copy of this table and none of them reads
 * it: in the original a shared header defined it. */
#define REPLAY_EVENT_NAMES {"OVERTAKE", "JUMP", "ENEMYHIT", "WALLHIT", "SIDEBYSIDE", "START", "GOAL", "LAP"}

#endif
