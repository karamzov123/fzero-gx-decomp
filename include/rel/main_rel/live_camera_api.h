#ifndef REL_MAIN_REL_LIVE_CAMERA_API_H
#define REL_MAIN_REL_LIVE_CAMERA_API_H

#include "types.h"
#include "game/game_camera.h"

/* rel/main_rel/live_camera.c */
void live_camera_change_car(LiveCamera *camera);
void live_camera_change_mode(LiveCamera *state);
void live_camera_init_bgm_select(void);
void live_camera_update_bgm_select(void);
void live_camera_init(LiveCamera *camera, s32 car_index, u32 use_table, f32 asp);
void live_camera_init_shot(LiveCamera *context);
void LiveCameraExec(LiveCamera *camera, f32 unused_value);
void live_camera_draw_hud(LiveCamera *hud);
void live_camera_load_data(void);
void live_camera_free_data(void);
u32 live_camera_get_table_duration(void);
void live_camera_preload_data(s32 course_id);
u8 live_camera_get_course_record_kind(void);

#endif
