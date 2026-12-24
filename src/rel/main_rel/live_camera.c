/* Built with -fp_contract off (TU-wide build setting, MWCC's default; SMB1's game code from the same engine builds this way). */
#include "minmax.h"
#include "game/main_rel/car_types.h"
#include "game/mode.h"
#include "types.h"
#include "rel/main_rel/load_handle.h"
#include "rel/main_rel/load_api.h"
#include "rel/main_rel/bitmap_api.h"
#include "rel/main_rel/sound_se.h"
#include "dol/mathutil.h"
#include "msl/string.h"
#include "msl/stdio.h"
#include "dolphin/os/OSError.h"
#include "rel/main_rel/heap.h"
#include "ppc_intrinsics.h"
#include "rel/main_rel/globals.h"
#include "font.h"
#include "psvec.h"
#include "game/vec3.h"
#include "mathutil.h"
#include "mathutil_vec_distance_sq.h"
#include "mathutil_lc.h"
#include "mathutil_mtxA_set_translate.h"
#include "game/pad.h"
#include "version.h"
#include "game/rand.h"
#include "dol/avfile.h"
#include "font_color.h"
#include "rel/main_rel/screen.h"
#include "rel/main_rel/sound_api.h"
#include "rel/main_rel/driver_api.h"
#include "rel/main_rel/screen_effect_api.h"

/* types of live_camera.c and the objects of other TUs it reads (was rel/main_rel/live_camera.h) */

typedef struct {
    u32 flags;
    u32 pos_x;
    u32 pos_y;
    u32 pos_z;
    u32 intr_x;
    u32 intr_y;
    u32 intr_z;
    f32 pers;
    s16 roll;
} LiveCamFrameCopy;

typedef struct {
    u32 duration;  // 4 loads, 0 stores
    f32 rate;  // 4 loads, 0 stores
    LiveCamFrameCopy from;  // 0x8..0x2C
    u32 to_flags;  // 1 loads, 0 stores
    u32 to_pos_x;  // 1 loads, 0 stores
    u32 to_pos_y;  // 1 loads, 0 stores
    u32 to_pos_z;  // 1 loads, 0 stores
    u32 to_intr_x;  // 1 loads, 0 stores
    u32 to_intr_y;  // 1 loads, 0 stores
    u32 to_intr_z;  // 1 loads, 0 stores
    u32 to_pers;  // 1 loads, 0 stores
    u32 to_roll;  // 1 loads, 0 stores
    s16 ease_mode;  // 1 loads, 0 stores
    u8 pad_52[0x2];
} LiveCamTableEntry;

typedef struct {
    Vec3 pos;  // 0 loads, 0 stores
    Vec3 intr;  // 0 loads, 0 stores
    s16 roll;  // 1 loads, 0 stores
    u8 pad_1A[0x2];
    s32 use_model_mtx;  // 2 loads, 0 stores
} LiveCameraEntry;
extern LiveCameraEntry live_camera_mounted_shot_presets[20];

typedef struct LiveCameraSpot {
    Vec3 offset;
    s16 roll;
    u8 pad_E[2];
} LiveCameraSpot;
extern LiveCameraSpot live_camera_offset_shot_positions[6];

#include "game/race_result.h"

extern u8 sound_bgm_sequence_started;

#include "game/sound_streams.h"

typedef struct {
    Vec3 start_pos;  // 1 loads, 0 stores
    f32 end_pos_x;  // 1 loads, 0 stores
    f32 end_pos_y;  // 1 loads, 0 stores
    f32 end_pos_z;  // 1 loads, 0 stores
    f32 rate;  // 1 loads, 0 stores
    u8 pad_1C[0x4];
} LiveCameraPreset;
extern LiveCameraPreset live_camera_sweep_shot_presets[55];

extern u32 live_camera_rival_car;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} LiveCamColiVec;



typedef struct { f32 x, y, z; } V3;

typedef struct {
    u8 mode;
    u8 pad_1[0x3];
    s16 shot_preset;
    s16 car_index;
    u8 pad_8[0x4];
    u32 flags;
    u8 pad_10[0x4];
    s16 next_shot_preset;
    u8 pad_16[0x2];
    u32 shot_changed;
    Vec3 pos;
    u8 pad_28[0x24];
    Vec3 intr;
    f32 pers;
    s16 roll;
    u8 pad_5E[0x8];
    s16 hold_timer;
    u8 pad_68[0x8];
    Vec3 up_vec;
} LiveCamCourseInit;

typedef struct {
    f32 x, y, z;
} LcVec;

typedef struct {
    f32 x, y, z;
} LiveCamRivalVec;

typedef struct {
    f32 x, y, z;
} LiveCamSweepVec;

typedef struct {
    u8 pad_0[0x6];
    u16 car_index;
    u8 pad_8[0x8];
    u16 table_index;
    u16 next_shot;
    u16 next_shot_preset;
    u8 pad_16[0x2];
    u32 shot_changed;
    u8 pad_1C[0x48];
    u16 timer;
} LiveCamTableState;

typedef struct {
    u8 pad_0[0x2];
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
} LiveCamPickState;

typedef struct LiveCameraVec {
    f32 values[3];
} LiveCameraVec;

typedef struct LiveCamShakeState {
    u8 pad_00[0x1c];
    LiveCameraVec position;
    u8 pad_28[0x84];
    s32 shake_active;
    s32 timer;
    LiveCameraVec saved;
    LiveCameraVec offset;
    LiveCameraVec velocity;
} LiveCamShakeState;

typedef struct {
    f32 m[3][4];
} LcMtx;

typedef struct {
    u8 mode;
    u8 pad_1[3];
    s16 shot_preset;
    s16 car_index;
    u8 pad_8[0xC];
    s16 next_shot_preset;
    u8 pad_16[6];
    u8 pos[0x30];
    V3 intr;
    f32 pers;
    s16 roll;
    u8 pad_5E[0x12];
    f32 up_vec_x;
    f32 up_vec_y;
    f32 up_vec_z;
    u8 follow_mtx[0x40];
} LiveCamOffsetInit;

typedef struct {
    u8 mode;
    u8 pad_1[3];
    s16 shot_preset;
    s16 car_index;
    u8 pad_8[0xC];
    s16 next_shot_preset;
    u8 pad_16[6];
    u8 pos[0x18];
    V3 local_pos;
    u8 pad_40[0x18];
    f32 pers;
    u8 pad_5C[0xC];
    s16 unread_half_a;
    u8 pad_6A[4];
    s16 unread_half_b;
    V3 up_vec;
    u8 follow_mtx[0x40];
} LiveCamMountedInit;

typedef struct {
    u8 mode;
    u8 type_select;
    u8 pad_2[2];
    s16 shot_preset;
    s16 car_index;
    u8 pad_8[0xC];
    s16 next_shot_preset;
    u8 pad_16[6];
    f32 pos;
    u8 pad_20[0x14];
    Vec3 local_pos;
    u8 pad_40[0xC];
    Vec3 intr;
    f32 pers;
    s16 roll;
    u8 pad_5E[0x12];
    f32 up_vec;
    u8 pad_74[8];
    f32 follow_mtx;
} LiveCamSweepInit;

typedef struct {
    f32 x, y, z;
} LiveCamRivalInitVec;

typedef struct {
    u8 mode;          /* 0x00 */
    u8 pad_1[3];
    s16 shot_preset;         /* 0x04 */
    s16 car_index;         /* 0x06 */
    u8 pad_8[0xA];
    s16 next_shot;        /* 0x12 */
    s16 next_shot_preset;        /* 0x14 */
    u8 pad_16[2];
    u32 shot_changed;        /* 0x18 */
    LiveCamRivalInitVec pos;   /* 0x1C */
    u8 pad_28[0x24];
    LiveCamRivalInitVec intr; /* 0x4C */
    u8 pad_58[0x24];
    u8 follow_mtx[4];      /* 0x7C */
} LiveCamRivalInit;

typedef struct {
    u8 pad_0[4];
    s16 shot_preset;
    u8 pad_6[0x16];
    u32 pos_x;
    u32 pos_y;
    u32 pos_z;
    u8 pad_28[0x24];
    u32 intr_x;
    u32 intr_y;
    u32 intr_z;
    f32 pers;
    s16 roll;
    u8 pad_5E[0x6];
    s16 timer;
} LiveCamStageInit;

typedef struct LiveCam {
    u8 mode;
    u8 pad_1[3];
    s16 shot_preset;
    s16 car_index;
    u8 pad_8[0xC];
    s16 next_shot_preset;
    u8 pad_16[6];
    u8 pos[0x30];
    Vec3f intr;
    u8 pad_58[0x18];
    Vec3f up_vec;
} LiveCam;

typedef struct {
    u8 mode;
    u8 pad_1[3];
    s16 shot_preset;
    s16 car_index;
    u8 pad_8[0xC];
    s16 next_shot_preset;
    u8 pad_16[6];
    LcVec pos;
    u8 pad_28[0x24];
    LcVec intr;
    u8 pad_58[4];
    s16 roll;
    u8 pad_5E[0x12];
    f32 up_vec_x;
    f32 up_vec_y;
    u8 pad_78[4];
    LcMtx follow_mtx;
} LcState;

typedef struct {
    u8 mode;
    u8 pad_1[3];
    s16 shot_preset;
    s16 car_index;
    u8 pad_8[0xC];
    s16 next_shot_preset;
    u8 pad_16[6];
    LiveCamSweepVec pos;
    u8 pad_28[0xC];
    LiveCamSweepVec local_pos;
    u8 pad_40[0xC];
    LiveCamSweepVec intr;
    u8 pad_58[0x18];
    LiveCamSweepVec up_vec;
} LiveCamSweepUpdate;

typedef struct {
    u8 mode;            /* 0x00 */
    u8 pad_1[3];
    s16 shot_preset;           /* 0x04 */
    s16 car_index;           /* 0x06 */
    u8 pad_8[0xA];
    s16 next_shot;          /* 0x12 */
    s16 next_shot_preset;          /* 0x14 */
    u8 pad_16[2];
    u32 shot_changed;          /* 0x18 */
    LiveCamRivalVec pos;      /* 0x1C */
    u8 pad_28[0x24];
    LiveCamRivalVec intr;   /* 0x4C */
    f32 pers;             /* 0x58 */
    s16 roll;          /* 0x5C */
    u8 pad_5E[0x12];
    LiveCamRivalVec up_vec;   /* 0x70 */
    u8 follow_mtx[0x30];        /* 0x7C */
} LiveCamRivalUpdate;

typedef struct {
    u8 mode;
    u8 pad_1[0x3];
    s16 shot_preset;
    s16 car_index;
    u8 pad_8[0x4];
    u32 flags;
    u8 pad_10[0x4];
    s16 next_shot_preset;
    u8 pad_16[0x2];
    u32 shot_changed;
    Vec3 pos;
    u8 pad_28[0x24];
    Vec3 intr;
    f32 pers;
    s16 roll;
    u8 pad_5E[0x8];
    u16 hold_timer;
} LiveCamCourseUpdate;

typedef struct {
    f32 x, y, z;
} LiveCamStageVec;

typedef struct {
    u8 mode;
    u8 pad_1[0x3];
    s16 shot_preset;
    u8 pad_6[0xE];
    s16 next_shot_preset;
    u8 pad_16[0x6];
    LiveCamStageVec pos;
    u8 pad_28[0x24];
    LiveCamStageVec intr;
    f32 pers;
    s16 roll;
    u8 pad_5E[0x6];
    u16 timer;
} LiveCamStageUpdate;
extern void *car_get_body(int index);
extern s8 car_get_count(void);
extern void game_camera_stop_shake(s16 index);
extern void camera_reset_all_views(void);
extern u32 car_get_flags(int index);
extern void camera_set_forced_view_count(u8 value);
extern void camera_set_first_view_car(s16 value);
extern s32 game_progress_is_car_owned(s16 car);
extern u8 game_progress_is_music_owned(s32 shift);
#include "game/name_tables.h"
extern s32 replay_is_playing(void);
extern s32 game_is_menu_open(void);
extern u16 bitmap_get_image_height(u32 value);
extern void sprite_draw_nine_slice_margins(void *packet, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5);

extern void live_camera_calc_table_duration();
extern void live_camera_stop_shake(void);
extern void live_camera_init_course_shot(LiveCamCourseInit *cam);
extern void car_get_pos(int index, void *out);
extern void coli_sweep_course(void *, void *, void *, void *, u32, void *, u32, void *, void *, void *);
extern void mathutil_mtxA_rigid_inv_tf_vec(void *, Vec3 *);
extern u8 live_camera_shot_change_delay;
extern void live_camera_advance_table(LiveCamTableState *self);
extern void live_camera_pick_next_shot();
extern s32 camera_get_mode(void);
extern CarProgress *car_get_progress(s32 index);
extern u16 effect_rand15(void);
extern void live_camera_update_shake(LiveCamShakeState *camera);
extern void mathutil_mtxA_from_view_look_at_up(Vec3 *eye, Vec3 *up_vec, Vec3 *target);
extern void mathutil_mtxA_from_view_look_at_roll(Vec3 *eye, Vec3 *target, s16 roll);
extern void mathutil_mtxA_to_euler_yxz(s16 *rot);
extern void frustum_set_camera(void *, void *, f32, f32, f32, f32);
extern void frustum_get(u8 *data);
extern void live_camera_draw_bgm_select(f32 alpha);
extern f32 car_get_speed(int index);
extern void sprite_save_wide_anchor(void);
extern void sprite_set_wide_anchor(u32 value);
extern void sprite_restore_wide_anchor(void);
extern void live_camera_init_offset_shot(LiveCamOffsetInit *c);
extern void live_camera_init_mounted_shot(LiveCamMountedInit *c);
extern void live_camera_init_sweep_shot(LiveCamSweepInit *camera);
extern void live_camera_init_rival_shot(LiveCamRivalInit *cam);
extern void live_camera_init_stage_shot(LiveCamStageInit *shot);
extern void live_camera_error(void);
extern void live_camera_update_offset_shot(LiveCam *cam);
extern void live_camera_update_mounted_shot(LcState *state);
extern void live_camera_update_sweep_shot(LiveCamSweepUpdate *cam);
extern void live_camera_update_rival_shot(LiveCamRivalUpdate *cam);
extern void live_camera_update_course_shot(LiveCamCourseUpdate *cam);
extern void live_camera_update_stage_shot(LiveCamStageUpdate *cam);
extern u8 game_get_course_id(void);
extern u32 pause_flags;
extern s32 tv_scale_frame_count(u32);
extern u32 game_rand_seed;
extern s8 camera_set_type(s8 type, s32 car_index);
extern void mathutil_vec_lerp(void *a, void *b, void *out, f32 t);
extern void car_get_body_mtx(int index, void *mtx);
extern void car_get_ground_normal(int index, void *out);
extern s32 coli_find_nearest_sect(void *pos, void *out_ratio);
extern u32 replay_get_total_frames(void);
extern u32 replay_get_frame(void);
extern void camera_set_view_cut(u8 index);
extern s32 mathutil_atan2(f32, f32);
extern void mathutil_vec_set_len(Vec3 *, Vec3 *, f32);
extern void live_camera_set_shake(s32 duration, const f32 *delta);
extern f32 live_camera_cleared_f32_a;
extern f32 live_camera_cleared_f32_b;
extern void car_get_model_mtx(int index, void *out_mtx);
extern void mathutil_mtx_nlerp_rotation(f32 t, void *from_rows, void *to_rows, void *asp);
extern void mathutil_calc_look_at_euler(Vec3 *from, Vec3 *target, s16 *rot);
extern void mathutil_mtxA_rotate_y(s32);
extern void mathutil_mtxA_rotate_x(s32);
/* one livecam_N.bin record (0x28 bytes); live_camera_load_data loads them to live_camera_course_records */
typedef struct {
    u32 point_index;
    Vec3 pos;
    Vec3 target_pos;
    s16 roll;
    u8 pad_1E[0x2];
    f32 pers;
    u8 kind;
    u8 pad_25[0x3];
} LiveCamRecord;

