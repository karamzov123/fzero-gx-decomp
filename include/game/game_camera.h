#ifndef GAME_GAME_CAMERA_H
#define GAME_GAME_CAMERA_H

/* The race cameras of main_rel: camera.c allocates four GameCameras (0x7F0 bytes) and one LiveCamera (0x1E0). */
#include "types.h"
#include "game/vec3.h"
#include "game/scene_work.h"

/* One pose of a camera moved by hand or along keys: the free camera, and a key of the live camera's table. */
typedef struct CameraState {
    /* 0x00 */ u32 flags;
    /* 0x04 */ Vec3 pos;
    /* 0x10 */ Vec3 at;
    /* 0x1C */ f32 pers;
    /* 0x20 */ s16 roll;
} CameraState; /* 0x24 */

/* One move of the live camera's table (stage_demo_*.bin). */
typedef struct LiveCameraKey {
    /* 0x00 */ u32 duration; /* frames */
    /* 0x04 */ f32 rate;     /* ease_mode 2 */
    /* 0x08 */ CameraState from;
    /* 0x2C */ CameraState to;
    /* 0x50 */ s16 ease_mode;
} LiveCameraKey; /* 0x54 */

typedef struct ViewportScale {
    f32 x;
    f32 y;
} ViewportScale;

/* flags of a GameCamera, a LiveCamera or the free camera */
#define CAMERA_CUT 0x80000000  /* the view jumped in this frame: nothing is blended with the frame before */
/* LiveCamera.flags */
#define LIVE_CAMERA_KEEP_SHOT 0x200000  /* a chosen shot, until hold_timer ends */
#define LIVE_CAMERA_SHOT_CHANGED 0x100000  /* nothing reads it */
#define LIVE_CAMERA_LISTED_COURSE 0x80000  /* the course is one of live_camera_course_ids */
/* CameraManager.flags */
#define CAMERA_MANAGER_FREE 0x80000000  /* the free camera has the screen; nothing sets it */

/* CameraManager.mode: how the views share the screen */
#define VIEWS_ONE 0
#define VIEWS_TWO_STACKED 1  /* one above the other */
#define VIEWS_TWO_SIDE_BY_SIDE 2
#define VIEWS_THREE_WIDE_FIRST 3  /* the wide view belongs to this player */
#define VIEWS_THREE_WIDE_SECOND 4
#define VIEWS_THREE_WIDE_THIRD 5
#define VIEWS_THREE_AND_LIVE 6  /* the live camera takes the fourth quarter */
#define VIEWS_THREE 7  /* a quarter each; nothing sets it */
#define VIEWS_FOUR 8
#define VIEWS_LIVE 9  /* one view of the live camera */
#define VIEWS_LIVE_AND_INSET 10  /* with the first player's view in a corner */
#define VIEWS_FIX 11

/* CameraManager.type, camera_set_type() */
#define CAMERA_TYPE_CARS 0  /* follows the players */
#define CAMERA_TYPE_LIVE 1
#define CAMERA_TYPE_LIVE_AND_INSET 2
#define CAMERA_TYPE_FIX 3
#define CAMERA_TYPE_LIVE_4 4  /* set up like CAMERA_TYPE_LIVE */

/* The camera tasks and the split of the screen (camera_manager). */
typedef struct CameraManager {
    /* 0x00 */ u32 flags;
    /* 0x04 */ s16 exec_events[15];
    /* 0x22 */ s16 exec_event_count;
    /* 0x24 */ u16 exec_event;
    /* 0x26 */ s16 disp_events[15];
    /* 0x44 */ s16 disp_event_count;
    /* 0x46 */ u16 disp_event;
    /* 0x48 */ s8 mode;
    /* 0x49 */ u8 view_count;
    /* 0x4A */ u8 current_view;
    /* 0x4B */ u8 split_type_2p;
    /* 0x4C */ u8 layout_3p;
    /* 0x4D */ u8 type;
    /* 0x50 */ struct TaskManager *exec_event_manager;
    /* 0x54 */ struct TaskManager *disp_event_manager;
    /* 0x58 */ ViewportScale viewport_scale[4];
} CameraManager; /* 0x78 */

