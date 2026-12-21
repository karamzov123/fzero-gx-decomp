#ifndef REL_MAIN_REL_BACKGROUND_CURVE_H
#define REL_MAIN_REL_BACKGROUND_CURVE_H

#include "types.h"

/* Animation curves: a list of keys in time order (background_b.c, background_c.c). */

typedef struct {
    s32 type; /* 0: constant, 1: linear, otherwise Hermite */
    f32 time;
    f32 value;
    f32 tanIn;
    f32 tanOut;
} BackgroundCurveKey;

typedef struct {
    s32 count;
    BackgroundCurveKey *keys;
} BackgroundCurve;

/* The curve's value at t. The callers show the parameter order: fn_1_E2DCC (phys.c) and fn_8_B380 (operation.c) match
 * only with the time first. */
f32 bg_curve_eval(f32 t, s32 count, BackgroundCurveKey *keys);

/* The same with a cursor that remembers the last key used. All callers compile the same for every place of t. */
f32 bg_curve_eval_cursor(s32 count, const BackgroundCurveKey *keys, s32 *cursor, f32 t);

/* The curve's slope at t. fn_1_1C0D0 (coli.c) matches only with the time first. */
f32 bg_curve_eval_one(f32 t, s32 count, BackgroundCurveKey *keys);

#endif
