/* Built with -fp_contract off (TU-wide build setting, MWCC's default; SMB1's game code from the same engine builds this way).
 * Retail fuses only the sums of squares of the math library's inline-asm kernels. */
#include "dolphin/gx/GXStruct.h"
#include "game/main_rel/car_types.h"
#include "game/card_file.h"
#include "game/machine_record.h"
#include "msl/math.h"
#include "game/game_progress.h"
#include "rel/main_rel/load_api.h"
#include "rel/main_rel/objput_api.h"
#include "rel/main_rel/sound_se.h"
#include "rel/main_rel/camera_view.h"
#include "dol/gxutil.h"
#include "dolphin/os/OSCache.h"
#include "dol/mathutil.h"
#include "dol/mem_util.h"
#include "msl/stdio.h"
#include "dolphin/os/OSError.h"
#include "rel/main_rel/heap.h"
#include "types.h"
#include "game/memcard_request.h"
#include "game/main_rel/parts.h"
#include "game/vec3.h"
#include "mathutil.h"
#include "mathutil_vec_distance_sq.h"
#include "version.h"
#include "dolphin/types.h"
#include "rel/main_rel/globals.h"
#include "game/pad.h"
#include "rel/main_rel/phys.h"
#include "font.h"
#include "psvec.h"
#include "rel/main_rel/ghost_state.h"
#include "rel/main_rel/car_name.h"
#include "ppc_intrinsics.h"

typedef struct {
    u32 bits_0_31;  // 3 loads, 2 stores
    u32 bits_32_63;  // 4 loads, 3 stores
    u32 bits_64_95;  // 4 loads, 3 stores
    u32 bits_96_127;  // 4 loads, 3 stores
} GhostSelectedBits;
typedef struct {
    u32 flags;  // 0 loads, 1 stores
    u8 options;  // 0 loads, 1 stores
    u8 pad_5[0x3];
    uintptr_t buffer;
    u32 size;
    u32 file_type;
    u8 action;  // 1 loads, 0 stores
    u8 pad_15[0x1];
    s16 card;
    u8 pad_18[0x30];
} GhostFileMenu;

typedef float f32;
typedef unsigned char u8;
typedef signed short s16;
typedef struct {
    u32 flags;
    s16 index;
    s16 kind;
    u8 _pad8[0x74];
    Vec3 pos;
    u8 _pad88[0x64];
    u8 _pad_ec[0x60];
    u8 mtx_and_following[0xb4];
    f32 accel;
    u8 _pad204[0x20];
    f32 engine_speed;
    u8 _pad228[0x24d];
    u8 camera_slot;
} FnObject;
typedef unsigned short u16;
typedef struct GhostHeader {
    u8 car;
    u8 pad_1[0x17];
    u16 frame_num;
    u8 pad_1A[0xA];
    u8 min;
    u8 sec;
    u16 ms;
} GhostHeader;
typedef struct GhostRec {
    u8 frame_delta;
    u8 lap;
    u8 pitch;
    u8 roll;
    s16 yaw;
    u16 lap_progress;
    u32 pos_packed[2];
} GhostRec;
typedef struct {
u8 pad0[0x324];
s32 archive_id;
} GhostObject;
typedef struct {
    u8 pad_0[0x1D8];
    union {
        u32 total_time[3];
        struct {
            u8 pad_1D8[0x8];
            u8 min;
            u8 sec;
            u16 ms;
        };
    };
} GhostGoalRecord;
typedef struct {
u8 pad0[0x1e0];
u8 min;
u8 sec;
u16 ms;
} GhostGoalTime;
typedef Vec3 V3;
typedef V3 GVec;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} GhostVec;
typedef struct GhostVec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} GhostVec4;
typedef struct {
    f32 x, y, z, w;
} GhostQuat;
typedef struct { f32 x, y, z, w; } Quat;
#include "dolphin/ar.h"
typedef struct GCar Obj440;
typedef struct GhostCarLoadEntry {
    s16 index;
    s16 car;
    u32 lod_mask;
    u8 load_settings[0x98]; /* Unknown record bytes: retail symbols 0x7C9B8 as one 0xA0 object, and no function of the TU names an address past its first word. */
} GhostCarLoadEntry;
typedef struct GhostPartIds {
    u8 parts[5][3];
    u8 unused_last_byte;
} GhostPartIds;
typedef struct {
	u32 before_time[9];
	u8 min;
	u8 sec;
	u16 ms;
} Entry_28;
typedef struct {
    u8 car;
    u8 course;
    u8 unread_byte;
    u8 present;
    u8 rest[36];
} GhostRow;
typedef struct {
    u8 car;          /* 0x00 */
    u8 pad_1[0x3];
    u8 has_parts;            /* 0x04 */
    u8 body_part;            /* 0x05 */
    u8 cockpit_part;            /* 0x06 */
    u8 booster_part;            /* 0x07 */
    u32 copied_words_before_frame_num[4];        /* 0x08 */
    u16 frame_num;        /* 0x18 */
    u16 pad_1A;
    u32 copied_words_with_time[3];       /* 0x1C */
} GhostRecord;
#include "game/marker_matrix.h"
typedef struct {
    void **model;
    u32 a, b;
} GModelSlot;
typedef struct GCar {
    u8 pad_000[0x324];
    s32 archive_id;
    s8 kind;
    u8 pad_329[0x334 - 0x329];
    GModelSlot models[3];
    u8 pad_358[0x390 - 0x358];
    u32 flags;
    u8 pad_394[0x3A0 - 0x394];
    void *parts;
    u32 emblem_models;
    u8 pad_3A8[0x3BA - 0x3A8];
    s16 lod;
} GCar;
typedef struct {
u8 pad0[0x24];
u8 min;
u8 sec;
u16 ms;
} GhostRecordTimeView;
typedef struct {
u8 frame_delta;
u8 lap;
u8 pitch;
u8 roll;
s16 yaw;
u16 lap_progress;
u32 pos_packed0;
u32 pos_packed1;
} GhostFrame;
typedef struct {
    u8 frame_delta;
    u8 pad_1[0x3];
    u32 pad_4[0x3];
} GhostFrameDelta;
/* GFZJ01's ghost.c has fewer source lines in places (the heap-allocation line arguments are literal
 * __LINE__ values): each J delta below is measured from retail. */
#if VERSION == VERSION_JPN
#define GHOST_LINE(n) ((n) + ((n) < 0x360 ? 1 : (n) < 0x4C0 ? -7 : (n) < 0x600 ? -8 : (n) < 0x700 ? -27 : -43))
#else
#define GHOST_LINE(n) (n)
#endif
/* GFZP01 holds the ghost labels in five languages: every .data object after them sits 0xDC later. */
#define GHOST_DATA_GROWTH VERSION_SELECT(0, 0xDC, -0x2C)
typedef struct {
    u8 pad_000[0x1D4 + GHOST_DATA_GROWTH];
    s32 state;
    u8 pad_1D8[0x08];
    s32 saved_state;
    u8 work[0x100];
} MainRelData;
typedef struct {
    u32 time[3];
} GhostTimeWords;
typedef struct {
    u8 car;
    u8 course;
    u8 shifted_balance;
    u8 is_used;
    u8 has_parts;
    u8 body;
    u8 cockpit;
    u8 booster;
    u8 name;
    u8 name_second_char;
    u8 name_terminator;
    u8 pad_B[0xD];
    s16 frame_num;
    u8 pad_1A[0x2];
    GhostTimeWords total_time;
} GhostSlotInit;
/* One 0x28-byte saved-ghost slot of ghost_list (127 of them). The functions of this TU read and write
   different fields of the same record: the best-time sort (time), the ghost save (rec), the new-ghost
   initialiser (init) and the course scans (row). */
typedef union GhostSlot {
    Entry_28 time;
    GhostRecord rec;
    GhostSlotInit init;
    GhostRow row;
} GhostSlot;
typedef struct {
    u16 index;    /* 0x0 */
    s16 car;       /* 0x2 */
    u32 lod_mask;     /* 0x4 */
    u8 pad[0x18];
} GhostEntry;
typedef struct {
    u8 frame_delta;
    s8 lap;
    u8 pad2[4];
    u16 lap_progress;
    u8 pad8[8];
} GhostKey;
typedef struct {
    u8 before_kind[0x328];
    s8 kind;
    u8 body_and_part_mtxs[0x0B];
    void ***lod_models;
} GhostCarView;
typedef struct {
    u32 flags;
    s16 index;
    s16 kind;
    u8 pad_8[0x7C - 0x8];
    GhostVec pos;
    u8 pad_88[0xEC - 0x88];
    u8 body_mtx[0x14C - 0xEC];
    u8 mtx[0x200 - 0x14C];
    f32 accel;
    u8 pad_204[0x224 - 0x204];
    f32 engine_speed;
    u8 pad_228[0x475 - 0x228];
    u8 camera_slot;
    u8 pad_476[0x620 - 0x476];
} GhostCarBody;
typedef struct {
    f32 m[3][4];
} GhostMtx;
#include "game/scene_models.h"

#include "game/game_main.h"


extern u32 game_get_race_heap(void);
void ghost_draw_cars(void);
extern void memcard_free_file_menu(u8 *);
extern void memcard_free_file_lists(void);
extern void bitmap_cache_close(int);
extern void bitmap_destroy_heap(s32);
extern void sels_find_cup_course(s16, s16 *, s16 *);
#include "rel/main_rel/task_manager.h"
void GhostCalc(void);
void GhostDisp(void);
extern s32 DVDConvertPathToEntrynum(const char *pathPtr);
void ghost_decode_file(void);
void ghost_set_selected(s32 index);
void ghost_read_selected(void);
extern void ArchiveFreeARC(s32);
extern void car_free(void *);
extern void av_load_free_texture_list(void *);
extern void *game_get_goal_record(u8, f32 *, u8 *);
void ghost_unpack_pos(u32 *in, u32 *x, u32 *y, u32 *z);
f32 ghost_unpack_float(const u32 *value);
extern MachineRecord *game_get_machine_records_ptr(void);
void ghost_setup_playback(void);
extern void av_file_change_dir(char *);
extern void car_init_load_entry(s8, void *);
extern void car_init_load_entry_p();
extern void car_init_load_entry_e();
extern char *car_get_file_name(s16 car_type, char *name, s32 initialize);
extern s32 ArchiveAllocARC(char *name, u32 leave_gap);
extern void archive_set_enabled(u32 value);
extern void ArchiveSetCurrent(intptr_t value);
extern void archive_change_dir(void *path);
extern void car_load_data(void *, void *, s32);
extern void burner_free_car_burners(void *);
extern int memcard_is_card_inserted(int index);
extern void memcard_init_file_lists(void);
extern void memcard_start_request(u8, u8, MemcardRequest *);
void ghost_clear_selected(void);
extern u8 memcard_get_busy_slots(void);
extern int memcard_has_succeeded(void);
void ghost_store_selected(void);
s32 ghost_is_staff_ghost_owned(s32 course);
extern void sprite_draw_frame(u8 *, f32, f32, f32, f32, f32);
#ifdef __MWERKS__
void sprite_draw_text_in_frame(u8 *color, f32 x, f32 y, f32 z, f32 s, f32 t, const char *text);
#else
void sprite_draw_text_in_frame(u8 *color, const char *text, f32 x, f32 y, f32 z, f32 s, f32 t);
#define sprite_draw_text_in_frame(color, x, y, z, s, t, id) (sprite_draw_text_in_frame)((color), (id), (x), (y), (z), (s), (t))
#endif
extern void memcard_draw_scroll_bar(s32 x, s32 y, f32 z, f32 width, f32 height, f32 scroll_ratio, f32 visible_ratio);
s32 ghost_is_selected(s32 index);
void ghost_unset_selected(s32 index);
void ghost_toggle_selected(s32 index);
extern void font_set_color(GXColor value);
s32 ghost_is_staff_ghost_beaten(s32 course);
#ifdef __MWERKS__
extern f32 mathutil_sin(s16);
#else
extern f32 mathutil_sin(s32);
#endif
void ghost_reset(void);
void ghost_disp_idle(void);
void ghost_disp_start(void);
extern void ghost_disp_race(void);
void ghost_disp_finish(void);
void ghost_disp_save_fill(void);
void ghost_disp_save_request(void);
void ghost_disp_save_wait(void);
void ghost_disp_save_end(void);
void ghost_disp_save_error(void);
void ghost_disp_save_error_end(void);
void ghost_disp_save_start(void);
void ghost_disp_save_menu_init(void);
void ghost_disp_save_menu(void);
void ghost_disp_decode_selected(void);
void ghost_write_aram(u32 aramAddr, void *buf, u32 len);
extern void * car_get_progress(s32);
extern s32 replay_is_playing(void);
void ghost_calc_race(void);
extern void burner_set_new_burner_brightness(f32);
extern void burner_create_car_burners(void *, void *);
void StoryGhostStartDisp(void);
void ghost_update_car_body(FnObject *body, s32 index, f32 *pos, f32 *prev_pos, void *mtx);
extern s32 game_is_paused2(void);
s32 ghost_pack_float(const void *value);
u32 ghost_is_spin_attack_sample_due(void);
extern void * car_get_body(int);
extern void car_get_model_mtx(int, void *);
s32 ghost_eval_pos(s32 i, V3 *out);
s32 ghost_eval_mtx(s32 i, void *mtx);
s32 ghost_eval_time_diff(s32 idx, s32 *out);
extern void mathutil_mtxA_to_roll_yaw_pitch(s16 *, s16 *, s16 *);
void ghost_pack_pos(u32 *out, u32 *x, u32 *y, u32 *z);
extern void objput_set_add_color(f32, f32, f32, f32);
extern void objput_set_mul_color(f32, f32, f32, f32);
extern void objput_set_z_mode(u8 compareEnable, u8 compareFunc, u8 updateEnable);
extern void objput_set_alpha(f32);
extern void car_calc_part_mtxs_from_joints(void *, void *);
extern void car_draw_parts(void *, void *, s8, f32);
extern void car_draw_parts_immediate(void *, void *, s8, f32);
extern f32 sprite_to_viewport_y(f32);
extern f32 sprite_to_viewport_x(f32);
extern void av_material_set_blend_override(s32, s32);
extern void av_material_reset_blend_override(void);
extern u8 game_get_lap_count(void);
extern void memcard_start_file_action(void *);
extern void memcard_init_file_menu(GhostFileMenu *obj);
extern s32 memcard_get_result(void);
extern void memcard_finish_file_action(void *);
void ghost_aram_done(void);
extern u32 ARQGetChunkSize(void);
extern void ARQSetChunkSize(u32);
extern u32 ARGetDMAStatus(void);
extern f64 pow(f64, f64);
extern void parts_queue_car_files(PartSelection *selection, u8 *unused);
extern void spline_init(u32, void *, f32 *, void *);
void ghost_make_quats(u32 count, GhostVec4 *quats, const u8 *pitch, const s16 *yaw, const u8 *roll);
#ifdef __MWERKS__
extern f32 spline_eval(f32, intptr_t, f32 *, f32 *, f32 *);
#else
extern f32 spline_eval(s32 count, f32 *x, f32 *z, f32 *y, f32 value);
#define spline_eval(value, count, x, z, y) (spline_eval)((s32)(count), (x), (z), (y), (value))
#endif
extern void mathutil_mtxA_rotate_z(s32 value);
extern void mathutil_mtxA_rotate_y(s32 value);
#ifdef __MWERKS__
extern void mathutil_mtxA_rotate_x(s16 value);
#else
extern void mathutil_mtxA_rotate_x(s32 value);
#endif
extern void mathutil_mtxA_to_quat(void *);
extern void ARQPostRequest(ARQRequest *request, u32 owner, u32 type, u32 priority, uintptr_t source, uintptr_t dest, u32 length, ARQCallback callback);
extern void spline_squad_eval(void *out, u32 count, f32 value, f32 *times, void *table);
extern void mathutil_mtxA_from_quat(void *);
void ghost_clear_list(s32 unused);
extern void bitmap_create_heap(int index);
extern void bitmap_cache_open(int index, int flag);
extern s32 memcard_update_file_menu(GhostFileMenu *menu);
extern void memcard_draw_file_menu(GhostFileMenu *);
void ghost_calc_idle(void);
void ghost_calc_start(void);
void ghost_calc_play(void);
void ghost_calc_finish(void);
void ghost_calc_save_start(void);
void ghost_calc_save_menu_init(void);
void ghost_calc_save_menu(void);
void ghost_calc_save_fill(void);
void ghost_calc_save_request(void);
void ghost_calc_save_wait(void);
void ghost_calc_save_end(void);
void ghost_calc_save_error(void);
void ghost_calc_save_error_end(void);
void ghost_calc_reset(void);
void ghost_calc_decode_selected(void);
void ghost_calc_setup_playback(void);

/* @@DATA@@ */
GhostSelectedBits ghost_selected;
s32 ghost_menu_course;
s32 ghost_list_load_pending;
u8 ghost_menu_cursor;
s32 ghost_menu_open_timer;
s32 ghost_menu_cleared_s32;
u8 ghost_menu_cleared_u8;
s32 ghost_menu_top;
u32 ghost_run_is_finished;
CarProgress *ghost_player_progress;
f32 ghost_previous_lap_progress;
f32 ghost_player_lap_progress;
s8 ghost_player_lap;
u8 ghost_previous_lap;
u8 ghost_lap_count;
u32 ghost_lap_time_diff_timer;
uintptr_t ghost_run_next_frame;
uintptr_t ghost_run_next_keep_flag;
u32 ghost_run_kept_num;
u32 ghost_spin_attack_frames;
f32 ghost_buffer_free_ratio;
u32 ghost_airborne_frames;
GMtx ghost_matrices[5];
GVec ghost_car_positions[5];
s32 ghost_time_diffs[5];
u8 ghost_body_matrices[5][0x30];
u8 ghost_body_positions[5][0xC];
s32 ghost_lap_time_diff;
GhostFileMenu ghost_file_menu;
/* ARAM transfer completion flag: set by the ARQ callback ghost_aram_done while ghost_write_aram and ghost_read_selected wait on it. */
volatile s32 ghost_aram_transfer_done; /* fzgx-allow: S2 set asynchronously by an ARQ callback */
char ghost_labels[5][0x11];
s32 ghost_story_start_timer[158];


/* fzgx-tu: ghost_init */

#ifndef FZGX_TYPEDEF_Vec3

#define FZGX_TYPEDEF_Vec3

#endif

#ifndef FZGX_TYPEDEF_FnObject

#define FZGX_TYPEDEF_FnObject

#endif

#ifndef FZGX_TYPEDEF_GhostObject

#define FZGX_TYPEDEF_GhostObject

#endif

#ifndef FZGX_TYPEDEF_GhostGoalRecord

#define FZGX_TYPEDEF_GhostGoalRecord

#endif

#ifndef FZGX_TYPEDEF_GhostGoalTime

#define FZGX_TYPEDEF_GhostGoalTime

#endif

#ifndef FZGX_TYPEDEF_Source

#define FZGX_TYPEDEF_Source

#endif

#ifndef FZGX_TYPEDEF_LocalStruct

#define FZGX_TYPEDEF_LocalStruct

#endif

#ifndef FZGX_TYPEDEF_E573CObj

#define FZGX_TYPEDEF_E573CObj

#endif

#ifndef FZGX_TYPEDEF_Camera

#define FZGX_TYPEDEF_Camera

#endif

#ifndef FZGX_TYPEDEF_V3

#define FZGX_TYPEDEF_V3

#endif

#ifndef FZGX_TYPEDEF_GVec

#define FZGX_TYPEDEF_GVec

#endif

#ifndef FZGX_TYPEDEF_GColor

#define FZGX_TYPEDEF_GColor

#endif

#ifndef FZGX_TYPEDEF_GhostVec

#define FZGX_TYPEDEF_GhostVec

#endif

#ifndef FZGX_TYPEDEF_GhostPartSelection

#define FZGX_TYPEDEF_GhostPartSelection

#endif

#ifndef FZGX_TYPEDEF_GhostVec4

#define FZGX_TYPEDEF_GhostVec4

#endif

#ifndef FZGX_TYPEDEF_GhostQuat

#define FZGX_TYPEDEF_GhostQuat

#endif

#ifndef FZGX_TYPEDEF_ARQRequest

#define FZGX_TYPEDEF_ARQRequest

#endif

/* The TU owns its .bss run 0x7B180..0x7E9E8, in retail order (law 14): the explicit-zero scalars come first, in
 * definition order; the other objects follow in first-reference order. */
typedef struct Rec10 {
    u8 frame_delta;
    u8 lap;
    u8 pitch;
    u8 roll;
    s16 yaw;
    u16 lap_progress;
    u32 pos_packed[2];
} Rec10;

/* Unknown retail objects: the second words of the 8-byte objects and the unread 0x7B198/0x7B1A4 words. */

/* The run starts on 32 bytes in every region; Japan leaves 24 bytes after ghost_get_region_state_a.c for it. The object
 * that asks for the alignment is not known. */
u32 ghost_run_time __attribute__((aligned(32))) = 0;

u32 ghost_run_last_sample_time = 0;

s32 ghost_active = 0;

s32 ghost_run_finished = 0;

s32 ghost_too_big_to_save = 0;

u32 ghost_run_keep_next_frame = 0;

s32 ghost_save_error_cause = 0;

uintptr_t ghost_save_buffer = 0;

s32 ghost_last_is_own_run = 0;

s32 ghost_list_requested = 0;

u32 ghost_unused_u32 = 0;

GhostSlot ghost_list[127];

void *ghost_list_frames[127];

f32 *ghost_frame_times[5];

f32 *ghost_xs[5];

f32 *ghost_ys[5];

f32 *ghost_zs[5];

u8 *ghost_pitches[5];

s16 *ghost_yaws[5];

u8 *ghost_rolls[5];

u8 *ghost_laps[5];

u16 *ghost_lap_progress[5];

u8 *ghost_records[5];

s32 ghost_story_index;

u8 ghost_staff_course[4];

u32 ghost_title_exit_count;

s32 ghost_ms_after_goal;

u32 ghost_cleared_on_load;

u32 ghost_old_heap;

u8 ghost_course[4];

Rec10 *ghost_run_frames;

u8 *ghost_run_keep_flags;

void *ghost_x_spline[5];

void *ghost_y_spline[5];

void *ghost_z_spline[5];

void *ghost_quats[5];

s32 ghost_calc_event;

s32 ghost_disp_event;

TaskManager *ghost_calc_event_manager;

TaskManager *ghost_disp_event_manager;

u8 ghost_result;

u8 ghost_staff_result;

u8 ghost_count;

void *ghost_file_buffer;

u8 ghost_loaded_count[4];

GVec ghost_positions[5];

Obj440 *ghost_cars[5];

CarPart *ghost_parts_cars[5];

s32 ghost_time_diff;

u32 ghost_race_setup_mode;

u32 ghost_cleared_on_load_and_free;

s32 ghost_shown;

s32 ghost_run_failed;

s16 ghost_car_numbers[6];

s32 ghost_has_own_parts[5];

GhostPartIds ghost_part_ids;

u16 ghost_playback_frames[6];

u32 ghost_goal_times[5];

u32 ghost_run_frame_num;

s32 ghost_frame_nums[5];

GhostCarLoadEntry ghost_car_load_entry;

GMtx ghost_draw_mtxs[5];

GhostCarBody ghost_car_bodies[5];

char *ghost_replay_event_names[8] = {"OVERTAKE", "JUMP", "ENEMYHIT", "WALLHIT", "SIDEBYSIDE", "START", "GOAL", "LAP"};

char *ghost_story_file_names[3] = {"ghost00.bin", "ghost01.bin", "ghost02.bin"};

void (*ghost_calc_state_funcs[17])(void) = {
    ghost_calc_idle, ghost_calc_start, ghost_calc_race, ghost_calc_play, ghost_calc_finish, ghost_calc_save_fill, ghost_calc_save_request, ghost_calc_save_wait, ghost_calc_save_end,
    ghost_calc_save_error, ghost_calc_save_error_end, ghost_calc_save_start, ghost_calc_save_menu_init, ghost_calc_save_menu, ghost_calc_decode_selected, ghost_calc_reset, ghost_calc_setup_playback};

void (*ghost_disp_state_funcs[17])(void) = {
    ghost_disp_idle, ghost_disp_start, ghost_disp_race, ghost_draw_cars, ghost_disp_finish, ghost_disp_save_fill, ghost_disp_save_request, ghost_disp_save_wait, ghost_disp_save_end,
    ghost_disp_save_error, ghost_disp_save_error_end, ghost_disp_save_start, ghost_disp_save_menu_init, ghost_disp_save_menu, ghost_disp_decode_selected, ghost_reset, ghost_setup_playback};

#if VERSION == VERSION_PAL
/* GFZP01 localises the ghost labels: EN, DE, FR, ES, IT, then the Japanese slot. */
char *ghost_original_machine_labels[6] = {"Original Machine", "Original Gleiter", "Machine originale", "Nave original", "Vettura Originale", "\x83\x49\x83\x8a\x83\x57\x83\x69\x83\x8b\x83\x7d\x83\x56\x83\x93"};
#elif VERSION == VERSION_JPN
/* GFZJ01 keeps the six-slot tables with an empty English column. */
char *ghost_original_machine_labels[6] = {"", "", "", "", "", "\x83\x49\x83\x8a\x83\x57\x83\x69\x83\x8b\x83\x7d\x83\x56\x83\x93"};
#else
char *ghost_original_machine_labels[6] = {"Original Machine", "", "", "", "", "\x83\x49\x83\x8a\x83\x57\x83\x69\x83\x8b\x83\x7d\x83\x56\x83\x93"};
#endif

#if VERSION == VERSION_JPN
/* GFZJ01 holds a "no ghost data" table (3E4DC) before the staff table (3E514). */
char *ghost_staff_labels[6] = {"", "", "", "", "", "\x83\x53\x81\x5b\x83\x58\x83\x67\x83\x66\x81\x5b\x83\x5e\x82\xc8\x82\xb5"};

