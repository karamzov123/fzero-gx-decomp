/* Built with -fp_contract off (TU-wide build setting, MWCC's default; SMB1's game code from the same engine builds this way). */
#include "game/main_rel/car_types.h"
#include "game/driver.h"
#include "types.h"
#include "game/pad_state.h"
#include "rel/main_rel/camera_view.h"
#include "dol/mathutil.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/camera.h"
#include "rel/main_rel/car_test.h"
#include "rel/main_rel/car.h"
#include "dolphin/hw_regs.h"
#include "psvec.h"
#include "game/vec3.h"
#include "version.h"
#include "rel/main_rel/perspective.h"
#include "rel/main_rel/screen.h"
#include "rel/main_rel/camera_api.h"
#include "rel/main_rel/game_api.h"
#include "rel/main_rel/spline_api.h"
#include "rel/main_rel/driver_api.h"
#include "rel/main_rel/screen_effect_api.h"





typedef signed short s16;

typedef unsigned char u8;

typedef struct GoalMoveResetCamera {
u8 pad_00[0xA4];
s16 view_preset;
} GoalMoveResetCamera;



typedef float f32;

typedef struct Transform {
u8 pad_08[0x8];
f32 road_back_x;
u8 pad_0c[0xc];
f32 road_back_y;
u8 pad_1c[0xc];
f32 road_back_z;
u8 pad_2c[0x24];
u8 road_forward[0x2c];
u32 m_search;
} Transform;

typedef struct GoalMoveUpdateCamera {
u8 pad_00[0x78];
s16 state_timer;
u8 pad_7A[0x2A];
s16 view_preset;
} GoalMoveUpdateCamera;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} CamPointVec;

typedef Vec3 CameraResetVec;

typedef struct CamExecVec {
f32 x;
f32 y;
f32 z;
} CamExecVec;


typedef struct camera_get_position_delta_Vec3 {
    f32 x;
    f32 y;
    f32 z;
} camera_get_position_delta_Vec3;

typedef struct ViewPresetCamera {
    s16 pad_00;
    s16 car_index;
    u8 pad_04[0xA0];
    s16 view_preset;
} ViewPresetCamera;

typedef struct CameraOutput {
    f32 y0;
    f32 z0;
    s16 pitch0;
    u8 pad_0A[2];
    f32 y1;
    f32 z1;
    s16 pitch1;
    u8 pad_16[2];
    f32 y2;
    f32 z2;
    s16 pitch2;
} CameraOutput;

#include "game/vec3.h"

typedef struct {
    u8 pad_0[0x214];
    u16 restart_timer;
} ViewPresetCarBody;

typedef struct GameCameraCarBody {
u8 pad_0[0xEC];
f32 body_mtx[3][4];
u8 pad_11C[0xAC];
f32 ground_proximity;
u8 pad_1CC[0x2D0];
Transform *progress;
u8 pad_4A0[0x38];
f32 draw_yaw;
u8 pad_4DC[0xB0];
u32 flags2;
u8 pad_590[4];
f32 restart_mtx[3][4];
} GameCameraCarBody;

typedef CamExecVec V90;

struct CameraCarProgress {
u8 pad_0[0x50];
V90 road_forward;
u8 pad_5C[0x20];
u32 m_search;
u8 pad_80[0x88];
f32 rel_xpos;
};

typedef struct {
    u8 pad_0[2];
    s16 car_index;
    u8 pad_4[0xA2];
    s16 saved_view_preset;
    s16 state;
} ViewPresetSelectCamera;

typedef struct RoadCosCarBody {
    u8 pad_49c[0x49c];
    Transform *progress;
} RoadCosCarBody;

typedef struct LiveCameraVec {
    f32 values[3];
} LiveCameraVec;

typedef struct GameCameraShakeView {
    u8 pad_00[0x10];
    LiveCameraVec position;
    u8 pad_1C[0xC];
    LiveCameraVec position2;
    u8 pad_34[0x74];
    s16 state;
    u8 pad_AA[0x62];
    s32 shake_active;
    s32 timer;
    LiveCameraVec saved;
    LiveCameraVec offset;
    LiveCameraVec velocity;
    LiveCameraVec saved2;
    LiveCameraVec offset2;
    LiveCameraVec velocity2;
} GameCameraShakeView;



typedef struct {
u8 pad_0[0x8];
f32 pers;
u8 pad_C[0x6C];
s16 state_timer;
u8 pad_7A[0x12];
Vec3 offset;
Vec3 intr_offset;
s16 view_preset;
u8 pad_A6[0x13E];
Vec3 blend_start_pos;
f32 blend_t;
f32 blend_speed;
u8 pad_1F8[2];
s16 roll;
} GoalMoveLoadCamera;

typedef struct {
    u8 pad_0[0x2];
    s16 car_index;
    u8 pad_4[0x4];
    f32 pers;
    u8 pad_C[0x4];
    Vec3 pos;
    u8 pad_1C[0xC];
    Vec3 intr;
    f32 mtx[3][4];
    u8 pad_64[0x14];
    s16 state_timer;
    u8 pad_7A[0x12];
    Vec3 offset;
    Vec3 intr_offset;
    s16 view_preset;
    u8 pad_A6[0x14A];
    f32 blend_t;
    f32 blend_speed;
    u8 pad_1F8[0x2];
    s16 roll;
} GoalMoveBlendCamera;







extern void *car_get_data(s8 index);
extern f32 camera_update_uphill_blend(void *camera);
extern s32 replay_is_playing(void);
extern void mathutil_mtxA_rotate_x(s32);
extern void car_get_pos(s32, void *);
extern void car_get_body_mtx(int index, void *mtx);
extern void camera_get_view_preset(ViewPresetCamera *camera, CameraOutput *output);
extern void mathutil_mtxA_from_view_look_at_roll(CamExecVec *cam, CamExecVec *target, s16 roll);
#ifdef __MWERKS__
extern u16 car_get_port(int index);
#else
extern u8 car_get_port(int index);
#endif
extern u8 pad_get_controller_kind(u32 cam);
extern void *car_get_body(int index);
extern void *car_get_progress(s32 index);
extern f32 car_get_speed(int index);
extern u32 car_get_flags(int index);
extern void camera_update_view_state(void *);
extern void camera_update_view_preset(ViewPresetSelectCamera *cam);
extern void camera_get_car_move(u32 index, camera_get_position_delta_Vec3 *out);
extern u32 car_has_drifting_corner(u32 index);
extern f32 car_get_camera_follow_rate(int index);
extern f32 camera_calc_road_forward_cos(RoadCosCarBody *body);
extern s16 car_get_camera_road_up_flag(int index);
extern void car_get_road_up(int index, u32 *out);
extern f32 car_get_camera_up_rate(int index);
extern void game_camera_update_shake(GameCameraShakeView *camera);
extern void camera_reset_goal_moves(GoalMoveResetCamera *);
extern void camera_update_goal_moves(GoalMoveUpdateCamera *);
extern u16 car_get_restart_timer(int index);
extern void car_get_ground_normal(int,void *);
extern void frustum_set_camera(void *,void *,f32,f32,f32,f32);
extern void frustum_get(u8 *data);
extern void mathutil_mtxA_from_look_dir(void *,void *,void *);
extern void mathutil_mtxA_rigid_inv_tf_vec(void *,void *);
extern void mathutil_vec_to_euler(void *,void *);
extern f32 mathutil_euler_to_vec(void *, f32, void *);
extern void mathutil_mtxA_rotate_y(s32);
extern void mathutil_mtx_quat_slerp(void *first, f32 amount, void *second, void *out);
extern void mathutil_vec_lerp(void *,void *,void *,f32);
extern s32 mathutil_mtx_is_nan_or_inf(f32 *mtx);
extern s32 mathutil_vec_is_nan_or_inf(f32 *vec);
extern void mathutil_calc_look_at_pitch_yaw(void *,void *,s16 *,s16 *);
extern void mathutil_sin_cos_split(s32,f32 *,f32 *);
extern void mathutil_mtxA_from_rotate_y_s_c(f32,f32);
extern void mathutil_mtxA_rotate_x_s_c(f32,f32);
extern s32 mathutil_atan2(f32,f32);
extern void mathutil_mtxA_from_view_look_at_up(void *,void *,void *);
extern void mathutil_mtxA_to_euler_yxz(s16 *rot);
extern int coli_find_nearest_sect(void *, void *);
extern u32 coli_sweep_course(void *, void *, void *, void *, u32, void *, u32, void *, void *, void *);
extern void car_get_prev_pos(s32 index, camera_get_position_delta_Vec3 *out);
extern void camera_load_goal_move(void *camera);
extern void camera_blend_goal_move(GoalMoveBlendCamera *cam);
extern void car_get_tilt_mtx(int index, void *mtx);
#include "mathutil_data.h"
#include "game/scene_work.h"
extern u32 pause_flags;
extern s8 car_get_camera_slot(s32 index);




