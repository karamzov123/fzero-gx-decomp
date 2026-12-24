#ifndef GAME_GAME_MAIN_H
#define GAME_GAME_MAIN_H

/* The DOL's game-wide scalars (defined in src/dol/av/game_main.c, in retail order). Hand-owned.
   game_frame_count: the frame counter main_rel's _prolog.c clears and advances each frame (animations use >> n).
   main_language: the text language / font page index (0 English, 1 German, 2 French, 3 Spanish, 4 Italian, 5 Japanese). */
#include "types.h"

extern u32 game_total_frame_count; /* frames since the program started: _prolog.c advances it, nothing resets it later */
extern u32 game_main_cleared_u32;
extern u32 game_mode_frame_count;
extern u32 game_language_to_apply;
extern u8 game_skip_draw;
extern u8 game_first_boot;
extern u8 game_data_initialized;
extern u8 game_prog_question_started;
extern s32 main_language;
extern u32 game_menu_frame_count;
extern u32 game_anim_frame_count;
extern u32 game_frame_count;

#endif