typedef struct {
    f32 t;
    f32 unread_float;
    f32 time_left;
    f32 duration;
    f32 speed;
    f32 accel;
} CamEase;

/* Texture ids of the live-camera overlay: GFZJ01 packs its own texture table (0x9605, 0x9606,
   0x9601, 0x945A where the other builds use 0x9607, 0x9601, 0x9602, 0x941F). */
#if VERSION == VERSION_JPN
#define LIVECAM_IMAGE_BGM_FRAME 0x9605
#define LIVECAM_IMAGE_A12 0x9606
#define LIVECAM_IMAGE_B12 0x9601
#define LIVECAM_IMAGE_B 0x945A
#else
#define LIVECAM_IMAGE_BGM_FRAME 0x9607
#define LIVECAM_IMAGE_A12 0x9601
#define LIVECAM_IMAGE_B12 0x9602
#define LIVECAM_IMAGE_B 0x941F
#endif

/* The source line numbers live_camera_load_data hands to its allocator: GFZP01's live_camera.c is 0x45 lines
   longer before them (the localised camera-name tables). */
#if VERSION == VERSION_PAL
#define LIVECAM_SRC_LINE(n) ((n) + 0x45)
#else
#define LIVECAM_SRC_LINE(n) (n)
#endif

/* .bss of the live camera, in retail order.  The six explicit-zero scalars come first (a zero-initialised
 * scalar is emitted at its definition, ahead of every tentative); the rest are tentatives, laid out in the
 * order the functions first touch them. */
u8 live_camera_cleared_u8 = 0;
/* Unknown retail object: 4 bytes after live_camera_cleared_u8 that no code in the module reads or writes. */
s32 live_camera_pad_0 = 0;
f32 live_camera_bgm_select_alpha = 0;
f32 live_camera_bgm_scroll_x = 0;
f32 live_camera_bgm_bracket_x = 0;
u8 live_camera_hud_active = 0;
f32 live_camera_hud_alpha[3];
f32 live_camera_bgm_title_spacing;
f32 live_camera_bgm_box_width;
s16 live_camera_hud_page;
s16 live_camera_bgm_choice;
char live_camera_bgm_titles[44][0x22];
s16 live_camera_bgm_num;
s16 live_camera_bgm_ids[44];
u8 live_camera_bgm_reset_request;
s16 live_camera_cleared_s16;
u32 live_camera_table_duration;
u8 live_camera_course_record_kind;
s32 live_camera_nearest_ball_point;
s32 live_camera_course_record;
u8 live_camera_shot_change_delay;
LiveCamTableEntry *live_camera_table;
LiveCamRecord *live_camera_course_records;
Vec3 *live_camera_ball_points;
CamEase live_camera_shot_ease;
f32 live_camera_prev_car_dist_sq;
f32 live_camera_min_car_dist_sq;
f32 live_camera_cleared_f32_a;
f32 live_camera_cleared_f32_b;
u32 live_camera_rival_car;

/* .data of the live camera, 0x43B8..0x4754, in retail order. */
u8 live_camera_str_overtake[0xC] = "OVERTAKE";
char live_camera_str_jump[5] = "JUMP";
char live_camera_str_enemyhit[9] = "ENEMYHIT";
char live_camera_str_wallhit[8] = "WALLHIT";
char live_camera_str_sidebyside[11] = "SIDEBYSIDE";
char live_camera_str_start[6] = "START";
char live_camera_str_goal[5] = "GOAL";
char live_camera_str_lap[4] = "LAP";
char *live_camera_replay_event_names[8] = {
    (char *)live_camera_str_overtake, live_camera_str_jump, live_camera_str_enemyhit, live_camera_str_wallhit,
    live_camera_str_sidebyside, live_camera_str_start, live_camera_str_goal, live_camera_str_lap,
};
u8 live_camera_str_live_camera_c[0xE] = "live_camera.c";
u8 live_camera_str_livecam_error[0xF] = "livecam error\n";
/* the handler tables: two tables of seven handlers (retail addresses the second off the .data base) and a trailing
 * word triple */
void (*live_camera_shot_init_funcs[7])(void) = {
    (void (*)(void))live_camera_init_offset_shot, (void (*)(void))live_camera_init_mounted_shot, (void (*)(void))live_camera_init_sweep_shot,
    (void (*)(void))live_camera_init_rival_shot, (void (*)(void))live_camera_init_course_shot, (void (*)(void))live_camera_init_stage_shot,
    (void (*)(void))live_camera_error,
};
void (*live_camera_shot_update_funcs[7])(void) = {
    (void (*)(void))live_camera_update_offset_shot, (void (*)(void))live_camera_update_mounted_shot,
    (void (*)(void))live_camera_update_sweep_shot, (void (*)(void))live_camera_update_rival_shot, (void (*)(void))live_camera_update_course_shot,
    (void (*)(void))live_camera_update_stage_shot, (void (*)(void))live_camera_error,
};
u32 live_camera_unused_three_words[3] = {0x00110000U, 0x000C1100U, 0x000C1100U};
s16 live_camera_time_step = 1;
s32 live_camera_course_ids[26] = {1, 3, 5, 7, 8, 9, 10, 11, 13, 14, 15, 16, 17, 21, 24, 25, 26, 27, 28, 29, 31, 32, 33, 34, 35, 36};
s32 live_camera_unread_s32_one = 1;
s32 live_camera_table_num = -1;
s32 live_camera_course_record_num = -1;
s32 live_camera_ball_point_num = -1;
s16 live_camera_bgm_playing = 0x2A;
s16 live_camera_bgm_wanted = 0x2A;
s16 live_camera_bgm_change_delay = 0x3C;
#if VERSION == VERSION_PAL
/* GFZP01 localises the camera names: five languages (EN, DE, FR, ES, IT) per message, and a table
 * of six slots per mode (the sixth repeats English), indexed by the language number. */
char live_camera_str_game_camera_en[12] = "Game camera";
char live_camera_str_game_camera_de[12] = "Spielkamera";
char live_camera_str_game_camera_fr[14] = "Camera de jeu";
char live_camera_str_game_camera_es[17] = "C\xE1mara del juego";
char live_camera_str_game_camera_it[17] = "Visuale di gioco";
char *live_camera_game_camera_names[6] = {
    live_camera_str_game_camera_en, live_camera_str_game_camera_de, live_camera_str_game_camera_fr, live_camera_str_game_camera_es, live_camera_str_game_camera_it,
};
char live_camera_str_auto_camera_en[12] = "Auto camera";
char live_camera_str_auto_camera_de[12] = "Auto-Kamera";
char live_camera_str_auto_camera_fr[19] = "Cam\xE9ra automatique";
char live_camera_str_auto_camera_es[18] = "C\xE1mara autom\xE1tica";
char live_camera_str_auto_camera_it[19] = "Visuale automatica";
char live_camera_str_course_camera_en[14] = "Course camera";
char live_camera_str_course_camera_de[15] = "Streckenkamera";
char live_camera_str_course_camera_fr[12] = "Cam\xE9ra fixe";
char live_camera_str_course_camera_es[12] = "C\xE1mara fija";
char live_camera_str_course_camera_it[14] = "Visuale pista";
char live_camera_str_machine_camera_en[15] = "Machine camera";
char live_camera_str_machine_camera_de[14] = "Gleiterkamera";
char live_camera_str_machine_camera_fr[19] = "Cam\xE9ra sur machine";
char live_camera_str_machine_camera_es[15] = "C\xE1mara de nave";
char live_camera_str_machine_camera_it[16] = "Visuale vettura";
char live_camera_str_select_camera_en[14] = "Select camera";
char live_camera_str_select_camera_de[14] = "Kamera w\xE4hlen";
char live_camera_str_select_camera_fr[19] = "Choix de la camera";
char live_camera_str_select_camera_es[13] = "Elige c\xE1mara";
char live_camera_str_select_camera_it[15] = "Scegli visuale";
char live_camera_str_livecam_mode_max[17] = "LIVECAM MODE MAX";
char live_camera_str_empty[1] = "";
char live_camera_str_old_random_camera[18] = "OLD RANDOM CAMERA";
char live_camera_str_table_mode[12] = "TABLE MODE";
char *live_camera_mode_names[7][6] = {
    {live_camera_str_auto_camera_en, live_camera_str_auto_camera_de, live_camera_str_auto_camera_fr, live_camera_str_auto_camera_es, live_camera_str_auto_camera_it, live_camera_str_auto_camera_en},
    {live_camera_str_course_camera_en, live_camera_str_course_camera_de, live_camera_str_course_camera_fr, live_camera_str_course_camera_es, live_camera_str_course_camera_it, live_camera_str_course_camera_en},
    {live_camera_str_machine_camera_en, live_camera_str_machine_camera_de, live_camera_str_machine_camera_fr, live_camera_str_machine_camera_es, live_camera_str_machine_camera_it, live_camera_str_machine_camera_en},
    {live_camera_str_select_camera_en, live_camera_str_select_camera_de, live_camera_str_select_camera_fr, live_camera_str_select_camera_es, live_camera_str_select_camera_it, live_camera_str_select_camera_en},
    {live_camera_str_livecam_mode_max, live_camera_str_empty, live_camera_str_empty, live_camera_str_empty, live_camera_str_empty, live_camera_str_empty},
    {live_camera_str_old_random_camera, live_camera_str_empty, live_camera_str_empty, live_camera_str_empty, live_camera_str_empty, live_camera_str_empty},
    {live_camera_str_table_mode, live_camera_str_empty, live_camera_str_empty, live_camera_str_empty, live_camera_str_empty, live_camera_str_empty},
};
#else
char live_camera_str_auto_camera[12] = "AUTO CAMERA";
char live_camera_str_course_camera[14] = "COURSE CAMERA";
char live_camera_str_car_camera[11] = "CAR CAMERA";
char live_camera_str_select_camera[14] = "SELECT CAMERA";
char live_camera_str_livecam_mode_max[17] = "LIVECAM MODE MAX";
char live_camera_str_old_random_camera[18] = "OLD RANDOM CAMERA";
char live_camera_str_table_mode[12] = "TABLE MODE";
char *live_camera_mode_names[7] = {
    live_camera_str_auto_camera, live_camera_str_course_camera, live_camera_str_car_camera, live_camera_str_select_camera,
    live_camera_str_livecam_mode_max, live_camera_str_old_random_camera, live_camera_str_table_mode,
};
#endif
char live_camera_str_music_title_format[8] = "\x81\xF4%s";
char live_camera_str_brain_cleaner[16] = "\x81\xF4" "Brain Cleaner";
char live_camera_str_mute_city_cover[32] = "\x81\xF4" "Cover of Mute City's theme";
char live_camera_str_big_blue_cover[28] = "\x81\xF4" "Cover of Big Blue's theme";
char live_camera_str_format_s[4] = "%s";
char live_camera_str_close_bracket[4] = "]";
char live_camera_str_open_bracket[4] = "[";
/* Unknown retail object: the whitespace set "\t\n\v\f\r", read by no function of this group. */
char live_camera_str_whitespace_set[8] = "\t\n\v\f\r";
#if VERSION == VERSION_JPN
char live_camera_str_game_camera_line[20] = "GAMECAMERA MODE\n";
char live_camera_str_live_with_game_camera[24] = "LIVE WITH GAME MODE\n";
char live_camera_str_select_camera_line[16] = "SELECT MODE\n";
#elif VERSION == VERSION_PAL
char live_camera_str_format_s_newline_pal[4] = "%s\n";
char live_camera_str_live_with_game_camera[24] = "LIVE WITH GAME CAMERA\n";
#else
char live_camera_str_game_camera_line[16] = "GAME CAMERA\n";
char live_camera_str_live_with_game_camera[24] = "LIVE WITH GAME CAMERA\n";
char live_camera_str_select_camera_line[16] = "SELECT CAMERA\n";
#endif
#if VERSION != VERSION_PAL
char live_camera_str_format_s_newline[4] = "%s\n";
#endif
char live_camera_str_format_4d[4] = "%4d";
char live_camera_str_cam_dir[4] = "cam";
char live_camera_str_stage_demo_bin_format[28] = "livecam_stage_demo_%d.bin";
char live_camera_str_stage_demo_1_bin[28] = "livecam_stage_demo_1.bin";
char live_camera_str_stage_50_4p_bin[24] = "livecam_stage_50_4p.bin";
char live_camera_str_stage_50_3p_bin[24] = "livecam_stage_50_3p.bin";
char live_camera_str_stage_50_2p_bin[24] = "livecam_stage_50_2p.bin";
char live_camera_str_stage_demo_50_end_bin[32] = "livecam_stage_demo_50_end.bin";
char live_camera_str_stage_bin_format[24] = "livecam_stage_%d.bin";
char live_camera_str_stage_1_bin[20] = "livecam_stage_1.bin";
char live_camera_str_parent_dir[4] = "..";
char live_camera_str_bin_format[16] = "livecam_%d.bin";
char live_camera_str_1_bin[16] = "livecam_1.bin";
char live_camera_str_ball_bin_format[20] = "livecam_ball_%d.bin";
char live_camera_str_ball_1_bin[20] = "livecam_ball_1.bin";

LiveCameraSpot live_camera_offset_shot_positions[6] __attribute__((aligned(4))) = {
    {{5.0f, 10.0f, -5.0f}, -8192, 2, 0},
    {{0.0f, 5.0f, -5.0f}, 0, 1, 0},
    {{0.0f, 10.0f, 5.0f}, 0, 1, 0},
    {{10.0f, 5.0f, 10.0f}, -8192, 255, 0},
    {{0.5f, 0.5f, -5.0f}, -8192, 0, 0},
    {{-10.0f, 20.0f, 5.0f}, 0, 255, 0},
};