void camera_get_view_preset(ViewPresetCamera *camera, CameraOutput *output) {
    Car *target;
    Driver *driver;

    target = ((Car *)car_get_data(camera->car_index));
    if (camera->view_preset == 0 && target != 0 && (driver = target->drivers[0]) != 0) {
        output->y0 = 0.3f + driver->seat.y;
        output->z0 = driver->seat.z;
        output->pitch0 = 0;
        output->y1 = 0.3f + driver->seat.y;
        output->z1 = driver->seat.z;
        output->pitch1 = 0;
        output->y2 = 0.3f + driver->seat.y;
        output->z2 = driver->seat.z;
        output->pitch2 = 0x1AAA;
    } else {
        output->y0 = camera_view_preset_offsets[camera->view_preset].view[0].y;
        output->z0 = camera_view_preset_offsets[camera->view_preset].view[0].z;
        output->pitch0 = camera_view_preset_offsets[camera->view_preset].view[0].pitch;
        output->y1 = camera_view_preset_offsets[camera->view_preset].view[1].y;
        output->z1 = camera_view_preset_offsets[camera->view_preset].view[1].z;
        output->pitch1 = camera_view_preset_offsets[camera->view_preset].view[1].pitch;
        output->y2 = camera_view_preset_offsets[camera->view_preset].view[2].y;
        output->z2 = camera_view_preset_offsets[camera->view_preset].view[2].z;
        output->pitch2 = camera_view_preset_offsets[camera->view_preset].view[2].pitch;

        if (screen_is_wide() != 0) {
            f32 adjust;
            switch (camera->view_preset) {
            case 1:
                adjust = 0.3f;
                break;
            case 2:
                adjust = 1.1f;
                break;
            case 3:
                adjust = 1.1f;
                break;
            default:
                adjust = 0.3f;
                break;
            }
            output->y0 -= adjust;
            output->y1 -= adjust;
            output->y2 -= adjust;
        }
    }
}

#include "mathutil_lc.h"
#include "mathutil_mtxA_set_translate.h"
#include "mathutil_mtxA_point_z.h"
#include "psvec_set_xyz.h"
#ifndef GAME_MAIN_REL_CAR_TYPES_H
#define GAME_MAIN_REL_CAR_TYPES_H

#ifndef GAME_VEC3_H
#define GAME_VEC3_H

#endif  // GAME_VEC3_H

#endif  // GAME_MAIN_REL_CAR_TYPES_H


typedef struct ViewPresetResult {
    f32 y0;
    f32 z0;
    s16 pitch0;
    u8 pad_0A[2];
    f32 y1;
    f32 z1;
    s16 pitch1;
    u8 pad_16[2];
    f32 y2;
    f32 z2;
    s16 pitch2;
} ViewPresetResult;
typedef struct ViewPresetArgCamera {
    s16 pad_00;
    s16 car_index;
    u8 pad_04[0xA0];
    s16 view_preset;
} ViewPresetArgCamera;


typedef struct CameraResetState {
    s16 unused_halfword;
    s16 car_index;            /* 0x02 */
    s16 flags;
    s16 pitch;            /* 0x06 */
    f32 pers;
    f32 asp;
    CameraResetVec pos;    /* 0x10 */
    u8 pad_1C[0xC];
    CameraResetVec intr;   /* 0x28 */
    f32 mtx[3][4];        /* 0x34 */
    CameraResetVec up_vec;
    f32 uphill_blend;             /* 0x70 */
    u8 pad_74[4];
    s16 state_timer;
    u8 pad_7A[2];
    f32 pos_drop;
    f32 intr_drop;
    f32 prev_speed;
    s32 boost_frames;
    CameraResetVec offset; /* 0x8C */
    CameraResetVec intr_offset;
    s16 view_preset;             /* 0xA4 */
    s16 saved_view_preset;         /* 0xA6 */
    u16 state;
    u8 pad_AA[0x1E4 - 0xAA];
    CameraResetVec blend_start_pos;
    f32 blend_t;
    f32 blend_speed;
    s16 blend_timer;
    s16 roll;
} CameraResetState;


/* translate the locked-cache matrix A */

/* look point: matrix A applied to (0, 0, -10) */
#define camera_update_look(cam) { \
    mathutil_mtxA_point_z(-10.0f, (Vec3 *)&cam->intr); \
}

void camera_reset_view(CameraResetState *cam, f32 asp) {
    ViewPresetResult out;
    f32 mtx[3][4];
    CameraResetVec pos;

    cam->state = 0;
    cam->view_preset = 1;
    if ((u32)camera_get_view_count() == 1 && (s32)replay_is_playing() == 0) {
        cam->view_preset = game_progress_get_view_preset();
    }
    cam->saved_view_preset = cam->view_preset;
    camera_get_view_preset( (ViewPresetCamera *)((ViewPresetArgCamera *)cam), (CameraOutput *)(ViewPresetResult *)(&out));
    car_get_pos(cam->car_index, &pos);
    car_get_body_mtx(cam->car_index, cam->mtx);
    mathutil_mtxA_set_3x3(cam->mtx);
    mathutil_mtxA_set_translate((Vec3 *)&pos);
    {
        CameraResetVec up = {0.0f, 1.0f, 0.0f};
        mathutil_mtxA_tf_vec((void *)&up, (void *)&cam->up_vec);
    }
    {
        CameraResetVec offset = {0.0f, 0.0f, 0.0f};
        offset.y = out.y0;
        offset.z = out.z0;
        cam->offset = offset;
    }
    cam->pitch = out.pitch0;
    cam->pers = 55.0f;
    cam->asp = asp;
    cam->prev_speed = 0.0f;
    cam->state_timer = 0;
    cam->pos_drop = 0.0f;
    cam->intr_drop = 0.0f;
    cam->boost_frames = 0;
    mathutil_mtxA_set_3x3(cam->mtx);
    mathutil_mtxA_set_translate(&pos);
    mathutil_mtxA_tf_point( (void *)((CamPointVec *)&cam->offset), (void *)((CamPointVec *)&cam->pos));
    mathutil_mtxA_set_3x3(cam->mtx);
    mathutil_mtxA_set_translate(&cam->pos);
    mathutil_mtxA_rotate_x(cam->pitch);
    camera_update_look(cam);
    cam->blend_start_pos = cam->pos;
    cam->blend_t = 0.0f;
    cam->blend_speed = 0.0f;
    cam->roll = 0;
    cam->blend_timer = -1;
    {
        CameraResetVec forward = {0.0f, 0.0f, -1.0f};
        cam->intr_offset = forward;
    }
    {
        CameraResetVec car_pos;
        car_get_pos(cam->car_index, &car_pos);
        car_get_body_mtx(cam->car_index, mtx);
        mathutil_mtxA_set_3x3(mtx);
        mathutil_mtxA_set_translate(&car_pos);
    }
    cam->uphill_blend = camera_update_uphill_blend( (void *)(CameraResetState *)(cam));
    cam->state_timer = 0;
    if (cam->view_preset < 5) {
        cam->offset.y = cam->offset.y + (f32)(cam->uphill_blend * (out.y2 - cam->offset.y));
        cam->offset.z = cam->offset.z + (f32)(cam->uphill_blend * (out.z2 - cam->offset.y));
        {
            f64 angle = cam->pitch;
            f32 delta;
            f32 weight = cam->uphill_blend;
            f32 step;
            f64 half;
            delta = out.pitch2 - cam->pitch;
            step = weight * delta;
            half = step / 2.0;
            cam->pitch = angle + half;
        }
        mathutil_mtxA_set_3x3(cam->mtx);
        mathutil_mtxA_set_translate(&pos);
        mathutil_mtxA_tf_point( (void *)((CamPointVec *)&cam->offset), (void *)((CamPointVec *)&cam->pos));
        mathutil_mtxA_set_3x3(cam->mtx);
        mathutil_mtxA_set_translate(&cam->pos);
        mathutil_mtxA_rotate_x(cam->pitch);
        camera_update_look(cam);
    }
    game_camera_stop_shake(((s32)camera_get_current_view()));
}

