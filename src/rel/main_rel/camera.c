#include "game/bg_for_camera.h"
#include "ppc_intrinsics.h"
#include "game/pad_state.h"
#include "game/game_main.h"
#include "rel/main_rel/sound_se.h"
#include "rel/main_rel/frustum.h"
#include "dolphin/gx/GXFunc.h"
#include "dol/gxutil.h"
#include "dol/mathutil.h"
#include "dolphin/os/OSError.h"
#include "rel/main_rel/heap.h"
#include "types.h"
#include "game/pad.h"
#include "msl/math.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/camera.h"

#include "psvec.h"
#include "dolphin/os/OSFastCast.h"
#include "mathutil_lc.h"
#include "version.h"


typedef struct {
    u8 pad_0[0x68];
    f32 road_flat_width;
    u8 pad_6C[0x10];
    u32 m_search;
    u8 pad_80[0x98];
    u32 lap;
} CarProgress;

typedef struct {
    u8 pad_0[0x49c];
    CarProgress *progress;
} SoundCar;


typedef struct {
    f32 x, y, z;
} Vec;


typedef struct {
    u8 pad_0[0x475];
    s8 camera_slot;
} CameraCarBodyView;
extern void free_camera_update_on_line(void);
extern void free_camera_update_by_pad(void);
extern void mathutil_mtxA_from_view_look_at_roll(void *, void *, s16);
extern void sound_send_track_command(s32, u32, s32);
extern s8 car_get_count();
extern s8 car_get_camera_slot(s32 index);
extern f32 get_aspect_ratio(void);
extern u8 free_camera_editor_open;
extern s32 camera_get_view_kind(s32 value);
extern f32 free_camera_ease[6];
extern CameraCarBodyView *car_get_body(s32 index);
#include "mathutil_data.h"
#include "game/scene_work.h"
extern u8 sound_scene_is_active;
extern u8 sound_car_sounds_enabled;
extern s32 game_is_sound_enabled(void);
extern s16 game_get_submode(void);
extern void camera_mix_car_sounds(Vec *pos, u8 count, u8 max);
extern void car_get_pos(s32, Vec *);
extern s32 camera_compare_car_dist(const u8 *lhs_index, const u8 *rhs_index);
extern void qsort(void *, size_t, size_t, int (*)(const void *, const void *));
extern u32 car_get_flags(s32 index);
extern f32 car_get_engine_speed(s32 index);
extern s32 game_is_rolling_start(void);
extern void sound_calc_car_doppler_pitch(s32 index, u8 engine_pitch, u8 view, s8 *pitch, s8 *fine);
extern void sound_play_car_engine_start_se(s32 car);
extern u32 car_get_surface_flags(s32 index);
extern f32 car_get_speed(s32 index);
extern void sound_play_reverse_and_lap_se(u32, u8, CarProgress *);
extern void game_get_race_state(RaceState *);
extern s32 SndSendControlChange(u32 bank, u32 part, u32 command, u32 setting);
extern s8 sound_car_slot_count;
extern u32 sound_prev_car_flags[4];
extern u8 sound_prev_car_laps[4];
extern u8 sound_cars_by_distance[];
extern void fix_camera_init(void *camera, f32 aspect);
#include "rel/main_rel/task_manager.h"
extern void FixCameraExec(FixCamera *camera);
extern void frustum_save(void);
extern void frustum_restore(void);
extern void frustum_set(void *value);
extern void av_copy_memset_lc(CameraManager *, u32, u32);
extern void live_camera_init_bgm_select(void);
extern void live_camera_change_car(LiveCamera *);
extern void live_camera_change_mode(LiveCamera *);
extern void live_camera_update_bgm_select(void);
extern void live_camera_draw_hud(LiveCamera *);
extern void camera_reset_view(void *, f32);
extern void game_camera_stop_shake(s16 index);
extern s16 camera_get_view_car(s32 value);
extern u32 camera_get_view_flags(u32);
extern s32 camera_get_viewport_scale(s32 view, f32 *scale_x, f32 *scale_y);
extern void camera_update_car_sounds(void);
extern void CameraExec(void);
extern void CameraDisp(void);
extern u8 *free_camera_get_view_mtx(void);
extern CameraManager *free_camera_get(void);
extern void camera_setup_view_mtx(CameraManager *);
extern u16 screen_get_fb_width(void);
extern u16 screen_get_xfb_height(void);
extern u8 sound_calc_car_volume_and_pan(u32 index, s8 *, s8 *, u8 *);
#ifdef __MWERKS__
extern void sound_update_car_air_and_drift_sounds(u32, u32, u8, u8);
#else
extern void sound_update_car_air_and_drift_sounds(s32, u32, u32, u32);
#endif
extern void sound_play_car_event_se(u32, u32);

s16 camera_goal_move_count;

/* Native .data (0x32A8..0x3314) */
const char *camera_replay_event_names[8] = {
    "OVERTAKE", "JUMP", "ENEMYHIT", "WALLHIT",
    "SIDEBYSIDE", "START", "GOAL", "LAP"
};
void *camera_fix_view_pose = &fix_camera_pose;
u8 camera_3p_layout = 3;

/* Native .bss (0xF68..0x1008) */
CameraManager *camera_manager = 0;
GameCameraEntry *game_camera_entries = 0;
LiveCamera *live_camera = 0;
u8 camera_forced_view_count = 0;
u8 camera_wide_pers_level = 0;
u8 camera_2p_split_type = 0;
s32 camera_preset0_track_on = 0;
s8 camera_live_car_count = 0;
u8 camera_pad_0[136];


void camera_manager_create(TaskManager *exec_event_manager, TaskManager *disp_event_manager) {
    LiveCamera *allocated;

    if (camera_manager != 0) {
        OSPanic("camera.c", 0x69, "camera manager has already active. by teramoto\n");
    }
    camera_manager = alloc_from_heap(__OSCurrHeap, 0x78, "camera.c", 0x6b);
    av_copy_memset_lc(camera_manager, 0, 0x78);

    if (game_camera_entries != 0) {
        OSPanic("camera.c", 0x70, "game_camera has already active. by teramoto\n");
    }
    game_camera_entries = (GameCameraEntry *)alloc_from_heap(__OSCurrHeap, 0x7f0, "camera.c", 0x72);
    av_copy_memset_lc((CameraManager *)game_camera_entries, 0, 0x7f0);

    if (live_camera != 0) {
        OSPanic("camera.c", 0x78, "live_camera has already active. by teramoto\n");
    }
    allocated = (LiveCamera *)alloc_from_heap(__OSCurrHeap, 0x1e0, "camera.c", 0x7a);
    live_camera = allocated;
    av_copy_memset_lc((CameraManager *)allocated, 0, 0x1e0);

    camera_manager->exec_event_manager = exec_event_manager;
    camera_manager->disp_event_manager = disp_event_manager;
    camera_manager->split_type_2p = camera_2p_split_type;
    camera_manager->layout_3p = camera_3p_layout;

    event_set_manager(camera_manager->exec_event_manager);
    camera_manager->exec_event = event_set("CameraExec", (TaskCallback)CameraExec, 0, 0x15);
    event_set_manager(camera_manager->disp_event_manager);
    camera_manager->disp_event = event_set("CameraDisp", (TaskCallback)CameraDisp, 0, 0x18);
    live_camera_init_bgm_select();
}

// Update the shared flag and the live object state when it exists.
void camera_set_2p_split_type(u8 value) {
    camera_2p_split_type = value;
    if (camera_manager != 0) {
        camera_manager->split_type_2p = value;
    }
}

// Return the 2p split type, 0 without a manager.
u8 camera_get_2p_split_type(void) {
    u32 value;

    if (camera_manager != 0) {
        value = camera_manager->split_type_2p;
    } else {
        value = 0;
    }
    return value;
}

// Copies the value to the shared state when it is available.
void camera_set_3p_layout(u8 value) {
    camera_3p_layout = value;
    if (camera_manager != 0) {
        camera_manager->layout_3p = value;
    }
}

// Return the 3p layout, 0 without a manager.
u8 camera_get_3p_layout(void) {
    u32 value;

    if (camera_manager != 0) {
        value = camera_manager->layout_3p;
    } else {
        value = 0;
    }
    return value;
}

extern void camera_setup_car_views(s8);
extern void camera_setup_live_views(s8);
extern void camera_setup_fix_view(s8);
extern void GameCameraExec(void *cam);
extern void LiveCameraExec(void *camera, f32 unused_value);
extern void live_camera_init(void *, s32, u32, f32);

typedef struct {
    u8 pad_0[4];
    s16 list0[15];
    s16 num0;
    u16 exec_event;
    s16 list1[15];
    s16 num1;
    u16 disp_event;
    s8 mode;
    u8 view_count;
    u8 current_view;
    u8 split_type_2p;
    u8 layout_3p;
    u8 type;
    u8 pad_4E[2];
    TaskManager *exec_event_manager;
    TaskManager *disp_event_manager;
    f32 viewport_scale_x;
    f32 viewport_scale_y;
} Target;