LiveCameraEntry live_camera_mounted_shot_presets[20] __attribute__((aligned(4))) = {
    {{0.5f, 1.5f, 5.0f}, {0.5f, 1.5f, 0.0f}, 8192, {0xFFU, 0x00U}, 0},
    {{-0.5f, 1.5f, 5.0f}, {-0.5f, 1.5f, 0.0f}, -8192, {0xFFU, 0x00U}, 0},
    {{1.2f, 1.5f, 0.5f}, {0.7f, 0.9f, -1.3f}, 3640, {0x00U, 0x00U}, 1},
    {{-1.7f, 1.5f, 0.5f}, {-0.7f, 0.9f, -1.3f}, -3640, {0x00U, 0x00U}, 1},
    {{0.9f, 1.3f, -1.0f}, {0.5f, 0.8f, 2.0f}, 3640, {0xFFU, 0x00U}, 1},
    {{-0.9f, 1.3f, -1.0f}, {-0.5f, 0.8f, 2.0f}, -3640, {0xFFU, 0x00U}, 1},
    {{1.5f, 1.5f, -4.0f}, {1.5f, 1.3f, 0.0f}, 5461, {0xFFU, 0x00U}, 0},
    {{-1.5f, 1.5f, -4.0f}, {-1.5f, 1.3f, 0.0f}, -5461, {0xFFU, 0x00U}, 0},
    {{4.0f, 10.0f, -13.0f}, {0.0f, 0.2f, 13.0f}, 5461, {0xFFU, 0x00U}, 0},
    {{-4.0f, 10.0f, -13.0f}, {0.0f, 0.2f, 13.0f}, -5461, {0xFFU, 0x00U}, 0},
    {{1.3f, 1.0f, 0.0f}, {0.8f, 1.2f, 1.5f}, 3640, {0xFFU, 0x00U}, 1},
    {{-1.3f, 1.0f, 0.0f}, {-0.8f, 1.2f, 1.5f}, -3640, {0xFFU, 0x00U}, 1},
    {{4.0f, 0.5f, 5.0f}, {2.0f, 0.9f, 0.0f}, 3640, {0xFFU, 0x00U}, 0},
    {{-4.0f, 0.5f, 5.0f}, {-2.0f, 0.9f, 0.0f}, -3640, {0xFFU, 0x00U}, 0},
    {{8.0f, 3.0f, -5.0f}, {0.0f, 2.0f, 0.0f}, 0, {0xFFU, 0x00U}, 0},
    {{-8.0f, 3.0f, -5.0f}, {0.0f, 2.0f, 0.0f}, 0, {0xFFU, 0x00U}, 0},
    {{-2.5f, 4.0f, 8.0f}, {-1.0f, 1.8f, -1.0f}, 0, {0xFFU, 0x00U}, 0},
    {{2.5f, 4.0f, 8.0f}, {1.0f, 1.8f, -1.0f}, 0, {0xFFU, 0x00U}, 0},
    {{-1.5f, 2.0f, -3.8f}, {0.2f, 1.6f, 0.0f}, 0, {0xFFU, 0x00U}, 0},
    {{1.5f, 2.0f, -3.8f}, {-0.2f, 1.6f, 0.0f}, 0, {0xFFU, 0x00U}, 0}
};

f32 live_camera_unused_rectangle_points[27] __attribute__((aligned(4))) = {
    1.0f, 0.0f, 0.0f, 1.0f, 1.5f, 0.0f, 0.0f, 1.5f, 0.0f, -1.0f, 1.5f, 0.0f, -1.0f, 0.0f, 0.0f, -1.0f, -1.5f, 0.0f, 0.0f, -1.5f, 0.0f, 1.0f, -1.5f, 0.0f, 0.0f, 0.0f, 0.0f
};

LiveCameraPreset live_camera_sweep_shot_presets[55] __attribute__((aligned(4))) = {
{
    {1.0f, 1.5f, 50.0f},
    -1.0f,
    5.0f,
    -5.0f,
    0.0500000007f,
    {0xFFU, 0x00U, 0x00U, 0x00U}
},
{
    {1.0f, 1.5f, -50.0f},
    1.0f,
    0.5f,
    -5.0f,
    0.0500000007f,
    {0xFFU, 0x00U, 0x00U, 0x00U}
},
{
    {1.0f, 1.5f, -50.0f},
    -1.0f,
    1.5f,
    5.0f,
    0.0500000007f,
    {0xFFU, 0x00U, 0x00U, 0x00U}
},
{
    {1.0f, 1.5f, 10.0f},
    -2.0f,
    5.0f,
    -5.0f,
    0.00999999978f,
    {0xFFU, 0x00U, 0x00U, 0x00U}
},
{
    {5.0f, 0.5f, -5.0f},
    -5.0f,
    0.5f,
    -5.0f,
    0.00999999978f,
    {0xFFU, 0x00U, 0x00U, 0x00U}
},
{
    {-100.0f, 10.0f, 0.0f},
    -3.0f,
    1.5f,
    1.0f,
    0.0799999982f,
    {0xFFU, 0x00U, 0x00U, 0x00U}
},
{
    {100.0f, 10.0f, 0.0f},
    3.0f,
    1.5f,
    1.0f,
    0.0799999982f,
    {0xFFU, 0x00U, 0x00U, 0x00U}
},
{
    {3.0f, 0.0f, -3.5f},
    0.0f,
    3.0f,
    3.5f,
    0.00999999978f,
    {0xFFU, 0x00U, 0x00U, 0x00U}
},
{
    {0.0f, 4.0f, 3.5f},
    -3.0f,
    0.0f,
    -3.5f,
    0.00999999978f,
    {0xFFU, 0x00U, 0x00U, 0x00U}
},
{
    {3.75f, -8.8f, 443.0f},
    3.75f,
    -8.80000019f,
    0.0f,
    55.0f,
    {0x40U, 0x70U, 0x00U, 0x00U}
},
{
    {-8.8f, 443.0f, 3.75f},
    -8.80000019f,
    0.0f,
    55.0f,
    0.0f,
    {0x00U, 0x30U, 0x00U, 0x00U}
},
{
    {0.0f, 0.0f, 250.0f},
    0.0f,
    0.0f,
    0.0f,
    55.0f,
    {0x00U, 0x00U, 0x00U, 0x00U}
},
{
    {27.0f, 250.0f, 0.0f},
    0.0f,
    0.0f,
    55.0f,
    0.0f,
    {0x00U, 0x3CU, 0x00U, 0x00U}
},
{
    {-70.0f, 9.85f, -214.32f},
    0.0f,
    -17.1800003f,
    -174.729004f,
    55.0f,
    {0xC2U, 0x8CU, 0x00U, 0x00U}
},
{
    {9.85f, -214.32f, 0.0f},
    -17.1800003f,
    -255.0f,
    55.0f,
    0.0f,
    {0x00U, 0x6CU, 0x00U, 0x00U}
},
{
    {3685.258f, 13.684f, -1113.566f},
    3747.68896f,
    -10.8769999f,
    -1029.70496f,
    55.0f,
    {0x45U, 0x66U, 0x54U, 0x21U}
},
{
    {13.684f, -1113.566f, 3709.074f},
    6.9289999f,
    -1177.06604f,
    55.0f,
    0.0f,
    {0x00U, 0x6CU, 0x00U, 0x00U}
},
{
    {3791.747f, -20.0f, -1414.246f},
    3744.03711f,
    -2.96199989f,
    -1299.47205f,
    55.0f,
    {0x45U, 0x6CU, 0xFBU, 0xF4U}
},
{
    {-20.0f, -1414.246f, 3773.244f},
    -33.5769997f,
    -1543.55103f,
    55.0f,
    0.0f,
    {0x00U, 0x54U, 0x00U, 0x00U}
},
{
    {376.153f, 23.648f, -3001.576f},
    596.463989f,
    67.3399963f,
    -3240.2041f,
    55.0f,
    {0x44U, 0x5DU, 0x00U, 0xD5U}
},
{
    {-9.535f, -3168.878f, 505.104f},
    0.0f,
    -3168.87793f,
    55.0f,
    0.0f,
    {0x00U, 0xBAU, 0x00U, 0x00U}
},
{
    {5750.776f, -29.091f, -1298.18f},
    5750.77588f,
    -22.7010002f,
    -1266.297f,
    55.0f,
    {0x45U, 0xB3U, 0xB6U, 0x35U}
},
{
    {-29.091f, -1298.18f, 5750.776f},
    -28.1270008f,
    -1265.81201f,
    40.0f,
    0.0f,
    {0x00U, 0x96U, 0x00U, 0x00U}
},
{
    {5848.361f, 35.889f, -532.805f},
    5812.9458f,
    86.4550018f,
    -470.364014f,
    55.0f,
    {0x45U, 0xC9U, 0x6DU, 0x46U}
},
{
    {0.5f, -550.927f, 5292.471f},
    -66.5400009f,
    -386.067993f,
    55.0f,
    0.0f,
    {0x00U, 0x9CU, 0x00U, 0x00U}
},
{
    {-61.063f, 400.0f, -1000.0f},
    1430.53406f,
    0.0f,
    -800.0f,
    55.0f,
    {0x00U, 0x00U, 0x00U, 0x00U}
},
{
    {-5.0f, -600.0f, 0.0f},
    -50.0f,
    -3090.9751f,
    55.0f,
    0.0199999996f,
    {0x00U, 0x00U, 0x02U, 0x00U}
},
{
    {45.0f, -10.0f, -700.0f},
    0.0f,
    0.0f,
    -1000.0f,
    55.0f,
    {0x41U, 0x5AU, 0x9BU, 0xA6U}
},
{
    {5.116f, -1326.897f, -17.875f},
    5.11600018f,
    -1905.745f,
    55.0f,
    0.0199999996f,
    {0x00U, 0x00U, 0x02U, 0x00U}
},
{
    {31.276f, -9.184f, -1680.643f},
    21.1709995f,
    -2.0769999f,
    -1639.125f,
    55.0f,
    {0x41U, 0xFAU, 0x35U, 0x3FU}
},
{
    {-9.184f, -1680.643f, 21.171f},
    -2.0769999f,
    -1639.125f,
    55.0f,
    0.0f,
    {0x00U, 0x78U, 0x00U, 0x00U}
},
{
    {7571.733f, 50.96f, 1317.312f},
    7400.19189f,
    -90.0f,
    1230.44299f,
    55.0f,
    {0x45U, 0xD2U, 0xF2U, 0xBAU}
},
{
    {1.188f, 1470.84f, 7689.345f},
    -10.908f,
    1550.15698f,
    55.0f,
    0.0f,
    {0x00U, 0xA2U, 0x00U, 0x00U}
},
{
    {3304.535f, -9.0f, -800.943f},
    2090.35205f,
    493.118011f,
    -1621.47998f,
    55.0f,
    {0x45U, 0x52U, 0x79U, 0xDBU}
},
{
    {-8.738f, -828.943f, 2007.892f},
    445.541992f,
    -1510.625f,
    55.0f,
    0.0f,
    {0x00U, 0xD2U, 0x00U, 0x00U}
},
{
    {-5.0f, 0.0f, -731.034f},
    0.0f,
    -100.0f,
    -731.033997f,
    55.0f,
    {0x40U, 0xA0U, 0x00U, 0x00U}
},
{
    {-8.645f, -300.0f, 0.0f},
    20.0979996f,
    0.0f,
    55.0f,
    0.0299999993f,
    {0x00U, 0x00U, 0x02U, 0x00U}
},
{
    {3747.888f, 16.416f, -1099.287f},
    3738.5791f,
    1.63100004f,
    -1069.93896f,
    55.0f,
    {0x45U, 0x6CU, 0xC7U, 0x3FU}
},
{
    {-19.0f, -1412.33f, 3775.085f},
    -8.97299957f,
    -1344.21106f,
    55.0f,
    0.023f,
    {0x00U, 0x00U, 0x02U, 0x00U}
},
{
    {5810.0f, 20.311f, -1256.968f},
    5786.42383f,
    10.5550003f,
    -1300.78296f,
    55.0f,
    {0x45U, 0xB3U, 0x64U, 0x77U}
},
{
    {-40.786f, -1282.086f, 5756.674f},
    -30.7390003f,
    -1229.81494f,
    55.0f,
    0.0149999997f,
    {0x00U, 0x00U, 0x02U, 0x00U}
},
{
    {12.109f, -9.031f, -172.374f},
    -89.6930008f,
    50.8170013f,
    -5.26300001f,
    55.0f,
    {0x41U, 0x41U, 0xBEU, 0x77U}
},
{
    {-9.031f, -172.374f, -89.693f},
    50.8170013f,
    -5.26300001f,
    55.0f,
    0.0149999997f,
    {0x00U, 0x00U, 0x02U, 0x00U}
},
{
    {-63.794f, 12.258f, -60.095f},
    528.25f,
    -185.169006f,
    10.6490002f,
    10.0f,
    {0xC2U, 0x7FU, 0x2DU, 0x0EU}
},
{
    {12.258f, -60.095f, 528.25f},
    -185.169006f,
    10.6490002f,
    10.0f,
    0.0149999997f,
    {0x00U, 0xB4U, 0x00U, 0x00U}
},
{
    {-2.58f, -9.757f, -158.999f},
    32.4230003f,
    11.1780005f,
    -392.753998f,
    55.0f,
    {0xC0U, 0x25U, 0x1EU, 0xB8U}
},
{
    {-9.757f, -158.999f, 32.423f},
    11.1780005f,
    -392.753998f,
    55.0f,
    0.0149999997f,
    {0x00U, 0x00U, 0x02U, 0x00U}
},
{
    {32.779f, 9.674f, -400.296f},
    31.5359993f,
    8.93599987f,
    -395.766998f,
    55.0f,
    {0x42U, 0x03U, 0x1DU, 0xB2U}
},
{
    {9.674f, -400.296f, 31.536f},
    8.93599987f,
    -395.766998f,
    55.0f,
    0.0149999997f,
    {0x00U, 0x00U, 0x02U, 0x00U}
},
{
    {-10.262f, -5.914f, 40.0f},
    31.5359993f,
    8.93599987f,
    -395.766998f,
    55.0f,
    {0x42U, 0x03U, 0x1DU, 0xB2U}
},
{
    {9.674f, -400.296f, 31.536f},
    8.93599987f,
    -395.766998f,
    55.0f,
    0.0149999997f,
    {0x00U, 0x00U, 0x02U, 0x00U}
},
{
    {3244.937f, 35.082f, -797.669f},
    3306.698f,
    -8.64799976f,
    -804.075989f,
    4.0f,
    {0x45U, 0x4AU, 0xCEU, 0xFEU}
},
{
    {35.082f, -797.669f, 3306.698f},
    -8.64799976f,
    -804.075989f,
    4.0f,
    0.0149999997f,
    {0x00U, 0x00U, 0x02U, 0x00U}
},
{
    {6771.114f, 8.669f, 1467.206f},
    6510.3418f,
    1.352f,
    1457.35315f,
    4.00299978f,
    {0x45U, 0xBAU, 0xF6U, 0xAAU}
},
{
    {8.208f, 1484.449f, 6059.959f},
    1.91799998f,
    1434.55005f,
    20.0f,
    0.0f,
    {0x00U, 0x4FU, 0x00U, 0x00U}
}
};

// Reports the camera source location and message used by this routine.
void live_camera_error(void) {
    OSPanic((const char *)live_camera_str_live_camera_c, 0x34, (const char *)live_camera_str_livecam_error);
}

typedef struct {
    u8 pad_0[6];
    s16 car_index;
    s16 selected_car_index;
} LiveCamCarState;

