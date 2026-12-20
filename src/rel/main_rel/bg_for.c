#include "types.h"
#include "dol/mathutil.h"
#include "dolphin/os/OSError.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/bg_for.h"
#include "game/vec3.h"
#include "game/bg_for_camera.h"

/* A spot light of the course light list (0xAC bytes). */
typedef struct {
    s32 data; /* 0x00 */
    u32 unk_04;
    u32 flags; /* 0x08 */
    u8 unk_0C[0xA0];
} BgForSpotLight;

typedef struct {
    s32 count; /* 0x0000 */
    BgForSpotLight lights[32]; /* 0x0004 */
    u32 unk_1584;
    s32 unk_1588; /* 0x1588 */
} BgForLightList;

extern void set_perspective(f32 fovy, f32 aspect, f32 near, f32 far);
extern void fn_8006F1F0(Vec3 *arg0, Vec3 *arg1, Vec3 *arg2);

BgForCamera lbl_1_bss_7ADE8;

s32 bg_for_add_spot_light(s32 type, s32 data) {
    BgForLightList *list = (BgForLightList *)lbl_1_data_2A7E0.unk_3C;

    switch (type) {
    case 0:
        list->unk_1588 = data;
        break;
    case 1:
        list->lights[list->count].flags |= 0x40000000;
        list->lights[list->count].flags |= 0x10000000;
        list->lights[list->count].data = data;
        list->count++;
        if (list->count >= 32) {
            OSPanic("bg_for.c", 0x21D, "SPOT LIGHT OVER!");
        }
        break;
    case 2:
        list->lights[list->count].flags |= 0x40000000;
        list->lights[list->count].flags |= 0x20000000;
        list->lights[list->count].data = data;
        list->count++;
        if (list->count >= 32) {
            OSPanic("bg_for.c", 0x224, "SPOT LIGHT OVER!");
        }
        break;
    case 3:
        list->lights[list->count].flags |= 0x40000000;
        list->lights[list->count].flags |= 0x10000000;
        list->lights[list->count].flags |= 0x08000000;
        list->lights[list->count].data = data;
        list->count++;
        if (list->count >= 32) {
            OSPanic("bg_for.c", 0x22C, "SPOT LIGHT OVER!");
        }
        break;
    case 4:
        list->lights[list->count].flags |= 0x40000000;
        list->lights[list->count].flags |= 0x20000000;
        list->lights[list->count].flags |= 0x08000000;
        list->lights[list->count].data = data;
        list->count++;
        if (list->count >= 32) {
            OSPanic("bg_for.c", 0x234, "SPOT LIGHT OVER!");
        }
        break;
    }
    return 1;
}

void bg_for_init_camera(BgForCamera *camera, f32 aspect) {
    camera->pos = (Vec3){0.0f, 0.0f, 10.0f};
    camera->target = (Vec3){0.0f, 0.0f, 0.0f};
    camera->up = (Vec3){0.0f, 1.0f, 0.0f};
    camera->fovy = 55.0f;
    camera->aspect = aspect;
    camera->near = 0.1f;
    camera->far = 90000.0f;
}

void FixCameraExec(BgForCamera *camera) {
    lbl_8006DAEC();
    camera->prevPos = camera->pos;
    lbl_8006DD14(camera->viewMtx, camera->projMtx);
    set_perspective(camera->fovy, camera->aspect, camera->near, camera->far);
    fn_8006F1F0( (&camera->pos), (&camera->up), (&camera->target));
    lbl_8006DB74(camera->viewMtx);
    lbl_8006DCDC();
    lbl_8006DB30();
}

void bg_for_set_camera_pose(Vec3 *pos, Vec3 *target, Vec3 *up) {
    lbl_1_bss_7ADE8.pos = *pos;
    lbl_1_bss_7ADE8.target = *target;
    lbl_1_bss_7ADE8.up = *up;
}
