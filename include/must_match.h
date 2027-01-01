#ifndef MUST_MATCH_H
#define MUST_MATCH_H

/* MUST_MATCH is defined only for the compiler that rebuilds the retail executables. It confines the last compiler-diff
 * devices (docs/ASM_POLICY.md, 3b): with any other compiler those places are ordinary C and the devices do not exist.
 * The Super Smash Bros. Melee decompilation uses a macro of the same name for the same purpose. */
#ifdef __MWERKS__
#define MUST_MATCH 1
#endif

/* The original reads this local on a path that never sets it: `f32 length HOST_INIT(0.0f);`. The value was whatever its register or
 * stack slot held, which no other compiler repeats, so a host build starts it from a value that is right or harmless there. */
#ifdef __MWERKS__
#define HOST_INIT(value)
#else
#define HOST_INIT(value) = value
#endif

/* A conversion to u32 of a value that can be negative or too large. The original's goes through __cvt_fp2unsigned, which gives 0 or
 * 0xFFFFFFFF then; in C the result is undefined, and a PC keeps the low bits. */
#ifdef __MWERKS__
#define CLAMPED_U32(value) (value)
#else
static inline unsigned int clamped_u32(double value) {
    return value >= 4294967296.0 ? 0xFFFFFFFF : value > 0.0 ? (unsigned int)value : 0;
}
#define CLAMPED_U32(value) clamped_u32(value)
#endif

#endif
