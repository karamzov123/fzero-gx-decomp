#ifndef REL_MAIN_REL_GET_LINE_API_H
#define REL_MAIN_REL_GET_LINE_API_H

#include "game/main_rel/car_types.h"
#include "types.h"
#include "game/vec3.h"

/* rel/main_rel/get_line.c */
void get_line_clear(void);
u32 get_line_get_cur_frame(Vec3 *out_pos, Vec3 *out_up, Vec3 *out_forward, f32 *out_half_height);

extern u8 get_line_active;
void get_line_update(CarBody *obj);

#endif
