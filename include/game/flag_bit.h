#ifndef GAME_FLAG_BIT_H
#define GAME_FLAG_BIT_H

#include "ppc_intrinsics.h"

/* Bit n of a flag word, as 0 or 1. Bit 0 is the least significant bit. An original macro (owner, 2026-12-13).
 *
 * F-Zero AX (disc GFZJ8P Rev C) shows the one-bit test. Its debug modules are barely optimized, and they test pads
 * and state flags with a one-bit rlwinm, next to plain masks in the same files: fzD.sel.rel about 200 times, and in
 * fzD.title.rel the function at 90015c84, the counterpart of option_name_entry_update. They compare the bit as signed, for words as
 * well, as __rlwinm does in a probe at -O0; `(x >> n) & 1` of an unsigned word compares as unsigned there.
 *
 * REVIEW NOTE: the macro's name and its text are ours. No retail string or symbol names it, and Super Monkey Ball,
 * from the same studio and engine but an older compiler, uses plain masks.
 *
 * GX needs the intrinsic, not only the same bit:
 * - Retail reads the bit with a one-bit rlwinm (lwz or lhz, then rlwinm rD, rS, 32 - n, 31, 31). A plain
 *   `(x >> n) & 1` becomes a mask test once two or more tests of the same variable share the value.
 * - After the test, retail loads other globals again. GC/1.3.2 treats the intrinsic like a call, so it
 *   keeps no global in a register across it; with a plain shift it does.
 * - One spelling matches whole files: every one-bit test in main_rel/coli.c, all pad tests (PAD_BIT,
 *   game/pad.h) and the state flags in the three name_entry.c files. There, a signed cast instead leaves 145 to
 *   512 differing rows.
 * Most flag words in retail use a plain `flags & MASK`. Use this macro only where retail has the
 * one-bit rlwinm. It tests a bit; FLAG_CLEAR below clears one. */
#define FLAG_BIT(word, n) PPC_RLWINM((word), (32 - (n)) & 31, 31, 31)

/* Clears bit n of a flag word.
 *
 * REVIEW NOTE: inferred, name and text are ours. F-Zero AX supports it but does not prove it. Its debug modules clear
 * bits 30, 29 and 28 in three statements (fzD.title.rel 90015c84, fzD.sel.rel 900353d0), each one read, one rlwinm
 * with a wrapped mask and one store, with no local in between; `&= ~MASK` gives the same code there. Its optimized
 * modules (fz.title.rel 9000e7c4, fz.sel.rel 9002867c) load the pointer again between the read and the store of bit
 * 30, as GX does, and `&= ~MASK` does not: the compiler keeps no global in a register across the intrinsic. Other
 * source could reload the pointer as well. Use it only where `&= ~MASK` does not match. */
#define FLAG_CLEAR(word, n) ((word) = PPC_RLWINM((word), 0, (32 - (n)) & 31, (30 - (n)) & 31))

#endif