typedef struct {
    u32 x;
    u32 y;
    u32 z;
} Triple;
typedef struct M90 { f32 m[3][4]; } M90;
struct GameCameraExecState {
u8 pad_0[2];
s16 car_index;
s16 flags, pitch;
f32 pers, asp;
V90 pos, prev_pos, intr;
M90 mtx;
V90 up_vec;
f32 uphill_blend, boost_pers;
s16 state_timer;
u8 pad_7A[2];
f32 pos_drop, intr_drop, prev_speed;
s32 boost_frames;
V90 offset;
u8 pad_98[0xC];
s16 view_preset, saved_view_preset, state;
u8 pad_AA[2];
M90 cam_old_mtx, cam_mtx;
u8 pad_10C[0xD4];
s32 goal_move_frames;
V90 blend_start_pos;
f32 blend_t, blend_speed;
s16 blend_timer, roll;
};
typedef struct Output90 {
f32 y0, z0; s16 pitch0; u8 pad_A[2];
f32 y1, z1; s16 pitch1; u8 pad_16[2];
f32 y2, z2; s16 pitch2; u8 pad_22[2];
} Output90;

/* camera.c .data before GameCameraExec's jump table, in retail order */
u8 camera_unused_ascending_bytes[0xC] = {
    0x00, 0x01, 0x05, 0x07, 0x08, 0x0C, 0x0D, 0x10, 0x12, 0x17, 0x00, 0x00
};
static char camera_view_str_overtake[9] = "OVERTAKE";
static char camera_view_str_jump[5] = "JUMP";
static char camera_view_str_enemyhit[9] = "ENEMYHIT";
static char camera_view_str_wallhit[8] = "WALLHIT";
static char camera_view_str_sidebyside[11] = "SIDEBYSIDE";
static char camera_view_str_start[6] = "START";
static char camera_view_str_goal[5] = "GOAL";
static char camera_view_str_lap[4] = "LAP";
static char *camera_view_replay_event_names[8] = {
    camera_view_str_overtake, camera_view_str_jump, camera_view_str_enemyhit, camera_view_str_wallhit,
    camera_view_str_sidebyside, camera_view_str_start, camera_view_str_goal, camera_view_str_lap
};
/* the table of camera_get_view_preset */
CameraViewSet camera_view_preset_offsets[6] = {
    {{{1.5f, 0.0f, -212}, {1.5f, 0.0f, -212}, {1.5f, 0.0f, 6826}}},
    {{{2.94f, 7.19f, -2065}, {4.0f, 5.0f, -1536}, {3.24f, 8.92f, 2304}}},
    {{{7.6f, 12.3f, -3584}, {8.8f, 5.9f, -4352}, {4.1f, 9.0f, 4096}}},
#if VERSION == VERSION_JPN
    {{{13.01f, 14.69f, -4600}, {13.01f, 14.69f, -4600}, {8.5f, 21.0f, 4864}}},
#else
    {{{12.5f, 14.69f, -4600}, {12.5f, 14.69f, -4600}, {8.5f, 21.0f, 4864}}},
#endif
    {{{1.5f, 6.0f, -802}, {1.8f, 4.3f, 102}, {2.3f, 7.0f, 4357}}},
    {{{6.0f, 10.0f, -2823}, {6.0f, 10.3f, -760}, {4.57f, 15.07f, 4357}}},
};
/* the table of GameCameraExec */
static GameCameraPose camera_view_input_offsets[12] = {
    {{0.5f, 1.5f, 5.0f}, {0.5f, 1.5f, 0.0f}, 8192, 0},
    {{-0.5f, 1.5f, 5.0f}, {-0.5f, 1.5f, 0.0f}, -8192, 0},
    {{4.0f, 10.0f, -13.0f}, {0.0f, 0.2f, 13.0f}, 5461, 0},
    {{-4.0f, 10.0f, -13.0f}, {0.0f, 0.2f, 13.0f}, -5461, 0},
    {{4.0f, 0.5f, 5.0f}, {0.0f, 0.9f, 0.0f}, 3640, 0},
    {{-4.0f, 0.5f, 5.0f}, {-0.0f, 0.9f, 0.0f}, -3640, 0},
    {{8.0f, 3.0f, -5.0f}, {0.0f, 2.0f, 0.0f}, 0, 0},
    {{-8.0f, 3.0f, -5.0f}, {0.0f, 2.0f, 0.0f}, 0, 0},
    {{-2.5f, 2.0f, 8.0f}, {-1.0f, 1.8f, -1.0f}, 0, 0},
    {{2.5f, 2.0f, 8.0f}, {1.0f, 1.8f, -1.0f}, 0, 0},
    {{-1.5f, 2.0f, -3.8f}, {0.2f, 1.6f, 0.0f}, 0, 0},
    {{1.5f, 2.0f, -3.8f}, {-0.2f, 1.6f, 0.0f}, 0, 0},
};

/* case 3's camera object */
#define OBJ90 ((RoadCosCarBody *)v3)
static inline int bad90(f32 x) {
return (*(u32 *)&x & 0x7F800000) == 0x7F800000;
}
#define CLAMPV90(v, lo, hi) ((v) < (lo) ? (lo) : ((v) > (hi) ? (hi) : (v)))
static inline f32 scale_clamp90(f32 v, f32 k, f32 lo, f32 hi) { return CLAMPV90(v * k, lo, hi); }
/* Courses 0x21 and 0x57 use the special side offsets. */
static inline s32 special_course90(void) {
    s16 c = stage_get_course_id();
    return c == 0x21 || c == 0x57;
}
static inline f64 rate_clamp90(f64 v) { f32 lo = 0.01f; return CLAMPV90(v, lo, 0.05); }
/* eased approach rate: shrinks as `cur` nears 3.0, clamped to [0.08, hi] */
#define RATE90(cur) (0.2 - 0.04 * (f32)(3.0f - (cur)))
#define CLAMP90(cur, hi) ((RATE90(cur) < 0.08) ? 0.08 : (RATE90(cur) > (hi)) ? (hi) : RATE90(cur))
/* speed-dependent fov blend rate, clamped to [0.01, 0.05] */
#define FOVRATE90(speed) (0.05 - 4e-5f * (speed))
/* The four vec_set_xyz calls in the NaN reset block at the end: F-Zero AX (disc GFZJ8P Rev C, main.dol, 80069720) has all its values in
 * registers before the first store of each vector, as the setter does; where it stores members one by one, earlier in
 * the function, each store follows its own load. With plain stores 30 rows differ here, all register numbers of the
 * constants. */
