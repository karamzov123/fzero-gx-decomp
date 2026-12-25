#ifndef GAME_FLOAT_CHECK_H
#define GAME_FLOAT_CHECK_H

#include "types.h"

/* A float whose exponent is all ones is infinite or not a number.
 *
 * REVIEW NOTE: the names and the header are ours. Retail repeats this test, inlined, in the collision, camera and
 * vehicle code. */
static inline int float_is_finite(f32 x) {
    return (*(u32 *)&x & 0x7F800000) != 0x7F800000;
}

static inline int float_is_nonfinite(f32 x) {
    return (*(u32 *)&x & 0x7F800000) == 0x7F800000;
}

#endif