char *ghost_select_titles[6] = {"", "", "", "", "", "\x83\x58\x83\x5e\x83\x62\x83\x74\x83\x53\x81\x5b\x83\x58\x83\x67"};
#else
#if VERSION == VERSION_PAL
char *ghost_staff_labels[6] = {"Staff Ghost", "Top-Geist", "Fant\364me des Cr\351ateurs", "Creadores", "Staff Fantasma", "\x83\x58\x83\x5e\x83\x62\x83\x74\x83\x53\x81\x5b\x83\x58\x83\x67"};
#else
char *ghost_staff_labels[6] = {"Staff Ghost", "", "", "", "", "\x83\x58\x83\x5e\x83\x62\x83\x74\x83\x53\x81\x5b\x83\x58\x83\x67"};
#endif

#if VERSION == VERSION_PAL
char *ghost_select_titles[6] = {"SELECT GHOST", "AUSWAHL GEIST", "SELECTION DU FANTOME", "ELIGE UNA NAVE FANTASMA", "SELEZIONA FANTASMA", "GHOST SELECT"};
#else
char *ghost_select_titles[6] = {"SELECT GHOST", "", "", "", "", "GHOST SELECT"};
#endif
#endif

s32 ghost_state_id = -1;

s32 ghost_next_state = -1;

s16 ghost_run_car = -1;

s32 ghost_saved_state = -1;

s32 ghost_staff_car_types[30] = {
    0xC, 0x1D, 0xE, 0x17, 0x4, 0x0, 0x16, 0x1D, 0xC, 0x17, 0x16, 0x0, 0x1D, 0x1B, 0x4,
    0xF, 0x4, 0x0, 0x1D, 0x11, 0x15, 0xC, 0x14, 0x0, 0x27, 0x5, 0x1F, 0x4, 0x28, 0x1F};

u32 ghost_staff_times[30] = {
    0x0003B3C4, 0x000382B3, 0x001382E7, 0x0013B38B, 0x0020F129, 0x00000000, 0x0010714B, 0x002192B1, 0x001230A9, 0x0021A322,
    0x0011A225, 0x00000000, 0x0022838D, 0x00218381, 0x0023B075, 0x00232128, 0x00232328, 0x00000000, 0x0023A28A, 0x00209351,
    0x00206394, 0x0023B04C, 0x0020310C, 0x00000000, 0x001062B2, 0x001260B2, 0x00206345, 0x00312110, 0x003322E4, 0x0002E37D};

void ghost_init(void) {
    u32* frame_time_ptr;
    u32* pos_x_ptr;
    u32* pos_y_ptr;
    u32* pos_z_ptr;
    u32* pitch_ptr;
    u32* yaw_ptr;
    u32* roll_ptr;
    u32* lap_ptr;
    u32* progress_ptr;
    u32* record_ptr;
    int i;

    mem_util_set(ghost_list, 0, 0x13d8);
    mem_util_set(ghost_list_frames, 0, 0x1fc);

    frame_time_ptr = (u32*)ghost_frame_times;
    pos_x_ptr = (u32*)ghost_xs;
    pos_y_ptr = (u32*)ghost_ys;
    pos_z_ptr = (u32*)ghost_zs;
    pitch_ptr = (u32*)ghost_pitches;
    yaw_ptr = (u32*)ghost_yaws;
    roll_ptr = (u32*)ghost_rolls;
    lap_ptr = (u32*)ghost_laps;
    progress_ptr = (u32*)ghost_lap_progress;
    record_ptr = (u32*)ghost_records;

    for (i = 5; i != 0; i--) {
        *frame_time_ptr++ = 0;
        *pos_x_ptr++ = 0;
        *pos_y_ptr++ = 0;
        *pos_z_ptr++ = 0;
        *pitch_ptr++ = 0;
        *yaw_ptr++ = 0;
        *roll_ptr++ = 0;
        *lap_ptr++ = 0;
        *progress_ptr++ = 0;
        *record_ptr++ = 0;
    }

    ghost_story_index = -1;
    ghost_staff_course[0] = 0xff;
    ghost_title_exit_count = 0;
}

/* fzgx-tu: ghost_load */

void ghost_load(TaskManager *a, TaskManager *b, u8 race_type, u8 course) {
    u8 file1[0x5C];
    u8 file2[0x5C];
    char path1[0x100];
    char path2[0x100];
    s32 size;
    int i;
    s16 mode;

    mode = mode_current;
    ghost_ms_after_goal = 0;
    ghost_cleared_on_load = 0;
    if ((mode != 9 || ghost_story_index == -1) && race_type != 2 && race_type != 10) {
        ghost_active = 0;
        return;
    }
    if (mode == 9) {
        ghost_old_heap = ((u32)OSSetCurrentHeap(game_get_race_heap()));
    }
    ghost_course[0] = course;
    ghost_active = 1;
    ghost_run_frames = alloc_zeroed_from_heap(__OSCurrHeap, 0x119400, "ghost.c", GHOST_LINE(0x229));
    ghost_run_keep_flags = alloc_zeroed_from_heap(__OSCurrHeap, 0x1C200, "ghost.c", GHOST_LINE(0x22A));
    for (i = 0; i < 5; i++) {
        ghost_x_spline[i] = 0;
        ghost_y_spline[i] = 0;
        ghost_z_spline[i] = 0;
        ghost_quats[i] = 0;
    }
    ghost_calc_event = 0;
    ghost_disp_event = 0;
    ghost_calc_event_manager = a;
    ghost_disp_event_manager = b;
    event_set_manager(a);
    ghost_calc_event = event_set("GhostCalc", (TaskCallback)GhostCalc, 0, 0x1D);
    event_set_manager(b);
    ghost_disp_event = event_set("GhostDisp", (TaskCallback)GhostDisp, 0, 0x1A);
    ghost_too_big_to_save = 0;
    ghost_next_state = -1;
    ghost_result = 0;
    ghost_staff_result = 0;
    if (ghost_story_index >= 0) {
        ghost_records[0] = alloc_zeroed_from_heap(__OSCurrHeap, 0x3EA8, "ghost.c", GHOST_LINE(0x25E));
        sprintf(path1, "story_ghost/%s", ghost_story_file_names[ghost_story_index]);
        OSReport("StoryGhost : %s  %d\n", path1, DVDConvertPathToEntrynum(path1));
        if (load_open(path1, file1) != 0) {
            ghost_count++;
            size = (load_get_size(file1) + 0x1F) & ~0x1F;
            ghost_file_buffer = alloc_zeroed_from_heap(__OSCurrHeap, size, "ghost.c", GHOST_LINE(0x264));
            DCFlushRange(ghost_file_buffer, size + 0x20);
            load_read(file1, ghost_file_buffer, size, 0);
            load_close(file1);
            ghost_decode_file();
        }
    }
    if (ghost_staff_course[0] != 0xFF) {
        ghost_records[ghost_count - 1] =
            alloc_zeroed_from_heap(__OSCurrHeap, 0x3EA8, "ghost.c", GHOST_LINE(0x27A));
        sprintf(path2, "./staff_ghost/ghost%d.dat", ghost_staff_course[0]);
        if (load_open(path2, file2) != 0) {
            size = (load_get_size(file2) + 0x1F) & ~0x1F;
            ghost_file_buffer = alloc_zeroed_from_heap(__OSCurrHeap, size, "ghost.c", GHOST_LINE(0x27E));
            DCFlushRange(ghost_file_buffer, size + 0x20);
            load_read(file2, ghost_file_buffer, size, 0);
            load_close(file2);
            ghost_decode_file();
        } else {
            ghost_count--;
            ghost_set_selected(0);
        }
    }
    ghost_read_selected();
    if (ghost_loaded_count[0] != 0) {
        ghost_state_id = 0xE;
    } else if (ghost_staff_course[0] != 0xFF || ghost_story_index >= 0) {
        ghost_state_id = 0x10;
    }
    mem_util_set(ghost_positions, 0, 0x3C);
    mem_util_set(ghost_cars, 0, 0x14);
    mem_util_set(ghost_parts_cars, 0, 0x14);
    ghost_time_diff = 0;
    ghost_last_is_own_run = 0;
    ghost_race_setup_mode = 1;
    ghost_cleared_on_load_and_free = 0;
    ghost_shown = 1;
    if (mode_current == 9) {
        OSSetCurrentHeap(ghost_old_heap);
    }
    ghost_run_failed = 1;
    ghost_run_finished = 0;
    ghost_run_car = -1;
}

/* fzgx-tu: GhostCalc */

void GhostCalc(void) {
    
    s32 next;
    if ((s32)ghost_active == 0) return;
    if (fade_is_active() != 0) return;
    if (mode_current == 9) {
        ghost_old_heap = ((u32)OSSetCurrentHeap(game_get_race_heap()));
    }
    next = ghost_next_state;
    if (next >= 0) {
        ghost_state_id = next;
        ghost_next_state = -1;
    }
    if (ghost_state_id >= 0) {
        ghost_calc_state_funcs[ghost_state_id]();
    }
    if (mode_current == 9) {
        OSSetCurrentHeap(ghost_old_heap);
    }
}

/* fzgx-tu: GhostDisp */

// Runs the draw function of the current ghost state.

void GhostDisp(void) {
    u32 value;

    if ((s32)ghost_active == 0) {
        return;
    }

    if (mode_current == 9) {
        value = ((u32)OSSetCurrentHeap(game_get_race_heap()));
        ghost_old_heap = value;
    }

    if (ghost_state_id >= 0) {
        ghost_disp_state_funcs[ghost_state_id]();
    }

    if (mode_current == 9) {
        OSSetCurrentHeap(ghost_old_heap);
    }
}

/* fzgx-tu: ghost_free */

/* frees one ghost.c allocation from the game heap (alloc_free_to_heap) and clears its slot */

static inline void ghost_free_ptr(void **p, int line) {
    if (*p != NULL) {
        alloc_free_to_heap(__OSCurrHeap, (void *)(*p), "ghost.c", line);
        *p = NULL;
    }
}

/* Undoes ghost_load when the ghost state is active: frees the ghost.c heap allocations and the five slots'
 * car objects, passes the "GhostCalc"/"GhostDisp" handles from ghost_load to event_remove, zeroes the 127 entries
 * at .bss 0x7B1AC and resets the state words. */
void ghost_free(void) {
    char pcarobj_name[0x100];
    char carobj_name[0x100];
    char save_name[0x100];
    u32 i;
    u32 old_heap;

    if (ghost_active == 0) {
        return;
    }
    if (mode_current == 9) {
        ghost_old_heap = ((u32)OSSetCurrentHeap(game_get_race_heap()));
    }
    ghost_active = 0;
    ghost_free_ptr((void **)&ghost_run_frames, GHOST_LINE(0x353));
    ghost_free_ptr((void **)&ghost_run_keep_flags, GHOST_LINE(0x358));
#if VERSION != VERSION_JPN
    for (i = 0; i < 5; i++) {
        ghost_car_numbers[i] = -1;
        ghost_has_own_parts[i] = 0;
        ghost_part_ids.parts[i][0] = 0;
        ghost_part_ids.parts[i][1] = 0;
        ghost_part_ids.parts[i][2] = 0;
    }
#endif
    for (i = 0; i < 5; i++) {
        if (ghost_parts_cars[i] != NULL) {
            parts_free_car(ghost_parts_cars[i]);
            alloc_free_to_heap(__OSCurrHeap, (void *)(ghost_parts_cars[i]), "ghost.c", GHOST_LINE(0x369));
            sprintf(pcarobj_name, "pcarobj[%d]\n", i);
            ghost_parts_cars[i] = NULL;
        }
        if (ghost_cars[i] != NULL) {
            if (ghost_cars[i]->archive_id != -1) {
                ArchiveFreeARC(ghost_cars[i]->archive_id);
                ghost_cars[i]->archive_id = -1;
            }
            car_free(ghost_cars[i]);
            alloc_free_to_heap(__OSCurrHeap, (void *)(ghost_cars[i]), "ghost.c", GHOST_LINE(0x378));
            sprintf(carobj_name, "carobj[%d]\n", i);
            ghost_cars[i] = NULL;
        }
        ghost_free_ptr((void **)&ghost_x_spline[i], GHOST_LINE(0x381));
        ghost_free_ptr((void **)&ghost_y_spline[i], GHOST_LINE(0x382));
        ghost_free_ptr((void **)&ghost_z_spline[i], GHOST_LINE(0x383));
        ghost_free_ptr((void **)&ghost_quats[i], GHOST_LINE(0x384));
        ghost_free_ptr((void **)&ghost_frame_times[i], GHOST_LINE(0x385));
        ghost_free_ptr((void **)&ghost_xs[i], GHOST_LINE(0x386));
        ghost_free_ptr((void **)&ghost_ys[i], GHOST_LINE(0x387));
        ghost_free_ptr((void **)&ghost_zs[i], GHOST_LINE(0x388));
        ghost_free_ptr((void **)&ghost_pitches[i], GHOST_LINE(0x389));
        ghost_free_ptr((void **)&ghost_yaws[i], GHOST_LINE(0x38A));
        ghost_free_ptr((void **)&ghost_rolls[i], GHOST_LINE(0x38B));
        ghost_free_ptr((void **)&ghost_laps[i], GHOST_LINE(0x38C));
        ghost_free_ptr((void **)&ghost_lap_progress[i], GHOST_LINE(0x38D));
        sprintf(save_name, "save_???[%d]\n", i);
        ghost_free_ptr((void **)&ghost_records[i], GHOST_LINE(0x395));
    }
    if (car_common_textures != 0) {
        old_heap = ((u32)OSSetCurrentHeap(game_get_race_heap()));
        av_load_free_texture_list(car_common_textures);
        car_common_textures = 0;
        OSSetCurrentHeap(old_heap);
    }
    ghost_next_state = -1;
    ghost_state_id = -1;
    ghost_story_index = -1;
    ghost_count = 0;
    ghost_loaded_count[0] = 0;
    ghost_cleared_on_load_and_free = 0;
    ghost_too_big_to_save = 0;
    ghost_staff_course[0] = 0xFF;
    if (mode_current == 9) {
        OSSetCurrentHeap(ghost_old_heap);
    }
    event_set_manager(ghost_calc_event_manager);
    if (ghost_calc_event != 0) {
        event_remove(ghost_calc_event);
    }
    event_set_manager(ghost_disp_event_manager);
    if (ghost_disp_event != 0) {
        event_remove(ghost_disp_event);
    }
    ghost_calc_event_manager = 0;
    ghost_disp_event_manager = 0;
    ghost_calc_event = 0;
    ghost_disp_event = 0;
    for (i = 0; i < 0x7F; i++) {
        mem_util_set(&ghost_list[i], 0, 0x28);
    }
    ghost_run_failed = 1;
    ghost_run_finished = 0;
    ghost_run_car = -1;
}

/* fzgx-tu: ghost_setup_race */

/* a 16-byte record of the list at .bss 0x7B180+0x16E4 */

/* the 0x440-byte object allocated per slot at +0x1794 */

/* the record game_get_goal_record returns */

#ifndef FZGX_TYPEDEF_GhostGoalRecord

#define FZGX_TYPEDEF_GhostGoalRecord

#endif

void ghost_setup_race(s32 is_replay) {
    char save1[0x100];
    char save2[0x100];
    char pcarobj[0x100];
    char carobj[0x100];
    char path[0x20];
    char name[0x20];
    PartSelection parts;
    f32 max_speed;
    u32 a;
    u32 b;
    u32 c;
    u32 last_x_packed;
    u32 last_y_packed;
    u32 last_z_packed;
    u8 destroy_count;
    GhostGoalRecord *rec;
    u8 slot;
    u32 idx;
    u32 time;
    s32 ok;
    u8 *marks;
    u32 marked;
    u32 i;
    u32 step;
    u32 total;
    Rec10 *dst;
    u8 acc8;
    u32 kept;
    u32 slot2;
    Rec10 *recs;
    f32 acc;
    u32 last;
    MachineRecord *p;

    if (ghost_active != 0) {
        if (mode_current == 9) {
            ghost_old_heap = OSSetCurrentHeap(game_get_race_heap());
        }
        ghost_ms_after_goal = 0;
        ghost_too_big_to_save = 0;
        mem_util_set(ghost_playback_frames, 0, 10);
        mem_util_set(ghost_positions, 0, 0x3C);
        if (is_replay == 0 && ghost_run_finished != 0 && ghost_run_failed == 0 && mode_current != 9) {
            rec = game_get_goal_record(0, &max_speed, &destroy_count);
            slot = ghost_count;
            time = rec->sec * 1000 + rec->min * 60000 + rec->ms;
            ok = 0;
            if (slot >= 5 && ghost_last_is_own_run == 0) {
                ok = 0;
            } else if (ghost_last_is_own_run == 0) {
                ok = 1;
            } else if (time < ghost_goal_times[slot - 1] && ghost_last_is_own_run != 0) {
                ok = 1;
            }
            if (ok) {
                marked = 0;
                marks = ghost_run_keep_flags;
                for (i = 0; i < ghost_run_frame_num; i++) {
                    if (marks[i] != 0) {
                        marked++;
                    }
                }
                total = ghost_run_frame_num + 1;
                for (step = 1; step <= 40; total++, step++) {
                    if ((1 + marked + total / step) * 16 < 16000) {
                        break;
                    }
                }
                if (step <= 40) {
                    if (step != 1) {
                        dst = ghost_run_frames;
                        acc8 = 0;
                        kept = 0;
                        for (i = 0; i < ghost_run_frame_num; i++) {
                            if (i % step == 0 || ghost_run_keep_flags[i] != 0) {
                                kept++;
                                *dst = ghost_run_frames[i];
                                dst->frame_delta = acc8;
                                acc8 = 0;
                                dst++;
                            }
                            acc8 += ghost_run_frames[i].frame_delta;
                        }
                        for (i = 0; i < ghost_run_frame_num; i++) {
                            ghost_run_keep_flags[i] = 0;
                        }
                        ghost_run_frame_num = kept;
                    }
                    if (ghost_last_is_own_run != 0) {
                        ghost_count--;
                    }
                    idx = ghost_count;
                    if (ghost_frame_times[idx] != NULL) {
                        alloc_free_to_heap(__OSCurrHeap, (void *)(ghost_frame_times[idx]), "ghost.c", GHOST_LINE(1089));
                        ghost_frame_times[idx] = NULL;
                    }
                    if (ghost_xs[idx] != NULL) {
                        alloc_free_to_heap(__OSCurrHeap, (void *)(ghost_xs[idx]), "ghost.c", GHOST_LINE(1090));
                        ghost_xs[idx] = NULL;
                    }
                    if (ghost_ys[idx] != NULL) {
                        alloc_free_to_heap(__OSCurrHeap, (void *)(ghost_ys[idx]), "ghost.c", GHOST_LINE(1091));
                        ghost_ys[idx] = NULL;
                    }
                    if (ghost_zs[idx] != NULL) {
                        alloc_free_to_heap(__OSCurrHeap, (void *)(ghost_zs[idx]), "ghost.c", GHOST_LINE(1092));
                        ghost_zs[idx] = NULL;
                    }
                    if (ghost_pitches[idx] != NULL) {
                        alloc_free_to_heap(__OSCurrHeap, (void *)(ghost_pitches[idx]), "ghost.c", GHOST_LINE(1093));
                        ghost_pitches[idx] = NULL;
                    }
                    if (ghost_yaws[idx] != NULL) {
                        alloc_free_to_heap(__OSCurrHeap, (void *)(ghost_yaws[idx]), "ghost.c", GHOST_LINE(1094));
                        ghost_yaws[idx] = NULL;
                    }
                    if (ghost_rolls[idx] != NULL) {
                        alloc_free_to_heap(__OSCurrHeap, (void *)(ghost_rolls[idx]), "ghost.c", GHOST_LINE(1095));
                        ghost_rolls[idx] = NULL;
                    }
                    if (ghost_laps[idx] != NULL) {
                        alloc_free_to_heap(__OSCurrHeap, (void *)(ghost_laps[idx]), "ghost.c", GHOST_LINE(1096));
                        ghost_laps[idx] = NULL;
                    }
                    if (ghost_lap_progress[idx] != NULL) {
                        alloc_free_to_heap(__OSCurrHeap, (void *)(ghost_lap_progress[idx]), "ghost.c", GHOST_LINE(1097));
                        ghost_lap_progress[idx] = NULL;
                    }
                    sprintf(save1, "save_???[%d]\n", idx);
                    ghost_frame_nums[idx] = ghost_run_frame_num;
                    ghost_xs[idx] = alloc_zeroed_from_heap(__OSCurrHeap, ghost_frame_nums[idx] * 4, "ghost.c", GHOST_LINE(1105));
                    ghost_ys[idx] = alloc_zeroed_from_heap(__OSCurrHeap, ghost_frame_nums[idx] * 4, "ghost.c", GHOST_LINE(1106));
                    ghost_zs[idx] = alloc_zeroed_from_heap(__OSCurrHeap, ghost_frame_nums[idx] * 4, "ghost.c", GHOST_LINE(1107));
                    ghost_frame_times[idx] = alloc_zeroed_from_heap(__OSCurrHeap, ghost_frame_nums[idx] * 4, "ghost.c", GHOST_LINE(1108));
                    ghost_pitches[idx] = alloc_zeroed_from_heap(__OSCurrHeap, ghost_frame_nums[idx], "ghost.c", GHOST_LINE(1109));
                    ghost_yaws[idx] = alloc_zeroed_from_heap(__OSCurrHeap, ghost_frame_nums[idx] * 2, "ghost.c", GHOST_LINE(1110));
                    ghost_rolls[idx] = alloc_zeroed_from_heap(__OSCurrHeap, ghost_frame_nums[idx], "ghost.c", GHOST_LINE(1111));
                    ghost_laps[idx] = alloc_zeroed_from_heap(__OSCurrHeap, ghost_frame_nums[idx], "ghost.c", GHOST_LINE(1112));
                    ghost_lap_progress[idx] = alloc_zeroed_from_heap(__OSCurrHeap, ghost_frame_nums[idx] * 2, "ghost.c", GHOST_LINE(1113));
                    sprintf(save2, "save_???[%d]\n", idx);

                    slot2 = ghost_count;
                    recs = ghost_run_frames;
                    acc = 0.0f;
                    for (i = 0; i < ghost_frame_nums[slot2] - 1; i++) {
                        ghost_frame_times[slot2][i] = acc;
                        ghost_unpack_pos(recs[i].pos_packed, &a, &b, &c);
                        ghost_xs[slot2][i] = ghost_unpack_float(&a);
                        ghost_ys[slot2][i] = ghost_unpack_float(&b);
                        ghost_zs[slot2][i] = ghost_unpack_float(&c);
                        ghost_pitches[slot2][i] = recs[i].pitch;
                        ghost_yaws[slot2][i] = recs[i].yaw;
                        ghost_rolls[slot2][i] = recs[i].roll;
                        ghost_laps[slot2][i] = recs[i].lap;
                        ghost_lap_progress[slot2][i] = recs[i].lap_progress;
                        acc += recs[i + 1].frame_delta;
                    }
                    last = ghost_frame_nums[slot2] - 1;
                    ghost_frame_times[slot2][last] = acc;
                    ghost_unpack_pos(recs[last].pos_packed, &last_x_packed, &last_y_packed, &last_z_packed);
                    ghost_xs[slot2][last] = ghost_unpack_float(&last_x_packed);
                    ghost_ys[slot2][last] = ghost_unpack_float(&last_y_packed);
                    ghost_zs[slot2][last] = ghost_unpack_float(&last_z_packed);
                    ghost_pitches[slot2][last] = recs[last].pitch;
                    ghost_yaws[slot2][last] = recs[last].yaw;
                    ghost_rolls[slot2][last] = recs[last].roll;
                    ghost_laps[slot2][last] = recs[last].lap;
                    ghost_lap_progress[slot2][last] = recs[last].lap_progress;
                    ghost_goal_times[slot2] = rec->sec * 1000 + rec->min * 60000 + rec->ms;
                    ghost_car_numbers[slot2] = ghost_run_car;
                    if (ghost_run_car >= 41 && ghost_run_car < 58) {
                        p = game_get_machine_records_ptr();
                        ghost_has_own_parts[slot2] = 1;
                        ghost_part_ids.parts[slot2][0] = p->parts[0].id;
                        ghost_part_ids.parts[slot2][1] = p->parts[1].id;
                        ghost_part_ids.parts[slot2][2] = p->parts[2].id;
                    } else {
                        ghost_has_own_parts[slot2] = 0;
                    }
                    if (ghost_records[slot2] == NULL) {
                        ghost_records[slot2] = alloc_zeroed_from_heap(__OSCurrHeap, 16040, "ghost.c", GHOST_LINE(1189));
                    }
                    ((GhostHeader *)ghost_records[slot2])->min = rec->min;
                    ((GhostHeader *)ghost_records[slot2])->sec = rec->sec;
                    ((GhostHeader *)ghost_records[slot2])->ms = rec->ms;
                    ghost_last_is_own_run = 1;
                    ghost_count++;
                    ghost_setup_playback();
                }
            }
        }
        for (i = 0; i < ghost_count; i++) {
            if (ghost_has_own_parts[i] != 0) {
                if (ghost_parts_cars[i] != NULL) {
                    continue;
                }
                ghost_parts_cars[i] = alloc_zeroed_from_heap(__OSCurrHeap, 0xA20, "ghost.c", GHOST_LINE(1245));
                DCInvalidateRange(ghost_parts_cars[i], 0xA20);
                sprintf(pcarobj, "pcarobj[%d]\n", i);
                if (ghost_count <= 1) {
                    parts.lod_mask = 1;
                } else if (ghost_count <= 3) {
                    parts.lod_mask = 2;
                } else {
                    parts.lod_mask = 4;
                }
                parts.indices[0] = ghost_part_ids.parts[i][0];
                parts.indices[1] = ghost_part_ids.parts[i][1];
                parts.indices[2] = ghost_part_ids.parts[i][2];
                av_file_change_dir("vehicle_parts/");
                parts_load_car(&parts, ghost_parts_cars[i]);
                av_file_change_dir("..");
                ghost_cars[i] = alloc_zeroed_from_heap(__OSCurrHeap, 0x440, "ghost.c", GHOST_LINE(1268));
                if (ghost_count <= 1) {
                    ghost_cars[i]->lod = 0;
                } else if (ghost_count <= 3) {
                    ghost_cars[i]->lod = 1;
                } else {
                    ghost_cars[i]->lod = 2;
                }
                ghost_cars[i]->parts = ghost_parts_cars[i];
                ghost_cars[i]->flags = 0x4000000;
                ghost_cars[i]->archive_id = -1;
            } else {
                if (ghost_cars[i] != NULL) {
                    continue;
                }
                ghost_cars[i] = alloc_zeroed_from_heap(__OSCurrHeap, 0x440, "ghost.c", GHOST_LINE(1284));
                DCInvalidateRange(ghost_cars[i], 0x440);
                sprintf(carobj, "carobj[%d]\n", i);
                car_init_load_entry(ghost_car_numbers[i], &ghost_car_load_entry);
                if (ghost_count <= 1) {
                    ghost_cars[i]->lod = 0;
                    car_init_load_entry_p(ghost_car_numbers[i], &ghost_car_load_entry);
                    ghost_car_load_entry.lod_mask = 1;
                } else if (ghost_count <= 3) {
                    ghost_cars[i]->lod = 1;
                    car_init_load_entry_e(ghost_car_numbers[i], &ghost_car_load_entry);
                    ghost_car_load_entry.lod_mask = 2;
                } else {
                    ghost_cars[i]->lod = 2;
                    car_init_load_entry_p(ghost_car_numbers[i], &ghost_car_load_entry);
                    ghost_car_load_entry.lod_mask = 4;
                }
                ghost_car_load_entry.index = i;
                DCFlushRange(ghost_cars[i], 0x460);
                car_get_file_name(ghost_car_load_entry.car, name, 0);
                if (ghost_cars[i]->lod == 1) {
                    sprintf(path, "vehicle/%s_e.arc.lz", name);
                } else {
                    sprintf(path, "vehicle/%s_p.arc.lz", name);
                }
                ghost_cars[i]->archive_id = ArchiveAllocARC(path, 1);
                archive_set_enabled(1);
                ArchiveSetCurrent(ghost_cars[i]->archive_id);
                archive_change_dir("vehicle/");
                car_load_data(&ghost_car_load_entry, ghost_cars[i], 1);
                archive_change_dir("..");
                archive_set_enabled(0);
                if (ghost_cars[i]->archive_id != -1) {
                    ArchiveFreeARC(ghost_cars[i]->archive_id);
                    ghost_cars[i]->archive_id = -1;
                }
                ghost_race_setup_mode = 1;
                ghost_cars[i]->parts = NULL;
                ghost_cars[i]->flags = 0;
            }
            ghost_cars[i]->emblem_models = 0;
        }
        for (i = 0; i < 5; i++) {
            mem_util_set(&ghost_draw_mtxs[i], 0, 0x30);
        }
        for (i = 0; i < ghost_count; i++) {
            burner_free_car_burners(&ghost_car_bodies[i]);
        }
        ghost_next_state = 0;
        ghost_state_id = 0;
        if (mode_current == 9) {
            OSSetCurrentHeap(ghost_old_heap);
        }
    }
}