void GameCameraExec(struct GameCameraExecState *cam) {
    GameCameraCarBody *car_body;
    s8 port;
    s32 is_wheel;
    u32 airborne;
    signed int on_cylinder;
    M90 car_mtx;
    Output90 preset;
    M90 goal_mtx;
    Triple car_pos;
    V90 up_goal;
    V90 pos_goal;
    V90 car_move;
    V90 local_offset;
    V90 intr_goal;
    V90 car_view_pos;
    V90 local_pos;
    V90 above_car;
    V90 local_point;
    V90 local_normal;
    V90 ground_normal;
    s16 view_angles[4];
    s16 move_angles[4];
    f32 sin_pitch, cos_pitch, sin_yaw, cos_yaw;
    s16 view_pitch, view_yaw;
    struct CameraCarProgress *progress;
    f32 speed;
    f32 offset_y;
    f32 offset_z;
    f32 fovAdd;
    f32 fov;
    f32 k;
    f32 fovt;
    f32 drop;
    u32 car_flags;
    s16 angle;
    union {
        s32 invalid;
        GameCameraCarBody *object;
    } transition_state90;
#define bad transition_state90.invalid

    port = car_get_port(cam->car_index);
    if (port == 0xFFFFFFFF) {
        is_wheel = 0;
    } else {
        switch (pad_get_controller_kind(port) & 0xFF) {
        case 2: case 3: case 4: is_wheel = 1; break;
        default: is_wheel = 0; break;
        }
    }
    mathutil_mtxA_push();
    cam->prev_pos = cam->pos;
    car_body = car_get_body(cam->car_index);
    progress = car_get_progress(cam->car_index);
    car_get_pos(cam->car_index, (Vec3 *)&car_pos);
    car_get_body_mtx(cam->car_index, &car_mtx);
    speed = car_get_speed(cam->car_index);
    car_flags = car_get_flags(cam->car_index);
    if (progress) {
        if (progress->m_search & 0x1000000) on_cylinder = 1;
        else on_cylinder = 0;
    } else on_cylinder = 0;
    camera_update_view_state(cam);
    switch (cam->state) {
    case 0: {
            cam->goal_move_frames = 0;
            camera_update_view_preset((ViewPresetSelectCamera *)cam);
            camera_get_view_preset((ViewPresetCamera *)cam, (CameraOutput *)&preset);
            fovt = CLAMPV90(speed, 0.0f, 1500.0f);
            if (bad90(fovt)) fovt = 0.0f;
            fovt /= 1500.0f;
            fovAdd = 53.0f * (f32)(fovt * fovt);
            offset_y = preset.y0 + (fovt * (preset.y1 - preset.y0));
            offset_z = preset.z0 + (fovt * (preset.z1 - preset.z0));
            angle = preset.pitch0 + (fovt * (preset.pitch1 - preset.pitch0));
            if ((s8)camera_get_mode() == 1) fovAdd /= 3.0f;
            fov = 55.0f + fovAdd;
            if (cam->view_preset == 3) {
                fov = 55.0f;
                offset_y = preset.y0;
                offset_z = preset.z0;
                angle = preset.pitch0;
            }
            if (cam->view_preset < 5) {
                camera_update_uphill_blend(cam);
                offset_y += (cam->uphill_blend * (preset.y2 - offset_y));
                offset_z += (cam->uphill_blend * (preset.z2 - offset_z));
                angle = angle + (cam->uphill_blend * (preset.pitch2 - angle)) / 2.0;
            }
            k = rate_clamp90(FOVRATE90(speed));
            if (car_flags & 0x400040) {
                cam->boost_pers = scale_clamp90(cam->pers, 1.35f, 80.0f, 108.0f);
                if ((s8)camera_get_mode() == 1)
                    cam->boost_pers = scale_clamp90(cam->pers, 1.2f, cam->pers, 90.0f);
            } else if ((car_flags & 0x20) && cam->view_preset != 3) {
                if (cam->boost_frames < 20) cam->boost_frames++;
                if (cam->boost_frames > 10) {
                    if (cam->prev_speed < speed)
                        cam->pers = ((cam->pers) + (f32)((0.2f) * ((cam->boost_pers) - (cam->pers))));
                    else
                        cam->pers = ((f32)((cam->pers) + ((fov) - (cam->pers)) * 0.01));
                    cam->prev_speed = speed;
                } else {
                    if (cam->view_preset == 2)
                        cam->pers = ((cam->pers) + (f32)((0.05f) * ((80.0f) - (cam->pers))));
                    else
                        cam->pers = ((cam->pers) + (f32)((0.1f) * ((80.0f) - (cam->pers))));
                    if ((s8)camera_get_mode() == 1)
                        cam->pers = ((cam->pers) + (f32)((0.1f) * ((fov) - (cam->pers))));
                }
            } else {
                if (cam->boost_frames > 0) cam->boost_frames--;
                if (cam->boost_frames > 10) {
                    if (cam->prev_speed < speed)
                        cam->pers = ((cam->pers) + (f32)((0.2f) * ((cam->boost_pers) - (cam->pers))));
                    else
                        cam->pers = ((f32)((cam->pers) + ((fov) - (cam->pers)) * 0.01));
                    cam->prev_speed = speed;
                } else
                    cam->pers = ((cam->pers) + ((k) * ((fov) - cam->pers)));
            }
            cam->offset.y = ((f32)((cam->offset.y) + ((offset_y) - (cam->offset.y)) * 0.15));
            cam->offset.z = ((f32)((cam->offset.z) + ((offset_z) - (cam->offset.z)) * 0.15));
            cam->pitch = cam->pitch + 0.15 * (angle - cam->pitch);
            camera_get_car_move((u8)cam->car_index, (camera_get_position_delta_Vec3 *)&car_move);
            if (!is_wheel && (s32)car_has_drifting_corner(cam->car_index) == 1 && cam->view_preset != 0 && !(car_flags & 0x100)) {
                mathutil_mtxA_from_look_dir(&cam->pos, &cam->up_vec, &car_move);
                mathutil_mtxA_to_mtx(&goal_mtx);
            } else if ((car_flags & 2) && cam->view_preset != 0 && 0.0f == car_body->ground_proximity) {
                mathutil_mtxA_set_3x3(&car_mtx);
                mathutil_mtxA_rigid_inv_tf_vec(&car_move, &car_move);
                mathutil_vec_to_euler(&car_move, &move_angles);
                if (move_angles[0] > -0x100) move_angles[0] = -0x100;
                if (move_angles[0] < -0x500) move_angles[0] = -0x500;
                if (move_angles[1] > 100) move_angles[1] = 100;
                if (move_angles[1] < -100) move_angles[1] = -100;
                mathutil_mtxA_push();
                mathutil_euler_to_vec(&move_angles, 1.0f, &car_move);
                mathutil_mtxA_pop();
                mathutil_mtxA_tf_vec(&car_move, &car_move);
                mathutil_mtxA_from_look_dir(&cam->pos, &cam->up_vec, &car_move);
                mathutil_mtxA_to_mtx(&goal_mtx);
            } else {
                mathutil_mtx_copy(&car_mtx, &goal_mtx);
            }
            mathutil_mtxA_from_mtx((V90 *)&goal_mtx);
            mathutil_mtxA_rotate_y((s32)(182.04445f * (s16)(s32)(0.4f * car_body->draw_yaw)));
            mathutil_mtxA_to_mtx(&goal_mtx);
            k = (((f32)(speed / 5000.0f)) < 0.05) ? 0.05 : ((f32)(speed / 5000.0f)) > 0.12 ? (0.12) : ((f32)(speed / 5000.0f));
            k *= car_get_camera_follow_rate(cam->car_index);
            if (cam->view_preset == 2) k *= 1.2;
            if (cam->view_preset == 3) k *= 1.4;
            if (cam->view_preset == 0) k = 0.2f;
            if (on_cylinder) {
                camera_calc_road_forward_cos((RoadCosCarBody *)car_body);
                k = 0.2f;
            }
            if (car_get_camera_road_up_flag(cam->car_index) == 0)
                mathutil_mtx_quat_slerp(&cam->mtx, k, &goal_mtx, &cam->mtx);
            mathutil_mtxA_set_3x3(&cam->mtx);
            mathutil_mtxA_set_translate((Vec3 *)&car_pos);
            mathutil_mtxA_tf_point(&cam->offset, &cam->pos);
            mathutil_mtxA_set_translate((Vec3 *)&cam->pos);
            mathutil_mtxA_rotate_x(cam->pitch);
            mathutil_mtxA_point_z(-10.0f, (Vec3 *)&cam->intr);
            if (car_get_camera_road_up_flag(cam->car_index) != 0)
                car_get_road_up(cam->car_index, (u32 *)&up_goal);
            else {
                mathutil_mtxA_set_3x3(&car_mtx);
                mathutil_mtxA_set_translate((Vec3 *)&car_pos);
                { V90 up = {0.0f, 1.0f, 0.0f}; up_goal = up; }
                mathutil_mtxA_tf_vec(&up_goal, &up_goal);
            }
            airborne = car_flags & 2;
            k = 0.1f;
            if (airborne) k = 0.3f;
            k *= car_get_camera_up_rate(cam->car_index);
            if (cam->view_preset == 2) k *= 1.2;
            if (cam->view_preset == 3) k *= 1.7;
            if (cam->view_preset == 0) k = 0.2f;
            mathutil_vec_lerp(&cam->up_vec, &up_goal, &cam->up_vec, k);
            if (cam->view_preset == 1 || cam->view_preset == 2 || cam->view_preset == 4) {
                s32 active = 0;
                if (airborne) {
                    if (cam->state_timer < 5) cam->state_timer++;
                } else cam->state_timer = 0;
                if (cam->state_timer > 1) active = 1;
                if (active) {
                    if (on_cylinder || special_course90()) {
                        switch (cam->view_preset) {
                        case 4:
                            drop = 0.5f;
                            cam->pos_drop += (-drop - cam->pos_drop) * CLAMP90(cam->pos_drop, 0.2);
                            cam->intr_drop += (drop - cam->intr_drop) * CLAMP90(cam->intr_drop, 0.2);
                            break;
                        case 1:
                            drop = 1.5f;
                            cam->pos_drop += (-drop - cam->pos_drop) * CLAMP90(cam->pos_drop, 0.1);
                            cam->intr_drop += (drop - cam->intr_drop) * CLAMP90(cam->intr_drop, 0.1);
                            break;
                        case 2:
                            drop = 2.3f;
                            cam->pos_drop += (f32)(0.2f * (-drop - cam->pos_drop));
                            cam->intr_drop += (f32)(0.2f * (drop - cam->intr_drop));
                            break;
                        default:
                            drop = 2.3f;
                            cam->pos_drop += (f32)(0.2f * (-drop - cam->pos_drop));
                            cam->intr_drop += (f32)(0.2f * (drop - cam->intr_drop));
                            break;
                        }
                    } else {
                        switch (cam->view_preset) {
                        case 4:
                            drop = 0.5f;
                            cam->pos_drop += (drop - cam->pos_drop) * CLAMP90(cam->pos_drop, 0.2);
                            cam->intr_drop += (drop - cam->intr_drop) * CLAMP90(cam->intr_drop, 0.2);
                            break;
                        case 1:
                            drop = 1.5f;
                            cam->pos_drop += (drop - cam->pos_drop) * CLAMP90(cam->pos_drop, 0.2);
                            cam->intr_drop += (drop - cam->intr_drop) * CLAMP90(cam->intr_drop, 0.2);
                            break;
                        case 2:
                            drop = 2.3f;
                            cam->pos_drop += (f32)(0.2f * (drop - cam->pos_drop));
                            cam->intr_drop += (f32)(0.2f * (drop - cam->intr_drop));
                            break;
                        default:
                            drop = 2.3f;
                            cam->pos_drop += (f32)(0.2f * (drop - cam->pos_drop));
                            cam->intr_drop += (f32)(0.2f * (drop - cam->intr_drop));
                            break;
                        }
                    }
                } else {
                    cam->pos_drop += (f32)(0.05f * -cam->pos_drop);
                    cam->intr_drop += (f32)(0.05f * -cam->intr_drop);
                }
                mathutil_mtxA_set_3x3(&cam->mtx);
                mathutil_mtxA_set_translate((Vec3 *)&car_pos);
                local_offset = cam->offset;
                local_offset.y -= cam->pos_drop;
                mathutil_mtxA_tf_point(&local_offset, &cam->pos);
                mathutil_mtxA_rigid_inv_tf_point((Vec3f *)&cam->intr, (Vec3f *)&local_offset);
                { f32 k = 0.7f; local_offset.y -= (f32)(cam->intr_drop * k); }
                mathutil_mtxA_tf_point(&local_offset, &cam->intr);
            }
            if ((u32)camera_get_view_count() == 1 && replay_is_playing() == 0) game_progress_set_view_preset(cam->saved_view_preset);
            game_camera_update_shake((GameCameraShakeView *)cam);
            break;
        }
    case 1: {
            u8 *entry;
            GameCameraPose *pose;
            camera_update_view_preset((ViewPresetSelectCamera *)cam);
            pose = &camera_view_input_offsets[cam->view_preset];
            mathutil_mtxA_set_3x3(&car_mtx);
            mathutil_mtxA_set_translate((Vec3 *)&car_pos);
            mathutil_mtxA_tf_point(&pose->position, &cam->pos);
            mathutil_mtxA_tf_point(&pose->target, &cam->intr);
            cam->pers = ((f32)((cam->pers) + ((55.0) - (cam->pers)) * 0.3));
            break;
        case 2:
            if (!cam->goal_move_frames) camera_reset_goal_moves((GoalMoveResetCamera *)cam);
            camera_update_goal_moves((GoalMoveUpdateCamera *)cam);
            cam->goal_move_frames++;
            break;
        case 3: {
#define unused_car_body target_state90
                if (150.0 == car_get_restart_timer(cam->car_index)) {
                    cam->blend_start_pos = cam->pos;
                    cam->blend_t = 0.0f;
                    cam->blend_speed = 0.0f;
                }
                entry = (u8 *)car_get_body(cam->car_index);
                camera_get_view_preset((ViewPresetCamera *)cam, (CameraOutput *)&preset);
                {
#undef OBJ90
#define OBJ90 ((GameCameraCarBody *)entry)
                    {
                        V90 v = {0.0f, 0.0f, 0.0f};
                        v.y = preset.y0;
                        v.z = preset.z0;
                        local_pos = v;
                    }
                    mathutil_mtxA_from_mtx((V90 *)(entry + (size_t)&((GameCameraCarBody *)0)->restart_mtx));
                    mathutil_mtxA_tf_point(&local_pos, &pos_goal);
                    { V90 up = {0.0f, 1.0f, 0.0f}; up_goal = up; }
                    mathutil_mtxA_tf_vec(&up_goal, &up_goal);
                    mathutil_mtxA_set_3x3(&car_mtx);
                    mathutil_mtxA_set_translate((Vec3 *)&car_pos);
                    mathutil_mtxA_tf_point(&local_pos, &car_view_pos);
                    mathutil_mtxA_set_translate((Vec3 *)&car_view_pos);
                    mathutil_mtxA_rotate_x(preset.pitch0);
                    mathutil_mtxA_point_z(-10.0f, (Vec3 *)&intr_goal);
                    if ((f32)(u32)(car_get_restart_timer(cam->car_index) - 20) < 65.0f ) cam->blend_speed -= 0.00023668639f;
                    else cam->blend_speed += 0.00023668639f;
                    cam->blend_t += cam->blend_speed;
                    cam->blend_t = ((cam->blend_t) < 0.0f ? (0.0f) : (cam->blend_t) > 1.0f ? (1.0f) : (cam->blend_t));
                    mathutil_vec_lerp(&cam->blend_start_pos, &pos_goal, &cam->pos, cam->blend_t);
                    mathutil_vec_lerp(&cam->intr, &intr_goal, &cam->intr, 0.2f );
                    mathutil_vec_lerp(&cam->up_vec, &up_goal, &cam->up_vec, 0.2f );
                    mathutil_mtx_copy((entry + (size_t)&((GameCameraCarBody *)0)->body_mtx), &cam->mtx);
                    cam->pers = ((f32)((cam->pers) + ((55.0) - (cam->pers)) * 0.3));
                    break;
                }
            }
        }
    case 5:
        if (!(car_body->flags2 & 0x10))
            mathutil_vec_lerp(&cam->intr, &car_pos, &cam->intr, 0.2f );
        game_camera_update_shake((GameCameraShakeView *)cam);
        break;
    case 6: {
            if (cam->blend_timer < 0) {
                cam->blend_start_pos = cam->pos;
                cam->blend_t = 0.0f;
                cam->blend_speed = 0.0f;
                cam->blend_timer = 120;
            }
            if (cam->blend_timer) cam->blend_timer--;
            car_body = car_get_body(cam->car_index);
            mathutil_mtxA_set_3x3(&car_mtx);
            mathutil_mtxA_set_translate((Vec3 *)&car_pos);
            { V90 up = {0.0f, 1.0f, 0.0f}; up_goal = up; }
            mathutil_mtxA_tf_vec(&up_goal, &up_goal);
            cam->view_preset = 5;
            camera_get_view_preset((ViewPresetCamera *)cam, (CameraOutput *)&preset);
            {
                V90 v = {0.0f, 0.0f, 0.0f};
                v.y = preset.y0;
                v.z = preset.z0;
                local_point = v;
            }
            mathutil_mtxA_from_look_dir(&car_pos, &up_goal, &progress->road_forward);
            if (!(progress->m_search & 0x1000000))
                mathutil_mtxA_translate_xyz(-progress->rel_xpos, 0.0f , 0.0f );
            mathutil_mtxA_tf_point(&local_point, &pos_goal);
            mathutil_mtxA_set_3x3(&car_mtx);
            mathutil_mtxA_set_translate((Vec3 *)&car_pos);
            { V90 up = {0.0f, 3.0f, 0.0f}; local_point = up; }
            mathutil_mtxA_tf_point(&local_point, &above_car);
            if ((f32)(u32)cam->blend_timer < 60.0f ) cam->blend_speed -= 0.00027777778f;
            else cam->blend_speed += 0.00027777778f;
            cam->blend_t += cam->blend_speed;
            cam->blend_t = ((cam->blend_t) < 0.0f ? (0.0f) : (cam->blend_t) > 1.0f ? (1.0f) : (cam->blend_t));
            if (cam->blend_timer == 0) cam->blend_t = 1.0f;
            mathutil_vec_lerp(&cam->blend_start_pos, &pos_goal, &cam->pos, cam->blend_t);
            mathutil_vec_lerp(&cam->intr, &above_car, &cam->intr, 0.2f );
            mathutil_vec_lerp(&cam->up_vec, &up_goal, &cam->up_vec, 0.2f );
            mathutil_mtx_copy(&car_body->body_mtx, &cam->mtx);
            cam->pers = ((f32)((cam->pers) + ((55.0) - (cam->pers)) * 0.3));
            game_camera_update_shake((GameCameraShakeView *)cam);
            break;
        }
    }
    bad = 0;
    debug_text_set_pos_in_cells(20,5);
    if (mathutil_mtx_is_nan_or_inf((f32 *)&cam->cam_mtx)) { debug_text_puts("NaN cam_mtx\n"); bad = 1; }
    if (mathutil_mtx_is_nan_or_inf((f32 *)&cam->cam_old_mtx)) { debug_text_puts("NaN cam_old_mtx\n"); bad = 1; }
    if (mathutil_vec_is_nan_or_inf((f32 *)&cam->pos)) { debug_text_puts("NaN cam_pos\n"); bad = 1; }
    if (mathutil_vec_is_nan_or_inf((f32 *)&cam->up_vec)) { debug_text_puts("NaN cam_up_vec\n"); bad = 1; }
    if (mathutil_vec_is_nan_or_inf((f32 *)&cam->intr)) { debug_text_puts("NaN cam_intr\n"); bad = 1; }
    if (bad90(cam->pers)) { debug_text_puts("NaN cam_pers\n"); bad = 1; }
    if (bad90(cam->asp)) { debug_text_puts("NaN cam_asp\n"); bad = 1; }
    if (bad) {
        mathutil_mtx_from_identity(&cam->cam_mtx);
        mathutil_mtx_from_identity(&cam->cam_old_mtx);
        mathutil_mtx_from_identity(&cam->mtx);
        vec_set_xyz(&cam->pos, 0.0f , 2.94f , 7.19 + (f32)(5.0f *cam->car_index));
        vec_set_xyz(&cam->prev_pos, 0.0f , 2.94f , 7.19 + (f32)(5.0f *cam->car_index));
        vec_set_xyz(&cam->intr, 0.0f , 1.0f , 5.0f *cam->car_index);
        vec_set_xyz(&cam->up_vec, 0.0f, 1.0f, 0.0f);
        cam->pers = 55.0f;
        cam->asp = get_aspect_ratio();
    }
    mathutil_mtx_copy(&cam->cam_mtx, &cam->cam_old_mtx);
    if (cam->state == 2) {
        car_get_ground_normal(cam->car_index, &ground_normal);
        mathutil_calc_look_at_pitch_yaw(&cam->pos, &cam->intr, &view_pitch, &view_yaw);
        mathutil_sin_cos_split(view_pitch, &sin_pitch, &cos_pitch);
        mathutil_sin_cos_split(view_yaw, &sin_yaw, &cos_yaw);
        mathutil_mtxA_from_rotate_y_s_c(sin_yaw, cos_yaw);
        mathutil_mtxA_rotate_x_s_c(sin_pitch, cos_pitch);
        mathutil_mtxA_rigid_inv_tf_vec(&ground_normal, &local_normal);
        {
            s16 yaw = -mathutil_atan2(local_normal.x, local_normal.y);
            mathutil_mtxA_from_view_look_at_roll(&cam->pos, &cam->intr, (cam->roll + yaw));
        }
    } else {
        mathutil_mtxA_from_view_look_at_up(&cam->pos, &cam->up_vec, &cam->intr);
    }
    mathutil_mtxA_to_mtx(&cam->cam_mtx);
    mathutil_mtxA_to_euler_yxz(view_angles);
    frustum_set_camera(&cam->pos, &view_angles, cam->pers, cam->asp, 0.0f , 0.0f );
    frustum_get((u8 *)cam + 0x15C);
    mathutil_mtxA_pop();
}