typedef struct {
    u16 unused_halfword;
    u16 car_index;
    u8 pad_4[0x1F8];
} Item;

typedef struct {
    Target *manager;
    Item *entries;
    Target *live;
} State;


s8 camera_set_type(s8 type, s32 car_index) {
    State *state = (State *)&camera_manager;
    u32 i;
    s8 old;
    u32 num = 0;
    u32 flag = 0;
    TaskManager *t;
    Item *item;
    u32 mode;
    f32 f;

    if (state->manager == 0) {
        return -1;
    }
    t = event_get_manager();
    car_get_count();
    old = state->manager->type;
    state->manager->type = type;
    event_set_manager(state->manager->exec_event_manager);

    for (i = 0; i < state->manager->num0; i++) {
        event_remove(state->manager->list0[i]);
    }
    state->manager->num0 = 0;
    event_set_manager(state->manager->disp_event_manager);

    for (i = 0; i < state->manager->num1; i++) {
        event_remove(state->manager->list1[i]);
    }
    state->manager->num1 = 0;

    switch (type) {
    case 0:
        camera_setup_car_views(type);
        break;
    case 1:
    case 2:
    case 4:
        camera_setup_live_views(type);
        break;
    case 3:
        camera_setup_fix_view(type);
        break;
    }

    switch (state->manager->mode) {
    case 0:
        num = 1;
        break;
    case 1:
    case 2:
        num = 2;
        break;
    case 3:
    case 4:
    case 5:
    case 7:
        num = 3;
        break;
    case 6:
        num = 3;
        flag = 1;
        break;
    case 8:
        num = 4;
        break;
    case 9:
        flag = 1;
        break;
    case 10:
        num = 1;
        flag = 1;
        break;
    case 11:
        num = 0;
        flag = 0;
        break;
    }
    state->manager->view_count = num + flag;

    for (i = 0, item = state->entries; i < num;
         i++, item++) {
        f = get_aspect_ratio();
        mode = (u8)(state->manager->mode);
        if ((s8)mode == 1 || (i == 0 && (s8)mode == 3) ||
            (i == 1 && (s8)mode == 4) || (i == 2 && (s8)mode == 5)) {
            f *= 2.0;
        }
        if ((s8)mode == 2) {
            f *= 0.5;
        }
        if ((s8)mode == 0) {
            item->car_index = car_index;
        }
        camera_reset_view(item, f);
        event_set_manager(state->manager->exec_event_manager);
        state->manager->list0[state->manager->num0++] =
            event_set("GameCameraExec", GameCameraExec, item, 0x14);
    }

    if (flag) {
        f = get_aspect_ratio();
        if (type == 4) {
            live_camera_init(state->live, -1, 1, f);
        } else {
            live_camera_init(state->live, car_index, 0, f);
        }
        event_set_manager(state->manager->exec_event_manager);
        state->manager->list0[state->manager->num0++] =
            event_set("LiveCameraExec", (TaskCallback)LiveCameraExec, state->live, 0x14);
    }

    event_set_manager(t);
    return old;
}

typedef struct {
    u8 mode;
    u8 type_select;
    s16 shot;
    s16 shot_preset;
    s16 car_index;
    s16 selected_car_index;
    u8 pad_A[0x8];
    s16 next_shot;
    s16 next_shot_preset;
    u8 pad_16[0x1E0 - 0x16];
} LiveCameraResetView;


extern void live_camera_init(void *, s32, u32, f32);
extern void live_camera_init_shot(LiveCameraResetView *);

void camera_reset_all_views(void) {
    GameCameraEntry *entry;
    u32 count = 0;
    u32 reset;
    u8 i;
    u32 mode;
    f32 scale;
    reset = 0;

    switch ((s8)camera_manager->mode) {
    case 0:
        count = 1;
        break;
    case 1:
    case 2:
        count = 2;
        break;
    case 3:
    case 4:
    case 5:
    case 7:
        count = 3;
        break;
    case 6:
        count = 3;
        reset = 1;
        break;
    case 8:
        count = 4;
        break;
    case 9:
        reset = 1;
        break;
    case 10:
        count = 1;
        reset = 1;
        break;
    case 11:
        count = 0;
        reset = 0;
        break;
    }

    entry = game_camera_entries;
    for (i = 0; i < count; i++, entry++) {
        scale = get_aspect_ratio();
        mode = camera_manager->mode;
        if ((s8)mode == 1 || (i == 0 && (s8)mode == 3) ||
            (i == 1 && (s8)mode == 4) ||
            (i == 2 && (s8)mode == 5)) {
            scale *= 2.0;
        }
        if ((s8)mode == 2) {
            scale *= 0.5;
        }
        camera_reset_view(entry, scale);
        game_camera_stop_shake(i);
    }

    if (reset) {
        LiveCameraResetView saved;
        LiveCameraResetView *live;
        LiveCameraResetView *s = &saved;

        scale = get_aspect_ratio();
        live = (LiveCameraResetView *)live_camera;
        saved = *live;
        live_camera_init(live, 0, 0, scale);
        ((LiveCameraResetView *)live_camera)->mode = s->mode;
        ((LiveCameraResetView *)live_camera)->type_select = s->type_select;
        ((LiveCameraResetView *)live_camera)->shot = s->shot;
        ((LiveCameraResetView *)live_camera)->shot_preset = s->shot_preset;
        ((LiveCameraResetView *)live_camera)->car_index = s->car_index;
        ((LiveCameraResetView *)live_camera)->selected_car_index = s->selected_car_index;
        ((LiveCameraResetView *)live_camera)->next_shot = s->next_shot;
        ((LiveCameraResetView *)live_camera)->next_shot_preset = s->next_shot_preset;
        live_camera_init_shot((LiveCameraResetView *)live_camera);
    }
}


u32 camera_get_view_count(void) {
    CameraManager *obj = camera_manager;

    if (obj == 0) {
        return 0;
    }
    if ((s8)obj->mode == 0xB) {
        return 1;
    }
    if ((obj->flags & ((u32)1 << 31)) != 0) {
        return 1;
    }
    return obj->view_count;
}

u32 camera_get_current_view(void) {
    CameraManager *obj;

    obj = camera_manager;
    if (obj == 0) {
        return 0;
    }
    if ((obj->flags & (1u << 31)) != 0) {
        return 0;
    }
    return obj->current_view;
}


struct FrustumEyePos { f32 x; f32 y; f32 z; };
struct FrustumEyeRot { u32 rot_xy; u16 rot_z; };
extern void frustum_set_camera(struct FrustumEyePos *, struct FrustumEyeRot *, f32, f32, f32, f32);
extern void mathutil_mtxA_to_euler_yxz(s16 *);
extern void set_perspective(f32 fovy, f32 aspect, f32 near, f32 far);
extern s8 screen_is_wide(void);
extern void frustum_set(void *);
extern s32 mathutil_vec_is_nan_or_inf(f32 *);
extern s32 mathutil_mtx_is_nan_or_inf(f32 *);


typedef struct {
    u8 pad_0[0x48];
    s8 mode;
} CameraModeView;

/* camera mode byte; retail reads it as a signed char */
#define CAM_MODE (((CameraModeView *)camera_manager)->mode)

typedef struct {
    f32 x;
    f32 y;
} CamViewportScale;

typedef struct {
    u8 pad_0[0x58];
    CamViewportScale scale[4];
} CamViewport;

/* REVIEW NOTE: the two setters are inferred. camera_setup_view reads the camera work pointer again for each
 * component and addresses the scale off the passed pointer, which plain stores through the global
 * do not give. camera_get_viewport_scale reads the same two values back. */
static inline void camera_set_viewport_scale_x(CamViewport *camera, u32 slot, f32 x) {
    camera->scale[slot].x = x;
}

static inline void camera_set_viewport_scale_y(CamViewport *camera, u32 slot, f32 y) {
    camera->scale[slot].y = y;
}