/* fzgx-tu: ghost_set_run_failed */

void ghost_set_run_failed(u32 value) {
    ghost_run_failed = value;
}

/* fzgx-tu: ghost_request_state */

// State 11 (save_start) keeps the state to return to; the new state starts at the next GhostCalc.

void ghost_request_state(int mode) {
    u32* state = (u32*)"OVERTAKE";

    if ((int)ghost_active == 0) {
        return;
    }

    if (mode == 11) {
        state[(0x1e0 + GHOST_DATA_GROWTH) / 4] = state[(0x1d4 + GHOST_DATA_GROWTH) / 4];
    }

    state[(0x1d8 + GHOST_DATA_GROWTH) / 4] = mode;
}

/* fzgx-tu: ghost_get_count */

int ghost_get_count(void) {
    return (ghost_active != 0) ? ghost_count : 0;
}

/* fzgx-tu: ghost_get_pos */




void *ghost_get_pos(u32 i) {
    u32 n;
    u32 c;
    u32 d;
    if (ghost_active == 0) {
        return 0;
    }
    if (ghost_cars[i] == 0 && ghost_parts_cars[i] == 0) {
        return 0;
    }
    n = ghost_playback_frames[i];
    if (n <= 1 || ghost_frame_times[i][ghost_frame_nums[i] - 1] <= n) {
        return 0;
    }
    if (ghost_last_is_own_run != 0 && ghost_staff_course[0] != 255) {
        c = ghost_count;
        d = c - 2;
        if (i == d) {
            return &ghost_positions[(c - 1)];
        }
        if (i == c - 1) {
            return &ghost_positions[d];
        }
        return &ghost_positions[i];
    }
    return &ghost_positions[i];
}

/* fzgx-tu: ghost_is_loading */

// True while the chosen ghosts are decoded and set up (states 14 to 16).

int ghost_is_loading(void) {
    if ((s32)ghost_active == 0) {
        return 0;
    }

    if (ghost_state_id == 14 ||
        ghost_state_id == 16 ||
        ghost_state_id == 15) {
        return 1;
    }

    return 0;
}

/* fzgx-tu: ghost_is_saving */

// True while the ghost save runs.

int ghost_is_saving(void) {
    if ((s32)ghost_active == 0) {
        return 0;
    }

    {
        s32 state = ghost_state_id;

        if ((u32)(state - 9) <= 4 ||
            (u32)(state - 5) <= 2 ||
            state == 8) {
            return 1;
        }
    }

    return 0;
}

/* fzgx-tu: ghost_clear_race_ghosts */

#if VERSION != VERSION_JPN
// Forget the ghosts chosen for the next race.

void ghost_clear_race_ghosts(void) {
    ghost_staff_course[0] = 0xFF;
    ghost_count = 0;
    ghost_loaded_count[0] = 0;
    ghost_car_numbers[0] = -1;
    ghost_has_own_parts[0] = 0;
    ghost_part_ids.parts[0][0] = 0;
    ghost_part_ids.parts[0][1] = 0;
    ghost_part_ids.parts[0][2] = 0;
    ghost_car_numbers[1] = -1;
    ghost_has_own_parts[1] = 0;
    ghost_part_ids.parts[1][0] = 0;
    ghost_part_ids.parts[1][1] = 0;
    ghost_part_ids.parts[1][2] = 0;
    ghost_car_numbers[2] = -1;
    ghost_has_own_parts[2] = 0;
    ghost_part_ids.parts[2][0] = 0;
    ghost_part_ids.parts[2][1] = 0;
    ghost_part_ids.parts[2][2] = 0;
    ghost_car_numbers[3] = -1;
    ghost_has_own_parts[3] = 0;
    ghost_part_ids.parts[3][0] = 0;
    ghost_part_ids.parts[3][1] = 0;
    ghost_part_ids.parts[3][2] = 0;
    ghost_car_numbers[4] = -1;
    ghost_has_own_parts[4] = 0;
    ghost_part_ids.parts[4][0] = 0;
    ghost_part_ids.parts[4][1] = 0;
    ghost_part_ids.parts[4][2] = 0;
}
#endif

/* Retail .data after the group's literals: strings that later functions of this TU use. */







#undef FZGX_TYPEDEF_Vec3
#undef FZGX_TYPEDEF_FnObject
#undef FZGX_TYPEDEF_GhostObject
#undef FZGX_TYPEDEF_GhostGoalRecord
#undef FZGX_TYPEDEF_GhostGoalTime
#undef FZGX_TYPEDEF_Source
#undef FZGX_TYPEDEF_LocalStruct
#undef FZGX_TYPEDEF_E573CObj
#undef FZGX_TYPEDEF_Camera
#undef FZGX_TYPEDEF_V3
#undef FZGX_TYPEDEF_GVec
#undef FZGX_TYPEDEF_GColor
#undef FZGX_TYPEDEF_GhostVec
#undef FZGX_TYPEDEF_GhostPartSelection
#undef FZGX_TYPEDEF_GhostVec4
#undef FZGX_TYPEDEF_GhostQuat
#undef FZGX_TYPEDEF_ARQRequest
#undef REL_MAIN_REL_PHYS_H
#undef GAME_MAIN_REL_PHYS_TYPES_H

/* LOST CODE (docs/LOST_CODE.md): the first function that used ghost_selected is gone. Only the position of the
 * variable is left.
 * STRIPPED-FUNCTION STAND-IN, not original code. MWCC emits uninitialised .bss objects in first-use order;
 * retail places the record-flag words ghost_selected before every object ghost_start_list_load touches, although the first
 * retail function that uses them is ghost_is_shown. A function the linker stripped (it is compiled where it is
 * defined) must have touched them here; this stub stands in for it and is stripped too (strip_allow.txt). */
static void ghost_standin_clear_selected(void) { ghost_selected.bits_0_31 = 0; }

/* fzgx-tu: ghost_start_list_load */


void ghost_start_list_load(void) {
    
    void **entry = ghost_list_frames;
    s32 i;
    MemcardRequest local;

    for (i = 0; i < 0x7f; i++, entry++) {
        if (*entry != 0) {
            alloc_free_to_heap(__OSCurrHeap, *entry, (const char *)"ghost.c", GHOST_LINE(0x626));
        }
    }

    ghost_menu_course = -1;
    ghost_list_requested = 1;
    mem_util_set(ghost_list, 0, 0x13d8);
    mem_util_set(ghost_list_frames, 0, 0x1fc);

    if (memcard_is_card_inserted(0) == 0 && memcard_is_card_inserted(1) == 0) {
        ghost_list_load_pending = 0;
        return;
    }

    memcard_free_file_lists();
    memcard_init_file_lists();
    mem_util_set(&local, 0, sizeof(local));
    mem_util_set(&memcard_files, 0, 0x30);
    local.file_type = 2;
    local.buffer = &memcard_files;
    local.file_types = 4;

    if (memcard_is_card_inserted(0) != 0 && memcard_is_card_inserted(1) != 0) {
        memcard_start_request(4, 2, &local);
    } else {
        memcard_start_request(4, 4, &local);
    }

    ghost_list_load_pending = 1;
    ghost_menu_cursor = 0;
    ghost_clear_selected();
    ghost_menu_open_timer = 0x14;
    ghost_menu_cleared_s32 = 0;
    ghost_menu_cleared_u8 = 0;
    ghost_menu_top = 0;
}

/* fzgx-tu: ghost_update_list_load */


s32 ghost_update_list_load(void) {
	s32 j;
	s32 count;
	GhostSlot swap_slot;
	void* tmpbuf;
	s32 i;

	if (memcard_get_busy_slots() != 0) {
		return 1;
	}

	if (ghost_list_load_pending == 0) {
		return 0;
	}

	if (memcard_has_succeeded() == 0) {
		OSReport((const char*)(u8 *)"result_code: %d\n", memcard_get_result());
		ghost_list_load_pending = 0;
		return 1;
	}

	for (i = 0; i < 127; i++) {
		if (memcard_files[0][i].size != 0 && memcard_files[0][i].info != 0) {
			void* src = memcard_files[0][i].info;
			void* buf;

			mem_util_copy(&ghost_list[i], src, 0x28);

			if (ghost_list_frames[i] != 0) {
				alloc_free_to_heap(__OSCurrHeap, (void *)(ghost_list_frames[i]), (const char *)((u8 *)"ghost.c"), GHOST_LINE(0x67c));
			}

			buf = alloc_zeroed_from_heap(__OSCurrHeap, 0x3e80, (const char *)((u8 *)"ghost.c"), GHOST_LINE(0x67e));
			mem_util_copy(buf, (u8*)src + 0x28, 0x3e80);
			alloc_free_to_heap(__OSCurrHeap, (void *)(memcard_files[0][i].info), (const char *)((u8 *)"ghost.c"), GHOST_LINE(0x682));
			memcard_files[0][i].info = 0;

			ghost_list_frames[i] = alloc_zeroed_from_heap(__OSCurrHeap, 0x3e80, (const char *)((u8 *)"ghost.c"), GHOST_LINE(0x685));
			mem_util_copy(ghost_list_frames[i], buf, 0x3e80);
			alloc_free_to_heap(__OSCurrHeap, (void *)buf, (const char *)((u8 *)"ghost.c"), GHOST_LINE(0x689));
		} else {
			mem_util_set(&ghost_list[i], 0, 0x28);
			ghost_list_frames[i] = 0;
		}
	}

	count = 0;
	for (i = 0; i < 127; i++) {
		if (ghost_list_frames[i] != 0) {
			count++;
		}
	}

	for (i = 0; i < count - 1; i++) {
		for (j = i; j < count; j++) {
			if (((ghost_list[i].time.ms) + ((ghost_list[i].time.sec * 1000) + (ghost_list[i].time.min * 60000))) >
				(((ghost_list[j].time.sec * 1000) + (60000 * ghost_list[j].time.min)) + (ghost_list[j].time.ms))) {
				swap_slot = ghost_list[i];
				ghost_list[i] = ghost_list[j];
				ghost_list[j] = swap_slot;

				tmpbuf = ghost_list_frames[i];
				ghost_list_frames[i] = ghost_list_frames[j];
				ghost_list_frames[j] = tmpbuf;
			}
		}
	}

	ghost_list_load_pending = 0;
	return 1;
}

#ifndef FZGX_TYPEDEF_Vec3

#define FZGX_TYPEDEF_Vec3

#endif

#ifndef FZGX_TYPEDEF_FnObject

#define FZGX_TYPEDEF_FnObject

#endif

#ifndef FZGX_TYPEDEF_GhostObject

#define FZGX_TYPEDEF_GhostObject

#endif

#ifndef FZGX_TYPEDEF_GhostGoalRecord

#define FZGX_TYPEDEF_GhostGoalRecord

#endif

#ifndef FZGX_TYPEDEF_GhostGoalTime

#define FZGX_TYPEDEF_GhostGoalTime

#endif

#ifndef FZGX_TYPEDEF_Source

#define FZGX_TYPEDEF_Source

#endif

#ifndef FZGX_TYPEDEF_LocalStruct

#define FZGX_TYPEDEF_LocalStruct

#endif

#ifndef FZGX_TYPEDEF_E573CObj

#define FZGX_TYPEDEF_E573CObj

#endif

#ifndef FZGX_TYPEDEF_Camera

#define FZGX_TYPEDEF_Camera

#endif

#ifndef FZGX_TYPEDEF_V3

#define FZGX_TYPEDEF_V3

#endif

#ifndef FZGX_TYPEDEF_GVec

#define FZGX_TYPEDEF_GVec

#endif

#ifndef FZGX_TYPEDEF_GColor

#define FZGX_TYPEDEF_GColor

#endif

#ifndef FZGX_TYPEDEF_GhostVec

#define FZGX_TYPEDEF_GhostVec

#endif

#ifndef FZGX_TYPEDEF_GhostPartSelection

#define FZGX_TYPEDEF_GhostPartSelection

#endif

#ifndef FZGX_TYPEDEF_GhostVec4

#define FZGX_TYPEDEF_GhostVec4

#endif

#ifndef FZGX_TYPEDEF_GhostQuat

#define FZGX_TYPEDEF_GhostQuat

#endif

#ifndef FZGX_TYPEDEF_ARQRequest

#define FZGX_TYPEDEF_ARQRequest

#endif

/* fzgx-tu: ghost_count_for_course */

int ghost_count_for_course(void) {
    int result;
    GhostSlot *entry;
    int i;

    if (memcard_get_busy_slots() != 0) {
        return 0;
    }

    if (ghost_list_requested == 0) {
        return 0;
    }

    result = ghost_is_staff_ghost_owned(race_select.course) != 0;
    entry = ghost_list;
    for (i = 0; i < 0x7f; i++) {
        if (race_select.course == entry[i].row.course) {
            result++;
        }
    }

    return result;
}

#undef FZGX_TYPEDEF_Vec3
#undef FZGX_TYPEDEF_FnObject
#undef FZGX_TYPEDEF_GhostObject
#undef FZGX_TYPEDEF_GhostGoalRecord
#undef FZGX_TYPEDEF_GhostGoalTime
#undef FZGX_TYPEDEF_Source
#undef FZGX_TYPEDEF_LocalStruct
#undef FZGX_TYPEDEF_E573CObj
#undef FZGX_TYPEDEF_Camera
#undef FZGX_TYPEDEF_V3
#undef FZGX_TYPEDEF_GVec
#undef FZGX_TYPEDEF_GColor
#undef FZGX_TYPEDEF_GhostVec
#undef FZGX_TYPEDEF_GhostPartSelection
#undef FZGX_TYPEDEF_GhostVec4
#undef FZGX_TYPEDEF_GhostQuat
#undef FZGX_TYPEDEF_ARQRequest

/* fzgx-tu: ghost_update_select_menu */

#if VERSION == VERSION_JPN
/* GFZJ01 defines the "no ghost data" table (ghost_staff_labels) first, so the staff labels sit in ghost_select_titles. */
#define GHOST_STAFF_LABELS ghost_select_titles
#else
#define GHOST_STAFF_LABELS ghost_staff_labels
#endif



/* squared length of v */
static inline f32 ghost_vec_len_sq(Vec3 *v) {
    f32 x = v->x;
    f32 y = v->y;
    f32 z = v->z;

    return mathutil_sum_of_sq_3(x, y, z);
}

void ghost_update_select_menu(void)
{
    FontDrawPacket arrow;
    FontDrawPacket selection;
    FontDrawPacket badge;
    char name[32];
    GXColor panelColor;
    GXColor selectionColor;
    s16 courseA;
    s16 courseB;
    u32 count;
    u32 current;
    u32 shown;
    u8 hasStaff;
    u32 row;
    u32 i;
    u32 matches;
    u32 index;
    u32 marked;
    u32 staff_index;
    u32 height;
    s32 oldTimer;
    s32 cursor;
    f32 t;
    f64 pulse;

    panelColor = (GXColor){0xFF, 0xFF, 0xFF, 0xFF};
    if (memcard_get_busy_slots()) return;
    if ((ghost_list_requested) == 0) return;
    if (memcard_is_card_inserted(0) == 0 && memcard_is_card_inserted(1) == 0) {
        ghost_store_selected();
        return;
    }
    if (race_select.course != (ghost_menu_course)) {
        ghost_menu_course = race_select.course;
        ghost_menu_cursor = 0;
        ghost_clear_selected();
        ghost_menu_top = 0;
    }
    {
        u32 padB, padA;
        if (((padA = pad_buttons[0].repeat.buttons) & 1) || ((padB = pad_buttons[0].repeat.analog) & 1) ||
            ((padA >> 1) & 1) || ((padB >> 1) & 1) || ((pad_buttons[0].pressed.buttons >> 9) & 1)) {
            ghost_menu_cursor = 0;
            ghost_clear_selected();
            ghost_menu_top = 0;
        }
    }
    if (ghost_is_staff_ghost_owned(race_select.course)) {
        hasStaff = 1;
        count = 1;
    } else {
        hasStaff = 0;
        count = 0;
    }
    if ((ghost_list_requested) != 0) {
        for (i = 0; i < 127; i++) {
            if (race_select.course == ghost_list[i].row.course) count++;
        }
    }
    if (count == 0) return;
    oldTimer = ghost_menu_open_timer;
    ghost_menu_open_timer = oldTimer - 1;
    if (oldTimer > 0) {
        t = (20 - (ghost_menu_open_timer)) / 2e+01f;
        if (count < 7) {
            height = count * 244 / 7;
            sprite_draw_frame((u8 *)&panelColor, 525.0f,
                (210 - ((244 - height) >> 1)),
                201.0f * t, t * (height + 10), 0.0208f);
        } else {
            sprite_draw_frame((u8 *)&panelColor, 525.0f, 2.1e+02f,
                201.0f * t, 254.0f * t, 0.0208f);
        }
        return;
    }
    {
#if VERSION == VERSION_JPN
        sprite_draw_text_in_frame((u8 *)&panelColor,
            519.0f, 70.0f, 0.021f, 12.0f, 0.5f, "GHOST SELECT");
#else
        sprite_draw_text_in_frame((u8 *)&panelColor,
            519.0f, 70.0f, 0.021f, 12.0f, 0.5f, ghost_select_titles[main_language]);
#endif
    }
    if (count < 7) {
        height = count * 244 / 7;
        sprite_draw_frame((u8 *)&panelColor, 5.2e+02f,
            (210 - ((244 - height) >> 1)), 211.0f,
            (height + 10), 0.0208f);
        memcard_draw_scroll_bar(0x265, 0x58, 0.0207f, 16.0f,
            height, 0.0f, 1.0f);
    } else {
        sprite_draw_frame((u8 *)&panelColor, 5.2e+02f, 2.1e+02f,
            211.0f, 254.0f, 0.0208f);
        memcard_draw_scroll_bar(0x265, 0x58, 0.0207f, 16.0f,
            244.0f, (ghost_menu_top) / (f32)count, 7.0f / count);
    }
    if ((pad_buttons[0].pressed.buttons >> 10) & 1) {
        if (ghost_menu_cursor == 0 && hasStaff) {
            index = 0;
        } else {
            matches = 0;
            for (index = 0; index < 127; index++) {
                if (race_select.course == ghost_list[index].row.course) {
                    if (hasStaff) {
                        if (matches == (u32)ghost_menu_cursor - 1) { index++; break; }
                    } else {
                        if (matches == ghost_menu_cursor) { index++; break; }
                    }
                    matches++;
                }
            }
        }
        marked = index;
        if (ghost_is_selected(index) == 0) sound_se_play(0xA9011100);
        else sound_se_play(0xA9011000);
        if (ghost_is_selected(marked) == 0) {
            int activeCount = 0;
            for (i = 0; i < 127; i++) {
                if ((u32)activeCount >= 4) ghost_unset_selected(i);
                if (ghost_is_selected(i) != 0) activeCount++;
            }
        }
        ghost_toggle_selected(marked);
    }
    if (((pad_buttons[0].repeat.buttons >> 3) & 1) || ((pad_buttons[0].repeat.analog >> 3) & 1)) {
        sound_se_play(0xA9011300);
        ghost_menu_cursor = (ghost_menu_cursor + count - 1) % count;
    } else if (((pad_buttons[0].repeat.buttons >> 2) & 1) || ((pad_buttons[0].repeat.analog >> 2) & 1)) {
        sound_se_play(0xA9011300);
        ghost_menu_cursor = (ghost_menu_cursor + count + 1) % count;
    }
    cursor = ghost_menu_cursor;
    if (cursor < ghost_menu_top) ghost_menu_top = cursor;
    if (cursor - ghost_menu_top > 6) ghost_menu_top = cursor - 6;
    if ((ghost_menu_top) < 0) (ghost_menu_top) = 0;
    if (ghost_menu_top > count - 7) (ghost_menu_top) = count - 7;
    if (count > 7) {
        if ((ghost_menu_top) > 0) {
            arrow = sprite_default_packet;
            arrow.image = 0x9A00;
            arrow.x = 524.0f;
            arrow.y = 84.0f;
            arrow.flags = 10;
            arrow.color = (GXColor){0x00, 0xFF, 0xFF, 0x00};
            arrow.rotation_z = 0x4000;
            arrow.scale_x *= 0.4000000059604645 + 0.20000000298023224 * PPC_FABS(mathutil_sin((game_frame_count << 9)));
            arrow.scale_y *= 0.4000000059604645 + 0.20000000298023224 * PPC_FABS(mathutil_sin((game_frame_count << 9)));
            arrow.alpha = 1.0 - 0.5 * PPC_FABS(mathutil_sin((game_frame_count << 9)));
            SprToBuf(&arrow);
        }
        if (ghost_menu_top < count - 7) {
            arrow = sprite_default_packet;
            arrow.image = 0x9A00;
            arrow.x = 524.0f;
            arrow.y = 336.0f;
            arrow.flags = 10;
            arrow.color = (GXColor){0x00, 0xFF, 0xFF, 0x00};
            arrow.rotation_z = -0x4000;
            arrow.scale_x *= 0.4000000059604645 + 0.20000000298023224 * PPC_FABS(mathutil_sin((game_frame_count << 9)));
            arrow.scale_y *= 0.4000000059604645 + 0.20000000298023224 * PPC_FABS(mathutil_sin((game_frame_count << 9)));
            arrow.alpha = 1.0 - 0.5 * PPC_FABS(mathutil_sin((game_frame_count << 9)));
            SprToBuf(&arrow);
        }
    }
    selection = sprite_default_packet;
    selection.image = 18;
    selection.scale_x = 23.7f;
    selection.scale_y = 4.26f;
    selection.x = 419.0f;
    selection.y = (88 + (ghost_menu_cursor - (ghost_menu_top)) * 35);
    selection.alpha = 0.7f;
    selectionColor = (GXColor){0xFF, 0xFF, 0x00, 0xFF};
    selectionColor.b = 127.0 + 128.0 * PPC_FABS(mathutil_sin((game_frame_count << 9)));
    selection.z = 0.0209f;
    selection.color = selectionColor;
    SprToBuf(&selection);
    font_reset();
    font_disable_shadow();
    font_set_scale(0.56f, 0.56f);
    font_set_spacing(-2.0f, 0.0f);
    font_set_z(0.0201f);
#if VERSION != VERSION_JPN
    if (main_language != 5) {
        font_enable_flags(0x80000000);
        font_set_space_scale(0.5f);
        font_set_spacing(0.0f, 0.0f);
    }
#endif
    if (count != 0) {
        current = ghost_menu_top;
        shown = 0;
        row = 0;
        while (current < 127) {
            if (shown <= 6) {
                if (current == 0 && hasStaff) {
                    sels_find_cup_course(race_select.course, &courseA, &courseB);
                    staff_index = courseB + (courseA - 1) * 6;
#if VERSION != VERSION_JPN
                    if (main_language != 5) font_set_spacing(0.0f, 0.0f);
#endif
                    if (ghost_is_selected(0) != 0) {
                        font_set_color((GXColor){0xFF, 0xFF, 0x00, 0x00});
                    } else {
                        font_set_color((GXColor){0xC0, 0xC0, 0xC0, 0x00});
                    }
                    font_set_pos(425.0f, (row + 92));
                    font_printf(GHOST_STAFF_LABELS[main_language]);
                    font_set_pos(496.0f, (row + 105));
#if VERSION != VERSION_JPN
                    font_set_spacing(-2.0f, 0.0f);
#endif
                    staff_index = ghost_staff_times[staff_index];
                    font_printf("%02d:%02d:%03d", (staff_index >> 20) & 255, (staff_index >> 12) & 255, staff_index & 4095);
                    if (ghost_is_staff_ghost_beaten(race_select.course)) {
                        badge = sprite_default_packet;
                        badge.image = 0xA107;
                        badge.flags = 10;
                        badge.u0 = 0.5f;
                        badge.u1 = 0.75f;
                        badge.x = VERSION_SELECT(527.0f, 485.0f, 527.0f);
                        badge.y = (row + VERSION_SELECT(99, 112, 99));
                        pulse = PPC_FABS(mathutil_sin(game_frame_count << 9)) < 0.1 ? 0.1
                              : PPC_FABS(mathutil_sin(game_frame_count << 9)) > 1.0 ? 1.0
                              : PPC_FABS(mathutil_sin(game_frame_count << 9));
                        badge.scale_x = 0.8999999761581421 * (0.25 * pulse);
                        badge.scale_y = 0.9f;
                        badge.color = (GXColor){64.0 + 191.0 * PPC_FABS(mathutil_sin((game_frame_count << 9))), 64.0 + 191.0 * PPC_FABS(mathutil_sin((game_frame_count << 9))), 64.0 + 191.0 * PPC_FABS(mathutil_sin((game_frame_count << 9))), 0xFF};
                        badge.z = 0.02f;
                        SprToBuf(&badge);
                    }
                    shown++;
                    row += 35;
                } else {
#if VERSION != VERSION_JPN
                    if (main_language != 5) font_set_spacing(0.0f, 0.0f);
#endif
                    matches = 0;
                    for (index = 0; index < 127; index++) {
                        if (race_select.course == ghost_list[index].row.course) {
                            if (hasStaff) {
                                if (matches == current - 1) { index++; break; }
                            } else {
                                if (matches == current) { index++; break; }
                            }
                            matches++;
                        }
                    }
                    if (index < 127) {
                        if (ghost_is_selected(index) != 0) {
                            font_set_color((GXColor){0xFF, 0xFF, 0x00, 0x00});
                        } else {
                            font_set_color((GXColor){0xC0, 0xC0, 0xC0, 0x00});
                        }
                        if (ghost_list[index - 1].row.present) {
                            font_set_pos(425.0f, (row + 92));
                            if (ghost_list[index - 1].row.car >= 0x29 && ghost_list[index - 1].row.car < 0x3a)
                                font_printf("%s", ghost_original_machine_labels[main_language]);
                            else
                                font_printf("%s", car_get_name(ghost_list[index - 1].row.car, (s16)main_language, name));
#if VERSION != VERSION_JPN
                            font_set_spacing(-2.0f, 0.0f);
#endif
                            font_set_pos(496.0f, (row + 105));
                            font_printf("%02d:%02d:%03d", ghost_list[index - 1].time.min, ghost_list[index - 1].time.sec, ghost_list[index - 1].time.ms);
                            shown++;
                            row += 35;
                        }
                    }
                }
            }
            current++;
        }
    }
    font_reset();
    font_disable_shadow();
}

