#ifndef GAME_INLINE_MATH_H
#define GAME_INLINE_MATH_H

#include "dol/mathutil.h"
#include "game/rand.h"
#include "game/vec3.h"
#include "mathutil.h"
#include "mathutil_vec_distance_sq.h"

/* Small helpers that retail repeats, inlined, in many files.
 * REVIEW NOTE: inferred helpers; the names and the header are ours. */

static inline f32 vec3_len_sq(const Vec3 *v) {
    f32 x = v->x;
    f32 y = v->y;
    f32 z = v->z;

    return mathutil_sum_of_sq_3(x, y, z);
}

static inline f32 vec3_distance(Vec3 *a, Vec3 *b) {
    return mathutil_sqrt(mathutil_vec_distance_sq(a, b));
}

static inline f32 clampf(f32 value, f32 low, f32 high) {
    if (value < low) {
        return low;
    }
    if (value > high) {
        return high;
    }
    return value;
}

/* 0 to 1 */
static inline f32 rand_unit(void) {
    return rand15() / 32767.0f;
}

#endif
