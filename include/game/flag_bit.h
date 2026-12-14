#ifndef GAME_FLAG_BIT_H
#define GAME_FLAG_BIT_H

#include "ppc_intrinsics.h"

/* Bit n of a flag word, as 0 or 1. Bit 0 is the least significant bit.
 *
 * WARNING: compiler-diff device, not original code. Super Monkey Ball, from the same studio and engine but
 * an older compiler, tests its pads and flags with plain masks, and no retail string or symbol names a
 * macro like this one (the name is ours). It stands in for a test no plain C spelling has matched yet.
 * Evidence the other way, for whoever revisits it:
 * - Retail reads the bit with a one-bit rlwinm (lwz or lhz, then rlwinm rD, rS, 32 - n, 31, 31). A plain
 *   `(x >> n) & 1` becomes a mask test once two or more tests of the same variable share the value.
 * - After the test, retail loads other globals again. GC/1.3.2 treats the intrinsic like a call, so it
 *   keeps no global in a register across it; with a plain shift it does.
 * - One spelling matches whole files: every one-bit test in main_rel/coli.c, all pad tests (PAD_BIT,
 *   game/pad.h) and the state flags in the three name_entry.c files.
 * - F-Zero AX (disc GFZJ8P Rev C) has barely optimized debug modules, and they test pads and state flags
 *   with the one-bit rlwinm too (fzD.sel.rel about 200 times; the counterpart of fn_4_D420 at 90015c84 of
 *   fzD.title.rel), next to plain masks in the same files. They compare the bit as signed, for words as well.
 *   In a probe at -O0, `(x >> n) & 1` of an unsigned word compares as unsigned and __rlwinm as signed. A signed cast also
 *   fits there, but at retail's settings it leaves 145 to 512 differing rows in the name_entry.c files.
 * Most flag words in retail use a plain `flags & MASK`. Use this macro only where retail has the
 * one-bit rlwinm. It tests a bit; it does not clear one. */
#define FLAG_BIT(word, n) PPC_RLWINM((word), (32 - (n)) & 31, 31, 31)

#endif
