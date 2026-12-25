#ifndef GAME_RACE_MODE_H
#define GAME_RACE_MODE_H

/* The kind of race (RaceState.mode, set by game_set_race_mode). RaceSelect.mode, the choice on the mode screen, uses the
 * same first four numbers. Retail names 0 to 2 (memcard_race_mode_names). */
enum {
    RACE_MODE_VS_BATTLE = 0,
    RACE_MODE_GRAND_PRIX = 1,
    RACE_MODE_TIME_ATTACK = 2,
    RACE_MODE_PRACTICE = 3, /* has no last lap; also a VS battle with one player */
    RACE_MODE_STORY = 5,
    RACE_MODE_NO_RECORD = 6, /* demos, replays, practice with a lap count, a time attack that no longer counts */
};

/* RaceSelect.mode only: the rest of the mode screen, and the F-Zero AX menu. */
#define SELECT_MODE_NONE (-1)  /* the mode menu is open */
#define SELECT_MODE_STORY 4
#define SELECT_MODE_CUSTOMIZE 5
#define SELECT_MODE_OPTION 6
#define SELECT_MODE_REPLAY 7
#define SELECT_MODE_PROFILE 8
#define SELECT_MODE_AX_RACE 9
#define SELECT_MODE_AX_TIME_ATTACK 10
#define SELECT_MODE_COUNT 11

#endif