static u8 camera_view_debug_strings[0x58] = {
    0x50U, 0x45U, 0x52U, 0x53U, 0x3AU, 0x25U, 0x33U, 0x2EU, 0x31U, 0x66U, 0x0AU, 0x00U, 0x79U, 0x3AU, 0x25U, 0x36U,
    0x2EU, 0x32U, 0x66U, 0x20U, 0x79U, 0x5FU, 0x6FU, 0x66U, 0x73U, 0x3AU, 0x25U, 0x36U, 0x2EU, 0x32U, 0x66U, 0x0AU,
    0x7AU, 0x3AU, 0x25U, 0x36U, 0x2EU, 0x32U, 0x66U, 0x20U, 0x7AU, 0x5FU, 0x6FU, 0x66U, 0x73U, 0x3AU, 0x25U, 0x36U,
    0x2EU, 0x32U, 0x66U, 0x0AU, 0x00U, 0x00U, 0x00U, 0x00U, 0x70U, 0x69U, 0x74U, 0x63U, 0x68U, 0x3AU, 0x25U, 0x30U,
    0x34U, 0x68U, 0x78U, 0x20U, 0x70U, 0x69U, 0x74U, 0x63U, 0x68U, 0x5FU, 0x6FU, 0x66U, 0x73U, 0x3AU, 0x25U, 0x30U,
    0x34U, 0x68U, 0x78U, 0x0AU, 0x00U, 0x00U, 0x00U, 0x00U
};

