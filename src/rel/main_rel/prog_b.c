/* Aspect ratio and perspective. */
#include "game/float_constants.h"
#include "game/float_check.h"
#include "dol/av.h"
#include "minmax.h"
#include "types.h"
#include "game/driver.h"
#include "dol/mathutil.h"
#include "rel/main_rel/perspective.h"
#include "rel/main_rel/screen.h"

#include "game/main_rel/prog_b_types.h"

Perspective current_perspective;
Perspective saved_perspective;

Driver **driver_list; /* one driver per character (driver.c) */

f32 get_aspect_ratio(void) {
    if (screen_is_wide()) {
        return 1.7777778f;
    }
    return 1.3333334f;
}

void set_perspective(f32 fovy, f32 aspect, f32 near, f32 far) {
    fovy = CLAMP_LOW_FIRST(fovy, 0.5, 135.0);
    if (float_is_nonfinite(fovy)) {
        fovy = 55.0f;
    }
    gxutil_set_perspective(fovy, aspect, near, far);
    current_perspective.fovy = fovy;
    current_perspective.near = near;
    current_perspective.far = far;
    current_perspective.aspect = aspect;
    current_perspective.tan = mathutil_tan((ANGLE_PER_DEGREE * (0.5 * fovy)));
    current_perspective.invTan = 1.0 / current_perspective.tan;
}

void get_perspective(f32 *fovy, f32 *aspect, f32 *near, f32 *far) {
    if (fovy != NULL) {
        *fovy = current_perspective.fovy;
    }
    if (aspect != NULL) {
        *aspect = current_perspective.aspect;
    }
    if (near != NULL) {
        *near = current_perspective.near;
    }
    if (far != NULL) {
        *far = current_perspective.far;
    }
}

f32 get_perspective_tan(void) {
    return current_perspective.tan;
}

f32 get_perspective_inv_tan(void) {
    return current_perspective.invTan;
}

void save_perspective(void) {
    gxutil_save_projection();
    saved_perspective = current_perspective;
}

void restore_perspective(void) {
    gxutil_restore_projection();
    current_perspective = saved_perspective;
}

int car_is_forced_mid_lod(void) {
    return 0;
}