void camera_setup_view(u32 view) {
    f32 frustum_asp;
    f32 free_asp;
    f32 fb_width, fb_height;
    f32 viewport_x, viewport_y, viewport_width, viewport_height, near_z, far_z;
    f32 view_asp, view_pers;
    f32 *cam_old_mtx, *cam_mtx, *cam_pos;
    void *frustum;
    f32 near_clip;
    CameraManager *free_cam;
    GameCameraEntry *entry;
    f32 pers_check, asp_check;
    struct FrustumEyeRot angles;

    if (CAM_MODE == 11) return;
    camera_manager->current_view = view;
    if ((camera_manager->flags & 0x80000000) != 0) {
        mathutil_mtx_copy(av_system_mathutil_data->mtxB, game_scene_work->prev_view_mtx);
        free_cam = free_camera_get();
        camera_setup_view_mtx(free_cam);
        mathutil_mtxA_to_euler_yxz((s16 *)&angles);
        {
            typedef struct {
                u8 pad_0[0x4];
                f32 pos_x;
                u8 pad_8[0x14];
                f32 pers;
            } FreeCameraViewKey;
            FreeCameraViewKey *state = (FreeCameraViewKey *)free_cam;
            frustum_set_camera((void *)&state->pos_x, &angles, state->pers, (frustum_asp = get_aspect_ratio()), 0.0f, 0.0f);
            set_perspective(state->pers, (free_asp = get_aspect_ratio()), 0.1f, 90000.0f);
        }
        return;
    }
    fb_width = screen_get_fb_width();
    fb_height = screen_get_xfb_height();
    switch (view) {
    case 0:
        switch (CAM_MODE) {
        case 0: case 9: break;
        case 1: case 3:
            viewport_y = 0.0f;
            viewport_width = 1.0f;
            viewport_height = 0.5f;
            viewport_x = viewport_y;
            camera_manager->viewport_scale_x = viewport_width;
            near_z = viewport_y;
            camera_manager->viewport_scale_y = viewport_height;
            break;
        case 2:
            viewport_y = 0.0f;
            viewport_width = 0.5f;
            viewport_height = 1.0f;
            viewport_x = viewport_y;
            near_z = viewport_y;
            break;
        case 4:
            viewport_x = 0.0f;
            viewport_y = 0.5f;
            viewport_height = viewport_y;
            near_z = viewport_x;
            viewport_width = viewport_y;
            break;
        case 5: case 6: case 7: case 8:
            viewport_y = 0.0f;
            viewport_height = 0.5f;
            viewport_x = viewport_y;
            viewport_width = viewport_height;
            near_z = viewport_y;
            break;
        case 10:
            viewport_y = 0.0f;
            viewport_height = 1.0f;
            viewport_width = viewport_height;
            near_z = 0.2f;
            viewport_x = viewport_y;
            break;
        default:
            OSReport("loop: %d, mode: %d\n", view, CAM_MODE);
            OSPanic("camera.c", 0x252, "camera mode is wrong. by teramoto");
            break;
        }
        far_z = 1.0f;
        break;
    case 1:
        switch (CAM_MODE) {
        case 1:
            viewport_x = 0.0f;
            viewport_y = 0.5f;
            viewport_width = 1.0f;
            viewport_height = viewport_y;
            far_z = viewport_width;
            break;
        case 2:
            viewport_x = 0.5f;
            viewport_y = 0.0f;
            viewport_height = 1.0f;
            far_z = viewport_height;
            viewport_width = viewport_x;
            break;
        case 3:
            viewport_x = 0.0f;
            viewport_y = 0.5f;
            far_z = 1.0f;
            viewport_height = viewport_y;
            viewport_width = viewport_y;
            break;
        case 4:
            viewport_y = 0.0f;
            viewport_width = 1.0f;
            far_z = viewport_width;
            viewport_height = 0.5f;
            viewport_x = viewport_y;
            break;
        case 5: case 6: case 7: case 8:
            viewport_x = 0.5f;
            viewport_y = 0.0f;
            far_z = 1.0f;
            viewport_height = viewport_x;
            viewport_width = viewport_x;
            break;
        case 10:
            viewport_y = 0.75f;
            viewport_height = 0.22f;
            viewport_width = viewport_height;
            far_z = 0.2f;
            viewport_x = viewport_y;
            break;
        default:
            OSReport("loop: %d, mode: %d\n", view, CAM_MODE);
            OSPanic("camera.c", 0x28E, "camera mode is wrong. by teramoto");
            break;
        }
        near_z = 0.0f;
        break;
    case 2:
        switch (CAM_MODE) {
        case 3: case 4:
            viewport_y = 0.5f;
            viewport_x = viewport_y;
            viewport_height = viewport_y;
            viewport_width = viewport_y;
            break;
        case 5:
            viewport_x = 0.0f;
            viewport_y = 0.5f;
            viewport_width = 1.0f;
            viewport_height = viewport_y;
            break;
        case 6: case 7: case 8:
            viewport_x = 0.0f;
            viewport_y = 0.5f;
            viewport_height = viewport_y;
            viewport_width = viewport_y;
            break;
        default:
            OSReport("loop: %d, mode: %d\n", view, CAM_MODE);
            OSPanic("camera.c", 0x2B1, "camera mode is wrong. by teramoto ");
            break;
        }
        near_z = 0.0f;
        far_z = 1.0f;
        break;
    case 3:
        switch (CAM_MODE) {
        case 6: case 8:
            viewport_y = 0.5f;
            viewport_x = viewport_y;
            viewport_height = viewport_y;
            viewport_width = viewport_y;
            break;
        default:
            OSReport("loop: %d, mode: %d\n", view, CAM_MODE);
            OSPanic("camera.c", 0x2C6, "caemra mode is wrong. by teramoto");
            break;
        }
        near_z = 0.0f;
        far_z = 1.0f;
        break;
    }
    if (CAM_MODE == 0 || CAM_MODE == 9) {
        camera_set_viewport_scale_x((CamViewport *)camera_manager, view, 1.0f);
        camera_set_viewport_scale_y((CamViewport *)camera_manager, view, 1.0f);
        GXSetViewport(0.0f, 0.0f, fb_width, fb_height, 0.0f, 1.0f);
        gx_cache_set_scissor(0, 0, fb_width, fb_height);
    } else {
        viewport_x *= fb_width;
        viewport_y *= fb_height;
        camera_set_viewport_scale_x((CamViewport *)camera_manager, view, viewport_width);
        viewport_width *= fb_width;
        camera_set_viewport_scale_y((CamViewport *)camera_manager, view, viewport_height);
        viewport_height *= fb_height;
        GXSetViewport(viewport_x, viewport_y, viewport_width, viewport_height, near_z, far_z);
        gx_cache_set_scissor(viewport_x, viewport_y, viewport_width, viewport_height);
    }
    if ((view == 0 && (CAM_MODE == 9 || (u8)(CAM_MODE - 9) <= 1)) ||
        (view == 3 && CAM_MODE == 6)) {
        LiveCamera *lc = live_camera;
        view_pers = lc->pers;
        cam_old_mtx = &lc->cam_old_mtx;
        view_asp = lc->asp;
        cam_mtx = &lc->cam_mtx;
        cam_pos = &lc->pos_x;
        frustum = lc->frustum;
    } else if (view == 1 && CAM_MODE == 10) {
        entry = game_camera_entries;
        view_pers = entry->pers;
        cam_old_mtx = &entry->cam_old_mtx;
        view_asp = entry->asp;
        cam_mtx = &entry->cam_mtx;
        cam_pos = &entry->pos_x;
        frustum = entry->frustum;
    } else {
        entry = &game_camera_entries[view];
        view_pers = entry->pers;
        cam_old_mtx = &entry->cam_old_mtx;
        view_asp = entry->asp;
        cam_mtx = &entry->cam_mtx;
        cam_pos = &entry->pos_x;
        frustum = entry->frustum;
    }
    if (mathutil_vec_is_nan_or_inf(cam_pos) != 0 || mathutil_mtx_is_nan_or_inf(cam_mtx) != 0 ||
        (pers_check = view_pers, (*(u32 *)&pers_check & 0x7F800000) == 0x7F800000) ||
        (asp_check = view_asp, (*(u32 *)&asp_check & 0x7F800000) == 0x7F800000)) {
        OSReport("camera.c: NaN check error!\n");
        OSReport("  mode: %2d\n", CAM_MODE);
        OSReport("  loop: %2d\n", view);
        OSReport("pos->x: %8.3f\n", cam_pos[0]);
        OSReport("pos->y: %8.3f\n", cam_pos[1]);
        OSReport("pos->z: %8.3f\n", cam_pos[2]);
        OSReport("  pers: %8.3f\n", view_pers);
        OSReport("   asp: %8.3f\n", view_asp);
        cam_pos[0] = 0.0f;
        cam_pos[1] = 0.0f;
        cam_pos[2] = 0.0f;
        mathutil_mtx_from_identity(cam_mtx);
        view_pers = 55.0f;
        view_asp = get_aspect_ratio();
    }
    mathutil_mtx_copy(cam_old_mtx, game_scene_work->prev_view_mtx);
    mathutil_mtx_copy(cam_mtx, av_system_mathutil_data->mtxB);
    frustum_set(frustum);
    near_clip = 0.1f;
    if (view_pers < 5.0f) near_clip *= 100.0;
    else if (view_pers < 15.0f) near_clip *= 50.0;
    else if (view_pers < 30.0f) near_clip *= 10.0;
    if ((s8)screen_is_wide() != 0) {
        switch (camera_wide_pers_level) {
        case 0: break;
        case 1: view_pers *= 0.866025388f; break;
        case 2: view_pers *= 0.75f; break;
        }
    }
    set_perspective(view_pers, view_asp, near_clip, 90000.0f);
    camera_update_car_sounds();
}

