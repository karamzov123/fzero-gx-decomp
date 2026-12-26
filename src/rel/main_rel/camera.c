/* Camera manager: views, split screen and modes. */
#include "rel/main_rel/camera_b_api.h"
#include "dol/snd_message.h"
#include "game/sound_slot.h"
#include "rel/main_rel/coli_api.h"
#include "game/sound_streams.h"
#include "game/sound_id.h"
#include "game/main_rel/car_flags.h"
#include "game/course_id.h"
#include "game/replay_event_names.h"
#include "game/inline_math.h"
#include "game/float_check.h"
#include "dol/av.h"
#include "dol/render.h"
#include "rel/main_rel/game_api.h"
#include "rel/main_rel/camera_c_api.h"
#include "dol/sasnd.h"
#include "rel/main_rel/bg_for_api.h"
#include "rel/main_rel/frustum_api.h"
#include "rel/main_rel/live_camera_api.h"
#include "msl/stdlib.h"
#include "game/main_rel/car_types.h"
#include "game/main_rel/car_progress.h"
#include "game/game_camera.h"
#include "game/bg_for_camera.h"
#include "game/mode.h"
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
#include "mathutil.h"
#include "version.h"
#include "rel/main_rel/camera_api.h"

extern void sound_send_track_command(s32, u32, s32);
extern s8 car_get_count(void);
extern s8 car_get_camera_slot(s32 index);
extern CarBody *car_get_body(s32 index);
#include "mathutil_data.h"
#include "game/scene_work.h"
#include "rel/main_rel/perspective.h"
#include "rel/main_rel/screen.h"
extern u8 sound_scene_is_active;
extern u8 sound_car_sounds_enabled;
extern void camera_mix_car_sounds(Vec3 *pos, u8 count, u8 max);
extern void car_get_pos(s32, Vec3 *);
extern u32 car_get_flags(s32 index);
extern f32 car_get_engine_speed(s32 index);
extern void sound_calc_car_doppler_pitch(s32 index, u8 engine_pitch, u8 view, s8 *pitch, s8 *fine);
extern void sound_play_car_engine_start_se(s32 car);
extern u32 car_get_surface_flags(s32 index);
extern f32 car_get_speed(s32 index);
extern void sound_play_reverse_and_lap_se(u32, u8, CarProgress *);
extern s8 sound_car_slot_count;
extern u32 sound_prev_car_flags[4];
extern u8 sound_prev_car_laps[4];
extern u8 sound_cars_by_distance[];
#include "rel/main_rel/task_manager.h"
extern u8 sound_calc_car_volume_and_pan(u32 index, s8 *, s8 *, u8 *);
#ifdef __MWERKS__
extern void sound_update_car_air_and_drift_sounds(u32, u32, u8, u8);
#else
extern void sound_update_car_air_and_drift_sounds(s32, u32, u32, u32);
#endif
extern void sound_play_car_event_se(u32, u32);

s16 camera_goal_move_count;

/* Native .data (0x32A8..0x3314) */
const char *camera_replay_event_names[8] = REPLAY_EVENT_NAMES;
FixCamera *camera_fix_view_pose = &fix_camera_pose;
u8 camera_3p_layout = 3;

/* Native .bss (0xF68..0x1008) */
CameraManager *camera_manager = 0;
GameCamera *game_camera_entries = 0;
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
    camera_manager = alloc_from_heap(__OSCurrHeap, sizeof(CameraManager), "camera.c", 0x6b);
    av_copy_memset_lc(camera_manager, 0, sizeof(CameraManager));

    if (game_camera_entries != 0) {
        OSPanic("camera.c", 0x70, "game_camera has already active. by teramoto\n");
    }
    game_camera_entries = alloc_from_heap(__OSCurrHeap, 0x7f0, "camera.c", 0x72);
    av_copy_memset_lc(game_camera_entries, 0, 0x7f0);

    if (live_camera != 0) {
        OSPanic("camera.c", 0x78, "live_camera has already active. by teramoto\n");
    }
    allocated = alloc_from_heap(__OSCurrHeap, sizeof(LiveCamera), "camera.c", 0x7a);
    live_camera = allocated;
    av_copy_memset_lc(allocated, 0, sizeof(LiveCamera));

    camera_manager->exec_event_manager = exec_event_manager;
    camera_manager->disp_event_manager = disp_event_manager;
    camera_manager->split_type_2p = camera_2p_split_type;
    camera_manager->layout_3p = camera_3p_layout;

    event_set_manager(camera_manager->exec_event_manager);
    camera_manager->exec_event = event_set("CameraExec", CameraExec, 0, 0x15);
    event_set_manager(camera_manager->disp_event_manager);
    camera_manager->disp_event = event_set("CameraDisp", CameraDisp, 0, 0x18);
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


static inline void add_exec_event(CameraManager *manager, s16 id) {
    manager->exec_events[manager->exec_event_count++] = id;
}

/* Sets which cameras the views use, starting or stopping the camera events, and returns the former type (-1 when
 * there is no manager). */