/* fzgx-tu: ghost_is_list_requested */

// True while the list for the ghost menu is asked for.

u32 ghost_is_list_requested(void) {
    return ghost_list_requested;
}


/* fzgx-tu: ghost_store_selected */

#ifndef FZGX_TYPEDEF_GhostRecord

#define FZGX_TYPEDEF_GhostRecord

#endif


/* the retail TU's .data up to this function's last string: MWCC addresses it off one section base */


#define ghostFile    "ghost.c"

#define ghostListRequested ghost_list_requested

#define ghostRecords ghost_list

#define ghostData    ghost_list_frames

#define ghostStaffCourse      ghost_staff_course[0]

#define ghostCount   ghost_count

#define ghostLoadedCount  ghost_loaded_count[0]

#define FREE_BUF(arr, line)                                         \
    if (arr[i] != NULL) {                                           \
        alloc_free_to_heap(__OSCurrHeap, (void *)(arr[i]), (const char *)ghostFile, line);           \
        arr[i] = NULL;                                              \
    }

void ghost_store_selected(void)
{
    char textA[256];
    char textB[256];
    char textC[256];
    RaceSelect *state;
    GhostRecord *rec;
    u8 *p;
    u32 i;
    u32 n;

    if (ghostListRequested == 0) {
        return;
    }
    state = &race_select;
    ghostCount = 0;
    ghostListRequested = 0;
    ghostStaffCourse = 0xff;
    if (ghost_is_staff_ghost_owned(state->course) != 0 && ghost_is_selected(0) != 0) {
        sprintf(textA, "./staff_ghost/ghost%d.dat", ghostStaffCourse = state->course);
    }

    for (i = 0; i < 5; i++) {
        FREE_BUF(ghost_frame_times, GHOST_LINE(0x85a))
        FREE_BUF(ghost_xs, GHOST_LINE(0x85b))
        FREE_BUF(ghost_ys, GHOST_LINE(0x85c))
        FREE_BUF(ghost_zs, GHOST_LINE(0x85d))
        FREE_BUF(ghost_pitches, GHOST_LINE(0x85e))
        FREE_BUF(ghost_yaws, GHOST_LINE(0x85f))
        FREE_BUF(ghost_rolls, GHOST_LINE(0x860))
        FREE_BUF(ghost_laps, GHOST_LINE(0x861))
        FREE_BUF(ghost_lap_progress, GHOST_LINE(0x862))
        sprintf(textB, "save_\?\?\?[%d]\n", i);
    }

    ghostCount = 0;
    for (i = 0; i < 5; i++) {
        ghost_car_numbers[i] = -1;
        ghost_has_own_parts[i] = 0;
        ghost_part_ids.parts[i][0] = 0;
        ghost_part_ids.parts[i][1] = 0;
        ghost_part_ids.parts[i][2] = 0;
    }

    for (i = 0; i < 127; i++) {
        if (ghost_is_selected(i + 1) != 0) {
            rec = &ghostRecords[i].rec;
            n = ghostCount;
            ghost_part_ids.parts[n][0] = rec->body_part;
            ghost_part_ids.parts[n][1] = rec->cockpit_part;
            ghost_car_numbers[n] = rec->car;
            ghost_has_own_parts[n] = rec->has_parts;
            ghost_part_ids.parts[n][2] = rec->booster_part;
            p = alloc_zeroed_from_heap(__OSCurrHeap, 0x3ec0, (const char *)ghostFile, GHOST_LINE(0x87f));
            mem_util_set(p, 0, 0x3ea8);
            *(GhostRecord *)p = *rec;
            mem_util_copy(p + 0x28, ghostData[i], rec->frame_num << 4);
            ghost_write_aram(0xf24000 + ghostCount * 0x3ec0, p, 0x3ec0);
            alloc_free_to_heap(__OSCurrHeap, (void *)p, (const char *)ghostFile, GHOST_LINE(0x895));
            ghostCount++;
        }
    }

    ghostLoadedCount = ghostCount;
    if (ghost_is_staff_ghost_owned(state->course) != 0 && ghost_is_selected(0) != 0) {
        ghostCount++;
    }

    for (i = 0; i < 127; i++) {
        if (ghostData[i] != NULL) {
            alloc_free_to_heap(__OSCurrHeap, (void *)(ghostData[i]), (const char *)ghostFile, GHOST_LINE(0x8b0));
            sprintf(textC, "ghost_data[%d]\n", i);
            ghostData[i] = NULL;
        }
    }
    ghost_clear_selected();
}

#undef FZGX_TYPEDEF_GhostRecord
#undef ghostFile
#undef ghostListRequested
#undef ghostRecords
#undef ghostData
#undef ghostStaffCourse
#undef ghostCount
#undef ghostLoadedCount
#undef FREE_BUF

/* fzgx-tu: ghost_calc_idle */

// ghost_calc_idle: empty in retail (single blr).

void ghost_calc_idle(void) {
}

/* fzgx-tu: ghost_disp_idle */

// ghost_disp_idle: empty in retail (single blr).

void ghost_disp_idle(void) {
}

/* fzgx-tu: ghost_calc_start */


void ghost_calc_start(void)
{
    

    ghost_run_is_finished = 0;
    ghost_result = 0;
    ghost_staff_result = 0;
    ghost_player_progress = car_get_progress(0);
    ghost_previous_lap_progress = 0.0f;
    ghost_player_lap_progress = 0.0f;
    ghost_player_lap = 0;
    ghost_previous_lap = 0;
    ghost_lap_count = 0;
    ghost_lap_time_diff_timer = 0;
    if (replay_is_playing() == 0) {
        ghost_run_frame_num = 0;
        ghost_run_next_frame = (uintptr_t)ghost_run_frames;
        ghost_run_next_keep_flag = (uintptr_t)ghost_run_keep_flags;
        ghost_run_finished = 0;
        ghost_run_time = 0;
        ghost_run_keep_next_frame = 0;
        ghost_calc_race();
        ghost_next_state = 2;
        ghost_run_kept_num = 0;
        ghost_spin_attack_frames = 0;
    } else {
        ghost_next_state = 3;
    }
    {
        s32 *pd = ghost_has_own_parts;
        void **pa = (void **)ghost_cars;
        u8 *pe = (u8 *)&ghost_car_bodies[0];
        CarPart **pc = ghost_parts_cars;
        u32 i;
        for (i = 0; i < ghost_count; i++) {
            if (*pd == 0) {
                burner_set_new_burner_brightness(0.3f);
                burner_create_car_burners(pe, *pa);
                burner_set_new_burner_brightness(0.0f);
            } else {
                burner_set_new_burner_brightness(0.3f);
                burner_create_car_burners(pe, (u8 *)*pc + 0x6e0);
                burner_set_new_burner_brightness(0.0f);
            }
            pd++;
            pa++;
            pe += 0x620;
            pc++;
        }
    }
}

/* fzgx-tu: ghost_disp_start */

void ghost_disp_start(void) {
    StoryGhostStartDisp();
}

/* fzgx-tu: ghost_calc_race */

/* Data-ownership blocker: this block is scheduled against a declared 0x3BDC-byte object, which the
   8-byte (*(GV_ECF68_lbl_1_bss_7B180 *)&ghost_run_time) in globals.h cannot give it (step 2 splits the objects). */


/* game/vec3.h: inlined above */

void ghost_calc_race(void) {
        u32 frame_num;
    u32 size_or_flags;
    CarBody *car;
    u32 frame;
    f32 momentum_len;
    f32 lap_progress;
    u32 i;
    u8 lap_count;
    s32 max_diff;
    u32 k;
    f32 model_mtx[3][4];
    u32 packed_x;
    u32 packed_y;
    u32 packed_z;
    s16 pitch;
    s16 yaw;
    s16 roll;
    frame_num = ghost_run_frame_num;
    size_or_flags = ((frame_num / 40 + ghost_run_kept_num) << 4) + 40;
    if (frame_num >= 28800 || size_or_flags > 16000) {
        ghost_too_big_to_save = 1;
    } else {
        ghost_buffer_free_ratio = 1.0f - size_or_flags / 1.6e+04f;
        car = (CarBody *)car_get_body(0);
        if ((car->flags & 4) != 0) {
            ghost_airborne_frames++;
        } else {
            ghost_airborne_frames = 0;
        }
        if ((car->flags & 8) != 0) {
            ghost_spin_attack_frames++;
        } else if (ghost_spin_attack_frames != 0) {
            ghost_spin_attack_frames = 0;
        }
        if ((s32)ghost_is_spin_attack_sample_due() != 0) {
            *(u8 *)ghost_run_next_keep_flag = 1;
        } else {
            size_or_flags = car->flags;
            if ((size_or_flags & 4) != 0 && (s32)ghost_airborne_frames < 3) {
                for (frame = ghost_run_time - 14; frame < ghost_run_time - 10; frame++) {
                    if ((s32)frame > 0) {
                        *(u8 *)(((uintptr_t)ghost_run_keep_flags) + frame) = 1;
                    }
                }
                ghost_run_keep_next_frame = 1;
                *(u8 *)ghost_run_next_keep_flag = 1;
            } else {
                if ((size_or_flags & 0x800000) != 0 || (size_or_flags & 0x10) != 0) {
                    momentum_len = mathutil_sqrt(ghost_vec_len_sq(&car->momentum));
                    {
                    f64 speed = momentum_len / car->mass;
                    if (216.0 * speed > 500.0) {
                        ghost_run_keep_next_frame = 1;
                        *(u8 *)ghost_run_next_keep_flag = 1;
                        /* Goto: this successful speed test skips the remaining flag tests. */
                        goto packed_flag;
                    }
                    }
                }
                if (car->restart_timer == 60) {
                    ghost_run_keep_next_frame = 1;
                    *(u8 *)ghost_run_next_keep_flag = 1;
                } else if ((s32)ghost_run_keep_next_frame != 0) {
                    ghost_run_keep_next_frame = 0;
                    *(u8 *)ghost_run_next_keep_flag = 1;
                } else {
                    *(u8 *)ghost_run_next_keep_flag = 0;
                }
            }
        }
packed_flag:
        if (*(u8 *)ghost_run_next_keep_flag != 0) {
            ghost_run_kept_num++;
        }
        car_get_model_mtx(0, model_mtx);
        mathutil_mtxA_from_mtx((Vec3 *)model_mtx);
        mathutil_mtxA_to_roll_yaw_pitch(&roll, &yaw, &pitch);
        ((GhostFrame *)ghost_run_next_frame)->pitch = pitch >> 8;
        ((GhostFrame *)ghost_run_next_frame)->yaw = yaw;
        ((GhostFrame *)ghost_run_next_frame)->roll = roll >> 8;
        ((GhostFrame *)ghost_run_next_frame)->frame_delta = ghost_run_time - ghost_run_last_sample_time;
        packed_x = ghost_pack_float(&model_mtx[0][3]);
        packed_y = ghost_pack_float(&model_mtx[1][3]);
        packed_z = ghost_pack_float(&model_mtx[2][3]);
        ghost_pack_pos(&((GhostFrame *)ghost_run_next_frame)->pos_packed0, &packed_x, &packed_y, &packed_z);

        lap_progress = ghost_player_progress->lap_distance / ghost_player_progress->course_length;
        ghost_player_lap_progress = lap_progress;
        if (0.8 < lap_progress &&ghost_previous_lap_progress < 0.2) {
            ghost_player_lap--;
        } else if (0.8 < ghost_previous_lap_progress && lap_progress < 0.2) {
            ghost_player_lap++;
        }
        ghost_previous_lap_progress = lap_progress;
        ((GhostFrame *)ghost_run_next_frame)->lap = ghost_player_lap;
        ((GhostFrame *)ghost_run_next_frame)->lap_progress = (s32)(65535.0f * ghost_player_lap_progress);
        ghost_run_next_frame += sizeof(GhostFrame);
        ghost_run_next_keep_flag++;
        ghost_run_frame_num++;
        ghost_run_last_sample_time = ghost_run_time;
        ghost_run_time++;

        if (ghost_state_id == 2) {
            for (i = 0; i < ghost_count; i++) {
                ghost_eval_mtx(i, &ghost_matrices[i]);
                ghost_eval_pos(i, (V3 *)&ghost_car_positions[i]);
                ghost_eval_time_diff(i, &ghost_time_diffs[i]);
                if (game_is_paused2() == 0) {
                    if (ghost_playback_frames[i] < ghost_frame_times[i][ghost_frame_nums[i] - 1]) {
                        ghost_playback_frames[i]++;
                    }
                }
                ghost_eval_mtx(i, ghost_body_matrices[i]);
                ghost_eval_pos(i, (V3 *)ghost_body_positions[i]);
                if (ghost_shown != 0) {
                    ghost_update_car_body((FnObject *)&ghost_car_bodies[i], i, (f32 *)ghost_body_positions[i], (f32 *)&ghost_car_positions[i], ghost_body_matrices[i]);
                } else {
                    mem_util_set(&ghost_car_bodies[i], 0, 1568);
                }
            }
            if ((*(u32 *)car & 0x40000) != 0) {
                /* Keep the current-lap snapshot for the following comparisons. */
                s32 currentLap;
                if ((s8)ghost_previous_lap != (currentLap = ghost_player_lap)) {
                    lap_count = ghost_lap_count;
                    if (currentLap > (s8)lap_count && (s8)lap_count < 3) {
                        ghost_lap_count = lap_count + 1;
                        ghost_lap_time_diff_timer = 120;
                        max_diff = 0xF0000001;
                        ghost_lap_time_diff = max_diff;
                        for (k = 0; k < ghost_count; k++) {
                            if (max_diff < ghost_time_diffs[k]) {
                                max_diff = ghost_time_diffs[k];
                            }
                        }
                        ghost_lap_time_diff = max_diff;
                        if (ghost_ms_after_goal != 0) {
                            ghost_lap_time_diff = max_diff + ghost_ms_after_goal;
                        }
                    }
                }
            }
            ghost_previous_lap = ghost_player_lap;
        }
    }
}

#undef GAME_MAIN_REL_GHOST_TYPES_H
#undef DOLPHIN_AR_H
#undef LAYOUT_CHECK_H
#undef LAYOUT_CHECK_JOIN2
#undef LAYOUT_CHECK_JOIN
#undef CHECK_SIZE
#undef CHECK_OFFSET
#undef FZGX_TYPEDEF_ARQRequest
#undef GAME_VEC3_H
#undef FZGX_TYPEDEF_Vec3
#undef FZGX_TYPEDEF_FnObject

/* fzgx-tu: ghost_disp_race */

#ifndef FZGX_TYPEDEF_GVec

#define FZGX_TYPEDEF_GVec

#endif

#ifndef FZGX_TYPEDEF_GColor

#define FZGX_TYPEDEF_GColor

#endif

/* the retail TU .data ahead of the string literals */


#define gclamp(x, lo, hi) ((x) < (lo) ? (lo) : ((x) > (hi) ? (hi) : (x)))

#define gfade(d) (2.0f * (gclamp((d) - 15.0f, 0.0f, 5e+01f) / 35.0f))

#define SCREEN_SCALE (camera_get_view_count() == 1 ? 1.0f : 0.8f)

#define SIGN_CHAR(t) ((t) > 0 ? ':' : ((t) < 0 ? ';' : ' '))

/* Dead-store elimination off, as StoryGhostStartDisp in this file: retail keeps the fade reset
 * before the ghost loop until register allocation. */
void ghost_disp_race(void) {
    s32 i;
    s32 best;
    s32 lod;
    f32 d;
    f32 fade;
    f32 len;
    f32 alpha;
    u16 frames;
    GMtx mtx;
    GMtx base_mtx;
    GVec pos;
    GVec cam;

    if (ghost_active == 0) {
        return;
    }
    if (fade_is_active() != 0) {
        s32 n;
        for (n = 0; n < ghost_count; n++) {
            burner_free_car_burners(&ghost_car_bodies[n]);
        }
        return;
    }
    if (ghost_count <= 1) {
        lod = 0;
    } else if (ghost_count <= 3) {
        lod = 1;
    } else {
        lod = 2;
    }
    best = 0x80000001;  /* fzgx-allow: A1 sentinel (INT_MIN + 1), not an address */
    for (i = 0; i < ghost_count; i++) {
        mem_util_set(&ghost_draw_mtxs[i], 0, sizeof(GMtx));
        mathutil_mtx_copy(&ghost_matrices[i], &mtx);
        pos = ghost_car_positions[i];
        {
            s32 t = ghost_time_diffs[i];
            if (best < t) {
                best = t;
            }
        }
        if (ghost_story_index >= 0) {
            if (i == 0 && ghost_playback_frames[0] <= 1) {
                GVec up = {0.0f, 0.34f, 0.0f};
                mathutil_mtxA_from_identity();
                mathutil_mtxA_to_mtx(&base_mtx);
                ghost_update_car_body((FnObject *)&ghost_car_bodies[1], 0, (f32 *)&up, (f32 *)&up, &base_mtx);
                StoryGhostStartDisp();
                burner_set_new_burner_brightness(0.3f);
                burner_create_car_burners(&ghost_car_bodies[1], ghost_cars[0]);
                burner_set_new_burner_brightness(0.0f);
            } else {
                burner_free_car_burners(&ghost_car_bodies[1]);
            }
        }
        frames = ghost_playback_frames[i];
        if (frames > 1 && !(ghost_frame_times[i][ghost_frame_nums[i] - 1] <= frames)) {
            if (ghost_frame_times[i][ghost_frame_nums[i] - 1] <= (frames + 1) && ghost_ms_after_goal == 0) {
                ghost_ms_after_goal = 1;
            }
            d = 0.0f;
            objput_set_add_color(d, d, d, d);
            d = 1.0f;
            objput_set_mul_color(d, d, d, d);
            camera_get_view_pos((u8)camera_get_current_view(), &cam);
            {
                f32 dist = mathutil_vec_distance_sq(&cam, &pos);
                fade = gclamp(gfade(dist), 0.0f, 0.5f);
            }
            if (fade < 0.05f) {
                continue;
            }
            camera_get_view_pos((u8)camera_get_current_view(), &cam);
            psvec_sub(&pos, &cam, &cam);
            len = mathutil_sqrt(ghost_vec_len_sq(&cam));
            mathutil_vec_normalize_len(&cam);
            psvec_scale(&cam, 0.05f, &cam);
            psvec_add(&pos, &cam, &cam);
            objput_set_z_mode(1, 3, 1);
            mathutil_mtxA_from_mtxB();
            mathutil_mtxA_translate(&cam);
            mathutil_mtxA_mult_right(&mtx);
            mathutil_mtxA_scale_uniform((0.05f + len) / len);
            gxutil_load_pos_nrm_mtxA();
            objput_set_alpha(0.01f);
            if (ghost_last_is_own_run != 0 && i == ghost_count - 1) {
                d = 0.7f;
                objput_set_mul_color(d, d, 1.0f, 1.0f);
            } else {
                d = 1.0f;
                objput_set_mul_color(d, d, 0.7f, d);
            }
            if (ghost_parts_cars[i] != NULL) {
                parts_draw_car_immediate(ghost_parts_cars[i], ghost_cars[i]->lod, 0.01f);
            } else if (ghost_cars[i] != NULL) {
                objput_draw_model_immediate(*ghost_cars[i]->models[lod].model);
                mathutil_mtxA_push();
                car_calc_part_mtxs_from_joints(ghost_cars[i], ghost_cars[i]);
                { GCar *car = ghost_cars[i]; car_draw_parts(car, car, car->lod, 0.01f); }
                mathutil_mtx_stack_drop();
            }
            d = 1.0f;
            objput_set_mul_color(d, d, d, d);
            objput_set_z_mode(1, 3, 1);
            camera_get_view_pos((u8)camera_get_current_view(), &cam);
            {
                f32 dist = mathutil_vec_distance_sq(&cam, &pos);
                fade = gclamp(gfade(dist), 0.0f, 0.5f);
            }
            mathutil_mtxA_from_mtxB();
            mathutil_mtxA_translate(&pos);
            mathutil_mtxA_mult_right(&mtx);
            mathutil_mtxA_to_mtx(&ghost_draw_mtxs[i]);
            gxutil_load_pos_nrm_mtxA();
            {
                s32 j;
                for (j = 0; j < i; j++) {
                    if (PPC_FABS(ghost_positions[i].x - ghost_positions[j].x) < 0.0010000000474974513 &&
                        PPC_FABS(ghost_positions[i].y - ghost_positions[j].y) < 0.0010000000474974513 &&
                        PPC_FABS(ghost_positions[i].z - ghost_positions[j].z) < 0.0010000000474974513) {
                        if (game_frame_count / 60 % 5 == i) {
                            mem_util_set(&ghost_draw_mtxs[j], 0, sizeof(GMtx));
                        } else {
                            mem_util_set(&ghost_draw_mtxs[i], 0, sizeof(GMtx));
                        }
                    }
                    break;
                }
            }
            if (ghost_playback_frames[i] < 60) {
                fade *= ghost_playback_frames[i] / 6e+01f;
            }
            objput_set_alpha(fade);
            av_material_set_blend_override(4, 1);
            if (ghost_last_is_own_run != 0 && i == ghost_count - 1) {
                d = 0.7f;
                objput_set_mul_color(d, d, 1.0f, 1.0f);
            } else {
                d = 1.0f;
                objput_set_mul_color(d, d, 0.7f, d);
            }
            if (ghost_cars[i] != NULL) {
                mathutil_mtxA_to_mtx(&mtx);
                if (ghost_cars[i]->flags & 0x4000000) {
                    if (ghost_cars[i]->parts == NULL) {
                        return;
                    }
                    parts_draw_car_immediate(ghost_cars[i]->parts, lod, fade);
                } else {
                    if (ghost_cars[i]->kind >= 41) {
                        OSPanic("ghost.c", GHOST_LINE(2845), "type is invalid\n");
                    }
                    objput_draw_model_immediate(*ghost_cars[i]->models[lod].model);
                    mathutil_mtxA_push();
                    car_calc_part_mtxs_from_joints(ghost_cars[i], ghost_cars[i]);
                    car_draw_parts_immediate(ghost_cars[i], ghost_cars[i], ghost_cars[i]->lod, fade);
                    mathutil_mtx_stack_drop();
                }
            }
            av_material_reset_blend_override();
            d = 1.0f;
            objput_set_mul_color(d, d, d, d);
            objput_set_z_mode(1, 3, 1);
        }
    }

    if (ghost_shown != 0 && (mode_current == 2 || mode_current == 9)) {
        if (ghost_ms_after_goal != 0) {
            ghost_time_diff = ghost_ms_after_goal + best;
            if (game_is_paused2() == 0) {
                ghost_ms_after_goal += 16;
            }
        } else {
            ghost_time_diff = best;
        }
        if (ghost_count != 0) {
            font_reset();
            font_enable_shadow();
            font_set_align(2);
            font_set_type(10);
            font_enable_flags(0x80000000);
            if (ghost_ms_after_goal != 0) {
                if (ghost_time_diff > 0) {
                    GXColor color = {0xBF, 0x40, 0x40, 0x00};
                    font_set_color(color);
                } else if (ghost_time_diff == 0) {
                    GXColor color = {0xBF, 0xBF, 0xBF, 0x00};
                    font_set_color(color);
                } else {
                    GXColor color = {0x40, 0x40, 0xBF, 0x00};
                    font_set_color(color);
                }
            } else {
                if (ghost_time_diff > 0) {
                    GXColor color = {0xFF, 0x80, 0x80, 0x00};
                    font_set_color(color);
                } else if (ghost_time_diff == 0) {
                    GXColor color = {0xFF, 0xFF, 0xFF, 0x00};
                    font_set_color(color);
                } else {
                    GXColor color = {0x80, 0x80, 0xFF, 0x00};
                    font_set_color(color);
                }
            }
            font_set_scale(0.5f * SCREEN_SCALE, 0.5f * SCREEN_SCALE);
            font_set_pos(sprite_to_viewport_x(617.0f), sprite_to_viewport_y(2.7e+02f));
            font_printf("%c%02d<%02d=%03d", SIGN_CHAR(ghost_time_diff),
                       PPC_ABS(ghost_time_diff) / 60000, PPC_ABS(ghost_time_diff) % 60000 / 1000, PPC_ABS(ghost_time_diff) % 1000);
        }
    }
    if (ghost_count != 0 && ghost_lap_time_diff_timer != 0) {
        if (ghost_lap_time_diff_timer % 20 > 7) {
            font_reset();
            font_enable_shadow();
            font_set_align(9);
            if (ghost_lap_time_diff_timer > 165) {
                alpha = (180 - ghost_lap_time_diff_timer) / 15.0f;
            } else if (ghost_lap_time_diff_timer < 15) {
                alpha = ghost_lap_time_diff_timer / 15.0f;
            } else {
                alpha = 1.0f;
            }
            font_set_type(10);
            font_enable_flags(0x80000000);
            if (ghost_lap_time_diff > 0) {
                GXColor color = {0xFF, 0x80, 0x80, 0x00};
                font_set_color(color);
            } else if (ghost_lap_time_diff == 0) {
                GXColor color = {0xFF, 0xFF, 0xFF, 0x00};
                font_set_color(color);
            } else {
                GXColor color = {0x80, 0x80, 0xFF, 0x00};
                font_set_color(color);
            }
            font_set_scale(alpha * SCREEN_SCALE, SCREEN_SCALE);
            font_set_alpha(0.5f * alpha);
            font_set_pos(sprite_to_viewport_x(3.2e+02f), sprite_to_viewport_y(2.4e+02f));
            font_printf("%c%02d<%02d=%03d", SIGN_CHAR(ghost_lap_time_diff),
                       PPC_ABS(ghost_lap_time_diff) / 60000, PPC_ABS(ghost_lap_time_diff) % 60000 / 1000, PPC_ABS(ghost_lap_time_diff) % 1000);
        }
        if (game_is_paused2() == 0) {
            ghost_lap_time_diff_timer--;
        }
    }
}