void live_camera_change_car(LiveCamCarState *camera) {
    s16 start_index;
    s32 step;
    s32 wrapped_index;
    u32 flags;
    s32 n;

    if (live_camera_hud_active == 0) {
        return;
    }
    if (fade_is_active() != 0) {
        return;
    }
    if (game_is_menu_open() != 0) {
        return;
    }
    if (replay_is_playing() == 0) {
        return;
    }
    if (replay_get_frame() >= replay_get_total_frames() - 0x1e) {
        return;
    }

    step = 1;
    if ((pad_buttons[0].pressed.analog >> 6) & 1) {
        step = 1;
        ((CarBody *)car_get_body(camera->car_index))->camera_slot = -1;
        camera->car_index++;
        n = car_get_count();
        if (camera->car_index > n - 1) {
            wrapped_index = 0;
        } else if (camera->car_index < 0) {
            wrapped_index = car_get_count() - 1;
        } else {
            wrapped_index = camera->car_index;
        }
        ((CarBody *)car_get_body(wrapped_index))->camera_slot = 0;
        camera_set_view_cut(0);
        game_camera_stop_shake(0);
        camera_reset_all_views();
    }
    if (camera->car_index >= car_get_count()) {
        camera->car_index = 0;
    }
    if (camera->car_index < 0) {
        camera->car_index = car_get_count() - 1;
    }
    camera->selected_car_index = camera->car_index;

    if ((pad_buttons[0].pressed.analog >> 7) & 1) {
        step = -1;
        ((CarBody *)car_get_body(camera->car_index))->camera_slot = -1;
        camera->car_index--;
        n = car_get_count();
        if (camera->car_index > n - 1) {
            wrapped_index = 0;
        } else if (camera->car_index < 0) {
            wrapped_index = car_get_count() - 1;
        } else {
            wrapped_index = camera->car_index;
        }
        ((CarBody *)car_get_body(wrapped_index))->camera_slot = 0;
        camera_set_view_cut(0);
        game_camera_stop_shake(0);
        camera_reset_all_views();
    }
    if (camera->car_index >= car_get_count()) {
        camera->car_index = 0;
    }
    if (camera->car_index < 0) {
        camera->car_index = car_get_count() - 1;
    }
    camera->selected_car_index = camera->car_index;

    flags = car_get_flags(camera->car_index);
    if ((flags & 0x800) && !(flags & 1)) {
        start_index = camera->car_index;
        do {
            ((CarBody *)car_get_body(camera->car_index))->camera_slot = -1;
            camera->car_index += step;
            if (camera->car_index > car_get_count() - 1) {
                wrapped_index = 0;
            } else if (camera->car_index < 0) {
                wrapped_index = car_get_count() - 1;
            } else {
                wrapped_index = camera->car_index;
            }
            ((CarBody *)car_get_body(wrapped_index))->camera_slot = 0;
            if (camera->car_index >= car_get_count()) {
                camera->car_index = 0;
            }
            if (camera->car_index < 0) {
                camera->car_index = car_get_count() - 1;
            }
        } while ((car_get_flags(camera->car_index) & 0x800) && start_index != camera->car_index);

        if (camera->car_index >= car_get_count()) {
            camera->car_index = 0;
        }
        if (camera->car_index < 0) {
            camera->car_index = car_get_count() - 1;
        }
        camera->selected_car_index = camera->car_index;
        if (start_index == camera->car_index) {
            camera_set_forced_view_count(1);
            camera_set_first_view_car(camera->car_index);
            camera_set_type(0, 0);
            camera_set_first_view_car(camera->car_index);
            camera_set_forced_view_count(0);
            return;
        }
        camera_reset_all_views();
    }

    if (camera->car_index >= car_get_count()) {
        camera->car_index = 0;
    }
    if (camera->car_index < 0) {
        camera->car_index = car_get_count() - 1;
    }
    camera->selected_car_index = camera->car_index;
    camera_set_first_view_car(camera->car_index);
}

typedef struct {
    u8 mode;
    u8 type_select;
    u8 pad_2[4];
    s16 car_index;
    u8 pad_8[4];
    u32 flags;
    u8 pad_10[0x54];
    u16 timer;
} LiveCamModeState;

void live_camera_change_mode(LiveCamModeState *state) {
    u8 enabled;

    if (live_camera_hud_active == 0) {
        return;
    }
    if (fade_is_active() != 0) {
        return;
    }
    if (game_is_menu_open() != 0) {
        return;
    }
    if (replay_is_playing() == 0) {
        return;
    }
    if (replay_get_frame() >= replay_get_total_frames() - 0x1e) {
        return;
    }

    enabled = 0;
    if ((pad_buttons[0].pressed.buttons >> 8) & 1) {
        enabled = 1;
    }
    if (enabled == 0) {
        return;
    }

    live_camera_hud_alpha[0] = 1.0f;
    if (state->type_select == 0) {
        state->mode++;
    } else {
        state->type_select++;
    }
    if (state->mode >= 4) {
        state->mode = 0;
        state->type_select = 1;
    }

    switch (state->type_select) {
    case 1:
        camera_set_type(0, state->car_index);
        break;
    case 2:
        camera_set_type(1, state->car_index);
        state->type_select = 0;
    default:
        camera_set_type(1, state->car_index);
    case 0:
        break;
    }

    state->timer = 0;
    state->flags &= ~0x00200000;
    camera_set_view_cut(0);
}


void live_camera_init_bgm_select(void) {
    s16 i;
    s16 n;

    if (screen_is_wide()) {
        live_camera_bgm_title_spacing = 300.0f;
        live_camera_bgm_box_width = 320.0f;
    } else {
        live_camera_bgm_title_spacing = 234.0f;
        live_camera_bgm_box_width = 230.0f;
    }
    live_camera_hud_page = 0;
    live_camera_bgm_choice = 0;
    live_camera_bgm_scroll_x = 0.0f;
    live_camera_bgm_bracket_x = live_camera_bgm_title_spacing / 2;
    memset(live_camera_bgm_titles, 0, sizeof(live_camera_bgm_titles));
    live_camera_bgm_num = 0;
    for (i = 0; i < 41; i++) {
        if (game_progress_is_car_owned(i) != 0) {
            n = live_camera_bgm_num;
            live_camera_bgm_ids[n] = i;
            sprintf(live_camera_bgm_titles[n], live_camera_str_music_title_format, rob_chara_names[i]);
            live_camera_bgm_num++;
        }
    }
    n = live_camera_bgm_num;
    live_camera_bgm_ids[n] = 41;
    sprintf(live_camera_bgm_titles[n], live_camera_str_brain_cleaner);
    live_camera_bgm_choice = live_camera_bgm_num++;
    if (game_progress_is_music_owned(0)) {
        n = live_camera_bgm_num;
        live_camera_bgm_ids[n] = 42;
        sprintf(live_camera_bgm_titles[n], live_camera_str_mute_city_cover);
        live_camera_bgm_num++;
    }
    if (game_progress_is_music_owned(1)) {
        n = live_camera_bgm_num;
        live_camera_bgm_ids[n] = 43;
        sprintf(live_camera_bgm_titles[n], live_camera_str_big_blue_cover);
        live_camera_bgm_num++;
    }
    live_camera_bgm_select_alpha = 0.0f;
    /* through a pointer, so x is stored off the vector's address (addi r3,r30,0x18) as in retail */
    {
        f32 *v = live_camera_hud_alpha;

        *v++ = 0.0f;
        *v++ = 0.0f;
        *v = 0.0f;
    }
}

void live_camera_update_bgm_select(void) {
    f32 *level;
    s16 sel;
    s16 i;
    s16 track;
    s16 next;
    f32 lo;
    f32 hi;
    f32 step;
    if (10 == mode_current) {
        sound_play_bgm_sequence(live_camera_bgm_playing & 0xFF);
    } else {
        if (12 == mode_current || (s32)replay_is_playing() != 0) {
            track = live_camera_bgm_playing;
            switch (track - 41) {
            case 1:
                sound_play_bgm_sequence((track + 1) & 0xFF);
                break;
            case 2:
                sound_play_bgm_sequence((track + 1) & 0xFF);
                break;
            default:
                sound_play_bgm_sequence(track & 0xFF);
            }
        }
    }
    if (live_camera_hud_active != 0 && game_is_menu_open() == 0 && (s32)replay_is_playing() != 0) {
        if (live_camera_bgm_reset_request != 0) {
            live_camera_bgm_wanted = 41;
            live_camera_bgm_reset_request = 0;
            if (live_camera_bgm_playing != 41) {
                live_camera_bgm_playing = 41;
                sound_bgm_sequence_started = 0;
            }
            if (live_camera_bgm_playing < 41) {
                sound_play_pilot_theme(live_camera_bgm_playing & 0xFF);
                sound_play_bgm_sequence(live_camera_bgm_playing & 0xFF);
            } else {
                switch (live_camera_bgm_playing - 41) {
                case 0:
                    sound_bgm_play(sound_streams->bgm, 38);
                    sound_play_bgm_sequence(live_camera_bgm_playing & 0xFF);
                    break;
                case 1:
                    sound_bgm_play(sound_streams->bgm, 44);
                    sound_play_bgm_sequence((live_camera_bgm_playing + 1) & 0xFF);
                    break;
                case 2:
                    sound_bgm_play(sound_streams->bgm, 43);
                    sound_play_bgm_sequence((live_camera_bgm_playing + 1) & 0xFF);
                    break;
                default:
                    sound_bgm_play(sound_streams->bgm, 38);
                    sound_play_bgm_sequence(live_camera_bgm_playing & 0xFF);
                }
            }
        }
        if (12 == mode_current) {
            if ((pad_buttons[0].repeat.analog >> 9) & 1) {
                live_camera_bgm_choice++;
                live_camera_bgm_change_delay = 60;
                live_camera_bgm_select_alpha = 2.0f;
                live_camera_bgm_scroll_x = live_camera_bgm_title_spacing;
                sound_se_play(0xA9010600);
            }
            if ((pad_buttons[0].repeat.analog >> 8) & 1) {
                live_camera_bgm_choice--;
                live_camera_bgm_change_delay = 60;
                live_camera_bgm_select_alpha = 2.0f;
                live_camera_bgm_scroll_x = -live_camera_bgm_title_spacing;
                sound_se_play(0xA9010600);
            }
        }
        if (live_camera_bgm_change_delay != 0) {
            live_camera_bgm_change_delay--;
        } else {
            if (live_camera_bgm_select_alpha) {
                live_camera_bgm_select_alpha -= 0.01f;
            }
        }
        if (live_camera_bgm_choice < 0) {
            live_camera_bgm_choice = live_camera_bgm_num - 1;
        }
        if (live_camera_bgm_choice > live_camera_bgm_num - 1) {
            live_camera_bgm_choice = 0;
        }
        live_camera_bgm_wanted = live_camera_bgm_ids[live_camera_bgm_choice];
        if (live_camera_bgm_wanted < 0) {
            live_camera_bgm_wanted = 43;
        }
        if (live_camera_bgm_wanted >= 44) {
            live_camera_bgm_wanted = 0;
        }
        if (live_camera_bgm_playing != (next = live_camera_bgm_wanted) && 0 == live_camera_bgm_change_delay) {
            live_camera_bgm_playing = next;
            sound_bgm_sequence_started = 0;
            if (next < 41) {
                sound_play_pilot_theme(next & 0xFF);
            } else {
                switch (next - 41) {
                case 0:
                    sound_bgm_play(sound_streams->bgm, 38);
                    break;
                case 1:
                    sound_bgm_play(sound_streams->bgm, 44);
                    break;
                case 2:
                    sound_bgm_play(sound_streams->bgm, 43);
                    break;
                default:
                    sound_bgm_play(sound_streams->bgm, 38);
                }
            }
        }
        track = live_camera_bgm_playing;
        switch (track - 41) {
        case 1:
            sound_play_bgm_sequence((track + 1) & 0xFF);
            break;
        case 2:
            sound_play_bgm_sequence((track + 1) & 0xFF);
            break;
        default:
            sound_play_bgm_sequence(track & 0xFF);
        }
        if ((pad_buttons[0].repeat.buttons >> 4) & 1) {
            live_camera_hud_page++;
        }
        if (live_camera_hud_page >= 4) {
            live_camera_hud_page = 0;
        }
        sel = live_camera_hud_page;
        level = live_camera_hud_alpha;
        lo = 0.0f;
        hi = 1.0f;
        step = 0.02f;
        for (i = 0; i < 3; i++) {
            if (i == sel) {
                *level = *level + step;
            } else {
                *level = *level - step;
            }
            if (*level < lo) {
                *level = lo;
            }
            if (*level > hi) {
                *level = hi;
            }
            level++;
        }
    }
}

/* retail keeps every product separate (fmuls; fadds), with no fused multiply-add */
void live_camera_draw_bgm_select(f32 alpha) {
    char text[5][35];
    FontDrawPacket packet;
    s16 i;
    s16 idx;
    f32 width;

    alpha = CLAMP_LOW_FIRST(alpha, 0.0f, 1.0f);
    live_camera_bgm_scroll_x += 0.2 * -live_camera_bgm_scroll_x;
    for (i = 0; i < 5; i++) {
        idx = i - 2 + live_camera_bgm_choice;
        if (idx < 0) {
            idx = idx + live_camera_bgm_num;
        } else if (idx > live_camera_bgm_num - 1) {
            idx = idx - live_camera_bgm_num;
        }
        if (i == 2) {
            sprintf(text[i], live_camera_str_format_s, live_camera_bgm_titles[idx]);
        } else {
            sprintf(text[i], live_camera_str_format_s, live_camera_bgm_titles[idx]);
        }
    }
    if (alpha <= 0.0f) {
        return;
    }
    font_reset();
    font_set_z(2.0f);
    font_set_scale(0.6f, 0.6f);
    font_set_alpha(alpha);
    font_set_space_scale(0.5f);
    font_set_align(9);
    font_enable_flags((1U << 31) | (1U << 30));
    for (i = 0; i < 5; i++) {
        font_set_pos(live_camera_bgm_scroll_x + (320.0f + live_camera_bgm_title_spacing * (i - 2)), 62.0f);
        font_print(text[i]);
    }
    width = font_get_max_width(text[2]);
    {
        GXColor color = {0x00, 0x32, 0xFF, 0xFF};

        width = (16.0f + width) / 2.0f;
        live_camera_bgm_bracket_x +=0.2f * (width - live_camera_bgm_bracket_x);
        font_set_color(color);
    }
    font_set_pos(320.0f + live_camera_bgm_bracket_x, 62.0f);
    font_print(live_camera_str_close_bracket);
    font_set_pos(320.0f - live_camera_bgm_bracket_x, 62.0f);
    font_print(live_camera_str_open_bracket);
    /* retail has both branches, word for word, each with its own pooled colour */
    if (screen_is_wide()) {
        GXColor color = {0x00, 0x00, 0x00, 0xFF};

        packet = sprite_default_packet;
        packet.image = 5;
        packet.x = 320.0f - live_camera_bgm_title_spacing / 2.0f;
        packet.y = 62.0f;
        packet.color = color;
        packet.scale_x *= live_camera_bgm_box_width / bitmap_get_image_width(packet.image);
        packet.scale_y *= 32 / bitmap_get_image_height(packet.image);
        packet.alpha = alpha;
        packet.z = 1.0f;
        packet.flags = 0x8000B;
        SprToBuf(&packet);
        packet.flags = 9;
        packet.x = 320.0f + live_camera_bgm_title_spacing / 2.0f;
        SprToBuf(&packet);
    } else {
        GXColor color = {0x00, 0x00, 0x00, 0xFF};

        packet = sprite_default_packet;
        packet.image = 5;
        packet.x = 320.0f - live_camera_bgm_title_spacing / 2.0f;
        packet.y = 62.0f;
        packet.color = color;
        packet.scale_x *= live_camera_bgm_box_width / bitmap_get_image_width(packet.image);
        packet.scale_y *= 32 / bitmap_get_image_height(packet.image);
        packet.alpha = alpha;
        packet.z = 1.0f;
        packet.flags = 0x8000B;
        SprToBuf(&packet);
        packet.flags = 9;
        packet.x = 320.0f + live_camera_bgm_title_spacing / 2.0f;
        SprToBuf(&packet);
    }
    packet = sprite_default_packet;
    packet.image = LIVECAM_IMAGE_BGM_FRAME;
    packet.x = 320.0f;
    packet.y = 62.0f;
    packet.z = 3.0f;
    packet.flags = 10;
    packet.alpha = alpha;
    sprite_draw_nine_slice_margins(&packet, screen_is_wide() ? 940.0f : 650.0f, 36.0f, 0.0f, 0.0f, 3.0f, 3.0f);
}