TransitionPreset camera_goal_move_presets[5] = {
    {57, 0.01f, {0, {-2.341f, 0.694f, -4.335f}, {8.533f, 1.024f, 14.523f}, 35.0f, 0}, {0, {-3.513f, 2.371f, -3.625f}, {11.141f, -4.845f, 11.095f}, 41.0f, 0}, 2},
    {82, 0.043f, {0, {1.79f, 0.731f, -3.236f}, {-0.028f, 1.011f, 0.12f}, 75.0f, -6144}, {0, {1.971f, 4.075f, 2.274f}, {-1.087f, -1.77f, -0.117f}, 47.0f, 0}, 3},
    {47, 0.01f, {0, {-7.889f, 1.998f, -6.905f}, {3.096f, 1.195f, 2.176f}, 96.0f, -8192}, {0, {-3.131f, 0.747f, -2.232f}, {3.096f, 1.195f, 2.176f}, 61.0f, 4096}, 3},
    {48, 0.079f, {0, {6.808f, 10.837f, -12.734f}, {-1.771f, 0.822f, -0.011f}, 49.0f, -10240}, {0, {2.098f, 0.294f, 3.707f}, {0.305f, 0.852f, 0.384f}, 69.0f, 0}, 2},
    {500, 0.013f, {0, {-2.243f, 2.682f, 53.967f}, {1.904f, -5.061f, -3.885f}, 55.0f, -2048}, {0, {-2.307f, 5.393f, -40.837f}, {0.123f, 0.406f, 1.485f}, 80.0f, 2048}, 2},
};

#include "mathutil_mtxA_set_translate.h"

struct Self {
    u8 pad_0[0x2];
    s16 id;
    u8 pad_4[0x6C];
    f32 uphill_blend;
};

struct Ent {
    u8 pad_0[0x7C];
    u32 m_search;
};

struct Big {
    u8 pad_0[0x30];
};


f32 camera_update_uphill_blend(void *camera) {
    struct Self *self = (struct Self *)camera;
    struct Ent *ent;
    s32 flag;
    u32 sect_id;
    u32 ratio_bits;
    struct Vec3 pos;
    struct Vec3 local_point;
    struct Vec3 hit_point;
    struct Vec3 high_point;
    struct Vec3 hit_normal;
    struct Big big;
    f32 res;
    f32 cur;
    f64 scaled;

    mathutil_mtxA_push();
    ent = car_get_progress(self->id);
    if (ent == 0) {
        return 0.0f;
    }
    flag = ((ent->m_search >> 24) & 1);
    car_get_pos(self->id, &pos);
    car_get_body_mtx(self->id, &big);
    mathutil_mtxA_set_3x3(&big);

    mathutil_mtxA_set_translate(&pos);

    local_point.x = 0.0f;
    local_point.y = -13.0f;
    local_point.z = -20.0f;
    mathutil_mtxA_tf_point(&local_point, &hit_point);

    local_point.y = 13.0f;
    mathutil_mtxA_tf_point(&local_point, &high_point);

    sect_id = coli_find_nearest_sect(&high_point, &ratio_bits);
    coli_sweep_course(&hit_point, &high_point, &ratio_bits, &hit_normal, 0x80000 + 1, &sect_id, 1, 0, 0, 0);
    mathutil_mtxA_set_3x3(&big);

    mathutil_mtxA_set_translate(&pos);
    mathutil_mtxA_rigid_inv_tf_point(&hit_point, &hit_point);

    res = CLAMPV90(1.2 + hit_point.y, 0.0, 3.0);
    res = res / 3.0;
    if (flag) {
        res = 0.3f;
    }
    cur = self->uphill_blend;
    scaled = 0.08 * (res - cur);
    self->uphill_blend = (cur + scaled);
    mathutil_mtxA_pop();
    return res;
}

extern u32 car_get_flags(int);
extern u16 car_get_restart_timer(int);


typedef struct ViewStateCamera {
    u8 pad_00[2];
    s16 car_index;
} ViewStateCamera;

