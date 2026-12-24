#ifndef GAME_MAIN_REL_LIVE_CAMERA_TYPES_H
#define GAME_MAIN_REL_LIVE_CAMERA_TYPES_H

// Types (and the externs that name them) of live_camera.c, hoisted out of its prologue so that
// a block can compile standalone and under the prologue. Hand-owned (librarian).

#include "types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/live_camera.h"
#include "psvec.h"
#include "dolphin/hw_regs.h"

struct LiveCameraUnusedRodataView {
    f32 unused_float_00;
    u8 pad_4[0x10];
    f32 unused_float_14;
    u8 pad_18[0x4];
    f32 unused_float_1C;
    f32 unused_float_20;
    f32 unused_float_24;
};

#include "game/main_rel/adxt_stop_types.h"

#include "game/vec3.h"

typedef struct {
    u32 flags;
    s32 id;
    u32 addr;
    u32 size;
} LiveCamLoadSlot;

typedef struct {
    u32 kind;
    u8 pad_4[0x48];
    LiveCamLoadSlot entry;
} LiveCamLoadHandle;

typedef struct {
    u8 mode;
    u8 pad_1;
    s16 shot;
    s16 shot_preset;
    s16 car_index;
    u16 selected_car_index;
    u8 pad_A[0x2];
    u32 flags;
    u16 table_index;
    s16 next_shot;
    s16 next_shot_preset;
    u8 pad_16[0x2];
    u32 shot_changed;
    u8 pad_1C[0x48];
    u16 timer;
} LiveCamCourseState;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} LiveCamColiVec;

typedef struct {
    f32 m[3][4];
} LiveCamMtx;

extern void sound_bgm_play(AdxtStopHandle *, u32);
extern int load_open(char *, LiveCamLoadHandle *);
extern u32 load_get_size(LiveCamLoadHandle *);
extern void load_read(LiveCamLoadHandle *, void *, u32, u32);
extern void load_close(LiveCamLoadHandle *);
extern void live_camera_init_course_shot(LiveCamCourseState *);
extern void car_get_pos(int, Vec3 *);
/* returns a status in r3 (effect_update_car_break_ptcl tests it; stcoli.c callers store it) */
extern int coli_sweep_course(void *, LiveCamColiVec *, void *, void *, u32, void *, u32, void *, void *, void *);
extern void mathutil_mtxA_rigid_inv_tf_vec(void *, Vec3 *);

#endif  // GAME_MAIN_REL_LIVE_CAMERA_TYPES_H
