#ifndef REL_MAIN_REL_CAMERA_C_API_H
#define REL_MAIN_REL_CAMERA_C_API_H

#include "game/camera_ease.h"
#include "types.h"
#include "game/mtx34.h"
#include "game/game_camera.h"
#include "game/vec3.h"

/* rel/main_rel/camera_c.c */
void free_camera_init(Vec3 *pos, Vec3 *at, s16 roll, f32 pers);
void free_camera_set_view(Vec3 *pos, Vec3 *at, s16 roll);
void free_camera_set_marker_look(f32 alpha, f32 scale);
void free_camera_update_by_pad(void);
void free_camera_update_on_line(void);
CameraState *free_camera_get(void);
MtxPtr free_camera_get_view_mtx(void);
int free_camera_is_editor_open(void);
void free_camera_enable_control(void);
void free_camera_disable_control(void);

extern u8 free_camera_editor_open;
extern CamEase free_camera_ease;

#endif