void camera_update_view_state(void *camera) {
    ViewStateCamera *obj = (ViewStateCamera *)camera;
    s16 cur_state;
    u16 port;
    u8 camera_slot;

    port = car_get_port(obj->car_index);
    camera_slot = car_get_camera_slot(obj->car_index);
    cur_state = camera_get_view_state(camera_slot);
    if ((mode_current != 9) && (car_get_flags(obj->car_index) & 0x10000)) {
        camera_set_view_state(camera_slot, 2);
        return;
    }
    if (!(car_get_flags(obj->car_index) & 1)) {
        if (car_get_flags(obj->car_index) & 0x800) {
            camera_set_view_state(camera_slot, 5);
            return;
        }
        if (car_get_flags(obj->car_index) & 0x80) {
            return;
        }
    }
    if (150.0 == car_get_restart_timer(obj->car_index)) {
        camera_set_view_state(camera_slot, 3);
        return;
    }
    if (car_get_restart_timer(obj->car_index) == 0x14) {
        camera_set_view_state(camera_slot, 0);
        return;
    }
    if ((s8) port >= 0) {
        camera_set_view_state(camera_slot, cur_state);
    }
}

#include "game/pad.h"
extern GamePad pad_buttons[4];

extern s8 car_get_camera_slot(s32 index);

extern s8 car_get_camera_slot(s32 index);

void camera_update_view_preset(ViewPresetSelectCamera *cam) {
    u16 controller;
    ViewPresetCarBody *state;
    s16 value;
    s8 camera;

    state = car_get_body(cam->car_index);
    if (replay_is_playing()) {
        controller = 0;
        camera = 0;
        value = camera_get_view_preset_id(0);
    } else {
        controller = car_get_port(cam->car_index);
        camera = car_get_camera_slot(cam->car_index);
        value = camera_get_view_preset_id((u8)camera);
    }
    if (state->restart_timer > 1) {
        camera_set_view_preset_id(camera, 5);
    } else if (1 == state->restart_timer) {
        camera_set_view_preset_id(camera, cam->saved_view_preset);
    } else if (car_get_flags(cam->car_index) & 0x80) {
        camera_set_view_preset_id(camera, 5);
    } else {
        cam->saved_view_preset = value;
        if ((s8)controller != -1 && mode_current != 10 && !game_is_menu_open()) {
            if (replay_is_playing()) {
                if (PAD_BIT(pad_buttons[(s8)controller].repeat.buttons, 2) ||
                    PAD_BIT(pad_buttons[(s8)controller].repeat.analog, 2)) {
                    value++;
                }
                if (PAD_BIT(pad_buttons[(s8)controller].repeat.buttons, 3) ||
                    PAD_BIT(pad_buttons[(s8)controller].repeat.analog, 3)) {
                    value--;
                }
            } else {
                if (FLAG_BIT(pad_new_requests[(s8)controller], 1)) {
                    value++;
                }
                if (FLAG_BIT(pad_new_requests[(s8)controller], 0)) {
                    value--;
                }
            }
            if (value <= 0) value = 0;
            if (cam->state == 1) {
                if ((u32)value >= 12) value = 11;
            } else {
                if ((u32)value >= 4) value = 3;
            }
            camera_set_view_preset_id(camera, value);
        }
    }
}

// How far the car moved in this frame.
void camera_get_car_move(u32 index, camera_get_position_delta_Vec3 *out) {
    u8 idx = index;
    camera_get_position_delta_Vec3 first;
    camera_get_position_delta_Vec3 second;

    car_get_pos(idx, &first);
    car_get_prev_pos(idx, &second);
    out->x = first.x - second.x;
    out->y = first.y - second.y;
    out->z = first.z - second.z;
}

// Resets the camera transition state before refreshing the camera.
void camera_reset_goal_moves(GoalMoveResetCamera *camera) {
    camera->view_preset = 0;
    camera_load_goal_move(camera);
}



// Advances the camera's transition state and updates its active view.
void camera_update_goal_moves(GoalMoveUpdateCamera *camera) {
    if (camera->state_timer == 0) {
        camera->view_preset++;
        if (camera->view_preset >= camera_goal_move_count) {
            camera->view_preset = 0;
        }
        camera_load_goal_move( (GoalMoveLoadCamera *)(GoalMoveUpdateCamera *)(camera));
    }

    camera_blend_goal_move( (GoalMoveBlendCamera *)(GoalMoveUpdateCamera *)(camera));

    if (camera->state_timer != 0) {
        camera->state_timer--;
    }
}

extern s32 tv_scale_frame_count(u32);
#if VERSION == VERSION_PAL
#define CAMERA_SCALE_FRAMES(x) tv_scale_frame_count(x)
#else
#define CAMERA_SCALE_FRAMES(x) (x)
#endif




void camera_load_goal_move(void *raw_camera) {
    GoalMoveLoadCamera *camera = (GoalMoveLoadCamera *)raw_camera;
    TransitionPreset *preset;
    TransitionKey config;
    Vec3 position;
    s32 index = camera->view_preset;
    if (mode_current == 14) {
        camera_goal_move_count = 14;
        preset = &camera_goal_move_presets_mode_14[index];
    } else {
        camera_goal_move_count = 5;
        preset = &camera_goal_move_presets[index];
    }
    config = preset->from;
    position = config.position;
    camera->blend_start_pos = position;
    camera->blend_t = 0.0f;
    camera->blend_speed = 0.0f;
    camera->state_timer = CAMERA_SCALE_FRAMES(preset->frames);
    camera->offset = config.position;
    camera->intr_offset = config.target;
    camera->roll = config.roll;
    camera->pers = config.value;
    camera->roll = config.roll;
}

extern s32 tv_scale_frame_count(u32);
#if VERSION == VERSION_PAL
#define CAMERA_SCALE_FRAMES(x) tv_scale_frame_count(x)
#else
#define CAMERA_SCALE_FRAMES(x) (x)
#endif

extern s8 car_get_camera_slot(s32 index);

extern s8 car_get_camera_slot(s32 index);

#include "dolphin/hw_regs.h"

/* While cam->unk_78 (counted down by camera_update_goal_moves) is positive, blends the camera toward the current
 * transition preset (camera_goal_move_presets_mode_14 entry cam->view_preset in game mode 14, else camera_goal_move_presets): mode 0 from `from`
 * to `to` by the elapsed fraction, mode 3 by the eased value blend_t (step unk_1F4), mode 2 by the fixed
 * `fraction` from where the camera is. Then it passes unk_34, car cam->car_index's orientation (car_get_tilt_mtx) and
 * 0.1 to mathutil_mtx_quat_slerp, loads unk_34 into mtxA with the car's position (car_get_pos) as translation, and passes
 * offset/pos and unk_98/unk_28 to mathutil_mtxA_tf_point. */
/* LOST CODE (docs/LOST_CODE.md): the code that used these numbers and zero vectors is gone. Nothing shows what it
 * did.
 * STRIPPED-FUNCTION STAND-IN, not original code. Retail .rodata holds 0.02, 64.0f, 135.0 and then 24 zero
 * bytes (two vector templates) between camera_update_uphill_blend's literals and camera_blend_goal_move's 1.0, and no function of this file
 * reads them. The functions that used them were dead-stripped from the retail link (strip_allow.txt). These two
 * stubs only put the values back; what the originals did is unknown.
 * Measured: two unused initialised vectors in camera_blend_goal_move leave the same image as camera_b_stripped_vectors. free_camera_update_by_pad has
 * such a pair but uses it, so nothing shows that camera_blend_goal_move had one. */
static f32 camera_b_stripped_literals(f32 value) {
    value = 0.02 * value;
    value += 64.0f;
    return value < 135.0 ? value : 64.0f;
}

static void camera_b_stripped_vectors(Vec3 *out) {
    Vec3 a = {0.0f, 0.0f, 0.0f};
    Vec3 b = {0.0f, 0.0f, 0.0f};

    out[0] = a;
    out[1] = b;
}