extern void av_copy_memset_lc(CameraManager *, u32, u32);
extern void live_camera_init_bgm_select(void);
extern void live_camera_change_car(LiveCamera *);
extern void live_camera_change_mode(LiveCamera *);
extern void live_camera_update_bgm_select(void);
extern void live_camera_draw_hud(LiveCamera *);
s32 game_is_replay_enabled(void);

void camera_reset_viewport(s32 index) {
    f32 width;
    f32 height;
    s8 mode = CAM_MODE;

    if (mode == 11 || (camera_manager->flags & 0x80000000) || mode == 0 || mode == 9) {
        return;
    }
    width = screen_get_fb_width();
    height = screen_get_xfb_height();
    GXSetViewport(0.0f, 0.0f, width, height, 0.0f, 1.0f);
    gx_cache_set_scissor(0, 0, width, height);
}

void CameraExec(void) {
    live_camera_change_car(live_camera);
    live_camera_change_mode(live_camera);
    live_camera_update_bgm_select();
}

 // Update the camera using the active camera object.
void CameraDisp(void) {
    live_camera_draw_hud(live_camera);
}


typedef struct {
    void *manager;
    void *entries;
    void *live;
} CameraAllocations;

// Free the live camera, the game cameras and the manager.
void camera_manager_destroy(void) {
    CameraAllocations *state;

    state = (CameraAllocations *)&camera_manager;
    alloc_free_to_heap(__OSCurrHeap, state->live, "camera.c", 0x396);
    alloc_free_to_heap(__OSCurrHeap, state->entries, "camera.c", 0x397);
    alloc_free_to_heap(__OSCurrHeap, state->manager, "camera.c", 0x398);
    state->live = 0;
    state->entries = 0;
    state->manager = 0;
}

// Return the camera state byte, or -1 when no camera state is active.
s32 camera_get_mode(void) {
    CameraManager *camera = camera_manager;

    if (camera == 0) {
        return -1;
    }

    return camera->mode;
}

// Return the view kind of the current view (0 with the debug camera).
u32 camera_get_current_view_kind(void) {
    CameraManager *camera = camera_manager;
    u32 status;

    if (camera == 0) {
        status = 0;
    } else if ((camera->flags & ((u32)1 << 31)) != 0) {
        status = 0;
    } else {
        status = camera->current_view;
    }

    return ((u32)camera_get_view_kind(status));
}

s32 camera_get_view_kind(s32 value) {
    CameraManager *camera = camera_manager;
    s8 mode;

    if (camera == 0) {
        return -1;
    }
    if ((camera->flags & ((u32)1 << 31)) != 0) {
        return 0;
    }

    mode = camera->mode;
    switch (mode) {
    case 9:
        return 2;
    case 10:
        return (value == 0) + 1;
    case 6:
        return (value == 3) + 1;
    }

    switch (game_camera_entries[value].state) {
    case 0:
        return 1;
    case 1:
    case 2:
        return 3;
    case 3:
        return 4;
    case 4:
        return 5;
    case 5:
        return 6;
    default:
        return -1;
    }
}


extern u8 free_camera_editor_open;


extern f32 free_camera_ease[6];

u32 camera_is_free_active(void) {
    // Reports the active camera object's top-bit flag, or zero when no object is active.
    if (camera_manager != 0) {
        return camera_manager->flags & (1u << 31);
    }

    return 0;
}


// Dispatches to the camera update routine selected by the returned camera state.
void free_camera_update(void) {
    __typeof__(camera_manager) state = free_camera_get();

    if (((state->flags >> 30) & 1) != 0) {
        free_camera_update_on_line();
    } else {
        free_camera_update_by_pad();
    }
}

// Updates the camera state through the active or standard camera path.
void camera_setup_view_mtx(__typeof__(camera_manager) state) {
    if ((state->flags >> 30) & 1) {
        mathutil_mtxA_from_mtx(free_camera_get_view_mtx());
    } else {
        mathutil_mtxA_from_view_look_at_roll(&state->eye, &state->eye + 6,
                     *((s16 *)&state->eye + 14));
    }

    mathutil_mtxA_to_mtxB();
}

typedef CameraManager CameraVisibilityManager;

struct CameraBlockPtrs {
	u8 *manager;
	u8 *entries;
	u8 *live;
};

struct SphereCenter {
	f32 x;
	f32 y;
	f32 z;
};

s32 camera_is_sphere_visible(void *sphere_pos, f32 radius) {
	struct SphereCenter v;
	u8 *a;
	struct CameraBlockPtrs *g = (struct CameraBlockPtrs *)&camera_manager;
	u32 off;
	u32 i;
	u8 *sel;
	s32 ret = 0;

	if (g->manager == 0) {
		return 0;
	}
	if (sphere_pos == 0) {
		sphere_pos = &v;
		psvec_set(&v, mathutilData->mtxA[2][3], mathutilData->mtxA[1][3],
				 mathutilData->mtxA[0][3]);
	}
	frustum_save();
	mathutil_mtxA_push();
	for (i = 0, off = 0; i < ((CameraVisibilityManager *)g->manager)->view_count; i++) {
		if ((i == 0 && ((s8)((CameraVisibilityManager *)g->manager)->mode == 9
					  || (s8)((CameraVisibilityManager *)g->manager)->mode == 10))
			|| (i == 3 && (s32)((CameraVisibilityManager *)g->manager)->mode == 6)) {
			sel = g->live + 0x12C;
			a = g->live + 0x15C;
		} else if (i == 1 && (s32)((CameraVisibilityManager *)g->manager)->mode == 10) {
			sel = g->entries + 0xDC;
			a = g->entries + 0x15C;
		} else {
			sel = g->entries + off + 0xDC;
			a = g->entries + off + 0x15C;
		}
		frustum_set(a);
		mathutil_mtxA_from_mtx(sel);
		if (test_sphere_in_frustum(sphere_pos, radius) != 0) {
			ret = 1;
			break;
		}
		off += 0x1FC;
	}
	mathutil_mtxA_pop();
	frustum_restore();
	return ret;
}


extern u8 free_camera_editor_open;


extern f32 free_camera_ease[6];


struct ViewPosWords {
    u32 x;
    u32 y;
    u32 z;
};

struct ViewPosEntry {
    u8 pad_0[0x10];
    struct ViewPosWords pos;
    u8 pad_1C[0x1FC - 0x1C];
};

struct ViewPosLive {
    u8 pad_0[0x1C];
    struct ViewPosWords pos;
};




void camera_get_view_pos(u8 index, u32 *output) {
    struct ViewPosEntry *entries;
    s8 mode;

    if (camera_manager == 0) {
        return;
    }

    mode = camera_manager->mode;

    switch (mode) {
    case 9:
    case 10:
        *(struct ViewPosWords *)output = ((struct ViewPosLive *)live_camera)->pos;
        return;
    default:
        entries = (struct ViewPosEntry *)game_camera_entries;
        *(struct ViewPosWords *)output = entries[index].pos;
        return;
    }
}


struct ViewPrevPosWords {
    u32 x;
    u32 y;
    u32 z;
};

struct ViewPrevPosEntry {
    u8 pad_0[0x1C];
    struct ViewPrevPosWords prev_pos;
    u8 pad_28[0x1FC - 0x28];
};

struct ViewPrevPosLive {
    u8 pad_0[0x28];
    struct ViewPrevPosWords prev_pos;
};




void camera_get_view_prev_pos(u8 index, u32 *output) {
    struct ViewPrevPosEntry *entries;
    s8 mode;

    if (camera_manager == 0) {
        return;
    }

    mode = camera_manager->mode;

    switch (mode) {
    case 9:
    case 10:
        *(struct ViewPrevPosWords *)output = ((struct ViewPrevPosLive *)live_camera)->prev_pos;
        return;
    default:
        entries = (struct ViewPrevPosEntry *)game_camera_entries;
        *(struct ViewPrevPosWords *)output = entries[index].prev_pos;
        return;
    }
}


struct ViewIntrWords {
    u32 x;
    u32 y;
    u32 z;
};

struct ViewIntrEntry {
    u8 pad_0[0x28];
    struct ViewIntrWords intr;
    u8 pad_34[0x1FC - 0x34];
};

struct ViewIntrLive {
    u8 pad_0[0x4C];
    struct ViewIntrWords intr;
};




void camera_get_view_interest(u8 index, u32 *output) {
    struct ViewIntrEntry *entries;
    s8 mode;

    if (camera_manager == 0) {
        return;
    }

    mode = camera_manager->mode;

    switch (mode) {
    case 9:
    case 10:
        *(struct ViewIntrWords *)output = ((struct ViewIntrLive *)live_camera)->intr;
        return;
    default:
        entries = (struct ViewIntrEntry *)game_camera_entries;
        *(struct ViewIntrWords *)output = entries[index].intr;
        return;
    }
}