typedef struct {
    u32 x_word;
    u32 y_word;
} LiveCamWordPair;

struct LiveCamInitState {
    u8 mode;
    u8 type_select;
    u8 pad_2[4];
    u16 car_index;
    u16 selected_car_index;
    u8 pad_A[2];
    u32 flags;
    u16 table_index;
    u16 next_shot;
    u16 next_shot_preset;
    u8 pad_16[2];
    u32 shot_changed;
    LiveCamWordPair pos_xy;
    u32 pos_z;
    LiveCamWordPair prev_pos_xy;
    u32 prev_pos_z;
    u8 pad_34[0x28];
    u16 roll;
    u8 pad_5E[2];
    f32 asp;
    u16 timer;
    u8 pad_66[4];
    u16 shot_time;
};

void live_camera_init(struct LiveCamInitState *camera, s32 car_index, u32 use_table, f32 asp) {
    void * entry;
    void * course_ids;
    uintptr_t scratch_word;
    u32 i;
    s16 course_id;
    live_camera_cleared_s16 = 0;
    live_camera_table_duration = -1;
    course_ids = (u8 *)live_camera_course_ids;
    live_camera_bgm_change_delay = 60;
    live_camera_bgm_scroll_x = 0.0f;
    live_camera_hud_active = 0;
    live_camera_cleared_u8 = 0;
    live_camera_course_record_kind = 0;
    camera->flags = (camera->flags & 0xFFF7FFFF);
    i = 0;
    entry = course_ids;
    scratch_word = (uintptr_t)camera;
    do {
    course_id = stage_get_course_id();
    scratch_word = course_id;
    scratch_word = (s16)scratch_word;
    if (*(s32 *)(entry) == (intptr_t)scratch_word) {
    camera->flags = (camera->flags | 0x80000);
    }
    i++;
    entry = (((u8 *)entry + 4));
    } while (i < 26);
    if ((s32)use_table != 0) {
    camera->mode = 6;
    camera->next_shot = 5;
    camera->next_shot_preset = 0;
    camera->shot_changed = 0;
    camera->table_index = 0;
    live_camera_calc_table_duration(camera);
    } else {
    camera->mode = 5;
    camera->next_shot = 2;
    camera->next_shot_preset = 9;
    camera->shot_changed = 0;
    camera->table_index = 0;
    }
    camera->type_select = 0;
    camera->timer = 210;
    camera->shot_time = 0;
    camera->flags = (camera->flags & 0xFFDFFFFF);
    camera->asp = asp;
    camera->roll = 0;
    camera->prev_pos_xy = camera->pos_xy;
    camera->prev_pos_z = camera->pos_z;
    camera->selected_car_index = car_index;
    camera->car_index = car_index;
    live_camera_nearest_ball_point = 0;
    live_camera_course_record = 0;
    live_camera_stop_shake();
    if (mode_current == MD_TITLE && (s32)use_table == 0) {
    live_camera_bgm_reset_request = 0;
    live_camera_shot_change_delay = 2;
    camera->mode = 0;
    live_camera_bgm_wanted = 42;
    sound_bgm_sequence_started = 0;
    if ((live_camera_bgm_playing) != 42) {
    live_camera_bgm_playing = 42;
    }
    sound_bgm_play(sound_streams->bgm, 1);
    sound_play_bgm_sequence(live_camera_bgm_playing & 0xFF);
    } else {
    if ((s32)replay_is_playing() != 0 && (s32)use_table == 0) {
    camera->mode = 0;
    }
    }
    if (live_camera_bgm_reset_request != 0) {
    live_camera_shot_change_delay = 2;
    }
}

typedef struct {
    u8 pad[2];
    s16 shot;
} LiveCamShotContext;

typedef void (*LiveCamShotInitFunc)(LiveCamShotContext *, void *);

// Start the current shot and mark the cut.
void live_camera_init_shot(LiveCamShotContext *context) {
    ((LiveCamShotInitFunc *)&live_camera_shot_init_funcs)[context->shot](
        context, &live_camera_shot_init_funcs);
    camera_set_view_cut(0);
}

struct LiveCamExecState {
    u8 mode;
    u8 pad_1;
    s16 shot, shot_preset, car_index, selected_car_index;
    u8 pad_A[2];
    u32 flags;
    u8 pad_10[2];
    s16 next_shot, next_shot_preset;
    u8 pad_16[6];
    Vec3 pos;
    Vec3 prev_pos;
    u8 pad_34[0x18];
    f32 intr[3];
    f32 pers;
    s16 roll;
    u8 pad_5E[2];
    f32 asp;
    u16 timer;
    u8 pad_66[4];
    u16 shot_time;
    u8 pad_6C[4];
    f32 up_vec[3];
    u8 pad_7C[0x80];
    u8 prev_mtx[0x30];
    u8 mtx[0x30];
    u8 frustum[4];
};
struct LiveCamCarProgress {
    u8 pad_0[0x7C];
    u32 m_search;
    u8 pad_80[0x80];
    f32 lap_distance;
};
typedef void (*LiveCamExecShotFunc)(struct LiveCamExecState *, void *);

static void live_camera_override_next_shot(struct LiveCamExecState *camera) {
    struct LiveCamCarProgress *obj;
    if (camera->car_index != 255 && camera->car_index >= 0 &&
        camera->shot != 5 && camera->shot != -1) {
        obj = ((void *)car_get_progress(camera->car_index));
        if (obj != 0) {
            if (obj->m_search & 0x01000000) {
                if ((obj->m_search & 1) && stage_get_course_id() != 35)
                    return;
                if ((u16)effect_rand15() % 2)
                    camera->next_shot = 1;
                else
                    camera->next_shot = 3;
                camera->flags &= 0xFFDFFFFF;
            }
            if (stage_get_course_id() != 11)
                return;
            if (9350.0f < obj->lap_distance)
                return;
            if (obj->lap_distance < 1800.0f)
                return;
            {
                if ((u16)effect_rand15() % 2)
                    camera->next_shot = 1;
                else
                    camera->next_shot = 3;
                camera->flags &= 0xFFDFFFFF;
            }
        }
    }
}

void LiveCameraExec(struct LiveCamExecState *camera, f32 unused_value) {
    u16 timer;
    u8 mode;
    u16 shot_time;
    s16 rotation;
    camera->flags &= 0x7FFFFFFF;
    camera->prev_pos = camera->pos;
    timer = camera->timer;
    if (timer != 0)
        camera->timer = timer - live_camera_time_step;
    mode = camera->mode;
    switch (mode) {
    case 3:
        if (game_is_menu_open() == 0) {
            if ((pad_buttons[0].pressed.analog >> 2) & 1) {
                camera->next_shot++;
                camera->next_shot_preset = 0;
            }
            if ((pad_buttons[0].pressed.analog >> 3) & 1) {
                camera->next_shot--;
                camera->next_shot_preset = 0;
            }
            if (camera->next_shot >= 4)
                camera->next_shot = 0;
            if (camera->next_shot < 0)
                camera->next_shot = 3;
        }
        break;
    case 6:
        live_camera_advance_table( (LiveCamTableState *)camera);
        break;
    case 0:
    case 1:
    case 2:
    case 5:
        if (mode == 0) {
            shot_time = camera->shot_time;
            camera->shot_time = shot_time + 1;
            camera->flags &= 0xFFDFFFFF;
            if (sound_is_command_received()) {
                if (live_camera_shot_change_delay)
                    live_camera_shot_change_delay--;
                else {
                    live_camera_pick_next_shot(camera);
                    sound_set_command_received(0);
                    camera->shot_time = 0;
                }
            }
            if (camera->shot_time > 240) {
                camera->shot_time = 0;
                live_camera_pick_next_shot(camera);
                sound_set_command_received(0);
            }
        } else {
            if (camera->timer != 0) {
                if (!((f64)(u32)camera->timer > 210.0))
                    break;
            }
            if (!(camera->flags & 0x00200000))
                live_camera_pick_next_shot(camera);
        }
        break;
    }
    if ((s8)camera_get_mode() == 6 && camera->next_shot == 2)
        camera->next_shot = (camera->next_shot + 1) % 3;
    if (camera->shot != camera->next_shot) {
        live_camera_override_next_shot(camera);
        camera->shot = camera->next_shot;
        ((LiveCamExecShotFunc *)live_camera_shot_init_funcs)[camera->shot](camera, live_camera_shot_init_funcs);
        camera_set_view_cut(0);
    }
    if (camera->shot_preset != camera->next_shot_preset) {
        live_camera_override_next_shot(camera);
        camera->shot_preset = camera->next_shot_preset;
        ((LiveCamExecShotFunc *)live_camera_shot_init_funcs)[camera->shot](camera, live_camera_shot_init_funcs);
        camera_set_view_cut(0);
    }
    if (camera->shot == 5 || camera->shot == -1)
        camera->car_index = -1;
    else
        camera->car_index = camera->selected_car_index;
    ((LiveCamExecShotFunc *)live_camera_shot_update_funcs)[camera->shot](camera, live_camera_shot_update_funcs);
    live_camera_update_shake( (LiveCamShakeState *)(void *)(camera));
    mathutil_mtx_copy(camera->mtx, camera->prev_mtx);
    if (camera->shot == 1 || camera->shot == 2)
        mathutil_mtxA_from_view_look_at_up( (Vec3 *)(void *)(&camera->pos), (Vec3 *)(void *)(camera->up_vec), (Vec3 *)(void *)(camera->intr));
    else
        mathutil_mtxA_from_view_look_at_roll( (Vec3 *)(void *)(&camera->pos), (Vec3 *)(void *)(camera->intr), camera->roll);
    mathutil_mtxA_to_mtx(camera->mtx);
    mathutil_mtxA_to_euler_yxz(&rotation);
    frustum_set_camera(&camera->pos, &rotation, camera->pers, camera->asp,
        0.0f, 0.0f);
    frustum_get(camera->frustum);
}

typedef struct {
    u8 mode;
    u8 type_select;
    u8 pad_2[0x4];
    s16 car_index;
    u8 pad_8[0xA];
    s16 next_shot;
} LiveCamHudState;

#if VERSION == VERSION_PAL
#include "game/game_main.h"
#endif

/* Also sets live_camera_hud_active, which lets the player change car, mode and song from then on. */
void live_camera_draw_hud(LiveCamHudState *hud) {
    f32 alpha;
    s32 value;
    FontDrawPacket packet1;
    FontDrawPacket packet2;

    if (replay_is_playing() != 0 && hud->next_shot != 5 && game_is_menu_open() == 0) {
        live_camera_hud_active = 1;
        live_camera_draw_bgm_select(live_camera_bgm_select_alpha);
        alpha = live_camera_hud_alpha[0];
        font_reset();
#if VERSION != VERSION_PAL
        font_set_type(6);
#endif
        font_enable_flags((u32)0xC0 << 24);  /* colour/flag word, not an address */
        font_set_align(9);
        font_set_space_scale(0.5f);
        font_set_pos(320.0f, 32.0f);
        font_set_alpha(alpha);

#if VERSION == VERSION_PAL
        if (hud->type_select != 0) {
            switch (hud->type_select) {
            case 1:
                font_printf(live_camera_str_format_s_newline_pal, live_camera_game_camera_names[main_language]);
                break;
            case 2:
                font_printf(live_camera_str_live_with_game_camera);
                break;
            case 0:
                break;
            }
        } else {
            debug_text_set_color(0x33);
            font_printf(live_camera_str_format_s_newline_pal, live_camera_mode_names[hud->mode][main_language]);
            debug_text_set_color(0xFF);
        }
#else
        if (hud->type_select != 0) {
            switch (hud->type_select) {
            case 1:
                font_printf(live_camera_str_game_camera_line);
                break;
            case 2:
                font_printf(live_camera_str_live_with_game_camera);
                break;
            case 0:
                break;
            }
        } else {
            switch (hud->mode) {
            case 3:
                font_printf(live_camera_str_select_camera_line);
                break;
            default:
                debug_text_set_color(0x33);
                font_printf(live_camera_str_format_s_newline, live_camera_mode_names[hud->mode]);
                debug_text_set_color(0xFF);
                break;
            }
        }

#endif

        alpha = live_camera_hud_alpha[1];
        value = car_get_speed(hud->car_index);
        font_reset();
        if (mode_current == MD_REPLAY) {
            font_set_type(0x2B);
        } else {
            font_set_type(0xF);
        }
        sprite_save_wide_anchor();
        sprite_set_wide_anchor(0x220);
        font_set_pos(484.0f, 424.0f);
        font_set_spacing(2.0f, 0.0f);
        font_set_alpha(alpha);
        font_printf(live_camera_str_format_4d, value);

        packet1 = sprite_default_packet;
        packet1.image = (mode_current == MD_REPLAY) ? LIVECAM_IMAGE_A12 : 0x9401;
        packet1.x = 588.0f;
        packet1.y = 443.0f;
        packet1.alpha = alpha;
        SprToBuf(&packet1);
        sprite_restore_wide_anchor();

        alpha = live_camera_hud_alpha[2];
        packet2 = sprite_default_packet;
        packet2.image = (mode_current == MD_REPLAY) ? LIVECAM_IMAGE_B12 : LIVECAM_IMAGE_B;
        sprite_save_wide_anchor();
        sprite_set_wide_anchor(0x220);
        packet2.x = 480.0f;
        packet2.y = 430.0f;
        packet2.alpha = alpha;
        SprToBuf(&packet2);
        sprite_restore_wide_anchor();
    }
}

#define ALIGN32(n) (((n) + 0x1F) & ~0x1F)

/* Load the three live-camera data files into freshly allocated buffers. */
void live_camera_load_data(void) {
    s32 size;
    s32 mode;
    char path[128];
    LoadHandle file;

    if (live_camera_table_num >= 0 && live_camera_course_record_num >= 0 && live_camera_ball_point_num >= 0) {
        return;
    }

    av_file_change_dir(live_camera_str_cam_dir);
    live_camera_table_num = 0;
    live_camera_table = 0;
    live_camera_course_record_num = 0;
    live_camera_course_records = 0;
    live_camera_ball_point_num = 0;
    live_camera_ball_points = 0;

    mode = mode_current;
    if (mode == MD_TITLE) {
        sprintf(path, live_camera_str_stage_demo_bin_format, game_get_course_id());
        if (load_open(path, &file) == 0) {
            sprintf(path, live_camera_str_stage_demo_1_bin);
            load_open(path, &file);
        }
    } else if (mode == MD_WINNING) {
        if (game_race_result.flags & 2) {
            switch (game_race_result.player_count) {
            case 4:
                sprintf(path, live_camera_str_stage_50_4p_bin);
                break;
            case 3:
                sprintf(path, live_camera_str_stage_50_3p_bin);
                break;
            case 2:
                sprintf(path, live_camera_str_stage_50_2p_bin);
                break;
            default:
                sprintf(path, live_camera_str_stage_50_2p_bin);
                break;
            }
        } else {
            sprintf(path, live_camera_str_stage_demo_50_end_bin);
        }
        load_open(path, &file);
    } else {
        sprintf(path, live_camera_str_stage_bin_format, game_get_course_id());
        if (load_open(path, &file) == 0) {
            sprintf(path, live_camera_str_stage_1_bin);
            load_open(path, &file);
        }
    }

    live_camera_table_num = load_get_size(&file) / 84;
    size = ALIGN32(load_get_size(&file));
    live_camera_table = (LiveCamTableEntry *)alloc_zeroed_from_heap(__OSCurrHeap, size, (const char *)live_camera_str_live_camera_c, LIVECAM_SRC_LINE(0x58D));
    load_read(&file, (void *)live_camera_table, size, 0);
    load_close(&file);

    if (stage_get_course_id() == 50) {
        av_file_change_dir(live_camera_str_parent_dir);
        return;
    }

    sprintf(path, live_camera_str_bin_format, game_get_course_id());
    if (load_open(path, &file) == 0) {
        sprintf(path, live_camera_str_1_bin);
        load_open(path, &file);
    }
    live_camera_course_record_num = load_get_size(&file) / 40;
    size = ALIGN32(load_get_size(&file));
    live_camera_course_records = (LiveCamRecord *)alloc_zeroed_from_heap(__OSCurrHeap, size, (const char *)live_camera_str_live_camera_c, LIVECAM_SRC_LINE(0x5A5));
    load_read(&file, (void *)live_camera_course_records, size, 0);
    load_close(&file);

    sprintf(path, live_camera_str_ball_bin_format, game_get_course_id());
    if (load_open(path, &file) == 0) {
        sprintf(path, live_camera_str_ball_1_bin);
        load_open(path, &file);
    }
    live_camera_ball_point_num = load_get_size(&file) / 12;
    size = ALIGN32(load_get_size(&file));
    live_camera_ball_points = (Vec3 *)alloc_zeroed_from_heap(__OSCurrHeap, size, (const char *)live_camera_str_live_camera_c, LIVECAM_SRC_LINE(0x5B6));
    load_read(&file, (void *)live_camera_ball_points, size, 0);
    load_close(&file);

    av_file_change_dir(live_camera_str_parent_dir);
}

