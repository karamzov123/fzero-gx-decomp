#ifndef REL_MAIN_REL_BACKGROUND_CURVE_H
#define REL_MAIN_REL_BACKGROUND_CURVE_H

#include "types.h"

/* Animation curves: a list of keys in time order (background_b.c, background_c.c). */

/* BackgroundCurveKey.type: how the curve goes on to the next key; any other value is a Hermite curve */
enum {
    BG_KEY_CONSTANT,
    BG_KEY_LINEAR
};

typedef struct {
    s32 type;
    f32 time;
    f32 value;
    f32 tanIn;
    f32 tanOut;
} BackgroundCurveKey;

typedef struct {
    s32 count;
    BackgroundCurveKey *keys;
} BackgroundCurve;

/* The curve's value at t. The callers show the parameter order: phys_copy_placements (phys.c) and license_card_show_page_ax_exchange (operation.c) match
 * only with the time first. */
f32 bg_curve_eval(f32 t, s32 count, BackgroundCurveKey *keys);

/* The same with a cursor that remembers the last key used. All callers compile the same for every place of t. */
f32 bg_curve_eval_cursor(s32 count, const BackgroundCurveKey *keys, s32 *cursor, f32 t);

/* The curve's slope at t. coli_test_modulated_road_tilted_walls (coli.c) matches only with the time first. */
f32 bg_curve_eval_slope(f32 t, s32 count, BackgroundCurveKey *keys);

#endif
