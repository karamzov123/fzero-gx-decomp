#include "types.h"
#include "dol/mathutil.h"
#include "dolphin/types.h"

/* View frustum (retail TU between ord_tbl.c and objput.c; SMB1 has the same functions in its frustum.c).
 * frustum_set_camera builds the four side planes of the view frustum from the camera; test_sphere_in_frustum and test_scaled_sphere_in_frustum
 * test a sphere against them. */









/* The frustum state (0x84 bytes, saved and restored as a whole by frustum_get/frustum_set and objput.c). */











/* The game's shared work block; only the fields this TU uses are named. */






#include "game/scene_work.h"
extern s16 mathutil_atan(f32 x);
extern void mathutil_mtxA_rotate_x(s32 angle);
extern void mathutil_mtxA_rotate_y(s32 angle);
extern void mathutil_mtxA_rotate_z(s32 angle);
extern void mathutil_sin_cos(s16 angle, f32 *sincos);
extern void av_copy_memcpy_words(void *dst, void *src, u32 size);

/* The frustum saved by frustum_save. */
Frustum frustum_saved;

/* Sets the camera position, rotation and field of view and computes the frustum's side planes
 * (SMB1 func_80020AB8). */
void frustum_set_camera(FrustumVec *pos, FrustumAngles *rot, f32 fov, f32 aspect, f32 offsetX, f32 offsetY) {
    f32 tanHalf;
    s16 top, bottom, left, right;
    f32 sincos[2];

    game_scene_work->frustum.eye = *pos;
    game_scene_work->frustum.rot = *rot;
    game_scene_work->frustum.fov = fov;
    game_scene_work->frustum.aspect = aspect;
    game_scene_work->frustum.offsetX = offsetX;
    game_scene_work->frustum.offsetY = offsetY;

    if (0.0f == offsetY) {
        s32 t = (s16)(182.044449f * fov);
        top = -t / 2;
        bottom = t / 2;
    } else {
        tanHalf = mathutil_tan(182.044449f * (0.5f * fov));
        top = -mathutil_atan(tanHalf * (1.0 - offsetY));
        bottom = mathutil_atan(tanHalf * (1.0 + offsetY));
    }

    if (0.0f == offsetX) {
        s16 x = mathutil_atan(aspect * mathutil_tan(182.04444885253906 * (0.5 * fov)));
        s32 t = (s16)(x * 2);
        left = t / 2;
        right = -t / 2;
    } else {
        f32 s;
        if (0.0f == offsetY) {
            s = aspect * mathutil_tan(182.044449f * (0.5f * fov));
        } else {
            s = tanHalf * aspect;
        }
        left = mathutil_atan(s * (1.0 + offsetX));
        right = -mathutil_atan(s * (1.0 - offsetX));
    }

    mathutil_mtxA_from_translate(pos);
    mathutil_mtxA_rotate_y(rot->y);
    mathutil_mtxA_rotate_x(rot->x);
    mathutil_mtxA_rotate_z(rot->z);

    mathutil_sin_cos(left - 0x4000, sincos);
    game_scene_work->frustum.viewNormals[0].x = -sincos[0];
    game_scene_work->frustum.viewNormals[0].y = 0.0f;
    game_scene_work->frustum.viewNormals[0].z = -sincos[1];
    mathutil_mtxA_tf_vec(&game_scene_work->frustum.viewNormals[0], &game_scene_work->frustum.worldNormals[0]);

    mathutil_sin_cos(right + 0x4000, sincos);
    game_scene_work->frustum.viewNormals[1].x = -sincos[0];
    game_scene_work->frustum.viewNormals[1].y = 0.0f;
    game_scene_work->frustum.viewNormals[1].z = -sincos[1];
    mathutil_mtxA_tf_vec(&game_scene_work->frustum.viewNormals[1], &game_scene_work->frustum.worldNormals[1]);

    mathutil_sin_cos(top + 0x4000, sincos);
    game_scene_work->frustum.viewNormals[2].x = 0.0f;
    game_scene_work->frustum.viewNormals[2].y = -sincos[0];
    game_scene_work->frustum.viewNormals[2].z = -sincos[1];
    mathutil_mtxA_tf_vec(&game_scene_work->frustum.viewNormals[2], &game_scene_work->frustum.worldNormals[2]);

    mathutil_sin_cos(bottom - 0x4000, sincos);
    game_scene_work->frustum.viewNormals[3].x = 0.0f;
    game_scene_work->frustum.viewNormals[3].y = -sincos[0];
    game_scene_work->frustum.viewNormals[3].z = -sincos[1];
    mathutil_mtxA_tf_vec(&game_scene_work->frustum.viewNormals[3], &game_scene_work->frustum.worldNormals[3]);
}

/* Copies the frustum state out. */
void frustum_get(Frustum *out) {
    av_copy_memcpy_words(out, &game_scene_work->frustum, sizeof(Frustum));
}

/* Restores a frustum state saved by frustum_get. */
void frustum_set(Frustum *in) {
    av_copy_memcpy_words(&game_scene_work->frustum, in, sizeof(Frustum));
}

/* Returns whether a sphere (centre in world space) touches the frustum (SMB1 test_sphere_in_frustum). */
s32 test_sphere_in_frustum(FrustumVec *center, f32 radius) {
    FrustumVec v;
    f32 x, y, z;
    s32 i;
    FrustumVec *n;

    mathutil_mtxA_tf_point(center, &v);
    z = v.z;
    x = v.x;
    y = v.y;
    if (z > radius) {
        return 0;
    }
    radius = -radius;
    n = game_scene_work->frustum.viewNormals;
    for (i = 0; i < 4; i++) {
        f32 dx = x * n->x;
        f32 dy = y * n->y;
        f32 dz = z * n->z;
        if (dx + dy + dz < radius) {
            return 0;
        }
        n++;
    }
    return 1;
}

/* Same test with the radius scaled first; the view-space centre is kept in the work block
 * (SMB1 test_scaled_sphere_in_frustum). */
s32 test_scaled_sphere_in_frustum(FrustumVec *center, f32 radius, f32 scale) {
    f32 x, y, z;
    s32 i;
    FrustumVec *n;

    mathutil_mtxA_tf_point(center, &game_scene_work->scratchVec);
    radius = radius * scale;
    z = game_scene_work->scratchVec.z;
    if (z > radius) {
        return 0;
    }
    x = game_scene_work->scratchVec.x;
    y = game_scene_work->scratchVec.y;
    radius = -radius;
    n = game_scene_work->frustum.viewNormals;
    for (i = 0; i < 4; i++) {
        f32 dx = x * n->x;
        f32 dy = y * n->y;
        f32 dz = z * n->z;
        if (dx + dy + dz < radius) {
            return 0;
        }
        n++;
    }
    return 1;
}

/* Saves the frustum (objput.c pushes it around its draws). */
void frustum_save(void) {
    av_copy_memcpy_words(&frustum_saved, &game_scene_work->frustum, sizeof(Frustum));
}

/* Restores the frustum saved by frustum_save. */
void frustum_restore(void) {
    av_copy_memcpy_words(&game_scene_work->frustum, &frustum_saved, sizeof(Frustum));
}
