#include "types.h"
#include "game/main_rel/course_work.h"
#include "dol/mathutil.h"
#include "dolphin/os/OSError.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/bg_for.h"
#include "game/vec3.h"
#include "game/bg_for_camera.h"



extern void set_perspective(f32 fovy, f32 aspect, f32 near, f32 far);
extern void mathutil_mtxA_from_view_look_at_up(Vec3 *eye, Vec3 *up_vec, Vec3 *target);

FixCamera fix_camera_pose;

s32 bg_for_register_entry(s32 type, CourseObject *data) {
    BgForWork *work = (BgForWork *)current_background.work;

    switch (type) {
    case 0:
        work->flare.object = data;
        break;
    case 1:
        work->spots.lights[work->spots.count].flags |= 0x40000000;
        work->spots.lights[work->spots.count].flags |= 0x10000000;
        work->spots.lights[work->spots.count].object = data;
        work->spots.count++;
        if (work->spots.count >= 32) {
            OSPanic("bg_for.c", 0x21D, "SPOT LIGHT OVER!");
        }
        break;
    case 2:
        work->spots.lights[work->spots.count].flags |= 0x40000000;
        work->spots.lights[work->spots.count].flags |= 0x20000000;
        work->spots.lights[work->spots.count].object = data;
        work->spots.count++;
        if (work->spots.count >= 32) {
            OSPanic("bg_for.c", 0x224, "SPOT LIGHT OVER!");
        }
        break;
    case 3:
        work->spots.lights[work->spots.count].flags |= 0x40000000;
        work->spots.lights[work->spots.count].flags |= 0x10000000;
        work->spots.lights[work->spots.count].flags |= 0x08000000;
        work->spots.lights[work->spots.count].object = data;
        work->spots.count++;
        if (work->spots.count >= 32) {
            OSPanic("bg_for.c", 0x22C, "SPOT LIGHT OVER!");
        }
        break;
    case 4:
        work->spots.lights[work->spots.count].flags |= 0x40000000;
        work->spots.lights[work->spots.count].flags |= 0x20000000;
        work->spots.lights[work->spots.count].flags |= 0x08000000;
        work->spots.lights[work->spots.count].object = data;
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

void FixCameraExec(FixCamera *camera) {
    mathutil_mtxA_push();
    camera->prevPos = camera->pos;
    mathutil_mtx_copy(camera->viewMtx, camera->prevViewMtx);
    set_perspective(camera->fovy, camera->aspect, camera->near, camera->far);
    mathutil_mtxA_from_view_look_at_up( (&camera->pos), (&camera->up), (&camera->target));
    mathutil_mtxA_to_mtx(camera->viewMtx);
    mathutil_mtxA_to_mtxB();
    mathutil_mtxA_pop();
}

void fix_camera_set_pose(Vec3 *pos, Vec3 *target, Vec3 *up) {
    fix_camera_pose.pos = *pos;
    fix_camera_pose.target = *target;
    fix_camera_pose.up = *up;
}
