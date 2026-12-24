#ifndef REL_MAIN_REL_BACKGROUND_C_API_H
#define REL_MAIN_REL_BACKGROUND_C_API_H

#include "types.h"
#include "game/spot_light.h"
#include "game/vec3.h"

/* rel/main_rel/background_c.c */
void peek_z_init(void);
void peek_z_exec(void);
void project_points_to_screen(s32 count, const Vec3 *src, PeekZPoint *dst);
s32 project_z_to_depth24(f32 z);

#endif