#undef FZGX_TYPEDEF_GVec
#undef FZGX_TYPEDEF_GColor
#undef gclamp
#undef gfade
#undef SCREEN_SCALE
#undef SIGN_CHAR

#ifndef FZGX_TYPEDEF_Vec3

#define FZGX_TYPEDEF_Vec3

#endif

#ifndef FZGX_TYPEDEF_FnObject

#define FZGX_TYPEDEF_FnObject

#endif

#ifndef FZGX_TYPEDEF_GhostObject

#define FZGX_TYPEDEF_GhostObject

#endif

#ifndef FZGX_TYPEDEF_GhostGoalRecord

#define FZGX_TYPEDEF_GhostGoalRecord

#endif

#ifndef FZGX_TYPEDEF_GhostGoalTime

#define FZGX_TYPEDEF_GhostGoalTime

#endif

#ifndef FZGX_TYPEDEF_Source

#define FZGX_TYPEDEF_Source

#endif

#ifndef FZGX_TYPEDEF_LocalStruct

#define FZGX_TYPEDEF_LocalStruct

#endif

#ifndef FZGX_TYPEDEF_E573CObj

#define FZGX_TYPEDEF_E573CObj

#endif

#ifndef FZGX_TYPEDEF_Camera

#define FZGX_TYPEDEF_Camera

#endif

#ifndef FZGX_TYPEDEF_V3

#define FZGX_TYPEDEF_V3

#endif

#ifndef FZGX_TYPEDEF_GVec

#define FZGX_TYPEDEF_GVec

#endif

#ifndef FZGX_TYPEDEF_GColor

#define FZGX_TYPEDEF_GColor

#endif

#ifndef FZGX_TYPEDEF_GhostVec

#define FZGX_TYPEDEF_GhostVec

#endif

#ifndef FZGX_TYPEDEF_GhostPartSelection

#define FZGX_TYPEDEF_GhostPartSelection

#endif

#ifndef FZGX_TYPEDEF_GhostVec4

#define FZGX_TYPEDEF_GhostVec4

#endif

#ifndef FZGX_TYPEDEF_GhostQuat

#define FZGX_TYPEDEF_GhostQuat

#endif

#ifndef FZGX_TYPEDEF_ARQRequest

#define FZGX_TYPEDEF_ARQRequest

#endif

/* fzgx-tu: ghost_calc_play */

void ghost_calc_play(void) {
    u8 *base;
    void *matrix_cursor;
    void *car_position_cursor;
    void *time_diff_cursor;
    f32 **frame_time_cursor;
    u32 *frame_num_cursor;
    u16 *playback_frame_cursor;
    void *body_matrix_cursor;
    void *body_position_cursor;
    void *car_body_cursor;
    s32 i;
    u16 value;
    f32 converted;
    base = (u8 *)&ghost_run_time;
    i = 0;
    matrix_cursor = (u8 *)ghost_matrices;
    car_position_cursor = (u8 *)ghost_car_positions;
    time_diff_cursor = (u8 *)ghost_time_diffs;
    frame_time_cursor = (f32 **)(u8 *)ghost_frame_times;
    frame_num_cursor = (u32 *)ghost_frame_nums;
    playback_frame_cursor = (u16 *)ghost_playback_frames;
    body_matrix_cursor = (u8 *)ghost_body_matrices;
    body_position_cursor = (u8 *)ghost_body_positions;
    car_body_cursor = (u8 *)ghost_car_bodies;

    while ((u32)i < ghost_count) {
        ghost_eval_mtx(i, matrix_cursor);
        ghost_eval_pos(i, (V3 *)(void *)((V3 *)(void *)(car_position_cursor)));
        ghost_eval_time_diff(i, (s32 *)(void *)((s32 *)(void *)(time_diff_cursor)));
        if (!game_is_paused2()) {
            value = *playback_frame_cursor;
            converted = value;
            if (converted < (*frame_time_cursor)[*frame_num_cursor - 1]) {
                *playback_frame_cursor = value + 1;
            }
        }
        ghost_eval_mtx(i, body_matrix_cursor);
        ghost_eval_pos(i, (V3 *)(void *)((V3 *)(void *)(body_position_cursor)));
        ghost_update_car_body( (FnObject *)(void *)(car_body_cursor), i, (f32 *)(void *)(body_position_cursor), (f32 *)(void *)(car_position_cursor), body_matrix_cursor);
        matrix_cursor = (u8 *)matrix_cursor + 0x30;
        car_position_cursor = (u8 *)car_position_cursor + 0xc;
        time_diff_cursor = (u8 *)time_diff_cursor + 4;
        frame_time_cursor++;
        frame_num_cursor++;
        playback_frame_cursor++;
        body_matrix_cursor = (u8 *)body_matrix_cursor + 0x30;
        body_position_cursor = (u8 *)body_position_cursor + 0xc;
        car_body_cursor = (u8 *)car_body_cursor + 0x620;
        i++;
    }
}

#undef FZGX_TYPEDEF_Vec3
#undef FZGX_TYPEDEF_FnObject
#undef FZGX_TYPEDEF_GhostObject
#undef FZGX_TYPEDEF_GhostGoalRecord
#undef FZGX_TYPEDEF_GhostGoalTime
#undef FZGX_TYPEDEF_Source
#undef FZGX_TYPEDEF_LocalStruct
#undef FZGX_TYPEDEF_E573CObj
#undef FZGX_TYPEDEF_Camera
#undef FZGX_TYPEDEF_V3
#undef FZGX_TYPEDEF_GVec
#undef FZGX_TYPEDEF_GColor
#undef FZGX_TYPEDEF_GhostVec
#undef FZGX_TYPEDEF_GhostPartSelection
#undef FZGX_TYPEDEF_GhostVec4
#undef FZGX_TYPEDEF_GhostQuat
#undef FZGX_TYPEDEF_ARQRequest

/* fzgx-tu: ghost_draw_cars */

/* Data-ownership blocker: this block is scheduled against a declared 0x3BDC-byte object, which the
   8-byte (*(GV_EE530_lbl_1_bss_7B180 *)&ghost_run_time) in globals.h cannot give it (step 2 splits the objects). */

#define eeclamp(x,lo,hi) ((x)<(lo)?(lo):((x)>(hi)?(hi):(x)))

static inline f32 ghost_fade_by_dist_sq(f32 value) { return 2.0f*(eeclamp(value-15.0f,0.0f,5e+01f)/35.0f); }

void ghost_draw_cars(void) {
    s32 best;
    s32 lod;
    u32 i;
    f32 d;
    f32 len;
    f32 fade;
    s8 model;
    GMtx mtx;
    GMtx base_mtx;
    Vec3 pos;
    Vec3 cam;

    if (ghost_active == 0) {
        return;
    }
    if (ghost_count <= 1) {
        lod = 0;
    } else if (ghost_count <= 3) {
        lod = 1;
    } else {
        lod = 2;
    }
    best = -32767;
    for (i = 0; i < ghost_count; i++) {
        mathutil_mtx_copy(&ghost_matrices[i], &mtx);
        pos = ghost_car_positions[i];
        {
            s32 t = ghost_time_diffs[i];
            if (best < t) {
                best = t;
            }
        }
        if (ghost_playback_frames[i] > 1 && !(ghost_frame_times[i][ghost_frame_nums[i] - 1] <= ghost_playback_frames[i])) {
            d = 0.0f;
            objput_set_add_color(d, d, d, d);
            d = 1.0f;
            objput_set_mul_color(d, d, d, d);
            camera_get_view_pos((u8)camera_get_current_view(), &cam);
            psvec_sub(&pos, &cam, &cam);
            len = mathutil_sqrt(ghost_vec_len_sq(&cam));
            mathutil_vec_normalize_len(&cam);
            psvec_scale(&cam, 0.05f, &cam);
            psvec_add(&pos, &cam, &cam);
            objput_set_z_mode(1, 3, 1);
            mathutil_mtxA_from_mtxB();
            mathutil_mtxA_translate(&cam);
            mathutil_mtxA_mult_right(&mtx);
            mathutil_mtxA_scale_uniform((0.05f + len) / len);
            gxutil_load_pos_nrm_mtxA();
            objput_set_alpha(0.01f);
            if (ghost_last_is_own_run != 0 && i == ghost_count - 1) {
                d = 0.7f;
                objput_set_mul_color(d, d, 1.0f, 1.0f);
            } else {
                d = 1.0f;
                objput_set_mul_color(d, d, 0.7f, d);
            }
            if (ghost_parts_cars[i] != NULL) {
                parts_draw_car_immediate(ghost_parts_cars[i], ghost_cars[i]->lod, 0.01f);
            } else if (ghost_cars[i] != NULL) {
                objput_draw_model_immediate(*ghost_cars[i]->models[lod].model);
                mathutil_mtxA_push();
                car_calc_part_mtxs_from_joints(ghost_cars[i], ghost_cars[i]);
                car_draw_parts(ghost_cars[i], ghost_cars[i], ghost_cars[i]->lod, 0.01f);
                mathutil_mtx_stack_drop();
            }
            d = 0.0f;
            objput_set_mul_color(d, d, d, d);
            objput_set_z_mode(1, 3, 1);
            camera_get_view_pos((u8)camera_get_current_view(), &cam);
            {
                f32 dist = mathutil_vec_distance_sq(&cam, &pos);
                fade = eeclamp(ghost_fade_by_dist_sq(dist), 0.0f, 0.5f);
            }
            mathutil_mtxA_from_mtxB();
            mathutil_mtxA_translate(&pos);
            mathutil_mtxA_mult_right(&mtx);
            gxutil_load_pos_nrm_mtxA();
            av_material_set_blend_override(4, 1);
            if (ghost_last_is_own_run != 0 && i == ghost_count - 1) {
                d = 0.7f;
                objput_set_mul_color(d, d, 1.0f, 1.0f);
            } else {
                d = 1.0f;
                objput_set_mul_color(d, d, 0.7f, d);
            }
            if (ghost_cars[i] != NULL) {
                model = ghost_cars[i]->lod;
                mathutil_mtxA_to_mtx(&base_mtx);
                if (ghost_cars[i]->flags & 0x4000000) {
                    if (ghost_cars[i]->parts == NULL) {
                        return;
                    }
                    parts_draw_car_immediate(ghost_cars[i]->parts, model, fade);
                } else {
                    if (ghost_cars[i]->kind >= 41) {
                        OSPanic("ghost.c", GHOST_LINE(3173), "type is invalid\n");
                    }
                    objput_draw_model_immediate(*ghost_cars[i]->models[model].model);
                    mathutil_mtxA_push();
                    car_calc_part_mtxs_from_joints(ghost_cars[i], ghost_cars[i]);
                    car_draw_parts_immediate(ghost_cars[i], ghost_cars[i], ghost_cars[i]->lod, fade);
                    mathutil_mtx_stack_drop();
                }
            }
            av_material_reset_blend_override();
            d = 1.0f;
            objput_set_mul_color(d, d, d, d);
            objput_set_z_mode(1, 3, 1);
        }
    }
}

#undef eeclamp

/* fzgx-tu: ghost_calc_finish */

/* Data-ownership blocker: this block is scheduled against a declared 0x3BDC-byte object, which the
   8-byte (*(GV_EEB44_lbl_1_bss_7B180 *)&ghost_run_time) in globals.h cannot give it (step 2 splits the objects). */

#ifndef FZGX_TYPEDEF_Vec3

#define FZGX_TYPEDEF_Vec3

#endif

#ifndef FZGX_TYPEDEF_GhostGoalTime

#define FZGX_TYPEDEF_GhostGoalTime

#endif

#ifndef FZGX_TYPEDEF_GhostObject

#define FZGX_TYPEDEF_GhostObject

#endif

void ghost_calc_finish(void)
{
char objName[0x100];
char itemName[0x100];
f32 mtx[3][4];
f32 speed;
u32 packed0;
u32 packed1;
u32 packed2;
s16 pitch;
s16 yaw;
s16 roll;
u8 destroy_count;
GhostGoalTime *goal_record;
GhostRecordTimeView *rec;
GhostRecordTimeView **recs;
s16 *body;
u32 ptime;
u32 rtime;
u32 i;
union { u8 *slot; GhostObject **objs; } cursor;
union { CarPart **items; u8 *ghost; } otherCursor;
s32 j;
s32 count;
s32 f;
u8 *keep_flags;
if ((s32)ghost_active != 0 &&ghost_run_next_frame != 0 ) {
if ((s32)ghost_run_is_finished != 0) {
ghost_next_state = 0;
} else {
i = 0;
cursor.slot = (u8 *)ghost_draw_mtxs;
for (; i < 5; i++) {
mem_util_set(cursor.slot, 0, 0x30);
cursor.slot += 0x30;
}
if (mode_current == 9) {
if ((s32)ghost_story_index >= 0 && (s32)ghost_run_failed == 0) {
goal_record = game_get_goal_record(0, &speed, &destroy_count);
ptime = ((goal_record)->min * 60000 + (goal_record)->sec * 1000 + (goal_record)->ms) ;
rec = (GhostRecordTimeView *)ghost_records[0];
if (ptime >= ((rec)->min * 60000 + (rec)->sec * 1000 + (rec)->ms) ) {
ghost_result = 3;
} else {
ghost_result = 1;
}
} else if ((s32)ghost_run_failed != 0) {
ghost_result = 0;
} else if (ghost_count == 0) {
ghost_result = 0;
}
} else {
if (ghost_count != 0 && (s32)ghost_run_failed == 0) {
goal_record = game_get_goal_record(0, &speed, &destroy_count);
ptime = ((goal_record)->min * 60000 + (goal_record)->sec * 1000 + (goal_record)->ms) ;
count = ghost_count;
ghost_result = 1;
recs = (GhostRecordTimeView **)ghost_records;
for (j = 0; j < count; j++) {
rec = recs[j];
if (ptime >= ((rec)->min * 60000 + (rec)->sec * 1000 + (rec)->ms) ) {
ghost_result = 3;
}
}
} else if ((s32)ghost_run_failed != 0) {
ghost_result = 0;
} else if (ghost_count == 0) {
ghost_result = 0;
}
}
if (ghost_staff_course[0] != 0xff) {
goal_record = game_get_goal_record(0, &speed, &destroy_count);
ptime = ((goal_record)->min * 60000 + (goal_record)->sec * 1000 + (goal_record)->ms) ;
if ((s32)ghost_last_is_own_run != 0) {
recs = (GhostRecordTimeView **)ghost_records;
recs += ghost_count;
rec = recs[-2];
rtime = ((rec)->min * 60000 + (rec)->sec * 1000 + (rec)->ms) ;
} else {
recs = (GhostRecordTimeView **)ghost_records;
recs += ghost_count;
rec = recs[-1];
rtime = ((rec)->min * 60000 + (rec)->sec * 1000 + (rec)->ms) ;
}
if (rtime > ptime) {
ghost_staff_result = 1;
} else {
ghost_staff_result = 3;
}
} else {
ghost_staff_result = 0;
}
ghost_run_is_finished = 1;
car_get_model_mtx(0, mtx);
for (f = ghost_run_time - 3; f < ghost_run_time; f++) {
if (f > 0 && f < 0x7080) {
keep_flags = (u8 *)ghost_run_keep_flags;
keep_flags[f] = 1;
}
}
mathutil_mtxA_from_mtx((Vec3 *)mtx);
mathutil_mtxA_to_roll_yaw_pitch(&roll, &yaw, &pitch);
((GhostFrame *)ghost_run_next_frame)->pitch = pitch >> 8;
((GhostFrame *)ghost_run_next_frame)->yaw = yaw;
((GhostFrame *)ghost_run_next_frame)->roll = roll >> 8;
((GhostFrame *)ghost_run_next_frame)->frame_delta = ghost_run_time - ghost_run_last_sample_time;
packed0 = ghost_pack_float(&mtx[0][3]);
packed1 = ghost_pack_float(&mtx[1][3]);
packed2 = ghost_pack_float(&mtx[2][3]);
ghost_pack_pos(&((GhostFrame *)ghost_run_next_frame)->pos_packed0, &packed0, &packed1, &packed2);
((GhostFrame *)ghost_run_next_frame)->lap = game_get_lap_count();
((GhostFrame *)ghost_run_next_frame)->lap_progress = 0;
*(u8 *)ghost_run_next_keep_flag = 1;
ghost_run_next_frame += sizeof(GhostFrame);
ghost_run_next_keep_flag++;
ghost_run_frame_num++;
ghost_run_last_sample_time = ghost_run_time;
ghost_run_time++;
ghost_run_finished = 1;
ghost_run_car = 0;
body = car_get_body(0);
if (body != ((void *)0) ) {
ghost_run_car = body[3];
}
cursor.objs = (GhostObject **)ghost_cars;
otherCursor.items = ghost_parts_cars;
{
for (i = 0; i < 5; i++) {
if (cursor.objs[i] != ((void *)0) ) {
if (cursor.objs[i]->archive_id != -1) {
ArchiveFreeARC(cursor.objs[i]->archive_id);
cursor.objs[i]->archive_id = -1;
}
car_free(cursor.objs[i]);
alloc_free_to_heap(__OSCurrHeap, (void *)(cursor.objs[i]), "ghost.c", GHOST_LINE(0xd89));
sprintf(objName, "carobj[%d]\n", i);
cursor.objs[i] = ((void *)0) ;
}
if (otherCursor.items[i] != ((void *)0) ) {
parts_free_car(otherCursor.items[i]);
alloc_free_to_heap(__OSCurrHeap, (void *)(otherCursor.items[i]), "ghost.c", GHOST_LINE(0xd93));
sprintf(itemName, "pcarobj[%d]\n", i);
otherCursor.items[i] = ((void *)0) ;
}
}
}
otherCursor.ghost = (u8 *)ghost_car_bodies;
for (i = 0; i < ghost_count; i++) {
burner_free_car_burners(otherCursor.ghost + i * 0x620);
}
ghost_next_state = 0;
}
}
return;
}

#undef FZGX_TYPEDEF_Vec3
#undef FZGX_TYPEDEF_GhostGoalTime
#undef FZGX_TYPEDEF_GhostObject

#ifndef FZGX_TYPEDEF_Vec3

#define FZGX_TYPEDEF_Vec3

#endif

#ifndef FZGX_TYPEDEF_FnObject

#define FZGX_TYPEDEF_FnObject

#endif

#ifndef FZGX_TYPEDEF_GhostObject

#define FZGX_TYPEDEF_GhostObject

#endif

#ifndef FZGX_TYPEDEF_GhostGoalRecord

#define FZGX_TYPEDEF_GhostGoalRecord

#endif

#ifndef FZGX_TYPEDEF_GhostGoalTime

#define FZGX_TYPEDEF_GhostGoalTime

#endif

#ifndef FZGX_TYPEDEF_Source

#define FZGX_TYPEDEF_Source

#endif

#ifndef FZGX_TYPEDEF_LocalStruct

#define FZGX_TYPEDEF_LocalStruct

#endif

#ifndef FZGX_TYPEDEF_E573CObj

#define FZGX_TYPEDEF_E573CObj

#endif

#ifndef FZGX_TYPEDEF_Camera

#define FZGX_TYPEDEF_Camera

#endif

#ifndef FZGX_TYPEDEF_V3

#define FZGX_TYPEDEF_V3

#endif

#ifndef FZGX_TYPEDEF_GVec

#define FZGX_TYPEDEF_GVec

#endif

#ifndef FZGX_TYPEDEF_GColor

#define FZGX_TYPEDEF_GColor

#endif

#ifndef FZGX_TYPEDEF_GhostVec

#define FZGX_TYPEDEF_GhostVec

#endif

#ifndef FZGX_TYPEDEF_GhostPartSelection

#define FZGX_TYPEDEF_GhostPartSelection

#endif

#ifndef FZGX_TYPEDEF_GhostVec4

#define FZGX_TYPEDEF_GhostVec4

#endif

#ifndef FZGX_TYPEDEF_GhostQuat

#define FZGX_TYPEDEF_GhostQuat

#endif

#ifndef FZGX_TYPEDEF_ARQRequest

#define FZGX_TYPEDEF_ARQRequest

#endif

/* fzgx-tu: ghost_disp_finish */

// ghost_disp_finish: empty in retail (single blr).

void ghost_disp_finish(void) {
}

/* fzgx-tu: ghost_calc_save_start */

// ghost_calc_save_start: empty in retail (single blr).

void ghost_calc_save_start(void) {
}

/* fzgx-tu: ghost_disp_save_start */

/* a 16-byte record of the buffer at ghost_old_heap+0x8 */

/* local view of ghost_file_menu */


void ghost_disp_save_start(void) {
    u8 *flags;
    u32 step;
    GhostFrameDelta *dst;
    u32 sum;
    u32 kept;
    u32 count;
    u32 used;
    u32 total;
    u32 i;

    for (i = 0; i < ghost_count; i++) {
        ghost_eval_mtx(i, &ghost_matrices[i]);
        ghost_eval_pos(i, (V3 *)&ghost_car_positions[i]);
        ghost_eval_time_diff(i, &ghost_time_diffs[i]);
        if (game_is_paused2() == 0) {
            if (ghost_playback_frames[i] <
                ghost_frame_times[i][ghost_frame_nums[i] - 1]) {
                ghost_playback_frames[i]++;
            }
        }
        ghost_eval_mtx(i, ghost_body_matrices[i]);
        ghost_eval_pos(i, (V3 *)(void *)((V3 *)(void *)(ghost_body_positions[i])));
        ghost_update_car_body( (FnObject *)(void *)(&ghost_car_bodies[i]), i, (f32 *)(void *)(ghost_body_positions[i]), (f32 *)&ghost_car_positions[i], ghost_body_matrices[i]);
    }
    ghost_draw_cars();

    count = ghost_run_frame_num;
    flags = ghost_run_keep_flags;
    used = 0;
    for (i = 0; i < count; i++) {
        if (flags[i] != 0) {
            used++;
        }
    }
    for (total = count + 1, step = 1; step <= 40; total++, step++) {
        if ((used + 1 + total / step) * 16 < 0x3E80) {
            break;
        }
    }

    if (step > 40) {
        ghost_too_big_to_save = 1;
    } else if (step != 1) {
        dst = ((GhostFrameDelta *)ghost_run_frames);
        sum = 0;
        kept = 0;
        for (i = 0; i < ghost_run_frame_num; i++) {
            if (i % step == 0 || ghost_run_keep_flags[i] != 0) {
                kept++;
                *dst = ((GhostFrameDelta *)ghost_run_frames)[i];
                dst->frame_delta = sum;
                sum = 0;
                dst++;
            }
            sum += ((GhostFrameDelta *)ghost_run_frames)[i].frame_delta;
        }
        for (i = 0; i < ghost_run_frame_num; i++) {
            ghost_run_keep_flags[i] = 0;
        }
        ghost_run_frame_num = kept;
    }

    ghost_save_error_cause = 0;
    if (ghost_too_big_to_save != 0) {
        ghost_state_id = 9;
    } else {
        mem_util_set(&ghost_file_menu, 0, 0x48);
        ghost_clear_list(0);
        ghost_clear_list(1);
        ghost_file_menu.card = 0;
        ghost_state_id = 0xC;
        if (mode_current != 2) {
            bitmap_create_heap(2);
            bitmap_cache_open(2, 0);
        }
    }
}

