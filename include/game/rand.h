#ifndef GAME_RAND_H
#define GAME_RAND_H

#include <dolphin/types.h>

/* The game's random number generator: a linear congruential step on one 32-bit seed, returning bits 16..30 as a value
 * in [0, 0x7FFF]. main.dol owns the seed (game_main.c, initial value 1) but never calls the generator; every REL that
 * draws random numbers inlines this step, and the 26 module copies were byte-identical, so it is one header inline.
 *
 * REVIEW NOTE: the function's name and the header are ours; no retail string or symbol names them. */
extern u32 game_rand_seed;

static inline s32 rand15(void) {
    game_rand_seed = game_rand_seed * 0x676A4B6B + 0x33CB;
    return (game_rand_seed >> 16) & 0x7FFF;
}

/* A random number from 0 to 1. */
#define RAND01() (rand15() / 32767.0f)

#endif
