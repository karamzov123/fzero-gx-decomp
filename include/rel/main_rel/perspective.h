#ifndef REL_MAIN_REL_PERSPECTIVE_H
#define REL_MAIN_REL_PERSPECTIVE_H

#include "types.h"

f32 get_aspect_ratio(void);
void set_perspective(f32 fovy, f32 aspect, f32 near, f32 far);
void get_perspective(f32 *fovy, f32 *aspect, f32 *near, f32 *far);
f32 get_perspective_tan(void);
f32 get_perspective_inv_tan(void);
void save_perspective(void);
void restore_perspective(void);
int car_is_forced_mid_lod(void);

#endif