struct ViewUpWords {
    u32 x;
    u32 y;
    u32 z;
};

struct ViewUpEntry {
    u8 pad_0[0x64];
    struct ViewUpWords up_vec;
    u8 pad_70[0x1FC - 0x70];
};

struct ViewUpLive {
    u8 pad_0[0x70];
    struct ViewUpWords up_vec;
};




void camera_get_view_up(u8 index, u32 *output) {
    struct ViewUpEntry *entries;
    s8 mode;

    if (camera_manager == 0) {
        return;
    }

    mode = camera_manager->mode;

    switch (mode) {
    case 9:
    case 10:
        *(struct ViewUpWords *)output = ((struct ViewUpLive *)live_camera)->up_vec;
        return;
    default:
        entries = (struct ViewUpEntry *)game_camera_entries;
        *(struct ViewUpWords *)output = entries[index].up_vec;
        return;
    }
}



/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */


void camera_get_view_follow_mtx(u8 value, void *output) {
    
    u8 *ptr;

    if (camera_manager != 0) {
        switch ((s8)camera_manager->mode) {
        case 9:
        case 10:
            ptr = (u8 *)live_camera + 0x7c;
            mathutil_mtx_copy(ptr, output);
            break;
        default:
            ptr = (u8 *)game_camera_entries + (value & 0xff) * 0x1fc + 0x34;
            mathutil_mtx_copy(ptr, output);
            break;
        }
    }
}

// Return the car of the current view, -1 for none.
s16 camera_get_current_view_car(void) {
    s16 result = camera_get_view_car(camera_get_current_view());

    if (result == 0xff) {
        result = -1;
    }

    return result;
}

s16 camera_get_3p_live_car(void) {
    CameraManager *state = camera_manager;

    // Return the camera output only when the state is active and ready.
    if ((s8)state->mode == 6) {
        if (camera_get_current_view() == 3) {
            return live_camera->car_index;
        }
    }

    return -1;
}

typedef struct {
    u32 flags;
    u8 pad_4[0x44];
    u8 mode;
} ViewCarManagerView;

typedef struct {
    u8 pad_0[0x6];
    s16 car_index;
} ViewCarLiveView;




/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */


s16 camera_get_view_car(s32 index) {
    ViewCarManagerView * state;
{
    
    state = (ViewCarManagerView *)camera_manager;

    if (state == 0) {
        return -1;
    }

    if ((state->flags & ((u32)1 << 31)) != 0) {
        return -1;
    }

    switch ((s8)state->mode) {
    case 9:
    case 10:
        return ((ViewCarLiveView *)live_camera)->car_index;
    case 11:
        return -1;
    default:
        return game_camera_entries[index].car_index;
}
    }
}






static inline void camera_step_view_car(u32 buttons, GameCameraEntry *entries) {
    s16 old_index;
    u32 new_index;
    u16 flags = buttons;

    old_index = entries->car_index;
    new_index = old_index;
    if (((flags >> 1) & 1) != 0) {
        new_index = old_index + 1;
        if ((s16)new_index == car_get_count()) {
            new_index = 0;
        }
    } else if ((flags & 1) != 0) {
        new_index = old_index - 1;
        if ((s16)new_index < 0) {
            new_index = (s16)(car_get_count() - 1);
        }
    }
    if ((s16)new_index == old_index) {
        return;
    }
    game_camera_entries->car_index = (s16)new_index;
    car_get_body(old_index)->camera_slot = -1;
    car_get_body((s16)new_index)->camera_slot = 0;
}
void camera_change_view_car(void) {
    CameraManager *state;
    state = camera_manager;
    if (state == 0) {
        return;
    }
    if ((s8)state->mode != 0) {
        return;
    }
    camera_step_view_car(pad_buttons[0].pressed.buttons, game_camera_entries);
}

void camera_set_first_view_car(s16 value) {
    // Update the camera result only while the camera state is active.
    if (camera_manager != 0) {
        game_camera_entries->car_index = value;
    }
}

// Forward the camera state's status to the next update stage.
u32 camera_get_current_view_flags(void) {
    CameraManager *state = camera_manager;
    u32 value;

    if (state == 0) {
        value = 0;
    } else if ((state->flags & ((u32)1 << 31)) != 0) {
        value = 0;
    } else {
        value = state->current_view;
    }

    return camera_get_view_flags(value);
}



/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */


u32 camera_get_view_flags(u32 index) {
    
    CameraManager *obj;
    u8 *row;
    s8 mode;

    obj = camera_manager;

    if (obj == 0) {
        OSPanic("camera.c", 0x546, "CMN is NULL in camera.c");
        return 0;
    }

    if (obj->flags & 0x80000000) {
        return *(u32 *)free_camera_get();
    }

    mode = obj->mode;

    switch (mode) {
case 9: case 10: {
        typedef struct {
            u8 pad_0[0xC];
            u32 flags;
        } LiveCameraFlagsView;

        return ((LiveCameraFlagsView *)live_camera)->flags;
    
} break;
default: {

        row = (u8 *)game_camera_entries;
        return row[index * 0x1FC + 4];
    
} break;
}
}









typedef struct {
    u32 mode_to_shot;
    u8 pad[8];
    u32 flags;
} LiveCameraCutView;

void camera_set_view_cut(u8 index) {
    
    s8 mode;

    mathutil_mtx_copy(av_system_mathutil_data->mtxB, game_scene_work->prev_view_mtx);
    if (camera_manager == 0) {
        OSPanic("camera.c", 0x564, "CMN is NULL in camera.c");
    }
    if ((camera_manager->flags & ((u32)1 << 31)) != 0) {
        *(u32 *)free_camera_get() |= ((u32)1 << 31);
    }
    mode = camera_manager->mode;
    switch (mode) {
    case 9:
    case 10:
        ((LiveCameraCutView *)live_camera)->flags |= ((u32)1 << 31);
        break;
    default: {
        /* The entry's flag byte takes the low byte of the bit-31 flag (0): retail keeps the
         * byte read/modify/write with a zero `ori`. */
        u8 *row = (u8 *)game_camera_entries;
        row[index * 0x1FC + 4] |= (u32)1 << 31;
        break;
    }
    }
}

u32 camera_is_view_driving(u8 index) {
    CameraManager *state = camera_manager;

    if (state == 0) {
        return 0;
    }
    if ((state->flags & ((u32)1 << 31)) != 0) {
        return 0;
    }

    switch ((s8)state->mode) {
    case 9:
    case 10:
        return 0;
    }

    return game_camera_entries[index].state == 0;
}

// Return whether the camera state is active and has the expected mode.
u32 camera_is_fix_mode(void) {
    CameraManager *state = camera_manager;

    if (state == 0) {
        return 0;
    }
    if ((state->flags & ((u32)1 << 31)) != 0) {
        return 0;
    }
    return (s8)state->mode == 0x0B;
}

s32 camera_is_live_course_shot(void) {
    CameraManager *state = camera_manager;
    if (state == 0) {
        return 0;
    }
    if ((state->flags & ((u32)1 << 31)) != 0) {
        return 0;
    }

    switch ((s8)state->mode) {
    case 9:
    case 10:
        if (live_camera->shot == 4) {
            return 1;
        }
        return 0;
    }

    return 0;
}

s32 camera_is_live_stage_shot(void) {
    CameraManager *state = camera_manager;

    if (state == 0) {
        return 0;
    }
    if ((state->flags & ((u32)1 << 31)) != 0) {
        return 0;
    }

    switch ((s8)state->mode) {
    case 9:
    case 10:
        if (live_camera->shot == 5) {
            return 1;
        }
        return 0;
    }

    return 0;
}

/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */


s32 camera_is_car_viewed(u8 car_index) {
    CameraManager *obj;
    u32 i;
    u32 value;

    obj = camera_manager;
    if (obj == 0) {
        return 0;
    }

    for (i = 0; i < obj->view_count; i++) {
        if ((i == 0 && ((s8)obj->mode == 9 || (s8)obj->mode == 10)) || (i == 3 && (s8)obj->mode == 6)) {
            value = live_camera->car_index;
        } else if (i == 1 && (s8)obj->mode == 10) {
            value = game_camera_entries[0].car_index;
        } else {
            value = game_camera_entries[i].car_index;
        }
        if (value == car_index) {
            return 1;
        }
    }
    return 0;
}

void camera_set_view_state(u8 index, s16 value) {
    // Store the selected camera entry's parameter.
    game_camera_entries[index].state = value;
}

