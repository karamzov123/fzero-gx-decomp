#ifndef GAME_CAMERA_H
#define GAME_CAMERA_H

// The four camera records of main_rel. camera.c, camera_b.c and live_camera.c each read them through
// private partial layouts; these are their union. Hand-owned (librarian).

#include "types.h"
#include "layout_check.h"
#include "game/vec3.h"

struct TaskManager;

typedef struct CameraMtx {
    f32 m[3][4];
} CameraMtx;

typedef struct CameraViewport {
    f32 scale_x;
    f32 scale_y;
} CameraViewport;

/* camera_manager */
typedef struct CameraManager {
    u32 flags;
    s16 exec_events[15];
    s16 num_exec_events;
    u16 camera_exec_event;  /* "CameraExec" */
    s16 disp_events[15];
    s16 num_disp_events;
    u16 camera_disp_event;  /* "CameraDisp" */
    s8 mode;
    u8 view_count;
    u8 current_view;
    u8 split_type_2p;
    u8 layout_3p;
    u8 type;
    u8 pad_4E[0x2];
    struct TaskManager *exec_event_manager;
    struct TaskManager *disp_event_manager;
    CameraViewport viewports[4];
} CameraManager;

CHECK_OFFSET(CameraManager, viewports, 0x58);
CHECK_SIZE(CameraManager, 0x78);

/* one of the four cameras that follow a car (game_camera_entries) */
typedef struct GameCamera {
    u8 pad_0[0x2];
    s16 car_index;
    u8 flags;
    u8 pad_5;
    s16 pitch;
    f32 pers;
    f32 asp;
    Vec3 pos;
    Vec3 prev_pos;
    Vec3 intr;  /* the point it looks at */
    CameraMtx mtx;
    Vec3 up_vec;
    f32 uphill_blend;
    f32 boost_pers;
    s16 state_timer;
    u8 pad_7A[0x2];
    f32 pos_drop;
    f32 intr_drop;
    f32 prev_speed;
    s32 boost_frames;
    Vec3 offset;
    Vec3 intr_offset;
    s16 view_preset;
    s16 saved_view_preset;
    s16 state;
    u8 pad_AA[0x2];
    CameraMtx cam_old_mtx;
    CameraMtx cam_mtx;
    s32 shake_active;
    s32 shake_timer;
    Vec3 shake_saved_pos;
    Vec3 shake_offset;
    Vec3 shake_velocity;
    Vec3 shake_saved_intr;
    Vec3 shake_intr_offset;
    Vec3 shake_intr_velocity;
    u8 frustum[0x84];  /* a Frustum (frustum.c) */
    s32 goal_move_frames;
    Vec3 blend_start_pos;
    f32 blend_t;
    f32 blend_speed;
    s16 blend_timer;
    s16 roll;
} GameCamera;

CHECK_OFFSET(GameCamera, view_preset, 0xA4);
CHECK_OFFSET(GameCamera, frustum, 0x15C);
CHECK_SIZE(GameCamera, 0x1FC);

/* the camera that films the race from the track (live_camera) */
typedef struct LiveCamera {
    u8 mode;
    u8 type_select;
    s16 shot;
    s16 shot_preset;
    s16 car_index;
    s16 selected_car_index;
    u8 pad_A[0x2];
    u32 flags;
    u16 table_index;
    s16 next_shot;
    s16 next_shot_preset;
    u8 pad_16[0x2];
    s32 shot_changed;
    Vec3 pos;
    Vec3 prev_pos;
    Vec3 local_pos;
    u8 pad_40[0xC];
    Vec3 intr;  /* the point it looks at */
    f32 pers;
    s16 roll;
    u8 pad_5E[0x2];
    f32 asp;
    u16 timer;
    u16 hold_timer;
    s16 unread_half_a;  /* 0x68 */
    u16 shot_time;
    u8 pad_6C[0x2];
    s16 unread_half_b;  /* 0x6E */
    Vec3 up_vec;
    CameraMtx follow_mtx;
    s32 shake_active;
    s32 shake_timer;
    Vec3 shake_saved_pos;
    Vec3 shake_offset;
    Vec3 shake_velocity;
    Vec3 shake_saved_intr;
    Vec3 shake_intr_offset;
    Vec3 shake_intr_velocity;
    CameraMtx cam_old_mtx;
    CameraMtx cam_mtx;
    u8 frustum[0x84];  /* a Frustum (frustum.c) */
} LiveCamera;

CHECK_OFFSET(LiveCamera, intr, 0x4C);
CHECK_OFFSET(LiveCamera, follow_mtx, 0x7C);
CHECK_SIZE(LiveCamera, 0x1E0);

/* the free debug camera's pose (free_camera_get()) */
typedef struct CameraState {
    u32 flags;
    Vec3 pos;
    Vec3 at;
    f32 pers;
    s16 roll;
} CameraState;

CHECK_SIZE(CameraState, 0x24);

#endif