void live_camera_free_data(void) {
    if (live_camera_table_num > 0) {
        live_camera_table_num = -1;
        alloc_free_to_heap(__OSCurrHeap, live_camera_table, (const char *)live_camera_str_live_camera_c, LIVECAM_SRC_LINE(1472));
    }
    if (live_camera_course_record_num > 0) {
        live_camera_course_record_num = -1;
        alloc_free_to_heap(__OSCurrHeap, live_camera_course_records, (const char *)live_camera_str_live_camera_c, LIVECAM_SRC_LINE(1473));
    }
    if (live_camera_ball_point_num > 0) {
        live_camera_ball_point_num = -1;
        alloc_free_to_heap(__OSCurrHeap, live_camera_ball_points, (const char *)live_camera_str_live_camera_c, LIVECAM_SRC_LINE(1474));
    }
}

void live_camera_update_shake(LiveCamShakeState *camera) {
    f64 product;
    f64 damping;
    u32 i;

    if (camera->shake_active == 0) {
        camera->saved = camera->position;
    } else {
        if ((pause_flags & 0x50000000) == 0) {
            damping = 0.75;
            for (i = 0; i < 3; i++) {
                product = damping * camera->offset.values[i];
                camera->velocity.values[i] =
                    (camera->velocity.values[i] - product);
            }
            damping = 0.8;
            for (i = 0; i < 3; i++) {
                camera->velocity.values[i] =
                    (camera->velocity.values[i] * damping);
            }
            for (i = 0; i < 3; i++) {
                camera->offset.values[i] =
                    camera->offset.values[i] + camera->velocity.values[i];
            }
        }
        psvec_add(&camera->saved.values[0], &camera->offset.values[0], &camera->position.values[0]);
        if ((pause_flags & 0x50000000) == 0 && camera->timer > 0) {
            camera->timer--;
            if (camera->timer == 0) {
                live_camera_stop_shake();
            }
        }
    }
}

void live_camera_pick_next_shot(camera)
LiveCamPickState * camera;
{
    u8 mode_or_shot;
    f64 timer;
    u32 rnd;
    s16 shot;
    s16 first_car;
    u32 skip_flags;
    s32 car_rnd;
    mode_or_shot = (camera->pad_0)[0];
    if (mode_or_shot == 1 && (camera->flags & 0x80000) != 0) {
        mode_or_shot = 4;
        camera->next_shot = mode_or_shot;
        timer = camera->timer;
        if (timer > (210.0)) {
            camera->timer = 0;
        } else {
            camera->timer = 210;
        }
        return;
    } else {
        if (mode_or_shot == 0) {
            if ((camera->flags & 0x80000) == 0) {
                rnd = (game_rand_seed) * 0x676A4B6B + 13259;
                game_rand_seed = rnd;
                camera->next_shot = ((s32)((rnd >> 16) & 0x7FFF) % 4);
                shot = camera->shot;
                if ((s32)camera->next_shot == shot) {
                    camera->next_shot = (s16)((shot + 1) % 4);
                }
            } else {
                rnd = ((0x676A4B6B) * game_rand_seed) + 13259;
                game_rand_seed = rnd;
                camera->next_shot = ((s32)((rnd >> 16) & 0x7FFF) % 6);
                if (camera->next_shot >= 5) {
                    camera->next_shot = 4;
                }
                if (camera->next_shot == camera->shot) {
                    if (camera->next_shot == 4) {
                        s32 preset = (s16)(camera->shot_preset);
                        live_camera_init_course_shot( (LiveCamCourseInit *)(LiveCamPickState *)(camera));
                        if (preset == camera->next_shot_preset) {
                            camera->next_shot = ((camera->shot + 1) % 5);
                        }
                    } else {
                        camera->next_shot = ((camera->shot + 1) % 5);
                    }
                }
            }
        } else {
            rnd = (game_rand_seed) * 0x676A4B6B + 13259;
            game_rand_seed = rnd;
            camera->next_shot = ((s32)(((0x7FFF) & ((rnd >> 16)))) % 6);
            if (camera->next_shot == camera->shot) {
                camera->next_shot = ((camera->shot + 1) % 6);
            }
            if (camera->next_shot == 5) {
                camera->next_shot = 4;
            }
            if (camera->next_shot == 4) {
                if ((camera->flags & 0x80000) == 0) {
                    camera->next_shot = 3;
                }
                if ((camera->pad_0)[0] == 2) {
                    camera->next_shot = ((camera->shot + 1) % 3);
                }
            }
            if ((s8)camera_get_mode() == 6) {
                if (camera->next_shot == 2) {
                    camera->next_shot = ((camera->next_shot + 1) % 3);
                }
            }
        }
    }
    timer = camera->timer;
    if (timer > (210.0)) {
        camera->timer = 0;
    } else {
        camera->timer = 210;
    }
    if ((s8)camera_get_mode() == 6) {
        rnd = rand15();
        car_rnd = rnd;
        camera->car_index = (car_rnd % (s8)car_get_count());
        if ((car_get_flags(camera->car_index) & 0x1) == 0) {
            skip_flags = 0x8000880;
            if ((car_get_flags(camera->car_index) & skip_flags) != 0) {
                first_car = camera->car_index;
                do {
                    camera->car_index++;
                    if (camera->car_index >= (s8)car_get_count()) {
                        camera->car_index = 0;
                    }
                    if (camera->car_index < 0) {
                        camera->car_index = (s8)car_get_count() - 1;
                    }
                } while ((car_get_flags(camera->car_index) & skip_flags) != 0 && (s32)first_car != camera->car_index);
                if ((s32)first_car == camera->car_index) {
                    camera_set_forced_view_count(1);
                    camera_set_first_view_car(camera->car_index);
                    camera_set_type(0, 0);
                    camera_set_first_view_car(camera->car_index);
                    camera_set_forced_view_count(0);
                    return;
                }
            }
        }
        camera->selected_car_index = camera->car_index;
    }
}

/* GFZJ01 reads the packed live-camera table fields directly; the other releases pass them through tv_scale_frame_count. */
#if VERSION == VERSION_JPN
static inline u32 LIVECAM_SCALE_FRAMES(u32 x) {
    return x;
}
#else
#define LIVECAM_SCALE_FRAMES(x) tv_scale_frame_count(x)
#endif

void live_camera_calc_table_duration() {
    LiveCamTableEntry *obj;
    u32 i;
    u32 count;

    live_camera_table_duration = 0;
    count = live_camera_table_num;
    obj = live_camera_table;
    i = 0;
    while (i < count) {
        live_camera_table_duration += LIVECAM_SCALE_FRAMES(obj->duration);
        i++;
        obj++;
    }
}

u32 live_camera_get_table_duration(void) {
    return live_camera_table_duration;
}

void live_camera_advance_table(LiveCamTableState *self) {
    LiveCamTableEntry *base;
    u32 count;
    u32 off;

    count = live_camera_table_num;
    base = live_camera_table;

    if (self->timer == 0) {
        self->table_index++;
        off = self->table_index * 0x54;
        if (self->table_index < count) {
            self->timer = LIVECAM_SCALE_FRAMES(*(u32 *)((u8 *)base + off));
            self->next_shot = 5;
            self->next_shot_preset = self->table_index;
            self->car_index = 0;
            self->shot_changed = 1;
        }
        return;
    }
    self->shot_changed = 0;
}


void live_camera_init_stage_shot(LiveCamStageInit *shot) {
    LiveCamTableEntry *e;
    LiveCamFrameCopy t;
    u32 n;
    f32 a;

    e = &live_camera_table[shot->shot_preset];
    t = e->from;

    n = LIVECAM_SCALE_FRAMES(e->duration);

    live_camera_shot_ease.t = 0.0f;
    live_camera_shot_ease.unread_float = 1.0f;
    live_camera_shot_ease.speed = 0.0f;
    live_camera_shot_ease.accel = 1.0f / ((n * n) >> 2);
    a = n;
    live_camera_shot_ease.duration = a;
    live_camera_shot_ease.time_left = a;

    shot->timer = LIVECAM_SCALE_FRAMES(e->duration);

    shot->pos_x = t.pos_x;
    shot->pos_y = t.pos_y;
    shot->pos_z = t.pos_z;
    shot->intr_x = t.intr_x;
    shot->intr_y = t.intr_y;
    shot->intr_z = t.intr_z;
    shot->roll = t.roll;
    shot->pers = t.pers;
}



/* one keyframe endpoint: position/target pair plus fov and roll */
typedef struct {
    u32 flags;
    LiveCamStageVec pos;
    LiveCamStageVec intr;
    f32 pers;
    s16 roll;
    s16 pad_22;
} LiveCamFrame;

/* live_camera_table element, 0x54 bytes */
typedef struct {
    u32 duration;
    f32 rate;
    LiveCamFrame from;
    LiveCamFrame to;
    s16 ease_mode;
    s16 pad_52;
} LiveCamKey;

void live_camera_update_stage_shot(LiveCamStageUpdate *cam) {
    LiveCamKey *key;
    s32 count;
    s32 last;
    u32 raw;
    LiveCamFrame from;
    LiveCamFrame to;
    f32 t;

    raw = live_camera_table_num;
    key = &((LiveCamKey *)live_camera_table)[cam->shot_preset];
    if (cam->mode == 3) {
        count = (s16)raw;
        if (game_is_menu_open() == 0) {
            if ((pad_buttons[0].pressed.analog >> 1) & 1) {
                cam->next_shot_preset++;
            }
            if (pad_buttons[0].pressed.analog & 1) {
                cam->next_shot_preset--;
            }
            last = count - 1;
            if (cam->next_shot_preset > last) {
                cam->next_shot_preset = 0;
            }
            if (cam->next_shot_preset < 0) {
                cam->next_shot_preset = last;
            }
        }
    }
    if (cam->timer != 0) {
        from = key->from;
        to = key->to;
        switch (key->ease_mode) {
        case 0:
            t = 1.0 - (f32)cam->timer / (s32)LIVECAM_SCALE_FRAMES(key->duration);
            mathutil_vec_lerp(&from.pos, &to.pos, &cam->pos, t);
            mathutil_vec_lerp(&from.intr, &to.intr, &cam->intr, t);
            cam->pers = from.pers + (f32)(t * (to.pers - from.pers));
            cam->roll = from.roll + (s16)(t * (to.roll - from.roll));
            break;
        case 3:
            live_camera_shot_ease.time_left -= 1.0f;
            if (live_camera_shot_ease.time_left < live_camera_shot_ease.duration / 2.0f) {
                live_camera_shot_ease.speed -= live_camera_shot_ease.accel;
            } else {
                live_camera_shot_ease.speed += live_camera_shot_ease.accel;
            }
            t = (live_camera_shot_ease.t += live_camera_shot_ease.speed);
            mathutil_vec_lerp(&from.pos, &to.pos, &cam->pos, t);
            mathutil_vec_lerp(&from.intr, &to.intr, &cam->intr, t);
            cam->pers = from.pers + (f32)(t * (to.pers - from.pers));
            cam->roll = from.roll + (s16)(t * (to.roll - from.roll));
            break;
        case 2:
            mathutil_vec_lerp(&cam->pos, &to.pos, &cam->pos, key->rate);
            mathutil_vec_lerp(&cam->intr, &to.intr, &cam->intr, key->rate);
            cam->pers = cam->pers + (f32)(key->rate * (to.pers - cam->pers));
            cam->roll = cam->roll + (s32)(key->rate * (to.roll - cam->roll));
            break;
        }
    }
}

/* one livecam_N.bin record (0x28 bytes); live_camera_load_data loads them to live_camera_course_records */

/* index of the point nearest pos.
 * REVIEW NOTE: inferred helper, shared by live_camera_init_course_shot and live_camera_update_course_shot, which repeat this loop instruction for instruction. */
static inline s32 live_camera_nearest_point(Vec3 *pos, Vec3 *points, u32 count) {
    s32 best;
    Vec3 *b;
    u32 i;
    f32 d;
    f32 bestd;

    best = 0;
    bestd = mathutil_vec_distance_sq(&points[0], pos);
    for (i = 1, b = &points[1]; i < count; b++, i++) {
        d = mathutil_vec_distance_sq(b, pos);
        if (!(bestd < d)) {
            bestd = d;
            best = i;
        }
    }
    return best;
}