void camera_set_view_preset_id(u8 index, s16 value) {
    // Leaving or entering preset 0 changes the engine track of the view's car.
    if (game_camera_entries[index].state == 0 && index < 4) {
        if (value == 0) {
            if (camera_preset0_track_on == 0) {
                sound_send_track_command(index, 0xa5000000U, 8);
                camera_preset0_track_on = 1;
            }
        } else if (game_camera_entries[index].view_preset == 0 &&
                   camera_preset0_track_on != 0) {
            sound_send_track_command(index, 0xa5000000U,
                       sound_car_slots[index].engine_program);
            camera_preset0_track_on = 0;
        }
    }

    game_camera_entries[index].view_preset = value;
}

s16 camera_get_view_state(u32 index) {
    // Return the selected camera entry's stored value.
    return game_camera_entries[(u8)index].state;
}

s16 camera_get_view_preset_id(u32 index) {
    // Return the selected camera entry's stored value.
    return game_camera_entries[(u8)index].view_preset;
}




void camera_update_car_sounds(void) {
    u32 camera_index;
    
    s8 status;
    u8 car_count;

    
    car_count = car_get_count();
    camera_index = camera_manager->current_view;
    if (!(camera_manager != 0 && car_count != 0 && (sound_fade_flags & 0x20) == 0
        && game_is_sound_enabled() != 0 && fade_is_active() == 0 && sound_car_sounds_enabled != 0
        && sound_scene_is_active != 0)) {
        return;
    } else {
        switch (game_get_submode()) {
            case 0x25:
                return;
            default:
                break;
        }
        status = camera_manager->mode;
        switch (status) {
        case 0: case 1: case 2: case 3: case 4:
        case 5: case 6: case 7: case 8: case 10:
            camera_mix_car_sounds( (Vec *)(void *)((u8 *)game_camera_entries + camera_index * 0x1fc + 0x10), car_count, 4);
            break;
        case 9:
            camera_mix_car_sounds( (Vec *)(void *)((u8 *)live_camera + 0x1c), car_count, 4);
            break;
        }
    }
}

f32 camera_car_sound_gains[8] = { 1.0f, 1.0f, 0.8f, 0.7f, 0.4f, 0.3f, 0.2f, 0.1f };




extern void car_get_pos(s32, Vec *);
extern void qsort(void *, size_t, size_t, int (*)(const void *, const void *));
extern f32 car_get_engine_speed(s32);
extern void sound_play_car_engine_start_se(s32);

extern s8 sound_car_slot_count;
extern u32 sound_prev_car_flags[4];
extern u8 sound_prev_car_laps[4];


/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */



static inline f32 dist_sq(Vec *a, Vec *b) {
    f32 dx;
    f32 dy;
    f32 dz;

    dx = a->x;
    dx -= b->x;
    dy = a->y;
    dy -= b->y;
    dz = a->z;
    dz -= b->z;
    dx *= dx;
    dx += dy * dy;
    dx += dz * dz;
    return dx;
}

static inline f32 CLAMP(f32 x, f32 lo, f32 hi) {
    if (x < lo) {
        return lo;
    }
    if (x > hi) {
        return hi;
    }
    return x;
}