/* fzgx-tu: ghost_calc_save_menu_init */

// ghost_calc_save_menu_init: empty in retail (single blr).

void ghost_calc_save_menu_init(void) {
}

/* fzgx-tu: ghost_disp_save_menu_init */

void ghost_disp_save_menu_init(void) {
    ghost_draw_cars();
    if (!memcard_get_busy_slots()) {
        memcard_init_file_lists();
        memcard_init_file_menu(&ghost_file_menu);
        ghost_file_menu.flags = 4;
        ghost_file_menu.options = 9;
        ghost_menu_cursor = 0;
        ghost_state_id = 13;
    }
}

/* fzgx-tu: ghost_calc_save_menu */

// ghost_calc_save_menu: empty in retail (single blr).

void ghost_calc_save_menu(void) {
}

/* fzgx-tu: ghost_disp_save_menu */

void ghost_disp_save_menu(void) {
    s32 i;
    MainRelData *data;

    s32 status;

    data = (MainRelData *)"OVERTAKE";
    ghost_draw_cars();
    status = (s8)memcard_update_file_menu(&ghost_file_menu);
    if (status == 2) {
        memcard_draw_file_menu(&ghost_file_menu);
        return;
    }
    if (status == 0) {
        data->state = 5;
        return;
    }

    memcard_free_file_menu((u8 *)&ghost_file_menu);
    memcard_free_file_lists();
    for (i = 0; i < 0x7F; i++) {
        if (ghost_list_frames[i] != 0) {
            alloc_free_to_heap(__OSCurrHeap, (void *)ghost_list_frames[i], (const char *)(void *)&data->work[0xF0], GHOST_LINE(0xEBA));
            ghost_list_frames[i] = 0;
        }
    }
    data->state = data->saved_state;
    bitmap_cache_close(2);
    bitmap_destroy_heap(2);
}

/* fzgx-tu: ghost_calc_save_fill */

// ghost_calc_save_fill: empty in retail (single blr).

void ghost_calc_save_fill(void) {
}

#undef FZGX_TYPEDEF_Vec3
#undef FZGX_TYPEDEF_FnObject
#undef FZGX_TYPEDEF_GhostObject
#undef FZGX_TYPEDEF_GhostGoalRecord
#undef FZGX_TYPEDEF_GhostGoalTime
#undef FZGX_TYPEDEF_Source
#undef FZGX_TYPEDEF_LocalStruct
#undef FZGX_TYPEDEF_E573CObj
#undef FZGX_TYPEDEF_Camera
#undef FZGX_TYPEDEF_V3
#undef FZGX_TYPEDEF_GVec
#undef FZGX_TYPEDEF_GColor
#undef FZGX_TYPEDEF_GhostVec
#undef FZGX_TYPEDEF_GhostPartSelection
#undef FZGX_TYPEDEF_GhostVec4
#undef FZGX_TYPEDEF_GhostQuat
#undef FZGX_TYPEDEF_ARQRequest

#ifndef FZGX_TYPEDEF_Vec3

#define FZGX_TYPEDEF_Vec3

#endif

#ifndef FZGX_TYPEDEF_FnObject

#define FZGX_TYPEDEF_FnObject

#endif

#ifndef FZGX_TYPEDEF_GhostObject

#define FZGX_TYPEDEF_GhostObject

#endif

#ifndef FZGX_TYPEDEF_GhostGoalRecord

#define FZGX_TYPEDEF_GhostGoalRecord

#endif

#ifndef FZGX_TYPEDEF_GhostGoalTime

#define FZGX_TYPEDEF_GhostGoalTime

#endif

#ifndef FZGX_TYPEDEF_Source

#define FZGX_TYPEDEF_Source

#endif

#ifndef FZGX_TYPEDEF_LocalStruct

#define FZGX_TYPEDEF_LocalStruct

#endif

#ifndef FZGX_TYPEDEF_E573CObj

#define FZGX_TYPEDEF_E573CObj

#endif

#ifndef FZGX_TYPEDEF_Camera

#define FZGX_TYPEDEF_Camera

#endif

#ifndef FZGX_TYPEDEF_V3

#define FZGX_TYPEDEF_V3

#endif

#ifndef FZGX_TYPEDEF_GVec

#define FZGX_TYPEDEF_GVec

#endif

#ifndef FZGX_TYPEDEF_GColor

#define FZGX_TYPEDEF_GColor

#endif

#ifndef FZGX_TYPEDEF_GhostVec

#define FZGX_TYPEDEF_GhostVec

#endif

#ifndef FZGX_TYPEDEF_GhostPartSelection

#define FZGX_TYPEDEF_GhostPartSelection

#endif

#ifndef FZGX_TYPEDEF_GhostVec4

#define FZGX_TYPEDEF_GhostVec4

#endif

#ifndef FZGX_TYPEDEF_GhostQuat

#define FZGX_TYPEDEF_GhostQuat

#endif

#ifndef FZGX_TYPEDEF_ARQRequest

#define FZGX_TYPEDEF_ARQRequest

#endif

/* fzgx-tu: ghost_disp_save_fill */

/* three words copied as one (retail loads two before storing them, MWCC's struct-copy order) */

/* local view of a ghost_list entry */

/* the retail TU's .data objects this function uses, at their retail offsets, so MWCC addresses them off one
 * section base; its .bss primer comes first, which gives the .bss base r30 and the .data base r29 as in retail */


/* the retail TU's .bss objects this function uses, at their retail offsets, so MWCC addresses them off one
 * section base */


void ghost_disp_save_fill(void) {
    f32 a;
    u8 b;
    s16 value;
    GhostGoalRecord *record;
    MachineRecord *records;
    void *buffer;

    if (ghost_active != 0 && ghost_run_finished != 0) {
        ghost_draw_cars();
        if (ghost_list_frames[0] != NULL) {
            alloc_free_to_heap(__OSCurrHeap, (void *)(ghost_list_frames[0]), (const char *)"ghost.c", GHOST_LINE(0xEDD));
        }
        buffer = ((void *)alloc_zeroed_from_heap(__OSCurrHeap, 0x3E80, (const char *)"ghost.c", GHOST_LINE(0xEE0)));
        mem_util_copy(buffer, ((void *)ghost_run_frames), 0x3E80);
        record = game_get_goal_record(0, &a, &b);
        value = ghost_run_car;
        ghost_list[0].init.car = value;
        ghost_list[0].init.course = ghost_course[0];
        ghost_list[0].init.frame_num = ghost_run_frame_num;
        ghost_list[0].init.total_time = *(GhostTimeWords *)record->total_time;
        ghost_list[0].init.name = 0x46;
        ghost_list[0].init.name_second_char = 0x5A;
        ghost_list[0].init.name_terminator = 0;
        ghost_list[0].init.is_used = 1;
        if (value >= 0x29 && value < 0x3A) {
            records = game_get_machine_records_ptr();
            ghost_list[0].init.has_parts = 1;
            ghost_list[0].init.body = records->parts[0].id;
            ghost_list[0].init.cockpit = records->parts[1].id;
            ghost_list[0].init.booster = records->parts[2].id;
        } else {
            ghost_list[0].init.has_parts = 0;
        }
        ghost_list[0].init.shifted_balance = race_select.balance[0] << 8;
        ghost_list_frames[0] = buffer;
        ghost_state_id = 6;
    }
}

/* fzgx-tu: ghost_calc_save_request */

// ghost_calc_save_request: empty in retail (single blr).

void ghost_calc_save_request(void) {
}

#undef FZGX_TYPEDEF_Vec3
#undef FZGX_TYPEDEF_FnObject
#undef FZGX_TYPEDEF_GhostObject
#undef FZGX_TYPEDEF_GhostGoalRecord
#undef FZGX_TYPEDEF_GhostGoalTime
#undef FZGX_TYPEDEF_Source
#undef FZGX_TYPEDEF_LocalStruct
#undef FZGX_TYPEDEF_E573CObj
#undef FZGX_TYPEDEF_Camera
#undef FZGX_TYPEDEF_V3
#undef FZGX_TYPEDEF_GVec
#undef FZGX_TYPEDEF_GColor
#undef FZGX_TYPEDEF_GhostVec
#undef FZGX_TYPEDEF_GhostPartSelection
#undef FZGX_TYPEDEF_GhostVec4
#undef FZGX_TYPEDEF_GhostQuat
#undef FZGX_TYPEDEF_ARQRequest

/* fzgx-tu: ghost_disp_save_request */

#ifndef FZGX_TYPEDEF_GhostState

#define FZGX_TYPEDEF_GhostState

#endif


void ghost_disp_save_request(void) {
    void **p;
    u32 i;
    void *v;
    uintptr_t h;
    GhostFileMenu *o;

    
    ghost_draw_cars();
    h = (uintptr_t)alloc_zeroed_from_heap(__OSCurrHeap, 0x3ea8, (const char *)"ghost.c", GHOST_LINE(0xf14));
    ghost_save_buffer = h;
    mem_util_copy((void *)h, &ghost_list[0], 0x28);
    mem_util_copy((void *)(ghost_save_buffer + 0x28), ghost_list_frames[0], 0x3e80);
    o = &ghost_file_menu;
    o->buffer = ghost_save_buffer;
    o->size = 0x3ea8;
    o->file_type = 2;
    memcard_start_file_action(o);
    p = ghost_list_frames;
    for (i = 0; i < 0x7f; i++) {
        v = p[i];
        if (v != 0) {
            alloc_free_to_heap(__OSCurrHeap, v, (const char *)"ghost.c", GHOST_LINE(0xf28));
            p[i] = 0;
        }
    }
    ghost_state_id = 7;
}

#undef FZGX_TYPEDEF_GhostState

#ifndef FZGX_TYPEDEF_Vec3

#define FZGX_TYPEDEF_Vec3

#endif

#ifndef FZGX_TYPEDEF_FnObject

#define FZGX_TYPEDEF_FnObject

#endif

#ifndef FZGX_TYPEDEF_GhostObject

#define FZGX_TYPEDEF_GhostObject

#endif

#ifndef FZGX_TYPEDEF_GhostGoalRecord

#define FZGX_TYPEDEF_GhostGoalRecord

#endif

#ifndef FZGX_TYPEDEF_GhostGoalTime

#define FZGX_TYPEDEF_GhostGoalTime

#endif

#ifndef FZGX_TYPEDEF_Source

#define FZGX_TYPEDEF_Source

#endif

#ifndef FZGX_TYPEDEF_LocalStruct

#define FZGX_TYPEDEF_LocalStruct

#endif

#ifndef FZGX_TYPEDEF_E573CObj

#define FZGX_TYPEDEF_E573CObj

#endif

#ifndef FZGX_TYPEDEF_Camera

#define FZGX_TYPEDEF_Camera

#endif

#ifndef FZGX_TYPEDEF_V3

#define FZGX_TYPEDEF_V3

#endif

#ifndef FZGX_TYPEDEF_GVec

#define FZGX_TYPEDEF_GVec

#endif

#ifndef FZGX_TYPEDEF_GColor

#define FZGX_TYPEDEF_GColor

#endif

#ifndef FZGX_TYPEDEF_GhostVec

#define FZGX_TYPEDEF_GhostVec

#endif

#ifndef FZGX_TYPEDEF_GhostPartSelection

#define FZGX_TYPEDEF_GhostPartSelection

#endif

#ifndef FZGX_TYPEDEF_GhostVec4

#define FZGX_TYPEDEF_GhostVec4

#endif

#ifndef FZGX_TYPEDEF_GhostQuat

#define FZGX_TYPEDEF_GhostQuat

#endif

#ifndef FZGX_TYPEDEF_ARQRequest

#define FZGX_TYPEDEF_ARQRequest

#endif

/* fzgx-tu: ghost_calc_save_wait */

// ghost_calc_save_wait: empty in retail (single blr).

void ghost_calc_save_wait(void) {
}

/* fzgx-tu: ghost_disp_save_wait */

void ghost_disp_save_wait(void) {
        u32 value;

    ghost_draw_cars();
    if (!memcard_get_busy_slots()) {
        if (!memcard_has_succeeded()) {
            value = ((int)memcard_get_result());
            OSReport("result_code: %d\n", value);
        }
        if (ghost_save_buffer != 0) {
            alloc_free_to_heap(__OSCurrHeap, (void *)(ghost_save_buffer),
                      "ghost.c", GHOST_LINE(0xf44));
            ghost_save_buffer = 0;
        }
        if (ghost_file_menu.action == (s8)8) {
            memcard_finish_file_action(&ghost_file_menu);
            ghost_state_id = 0xd;
        } else {
            ghost_state_id = 8;
        }
    }
}

/* fzgx-tu: ghost_calc_save_end */

// ghost_calc_save_end: empty in retail (single blr).

void ghost_calc_save_end(void) {
}

/* fzgx-tu: ghost_disp_save_end */

void ghost_disp_save_end(void) {
    ghost_draw_cars();
    ghost_state_id = ghost_saved_state;
    memcard_free_file_menu((((u8 *)&ghost_file_menu)));
    memcard_free_file_lists();
    bitmap_cache_close(2);
    bitmap_destroy_heap(2);
}

#undef FZGX_TYPEDEF_Vec3
#undef FZGX_TYPEDEF_FnObject
#undef FZGX_TYPEDEF_GhostObject
#undef FZGX_TYPEDEF_GhostGoalRecord
#undef FZGX_TYPEDEF_GhostGoalTime
#undef FZGX_TYPEDEF_Source
#undef FZGX_TYPEDEF_LocalStruct
#undef FZGX_TYPEDEF_E573CObj
#undef FZGX_TYPEDEF_Camera
#undef FZGX_TYPEDEF_V3
#undef FZGX_TYPEDEF_GVec
#undef FZGX_TYPEDEF_GColor
#undef FZGX_TYPEDEF_GhostVec
#undef FZGX_TYPEDEF_GhostPartSelection
#undef FZGX_TYPEDEF_GhostVec4
#undef FZGX_TYPEDEF_GhostQuat
#undef FZGX_TYPEDEF_ARQRequest

#ifndef FZGX_TYPEDEF_Vec3

#define FZGX_TYPEDEF_Vec3

#endif

#ifndef FZGX_TYPEDEF_FnObject

#define FZGX_TYPEDEF_FnObject

#endif

#ifndef FZGX_TYPEDEF_GhostObject

#define FZGX_TYPEDEF_GhostObject

#endif

#ifndef FZGX_TYPEDEF_GhostGoalRecord

#define FZGX_TYPEDEF_GhostGoalRecord

#endif

#ifndef FZGX_TYPEDEF_GhostGoalTime

#define FZGX_TYPEDEF_GhostGoalTime

#endif

#ifndef FZGX_TYPEDEF_Source

#define FZGX_TYPEDEF_Source

#endif

#ifndef FZGX_TYPEDEF_LocalStruct

#define FZGX_TYPEDEF_LocalStruct

#endif

#ifndef FZGX_TYPEDEF_E573CObj

#define FZGX_TYPEDEF_E573CObj

#endif

#ifndef FZGX_TYPEDEF_Camera

#define FZGX_TYPEDEF_Camera

#endif

#ifndef FZGX_TYPEDEF_V3

#define FZGX_TYPEDEF_V3

#endif

#ifndef FZGX_TYPEDEF_GVec

#define FZGX_TYPEDEF_GVec

#endif

#ifndef FZGX_TYPEDEF_GColor

#define FZGX_TYPEDEF_GColor

#endif

#ifndef FZGX_TYPEDEF_GhostVec

#define FZGX_TYPEDEF_GhostVec

#endif

#ifndef FZGX_TYPEDEF_GhostPartSelection

#define FZGX_TYPEDEF_GhostPartSelection

#endif

#ifndef FZGX_TYPEDEF_GhostVec4

#define FZGX_TYPEDEF_GhostVec4

#endif

#ifndef FZGX_TYPEDEF_GhostQuat

#define FZGX_TYPEDEF_GhostQuat

#endif

#ifndef FZGX_TYPEDEF_ARQRequest

#define FZGX_TYPEDEF_ARQRequest

#endif

/* fzgx-tu: ghost_calc_save_error */

// ghost_calc_save_error: empty in retail (single blr).

void ghost_calc_save_error(void) {
}

/* fzgx-tu: ghost_disp_save_error */

void ghost_disp_save_error(void) {
    
    ghost_draw_cars();

    if ((pad_buttons[0].pressed.buttons >> 8) & 1) {
        ghost_state_id = 10;
    }

    font_reset();
    font_enable_shadow();
    font_set_pos(3.2e+02f, 2.4e+02f);
    font_set_align(9);

    if (ghost_save_error_cause) {
        font_printf("\x82\xc7\x82\xbf\x82\xe7\x82\xcc\x83X\x83\x8d\x83""b\x83g\x82\xc9\x82\xe0\n\x83\x81\x83\x82\x83\x8a\x81[\x83J\x81[\x83h\x82\xaa\x82\xcd\x82\xa2\x82\xc1\x82\xc4\x82\xdc\x82\xb9\x82\xf1\nA\x83{\x83^\x83\x93\x82\xf0\x82\xa8\x82\xb5\x82\xc4\x82\xad\x82\xbe\x82\xb3\x82\xa2");
    } else {
        font_printf("\x83S\x81[\x83X\x83g\x83""f\x81[\x83^\x82\xaa\x82\xa8\x82\xa8\x82\xab\x82\xb7\x82\xac\x82\xc4\n\x83Z\x81[\x83u\x82\xc5\x82\xab\x82\xdc\x82\xb9\x82\xf1\n\nA\x83{\x83^\x83\x93\x82\xf0\x82\xa8\x82\xb5\x82\xc4\x82\xad\x82\xbe\x82\xb3\x82\xa2");
    }
}

/* fzgx-tu: ghost_calc_save_error_end */

// ghost_calc_save_error_end: empty in retail (single blr).

void ghost_calc_save_error_end(void) {
}

/* fzgx-tu: ghost_disp_save_error_end */

void ghost_disp_save_error_end(void) {
    ghost_draw_cars();
    ghost_state_id = ghost_saved_state;
}

/* fzgx-tu: ghost_calc_reset */

// ghost_calc_reset: empty in retail (single blr).

void ghost_calc_reset(void) {
}

/* fzgx-tu: ghost_reset */

void ghost_reset(void) {
    ghost_count = 0;
    ghost_state_id = -1;
    ghost_clear_selected();
}

/* fzgx-tu: ghost_calc_decode_selected */

// ghost_calc_decode_selected: empty in retail (single blr).

void ghost_calc_decode_selected(void) {
}

#undef FZGX_TYPEDEF_Vec3
#undef FZGX_TYPEDEF_FnObject
#undef FZGX_TYPEDEF_GhostObject
#undef FZGX_TYPEDEF_GhostGoalRecord
#undef FZGX_TYPEDEF_GhostGoalTime
#undef FZGX_TYPEDEF_Source
#undef FZGX_TYPEDEF_LocalStruct
#undef FZGX_TYPEDEF_E573CObj
#undef FZGX_TYPEDEF_Camera
#undef FZGX_TYPEDEF_V3
#undef FZGX_TYPEDEF_GVec
#undef FZGX_TYPEDEF_GColor
#undef FZGX_TYPEDEF_GhostVec
#undef FZGX_TYPEDEF_GhostPartSelection
#undef FZGX_TYPEDEF_GhostVec4
#undef FZGX_TYPEDEF_GhostQuat
#undef FZGX_TYPEDEF_ARQRequest

#ifndef FZGX_TYPEDEF_Vec3

#define FZGX_TYPEDEF_Vec3

#endif

#ifndef FZGX_TYPEDEF_FnObject

#define FZGX_TYPEDEF_FnObject

#endif

#ifndef FZGX_TYPEDEF_GhostObject

#define FZGX_TYPEDEF_GhostObject

#endif

#ifndef FZGX_TYPEDEF_GhostGoalRecord

#define FZGX_TYPEDEF_GhostGoalRecord

#endif

#ifndef FZGX_TYPEDEF_GhostGoalTime

#define FZGX_TYPEDEF_GhostGoalTime

#endif

#ifndef FZGX_TYPEDEF_Source

#define FZGX_TYPEDEF_Source

#endif

#ifndef FZGX_TYPEDEF_LocalStruct

#define FZGX_TYPEDEF_LocalStruct

#endif

#ifndef FZGX_TYPEDEF_E573CObj

#define FZGX_TYPEDEF_E573CObj

#endif

#ifndef FZGX_TYPEDEF_Camera

#define FZGX_TYPEDEF_Camera

#endif

#ifndef FZGX_TYPEDEF_V3

#define FZGX_TYPEDEF_V3

#endif

#ifndef FZGX_TYPEDEF_GVec

#define FZGX_TYPEDEF_GVec

#endif

#ifndef FZGX_TYPEDEF_GColor

#define FZGX_TYPEDEF_GColor

#endif

#ifndef FZGX_TYPEDEF_GhostVec

#define FZGX_TYPEDEF_GhostVec

#endif

#ifndef FZGX_TYPEDEF_GhostPartSelection

#define FZGX_TYPEDEF_GhostPartSelection

#endif

#ifndef FZGX_TYPEDEF_GhostVec4

#define FZGX_TYPEDEF_GhostVec4

#endif

#ifndef FZGX_TYPEDEF_GhostQuat

#define FZGX_TYPEDEF_GhostQuat

#endif

#ifndef FZGX_TYPEDEF_ARQRequest

#define FZGX_TYPEDEF_ARQRequest

#endif

/* fzgx-tu: ghost_disp_decode_selected */


/* the retail TU's .data objects this function uses, at their retail offsets, so MWCC addresses them off one
 * section base */


static inline void ghost_store_frame(u32 idx, u32 i, GhostRec *rec, u32 *x, u32 *y, u32 *z) {
    ghost_unpack_pos(rec->pos_packed, x, y, z);
    ghost_xs[idx][i] = ghost_unpack_float(x);
    ghost_ys[idx][i] = ghost_unpack_float(y);
    ghost_zs[idx][i] = ghost_unpack_float(z);
    ghost_pitches[idx][i] = rec->pitch;
    ghost_yaws[idx][i] = rec->yaw;
    ghost_rolls[idx][i] = rec->roll;
    ghost_laps[idx][i] = rec->lap;
    ghost_lap_progress[idx][i] = rec->lap_progress;
}