s8 camera_set_type(s8 type, u32 car_index) {
    u32 i;
    s8 old;
    u32 num = 0;
    u32 flag = 0;
    TaskManager *manager;
    GameCamera *camera;
    u32 mode;
    f32 f;

    if (camera_manager == 0) {
        return -1;
    }
    manager = event_get_manager();
    car_get_count();
    old = camera_manager->type;
    camera_manager->type = type;
    event_set_manager(camera_manager->exec_event_manager);

    for (i = 0; i < camera_manager->exec_event_count; i++) {
        event_remove(camera_manager->exec_events[i]);
    }
    camera_manager->exec_event_count = 0;
    event_set_manager(camera_manager->disp_event_manager);

    for (i = 0; i < camera_manager->disp_event_count; i++) {
        event_remove(camera_manager->disp_events[i]);
    }
    camera_manager->disp_event_count = 0;

    switch (type) {
    case CAMERA_TYPE_CARS:
        camera_setup_car_views(type);
        break;
    case CAMERA_TYPE_LIVE:
    case CAMERA_TYPE_LIVE_AND_INSET:
    case CAMERA_TYPE_LIVE_4:
        camera_setup_live_views(type);
        break;
    case CAMERA_TYPE_FIX:
        camera_setup_fix_view(type);
        break;
    }

    switch (camera_manager->mode) {
    case VIEWS_ONE:
        num = 1;
        break;
    case VIEWS_TWO_STACKED:
    case VIEWS_TWO_SIDE_BY_SIDE:
        num = 2;
        break;
    case VIEWS_THREE_WIDE_FIRST:
    case VIEWS_THREE_WIDE_SECOND:
    case VIEWS_THREE_WIDE_THIRD:
    case VIEWS_THREE:
        num = 3;
        break;
    case VIEWS_THREE_AND_LIVE:
        num = 3;
        flag = 1;
        break;
    case VIEWS_FOUR:
        num = 4;
        break;
    case VIEWS_LIVE:
        flag = 1;
        break;
    case VIEWS_LIVE_AND_INSET:
        num = 1;
        flag = 1;
        break;
    case VIEWS_FIX:
        num = 0;
        flag = 0;
        break;
    }
    camera_manager->view_count = num + flag;

    for (i = 0, camera = game_camera_entries; i < num;
        i++, camera++) {
        f = get_aspect_ratio();
        mode = (u8)(camera_manager->mode);
        if ((s8)mode == VIEWS_TWO_STACKED || (i == 0 && (s8)mode == VIEWS_THREE_WIDE_FIRST) ||
            (i == 1 && (s8)mode == VIEWS_THREE_WIDE_SECOND) || (i == 2 && (s8)mode == VIEWS_THREE_WIDE_THIRD)) {
            f *= 2.0;
        }
        if ((s8)mode == VIEWS_TWO_SIDE_BY_SIDE) {
            f *= 0.5;
        }
        if ((s8)mode == VIEWS_ONE) {
            camera->car_index = car_index;
        }
        camera_reset_view(camera, f);
        event_set_manager(camera_manager->exec_event_manager);
        add_exec_event(camera_manager, event_set("GameCameraExec", (TaskCallback)GameCameraExec, camera, 0x14));
    }

    if (flag) {
        f = get_aspect_ratio();
        if (type == CAMERA_TYPE_LIVE_4) {
            live_camera_init(live_camera, -1, 1, f);
        } else {
            live_camera_init(live_camera, car_index, 0, f);
        }
        event_set_manager(camera_manager->exec_event_manager);
        add_exec_event(camera_manager, event_set("LiveCameraExec", (TaskCallback)LiveCameraExec, live_camera, 0x14));
    }

    event_set_manager(manager);
    return old;
}

void camera_reset_all_views(void) {
    GameCamera *entry;
    u32 count = 0;
    u32 reset;
    u8 i;
    s8 mode;
    f32 scale;
    reset = 0;

    switch (camera_manager->mode) {
    case VIEWS_ONE:
        count = 1;
        break;
    case VIEWS_TWO_STACKED:
    case VIEWS_TWO_SIDE_BY_SIDE:
        count = 2;
        break;
    case VIEWS_THREE_WIDE_FIRST:
    case VIEWS_THREE_WIDE_SECOND:
    case VIEWS_THREE_WIDE_THIRD:
    case VIEWS_THREE:
        count = 3;
        break;
    case VIEWS_THREE_AND_LIVE:
        count = 3;
        reset = 1;
        break;
    case VIEWS_FOUR:
        count = 4;
        break;
    case VIEWS_LIVE:
        reset = 1;
        break;
    case VIEWS_LIVE_AND_INSET:
        count = 1;
        reset = 1;
        break;
    case VIEWS_FIX:
        count = 0;
        reset = 0;
        break;
    }

    entry = game_camera_entries;
    for (i = 0; i < count; i++, entry++) {
        scale = get_aspect_ratio();
        mode = camera_manager->mode;
        if (mode == VIEWS_TWO_STACKED || (i == 0 && mode == VIEWS_THREE_WIDE_FIRST) ||
            (i == 1 && mode == VIEWS_THREE_WIDE_SECOND) ||
            (i == 2 && mode == VIEWS_THREE_WIDE_THIRD)) {
            scale *= 2.0;
        }
        if (mode == VIEWS_TWO_SIDE_BY_SIDE) {
            scale *= 0.5;
        }
        camera_reset_view(entry, scale);
        game_camera_stop_shake(i);
    }

    if (reset) {
        LiveCamera saved;
        LiveCamera *live;
        LiveCamera *camera = &saved;

        scale = get_aspect_ratio();
        live = live_camera;
        saved = *live;
        live_camera_init(live, 0, 0, scale);
        live_camera->mode = camera->mode;
        live_camera->type_select = camera->type_select;
        live_camera->shot = camera->shot;
        live_camera->shot_preset = camera->shot_preset;
        live_camera->car_index = camera->car_index;
        live_camera->selected_car_index = camera->selected_car_index;
        live_camera->next_shot = camera->next_shot;
        live_camera->next_shot_preset = camera->next_shot_preset;
        live_camera_init_shot(live_camera);
    }
}