void camera_mix_car_sounds(Vec *pos, u8 count, u8 max) {
    s8 slot;
    s32 id;
    u32 me;
    u8 level;
    u32 flags;
    u8 prev[4];
    u32 numCams;
    u8 engine_pitch;
    s16 mode;
    s8 i;
    s8 j;
    s8 others;
    u8 k;
    u8 slotA;
    u8 slotB;
    f32 speed;
#if VERSION != VERSION_JPN
    s8 m;
#endif
    s8 done;
    u8 gain;
    u32 n;
    s32 found;
    s32 kk;

    CarProgress *target;
    s8 pan;
    s8 span;
    s8 doppler_coarse;
    s8 doppler_fine;
    u8 se_volume;

    Vec p;
    RaceState info;

    mode = game_get_submode();
    if (mode == 0x27) {
        return;
    }

    id = camera_get_current_view_car();
    for (kk = 0; kk < 4; kk++) {
        prev[kk] = sound_car_slots[kk].id;
    }
    numCams = camera_get_view_count();
    me = camera_manager->current_view;
    if (max > count) {
        max = count;
    }

    for (i = 0; i < count; i++) {
        sound_cars_by_distance[i] = i;
        car_get_pos(i, &p);
        sound_car_dists_sq[i] = dist_sq(&p, pos);
    }
    qsort(sound_cars_by_distance, count, 1, (int (*)(const void *, const void *))camera_compare_car_dist);

    if (max > 4) {
        sound_car_slot_count = 4;
    } else {
        sound_car_slot_count = max;
    }

    switch (numCams) {
    case 1:
        if (sound_car_slot_count == 1) {
            others = 0;
            slot = 0;
        } else if (sound_car_slot_count < 4) {
            others = sound_car_slot_count - 1;
            slot = 1;
        } else {
            others = 3;
            slot = 1;
        }
        break;
    case 2:
        if (sound_car_slot_count == 2) {
            others = 0;
            slot = 0;
        } else if (sound_car_slot_count < 4) {
            if (me == 1) {
                others = 1;
                slot = 3;
            } else {
                others = 0;
                slot = 0;
            }
        } else {
            others = 1;
            slot = me + 2;
        }
        break;
    case 3:
        others = 0;
        slot = 0;
        break;
    case 4:
    default:
        others = 0;
        slot = 0;
        break;
    }

    for (j = 0; j < count; j++) {
        if (id == sound_cars_by_distance[j]) {
            flags = car_get_flags(id);
            level = sound_calc_car_volume_and_pan(id, &pan, &span, &se_volume);
            speed = car_get_engine_speed(id);
            if (mode == 0x28 && game_is_rolling_start() == 0) {
                if (numCams == 1) {
                    speed *= 5.0f;
                } else if (numCams == 2) {
                    speed *= 2.5f;
                } else if (numCams == 3) {
                    speed *= 1.25f;
                }
            }
            speed *= 16.9333324f;
            engine_pitch = __OSf32tou8(CLAMP(speed, 1.0f, 127.0f));

            if (sound_cars_by_distance[j] != sound_car_slots[me].id) {
                sound_car_slots[me].id = sound_cars_by_distance[j];
                sound_car_slots[me].flags |= 3;
            } else {
                sound_car_slots[me].flags &= ~1;
            }
            sound_car_slots[me].dist_sq = sound_car_dists_sq[sound_cars_by_distance[j]];
            sound_car_slots[me].se_volume = se_volume;
            sound_car_slots[me].pan = pan;
            sound_car_slots[me].span = span;
            sound_car_slots[me].volume = level;
            if (sound_car_slots[me].flags & 2) {
                u8 now = sound_car_slots[me].engine_pitch;
                u8 d = now - engine_pitch;
                if (PPC_ABS(d) > 4) {
                    if (d > 0) {
                        sound_car_slots[me].engine_pitch = now + 4;
                    } else {
                        sound_car_slots[me].engine_pitch = now - 4;
                    }
                }
            } else {
                sound_car_slots[me].flags &= ~2;
                sound_car_slots[me].engine_pitch = engine_pitch;
            }

            sound_calc_car_doppler_pitch(me, engine_pitch, me, &doppler_coarse, &doppler_fine);
            if (se_volume != 0) {
                SndSendControlChange(1, 0x10, 0xb0270000, se_volume);
                SndSendControlChange(1, 0x10, 0xb02a0000, pan);
            }
            sound_update_car_air_and_drift_sounds(id, flags, me, level);
            sound_play_car_event_se(id, me);
            sound_play_car_engine_start_se(id);

            if (level != 0) {
                slotA = 0;
                slotB = 0;
                if (flags & 0x880) {
                    sound_send_track_command(me, 0xa5100000, 0);
                    sound_send_track_command(me, 0xa6000000, 0);
                } else {
                    sound_send_track_command(me, 0xa5100000, level);
                    sound_send_track_command(me, 0xa5200000, pan);
                    sound_send_track_command(me, 0xa6000000, engine_pitch);
                }
                for (k = 0; k < numCams; k++) {
                    if (sound_car_slots[k].id != 0xff && !(car_get_flags(sound_car_slots[k].id) & 0x80) &&
                        ((car_get_surface_flags(sound_car_slots[k].id) >> 29) & 1)) {
                        slotA = k;
                        break;
                    }
                }
                for (k = 0; k < numCams; k++) {
                    if (sound_car_slots[k].id != 0xff && !(car_get_flags(sound_car_slots[k].id) & 0x80) &&
                        ((car_get_surface_flags(sound_car_slots[k].id) >> 25) & 1)) {
                        slotB = k;
                        break;
                    }
                }
                if (slotA == me) {
                    if (((car_get_surface_flags(id) >> 29) & 1) && !(flags & 0x80)) {
                        sound_send_track_command(4, 0xa5100000, level);
                        sound_send_track_command(4, 0xa6000000, engine_pitch);
#if VERSION == VERSION_JPN
                    } else if ((game_total_frame_count & 1) == 0) {
#else
                    } else if (((game_total_frame_count + 1) & 7) == 0) {
#endif
                        sound_send_track_command(4, 0xa6000000, 0);
                    }
                }
                if (slotB == me) {
                    if (((car_get_surface_flags(id) >> 25) & 1) && !(flags & 0x80)) {
                        sound_send_track_command(5, 0xa5100000, level);
                        sound_send_track_command(5, 0xa6000000, engine_pitch);
#if VERSION == VERSION_JPN
                    } else if (game_total_frame_count & 1) {
#else
                    } else if (((game_total_frame_count + 2) & 7) == 0) {
#endif
                        sound_send_track_command(5, 0xa6000000, 0);
                    }
                }
                if (((car_get_surface_flags(id) >> 26) & 1) && car_get_speed(id) > 850.0f &&
                    !(sound_car_slots[me].flags & 4)) {
                    sound_se_play(0xa90a0700);
                    sound_car_slots[me].flags |= 4;
                } else {
                    sound_car_slots[me].flags &= ~4;
                }
                switch (camera_manager->mode) {
                case 9:
                    sound_send_track_command(me, 0xa7000000, doppler_coarse);
                    sound_send_track_command(me, 0xa7100000, doppler_fine);
                    break;
                default:
#if VERSION == VERSION_JPN
                    if ((game_total_frame_count & 7) == 0) {
                        sound_send_track_command(me, 0xa7000000, 0);
                        sound_send_track_command(me, 0xa7100000, 0);
                    }
#else
                    if (((game_total_frame_count + 3) & 7) == 0) {
                        sound_send_track_command(me, 0xa7000000, 0);
                    }
                    if (((game_total_frame_count + 4) & 7) == 0) {
                        sound_send_track_command(me, 0xa7100000, 0);
                    }
#endif
                    break;
                }
            }

            target = ((SoundCar *)car_get_body(id))->progress;
            if (target != 0) {
                sound_play_reverse_and_lap_se(id, me, target);
                if (numCams < 2 && target != 0 && target != (CarProgress *)-1) {
                    if ((target->m_search & 0x1400000) && !(target->m_search & 1)) {
                        f32 rate = target->road_flat_width;
                        u8 tone;
                        u8 pitch;

                        game_get_race_state(&info);
                        rate *= 0.0333333351f;
                        tone = __OSf32tou8(rate);

                        pitch = tone + 0x39;
                        if (info.course_id == 13) {
                            pitch = tone + 0x32;
                        }
                        SndSendControlChange(1, 0x10, 0xb02d0000, 0x3d);
                        sound_send_track_command(0, 0xa5400000, pitch);
                    } else {
#if VERSION == VERSION_JPN
                        if ((game_total_frame_count & 1) == 0) {
                            SndSendControlChange(1, 0x10, 0xb02d0000, 0);
                            sound_send_track_command(0, 0xa5400000, 0);
                        }
#else
                        if (((game_total_frame_count + 5) & 7) == 0) {
                            SndSendControlChange(1, 0x10, 0xb02d0000, 0);
                        }
                        if (((game_total_frame_count + 6) & 7) == 0) {
                            sound_send_track_command(0, 0xa5400000, 0);
                        }
#endif
                    }
                }
                sound_prev_car_laps[me] = target->lap;
            }
            sound_prev_car_flags[me] = flags;
        }
    }

#if VERSION == VERSION_JPN
    for (done = 0, n = 0; done < others; n++)
#else
    for (done = 0, m = 0, n = 0; done < others; n++, m++)
#endif
    {
        if (id == sound_cars_by_distance[n]) {
            continue;
        }
        gain = camera_car_sound_gains[slot] * sound_calc_car_volume_and_pan(sound_cars_by_distance[n], &pan, &span, &se_volume);
        speed = car_get_engine_speed(sound_cars_by_distance[n]);
        if (mode == 0x28 && game_is_rolling_start() == 0) {
            if (numCams == 1) {
                speed *= 5.0f;
            } else if (numCams == 2) {
                speed *= 2.5f;
            } else if (numCams == 3) {
                speed *= 1.25f;
            }
        }
        speed *= 16.9333324f;
        engine_pitch = __OSf32tou8(CLAMP(speed, 1.0f, 127.0f));

        if (sound_cars_by_distance[n] != sound_car_slots[me].id) {
            found = 0;
            for (kk = 0; kk < 4; kk++) {
                if (prev[kk] == sound_cars_by_distance[n]) {
                    found = 1;
                }
            }
            sound_car_slots[slot].id = sound_cars_by_distance[n];
            if (!found) {
                sound_car_slots[slot].flags |= 3;
                sound_car_slots[slot].engine_program = game_total_frame_count % 3 + 1;
                sound_send_track_command(slot, 0xa5000000, sound_car_slots[slot].engine_program);
            } else {
                sound_car_slots[slot].flags &= ~1;
            }
        }
        sound_car_slots[slot].dist_sq = sound_car_dists_sq[sound_cars_by_distance[n]];
        sound_car_slots[slot].se_volume = se_volume;
        sound_car_slots[slot].pan = pan;
        sound_car_slots[slot].span = span;
        sound_car_slots[slot].volume = gain;
        if (sound_car_slots[slot].flags & 2) {
            u8 now = sound_car_slots[slot].engine_pitch;
            u8 d = now - engine_pitch;
            if (PPC_ABS(d) > 4) {
                if (d > 0) {
                    sound_car_slots[slot].engine_pitch = now + 4;
                } else {
                    sound_car_slots[slot].engine_pitch = now - 4;
                }
            } else {
                sound_car_slots[slot].flags &= ~2;
            }
        } else {
            sound_car_slots[slot].engine_pitch = engine_pitch;
        }

        sound_calc_car_doppler_pitch(slot, engine_pitch, me, &doppler_coarse, &doppler_fine);
        if (se_volume != 0) {
            SndSendControlChange(1, 0x10, 0xb0270000, se_volume);
            SndSendControlChange(1, 0x10, 0xb02a0000, pan);
        }
        sound_play_car_event_se(sound_cars_by_distance[n], slot);
        sound_play_car_engine_start_se(sound_cars_by_distance[n]);
        flags = car_get_flags(sound_cars_by_distance[n]);
        if (gain != 0 && !(flags & 0x880)) {
#if VERSION != VERSION_JPN
            if (((game_total_frame_count + m) & 3) == 0)
#endif
            {
                sound_send_track_command(slot, 0xa5100000, gain);
                sound_send_track_command(slot, 0xa5200000, pan);
                sound_send_track_command(slot, 0xa7000000, doppler_coarse);
                sound_send_track_command(slot, 0xa7100000, doppler_fine);
                sound_send_track_command(slot, 0xa6000000, engine_pitch);
            }
            if (((car_get_surface_flags(sound_cars_by_distance[n]) >> 26) & 1) && car_get_speed(sound_cars_by_distance[n]) > 850.0f &&
                !(sound_car_slots[slot].flags & 4)) {
                sound_se_play(0xa90a0700);
                sound_car_slots[slot].flags |= 4;
            } else {
                sound_car_slots[slot].flags &= ~4;
            }
        } else if (sound_car_slots[slot].id != 0xff) {
            sound_send_track_command(slot, 0xa6000000, 0);
            sound_send_track_command(slot, 0xa5100000, 0);
            sound_car_slots[slot].id = 0xff;
        }
        sound_prev_car_flags[slot] = flags;
        done++;
        slot++;
    }
}




s32 camera_compare_car_dist(const u8 *lhs_index, const u8 *rhs_index) {
    f32 *dists_sq = sound_car_dists_sq;
    f32 lhs_value = dists_sq[*lhs_index];
    f32 rhs_value = dists_sq[*rhs_index];

    // Orders two car indices by distance from the view.
    if (lhs_value < rhs_value) {
        return -1;
    }
    if (lhs_value == rhs_value) {
        return 0;
    }
    return 1;
}


// Initializes camera entry selections and updates the camera mode from the available entries.
void camera_setup_car_views(s8 type) {
    s8 found;
    s8 count;
    s32 i;

    found = 0;
    count = car_get_count();

    for (i = 0; i < 4; i++) {
        game_camera_entries[i].car_index = -1;
    }

#if VERSION == VERSION_JPN
    if (camera_forced_view_count != 0) {
        for (i = 0; i < camera_forced_view_count; i++) {
            game_camera_entries[i].car_index = i;
        }
        found = camera_forced_view_count;
        camera_forced_view_count = 0;
    } else
#endif
    for (i = 0; i < count; i++) {
        s8 index = ((s8)car_get_camera_slot(i));

        if (index != -1) {
            found++;
            game_camera_entries[index].car_index = i;
        }
    }

    switch (found) {
    case 0:
        OSPanic("camera.c", VERSION_SELECT(0x7d2, 0x7d2, 0x7cc), "no car camera set.");
        break;
    case 1:
        camera_manager->mode = 0;
        break;
    case 2:
        switch (camera_manager->split_type_2p) {
        case 0:
            camera_manager->mode = 1;
            break;
        case 1:
            camera_manager->mode = 2;
            break;
        }
        break;
    case 3:
        switch (camera_manager->layout_3p) {
        case 0:
            camera_manager->mode = 3;
            break;
        case 1:
            camera_manager->mode = 4;
            break;
        case 2:
            camera_manager->mode = 5;
            break;
        case 3:
            camera_manager->mode = 6;
            break;
        case 4:
            camera_manager->mode = 6;
            break;
        }
        break;
    case 4:
        camera_manager->mode = 8;
        break;
    }
}