void live_camera_init_course_shot(LiveCamCourseInit *cam) {
    LiveCamRecord *rec;
    u32 nrec;
    u32 i;
    Vec3 *ball;
    s32 n;
    s32 best;
    s32 *p;
    LiveCamRecord *r;
    f32 d;
    Vec3 target;
    Vec3 here;
    Vec3 pos;
    s32 list[20];
    u8 mode;

    live_camera_unread_s32_one = 1;
    rec = &(r = live_camera_course_records)[cam->shot_preset];
    mode = cam->mode;
    if (mode == 5 || mode <= 1 || mode == 2) {
        nrec = live_camera_course_record_num;
        car_get_pos(cam->car_index, &here);  /* retail fetches this position and never reads it */
        /* REVIEW NOTE: i holds the point count before it is the record index below; inferred from the registers (retail
         * copies n's zero to i, which a separate count variable does not give). live_camera_update_course_shot does the same. */
        i = live_camera_ball_point_num;
        ball = live_camera_ball_points;
        car_get_pos(cam->car_index, &pos);
        /* the ball point nearest the followed machine */
        best = live_camera_nearest_point(&pos, ball, i);
        /* n is first the changed flag, then the count of tied records; mode becomes the none-found flag */
        n = 0;
        if (live_camera_nearest_ball_point != best) {
            live_camera_nearest_ball_point = best;
            n = 1;
        }
        if (n) {
            /* pick one of the records tied to that point at random */
            n = 0;
            p = list;
            mode = 1;
            for (i = 0; i < nrec; r++, i++) {
                if (best == r->point_index) {
                    *p = i;
                    mode = 0;
                    p++;
                    n++;
                }
            }
            if (mode) {
                live_camera_course_record = 0;
            } else {
                game_rand_seed = game_rand_seed * 0x676A4B6B + 0x33CB;
                live_camera_course_record = list[((game_rand_seed >> 16) & 0x7FFF) % n];
            }
            cam->shot_changed = 1;
        }
        cam->next_shot_preset = live_camera_course_record;
        cam->flags |= 0x200000;
    }
    car_get_pos(cam->car_index, &target);
    car_get_ground_normal(cam->car_index, (V3 *)(Vec3 *)(&cam->up_vec));
    cam->pos = rec->pos;
    if (rec->kind == 3) {
        cam->intr = rec->target_pos;
    } else {
        cam->intr = target;
    }
    live_camera_course_record_kind = rec->kind;
    cam->roll = rec->roll;
    cam->pers = rec->pers;
    d = mathutil_vec_distance_sq(&cam->pos, &target);
    live_camera_prev_car_dist_sq = d;
    live_camera_min_car_dist_sq = d;
    switch (rec->kind) {
    case 1:
    case 2:
    case 5:
        cam->hold_timer = 180;
        break;
    case 4:
        cam->hold_timer = 200;
        live_camera_shot_ease.t = 0.0f;
        live_camera_shot_ease.unread_float = 1.0f;
        live_camera_shot_ease.speed = 0.0f;
        live_camera_shot_ease.accel = 0.0001f;
        live_camera_shot_ease.duration = 200.0f;
        live_camera_shot_ease.time_left = 200.0f;
        break;
    default:
        cam->hold_timer = 120;
        break;
    }
}

/* one livecam_N.bin record (0x28 bytes) */

#define RAND_FLOAT() ((s32)((game_rand_seed = game_rand_seed * 0x676A4B6B + 0x33CB) >> 16 & 0x7FFF) / 32767.0f)

static const Vec3 live_camera_zero = {0.0f, 0.0f, 0.0f};

static inline void live_camera_ease_vec_slow(Vec3 *cur, Vec3 *target, f32 t) {
    cur->x = cur->x + (f32)(t * (0.01f * (target->x - cur->x)));
    cur->y = cur->y + (f32)(t * (0.01f * (target->y - cur->y)));
    cur->z = cur->z + (f32)(t * (0.01f * (target->z - cur->z)));
}
/* Shakes the camera when it passes close to the point at distance d. The two scratch vectors belong to the caller's frame. */
static void live_camera_shake_if_near(f32 d, Vec3 *noise, Vec3 *shake) {
    if (d < 7.0f) {
        *noise = live_camera_zero;
        noise->x = RAND_FLOAT();
        noise->y = RAND_FLOAT();
        noise->z = RAND_FLOAT();
        *shake = *noise;
        mathutil_vec_set_len(shake, shake, CLAMP_LOW_FIRST(0.875 + -0.125f * d, 0.0, 0.5));
        live_camera_set_shake((30.0f * (1.0f + RAND_FLOAT())), (const f32 *)(Vec3 *)shake);
    }
}

void live_camera_update_course_shot(LiveCamCourseUpdate *cam) {
    s32 j;
    LiveCamRecord *rec;
    u32 raw;
    s32 count;
    s32 last;
    u32 nrec;
    u8 flag;
    u32 i;
    Vec3 *ball;
    s32 n;
    s32 best;
    s32 *p;
    LiveCamRecord *r;
    f32 d;
    u16 point;
    s32 list[20];
    Vec3 target;
    Vec3 here;
    Vec3 shake_noise;
    Vec3 car_pos;
    Vec3 shake;
    Vec3 pos;

    raw = live_camera_course_record_num;
    rec = &live_camera_course_records[cam->shot_preset];
    live_camera_course_record_kind = rec->kind;
    switch (cam->mode) {
    case 3:
        count = (s16)raw;
        if (game_is_menu_open() == 0) {
            /* REVIEW NOTE: one flag local for both buttons and for the none-found test below; inferred from the registers */
            flag = (pad_buttons[0].pressed.analog >> 1) & 1;
            if (flag) {
                cam->next_shot_preset++;
            }
            flag = pad_buttons[0].pressed.analog & 1;
            if (flag) {
                cam->next_shot_preset--;
            }
            last = count - 1;
            if (cam->next_shot_preset > last) {
                cam->next_shot_preset = 0;
            }
            if (cam->next_shot_preset < 0) {
                cam->next_shot_preset = last;
            }
        }
        break;
    case 1:
    case 2:
    case 5:
        if (cam->hold_timer != 0) {
            cam->hold_timer -= live_camera_time_step;
            if (cam->hold_timer == 0) {
                cam->flags &= ~0x200000;
            }
        }
        nrec = live_camera_course_record_num;
        r = live_camera_course_records;
        car_get_pos(cam->car_index, (Vec3 *)(void *)(&here));
        i = live_camera_ball_point_num;
        ball = live_camera_ball_points;
        car_get_pos(cam->car_index, (Vec3 *)(void *)(&pos));
        best = live_camera_nearest_point(&pos, ball, i);
        n = 0;
        if (live_camera_nearest_ball_point != best) {
            live_camera_nearest_ball_point = best;
            n = 1;
        }
        if (n) {
            n = 0;
            p = list;
            flag = 1;
            for (i = 0; i < nrec; r++, i++) {
                if (best == r->point_index) {
                    *p = i;
                    flag = 0;
                    p++;
                    n++;
                }
            }
            if (flag) {
                live_camera_course_record = 0;
            } else {
                game_rand_seed = game_rand_seed * 0x676A4B6B + 0x33CB;
                live_camera_course_record = list[((game_rand_seed >> 16) & 0x7FFF) % n];
            }
            cam->shot_changed = 1;
        }
        point = live_camera_course_record;
        if (point != cam->shot_preset && !(cam->flags & 0x200000)) {
            cam->next_shot_preset = point;
        }
        break;
    }
    car_get_pos(cam->car_index, (Vec3 *)(void *)(&target));
    switch (rec->kind) {
    case 0:
        live_camera_stop_shake();
        cam->intr = target;
        d = mathutil_vec_distance_sq(&cam->pos, &target);
        if (d > live_camera_prev_car_dist_sq) {
            cam->pers = cam->pers + (f64)(0.02 * (65.0 - cam->pers) * PPC_ABS(live_camera_time_step));
        } else if (d != live_camera_prev_car_dist_sq) {
            cam->pers = cam->pers + (f64)(0.05 * (10.0 - cam->pers) * PPC_ABS(live_camera_time_step));
        }
        live_camera_prev_car_dist_sq = d;
        break;
    case 3:
        for (j = 0; j < car_get_count(); j++) {
            car_get_pos(j, (Vec3 *)(void *)(&car_pos));
            d = mathutil_vec_distance_sq(&cam->pos, &car_pos);
            d = mathutil_sqrt(d);
            live_camera_shake_if_near(d, &shake_noise, &shake);
        }
        break;
    case 1:
    case 2:
    case 4:
    case 5:
        live_camera_stop_shake();
        if (rec->kind == 4) {
            live_camera_shot_ease.time_left -= 1.0f;
            if (live_camera_shot_ease.time_left < live_camera_shot_ease.duration / 2.0f) {
                live_camera_shot_ease.speed -= live_camera_shot_ease.accel;
            } else {
                live_camera_shot_ease.speed += live_camera_shot_ease.accel;
            }
            live_camera_shot_ease.t += live_camera_shot_ease.speed;
            mathutil_vec_lerp(&rec->pos, &rec->target_pos, &cam->pos, live_camera_shot_ease.t);
        } else {
            live_camera_ease_vec_slow(&cam->pos, &rec->target_pos, live_camera_time_step);
        }
        cam->intr = target;
        d = mathutil_vec_distance_sq(&cam->pos, &target);
        live_camera_min_car_dist_sq = MIN(live_camera_min_car_dist_sq, d);
        if (rec->kind == 5) {
            break;
        }
        if (rec->kind == 1) {
            cam->pers = cam->pers + (f64)(0.05 * (4.0 - cam->pers) * PPC_ABS(live_camera_time_step));
            if (cam->pers <= 4.0) {
                cam->pers = 4.0f;
            }
        } else if (d > live_camera_min_car_dist_sq) {
            cam->pers = cam->pers + (f64)(0.05 * (65.0 - cam->pers) * PPC_ABS(live_camera_time_step));
        } else {
            cam->pers = cam->pers + (f64)(0.05 * (10.0 - cam->pers) * PPC_ABS(live_camera_time_step));
        }
        break;
    }
}

static inline void live_camera_set_offset_roll_pers(LiveCamOffsetInit *c, LiveCameraSpot *base, s32 index)
{
    u8 *row = (u8 *)base;
    LiveCameraSpot *entry;

    row += index << 4;
    entry = (LiveCameraSpot *)row;
    c->roll = entry->roll;
    c->pers = 55.0f;
}
static inline void live_camera_ease_vec(V3 *cur, V3 *target, f32 t) {
    cur->x = cur->x + (f32)(t * (0.05f * (target->x - cur->x)));
    cur->y = cur->y + (f32)(t * (0.05f * (target->y - cur->y)));
    cur->z = cur->z + (f32)(t * (0.05f * (target->z - cur->z)));
}
void live_camera_init_offset_shot(LiveCamOffsetInit *c)
{
    V3 b;
    V3 a;
    u32 r;
    u32 state;

    if (c->mode == 5 || c->mode <= 1 || c->mode == 2) {
        state = (game_rand_seed) * 0x676a4b6b + 0x33cb;
        game_rand_seed = state;
        r = (state >> 16) & 0x7fff;
        c->next_shot_preset = r % 6;
        c->shot_preset = r % 6;
    }
    car_get_body_mtx(c->car_index, c->follow_mtx);
    car_get_pos(c->car_index, (Vec3 *)(void *)(&a));
    mathutil_mtxA_set_3x3(c->follow_mtx);
    mathutil_mtxA_set_translate((Vec3 *)(void *)&a);
    mathutil_mtxA_tf_point(&live_camera_offset_shot_positions[c->shot_preset].offset, c->pos);
    c->intr = a;
    car_get_ground_normal(c->car_index, (V3 *)(void *)(&b));
    live_camera_ease_vec((V3 *)&c->up_vec_x, &b, live_camera_time_step);
    {
        LiveCameraSpot *base = live_camera_offset_shot_positions;
        live_camera_set_offset_roll_pers(c, base, c->shot_preset);
    }
}

void live_camera_update_offset_shot(LiveCam *cam) {
    Vec3f car_pos;
    f32 car_body_mtx[3][4];
    Vec3f ground_normal;
    Vec3f sweep_end;
    Vec3f hit_normal;
    s32 nearest_sect;
    f32 sect_param;

    if (cam->mode == 3 && game_is_menu_open() == 0) {
        if ((pad_buttons[0].pressed.analog >> 1) & 1) {
            cam->next_shot_preset++;
        }
        if (pad_buttons[0].pressed.analog & 1) {
            cam->next_shot_preset--;
        }
        if (cam->next_shot_preset > 5) {
            cam->next_shot_preset = 0;
        }
        if (cam->next_shot_preset < 0) {
            cam->next_shot_preset = 5;
        }
    }

    car_get_pos(cam->car_index, (Vec3 *)(void *)(&car_pos));
    car_get_body_mtx(cam->car_index, car_body_mtx);
    car_get_ground_normal(cam->car_index, (V3 *)(void *)(&ground_normal));
    mathutil_mtxA_set_3x3(car_body_mtx);

    mathutil_mtxA_set_translate((Vec3 *)(void *)&car_pos);
    mathutil_mtxA_tf_point(&live_camera_offset_shot_positions[cam->shot_preset].offset, cam->pos);

    cam->intr = car_pos;

    live_camera_ease_vec((V3 *)&cam->up_vec, (V3 *)&ground_normal, live_camera_time_step);

    mathutil_mtxA_push();
    nearest_sect = coli_find_nearest_sect(cam->pos, &sect_param);
    sweep_end = cam->intr;
    coli_sweep_course(cam->pos, (LiveCamColiVec *)(void *)(&sweep_end), &sect_param, &hit_normal, 0x40005, &nearest_sect, 1, 0, 0, 0);
    mathutil_mtxA_pop();
}

/* LOST CODE (docs/LOST_CODE.md): the function that used these four numbers is gone. Nothing shows what it did.
 * STRIPPED-FUNCTION STAND-IN, not original code: retail .rodata 0x130..0x14F (17.0, -1.0, 0.4f, 0.4) is read by no function of
 * the TU: it belongs to code the link removed. This stub (stripped too) puts those literals at their retail offsets. */
static void live_camera_layout_rodata_doubles(f64 *d, f32 *f) { d[0] = 17.0; d[1] = -1.0; *f = 0.4f; d[2] = 0.4; }

void live_camera_init_mounted_shot(LiveCamMountedInit *c)
{
    V3 pos;
    u32 state;
    u32 r;

    if (c->mode == 5 || c->mode <= 1 || c->mode == 2) {
        state = game_rand_seed * 0x676a4b6b + 0x33cb;
        game_rand_seed = state;
        r = (state >> 16) & 0x7fff;
        c->next_shot_preset = r % 20;
        c->shot_preset = r % 20;
    }
    c->unread_half_a = 2;
    {
        V3 v = {0.0f, 0.0f, 0.0f};

        c->local_pos = v;
    }
    c->unread_half_b = 0;
    live_camera_cleared_f32_a = 0.0f;
    live_camera_cleared_f32_b = 0.0f;
    car_get_ground_normal(c->car_index, &c->up_vec);
    car_get_body_mtx(c->car_index, c->follow_mtx);
    c->pers = 55.0f;
    car_get_pos(c->car_index, &pos);
    if (live_camera_mounted_shot_presets[c->shot_preset].use_model_mtx != 0) {
        car_get_model_mtx(c->car_index, c->follow_mtx);
        mathutil_mtxA_from_mtx(c->follow_mtx);
        mathutil_mtxA_tf_point(&live_camera_mounted_shot_presets[c->shot_preset], c->pos);
    }
}



void live_camera_update_mounted_shot(LcState *state) {
    LcMtx mtx;
    LcVec pos;
    LcVec target;
    u32 hit_normal[3];
    u32 id;
    u32 sect_ratio;
    f32 v;

    if (state->mode == 3 && game_is_menu_open() == 0) {
        if ((pad_buttons[0].pressed.analog >> 1) & 1) {
            state->next_shot_preset++;
        }
        if (pad_buttons[0].pressed.analog & 1) {
            state->next_shot_preset--;
        }
        if (state->next_shot_preset > 19) {
            state->next_shot_preset = 0;
        }
        if (state->next_shot_preset < 0) {
            state->next_shot_preset = 19;
        }
    }
    car_get_pos(state->car_index, &pos);
    if (live_camera_mounted_shot_presets[state->shot_preset].use_model_mtx != 0) {
        car_get_model_mtx(state->car_index, &mtx);
        mathutil_mtxA_from_mtx(&mtx);
        mathutil_mtxA_to_mtx(&state->follow_mtx);
    } else {
        car_get_body_mtx(state->car_index, &mtx);
        mathutil_mtx_nlerp_rotation(0.2f, &state->follow_mtx, &mtx, &state->follow_mtx);
        mathutil_mtxA_set_3x3(&state->follow_mtx);
        mathutil_mtxA_set_translate((Vec3 *)&pos);
    }
    mathutil_mtxA_tf_point(&live_camera_mounted_shot_presets[state->shot_preset].pos, &state->pos);
    mathutil_mtxA_tf_point(&live_camera_mounted_shot_presets[state->shot_preset].intr, &state->intr);
    v = 0.0f;
    mathutil_mtxA_tf_vec_xyz(&state->up_vec_x, v, 1.0f, v);
    state->roll = live_camera_mounted_shot_presets[state->shot_preset].roll - mathutil_atan2(state->up_vec_x, state->up_vec_y);
    mathutil_mtxA_push();
    id = coli_find_nearest_sect(&state->pos, &sect_ratio);
    target = state->intr;
    coli_sweep_course(&state->pos, &target, &sect_ratio, hit_normal, 0x40005, &id, 1, 0, 0, 0);
    mathutil_mtxA_pop();
}

            /* 32 bytes */