void ghost_disp_decode_selected(void) {
    u32 idx;
    GhostRec *buf;
    GhostHeader *hdr;
    u32 i;
    u32 last;
    f32 t;
    u32 x;
    u32 y;
    u32 z;
    char msg[0x100];
    char msg2[0x100];

    for (i = 0; i < ghost_loaded_count[0]; i++) {
        if (ghost_frame_times[i] != NULL) {
            alloc_free_to_heap(__OSCurrHeap, (void *)(ghost_frame_times[i]), (const char *)"ghost.c", GHOST_LINE(0xFA4));
            ghost_frame_times[i] = NULL;
        }
        if (ghost_xs[i] != NULL) {
            alloc_free_to_heap(__OSCurrHeap, (void *)(ghost_xs[i]), (const char *)"ghost.c", GHOST_LINE(0xFA5));
            ghost_xs[i] = NULL;
        }
        if (ghost_ys[i] != NULL) {
            alloc_free_to_heap(__OSCurrHeap, (void *)(ghost_ys[i]), (const char *)"ghost.c", GHOST_LINE(0xFA6));
            ghost_ys[i] = NULL;
        }
        if (ghost_zs[i] != NULL) {
            alloc_free_to_heap(__OSCurrHeap, (void *)(ghost_zs[i]), (const char *)"ghost.c", GHOST_LINE(0xFA7));
            ghost_zs[i] = NULL;
        }
        if (ghost_pitches[i] != NULL) {
            alloc_free_to_heap(__OSCurrHeap, (void *)(ghost_pitches[i]), (const char *)"ghost.c", GHOST_LINE(0xFA8));
            ghost_pitches[i] = NULL;
        }
        if (ghost_yaws[i] != NULL) {
            alloc_free_to_heap(__OSCurrHeap, (void *)(ghost_yaws[i]), (const char *)"ghost.c", GHOST_LINE(0xFA9));
            ghost_yaws[i] = NULL;
        }
        if (ghost_rolls[i] != NULL) {
            alloc_free_to_heap(__OSCurrHeap, (void *)(ghost_rolls[i]), (const char *)"ghost.c", GHOST_LINE(0xFAA));
            ghost_rolls[i] = NULL;
        }
        if (ghost_laps[i] != NULL) {
            alloc_free_to_heap(__OSCurrHeap, (void *)(ghost_laps[i]), (const char *)"ghost.c", GHOST_LINE(0xFAB));
            ghost_laps[i] = NULL;
        }
        if (ghost_lap_progress[i] != NULL) {
            alloc_free_to_heap(__OSCurrHeap, (void *)(ghost_lap_progress[i]), (const char *)"ghost.c", GHOST_LINE(0xFAC));
            ghost_lap_progress[i] = NULL;
        }
        sprintf(msg, "save_???[%d]\n", i);
    }

    for (idx = 0; idx < ghost_loaded_count[0]; idx++) {
        ghost_frame_nums[idx] = ((GhostHeader *)ghost_records[idx])->frame_num;
        ghost_xs[idx] = ((void *)alloc_zeroed_from_heap(__OSCurrHeap, ghost_frame_nums[idx] * 4, (const char *)"ghost.c", GHOST_LINE(0xFB8)));
        ghost_ys[idx] = ((void *)alloc_zeroed_from_heap(__OSCurrHeap, ghost_frame_nums[idx] * 4, (const char *)"ghost.c", GHOST_LINE(0xFB9)));
        ghost_zs[idx] = ((void *)alloc_zeroed_from_heap(__OSCurrHeap, ghost_frame_nums[idx] * 4, (const char *)"ghost.c", GHOST_LINE(0xFBA)));
        ghost_frame_times[idx] = ((void *)alloc_zeroed_from_heap(__OSCurrHeap, ghost_frame_nums[idx] * 4, (const char *)"ghost.c", GHOST_LINE(0xFBB)));
        ghost_pitches[idx] = ((void *)alloc_zeroed_from_heap(__OSCurrHeap, ghost_frame_nums[idx], (const char *)"ghost.c", GHOST_LINE(0xFBC)));
        ghost_yaws[idx] = ((void *)alloc_zeroed_from_heap(__OSCurrHeap, ghost_frame_nums[idx] * 2, (const char *)"ghost.c", GHOST_LINE(0xFBD)));
        ghost_rolls[idx] = ((void *)alloc_zeroed_from_heap(__OSCurrHeap, ghost_frame_nums[idx], (const char *)"ghost.c", GHOST_LINE(0xFBE)));
        ghost_laps[idx] = ((void *)alloc_zeroed_from_heap(__OSCurrHeap, ghost_frame_nums[idx], (const char *)"ghost.c", GHOST_LINE(0xFBF)));
        ghost_lap_progress[idx] = ((void *)alloc_zeroed_from_heap(__OSCurrHeap, ghost_frame_nums[idx] * 2, (const char *)"ghost.c", GHOST_LINE(0xFC0)));
        sprintf(msg2, "save_???[%d]\n", idx);
    }

    for (idx = 0; idx < ghost_loaded_count[0]; idx++) {
        buf = (GhostRec *)(((GhostHeader *)ghost_records[idx]) + 1);
        t = 0.0f;
        for (i = 0; i < ghost_frame_nums[idx] - 1; i++) {
            ghost_frame_times[idx][i] = t;
            ghost_store_frame(idx, i, &buf[i], &x, &y, &z);
            t += buf[i + 1].frame_delta;
        }

        last = ghost_frame_nums[idx] - 1;
        ghost_frame_times[idx][last] = t;
        ghost_store_frame(idx, last, &buf[last], &x, &y, &z);

        hdr = ((GhostHeader *)ghost_records[idx]);
        ghost_goal_times[idx] = hdr->sec * 1000 + hdr->min * 60000 + hdr->ms;
    }
    ghost_state_id = 0x10;
}

/* fzgx-tu: ghost_calc_setup_playback */

// ghost_calc_setup_playback: empty in retail (single blr).

void ghost_calc_setup_playback(void) {
}

#undef FZGX_TYPEDEF_Vec3
#undef FZGX_TYPEDEF_FnObject
#undef FZGX_TYPEDEF_GhostObject
#undef FZGX_TYPEDEF_GhostGoalRecord
#undef FZGX_TYPEDEF_GhostGoalTime
#undef FZGX_TYPEDEF_Source
#undef FZGX_TYPEDEF_LocalStruct
#undef FZGX_TYPEDEF_E573CObj
#undef FZGX_TYPEDEF_Camera
#undef FZGX_TYPEDEF_V3
#undef FZGX_TYPEDEF_GVec
#undef FZGX_TYPEDEF_GColor
#undef FZGX_TYPEDEF_GhostVec
#undef FZGX_TYPEDEF_GhostPartSelection
#undef FZGX_TYPEDEF_GhostVec4
#undef FZGX_TYPEDEF_GhostQuat
#undef FZGX_TYPEDEF_ARQRequest

/* fzgx-tu: ghost_setup_playback */

#ifndef FZGX_TYPEDEF_GhostPartSelection

#define FZGX_TYPEDEF_GhostPartSelection

#endif

#ifndef FZGX_TYPEDEF_GhostEntry

#define FZGX_TYPEDEF_GhostEntry

#endif


void ghost_setup_playback(void)
{
    s32 *has_own_parts = ghost_has_own_parts;
    s16 *car_numbers = ghost_car_numbers;
    f32 **xs = ghost_xs;
    f32 **ys;
    GhostEntry *entry = (GhostEntry *)&ghost_car_load_entry;
    u8 (*part_ids)[3] = ghost_part_ids.parts;
    void **outX = ghost_x_spline;
    s32 *frames = ghost_frame_nums;
    f32 **times = ghost_frame_times;
    void **outY = ghost_y_spline;
    void **outZ;
    f32 **zs;
    void **outRot;
    u8 **rotZ;
    s16 **rotY;
    u8 **rotX;
    u16 *playback_frames;
    u32 i;
    u8 count;
    PartSelection selection;
    char name[0x20];
    char text[0x30];
    u8 buf[0xa20] __attribute__((aligned(32)));

    ys = ghost_ys;
    outZ = ghost_z_spline;
    zs = ghost_zs;
    outRot = ghost_quats;
    rotZ = ghost_rolls;
    rotY = ghost_yaws;
    rotX = ghost_pitches;
    playback_frames = ghost_playback_frames;

    for (i = 0; i < ghost_count; i++) {
        if (*has_own_parts == 0) {
            car_init_load_entry((s8)*car_numbers, entry);
            count = ghost_count;
            entry->index = i;
            if (count <= 1) {
                entry->lod_mask = 1;
            } else if (count <= 3) {
                entry->lod_mask = 2;
            } else {
                entry->lod_mask = 4;
            }
            car_get_file_name(entry->car, name, 0);
            if (entry->lod_mask == 2) {
                sprintf(text, "vehicle/%s_e.arc.lz", name);
            } else {
                sprintf(text, "vehicle/%s_p.arc.lz", name);
            }
            load_queue_file(text, 1);
            entry++;
        } else {
            if (ghost_count <= 1) {
                selection.lod_mask = 1;
            } else if (ghost_count <= 3) {
                selection.lod_mask = 2;
            } else {
                selection.lod_mask = 4;
            }
            selection.indices[0] = (*part_ids)[0];
            selection.indices[1] = (*part_ids)[1];
            selection.indices[2] = (*part_ids)[2];
            av_file_change_dir("vehicle_parts/");
            parts_queue_car_files(&selection, buf);
            av_file_change_dir("..");
        }

        if (*outX != NULL) {
            alloc_free_to_heap(__OSCurrHeap, *outX, "ghost.c", GHOST_LINE(0x1039));
        }
        *outX = alloc_zeroed_from_heap(__OSCurrHeap, *frames << 2, "ghost.c", GHOST_LINE(0x103a));
        spline_init(*frames, *times, *xs, *outX);

        if (*outY != NULL) {
            alloc_free_to_heap(__OSCurrHeap, *outY, "ghost.c", GHOST_LINE(0x103d));
        }
        *outY = alloc_zeroed_from_heap(__OSCurrHeap, *frames << 2, "ghost.c", GHOST_LINE(0x103e));
        spline_init(*frames, *times, *ys, *outY);

        if (*outZ != NULL) {
            alloc_free_to_heap(__OSCurrHeap, *outZ, "ghost.c", GHOST_LINE(0x1041));
        }
        *outZ = alloc_zeroed_from_heap(__OSCurrHeap, *frames << 2, "ghost.c", GHOST_LINE(0x1042));
        spline_init(*frames, *times, *zs, *outZ);

        if (*outRot != NULL) {
            alloc_free_to_heap(__OSCurrHeap, *outRot, "ghost.c", GHOST_LINE(0x1047));
        }
        *outRot = alloc_zeroed_from_heap(__OSCurrHeap, *frames << 4, "ghost.c", GHOST_LINE(0x1048));
        ghost_make_quats(*frames, *outRot, *rotX, *rotY, *rotZ);

        *playback_frames = 0;
        has_own_parts++;
        car_numbers++;
        xs++;
        part_ids++;
        outX++;
        frames++;
        times++;
        outY++;
        ys++;
        outZ++;
        zs++;
        outRot++;
        rotZ++;
        rotY++;
        rotX++;
        playback_frames++;
    }
    ghost_race_setup_mode = 0;
    ghost_state_id = -1;
}

#undef FZGX_TYPEDEF_GhostPartSelection
#undef FZGX_TYPEDEF_GhostEntry

#ifndef FZGX_TYPEDEF_Vec3

#define FZGX_TYPEDEF_Vec3

#endif

#ifndef FZGX_TYPEDEF_FnObject

#define FZGX_TYPEDEF_FnObject

#endif

#ifndef FZGX_TYPEDEF_GhostObject

#define FZGX_TYPEDEF_GhostObject

#endif

#ifndef FZGX_TYPEDEF_GhostGoalRecord

#define FZGX_TYPEDEF_GhostGoalRecord

#endif

#ifndef FZGX_TYPEDEF_GhostGoalTime

#define FZGX_TYPEDEF_GhostGoalTime

#endif

#ifndef FZGX_TYPEDEF_Source

#define FZGX_TYPEDEF_Source

#endif

#ifndef FZGX_TYPEDEF_LocalStruct

#define FZGX_TYPEDEF_LocalStruct

#endif

#ifndef FZGX_TYPEDEF_E573CObj

#define FZGX_TYPEDEF_E573CObj

#endif

#ifndef FZGX_TYPEDEF_Camera

#define FZGX_TYPEDEF_Camera

#endif

#ifndef FZGX_TYPEDEF_V3

#define FZGX_TYPEDEF_V3

#endif

#ifndef FZGX_TYPEDEF_GVec

#define FZGX_TYPEDEF_GVec

#endif

#ifndef FZGX_TYPEDEF_GColor

#define FZGX_TYPEDEF_GColor

#endif

#ifndef FZGX_TYPEDEF_GhostVec

#define FZGX_TYPEDEF_GhostVec

#endif

#ifndef FZGX_TYPEDEF_GhostPartSelection

#define FZGX_TYPEDEF_GhostPartSelection

#endif

#ifndef FZGX_TYPEDEF_GhostVec4

#define FZGX_TYPEDEF_GhostVec4

#endif

#ifndef FZGX_TYPEDEF_GhostQuat

#define FZGX_TYPEDEF_GhostQuat

#endif

#ifndef FZGX_TYPEDEF_ARQRequest

#define FZGX_TYPEDEF_ARQRequest

#endif

/* fzgx-tu: ghost_decode_file */


static inline void ghost_unpack_frame(u32 idx, u32 i, GhostRec *rec) {
    u32 z;
    u32 y;
    u32 x;

    ghost_unpack_pos(rec->pos_packed, &x, &y, &z);
    ghost_xs[idx][i] = ghost_unpack_float(&x);
    ghost_ys[idx][i] = ghost_unpack_float(&y);
    ghost_zs[idx][i] = ghost_unpack_float(&z);
    ghost_pitches[idx][i] = rec->pitch;
    ghost_yaws[idx][i] = rec->yaw;
    ghost_rolls[idx][i] = rec->roll;
    ghost_laps[idx][i] = rec->lap;
    ghost_lap_progress[idx][i] = rec->lap_progress;
}

void ghost_decode_file(void) {
    u32 idx;
    u8 *src;
    GhostRec *buf;
    GhostHeader *hdr;
    u32 i;
    u32 last;
    f32 t;
    char msg[0x100];
    char msg2[0x100];

    idx = (mode_current == 9) ? 0 : ghost_count - 1;
    src = ((u8 *)ghost_file_buffer);
    mem_util_copy(((GhostHeader *)ghost_records[idx]), src, 0x28);
    buf = ((void *)alloc_zeroed_from_heap(__OSCurrHeap, 0x3E80, (const char *)((((char *)"ghost.c"))), GHOST_LINE(0x106E)));
    mem_util_copy(buf, src + 0x28, 0x3E80);
    ghost_car_numbers[idx] = ((GhostHeader *)ghost_records[idx])->car;

    if (ghost_frame_times[idx] != NULL) {
        alloc_free_to_heap(__OSCurrHeap, (void *)(ghost_frame_times[idx]), (const char *)((((char *)"ghost.c"))), GHOST_LINE(0x1078));
        ghost_frame_times[idx] = NULL;
    }
    if (ghost_xs[idx] != NULL) {
        alloc_free_to_heap(__OSCurrHeap, (void *)(ghost_xs[idx]), (const char *)((((char *)"ghost.c"))), GHOST_LINE(0x1079));
        ghost_xs[idx] = NULL;
    }
    if (ghost_ys[idx] != NULL) {
        alloc_free_to_heap(__OSCurrHeap, (void *)(ghost_ys[idx]), (const char *)((((char *)"ghost.c"))), GHOST_LINE(0x107A));
        ghost_ys[idx] = NULL;
    }
    if (ghost_zs[idx] != NULL) {
        alloc_free_to_heap(__OSCurrHeap, (void *)(ghost_zs[idx]), (const char *)((((char *)"ghost.c"))), GHOST_LINE(0x107B));
        ghost_zs[idx] = NULL;
    }
    if (ghost_pitches[idx] != NULL) {
        alloc_free_to_heap(__OSCurrHeap, (void *)(ghost_pitches[idx]), (const char *)((((char *)"ghost.c"))), GHOST_LINE(0x107C));
        ghost_pitches[idx] = NULL;
    }
    if (ghost_yaws[idx] != NULL) {
        alloc_free_to_heap(__OSCurrHeap, (void *)(ghost_yaws[idx]), (const char *)((((char *)"ghost.c"))), GHOST_LINE(0x107D));
        ghost_yaws[idx] = NULL;
    }
    if (ghost_rolls[idx] != NULL) {
        alloc_free_to_heap(__OSCurrHeap, (void *)(ghost_rolls[idx]), (const char *)((((char *)"ghost.c"))), GHOST_LINE(0x107E));
        ghost_rolls[idx] = NULL;
    }
    if (ghost_laps[idx] != NULL) {
        alloc_free_to_heap(__OSCurrHeap, (void *)(ghost_laps[idx]), (const char *)((((char *)"ghost.c"))), GHOST_LINE(0x107F));
        ghost_laps[idx] = NULL;
    }
    if (ghost_lap_progress[idx] != NULL) {
        alloc_free_to_heap(__OSCurrHeap, (void *)(ghost_lap_progress[idx]), (const char *)((((char *)"ghost.c"))), GHOST_LINE(0x1080));
        ghost_lap_progress[idx] = NULL;
    }

    sprintf(msg, (((char *)"save_\?\?\?[%d]\n")), idx);
    ghost_frame_nums[idx] = ((GhostHeader *)ghost_records[idx])->frame_num;
    ghost_xs[idx] = ((void *)alloc_zeroed_from_heap(__OSCurrHeap, ghost_frame_nums[idx] * 4, (const char *)((((char *)"ghost.c"))), GHOST_LINE(0x108A)));
    ghost_ys[idx] = ((void *)alloc_zeroed_from_heap(__OSCurrHeap, ghost_frame_nums[idx] * 4, (const char *)((((char *)"ghost.c"))), GHOST_LINE(0x108B)));
    ghost_zs[idx] = ((void *)alloc_zeroed_from_heap(__OSCurrHeap, ghost_frame_nums[idx] * 4, (const char *)((((char *)"ghost.c"))), GHOST_LINE(0x108C)));
    ghost_frame_times[idx] = ((void *)alloc_zeroed_from_heap(__OSCurrHeap, ghost_frame_nums[idx] * 4, (const char *)((((char *)"ghost.c"))), GHOST_LINE(0x108D)));
    ghost_pitches[idx] = ((void *)alloc_zeroed_from_heap(__OSCurrHeap, ghost_frame_nums[idx], (const char *)((((char *)"ghost.c"))), GHOST_LINE(0x108E)));
    ghost_yaws[idx] = ((void *)alloc_zeroed_from_heap(__OSCurrHeap, ghost_frame_nums[idx] * 2, (const char *)((((char *)"ghost.c"))), GHOST_LINE(0x108F)));
    ghost_rolls[idx] = ((void *)alloc_zeroed_from_heap(__OSCurrHeap, ghost_frame_nums[idx], (const char *)((((char *)"ghost.c"))), GHOST_LINE(0x1090)));
    ghost_laps[idx] = ((void *)alloc_zeroed_from_heap(__OSCurrHeap, ghost_frame_nums[idx], (const char *)((((char *)"ghost.c"))), GHOST_LINE(0x1091)));
    ghost_lap_progress[idx] = ((void *)alloc_zeroed_from_heap(__OSCurrHeap, ghost_frame_nums[idx] * 2, (const char *)((((char *)"ghost.c"))), GHOST_LINE(0x1092)));
    sprintf(msg2, (((char *)"save_\?\?\?[%d]\n")), idx);

    t = 0.0f;
    for (i = 0; i < ghost_frame_nums[idx] - 1; i++) {
        ghost_frame_times[idx][i] = t;
        ghost_unpack_frame(idx, i, &buf[i]);
        t += buf[i + 1].frame_delta;
    }

    last = ghost_frame_nums[idx] - 1;
    ghost_frame_times[idx][last] = t;
    ghost_unpack_frame(idx, last, &buf[last]);

    hdr = ((GhostHeader *)ghost_records[idx]);
    ghost_goal_times[idx] = hdr->sec * 1000 + hdr->min * 60000 + hdr->ms;
    alloc_free_to_heap(__OSCurrHeap, (void *)(buf), (const char *)((((char *)"ghost.c"))), GHOST_LINE(0x10D7));
    alloc_free_to_heap(__OSCurrHeap, (void *)(((u8 *)ghost_file_buffer)), (const char *)((((char *)"ghost.c"))), GHOST_LINE(0x10D8));
}

#undef FZGX_TYPEDEF_Vec3
#undef FZGX_TYPEDEF_FnObject
#undef FZGX_TYPEDEF_GhostObject
#undef FZGX_TYPEDEF_GhostGoalRecord
#undef FZGX_TYPEDEF_GhostGoalTime
#undef FZGX_TYPEDEF_Source
#undef FZGX_TYPEDEF_LocalStruct
#undef FZGX_TYPEDEF_E573CObj
#undef FZGX_TYPEDEF_Camera
#undef FZGX_TYPEDEF_V3
#undef FZGX_TYPEDEF_GVec
#undef FZGX_TYPEDEF_GColor
#undef FZGX_TYPEDEF_GhostVec
#undef FZGX_TYPEDEF_GhostPartSelection
#undef FZGX_TYPEDEF_GhostVec4
#undef FZGX_TYPEDEF_GhostQuat
#undef FZGX_TYPEDEF_ARQRequest

/* fzgx-tu: ghost_eval_pos */

#ifndef FZGX_TYPEDEF_V3

#define FZGX_TYPEDEF_V3

#endif


s32 ghost_eval_pos(s32 i, V3 *out) {
    u16 *frames;
    s32 *counts;
    V3 def = {0.0f, 10000.0f, 0.0f};
    frames = ghost_playback_frames;
    out->x = spline_eval(frames[i], (counts = ghost_frame_nums)[i], ghost_frame_times[i], ghost_xs[i], ((f32 *)ghost_x_spline[i]));
    out->y = spline_eval(frames[i], counts[i], ghost_frame_times[i], ghost_ys[i], ((f32 *)ghost_y_spline[i]));
    out->z = spline_eval(frames[i], counts[i], ghost_frame_times[i], ghost_zs[i], ((f32 *)ghost_z_spline[i]));
    if (frames[i] >= ghost_frame_times[i][counts[i] - 1]) {
        *out = def;
        return 0;
    }
    ghost_positions[i] = *out;
    return 1;
}

#undef FZGX_TYPEDEF_V3

#ifndef FZGX_TYPEDEF_Vec3

#define FZGX_TYPEDEF_Vec3

#endif

#ifndef FZGX_TYPEDEF_FnObject

#define FZGX_TYPEDEF_FnObject

#endif

#ifndef FZGX_TYPEDEF_GhostObject

#define FZGX_TYPEDEF_GhostObject

#endif

#ifndef FZGX_TYPEDEF_GhostGoalRecord

#define FZGX_TYPEDEF_GhostGoalRecord

#endif

#ifndef FZGX_TYPEDEF_GhostGoalTime

#define FZGX_TYPEDEF_GhostGoalTime

#endif

#ifndef FZGX_TYPEDEF_Source

#define FZGX_TYPEDEF_Source

#endif

#ifndef FZGX_TYPEDEF_LocalStruct

#define FZGX_TYPEDEF_LocalStruct

#endif

#ifndef FZGX_TYPEDEF_E573CObj

#define FZGX_TYPEDEF_E573CObj

#endif

#ifndef FZGX_TYPEDEF_Camera

#define FZGX_TYPEDEF_Camera

#endif

#ifndef FZGX_TYPEDEF_V3

#define FZGX_TYPEDEF_V3

#endif

#ifndef FZGX_TYPEDEF_GVec

#define FZGX_TYPEDEF_GVec

#endif

#ifndef FZGX_TYPEDEF_GColor

#define FZGX_TYPEDEF_GColor

#endif

#ifndef FZGX_TYPEDEF_GhostVec

#define FZGX_TYPEDEF_GhostVec

#endif

#ifndef FZGX_TYPEDEF_GhostPartSelection

#define FZGX_TYPEDEF_GhostPartSelection

#endif

#ifndef FZGX_TYPEDEF_GhostVec4

#define FZGX_TYPEDEF_GhostVec4

#endif

#ifndef FZGX_TYPEDEF_GhostQuat

#define FZGX_TYPEDEF_GhostQuat

#endif

#ifndef FZGX_TYPEDEF_ARQRequest

#define FZGX_TYPEDEF_ARQRequest

#endif

/* fzgx-tu: ghost_eval_mtx */


s32 ghost_eval_mtx(s32 i, void *mtx) {
    Quat q;

    spline_squad_eval(&q, ghost_frame_nums[i], ghost_playback_frames[i], ghost_frame_times[i], ghost_quats[i]);
    if (ghost_playback_frames[i] >=
        ghost_frame_times[i][ghost_frame_nums[i] - 1]) {
        mem_util_set(mtx, 0, 0x30);
        return 0;
    }
    mathutil_mtxA_from_quat(&q);
    mathutil_mtxA_to_mtx(mtx);
    return 1;
}

#undef FZGX_TYPEDEF_Vec3
#undef FZGX_TYPEDEF_FnObject
#undef FZGX_TYPEDEF_GhostObject
#undef FZGX_TYPEDEF_GhostGoalRecord
#undef FZGX_TYPEDEF_GhostGoalTime
#undef FZGX_TYPEDEF_Source
#undef FZGX_TYPEDEF_LocalStruct
#undef FZGX_TYPEDEF_E573CObj
#undef FZGX_TYPEDEF_Camera
#undef FZGX_TYPEDEF_V3
#undef FZGX_TYPEDEF_GVec
#undef FZGX_TYPEDEF_GColor
#undef FZGX_TYPEDEF_GhostVec
#undef FZGX_TYPEDEF_GhostPartSelection
#undef FZGX_TYPEDEF_GhostVec4
#undef FZGX_TYPEDEF_GhostQuat
#undef FZGX_TYPEDEF_ARQRequest

/* fzgx-tu: ghost_eval_time_diff */

/* File-scope objects in retail order. */

s32 ghost_eval_time_diff(s32 idx, s32 *out) {
    u32 ghost_dist;
    u32 player_dist;
    s32 i;
    f32 *tbl;
    u16 v;

    if (ghost_player_progress == 0) {
        *out = 0;
        return 0;
    }
    v = ghost_playback_frames[idx];
#define tbl ghost_frame_times[idx]
    if (v >= tbl[ghost_frame_nums[idx] - 1]) {
        ghost_dist = game_get_lap_count() * 0xFFFF;
    } else {
        f32 segment_start;
        u32 a;
        u32 b;
        u32 lo;
        u32 hi;
        u16 *lap_progress;
        s8 *laps;
        f32 r;

        for (i = 0; v > tbl[i]; i++) {
        }
        a = v;
        i--;
        lap_progress = ghost_lap_progress[idx];
        segment_start = tbl[i];
        lo = lap_progress[i];
        hi = lap_progress[i + 1];
        a = a - segment_start;
        laps = ((s8 *)ghost_laps[idx]);
        lo += laps[i] * 0xFFFF;
        hi += laps[i + 1] * 0xFFFF;
        b = tbl[i + 1] - segment_start;
        r = (f32)a / b;
        ghost_dist = lo * (1.0f - r) + hi * r;
    }
    player_dist = 65535.0f * (ghost_player_lap_progress + ghost_player_lap);
    if (player_dist > ghost_dist) {
        GhostKey *keys = ((GhostKey *)ghost_run_frames);
        u32 n = ghost_run_frame_num;
        f32 sum = 0.0f;
        f32 key;
        s32 lo;

        do {
            n--;
            key = keys[n].lap_progress;
            key += (keys[n].lap * 0xFFFF);
            sum += keys[n].frame_delta;
        } while (ghost_dist < key);
        lo = keys[n].lap_progress + keys[n].lap * 0xFFFF;
        sum -= (f32)(ghost_dist - lo) /
               (u32)(keys[n + 1].lap_progress + keys[n + 1].lap * 0xFFFF - lo);
        *out = 1e+03f * -sum / 6e+01f;
    } else {
        s8 *h;
        u16 *p;
        s8 *laps = ((s8 *)ghost_laps[idx]);
        u16 *lap_progress = ghost_lap_progress[idx];
        s32 j;
        s32 lo;
        u32 a;
        u32 b;
        f32 key;
        f32 r;
        f32 *t;

        h = laps;
        p = lap_progress;
        j = 0;
        do {
            key = (*p + *h * 0xFFFF);
            h++;
            p++;
            j++;
        } while (player_dist > key);
        j -= 2;
        a = player_dist;
        lo = lap_progress[j] + laps[j] * 0xFFFF;
        a -= lo;
        b = lap_progress[j + 1] + laps[j + 1] * 0xFFFF - lo;
        r = (f32)a / b;
        t = ghost_frame_times[idx];
        r = t[j] + r * (t[j + 1] - t[j]);
        r = ghost_playback_frames[idx] - r;
        *out = 1e+03f * r / 6e+01f;
    }
    return 1;
}