void camera_setup_live_views(s8 mode) {
    typedef struct {
        u8 pad_0[0x6];
        s16 car_index;
        u8 pad_8[0x4];
        u32 flags;
        u8 pad_10[0x8];
        s32 shot_changed;
    } LiveCameraSetupView;
    s32 i;

    camera_live_car_count = car_get_count();
    ((LiveCameraSetupView *)live_camera)->car_index = -1;
    for (i = 0; i < camera_live_car_count; i++) {
        if (car_get_camera_slot(i) == 0) {
            ((LiveCameraSetupView *)live_camera)->car_index = i;
            break;
        }
    }
    if (((LiveCameraSetupView *)live_camera)->shot_changed != 0) {
        ((LiveCameraSetupView *)live_camera)->flags |= 0x100000;
    }
    if (mode == 1) {
        camera_manager->mode = 9;
    } else if (mode == 2) {
        camera_manager->mode = 10;
        game_camera_entries->car_index = ((LiveCameraSetupView *)live_camera)->car_index;
    } else if (mode == 4) {
        camera_manager->mode = 9;
    }
}


extern u8 free_camera_editor_open;


extern f32 free_camera_ease[6];


typedef struct {
    u32 flags;
    u16 entries[15];
    s16 exec_event_count;
    u16 exec_event;
    u8 pad_26[0x1E];
    s16 disp_event_count;
    u16 disp_event;
    u8 mode;
    u8 view_count;
    u8 current_view;
    u8 split_type_2p;
    u8 layout_3p;
    u8 type;
    u8 pad_4E[2];
    TaskManager *exec_event_manager;
} FixViewManagerView;






extern void fix_camera_init(void *camera, f32 aspect);
extern void FixCameraExec(FixCamera *camera);

void camera_setup_fix_view(s8 type) {
    s16 index;
    s16 result;

    (*(FixViewManagerView * *)&camera_manager)->mode = 0xb;
    camera_fix_view_pose = &fix_camera_pose;
    fix_camera_init(camera_fix_view_pose, get_aspect_ratio());
    event_set_manager((*(FixViewManagerView * *)&camera_manager)->exec_event_manager);
    result = event_set("FixCameraExec", (TaskCallback)FixCameraExec, camera_fix_view_pose, 0x14);
    {
        FixViewManagerView *camera = (*(FixViewManagerView * *)&camera_manager);
        index = camera->exec_event_count;
        camera->exec_event_count = index + 1;
        camera->entries[index] = result;
    }
}

// Returns the selected camera entry value for an 8-bit camera index.
s16 camera_get_game_view_car(u32 index) {
    return game_camera_entries[(u8)index].car_index;
}

// Japanese build: number of views to use at the next camera setup.
void camera_set_forced_view_count(u8 value) {
    camera_forced_view_count = value;
}

// Store the camera state flag used by subsequent camera updates.
void camera_set_wide_pers_level(u8 value) {
    camera_wide_pers_level = value;
}

// Reads the camera values, falling back when the camera state cannot provide them.
s32 camera_get_current_viewport_scale(f32 *scale_x, f32 *scale_y) {
    f32 view_scale_x;
    f32 view_scale_y;
    s32 view;
    CameraManager *obj;
    f32 fallback;

    obj = camera_manager;
    if (obj == 0) {
        view = 0;
    } else if ((obj->flags & ((u32)1 << 31)) != 0) {
        view = 0;
    } else {
        view = obj->current_view;
    }

    if (camera_get_viewport_scale(view, &view_scale_x, &view_scale_y) != 0) {
        *scale_x = view_scale_x;
        *scale_y = view_scale_y;
        return 1;
    }

    fallback = 0.0f;
    *scale_x = fallback;
    *scale_y = fallback;
    return -1;
}

s32 camera_get_viewport_scale(s32 view, f32 *scale_x, f32 *scale_y) {
    CameraManager **pp;
    CameraManager *obj;

    pp = &camera_manager;
    if (*pp == 0) {
        return -1;
    }
    obj = *pp;
    if ((obj->flags & 0x80000000) != 0) {
        *scale_x = 1.0f;
        *scale_y = 1.0f;
        return 1;
    }
    *scale_x = ((f32 (*)[2])&obj->viewport_scale_x)[view][0];
    *scale_y = ((f32 (*)[2])&(*pp)->viewport_scale_x)[view][1];
    return 1;
}




// Marks the camera state active, accumulates a position delta, and tracks the highest value.
void live_camera_set_shake(s32 duration, f32 *delta) {
    LiveCamera *state;

    if (live_camera == 0) {
        OSPanic("camera.c", VERSION_SELECT(0x89a, 0x89a, 0x894), "live_camera is NULL at set shake.\n");
    }

    state = live_camera;
    state->shake_active = 1;
    state->shake_vel_x += delta[0];
    state->shake_vel_y += delta[1];
    state->shake_vel_z += delta[2];

    if (duration < 0 || (s32)state->shake_timer < 0) {
        state->shake_timer = -1;
    } else if ((s32)state->shake_timer < duration) {
        state->shake_timer = duration;
    }
}


void live_camera_stop_shake(void) {
    LiveCamera *state;
    f32 value;

    if (live_camera == 0) {
        OSPanic("camera.c", VERSION_SELECT(0x8b6, 0x8b6, 0x8b0), "live_camera is NULL at stop shake.\n");
    }

    state = live_camera;
    value = 0.0f;
    state->shake_active = 0;
    state->shake_timer = 0;
    state->shake_offset_x = value;
    state->shake_offset_y = value;
    state->shake_offset_z = value;
    state->shake_vel_x = value;
    state->shake_vel_y = value;
    state->shake_vel_z = value;
    state->shake_intr_offset_x = value;
    state->shake_intr_offset_y = value;
    state->shake_intr_offset_z = value;
    state->shake_intr_offset_x = value;
    state->shake_intr_offset_y = value;
    state->shake_intr_offset_z = value;
}





// Updates the selected camera state with a movement delta and tracks its highest value.
void game_camera_set_shake(s16 index, s16 car_index, s32 duration, f32 *delta) {
    GameCameraEntry *camera;

    if (index < 0) {
        return;
    }

    if (game_camera_entries + index == 0) {
        OSPanic("camera.c", VERSION_SELECT(0x8d1, 0x8d1, 0x8cb), "game_camera is NULL at set shake.\n");
    }

    camera = game_camera_entries + index;
    if (car_index != camera->car_index) {
        game_camera_stop_shake(index);
        return;
    }

    camera->shake_active = 1;
    camera->shake_vel_x += delta[0];
    camera->shake_vel_y += delta[1];
    camera->shake_vel_z += delta[2];
    camera->shake_intr_vel_x += delta[2];
    camera->shake_intr_vel_y += delta[1];
    camera->shake_intr_vel_z += delta[0];

    if (duration < 0 || (s32)camera->shake_timer < 0) {
        camera->shake_timer = -1;
    } else if ((s32)camera->shake_timer < duration) {
        camera->shake_timer = duration;
    }
}


void game_camera_stop_shake(s16 index) {
    GameCameraEntry *entry;
    f32 value;

    if (index >= 0) {
        if (game_camera_entries + index == 0) {
            OSPanic("camera.c", VERSION_SELECT(0x8f8, 0x8f8, 0x8f2), "game_camera is NULL at set shake.\n");
        }
        entry = game_camera_entries + index;
        value = 0.0f;
        entry->shake_active = 0;
        entry->shake_timer = 0;
        entry->shake_offset_x = value;
        entry->shake_offset_y = value;
        entry->shake_offset_z = value;
        entry->shake_vel_x = value;
        entry->shake_vel_y = value;
        entry->shake_vel_z = value;
        entry->shake_intr_offset_x = value;
        entry->shake_intr_offset_y = value;
        entry->shake_intr_offset_z = value;
        entry->shake_intr_offset_x = value;
        entry->shake_intr_offset_y = value;
        entry->shake_intr_offset_z = value;
    }
}

// Initialize camera state before passing the shared camera object onward.
void camera_reset_first_view(void) {
    camera_reset_view(game_camera_entries, get_aspect_ratio());
}

// Return the shared camera object used by the camera system.
LiveCamera *live_camera_get(void) {
    return live_camera;
}

// Return the array of game cameras.
GameCameraEntry *game_camera_get(void) {
    return game_camera_entries;
}