/* A camera that follows one car (camera_b.c). */
typedef struct GameCamera {
    /* 0x000 */ s16 unused_halfword;
    /* 0x002 */ s16 car_index;
    /* 0x004 */ u8 flags;
    /* 0x006 */ s16 pitch;
    /* 0x008 */ f32 pers;
    /* 0x00C */ f32 asp;
    /* 0x010 */ Vec3 pos;
    /* 0x01C */ Vec3 prev_pos;
    /* 0x028 */ Vec3 intr;
    /* 0x034 */ f32 mtx[3][4];
    /* 0x064 */ Vec3 up_vec;
    /* 0x070 */ f32 uphill_blend;
    /* 0x074 */ f32 boost_pers;
    /* 0x078 */ s16 state_timer;
    /* 0x07C */ f32 pos_drop;
    /* 0x080 */ f32 intr_drop;
    /* 0x084 */ f32 prev_speed;
    /* 0x088 */ s32 boost_frames;
    /* 0x08C */ Vec3 offset;
    /* 0x098 */ Vec3 intr_offset;
    /* 0x0A4 */ s16 view_preset;
    /* 0x0A6 */ s16 saved_view_preset;
    /* 0x0A8 */ s16 state;
    /* 0x0AC */ f32 cam_old_mtx[3][4];
    /* 0x0DC */ f32 cam_mtx[3][4];
    /* 0x10C */ s32 shake_active;
    /* 0x110 */ s32 shake_timer; /* -1: until stopped */
    /* 0x114 */ Vec3 shake_saved_pos;
    /* 0x120 */ f32 shake_offset[3];
    /* 0x12C */ f32 shake_vel[3];
    /* 0x138 */ Vec3 shake_saved_intr;
    /* 0x144 */ f32 shake_intr_offset[3];
    /* 0x150 */ f32 shake_intr_vel[3];
    /* 0x15C */ Frustum frustum;
    /* 0x1E0 */ s32 goal_move_frames;
    /* 0x1E4 */ Vec3 blend_start_pos;
    /* 0x1F0 */ f32 blend_t;
    /* 0x1F4 */ f32 blend_speed;
    /* 0x1F8 */ s16 blend_timer;
    /* 0x1FA */ s16 roll;
} GameCamera; /* 0x1FC */

/* The camera of replays and demos, which cuts from shot to shot (live_camera.c). */
/* LiveCamera.shot and next_shot */
#define LIVE_SHOT_NONE (-1)
#define LIVE_SHOT_OFFSET 0
#define LIVE_SHOT_MOUNTED 1
#define LIVE_SHOT_SWEEP 2
#define LIVE_SHOT_RIVAL 3
#define LIVE_SHOT_COURSE 4
#define LIVE_SHOT_STAGE 5

/* LiveCamera.mode, by the names that the game shows */
#define LIVE_MODE_AUTO 0
#define LIVE_MODE_COURSE 1
#define LIVE_MODE_MACHINE 2
#define LIVE_MODE_SELECT 3
#define LIVE_MODE_MAX 4  /* the number of modes that a player can pick */
#define LIVE_MODE_OLD_RANDOM 5
#define LIVE_MODE_TABLE 6

/* LiveCamera.type_select */
#define LIVE_SELECT_LIVE 0
#define LIVE_SELECT_GAME 1  /* the camera of the race */
#define LIVE_SELECT_BOTH 2  /* the live camera with the game camera inset */

typedef struct LiveCamera {
    /* 0x000 */ u8 mode;
    /* 0x001 */ u8 type_select;
    /* 0x002 */ s16 shot;
    /* 0x004 */ s16 shot_preset;
    /* 0x006 */ s16 car_index;
    /* 0x008 */ s16 selected_car_index;
    /* 0x00C */ u32 flags;
    /* 0x010 */ u16 table_index;
    /* 0x012 */ s16 next_shot;
    /* 0x014 */ s16 next_shot_preset;
    /* 0x018 */ s32 shot_changed;
    /* 0x01C */ Vec3 pos;
    /* 0x028 */ Vec3 prev_pos;
    /* 0x034 */ Vec3 local_pos;
    /* 0x040 */ Vec3 vec_40;
    /* 0x04C */ Vec3 intr;
    /* 0x058 */ f32 pers;
    /* 0x05C */ s16 roll;
    /* 0x060 */ f32 asp;
    /* 0x064 */ u16 timer;
    /* 0x066 */ u16 hold_timer;
    /* 0x068 */ s16 unread_half_a;
    /* 0x06A */ u16 shot_time;
    /* 0x06C */ s16 pad_6C;
    /* 0x06E */ s16 unread_half_b;
    /* 0x070 */ Vec3 up_vec;
    /* 0x07C */ f32 follow_mtx[3][4];
    /* 0x0AC */ s32 shake_active;
    /* 0x0B0 */ s32 shake_timer; /* -1: until stopped */
    /* 0x0B4 */ Vec3 shake_saved_pos;
    /* 0x0C0 */ f32 shake_offset[3];
    /* 0x0CC */ f32 shake_vel[3];
    /* 0x0D8 */ u8 pad_D8[0xC];
    /* 0x0E4 */ f32 shake_intr_offset[3];
    /* 0x0F0 */ u8 pad_F0[0xC];
    /* 0x0FC */ f32 cam_old_mtx[3][4];
    /* 0x12C */ f32 cam_mtx[3][4];
    /* 0x15C */ Frustum frustum;
} LiveCamera; /* 0x1E0 */

#endif