u32 camera_get_view_count(void) {
    CameraManager *obj = camera_manager;

    if (obj == 0) {
        return 0;
    }
    if (obj->mode == VIEWS_FIX) {
        return 1;
    }
    if ((obj->flags & CAMERA_MANAGER_FREE) != 0) {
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
    if ((obj->flags & CAMERA_MANAGER_FREE) != 0) {
        return 0;
    }
    return obj->current_view;
}

/* camera mode byte; retail reads it as a signed char */

/* REVIEW NOTE: the two setters are inferred. camera_setup_view reads the camera work pointer again for each
 * component and addresses the scale off the passed pointer, which plain stores through the global
 * do not give. camera_get_viewport_scale reads the same two values back. */
static inline void camera_set_viewport_scale_x(CameraManager *camera, u32 slot, f32 x) {
    camera->viewport_scale[slot].x = x;
}

static inline void camera_set_viewport_scale_y(CameraManager *camera, u32 slot, f32 y) {
    camera->viewport_scale[slot].y = y;
}

/* Sets viewport, projection, frustum and view matrix for one view of the current screen split. */
void camera_setup_view(u32 view) {
    f32 fb_width, fb_height;
    f32 viewport_x, viewport_y, viewport_width, viewport_height, near_z, far_z;
    f32 view_asp, view_pers;
    MtxPtr cam_old_mtx, cam_mtx;
    f32 *cam_pos;
    Frustum *frustum;
    f32 near_clip;
    CameraState *free_cam;
    GameCamera *camera;
    S16Vec3 angles;

    if (camera_manager->mode == VIEWS_FIX) return;
    camera_manager->current_view = view;
    if ((camera_manager->flags & CAMERA_MANAGER_FREE) != 0) {
        mathutil_mtx_copy(av_system_mathutil_data->mtxB, game_scene_work->prev_view_mtx);
        free_cam = free_camera_get();
        camera_setup_view_mtx(free_cam);
        mathutil_mtxA_to_euler_yxz(&angles.x);
        {
            frustum_set_camera(&free_cam->pos, &angles, free_cam->pers, get_aspect_ratio(), 0.0f, 0.0f);
            set_perspective(free_cam->pers, get_aspect_ratio(), 0.1f, 90000.0f);
        }
        return;
    }
    fb_width = screen_get_fb_width();
    fb_height = screen_get_xfb_height();
    switch (view) {
    case 0:
        switch (camera_manager->mode) {
        case VIEWS_ONE:
        case VIEWS_LIVE: break;
        case VIEWS_TWO_STACKED:
        case VIEWS_THREE_WIDE_FIRST:
            viewport_y = 0.0f;
            viewport_width = 1.0f;
            viewport_height = 0.5f;
            viewport_x = viewport_y;
            camera_manager->viewport_scale[0].x = viewport_width;
            near_z = viewport_y;
            camera_manager->viewport_scale[0].y = viewport_height;
            break;
        case VIEWS_TWO_SIDE_BY_SIDE:
            viewport_y = 0.0f;
            viewport_width = 0.5f;
            viewport_height = 1.0f;
            viewport_x = viewport_y;
            near_z = viewport_y;
            break;
        case VIEWS_THREE_WIDE_SECOND:
            viewport_x = 0.0f;
            viewport_y = 0.5f;
            viewport_height = viewport_y;
            near_z = viewport_x;
            viewport_width = viewport_y;
            break;
        case VIEWS_THREE_WIDE_THIRD:
        case VIEWS_THREE_AND_LIVE:
        case VIEWS_THREE:
        case VIEWS_FOUR:
            viewport_y = 0.0f;
            viewport_height = 0.5f;
            viewport_x = viewport_y;
            viewport_width = viewport_height;
            near_z = viewport_y;
            break;
        case VIEWS_LIVE_AND_INSET:
            viewport_y = 0.0f;
            viewport_height = 1.0f;
            viewport_width = viewport_height;
            near_z = 0.2f;
            viewport_x = viewport_y;
            break;
        default:
            OSReport("loop: %d, mode: %d\n", view, camera_manager->mode);
            OSPanic("camera.c", 0x252, "camera mode is wrong. by teramoto");
            break;
        }
        far_z = 1.0f;
        break;
    case 1:
        switch (camera_manager->mode) {
        case VIEWS_TWO_STACKED:
            viewport_x = 0.0f;
            viewport_y = 0.5f;
            viewport_width = 1.0f;
            viewport_height = viewport_y;
            far_z = viewport_width;
            break;
        case VIEWS_TWO_SIDE_BY_SIDE:
            viewport_x = 0.5f;
            viewport_y = 0.0f;
            viewport_height = 1.0f;
            far_z = viewport_height;
            viewport_width = viewport_x;
            break;
        case VIEWS_THREE_WIDE_FIRST:
            viewport_x = 0.0f;
            viewport_y = 0.5f;
            far_z = 1.0f;
            viewport_height = viewport_y;
            viewport_width = viewport_y;
            break;
        case VIEWS_THREE_WIDE_SECOND:
            viewport_y = 0.0f;
            viewport_width = 1.0f;
            far_z = viewport_width;
            viewport_height = 0.5f;
            viewport_x = viewport_y;
            break;
        case VIEWS_THREE_WIDE_THIRD:
        case VIEWS_THREE_AND_LIVE:
        case VIEWS_THREE:
        case VIEWS_FOUR:
            viewport_x = 0.5f;
            viewport_y = 0.0f;
            far_z = 1.0f;
            viewport_height = viewport_x;
            viewport_width = viewport_x;
            break;
        case VIEWS_LIVE_AND_INSET:
            viewport_y = 0.75f;
            viewport_height = 0.22f;
            viewport_width = viewport_height;
            far_z = 0.2f;
            viewport_x = viewport_y;
            break;
        default:
            OSReport("loop: %d, mode: %d\n", view, camera_manager->mode);
            OSPanic("camera.c", 0x28E, "camera mode is wrong. by teramoto");
            break;
        }
        near_z = 0.0f;
        break;
    case 2:
        switch (camera_manager->mode) {
        case VIEWS_THREE_WIDE_FIRST:
        case VIEWS_THREE_WIDE_SECOND:
            viewport_y = 0.5f;
            viewport_x = viewport_y;
            viewport_height = viewport_y;
            viewport_width = viewport_y;
            break;
        case VIEWS_THREE_WIDE_THIRD:
            viewport_x = 0.0f;
            viewport_y = 0.5f;
            viewport_width = 1.0f;
            viewport_height = viewport_y;
            break;
        case VIEWS_THREE_AND_LIVE:
        case VIEWS_THREE:
        case VIEWS_FOUR:
            viewport_x = 0.0f;
            viewport_y = 0.5f;
            viewport_height = viewport_y;
            viewport_width = viewport_y;
            break;
        default:
            OSReport("loop: %d, mode: %d\n", view, camera_manager->mode);
            OSPanic("camera.c", 0x2B1, "camera mode is wrong. by teramoto ");
            break;
        }
        near_z = 0.0f;
        far_z = 1.0f;
        break;
    case 3:
        switch (camera_manager->mode) {
        case VIEWS_THREE_AND_LIVE:
        case VIEWS_FOUR:
            viewport_y = 0.5f;
            viewport_x = viewport_y;
            viewport_height = viewport_y;
            viewport_width = viewport_y;
            break;
        default:
            OSReport("loop: %d, mode: %d\n", view, camera_manager->mode);
            OSPanic("camera.c", 0x2C6, "caemra mode is wrong. by teramoto");
            break;
        }
        near_z = 0.0f;
        far_z = 1.0f;
        break;
    }
    if (camera_manager->mode == VIEWS_ONE || camera_manager->mode == VIEWS_LIVE) {
        camera_set_viewport_scale_x(camera_manager, view, 1.0f);
        camera_set_viewport_scale_y(camera_manager, view, 1.0f);
        GXSetViewport(0.0f, 0.0f, fb_width, fb_height, 0.0f, 1.0f);
        gx_cache_set_scissor(0, 0, fb_width, fb_height);
    } else {
        viewport_x *= fb_width;
        viewport_y *= fb_height;
        camera_set_viewport_scale_x(camera_manager, view, viewport_width);
        viewport_width *= fb_width;
        camera_set_viewport_scale_y(camera_manager, view, viewport_height);
        viewport_height *= fb_height;
        GXSetViewport(viewport_x, viewport_y, viewport_width, viewport_height, near_z, far_z);
        gx_cache_set_scissor(viewport_x, viewport_y, viewport_width, viewport_height);
    }
    if ((view == 0 && (camera_manager->mode == VIEWS_LIVE || (u8)(camera_manager->mode - VIEWS_LIVE) <= 1)) ||
        (view == 3 && camera_manager->mode == VIEWS_THREE_AND_LIVE)) {
        LiveCamera *lc = live_camera;
        view_pers = lc->pers;
        cam_old_mtx = lc->cam_old_mtx;
        view_asp = lc->asp;
        cam_mtx = lc->cam_mtx;
        cam_pos = &lc->pos.x;
        frustum = &lc->frustum;
    } else if (view == 1 && camera_manager->mode == VIEWS_LIVE_AND_INSET) {
        camera = game_camera_entries;
        view_pers = camera->pers;
        cam_old_mtx = camera->cam_old_mtx;
        view_asp = camera->asp;
        cam_mtx = camera->cam_mtx;
        cam_pos = &camera->pos.x;
        frustum = &camera->frustum;
    } else {
        camera = &game_camera_entries[view];
        view_pers = camera->pers;
        cam_old_mtx = camera->cam_old_mtx;
        view_asp = camera->asp;
        cam_mtx = camera->cam_mtx;
        cam_pos = &camera->pos.x;
        frustum = &camera->frustum;
    }
    if (mathutil_vec_is_nan_or_inf(cam_pos) != 0 || mathutil_mtx_is_nan_or_inf(cam_mtx) != 0 ||
        float_is_nonfinite(view_pers) ||
        float_is_nonfinite(view_asp)) {
        OSReport("camera.c: NaN check error!\n");
        OSReport("  mode: %2d\n", camera_manager->mode);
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
    if (screen_is_wide() != 0) {
        switch (camera_wide_pers_level) {
        case 0: break;
        case 1: view_pers *= 0.8660254f; break;
        case 2: view_pers *= 0.75f; break;
        }
    }
    set_perspective(view_pers, view_asp, near_clip, 90000.0f);
    camera_update_car_sounds();
}

void camera_reset_viewport(s32 index) {
    f32 width;
    f32 height;
    s8 mode = camera_manager->mode;

    if (mode == VIEWS_FIX || (camera_manager->flags & CAMERA_MANAGER_FREE) || mode == VIEWS_ONE || mode == VIEWS_LIVE) {
        return;
    }
    width = screen_get_fb_width();
    height = screen_get_xfb_height();
    GXSetViewport(0.0f, 0.0f, width, height, 0.0f, 1.0f);
    gx_cache_set_scissor(0, 0, width, height);
}

void CameraExec(void *context) {
    live_camera_change_car(live_camera);
    live_camera_change_mode(live_camera);
    live_camera_update_bgm_select();
}

 // Update the camera using the active camera object.
void CameraDisp(void *context) {
    live_camera_draw_hud(live_camera);
}

// Free the live camera, the game cameras and the manager.
void camera_manager_destroy(void) {
    alloc_free_to_heap(__OSCurrHeap, live_camera, "camera.c", 0x396);
    alloc_free_to_heap(__OSCurrHeap, game_camera_entries, "camera.c", 0x397);
    alloc_free_to_heap(__OSCurrHeap, camera_manager, "camera.c", 0x398);
    live_camera = 0;
    game_camera_entries = 0;
    camera_manager = 0;
}

// Return the camera state byte, or -1 when no camera state is active.
s8 camera_get_mode(void) {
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
    } else if ((camera->flags & CAMERA_MANAGER_FREE) != 0) {
        status = 0;
    } else {
        status = camera->current_view;
    }

    return camera_get_view_kind(status);
}

s32 camera_get_view_kind(s32 value) {
    CameraManager *camera = camera_manager;
    s8 mode;

    if (camera == 0) {
        return -1;
    }
    if ((camera->flags & CAMERA_MANAGER_FREE) != 0) {
        return 0;
    }

    mode = camera->mode;
    switch (mode) {
    case VIEWS_LIVE:
        return 2;
    case VIEWS_LIVE_AND_INSET:
        return (value == 0) + 1;
    case VIEWS_THREE_AND_LIVE:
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

s32 camera_is_free_active(void) {
    // Reports the active camera object's top-bit flag, or zero when no object is active.
    if (camera_manager != 0) {
        return camera_manager->flags & CAMERA_MANAGER_FREE;
    }

    return 0;
}

// Dispatches to the camera update routine selected by the returned camera state.
void free_camera_update(void) {
    CameraState *state = free_camera_get();

    if (((state->flags >> 30) & 1) != 0) {
        free_camera_update_on_line();
    } else {
        free_camera_update_by_pad();
    }
}

// Updates the camera state through the active or standard camera path.
void camera_setup_view_mtx(CameraState *state) {
    if ((state->flags >> 30) & 1) {
        mathutil_mtxA_from_mtx(free_camera_get_view_mtx());
    } else {
        mathutil_mtxA_from_view_look_at_roll(&state->pos, &state->at, state->roll);
    }

    mathutil_mtxA_to_mtxB();
}

s32 camera_is_sphere_visible(void *sphere_pos, f32 radius) {
    Vec3 v;
    Frustum *a;
    u32 i;
    f32(*sel)[4];
    s32 ret = 0;

    if (camera_manager == 0) {
        return 0;
    }
    if (sphere_pos == 0) {
        sphere_pos = &v;
        psvec_set(&v, mathutilData->mtxA[2][3], mathutilData->mtxA[1][3], mathutilData->mtxA[0][3]);
    }
    frustum_save();
    mathutil_mtxA_push();
    for (i = 0; i < camera_manager->view_count; i++) {
        if ((i == 0 && (camera_manager->mode == VIEWS_LIVE || camera_manager->mode == VIEWS_LIVE_AND_INSET)) ||
            (i == 3 && camera_manager->mode == VIEWS_THREE_AND_LIVE)) {
            sel = live_camera->cam_mtx;
            a = &live_camera->frustum;
        } else if (i == 1 && camera_manager->mode == VIEWS_LIVE_AND_INSET) {
            sel = game_camera_entries->cam_mtx;
            a = &game_camera_entries->frustum;
        } else {
            sel = game_camera_entries[i].cam_mtx;
            a = &game_camera_entries[i].frustum;
        }
        frustum_set(a);
        mathutil_mtxA_from_mtx(sel);
        if (test_sphere_in_frustum(sphere_pos, radius) != 0) {
            ret = 1;
            break;
        }
    }
    mathutil_mtxA_pop();
    frustum_restore();
    return ret;
}

void camera_get_view_pos(u8 index, Vec3 *output) {
    GameCamera *entries;
    s8 mode;

    if (camera_manager == 0) {
        return;
    }

    mode = camera_manager->mode;

    switch (mode) {
    case VIEWS_LIVE:
    case VIEWS_LIVE_AND_INSET:
        *output = live_camera->pos;
        return;
    default:
        entries = game_camera_entries;
        *output = entries[index].pos;
        return;
    }
}

void camera_get_view_prev_pos(u8 index, Vec3 *output) {
    GameCamera *entries;
    s8 mode;

    if (camera_manager == 0) {
        return;
    }

    mode = camera_manager->mode;

    switch (mode) {
    case VIEWS_LIVE:
    case VIEWS_LIVE_AND_INSET:
        *output = live_camera->prev_pos;
        return;
    default:
        entries = game_camera_entries;
        *output = entries[index].prev_pos;
        return;
    }
}

void camera_get_view_interest(u8 index, Vec3 *output) {
    GameCamera *entries;
    s8 mode;

    if (camera_manager == 0) {
        return;
    }

    mode = camera_manager->mode;

    switch (mode) {
    case VIEWS_LIVE:
    case VIEWS_LIVE_AND_INSET:
        *output = live_camera->intr;
        return;
    default:
        entries = game_camera_entries;
        *output = entries[index].intr;
        return;
    }
}

void camera_get_view_up(u8 index, Vec3 *output) {
    GameCamera *entries;
    s8 mode;

    if (camera_manager == 0) {
        return;
    }

    mode = camera_manager->mode;

    switch (mode) {
    case VIEWS_LIVE:
    case VIEWS_LIVE_AND_INSET:
        *output = live_camera->up_vec;
        return;
    default:
        entries = game_camera_entries;
        *output = entries[index].up_vec;
        return;
    }
}

void camera_get_view_follow_mtx(u8 value, void *output) {

    if (camera_manager != 0) {
        switch (camera_manager->mode) {
        case VIEWS_LIVE:
        case VIEWS_LIVE_AND_INSET:
            mathutil_mtx_copy(live_camera->follow_mtx, output);
            break;
        default:
            mathutil_mtx_copy(game_camera_entries[value].mtx, output);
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
    if (state->mode == VIEWS_THREE_AND_LIVE) {
        if (camera_get_current_view() == 3) {
            return live_camera->car_index;
        }
    }

    return -1;
}

/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */

s16 camera_get_view_car(s32 index) {
    CameraManager * state;

state = camera_manager;

if (state == 0) {
    return -1;
}

if ((state->flags & CAMERA_MANAGER_FREE) != 0) {
    return -1;
}

switch ((s8)(u8)state->mode) {
case 9:
case 10:
    return live_camera->car_index;
case 11:
    return -1;
default:
    return game_camera_entries[index].car_index;
}
}

static inline void camera_step_view_car(u32 buttons, GameCamera *entries) {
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
    if (state->mode != VIEWS_ONE) {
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
    } else if ((state->flags & CAMERA_MANAGER_FREE) != 0) {
        value = 0;
    } else {
        value = state->current_view;
    }

    return camera_get_view_flags(value);
}

u32 camera_get_view_flags(u32 index) {

    CameraManager *obj;
    s8 mode;

    obj = camera_manager;

    if (obj == 0) {
        OSPanic("camera.c", 0x546, "CMN is NULL in camera.c");
        return 0;
    }

    if (obj->flags & CAMERA_MANAGER_FREE) {
        return free_camera_get()->flags;
    }

    mode = obj->mode;

    switch (mode) {
case VIEWS_LIVE: case VIEWS_LIVE_AND_INSET: {
        return live_camera->flags;

} break;
default: {

        return game_camera_entries[index].flags;

} break;
}
}

void camera_set_view_cut(u8 index) {

    s8 mode;

    mathutil_mtx_copy(av_system_mathutil_data->mtxB, game_scene_work->prev_view_mtx);
    if (camera_manager == 0) {
        OSPanic("camera.c", 0x564, "CMN is NULL in camera.c");
    }
    if ((camera_manager->flags & CAMERA_MANAGER_FREE) != 0) {
        free_camera_get()->flags |= CAMERA_CUT;
    }
    mode = camera_manager->mode;
    switch (mode) {
    case VIEWS_LIVE:
    case VIEWS_LIVE_AND_INSET:
        live_camera->flags |= CAMERA_CUT;
        break;
    default: {
        /* The entry's flag byte takes the low byte of the bit-31 flag (0): retail keeps the
         * byte read/modify/write with a zero `ori`. */
        game_camera_entries[index].flags |= CAMERA_CUT;
        break;
    }
    }
}

s32 camera_is_view_driving(u8 index) {
    CameraManager *state = camera_manager;

    if (state == 0) {
        return 0;
    }
    if ((state->flags & CAMERA_MANAGER_FREE) != 0) {
        return 0;
    }

    switch (state->mode) {
    case VIEWS_LIVE:
    case VIEWS_LIVE_AND_INSET:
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
    if ((state->flags & CAMERA_MANAGER_FREE) != 0) {
        return 0;
    }
    return state->mode == VIEWS_FIX;
}

s32 camera_is_live_course_shot(void) {
    CameraManager *state = camera_manager;
    if (state == 0) {
        return 0;
    }
    if ((state->flags & CAMERA_MANAGER_FREE) != 0) {
        return 0;
    }

    switch (state->mode) {
    case VIEWS_LIVE:
    case VIEWS_LIVE_AND_INSET:
        if (live_camera->shot == LIVE_SHOT_COURSE) {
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
    if ((state->flags & CAMERA_MANAGER_FREE) != 0) {
        return 0;
    }

    switch (state->mode) {
    case VIEWS_LIVE:
    case VIEWS_LIVE_AND_INSET:
        if (live_camera->shot == LIVE_SHOT_STAGE) {
            return 1;
        }
        return 0;
    }

    return 0;
}

s32 camera_is_car_viewed(u8 car_index) {
    CameraManager *obj;
    u32 i;
    u32 value;

    obj = camera_manager;
    if (obj == 0) {
        return 0;
    }

    for (i = 0; i < obj->view_count; i++) {
        if ((i == 0 && (obj->mode == VIEWS_LIVE || obj->mode == VIEWS_LIVE_AND_INSET)) || (i == 3 && obj->mode == VIEWS_THREE_AND_LIVE)) {
            value = live_camera->car_index;
        } else if (i == 1 && obj->mode == VIEWS_LIVE_AND_INSET) {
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
                sound_send_track_command(index, SND_TRACK_PROGRAM, 8);
                camera_preset0_track_on = 1;
            }
        } else if (game_camera_entries[index].view_preset == 0 &&
            camera_preset0_track_on != 0) {
            sound_send_track_command(index, SND_TRACK_PROGRAM,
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
    if (!(camera_manager != 0 && car_count != 0 && (sound_fade_flags & SOUND_FADE_EFFECTS_OUT) == 0
        && game_is_sound_enabled() != 0 && fade_is_active() == 0 && sound_car_sounds_enabled != 0
        && sound_scene_is_active != 0)) {
        return;
    } else {
        switch (game_get_submode()) {
            case SMD_GAME_COURSE_INTRO:
                return;
            default:
                break;
        }
        status = camera_manager->mode;
        switch (status) {
        case 0: case 1: case 2: case 3: case 4:
        case 5: case 6: case 7: case 8: case 10:
            camera_mix_car_sounds(&game_camera_entries[camera_index].pos, car_count, 4);
            break;
        case 9:
            camera_mix_car_sounds(&live_camera->pos, car_count, 4);
            break;
        }
    }
}

f32 camera_car_sound_gains[8] = { 1.0f, 1.0f, 0.8f, 0.7f, 0.4f, 0.3f, 0.2f, 0.1f };

/* Gives the sound slots to the `max` machines nearest to the listener and sets volume, pan, pitch and event sounds
 * for each. */
void camera_mix_car_sounds(Vec3 *pos, u8 count, u8 max) {
    s8 slot;
    s32 view_car;
    u32 view;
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
    s8 drawn_order;
#endif
    s8 done;
    u8 gain;
    u32 n;
    s32 found;
    s32 old_slot;

    CarProgress *target;
    s8 pan;
    s8 span;
    s8 doppler_coarse;
    s8 doppler_fine;
    u8 se_volume;

    Vec3 car_pos;
    RaceState info;

    mode = game_get_submode();
    if (mode == SMD_GAME_COURSE_VIEW) {
        return;
    }

    view_car = camera_get_current_view_car();
    for (old_slot = 0; old_slot < 4; old_slot++) {
        prev[old_slot] = sound_car_slots[old_slot].id;
    }
    numCams = camera_get_view_count();
    view = camera_manager->current_view;
    if (max > count) {
        max = count;
    }

    for (i = 0; i < count; i++) {
        sound_cars_by_distance[i] = i;
        car_get_pos(i, &car_pos);
        sound_car_dists_sq[i] = vec3_distance_sq(&car_pos, pos);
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
            if (view == 1) {
                others = 1;
                slot = 3;
            } else {
                others = 0;
                slot = 0;
            }
        } else {
            others = 1;
            slot = view + 2;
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
        if (view_car == sound_cars_by_distance[j]) {
            flags = car_get_flags(view_car);
            level = sound_calc_car_volume_and_pan(view_car, &pan, &span, &se_volume);
            speed = car_get_engine_speed(view_car);
            if (mode == SMD_GAME_RACE_START && game_is_rolling_start() == 0) {
                if (numCams == 1) {
                    speed *= 5.0f;
                } else if (numCams == 2) {
                    speed *= 2.5f;
                } else if (numCams == 3) {
                    speed *= 1.25f;
                }
            }
            speed *= 16.933332f;
            engine_pitch = __OSf32tou8(clampf(speed, 1.0f, 127.0f));

            if (sound_cars_by_distance[j] != sound_car_slots[view].id) {
                sound_car_slots[view].id = sound_cars_by_distance[j];
                sound_car_slots[view].flags |= SOUND_SLOT_NEW_CAR | SOUND_SLOT_GLIDE_PITCH;
            } else {
                sound_car_slots[view].flags &= ~SOUND_SLOT_NEW_CAR;
            }
            sound_car_slots[view].dist_sq = sound_car_dists_sq[sound_cars_by_distance[j]];
            sound_car_slots[view].se_volume = se_volume;
            sound_car_slots[view].pan = pan;
            sound_car_slots[view].span = span;
            sound_car_slots[view].volume = level;
            if (sound_car_slots[view].flags & SOUND_SLOT_GLIDE_PITCH) {
                u8 now = sound_car_slots[view].engine_pitch;
                u8 pitch_change = now - engine_pitch;
                if (PPC_ABS(pitch_change) > 4) {
                    if (pitch_change > 0) {
                        sound_car_slots[view].engine_pitch = now + 4;
                    } else {
                        sound_car_slots[view].engine_pitch = now - 4;
                    }
                }
            } else {
                sound_car_slots[view].flags &= ~SOUND_SLOT_GLIDE_PITCH;
                sound_car_slots[view].engine_pitch = engine_pitch;
            }

            sound_calc_car_doppler_pitch(view, engine_pitch, view, &doppler_coarse, &doppler_fine);
            if (se_volume != 0) {
                SndSendControlChange(1, 0x10, SND_CONTROL_VOLUME_NEXT, se_volume);
                SndSendControlChange(1, 0x10, SND_CONTROL_PAN_NEXT, pan);
            }
            sound_update_car_air_and_drift_sounds(view_car, flags, view, level);
            sound_play_car_event_se(view_car, view);
            sound_play_car_engine_start_se(view_car);

            if (level != 0) {
                slotA = 0;
                slotB = 0;
                if (flags & (BODY_ENERGY_OUT | BODY_OUT_OF_COURSE)) {
                    sound_send_track_command(view, SND_TRACK_VOLUME, 0);
                    sound_send_track_command(view, SND_TRACK_PLAY, 0);
                } else {
                    sound_send_track_command(view, SND_TRACK_VOLUME, level);
                    sound_send_track_command(view, SND_TRACK_PAN, pan);
                    sound_send_track_command(view, SND_TRACK_PLAY, engine_pitch);
                }
                for (k = 0; k < numCams; k++) {
                    if (sound_car_slots[k].id != 0xff && !(car_get_flags(sound_car_slots[k].id) & BODY_ENERGY_OUT) &&
                        ((car_get_surface_flags(sound_car_slots[k].id) >> 29) & 1)) {
                        slotA = k;
                        break;
                    }
                }
                for (k = 0; k < numCams; k++) {
                    if (sound_car_slots[k].id != 0xff && !(car_get_flags(sound_car_slots[k].id) & BODY_ENERGY_OUT) &&
                        ((car_get_surface_flags(sound_car_slots[k].id) >> 25) & 1)) {
                        slotB = k;
                        break;
                    }
                }
                if (slotA == view) {
                    if (((car_get_surface_flags(view_car) / SURFACE_DIRT) & 1) && !(flags & BODY_ENERGY_OUT)) {
                        sound_send_track_command(4, SND_TRACK_VOLUME, level);
                        sound_send_track_command(4, SND_TRACK_PLAY, engine_pitch);
#if VERSION == VERSION_JPN
                    } else if ((game_total_frame_count & 1) == 0) {
#else
                    } else if (((game_total_frame_count + 1) & 7) == 0) {
#endif
                        sound_send_track_command(4, SND_TRACK_PLAY, 0);
                    }
                }
                if (slotB == view) {
                    if (((car_get_surface_flags(view_car) / SURFACE_LAVA) & 1) && !(flags & BODY_ENERGY_OUT)) {
                        sound_send_track_command(5, SND_TRACK_VOLUME, level);
                        sound_send_track_command(5, SND_TRACK_PLAY, engine_pitch);
#if VERSION == VERSION_JPN
                    } else if (game_total_frame_count & 1) {
#else
                    } else if (((game_total_frame_count + 2) & 7) == 0) {
#endif
                        sound_send_track_command(5, SND_TRACK_PLAY, 0);
                    }
                }
                if (((car_get_surface_flags(view_car) / SURFACE_JUMP_PLATE) & 1) && car_get_speed(view_car) > 850.0f &&
                    !(sound_car_slots[view].flags & SOUND_SLOT_JUMP_PLATE)) {
                    sound_se_play(SE_JUMP_PLATE);
                    sound_car_slots[view].flags |= SOUND_SLOT_JUMP_PLATE;
                } else {
                    sound_car_slots[view].flags &= ~SOUND_SLOT_JUMP_PLATE;
                }
                switch (camera_manager->mode) {
                case VIEWS_LIVE:
                    sound_send_track_command(view, SND_TRACK_COARSE_PITCH, doppler_coarse);
                    sound_send_track_command(view, SND_TRACK_FINE_PITCH, doppler_fine);
                    break;
                default:
#if VERSION == VERSION_JPN
                    if ((game_total_frame_count & 7) == 0) {
                        sound_send_track_command(view, SND_TRACK_COARSE_PITCH, 0);
                        sound_send_track_command(view, SND_TRACK_FINE_PITCH, 0);
                    }
#else
                    if (((game_total_frame_count + 3) & 7) == 0) {
                        sound_send_track_command(view, SND_TRACK_COARSE_PITCH, 0);
                    }
                    if (((game_total_frame_count + 4) & 7) == 0) {
                        sound_send_track_command(view, SND_TRACK_FINE_PITCH, 0);
                    }
#endif
                    break;
                }
            }

            target = car_get_body(view_car)->progress;
            if (target != 0) {
                sound_play_reverse_and_lap_se(view_car, view, target);
                if (numCams < 2 && target != 0 && target != (CarProgress *)-1) {
                    if ((target->road.m_search & (ROAD_CAPSULE | ROAD_CYLINDER)) && !(target->road.m_search & ROAD_OUTSIDE)) {
                        f32 rate = target->road.road_flat_width;
                        u8 tone;
                        u8 pitch;

                        game_get_race_state(&info);
                        rate *= 0.033333335f;
                        tone = __OSf32tou8(rate);

                        pitch = tone + 0x39;
                        if (info.course_id == COURSE_LONG_PIPE) {
                            pitch = tone + 0x32;
                        }
                        SndSendControlChange(1, 0x10, SND_CONTROL_AUX_A_NEXT, 0x3d);
                        sound_send_track_command(0, SND_TRACK_AUX_A, pitch);
                    } else {
#if VERSION == VERSION_JPN
                        if ((game_total_frame_count & 1) == 0) {
                            SndSendControlChange(1, 0x10, SND_CONTROL_AUX_A_NEXT, 0);
                            sound_send_track_command(0, SND_TRACK_AUX_A, 0);
                        }
#else
                        if (((game_total_frame_count + 5) & 7) == 0) {
                            SndSendControlChange(1, 0x10, SND_CONTROL_AUX_A_NEXT, 0);
                        }
                        if (((game_total_frame_count + 6) & 7) == 0) {
                            sound_send_track_command(0, SND_TRACK_AUX_A, 0);
                        }
#endif
                    }
                }
                sound_prev_car_laps[view] = target->lap;
            }
            sound_prev_car_flags[view] = flags;
        }
    }

#if VERSION == VERSION_JPN
    for (done = 0, n = 0; done < others; n++)
#else
    for (done = 0, drawn_order = 0, n = 0; done < others; n++, drawn_order++)
#endif
    {
        if (view_car == sound_cars_by_distance[n]) {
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
        speed *= 16.933332f;
        engine_pitch = __OSf32tou8(clampf(speed, 1.0f, 127.0f));

        if (sound_cars_by_distance[n] != sound_car_slots[view].id) {
            found = 0;
            for (old_slot = 0; old_slot < 4; old_slot++) {
                if (prev[old_slot] == sound_cars_by_distance[n]) {
                    found = 1;
                }
            }
            sound_car_slots[slot].id = sound_cars_by_distance[n];
            if (!found) {
                sound_car_slots[slot].flags |= SOUND_SLOT_NEW_CAR | SOUND_SLOT_GLIDE_PITCH;
                sound_car_slots[slot].engine_program = game_total_frame_count % 3 + 1;
                sound_send_track_command(slot, SND_TRACK_PROGRAM, sound_car_slots[slot].engine_program);
            } else {
                sound_car_slots[slot].flags &= ~SOUND_SLOT_NEW_CAR;
            }
        }
        sound_car_slots[slot].dist_sq = sound_car_dists_sq[sound_cars_by_distance[n]];
        sound_car_slots[slot].se_volume = se_volume;
        sound_car_slots[slot].pan = pan;
        sound_car_slots[slot].span = span;
        sound_car_slots[slot].volume = gain;
        if (sound_car_slots[slot].flags & SOUND_SLOT_GLIDE_PITCH) {
            u8 now = sound_car_slots[slot].engine_pitch;
            u8 pitch_change = now - engine_pitch;
            if (PPC_ABS(pitch_change) > 4) {
                if (pitch_change > 0) {
                    sound_car_slots[slot].engine_pitch = now + 4;
                } else {
                    sound_car_slots[slot].engine_pitch = now - 4;
                }
            } else {
                sound_car_slots[slot].flags &= ~SOUND_SLOT_GLIDE_PITCH;
            }
        } else {
            sound_car_slots[slot].engine_pitch = engine_pitch;
        }

        sound_calc_car_doppler_pitch(slot, engine_pitch, view, &doppler_coarse, &doppler_fine);
        if (se_volume != 0) {
            SndSendControlChange(1, 0x10, SND_CONTROL_VOLUME_NEXT, se_volume);
            SndSendControlChange(1, 0x10, SND_CONTROL_PAN_NEXT, pan);
        }
        sound_play_car_event_se(sound_cars_by_distance[n], slot);
        sound_play_car_engine_start_se(sound_cars_by_distance[n]);
        flags = car_get_flags(sound_cars_by_distance[n]);
        if (gain != 0 && !(flags & (BODY_ENERGY_OUT | BODY_OUT_OF_COURSE))) {
#if VERSION != VERSION_JPN
            if (((game_total_frame_count + drawn_order) & 3) == 0)
#endif
            {
                sound_send_track_command(slot, SND_TRACK_VOLUME, gain);
                sound_send_track_command(slot, SND_TRACK_PAN, pan);
                sound_send_track_command(slot, SND_TRACK_COARSE_PITCH, doppler_coarse);
                sound_send_track_command(slot, SND_TRACK_FINE_PITCH, doppler_fine);
                sound_send_track_command(slot, SND_TRACK_PLAY, engine_pitch);
            }
            if (((car_get_surface_flags(sound_cars_by_distance[n]) >> 26) & 1) && car_get_speed(sound_cars_by_distance[n]) > 850.0f &&
                !(sound_car_slots[slot].flags & SOUND_SLOT_JUMP_PLATE)) {
                sound_se_play(SE_JUMP_PLATE);
                sound_car_slots[slot].flags |= SOUND_SLOT_JUMP_PLATE;
            } else {
                sound_car_slots[slot].flags &= ~SOUND_SLOT_JUMP_PLATE;
            }
        } else if (sound_car_slots[slot].id != 0xff) {
            sound_send_track_command(slot, SND_TRACK_PLAY, 0);
            sound_send_track_command(slot, SND_TRACK_VOLUME, 0);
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
        s8 index = car_get_camera_slot(i);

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
        camera_manager->mode = VIEWS_ONE;
        break;
    case 2:
        switch (camera_manager->split_type_2p) {
        case 0:
            camera_manager->mode = VIEWS_TWO_STACKED;
            break;
        case 1:
            camera_manager->mode = VIEWS_TWO_SIDE_BY_SIDE;
            break;
        }
        break;
    case 3:
        switch (camera_manager->layout_3p) {
        case 0:
            camera_manager->mode = VIEWS_THREE_WIDE_FIRST;
            break;
        case 1:
            camera_manager->mode = VIEWS_THREE_WIDE_SECOND;
            break;
        case 2:
            camera_manager->mode = VIEWS_THREE_WIDE_THIRD;
            break;
        case 3:
            camera_manager->mode = VIEWS_THREE_AND_LIVE;
            break;
        case 4:
            camera_manager->mode = VIEWS_THREE_AND_LIVE;
            break;
        }
        break;
    case 4:
        camera_manager->mode = VIEWS_FOUR;
        break;
    }
}

void camera_setup_live_views(s8 type) {
    s32 i;

    camera_live_car_count = car_get_count();
    live_camera->car_index = -1;
    for (i = 0; i < camera_live_car_count; i++) {
        if (car_get_camera_slot(i) == 0) {
            live_camera->car_index = i;
            break;
        }
    }
    if (live_camera->shot_changed != 0) {
        live_camera->flags |= LIVE_CAMERA_SHOT_CHANGED;
    }
    if (type == CAMERA_TYPE_LIVE) {
        camera_manager->mode = VIEWS_LIVE;
    } else if (type == CAMERA_TYPE_LIVE_AND_INSET) {
        camera_manager->mode = VIEWS_LIVE_AND_INSET;
        game_camera_entries->car_index = live_camera->car_index;
    } else if (type == CAMERA_TYPE_LIVE_4) {
        camera_manager->mode = VIEWS_LIVE;
    }
}

void camera_setup_fix_view(s8 type) {
    camera_manager->mode = VIEWS_FIX;
    camera_fix_view_pose = &fix_camera_pose;
    fix_camera_init(camera_fix_view_pose, get_aspect_ratio());
    event_set_manager(camera_manager->exec_event_manager);
    add_exec_event(camera_manager, event_set("FixCameraExec", FixCameraExec, camera_fix_view_pose, 0x14));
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
    } else if ((obj->flags & CAMERA_MANAGER_FREE) != 0) {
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
    if ((obj->flags & CAMERA_MANAGER_FREE) != 0) {
        *scale_x = 1.0f;
        *scale_y = 1.0f;
        return 1;
    }
    *scale_x = obj->viewport_scale[view].x;
    *scale_y = (*pp)->viewport_scale[view].y;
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
    state->shake_vel[0] += delta[0];
    state->shake_vel[1] += delta[1];
    state->shake_vel[2] += delta[2];

    if (duration < 0 || state->shake_timer < 0) {
        state->shake_timer = -1;
    } else if (state->shake_timer < duration) {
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
    state->shake_offset[0] = value;
    state->shake_offset[1] = value;
    state->shake_offset[2] = value;
    state->shake_vel[0] = value;
    state->shake_vel[1] = value;
    state->shake_vel[2] = value;
    state->shake_intr_offset[0] = value;
    state->shake_intr_offset[1] = value;
    state->shake_intr_offset[2] = value;
    state->shake_intr_offset[0] = value;
    state->shake_intr_offset[1] = value;
    state->shake_intr_offset[2] = value;
}

// Updates the selected camera state with a movement delta and tracks its highest value.
void game_camera_set_shake(s16 index, s16 car_index, s32 duration, f32 *delta) {
    GameCamera *camera;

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
    camera->shake_vel[0] += delta[0];
    camera->shake_vel[1] += delta[1];
    camera->shake_vel[2] += delta[2];
    camera->shake_intr_vel[0] += delta[2];
    camera->shake_intr_vel[1] += delta[1];
    camera->shake_intr_vel[2] += delta[0];

    if (duration < 0 || camera->shake_timer < 0) {
        camera->shake_timer = -1;
    } else if (camera->shake_timer < duration) {
        camera->shake_timer = duration;
    }
}

void game_camera_stop_shake(s16 index) {
    GameCamera *camera;
    f32 value;

    if (index >= 0) {
        if (game_camera_entries + index == 0) {
            OSPanic("camera.c", VERSION_SELECT(0x8f8, 0x8f8, 0x8f2), "game_camera is NULL at set shake.\n");
        }
        camera = game_camera_entries + index;
        value = 0.0f;
        camera->shake_active = 0;
        camera->shake_timer = 0;
        camera->shake_offset[0] = value;
        camera->shake_offset[1] = value;
        camera->shake_offset[2] = value;
        camera->shake_vel[0] = value;
        camera->shake_vel[1] = value;
        camera->shake_vel[2] = value;
        camera->shake_intr_offset[0] = value;
        camera->shake_intr_offset[1] = value;
        camera->shake_intr_offset[2] = value;
        camera->shake_intr_offset[0] = value;
        camera->shake_intr_offset[1] = value;
        camera->shake_intr_offset[2] = value;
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
GameCamera *game_camera_get(void) {
    return game_camera_entries;
}
