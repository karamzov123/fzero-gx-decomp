/* Fixed cameras, and the registration of the group bg_for. */
#include "dol/av.h"
#include "types.h"
#include "game/main_rel/course_work.h"
#include "dol/mathutil.h"
#include "dolphin/os/OSError.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/bg_for.h"
#include "game/vec3.h"
#include "game/bg_for_camera.h"
#include "rel/main_rel/perspective.h"

FixCamera fix_camera_pose;

/* the objects by name: indices into background_for_entry_rules (background.c) */
enum {
    FOR_ENTRY_FOR_SUN,
    FOR_ENTRY_PATLAMP_A,
    FOR_ENTRY_PATLAMP_B,
    FOR_ENTRY_PATLAMP_C,
    FOR_ENTRY_PATLAMP_D
};

s32 bg_for_register_entry(s32 type, CourseObject *object) {
    BgForWork *work = current_background.work;

    switch (type) {
    case FOR_ENTRY_FOR_SUN:
        work->flare.object = object;
        break;
    case FOR_ENTRY_PATLAMP_A:
        work->spots.lights[work->spots.count].flags |= SPOT_ON_OBJECT;
        work->spots.lights[work->spots.count].flags |= SPOT_BLUE;
        work->spots.lights[work->spots.count].object = object;
        work->spots.count++;
        if (work->spots.count >= 32) {
            OSPanic("bg_for.c", 0x21D, "SPOT LIGHT OVER!");
        }
        break;
    case FOR_ENTRY_PATLAMP_B:
        work->spots.lights[work->spots.count].flags |= SPOT_ON_OBJECT;
        work->spots.lights[work->spots.count].flags |= SPOT_RED;
        work->spots.lights[work->spots.count].object = object;
        work->spots.count++;
        if (work->spots.count >= 32) {
            OSPanic("bg_for.c", 0x224, "SPOT LIGHT OVER!");
        }
        break;
    case FOR_ENTRY_PATLAMP_C:
        work->spots.lights[work->spots.count].flags |= SPOT_ON_OBJECT;
        work->spots.lights[work->spots.count].flags |= SPOT_BLUE;
        work->spots.lights[work->spots.count].flags |= SPOT_NO_FADE;
        work->spots.lights[work->spots.count].object = object;
        work->spots.count++;
        if (work->spots.count >= 32) {
            OSPanic("bg_for.c", 0x22C, "SPOT LIGHT OVER!");
        }
        break;
    case FOR_ENTRY_PATLAMP_D:
        work->spots.lights[work->spots.count].flags |= SPOT_ON_OBJECT;
        work->spots.lights[work->spots.count].flags |= SPOT_RED;
        work->spots.lights[work->spots.count].flags |= SPOT_NO_FADE;
        work->spots.lights[work->spots.count].object = object;
        work->spots.count++;
        if (work->spots.count >= 32) {
            OSPanic("bg_for.c", 0x234, "SPOT LIGHT OVER!");
        }
        break;
    }
    return 1;
}

void fix_camera_init(FixCamera *camera, f32 aspect) {
    camera->pos = (Vec3){0.0f, 0.0f, 10.0f};
    camera->target = (Vec3){0.0f, 0.0f, 0.0f};
    camera->up = (Vec3){0.0f, 1.0f, 0.0f};
    camera->fovy = 55.0f;
    camera->aspect = aspect;
    camera->near = 0.1f;
    camera->far = 90000.0f;
}

void FixCameraExec(void *context) {
    FixCamera *camera = context;
    mathutil_mtxA_push();
    camera->prevPos = camera->pos;
    mathutil_mtx_copy(camera->viewMtx, camera->prevViewMtx);
    set_perspective(camera->fovy, camera->aspect, camera->near, camera->far);
    mathutil_mtxA_from_view_look_at_up((&camera->pos), (&camera->up), (&camera->target));
    mathutil_mtxA_to_mtx(camera->viewMtx);
    mathutil_mtxA_to_mtxB();
    mathutil_mtxA_pop();
}

void fix_camera_set_pose(Vec3 *pos, Vec3 *target, Vec3 *up) {
    fix_camera_pose.pos = *pos;
    fix_camera_pose.target = *target;
    fix_camera_pose.up = *up;
}
