#ifndef REL_MAIN_REL_FRUSTUM_API_H
#define REL_MAIN_REL_FRUSTUM_API_H

#include "types.h"
#include "game/scene_work.h"

/* rel/main_rel/frustum.c */
void frustum_set_camera(FrustumVec *pos, FrustumAngles *rot, f32 fov, f32 aspect, f32 offsetX, f32 offsetY);
void frustum_get(Frustum *out);
void frustum_set(Frustum *in);
s32 test_scaled_sphere_in_frustum(FrustumVec *center, f32 radius, f32 scale);
void frustum_save(void);
void frustum_restore(void);

#endif
