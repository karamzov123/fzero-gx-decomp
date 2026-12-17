#ifndef GAME_PAD_STATE_H
#define GAME_PAD_STATE_H

/* The frame's button state main_rel's _prolog_b.c rebuilds (defined there). Hand-owned. */
#include "game/pad.h"

extern GamePad lbl_1_bss_9F8[4]; /* one per controller port */
extern GamePad lbl_1_bss_D58;    /* every connected port's words ORed: "any pad" */

#endif
