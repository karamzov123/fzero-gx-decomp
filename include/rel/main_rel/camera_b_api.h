#ifndef REL_MAIN_REL_CAMERA_B_API_H
#define REL_MAIN_REL_CAMERA_B_API_H

#include "types.h"
#include "game/game_camera.h"

/* rel/main_rel/camera_b.c */
void camera_reset_view(GameCamera *cam, f32 asp);
void GameCameraExec(GameCamera *cam);

#endif
