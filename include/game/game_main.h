#ifndef GAME_GAME_MAIN_H
#define GAME_GAME_MAIN_H

/* The DOL's game-wide scalars (defined in src/dol/av/game_main.c, in retail order). Hand-owned.
   lbl_801A66A0: the frame counter main_rel's _prolog.c clears and advances each frame (animations use >> n).
   lbl_801A66B4: the text language / font page index (0 outside Japan; 5 with a Japanese font encoding). */
#include "types.h"

extern u32 lbl_801A66C8; /* frames since the program started: _prolog.c advances it, nothing resets it later */
extern u32 lbl_801A66C4;
extern u32 lbl_801A66C0;
extern u32 lbl_801A66BC;
extern u8 lbl_801A66BB;
extern u8 lbl_801A66BA;
extern u8 lbl_801A66B9;
extern u8 lbl_801A66B8;
extern s32 lbl_801A66B4;
extern u32 lbl_801A66A8;
extern u32 lbl_801A66A4;
extern u32 lbl_801A66A0;

#endif
