#ifndef REL_MAIN_REL_CAMERA_VIEW_H
#define REL_MAIN_REL_CAMERA_VIEW_H

/* Active camera view queries defined in rel/main_rel/camera.c. */
#include "types.h"
#include "game/vec3.h"

u32 camera_get_view_count(void);
u32 camera_get_current_view(void);
void camera_setup_view(int index);
void camera_get_view_pos(u8 index, Vec3 *output);
s16 camera_get_current_view_car(void);

#endif
