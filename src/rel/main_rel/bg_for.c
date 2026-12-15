#include "types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/bg_for.h"
#include "game/vec3.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} BgForVec;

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

/* A camera (0xA0 bytes). */
typedef struct {
    BgForVec pos; /* 0x00 */
    BgForVec prevPos; /* 0x0C */
    BgForVec target; /* 0x18 */
    BgForVec up; /* 0x24 */
    f32 fovy; /* 0x30 */
    f32 aspect; /* 0x34 */
    f32 near; /* 0x38 */
    f32 far; /* 0x3C */
    f32 projMtx[3][4]; /* 0x40 */
    f32 viewMtx[3][4]; /* 0x70 */
} BgForCamera;

extern void lbl_8006DB74(void *);
extern void OSPanic(const char *file, int line, const char *msg, ...);
extern void lbl_8006DAEC(void);
extern void lbl_8006DD14(void *, void *);
extern void fn_1_A7024(f32 fovy, f32 aspect, f32 near, f32 far);
extern void lbl_8006DCDC(void);
extern void lbl_8006DB30(void);
extern void fn_8006F1F0(Vec3 *arg0, Vec3 *arg1, Vec3 *arg2);

BgForCamera lbl_1_bss_7ADE8;

s32 fn_1_DCBF4(s32 type, s32 data) {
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

void fn_1_DCE60(BgForCamera *camera, f32 aspect) {
    camera->pos = (BgForVec){0.0f, 0.0f, 10.0f};
    camera->target = (BgForVec){0.0f, 0.0f, 0.0f};
    camera->up = (BgForVec){0.0f, 1.0f, 0.0f};
    camera->fovy = 55.0f;
    camera->aspect = aspect;
    camera->near = 0.1f;
    camera->far = 90000.0f;
}

void FixCameraExec(BgForCamera *camera) {
    lbl_8006DAEC();
    camera->prevPos = camera->pos;
    lbl_8006DD14(camera->viewMtx, camera->projMtx);
    fn_1_A7024(camera->fovy, camera->aspect, camera->near, camera->far);
    fn_8006F1F0( (Vec3 *)(BgForVec *)(&camera->pos), (Vec3 *)(BgForVec *)(&camera->up), (Vec3 *)(BgForVec *)(&camera->target));
    lbl_8006DB74(camera->viewMtx);
    lbl_8006DCDC();
    lbl_8006DB30();
}

void fn_1_DCF54(BgForVec *pos, BgForVec *target, BgForVec *up) {
    lbl_1_bss_7ADE8.pos = *pos;
    lbl_1_bss_7ADE8.target = *target;
    lbl_1_bss_7ADE8.up = *up;
}
