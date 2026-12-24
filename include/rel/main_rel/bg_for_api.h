#ifndef REL_MAIN_REL_BG_FOR_API_H
#define REL_MAIN_REL_BG_FOR_API_H

#include "types.h"
#include "game/bg_for_camera.h"
#include "game/course_data.h"
#include "game/vec3.h"

/* rel/main_rel/bg_for.c */
s32 bg_for_register_entry(s32 type, CourseObject *data);
void fix_camera_init(FixCamera *camera, f32 aspect);
void FixCameraExec(void *context);
void fix_camera_set_pose(Vec3 *pos, Vec3 *target, Vec3 *up);

#endif