void camera_blend_goal_move(GoalMoveBlendCamera *cam) {
    TransitionPreset *preset;
    TransitionKey from;
    TransitionKey to;
    Vec3 pos;
    f32 mtx[3][4];
    f32 t;
    u32 n;
    s32 index;
    f32 step;
    u32 elapsed;

    index = cam->view_preset;
    if (mode_current == 14) {
        camera_goal_move_count = 14;
        preset = &camera_goal_move_presets_mode_14[index];
    } else {
        camera_goal_move_count = 5;
        preset = &camera_goal_move_presets[index];
    }
    from = preset->from;
    to = preset->to;
    if (cam->state_timer > 0) {
        switch (preset->duration) {
        case 0:
            t = 1.0 - (f32)cam->state_timer / CAMERA_SCALE_FRAMES(preset->frames);
            mathutil_vec_lerp(&from.position, &to.position, &cam->offset, t);
            mathutil_vec_lerp(&from.target, &to.target, &cam->intr_offset, t);
            cam->pers = from.value + (f32)(t * (to.value - from.value));
            cam->roll = from.roll + (s16)(t * (to.roll - from.roll));
            break;
        case 3:
            elapsed = cam->state_timer;
            n = CAMERA_SCALE_FRAMES(preset->frames);
            step = 1.0f / (n * n / 4);
            if (elapsed < n / 2.0f) {
                cam->blend_speed -= step;
            } else {
                cam->blend_speed += step;
            }
            cam->blend_t += cam->blend_speed;
            cam->blend_t = ((cam->blend_t < 0.0f) ? (0.0f) : ((cam->blend_t > 1.0f) ? (1.0f) : cam->blend_t));
            t = cam->blend_t;
            mathutil_vec_lerp(&from.position, &to.position, &cam->offset, t);
            mathutil_vec_lerp(&from.target, &to.target, &cam->intr_offset, t);
            cam->pers = from.value + (f32)(t * (to.value - from.value));
            cam->roll = from.roll + (s16)(t * (to.roll - from.roll));
            break;
        case 2:
            mathutil_vec_lerp(&cam->offset, &to.position, &cam->offset, preset->fraction);
            mathutil_vec_lerp(&cam->intr_offset, &to.target, &cam->intr_offset, preset->fraction);
            cam->pers += (f32)(preset->fraction * (to.value - cam->pers));
            cam->roll += (s32)(preset->fraction * (to.roll - cam->roll));
            break;
        }
        car_get_pos(cam->car_index, &pos);
        car_get_tilt_mtx(cam->car_index, mtx);
        mathutil_mtx_quat_slerp(cam->mtx, 0.1f, mtx, cam->mtx);
        mathutil_mtxA_set_3x3(cam->mtx);
        mathutil_mtxA_set_translate((Vec3 *)&pos);
        mathutil_mtxA_tf_point(&cam->offset, &cam->pos);
        mathutil_mtxA_tf_point(&cam->intr_offset, &cam->intr);
    }
}

// Cosine between the forward axis of mtxA and the road; writes only scratchVec.
f32 camera_calc_road_forward_cos(RoadCosCarBody *body) {
    Transform *target = body->progress;

    if (target == 0) {
        return 1.0f;
    }
    if ((target->m_search & 0x01800000) == 0) {
        return 1.0f;
    }

    game_scene_work->scratchVec.x = -av_system_mathutil_data->mtxA[0][2];
    game_scene_work->scratchVec.y = -av_system_mathutil_data->mtxA[1][2];
    game_scene_work->scratchVec.z = -av_system_mathutil_data->mtxA[2][2];
    return mathutil_vec_cos_between_unchecked(&game_scene_work->scratchVec, &target->road_forward);
}

void game_camera_update_shake(GameCameraShakeView *camera) {
    f64 damping;
    f64 scale;
    f64 second_damping;
    f64 product;
    u32 i;
    f64 second_product;
    u32 time_left;

    if (!camera->shake_active) {
        camera->saved = camera->position;
        camera->saved2 = camera->position2;
    } else {
        if ((pause_flags & 0x50000000) == 0) {
            damping = 0.75;
            scale = 0.80000000000000004;
            second_damping = 0.71999999999999997;
            for (i = 0; i < 3; i++) {
                product = damping * (*((camera->offset.values) + i));
                camera->velocity.values[i] =
                    ((*((camera->velocity.values) + i)) - product);
            }
            for (i = 0; i < 3; i++) {
                camera->velocity.values[i] =
                    ((*((camera->velocity.values) + i)) * scale);
            }
            for (i = 0; i < 3; i++) {
                camera->offset.values[i] =
                    (*((camera->offset.values) + i)) + (*((camera->velocity.values) + i));
            }
            for (i = 0; i < 3; i++) {
                second_product = second_damping * (*((camera->offset2.values) + i));
                camera->velocity2.values[i] =
                    ((*((camera->velocity2.values) + i)) - second_product);
            }
            for (i = 0; i < 3; i++) {
                camera->velocity2.values[i] =
                    ((*((camera->velocity2.values) + i)) * damping);
            }
            for (i = 0; i < 3; i++) {
                camera->offset2.values[i] =
                    (*((camera->offset2.values) + i)) + (*((camera->velocity2.values) + i));
            }
        }
        psvec_add(&camera->saved.values[0], &camera->offset.values[0],
                  &camera->position.values[0]);
        if (!camera->state) {
            psvec_add(&camera->saved2.values[0], &camera->offset2.values[0],
                      &camera->position2.values[0]);
        }
        if ((pause_flags & 0x50000000) == 0 && camera->timer > 0) {
            camera->timer--;
            time_left = camera->timer;
            if ((s32)time_left == 0) {
                live_camera_stop_shake();
            }
        }
    }
}

TransitionPreset camera_goal_move_presets_mode_14[14] __attribute__((aligned(8))) = {
    {523, 0.01f, {0, {0.215f, 3.702f, -107.092f}, {0.057f, 1.755f, 0.48f}, 55.0f, 0}, {0, {0.07f, 6.867f, -9.32f}, {0.05f, -0.314f, 2.314f}, 39.0f, 0}, 3},
    {177, 0.01f, {0, {1.013f, 5.241f, -19.046f}, {0.247f, 0.923f, 2.92f}, 71.0f, 24576}, {0, {-2.916f, 1.193f, -3.099f}, {3.089f, 1.073f, 1.95f}, 75.0f, 4096}, 2},
    {345, 0.029f, {0, {-11.314f, 4.044f, 8.687f}, {3.563f, 1.018f, -2.626f}, 80.0f, 0}, {0, {-3.851f, 7.992f, -1.417f}, {0.71f, -1.73f, 3.707f}, 55.0f, 0}, 3},
    {174, 0.012f, {0, {5.109f, 5.262f, -5.458f}, {0.845f, 0.437f, 2.336f}, 42.0f, 0}, {0, {-4.503f, 1.97f, -4.151f}, {1.644f, 0.061f, 1.493f}, 38.0f, -2048}, 2},
    {174, 0.01f, {0, {-1.399f, 2.157f, -5.131f}, {-0.285f, 1.977f, 1.059f}, 49.0f, 4096}, {0, {-1.399f, 2.157f, -5.131f}, {-0.285f, 1.977f, 1.059f}, 49.0f, 4096}, 0},
    {173, 0.019f, {0, {3.042f, 6.621f, 12.99f}, {0.274f, 0.166f, 3.781f}, 54.9f, -6095}, {0, {-4.379f, 0.363f, 13.027f}, {-0.45f, 2.0f, 3.187f}, 46.9f, -6095}, 2},
    {174, 0.018f, {0, {-4.86f, 5.473f, -12.329f}, {9.453f, -8.119f, 27.99f}, 55.0f, -12288}, {0, {0.638f, 2.55f, -8.823f}, {-4.77f, 6.595f, 31.603f}, 55.0f, 2048}, 2},
    {177, 0.019f, {0, {-10.388f, 6.435f, 8.505f}, {1.297f, -0.952f, 2.291f}, 37.0f, 2048}, {0, {-2.47f, 2.691f, -2.735f}, {2.019f, -0.493f, 1.712f}, 62.0f, 0}, 3},
    {208, 0.025f, {0, {-9.704f, 8.325f, 29.533f}, {0.997f, 1.847f, -0.79f}, 55.0f, 8384}, {0, {3.359f, 1.546f, 15.076f}, {-1.407f, 4.971f, -1.743f}, 55.0f, -4096}, 3},
    {300, 0.03f, {0, {7.615f, 4.833f, 16.661f}, {1.411f, 2.023f, -0.448f}, 55.0f, 0}, {0, {-3.686f, 11.143f, -69.873f}, {-2.16f, 8.372f, 10.775f}, 42.0f, 2048}, 3},
    {200, 0.017f, {0, {-1.381f, 7.294f, 22.1f}, {-0.271f, 2.383f, 4.848f}, 55.0f, 4096}, {0, {2.828f, 1.076f, 11.989f}, {-0.165f, 3.551f, 4.99f}, 75.0f, -6144}, 2},
    {173, 0.013f, {0, {2.133f, 1.224f, -4.659f}, {-0.756f, 2.553f, 3.824f}, 57.0f, -2048}, {0, {2.833f, 1.224f, -4.659f}, {-0.756f, 2.553f, 3.824f}, 57.0f, -2048}, 0},
    {194, 0.012f, {0, {5.109f, 5.262f, -5.458f}, {0.845f, 0.437f, 2.336f}, 42.0f, 0}, {0, {-4.503f, 1.97f, -4.151f}, {1.644f, 0.061f, 1.493f}, 38.0f, -2048}, 2},
    {318, 0.006f, {0, {3.707f, 1.602f, 2.949f}, {-5.25f, 0.955f, -3.083f}, 66.0f, -8192}, {0, {2.629f, 1.814f, -3.274f}, {-4.068f, -0.256f, 4.691f}, 55.0f, 2048}, 3},
};