void live_camera_init_sweep_shot(LiveCamSweepInit *camera) {
    Vec3 first;
    Vec3 second;
    u8 mode = camera->mode;

    if (mode == 5 || mode <= 1 || mode == 2) {
        u32 value;
        u32 next = game_rand_seed * 0x676A4B6Bu + 0x33CB;
        s16 result;

        value = (next << 1) >> 17;
        result = (value % 9);
        game_rand_seed = next;
        camera->next_shot_preset = result;
        camera->shot_preset = result;
    }

    car_get_pos(camera->car_index, (Vec3 *)(void *)(&first));
    car_get_body_mtx(camera->car_index, &camera->follow_mtx);
    car_get_ground_normal(camera->car_index, (V3 *)(void *)(&camera->up_vec));

    camera->local_pos = live_camera_sweep_shot_presets[camera->shot_preset].start_pos;

    mathutil_mtxA_set_translate(&first);

    mathutil_mtxA_set_3x3(&camera->follow_mtx);
    mathutil_mtxA_tf_point(&camera->local_pos, &camera->pos);
    mathutil_mtxA_rigid_inv_tf_vec(&camera->up_vec, &second);

    camera->intr = first;
    camera->roll = (s16)-mathutil_atan2(second.x, second.y);
    camera->pers = 55.0f;
}

/* local view of the live camera record, fields as this function uses them */

/* moves dst toward src by rate * f of the difference, per component */
static inline void live_camera_ease_vec_by_rate(LiveCamSweepVec *dst, f32 *src, f32 rate, f32 f) {
    dst->x = dst->x + f * (rate * (src[0] - dst->x));
    dst->y = dst->y + f * (rate * (src[1] - dst->y));
    dst->z = dst->z + f * (rate * (src[2] - dst->z));
}

void live_camera_update_sweep_shot(LiveCamSweepUpdate *cam) {
    f32 mtx[3][4];
    LiveCamSweepVec pos;
    LiveCamSweepVec up;
    LiveCamSweepVec target;
    LiveCamSweepVec hit;
    u32 id;
    u32 buf;

    if (cam->mode == 3 && game_is_menu_open() == 0) {
        if ((pad_buttons[0].pressed.analog >> 1) & 1) {
            cam->next_shot_preset++;
        }
        if (pad_buttons[0].pressed.analog & 1) {
            cam->next_shot_preset--;
        }
        if (cam->next_shot_preset > 8) {
            cam->next_shot_preset = 0;
        }
        if (cam->next_shot_preset < 0) {
            cam->next_shot_preset = 8;
        }
    }

    car_get_body_mtx(cam->car_index, mtx);
    live_camera_ease_vec_by_rate(&cam->local_pos, &live_camera_sweep_shot_presets[cam->shot_preset].end_pos_x, live_camera_sweep_shot_presets[cam->shot_preset].rate,
                      live_camera_time_step);
    car_get_pos(cam->car_index, (Vec3 *)(void *)(&pos));
    mathutil_mtxA_set_3x3(mtx);
    mathutil_mtxA_set_translate((Vec3 *)&pos);
    mathutil_mtxA_tf_point(&cam->local_pos, &cam->pos);
    cam->intr = pos;
    car_get_ground_normal(cam->car_index, (V3 *)(void *)(&up));
    live_camera_ease_vec_by_rate(&cam->up_vec, &up.x, 0.05f, live_camera_time_step);
    mathutil_mtxA_push();
    id = ((u32)coli_find_nearest_sect( (Vec3 *)(LiveCamSweepVec *)(&cam->pos), (f32 *)(u32 *)(&buf)));
    target = cam->intr;
    coli_sweep_course( (void *)(LiveCamSweepVec *)(&cam->pos), (LiveCamColiVec *)(LiveCamSweepVec *)(&target), (void *)(u32 *)(&buf), (void *)(LiveCamSweepVec *)(&hit), 0x40005, (void *)(u32 *)(&id), 1, 0, 0, 0);
    mathutil_mtxA_pop();
}

#ifndef REL_MAIN_REL_LIVE_CAMERA_H
#define REL_MAIN_REL_LIVE_CAMERA_H
#ifndef REL_MAIN_REL_GLOBALS_H
#define REL_MAIN_REL_GLOBALS_H

#endif  // REL_MAIN_REL_GLOBALS_H

// (((u8 *)&live_camera_shot_init_funcs)): .data size 0x44, 2 refs from live_camera.c (own data block)

#endif  // REL_MAIN_REL_LIVE_CAMERA_H

/* end rel/main_rel/live_camera.h */

/* Squared distance between two points. */
static inline f32 live_camera_dist_sq(LiveCamRivalVec *a, LiveCamRivalVec *b) {
    f32 x = a->x;
    f32 y = a->y;
    f32 z = a->z;
    x -= b->x;
    y -= b->y;
    z -= b->z;
    return mathutil_sum_of_sq_3(x, y, z);
}

typedef void (*LiveCamRivalShotFunc)(LiveCamRivalInit *, void *);

// Write a translation into the current (locked-cache) matrix.

// Pick the car nearest to the viewed one, sit on it and look back at the viewed car.
void live_camera_init_rival_shot(LiveCamRivalInit *cam) {
    u8 mtx[0x30];
    LiveCamRivalInitVec target;
    LiveCamRivalInitVec point;
    f32 best;
    f32 dist_sq;
    u32 i;

    if ((s8)car_get_count() == 1) {
        live_camera_pick_next_shot(cam);
    }
    if (cam->mode == 5 || cam->mode <= 1 || cam->mode == 2) {
        cam->shot_preset = cam->next_shot_preset = rand15() % 2;
    }
    car_get_pos(cam->car_index, (Vec3 *)(void *)(&target));
    if (cam->car_index == (s32)live_camera_rival_car) {
        live_camera_rival_car = (s32)(live_camera_rival_car + 1) % (s8)car_get_count();
    }
    car_get_pos(live_camera_rival_car, (Vec3 *)(void *)(&point));
    best = live_camera_dist_sq((LiveCamRivalVec *)&point, (LiveCamRivalVec *)&target);
    for (i = 0; i < (s8)car_get_count(); i++) {
        if (i != cam->car_index) {
            car_get_pos(i, (Vec3 *)(void *)(&point));
            dist_sq = live_camera_dist_sq((LiveCamRivalVec *)&point, (LiveCamRivalVec *)&target);
            if (!(best < dist_sq)) {
                best = dist_sq;
                live_camera_rival_car = i;
            }
        }
    }
    if (best > 5000.0f) {
        cam->next_shot = 0;
        cam->shot_changed = 1;
        ((LiveCamRivalShotFunc *)(((u8 *)&live_camera_shot_init_funcs)))[cam->next_shot](cam, (((u8 *)&live_camera_shot_init_funcs)));
        return;
    }
    car_get_body_mtx(live_camera_rival_car, mtx);
    mathutil_mtx_copy(mtx, cam->follow_mtx);
    car_get_pos(live_camera_rival_car, (Vec3 *)(void *)(&point));
    mathutil_mtxA_set_3x3(mtx);
    mathutil_mtxA_set_translate((Vec3 *)&point);
    {
        LiveCamRivalInitVec up = {0.0f, 1.5f, 0.0f};

        mathutil_mtxA_tf_point( (void *)(LiveCamRivalInitVec *)(&up), (void *)(LiveCamRivalInitVec *)(&cam->pos));
    }
    cam->intr = target;
}



/* The point to track, falling back to the camera's own look-at point. */
static inline LiveCamRivalVec live_camera_get_point_or_interest(LiveCamRivalUpdate *cam, LiveCamRivalVec *p) {
    LiveCamRivalVec v;

    if (p == NULL) {
        v = cam->intr;
    } else {
        v = *p;
    }
    return v;
}

void live_camera_update_rival_shot(LiveCamRivalUpdate *cam) {
    u8 mtx[0x30];
    LiveCamRivalVec target;
    LiveCamRivalVec pt;
    LiveCamRivalVec up;
    LiveCamRivalVec offset;
    LiveCamRivalVec a;
    LiveCamRivalVec b;
    LiveCamRivalVec pos;
    LiveCamRivalVec out;
    s16 rot[4];
    u32 handle;
    u32 info;
    f32 dist_sq;
    f32 t;
    f64 h;

    car_get_pos(cam->car_index, (Vec3 *)(void *)(&target));
    car_get_pos(live_camera_rival_car, (Vec3 *)(void *)(&pt));
    car_get_body_mtx(live_camera_rival_car, mtx);
    dist_sq = live_camera_dist_sq(&target, &pt);
    mathutil_mtx_nlerp_rotation(0.2f, cam->follow_mtx, mtx, cam->follow_mtx);

    switch (cam->mode) {
    case 3:
        if (cam->mode == 3 && game_is_menu_open() == 0) {
            if ((pad_buttons[0].pressed.analog >> 1) & 1) {
                cam->next_shot_preset++;
            }
            if (pad_buttons[0].pressed.analog & 1) {
                cam->next_shot_preset--;
            }
            if (cam->next_shot_preset > 1) {
                cam->next_shot_preset = 0;
            }
            if (cam->next_shot_preset < 0) {
                cam->next_shot_preset = 1;
            }
        }
        if (dist_sq > 5000.0f) {
            cam->next_shot = 0;
            cam->shot_changed = 1;
        }
        break;
    case 0:
    case 1:
    case 2:
    case 5:
        if (dist_sq > 20000.0f) {
            cam->next_shot = 2;
            cam->shot_changed = 1;
        }
        break;
    case 4:
    case 6:
        break;
    }

    switch (cam->shot_preset) {
    case 0:
        mathutil_mtxA_set_translate((Vec3 *)&pt);
        mathutil_mtxA_set_3x3(mtx);
        {
            LiveCamRivalVec v = {0.0f, 2.5f, 5.0f};
            offset = v;
        }
        mathutil_mtxA_tf_point( (void *)(LiveCamRivalVec *)(&offset), (void *)(LiveCamRivalVec *)(&cam->pos));
        cam->pers = 45.0f;
        break;
    case 1:
    case 3:
    case 4:
        mathutil_mtxA_set_translate((Vec3 *)&pt);
        mathutil_mtxA_set_3x3(mtx);
        mathutil_calc_look_at_euler( (Vec3 *)(LiveCamRivalVec *)(&pt), (Vec3 *)(LiveCamRivalVec *)(&target), rot);
        mathutil_mtxA_rotate_y(rot[1]);
        mathutil_mtxA_rotate_x(rot[0]);
        t = CLAMP_LOW_FIRST(dist_sq / 1000.0, 0.0, 1.0);
        {
            LiveCamRivalVec v = {0.0f, 0.0f, -3.0f};
            a = v;
        }
        a.y = 2.5 + t;
        offset = a;
        if (cam->shot_preset == 3) {
            LiveCamRivalVec v = {0.0f, 0.0f, 0.0f};
            b = v;
            h = t / 2.0;
            b.y = h - 0.3;
            b.z = 2.0 + t;
            offset = b;
        }
        if (cam->shot_preset == 4) {
            LiveCamRivalVec v = {0.0f, -0.3f, 1.0f};
            offset = v;
        }
        mathutil_mtxA_tf_point( (void *)(LiveCamRivalVec *)(&offset), (void *)(LiveCamRivalVec *)(&cam->pos));
        cam->pers = 55.0f;
        break;
    default:
        mathutil_mtxA_from_translate(&pt);
        cam->pos = pt;
        cam->pers = 55.0f;
        break;
    }

    cam->intr = target;
    car_get_ground_normal(live_camera_rival_car, (V3 *)(void *)(&up));
    live_camera_ease_vec_slow((Vec3 *)&cam->up_vec, (Vec3 *)&up, live_camera_time_step);
    cam->roll = -mathutil_atan2(cam->up_vec.x, cam->up_vec.y);
    mathutil_mtxA_push();
    handle = ((u32)coli_find_nearest_sect( (Vec3 *)(void *)(&cam->pos), (f32 *)(void *)(&info)));
    pos = live_camera_get_point_or_interest(cam, &pt);
    coli_sweep_course(&cam->pos, (LiveCamColiVec *)(LiveCamRivalVec *)(&pos), &info, &out, 0x40005, &handle, 1, 0, 0, 0);
    mathutil_mtxA_pop();
}

// Prints the live-camera status text for the current camera event.
void live_camera_preload_data(s32 course_id) {
    char buf[0x74];

    av_file_change_dir(live_camera_str_cam_dir);
    if (mode_current == MD_TITLE) {
        sprintf(buf, live_camera_str_stage_demo_bin_format, course_id);
        if (load_queue_file(buf, 1) == -1) {
            sprintf(buf, live_camera_str_stage_demo_1_bin);
            load_queue_file(buf, 1);
        }
    } else if (mode_current == MD_WINNING) {
        if (game_race_result.flags & 2) {
            switch (game_race_result.player_count) {
            case 4:
                sprintf(buf, live_camera_str_stage_50_4p_bin);
                break;
            case 3:
                sprintf(buf, live_camera_str_stage_50_3p_bin);
                break;
            case 2:
                sprintf(buf, live_camera_str_stage_50_2p_bin);
                break;
            default:
                sprintf(buf, live_camera_str_stage_50_2p_bin);
                break;
            }
        } else {
            sprintf(buf, live_camera_str_stage_demo_50_end_bin);
        }
        load_queue_file(buf, 1);
    } else {
        sprintf(buf, live_camera_str_stage_bin_format, course_id);
        if (load_queue_file(buf, 1) == -1) {
            sprintf(buf, live_camera_str_stage_1_bin);
            load_queue_file(buf, 1);
        }
    }
    if (course_id == 0x32) {
        av_file_change_dir(live_camera_str_parent_dir);
        return;
    }
    sprintf(buf, live_camera_str_bin_format, course_id);
    if (load_queue_file(buf, 1) == -1) {
        sprintf(buf, live_camera_str_1_bin);
        load_queue_file(buf, 1);
    }
    sprintf(buf, live_camera_str_ball_bin_format, course_id);
    if (load_queue_file(buf, 1) == -1) {
        sprintf(buf, live_camera_str_ball_1_bin);
        load_queue_file(buf, 1);
    }
    av_file_change_dir(live_camera_str_parent_dir);
}

u8 live_camera_get_course_record_kind(void) {
    return live_camera_course_record_kind;
}

/* LOST CODE (docs/LOST_CODE.md): the code that used 0.03 is gone. Nothing shows what it did.
 * STRIPPED-FUNCTION STAND-IN, not original code: retail .rodata 0x1C8 (0.03) is read by no function of the TU (removed code); this
 * stripped stub puts it last. */
static void live_camera_layout_rodata_1c8(f64 *d) { *d = 0.03; }