#undef tbl

/* fzgx-tu: ghost_make_quats */

#ifndef FZGX_TYPEDEF_GhostVec4

#define FZGX_TYPEDEF_GhostVec4

#endif

void ghost_make_quats(u32 count, GhostVec4 *quats, const u8 *pitch,
                const s16 *yaw, const u8 *roll) {
    u32 k;
    const u8 * bytes_b_local = roll;
    const s16 * values_local = yaw;
    s16 sample;
    GhostVec4 *current;
    GhostVec4 *next;
    u32 i;

    current = quats;
    next = quats + 1;
    i = 0;
    while (i < count) {
        mathutil_mtxA_from_identity();
        sample = (s8)*bytes_b_local << 8;
        mathutil_mtxA_rotate_z(sample);
        mathutil_mtxA_rotate_y(*values_local);
        sample = (s8)pitch[i] << 8;
        mathutil_mtxA_rotate_x(sample);
        mathutil_mtxA_to_quat(quats);
        values_local++;
        i++;
        bytes_b_local++;
        quats++;
    }

    for (k = 0; k < count - 1; k++) {
        f32 a;
        f32 b;
        f32 c;
        f32 d;
        f32 dot;

        a = current->x * next->x;
        b = current->y * next->y;
        c = current->z * next->z;
        d = current->w * next->w;
        dot = a + b + c + d;
        if (dot < 0.0f) {
            next->x = -next->x;
            next->y = -next->y;
            next->z = -next->z;
            next->w = -next->w;
        }
        current++;
        next++;
    }
}

/* fzgx-tu: ghost_update_car_body */

#ifndef FZGX_TYPEDEF_Vec3

#define FZGX_TYPEDEF_Vec3

#endif

#ifndef FZGX_TYPEDEF_FnObject

#define FZGX_TYPEDEF_FnObject

#endif


void ghost_update_car_body(FnObject *body, s32 index, f32 *pos, f32 *prev_pos, void *mtx) {
    Obj440 *entry;
    f32 dist_sq;
    f32 t;

    body->index = -2;
    entry = ghost_cars[index];
    if (entry != 0) {
        body->kind = entry->kind;
    }

    body->pos = *(Vec3 *)pos;
    body->flags = 0x400;
    mathutil_mtx_copy(mtx, body->_pad_ec);
    body->camera_slot = 0;

    dist_sq = mathutil_vec_distance_sq((Vec3 *)pos, (Vec3 *)prev_pos);

    if (dist_sq < 1e+01f) {
        t = mathutil_sqrt(dist_sq / 1e+01f);
        t = mathutil_sqrt(t);
        body->engine_speed = 5.0f * t;
        body->accel = 2.5f * t;
    } else {
        body->engine_speed = 5.0f;
        body->accel = 2.5f;
    }

    mathutil_mtxA_from_translate((void *)pos);
    mathutil_mtxA_mult_right(mtx);
    mathutil_mtxA_to_mtx(body->mtx_and_following);
}


/* fzgx-tu: ghost_is_spin_attack_sample_due */

u32 ghost_is_spin_attack_sample_due(void) {
    u32 value = ghost_spin_attack_frames;

    if (value == 0) {
        return 0;
    }

    if (value < 6e+01f) {
        return value % 6 == 0;
    }

    if (value < 9e+01f) {
        return value % 10 == 0;
    }

    return (value & 0xf) == 0;
}

/* fzgx-tu: ghost_unpack_float */

f32 ghost_unpack_float(const u32 *value) {
    s32 i;
    uintptr_t bits = value[0];
    s32 sign = ((bits >> 20) & 1);
    u32 exponent = (bits >> 15) & 0x1f;
    f32 place;
    f32 fraction;

    if ((bits >> 15) & 0x10) {
        exponent = ~(exponent - 16);
        exponent = exponent * -1;
    } else {
        exponent = exponent - 15;
    }

    {
    f32 fraction = 1.0f;
    f32 place = 0.5f;
    u32 mantissa = bits & 0x7fff;

    for (i = 0; i < 15; i++) {
        if (mantissa & (1 << (14 - i))) {
            fraction += place;
        }
        place *= 0.5f;
    }

    fraction *= pow(2.0, (s32)exponent);

    if (sign != 0) {
        fraction *= -1.0f;
    }

    return fraction;
    }
}

/* fzgx-tu: ghost_pack_float */

s32 ghost_pack_float(const void *value) {
    u32 bits;
    s32 exponent;
    s32 sign;
    s32 fraction;
    f64 converted;
    s32 magnitude;
    s32 result;

    mem_util_copy(&bits, value, 4);

    exponent = ((bits >> 23) & 0xff) - 0x7f;
    sign = bits >> 31;
    fraction = bits & 0x7fffff;

    if (exponent >= 0) {
        exponent = (exponent << 27) >> 27;
        exponent += 0xf;
    } else {
        converted = (f32)exponent;
        converted = PPC_FABS(converted);
        magnitude = converted;
        magnitude = (magnitude << 27) >> 27;
        exponent = ~magnitude + 0x10;
        exponent = (exponent << 27) >> 27;
    }

    result = sign << 20;
    result += exponent << 15;
    result += fraction >> 8;
    return result;
}

/* fzgx-tu: ghost_pack_pos */

void ghost_pack_pos(u32 *out, u32 *x, u32 *y, u32 *z) {
    out[0] = 0;
    out[1] = 0;
    out[0] += x[0] << 10;
    out[0] += y[0] >> 11;
    out[1] += y[0] << 21;
    out[1] += z[0];
}

/* fzgx-tu: ghost_unpack_pos */

void ghost_unpack_pos(u32 *in, u32 *x, u32 *y, u32 *z) {
    x[0] = (in[0] >> 10) & 0x1fffff;
    y[0] = 0;
    y[0] += (in[0] & 0x3ff) << 11;
    y[0] += in[1] >> 21;
    z[0] = in[1] & 0x1fffff;
}

/* fzgx-tu: ghost_clear_list */

void ghost_clear_list(s32 unused) {
    mem_util_set(&ghost_list, 0, 0x13d8);
    mem_util_set(&ghost_list_frames, 0, 0x1fc);
}

/* fzgx-tu: ghost_aram_done */

// Set the transfer completion flag for the asynchronous callback.

void ghost_aram_done(void) {
    ghost_aram_transfer_done = 1;
}

/* fzgx-tu: ghost_write_aram */

#ifndef FZGX_TYPEDEF_ARQRequest

#define FZGX_TYPEDEF_ARQRequest

#endif

void ghost_write_aram(u32 aramAddr, void *buf, u32 len) {
    u32 result;
    u8 request[0x20];

    result = ARQGetChunkSize();
    ARQSetChunkSize(len);
    ghost_aram_transfer_done = 0;
    while (ARGetDMAStatus() != 0) {
    }
    DCFlushRange(buf, len);
    ARQPostRequest((ARQRequest *)request, 1, 0, 1, (uintptr_t)buf, aramAddr, len, (ARQCallback)ghost_aram_done);
    while (ghost_aram_transfer_done == 0) {
    }
    ARQSetChunkSize(result);
}

#undef FZGX_TYPEDEF_GhostVec4
#undef FZGX_TYPEDEF_Vec3
#undef FZGX_TYPEDEF_FnObject
#undef FZGX_TYPEDEF_ARQRequest

/* fzgx-tu: ghost_read_selected */

#ifndef FZGX_TYPEDEF_ARQRequest

#define FZGX_TYPEDEF_ARQRequest

#endif

static inline void ghost_read_aram(void *buf, u32 addr, u32 len) {
    s8 work[0x18];
    u32 old;

    old = ARQGetChunkSize();
    ARQSetChunkSize(len);
    ghost_aram_transfer_done = 0;
    while (ARGetDMAStatus() != 0) {
    }
    DCInvalidateRange(buf, len);
    ARQPostRequest((ARQRequest *)work, 1, 1, 1, addr, (uintptr_t)buf, len, (ARQCallback)ghost_aram_done);
    // The completion flag is set asynchronously by ghost_aram_done.
    while (ghost_aram_transfer_done == 0) {
    }
    ARQSetChunkSize(old);
}

/* the start of a ghost's data in ARAM */
typedef struct GhostFile {
    u8 car_type;
    u8 pad_1[0x7];
    char name[0x10];
    u16 frame;
} GhostFile;

void ghost_read_selected(void) {
    GhostFile **entry;
    u32 addr;
    GhostFile *buffer;
    u32 i;

    entry = (GhostFile **)ghost_records;
    addr = 0xf24000;
    i = 0;
    while (i < ghost_loaded_count[0]) {
        if (*entry != NULL) {
            alloc_free_to_heap(__OSCurrHeap, *entry, "ghost.c", GHOST_LINE(0x12a7));
        }
        *entry = alloc_zeroed_from_heap(__OSCurrHeap, 0x3ec0, "ghost.c", GHOST_LINE(0x12a9));
        ghost_read_aram(*entry, addr, 0x3ec0);
        buffer = *entry;
        OSReport("car_type1: %d\n", buffer->car_type);
        OSReport("name1: %s\n", buffer->name);
        OSReport("frame1: %d\n", buffer->frame);
        entry++;
        addr += 0x3ec0;
        i++;
    }
}

/* fzgx-tu: ghost_set_story_ghost */

void ghost_set_story_ghost(u32 value) {
    ghost_story_index = value;
}

/* fzgx-tu: ghost_get_staff_result */

s32 ghost_get_staff_result(void) {
    return ghost_staff_result;
}

/* fzgx-tu: ghost_get_result */

u32 ghost_get_result(void) {
f32 a;
u8 b;
GhostGoalRecord *rec;
u32 result;
GhostHeader *cur;
u32 goal_ms;
u32 ghost_ms;
if (mode_current == 9) {
if (ghost_story_index >= 0) {
rec = game_get_goal_record(0, &a, &b);
cur = (GhostHeader *)ghost_records[0];
result = 1;
goal_ms = rec->min * 60000 + rec->sec * 1000 + rec->ms;
ghost_ms = cur->min * 60000 + cur->sec * 1000 + cur->ms;
if (goal_ms >= ghost_ms) {
result = 3;
}
return result;
}
return 0;
}
return ghost_result;
}


/* LOST CODE (docs/LOST_CODE.md): the functions that printed these strings are gone. Only the strings are left.
 * STRIPPED-FUNCTION STAND-IN, not original code. The retail linker removed the functions that printed these
 * .data strings (the four ghost battle names and the time formats), so their bodies are not known. Retail keeps
 * the strings between the literals of ghost_disp_race and ghost_get_label; only real uses keep them. The stub is stripped
 * at link (strip_allow.txt).
 * F-Zero AX (disc GFZJ8P Rev C, sys/main.dol, address 800ed1e8) uses the same strings in the same order in a banner
 * that names the ghost battle and shows the time to beat. GX's function was not the same: most of the sizes and
 * positions of that banner are missing from this file's .rodata, so it is not written here. */
static void ghost_debug_strings(s32 value, char *name) {
    OSReport("CHAMPION GHOST BATTLE");
    OSReport("RIVAL GHOST BATTLE");
    OSReport("GHOST BY EACH MACHINE BATTLE");
    OSReport("STAFF GHOST BATTLE");
    OSReport("%02d", value);
    OSReport("%03d", value);
    OSReport("'");
}

/* fzgx-tu: ghost_get_label */


char *ghost_get_label(s32 index) {
    if (ghost_staff_course[0] != 0xff && ((index == ghost_count - 1 && ghost_last_is_own_run == 0) ||
                      (index == ghost_count - 2 && ghost_last_is_own_run != 0))) {
        sprintf(ghost_labels[index], "STAFF");
    } else if (ghost_staff_course[0] != 0xff && index == ghost_count - 1 && ghost_last_is_own_run != 0) {
        sprintf(ghost_labels[index], "G%d", index);
    } else {
        sprintf(ghost_labels[index], "G%d", index + 1);
    }
    return ghost_labels[index];
}

#undef FZGX_TYPEDEF_ARQRequest

#ifndef FZGX_TYPEDEF_Vec3

#define FZGX_TYPEDEF_Vec3

#endif

#ifndef FZGX_TYPEDEF_FnObject

#define FZGX_TYPEDEF_FnObject

#endif

#ifndef FZGX_TYPEDEF_GhostObject

#define FZGX_TYPEDEF_GhostObject

#endif

#ifndef FZGX_TYPEDEF_GhostGoalRecord

#define FZGX_TYPEDEF_GhostGoalRecord

#endif

#ifndef FZGX_TYPEDEF_GhostGoalTime

#define FZGX_TYPEDEF_GhostGoalTime

#endif

#ifndef FZGX_TYPEDEF_Source

#define FZGX_TYPEDEF_Source

#endif

#ifndef FZGX_TYPEDEF_LocalStruct

#define FZGX_TYPEDEF_LocalStruct

#endif

#ifndef FZGX_TYPEDEF_E573CObj

#define FZGX_TYPEDEF_E573CObj

#endif

#ifndef FZGX_TYPEDEF_Camera

#define FZGX_TYPEDEF_Camera

#endif

#ifndef FZGX_TYPEDEF_V3

#define FZGX_TYPEDEF_V3

#endif

#ifndef FZGX_TYPEDEF_GVec

#define FZGX_TYPEDEF_GVec

#endif

#ifndef FZGX_TYPEDEF_GColor

#define FZGX_TYPEDEF_GColor

#endif

#ifndef FZGX_TYPEDEF_GhostVec

#define FZGX_TYPEDEF_GhostVec

#endif

#ifndef FZGX_TYPEDEF_GhostPartSelection

#define FZGX_TYPEDEF_GhostPartSelection

#endif

#ifndef FZGX_TYPEDEF_GhostVec4

#define FZGX_TYPEDEF_GhostVec4

#endif

#ifndef FZGX_TYPEDEF_GhostQuat

#define FZGX_TYPEDEF_GhostQuat

#endif

#ifndef FZGX_TYPEDEF_ARQRequest

#define FZGX_TYPEDEF_ARQRequest

#endif

/* fzgx-tu: ghost_is_shown */

u32 ghost_is_shown(void) {
    return ghost_shown;
}

/* fzgx-tu: ghost_clear_selected */

void ghost_clear_selected(void) {
    ghost_selected.bits_0_31 = 0;
    ghost_selected.bits_32_63 = 0;
    ghost_selected.bits_64_95 = 0;
    ghost_selected.bits_96_127 = 0;
}

/* fzgx-tu: ghost_set_selected */

void ghost_set_selected(s32 index) {
    if (index < 0x20) {
        ghost_selected.bits_0_31 |= 1 << index;
        return;
    }
    if (index < 0x40) {
        ghost_selected.bits_32_63 |= 1 << (index - 0x20);
        return;
    }
    if (index < 0x60) {
        ghost_selected.bits_64_95 |= 1 << (index - 0x40);
        return;
    }
    ghost_selected.bits_96_127 |= 1 << (index - 0x60);
}

/* fzgx-tu: ghost_unset_selected */

void ghost_unset_selected(s32 index) {
    if (index < 0x20) {
        ghost_selected.bits_0_31 &= ~(1 << index);
    } else if (index < 0x40) {
        ghost_selected.bits_32_63 &= ~(1 << (index - 0x20));
    } else if (index < 0x60) {
        ghost_selected.bits_64_95 &= ~(1 << (index - 0x40));
    } else {
        ghost_selected.bits_96_127 &= ~(1 << (index - 0x60));
    }
}

/* fzgx-tu: ghost_toggle_selected */

void ghost_toggle_selected(s32 index) {
    if (index < 0x20) {
        ghost_selected.bits_0_31 ^= 1 << index;
        return;
    }
    if (index < 0x40) {
        ghost_selected.bits_32_63 ^= 1 << (index - 0x20);
        return;
    }
    if (index < 0x60) {
        ghost_selected.bits_64_95 ^= 1 << (index - 0x40);
        return;
    }
    ghost_selected.bits_96_127 ^= 1 << (index - 0x60);
}

/* fzgx-tu: ghost_is_selected */

// Tests whether a ghost flag is set in the corresponding 32-bit flag word.

s32 ghost_is_selected(s32 index) {
    if (index < 0x20) {
        return ghost_selected.bits_0_31 & (1 << index);
    }
    if (index < 0x40) {
        return ghost_selected.bits_32_63 & (1 << (index - 0x20));
    }
    if (index < 0x60) {
        return ghost_selected.bits_64_95 & (1 << (index - 0x40));
    }
    return ghost_selected.bits_96_127 & (1 << (index - 0x60));
}

/* fzgx-tu: ghost_add_staff_ghost_to_shop */

// Records the flag for the ghost entry identified by the decoded pair.

void ghost_add_staff_ghost_to_shop(s32 course) {
    s16 a;
    s16 b;
    s32 index;

    sels_find_cup_course(course, &a, &b);
    index = (a - 1) * 6 + b;
    game_progress.ghost_flags[index] |= 1;
}

/* fzgx-tu: ghost_is_staff_ghost_in_shop */

// Tests the record flag selected by the supplied ghost identifier.

u32 ghost_is_staff_ghost_in_shop(s32 course) {
    s16 a;
    s16 b;
    s32 index;

    sels_find_cup_course(course, &a, &b);
    index = (a - 1) * 6 + b;
    return game_progress.ghost_flags[index] & 1;
}

/* fzgx-tu: ghost_clear_staff_ghost_new */

// Marks the staff ghost of a course as no longer new (bit 2).

void ghost_clear_staff_ghost_new(s32 course) {
    s16 a;
    s16 b;
    s32 index;

    sels_find_cup_course(course, &a, &b);
    index = (a - 1) * 6 + b;
    game_progress.ghost_flags[index] |= 2;
}

/* fzgx-tu: ghost_is_staff_ghost_new_cleared */

u32 ghost_is_staff_ghost_new_cleared(s32 course) {
    s16 out_a;
    s16 out_b;
    s32 index;

    sels_find_cup_course(course, &out_a, &out_b);
    index = (out_a - 1) * 6 + out_b;
    return game_progress.ghost_flags[index] & 2;
}

/* fzgx-tu: ghost_set_staff_ghost_owned */

// Marks the staff ghost of a course as owned (bit 4).

void ghost_set_staff_ghost_owned(s32 course) {
    s16 record_group;
    s16 record_index;
    s32 flag_index;

    sels_find_cup_course(course, &record_group, &record_index);
    flag_index = (record_group - 1) * 6 + record_index;
    game_progress.ghost_flags[flag_index] |= 4;
}

/* fzgx-tu: ghost_is_staff_ghost_owned */

// True if the staff ghost of a course is owned (bit 4).

s32 ghost_is_staff_ghost_owned(s32 course) {
    s16 a;
    s16 b;
    s32 index;

    sels_find_cup_course(course, &a, &b);
    index = (a - 1) * 6 + b;
    return game_progress.ghost_flags[index] & 4;
}

/* fzgx-tu: ghost_set_staff_ghost_beaten */

// Marks the staff ghost of a course as beaten.

void ghost_set_staff_ghost_beaten(s32 course) {
    s16 a;
    s16 b;
    s32 index;

    sels_find_cup_course(course, &a, &b);
    index = (a - 1) * 6 + b;
    OSReport((const char *)"cid: %d  rid: %d  array_num: %d\n", a, b, index);
    game_progress.ghost_flags[index] |= 8;
}

/* fzgx-tu: ghost_is_staff_ghost_beaten */

// True if the staff ghost of the course was beaten.

s32 ghost_is_staff_ghost_beaten(s32 course) {
    s16 group;
    s16 entry;
    s32 index;

    sels_find_cup_course(course, &group, &entry);
    index = (group - 1) * 6 + entry;
    return game_progress.ghost_flags[index] & 8;
}

/* fzgx-tu: ghost_is_too_big_to_save */

u32 ghost_is_too_big_to_save(void) {
    return ghost_too_big_to_save;
}

/* fzgx-tu: ghost_get_staff_car_type */

// The car number of the staff ghost of a course.

s16 ghost_get_staff_car_type(s32 course) {
    s16 group;
    s16 entry;
    s32 index;

    sels_find_cup_course(course, &group, &entry);
    index = (group - 1) * 6 + entry;
    return ((s32 *)ghost_staff_car_types)[index];
}

/* fzgx-tu: ghost_is_staff_ghost_earned */

u32 ghost_is_staff_ghost_earned(s32 course, u32 time) {
    s16 group;
    s16 entry;
    u32 packed;
    u32 min;
    u32 sec;
    u32 ms;

    sels_find_cup_course(course, &group, &entry);
    packed = ghost_staff_times[(group - 1) * 6 + entry];
    sec = (packed >> 12) & 0xff;
    min = (packed >> 20) & 0xff;
    sec += 0xa;
    ms = packed & 0xfff;

    if (sec > 0x3c) {
        sec -= 0x3c;
        min += 1;
    }

    packed = (min << 20) | (sec << 12) | ms;
    if (packed > time) {
        return 1;
    }
    return 0;
}

/* fzgx-tu: ghost_reset_story_start_timer */

void ghost_reset_story_start_timer(void) {
    ghost_story_start_timer[0] = 0;
}

/* fzgx-tu: StoryGhostStartDisp */

#ifndef FZGX_TYPEDEF_GhostVec

#define FZGX_TYPEDEF_GhostVec

#endif

/* One per-player camera record, 0x620 bytes (stride used by ghost_calc_play). */

#ifndef FZGX_TYPEDEF_GhostQuat

#define FZGX_TYPEDEF_GhostQuat

#endif


#define ghostCarBodies ghost_car_bodies

#define ghostEntry ((GhostCarView *)ghost_cars[0])

#define ghostFrameNum ghost_frame_nums[0]

#define ghostTimer ghost_story_start_timer[0]

void StoryGhostStartDisp(void) {
    GhostMtx mtx;
    GhostQuat quat;
    GhostVec pos;
    f32 height;
    f32 scale;
    f32 lab_t4;
    f32 lab_t4_;

    if (mode_current == 9 && ghost_story_index != -1) {
        lab_t4_ = 0.0f;
        spline_squad_eval((void *)(&quat), (u32)(ghostFrameNum), lab_t4_, (f32 *)(ghost_frame_times[0]), (void *)(ghost_quats[0]));
        lab_t4 = 0.0f;
        pos.x = spline_eval(lab_t4, ghostFrameNum, (f32 *)ghost_frame_times[0], (f32 *)ghost_xs[0], (f32 *)ghost_x_spline[0]);
        lab_t4 = 0.0f;
        pos.y = spline_eval(lab_t4, ghostFrameNum, (f32 *)ghost_frame_times[0], (f32 *)ghost_ys[0], (f32 *)ghost_y_spline[0]);
        lab_t4 = 0.0f;
        pos.z = spline_eval(lab_t4, ghostFrameNum, (f32 *)ghost_frame_times[0], (f32 *)ghost_zs[0], (f32 *)ghost_z_spline[0]);

        if (ghostTimer > 180 && ghostTimer < 300) {
            height = ghostTimer - 180;
            height /= 1.2e+02f;
            scale = height * height;
            height *= 0.34f;
        } else if (ghostTimer >= 300) {
            height = 0.34f;
            scale = 1.0f;
        } else {
            height = 0.0f;
            scale = height;
        }

        objput_set_add_color(0.0f, 0.0f, 0.0f, 0.0f);
        objput_set_mul_color(1.0f, 1.0f, 1.0f, 1.0f);
        av_material_set_blend_override(4, 1);
        mathutil_mtxA_from_quat(&quat);
        mathutil_mtxA_to_mtx(&mtx);

        ghostCarBodies[1].pos = pos;
        ghostCarBodies[1].pos.y += height;
        mathutil_mtxA_from_translate(&ghostCarBodies[1].pos);
        mathutil_mtxA_to_mtx(ghostCarBodies[1].mtx);
        ghostCarBodies[1].engine_speed = 5.0f * scale;
        ghostCarBodies[1].accel = 2.5f * scale;
        mathutil_mtxA_from_mtxB();
        mathutil_mtxA_translate(&pos);
        mathutil_mtxA_translate_xyz(0.0f, height, 0.0f);
        mathutil_mtxA_mult_right(&mtx);
        gxutil_load_pos_nrm_mtxA();
        objput_set_alpha(0.5f * scale);
        objput_draw_model_immediate(*ghostEntry->lod_models);
        objput_set_alpha(1.0f);
        av_material_reset_blend_override();

        if (ghostTimer == 0) {
            ghostCarBodies[1].index = -2;
            if (ghostEntry != NULL) {
                ghostCarBodies[1].kind = ghostEntry->kind;
            }
            ghostCarBodies[1].pos = pos;
            ghostCarBodies[1].flags = 0x400;
            mathutil_mtxA_from_identity();
            mathutil_mtxA_to_mtx(ghostCarBodies[1].body_mtx);
            ghostCarBodies[1].camera_slot = 0;
            ghostCarBodies[1].engine_speed = 5.0f;
            ghostCarBodies[1].accel = 2.5f;
            mathutil_mtxA_from_translate(&pos);
            mathutil_mtxA_to_mtx(ghostCarBodies[1].mtx);
            burner_set_new_burner_brightness(0.3f);
            burner_create_car_burners(&ghostCarBodies[1], ghostEntry);
            burner_set_new_burner_brightness(0.0f);
        }
        ghostTimer++;
    }
}

/* fzgx-tu: ghost_get_staff_time */

u32 ghost_get_staff_time(u32 cup, u32 index) {
    if (cup >= 6) {
        return 0;
    }
    if (index >= 6) {
        return 0;
    }
    return ((u32 *)ghost_staff_times)[(cup - 1) * 6 + index];
}

