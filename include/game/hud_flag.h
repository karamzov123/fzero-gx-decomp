#ifndef GAME_HUD_FLAG_H
#define GAME_HUD_FLAG_H

#include "version.h"

/* The parts of the race display each view shows: one word per view, hud_flags[4]. Each bit is named by the function of
 * enemy_ctrl_b.c (screen_effect_b.c, bg_win_c.c) that asks for it and by the image it draws. */
#define HUD_RANK_FACES 0x80000000
#define HUD_ENERGY 0x40000000
#define HUD_RANK 0x20000000
#define HUD_MACHINE_STOCK 0x10000000
#define HUD_SPEED 0x08000000
#define HUD_LAP_COUNT 0x04000000
#define HUD_RACE_TIME 0x02000000
#define HUD_LAP_TIME 0x01000000
#define HUD_COURSE_MAP 0x00800000
#define HUD_TIME_GAP 0x00400000
#define HUD_DESTROY_COUNT 0x00200000
#define HUD_ENERGY_LIGHT 0x00100000
#define HUD_REVERSE_WARNING 0x00080000
#define HUD_TIME_LEFT 0x00020000
#define HUD_ABOVE_RACE_TIME 0x00010000 /* tested, but nothing is drawn */
#define HUD_STORY_COUNT 0x00004000     /* the story gauges: capsules or rivals left */
#define HUD_STORY_SPEED 0x00002000
#define HUD_STORY_DISTANCE 0x00001000
#define HUD_STORY_GET 0x00000800 /* the story messages */
#define HUD_STORY_DANGER 0x00000400
#define HUD_STORY_CLEAR 0x00000200
#define HUD_STORY_FAILED 0x00000100
#define HUD_STORY_TIME_UP 0x00000080
#define HUD_STORY_YOU_LOSE 0x00000040
#define HUD_STORY_BOMB 0x00000020
#define HUD_STORY_ACCEL_ON 0x00000010
#define HUD_STORY_COUNTDOWN 0x00000008 /* the seconds left, drawn large */
#define HUD_TIME_EXTENSION 0x00000004
#if VERSION != VERSION_JPN
#define HUD_STORY_CLEAR_TIME 0x00000002
#endif

/* Whether a view shows a part, as 0 or 1. Retail shifts the bit down before it tests it; dividing by the mask is that
 * shift. */
#define HUD_SHOWS(view, part) ((hud_flags[view] / (part)) & 1)

/* What hud_init() turns on for a race. */
#define HUD_RACE_DEFAULT 0xFFFB8004
/* What stays on a view once its race is over: the messages about the result. */
#if VERSION == VERSION_JPN
#define HUD_STORY_RESULTS (HUD_STORY_CLEAR | HUD_STORY_FAILED | HUD_STORY_TIME_UP | HUD_STORY_YOU_LOSE)
#else
#define HUD_STORY_RESULTS (HUD_STORY_CLEAR | HUD_STORY_FAILED | HUD_STORY_TIME_UP | HUD_STORY_YOU_LOSE | HUD_STORY_CLEAR_TIME)
#endif
#define HUD_TOGGLE 0x00000001 /* hud_draw_screen inverts the whole word */

#endif
