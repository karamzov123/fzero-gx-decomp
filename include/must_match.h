#ifndef MUST_MATCH_H
#define MUST_MATCH_H

/* MUST_MATCH is defined only for the compiler that rebuilds the retail executables. It confines the last compiler-diff
 * devices (docs/ASM_POLICY.md, 3b): with any other compiler these places are ordinary C and the devices do not exist.
 * The Super Smash Bros. Melee decompilation uses a macro of the same name for the same purpose. */
#ifdef __MWERKS__
#define MUST_MATCH 1
#define MATCH_VOLATILE volatile
#else
#define MATCH_VOLATILE
#endif

#endif
