#include "game/main_rel/car_types.h"
#include "game/light.h"
#include "game/machine_parameters.h"
#include "rel/main_rel/course_background.h"
#include "game/game_progress.h"
#include "game/save_data.h"
#include "game/scene_models.h"
#include "game/name_tables.h"
#include "game/race_result.h"
#include "game/race_state.h"
#include "game/race_select.h"
#include "rel/main_rel/load_api.h"
#include "rel/main_rel/bitmap_api.h"
#include "rel/main_rel/objput_api.h"
#include "rel/main_rel/sound_se.h"
#include "rel/main_rel/camera_view.h"
#include "dolphin/vi.h"
#include "dol/gxutil.h"
#include "dolphin/os/OSTime.h"
#include "dolphin/os/OSCache.h"
#include "dol/mathutil.h"
#include "dol/mem_util.h"
#include "msl/string.h"
#include "msl/stdio.h"
#include "dolphin/os/OSError.h"
#include "rel/main_rel/heap.h"
#include "types.h"
#include "version.h"
#include "ppc_intrinsics.h"
#include "dolphin/types.h"
#include "font.h"
#include "psvec.h"
#include "game/pad.h"
#include "scene_id.h"
#include "rel/main_rel/grand_prix_cup.h"
#include "rel/main_rel/task_manager.h"

/* Accepted shortcut (for now): the prototypes of functions of other translation units in this file follow the
 * retail call sites of game.c. Some differ from the definition that main has in the other file:
 * s32 result where the other file returns u32 (load_is_busy, som_is_thread_running, ghost_is_staff_ghost_in_shop, game_progress_is_chapter_in_shop,
 * ghost_is_too_big_to_save), u8 replay_can_be_saved, s8 parameter of car_get_port_data (each call sign-extends the argument), int parameter of
 * car_get_progress, GXColor * parameter of fade_set_color and font_set_color, char * result of car_get_tex_file_name, typed parameters of
 * event_set, alloc_from_heap, sels_init_mini_stage, sels_exit_mini_stage, av_load_init_archive_textures and ADXT_Create. */
typedef struct GameCar GameCar;

/* _prologue */

/* _prologue */
/* GameEntry: see GameEntry */

#include "game/vec3.h"














/* game_update_replay_quit_confirm */

/* game_update_replay_quit_confirm */


/* game_update_replay_quit_confirm */

/* game_save_race_result */

/* game_save_race_result */

/* game_save_race_result */


/* game_save_race_result */

/* game_save_race_result */
/* GameCar: see the unit type at the end */

/* game_update_finish_wait */

/* game_calc_pilot_points */



/* game_record_racer_result */

/* game_record_racer_result */

/* game_update_menu */
/* GameEntry: see GameEntry */





/* car_status_check */
struct CarStatusProgress {
    u8 pad_0[0x1E0];
    u8 total_min;
    u8 total_sec;
    u16 total_ms;
    u32 race_frames;
};

/* car_status_check */
struct CarStatusBody {
    u32 flags;
    s16 index;
    s16 kind;
    f32 mass;
    f32 grip_limit;
    f32 grip_factor;
    f32 steer_torque;
    u8 pad_18[0x14];
    f32 slip_scale;
    u8 pad_30[0x1F0];
    f32 accel_power;
    u8 pad_224[0x8];
    f32 top_speed_factor;
    u8 pad_230[0x244];
    s8 port;
    u8 pad_475[0x27];
    struct CarStatusProgress *progress;
};

/* game_init_stage */
/* game_init_stage */


/* game_init_stage */

/* game_init_cars */

/* game_init_cars */

/* game_init_cars */
typedef struct GameEntry {
    u16 index;
    s16 car;
    u32 lod_mask;
    u8 color;
    u8 pad_9[0x3];
    u32 flags;
    u8 pad_10[0x10];
} GameEntry;

/* game_update_course_records */
/* game_update_course_records */

/* game_update_retired_racer */
/* GameEntry: see GameEntry */


/* game_update_retired_racer */

/* game_check_racer_retired */

/* game_check_racer_retired */

/* game_record_racer_lap */

/* game_record_racer_lap */

/* game_update_racer */


/* game_update_racer */


/* game_update_racer */
typedef struct {
    f32 mass;
    f32 lateral_force;
    f32 angular_momentum_y;
    f32 speed;
    f32 engine_speed;
    f32 local_momentum_y;
    u8 flags;
    u8 engine_wave_index;
} RacerStatus;

/* game_control_racer */
/* GameEntry: see GameEntry */


/* game_control_racer */

/* game_control_racer */


/* start_countdown */

/* game_pick_rival_cars */
/* GameEntry: see GameEntry */



/* sound_init */

/* game_init */

/* game_course_intro_exit */
/* GameEntry: see GameEntry */




/* game_customize_init */
typedef struct GameLinkSlot {
    u8 data[0x1C];
} GameLinkSlot;

/* game_customize_init */
typedef struct GameCarData {
    u8 data[0xA20];
} GameCarData;

/* game_customize_init */
typedef struct GameLink {
    u32 port_word;
    u8 *robs;
    u8 *partner_robs;
    struct GameCar *cars;
    GameCarData *custom_cars;
    s16 lod;
    s16 first_color;
    u32 rob_lod_mask;
    GameLinkSlot *player_states;
    u8 *car_views;
    u8 *rob_views;
    s32 rob_level;
    s32 disp_level;
    u32 rob_color_mask;
    u32 tracked;
    u8 pad_38[0x28];
    u32 unread_one_word;
    u8 pad_64[0x4];
} GameLink;

/* game_customize_init */
typedef struct GameRecord {
    u8 pad_0[0x2];
    s16 car;
    u8 pad_4[0x4];
    u8 color_bit;
    u8 pad_9[0x17];
} GameRecord;


/* game_customize_init */
typedef enum { GAME_SHIFT_SINGLE = 0, GAME_SHIFT_MULTI = 4 } GameShift;

/* game_customize_exit */
typedef struct {
    u8 pad_0[0x8];
    void *obj;
} GameCarLod;

/* game_customize_exit */
/* GameCar: see struct GameCar */

/* game_course_view_exit */
/* GameEntry: see GameEntry */




/* game_race_start_exit */

/* game_race_exit */
/* GameEntry: see GameEntry */

/* game_fail_result_exit */
/* GameEntry: see GameEntry */


/* game_over_main */
typedef struct {
    f32 x, y, z;
} GameVec;

/* game_pilotpoint_main */
/* GameEntry: see GameEntry */

/* game_set_rival_cars */
/* GameEntry: see GameEntry */


/* game_calc_standings */
typedef struct {
    u32 name;
    u16 total_points;
    u8 pad_6[2];
    u8 rank;
    u8 pad_9[0x7A];
    u8 prev_rank;
    u8 pad_84[0x1A];
    u16 win_count;
} StandingsPlayer;

/* game_calc_standings */
typedef struct {
    u8 pad_0[5];
    u8 mode;
    u8 pad_6[2];
    u8 player_count;
    u8 racer_count;
    u8 pad_A[4];
    u8 rank_order[0x99];
    u8 race_index;
    u8 pad_A8[0x2C];
    StandingsPlayer players[30];
    u8 standings[0x20];
    u8 pad_13B4[0xC4];
    u16 vs_win_counts[4];
    u32 vs_points[0xC];
} StandingsRaceState;

/* game_draw_menu_widget_confirm */
/* GameEntry: see GameEntry */








/* game_update_menu_widget */
typedef struct {
    u8 state;
    u8 answer;
    u8 last_answer;
    u8 flags;
    char *text;
    f32 open;
    f32 z;
    f32 x;
    f32 y;
    f32 width;
    f32 height;
    u32 state1_size_skip;
    u8 pad_24[4];
    GXColor yes_color;
    GXColor no_color;
} GameMenuWidget;

extern void ADXT_Pause(void *, s32);
extern void ADXT_Stop(void *);
struct ARQRequest;
extern void ARQPostRequest(struct ARQRequest *request, u32 owner, u32 type, u32 priority, uintptr_t source, uintptr_t dest, u32 length, void (*callback)(u32));
extern u32 GXGetTexBufferSize(u16 width, u16 height, u32 format, u8 mipmap, u8 max_lod);
extern s16 camera_get_game_view_car(u32 index);
extern s32 camera_is_free_active(void);
extern u32 camera_get_current_view_kind(void);
extern void camera_set_wide_pers_level(u8);
extern void free_camera_update(void);
extern u32 live_camera_get_table_duration(void);
extern void starter_init(void);
extern void Starter(void *countdown, f32 unused_value);
extern void StarterDisp(void);
extern void starter_exit(void);
extern void get_line_update(void *);
extern void mode_set_draw_before_exit(s32);
extern void check_reset(void);
extern void Check(void);
extern void CheckDisp(void);
extern void archive_change_dir(void *path);
extern u32 archive_set_saved_heap(u32);
extern u32 archive_take_saved_heap(void);
extern void sels_init_machine_config(GameLink *, TaskManager *, TaskManager *, s32 *, s32 *, s32 *);
#ifdef __MWERKS__
extern s16 sels_update_machine_config(GameLink *, TaskManager *, TaskManager *, void *, void *, void *, s32);
#else
extern s32 sels_update_machine_config(GameLink *, TaskManager *, TaskManager *, void *, void *, void *, s32);
#endif
extern void sels_exit_machine_config(void *, TaskManager *, TaskManager *, void *, void *, void *);
extern void sels_set_part_color_set(s16, s16);
extern void sels_update_player_wait(GameLinkSlot *);
extern void sels_clear_player_state(GameLinkSlot *);
extern s16 sels_get_stock_car(s16);
extern s16 sels_get_car_chara_id(s16);
extern char *sels_get_rob_arc_path(s32, s32);
extern s16 sels_get_cup_course(s16 row, s16 index);
extern void sels_find_cup_course(s16 value, s16 *row, s16 *column);
extern void sels_set_machine_records(void *);
extern void sels_clear_screen_times(void);
extern void sels_init_mini_stage(TaskManager *manager, s32 *result, s32 priority, u8 *course);
extern void sels_exit_mini_stage(TaskManager *manager, s32 *task);
extern void sels_update_mini_stage(void);
extern void sels_update_course_music(u16 course);
extern s32 som_is_thread_running(void);
extern void result_init(void);
extern void GameResultCtrl(void);
extern void result_list_reset_scroll(void);
extern char *parts_get_name(s16 part, char *out, s16 language);
extern void parts_copy_from_record(GameEntry *, MachineRecord *);
extern void rep_memcard_init(TaskManager *);
extern void rep_memcard_exit(void);
extern s32 rep_memcard_is_busy(void);
extern void rep_memcard_set_next_state(s32);
extern void ranking_alloc(void);
extern void ranking_free(void);
extern s32 ranking_load_course(s32);
extern void ranking_set_has_new_record(u32);
extern void ranking_set_new_record_index(u32);
extern void force_effect_set_car_state(s32, RacerStatus *);
extern void force_effect_reset(s32);
extern void force_effect_update(s32);
extern void bitmap_cache_open_in_heap(s32, s32, s32);
extern void bitmap_cache_close(int);
extern char *bg_win_translate_string(char *name);
extern void GameResultDisp(void);
extern void game_result_hide_messages(s32 index);
extern void game_result_reset(void);
extern void game_result_show_leader_gap(s32 index, u32 value, void *manager);
extern void game_result_set_lap_leader(s32 index, u32 value);
extern void game_result_request_second_gap(TaskManager *manager);
extern void game_result_show_second_gap(void);
extern void game_result_show_boost(s32 index, TaskManager *manager);
extern void game_result_show_final_lap(s32 index, void *manager);
extern void game_result_show_lap_time(s32 index, u32 lap_time, u8 laps_done, TaskManager *manager);
extern void game_result_show_time_extension(s32, TaskManager *);
extern void car_phys_apply_balance(void *, f32);
extern void car_phys_set_params(CarBody*,MachineParameterRecord*);
extern void pad_update(void);
extern u8 pad_get_controller_kind(u32);
extern void timer_set_main_done(void);
extern void timer_set_main_events_done(void);
extern void event_set_free_func(u32 task, void *func);
extern void event_set_current_func(void (*func)(void));
extern void *event_finish_current(void);
extern void event_exec(void);
extern void event_exit(void);
extern u32 alloc_get_system_heap(void);
extern u32 alloc_recreate_main_heap(void);
extern void load_update(void);
extern s32 load_is_busy(void);
extern void load_cancel_all(void);
extern void load_queue_reset_aram_cursor(void);
extern u32 load_queue_set_aram_cursor(u32);
extern u32 load_queue_call(void *, volatile void *); /* fzgx-allow: S2 the handle slots, see game_save_aram_cursors */
extern u32 load_get_aram_cursor(void);
extern void load_set_lock_new_slots(u32);
extern void load_free_unlocked_slots(void);
extern void load_free_all_slots(void);
extern void load_mode_bitmaps(s16 index);
extern void bitmap_preload(s32);
extern void bitmap_load_to_heap(s32 index, s32 heap_id);
extern void bitmap_free_keep_heap(int index);
extern void bitmap_free_all_in_heap(int);
extern void bitmap_destroy_heap(s32);
extern s32 bitmap_is_loaded(s32);
extern u16 bitmap_get_image_height(u32);
extern void font_set_color(GXColor value);
extern void fade_set_color(GXColor value);
extern void fade_clear_active(void);
extern void sprite_reset_objects(void);
extern void sprite_draw_nine_slice_tiled(void *, u32, u32, u32, u32);
extern s8 camera_set_type(s8 type, u32 car_index);
extern void DrawOrdSys(void);
extern void objput_draw_model_with_func(void (*callback)(void), void *obj, void *callback_arg0, void *callback_arg1);
extern void objput_set_alpha(f32);
extern void objput_load_or_clear_tex_mtxs(s32);
extern void objput_set_tex_mtx(s32 index, void *mtx);
extern void camera_reset_all_views(void);
extern void effect_init(void);
extern void Effect(void);
extern void effect_exit(void);
extern void EffectDisp(void);
extern void EffectDispBefore(void);
extern void EffectDispAfter(void);
extern void effect_reset(void);
extern void camera_reset_viewport(u32);
extern void camera_manager_destroy(void);
extern void camera_change_view_car(void);
extern void screen_effect_set_image(u8, u8, void *);
#ifdef __MWERKS__
extern u32 ScrefcSetMode(s32, const void *, s32);
#else
extern u8 ScrefcSetMode(s32, const void *, s32);
#endif
extern void screen_effect_free_all(void);
extern void stage_reset(void);
extern void StageCalc(void);
extern void StageDisp(void);
extern void stage_unload(void);
extern void stage_load(u32 course);
extern void stage_preload(u32, int);
extern u32 light_calc_buf_size(u16 maxLights, u16 maxSpecs, u16 maxSets);
extern void light_init_buf(void *);
extern void LightMain(u8 *buf);
extern void FogMain(void);
extern void FogOff(void);
extern char *car_get_file_name(s16 car_type, char *name, s32 initialize);
extern char *car_get_tex_file_name(s16 car_type, char *name, u8 suffix, s32 initialize);
extern void car_preload_crash_models(void);
extern void car_init_load_entry(u8, GameEntry *);
extern void car_init_common_textures(void *);
extern void car_set_color(struct GameCar *, s16, s16);
extern void car_set_color_by_mask(struct GameCar *, u8, u8);
extern u32 car_get_load_lod_mask(s32);
extern void car_set_calc_callback(CarHook hook);
extern void car_set_all_start_hold(void);
extern void car_clear_all_start_hold(void);
extern void car_get_port_cars(s8 *);
extern void car_set_port_and_camera_slot(s8, s8, s8);
extern void car_init_models(void *update_manager, void *draw_manager, void *input, u32 count, u32 load_mode);
extern void *car_get_machine_parameters(s16, s16, void *);
extern CarBody *car_init_bodies(TaskManager *, TaskManager *, GameEntry *, u32);
extern void car_create_update_event(void *, TaskManager *, void *);
extern f32 car_calc_screen_size(void *, s16, u8, f32);
extern u8 car_get_port_cpu_car_index(s16);
extern void car_exit(void);
extern void car_set_grid_race_state(RaceState *);
extern void car_place_on_start_grid(void);
extern void car_place_on_start_grid_at_speed(f32);
extern void car_reset_cpu_drivers(void);
extern s32 car_get_own_player_index(void);
extern CarBody *car_get_body(s32);
extern void *car_get_progress(int index);
extern s8 car_get_count(void);
#if VERSION == VERSION_JPN
extern u8 car_get_player_count(void);
extern void camera_set_forced_view_count(u8 value);
#endif
extern u8 car_get_rank(s32);
extern struct GameCar *car_get_data(s8 index);
extern struct GameCar *car_get_port_data(s32);
extern void car_reset_flash_timers(void);
extern u32 car_get_time_extension_gate_count(s32);
extern u32 car_get_kind_flags(s16);
extern int car_is_available_as_rival(s16);
extern s16 car_count_available_as_rival(void);
extern void car_set_cpu_control(CarBody *);
extern void car_set_all_cpu_control(void);
extern void car_restore_all_player_control(void);
extern s32 car_is_debug_enabled(void);
extern void car_set_debug_enabled(u8);
extern void car_measure_lod_draw_times(void);
extern void SetAllCarLOD(void);
extern void burner_init(void);
extern void Burner(void);
extern void burner_exit(void);
extern void BurnerDisp(void);
extern void burner_reset_all(void);
extern void background_start(void);
extern void BackGroundCalc(void);
extern void background_call_view_hook(void);
extern void BackGroundDisp(void);
extern void background_preload(int, int);
extern void sound_scene_begin(void);
extern void sound_update_race(void);
extern void sound_scene_end(void);
extern void sound_stop_race_sounds(void);
extern void sound_enable_car_sounds(void);
extern void sound_reset_race(void);
extern void sound_bgm_play(void *h, u8 track);
extern void sound_play_course_bgm(u8);
extern void sound_prepare_final_lap_bgm(u8);
extern void sound_se_play_always(u32 sound_id);
extern void sound_send_track_command(int track, u32 command, int command_value);
extern void sound_send_system_command(int bank, u32 command, int command_value);
extern void sound_countdown_play(s32);
extern void set_perspective(f32 fovy, f32 aspect, f32 near, f32 far);
extern void get_perspective(f32 *a, f32 *b, f32 *c, f32 *d);
extern void driver_set_color_for_car(struct GameCar *, s32);
extern void debug_text_clear(void);
extern void debug_print_enable(void);
extern void debug_print_disable(void);
extern int memcard_is_card_inserted(int);
extern void enemy_ctrl_init(void *);
extern void EnemyTotalControlMain(void *cars);
extern void enemy_ctrl_free(void);
extern void enemy_ctrl_set_enabled(u8);
extern void hud_draw_screen(void);
extern void hud_draw_view(void);
extern void hud_start_lap_list_scroll(u8 value);
extern void hud_init(void);
extern void hud_hide_all(void);
extern void hud_set_lap_time(u32, u32);
extern void hud_set_best_lap_time(u32 view, u32 time);
extern void face_create_heap(void);
extern void face_destroy_heap(void);
extern void face_init(void);
extern void face_preload(void *);
extern void face_load_all(void);
extern void face_free_all(void);
extern void Face(void);
extern void FaceDisp(void);
extern u32 face_get_heap(void);
extern void reset_exec(void);
extern void reset_force(void);
extern void fix_camera_set_pose(GameVec *, GameVec *, GameVec *);
extern void phys_init(void);
extern void phys_free(void);
extern void phys_restart(void);
extern void PhysObjDisp(void);
extern void PhysObjPostDisp(void);
extern void PhysObjCalc(void);
extern void PhysShadowPreRend(void);
extern void ghost_load(TaskManager *a, TaskManager *b, u8 race_type, u8 course);
extern void ghost_free(void);
extern void ghost_setup_race(s32);
extern void ghost_set_run_failed(s32);
extern void ghost_request_state(int mode);
extern s32 ghost_is_loading(void);
extern s32 ghost_is_saving(void);
extern s32 ghost_get_staff_result(void);
extern void ghost_add_staff_ghost_to_shop(s32 course);
extern void ghost_set_staff_ghost_beaten(s32);
extern s32 ghost_is_staff_ghost_beaten(s32);
extern s32 ghost_is_too_big_to_save(void);
extern u32 ghost_is_staff_ghost_earned(s32, u32);
extern void ghost_reset_story_start_timer(void);
extern void StoryGhostStartDisp(void);
#ifdef __MWERKS__
extern void replay_alloc(u8 humans, u8 *ports);
#else
extern void replay_alloc(void);
#define replay_alloc(humans, ports) (replay_alloc)()
#endif
extern void replay_free(void);
extern void replay_set_mode(s32);
extern void replay_start(void);
extern void replay_pause(void);
extern void replay_resume(void);
extern s32 replay_is_playing(void);
extern s32 replay_is_recording(void);
extern void replay_init_recording(void);
extern void ReplayInfoEncode(void *state);
extern void replay_add_goal_events(void);
extern void replay_init_playback(void);
extern void ReplayInfoDecode(void *state);
extern void replay_pack(void);
extern u32 replay_get_frame(void);
extern u32 replay_get_total_frames(void);
extern u8 replay_can_be_saved(void);
extern void RumbleInit(void);
extern void RumbleMain(void);
extern void RumbleEnd(void);
extern void RumbleSetUnlessRetired(int port, void *kind, void *frames);
extern void RumbleStopAll(void);
extern void GameCalcLight(void *);
extern void CarCalcLight(void *);
extern s32 game_progress_is_car_owned_or_in_shop(s16);
extern void game_progress_add_car_to_shop(s16 value);
extern int game_progress_is_part_in_shop(s16);
extern void game_progress_add_part_to_shop(s16 part);
extern int game_progress_is_course_in_shop(u8);
extern void game_progress_add_course_to_shop(u32 value);
extern void game_progress_add_music_to_shop(s32 value);
extern u8 game_progress_is_music_in_shop(s32 music);
extern u32 game_progress_get_tickets(void);
extern void game_progress_set_tickets(u32 value);
extern s32 game_progress_is_chapter_in_shop(u8 chapter);
extern void game_progress_add_chapter_to_shop(u8 chapter);
extern void game_progress_set_chapter_new(u8 param);
extern void game_progress_set_gp_race_finished(u8, u8, u8, u8);
extern void game_progress_unlock_master_class(void);
extern u32 game_progress_is_master_class_unlocked(void);
extern void game_progress_unlock_diamond_cup(void);
extern u32 game_progress_is_diamond_cup_unlocked(void);
extern void game_progress_set_cup_won(u8, u8);
extern int game_progress_is_cup_won(u8, u8);
extern void game_progress_unlock_ending_movie(s32);
extern void emb_projection_reset_view_counts(void);
extern void av_file_change_dir(const char *path);
extern void mmu_set_write_protect(uintptr_t, u32, u32);
extern u32 OSCreateSubHeap(void *start, void *end);
extern s32 ADXT_IsReadyPlayStart(void *);
extern struct ADXTHandle *ADXT_Create(s32, void *, s32);
extern void SndSendControlChange(int bank, int part, u32 command, int setting);
extern void screen_fade_set_alpha(f32);
extern void mathutil_mtxA_rigid_inv_tf_origin(void *);
extern void mathutil_vec_to_pitch_yaw(void *, s16 *, s16 *);
extern void av_load_init_archive_textures(void *, void *);
extern void av_material_set_specular_attn(u32);
extern s32 ghost_is_staff_ghost_in_shop(s32 course);
extern u8 live_camera_bgm_reset_request;
#include "game/sound_streams.h"
#include "game/sound_slot.h"
extern u32 sound_pending_flags;
extern u8 sound_race_bgm_pending;
extern u8 sound_fail_bgm_pending;
extern u8 sound_streams_disabled;
extern u8 sels_music_0_on;
extern u8 sels_music_1_on;
/* volatile: the handles are written by callbacks queued through load_queue_call and run by load_update. */
extern volatile u32 game_save_aram_cursors[8]; /* fzgx-allow: S2 written by callbacks */
extern u8 result_mode;
#include "game/mode.h"



#include "game/story_progress.h"
extern u32 bitmap_chara_by_chara_id[44];
extern LightPair light_scene_pair_course_05_21;
extern const u32 game_chapter_first_sub_heap_extra[];

extern const u32 game_chapter_race_heap_extra[];
extern const u8 game_race_points_by_place[32];
extern const u16 game_pilot_points_by_place[];
extern const u16 game_pilot_points_by_place_small_race[];
extern const u16 game_pilot_points_by_destroy_count[];
extern const u16 ranking_vs_points[];
extern const u16 ranking_gp_prize_tickets[4][5][6];
extern const u16 game_class_machine_stocks[];
extern const u16 ranking_gp_prize_parts[4][5][2];
extern const u16 ranking_special_parts[4];
extern const u16 ranking_prize_parts[6][3];
extern f32 mathutil_sin(s32 angle);
extern s32 mathutil_atan2(f32, f32);
#include "dol/boot_picture.h"
extern u32 game_rand_seed;
/* The current heap handle of the DOL's allocator (a locked copy of the SDK's OSAlloc.c: OSInitAlloc = OSInitAlloc sets it
   to -1, OSSetCurrentHeap = OSSetCurrentHeap). The SDK declares its __OSCurrHeap with the same qualifier. Every real use is
   the load `lis; addi; lwz 0(rX)`. */
/* REVIEW NOTE: retail loads the current heap handle at 21 places in this file, each after a loading step, and never uses
   the value. The handle is volatile, so each load stands for a real expression in the source: most likely a heap report
   that the release build compiled out. The reads are retail's; only this function and its name are inferred. */
static inline void game_heap_report(u32 heap) { }
#include "game/game_main.h"

#include "game/scene_work.h"
#include "mathutil_data.h"
extern void mathutil_mtxA_rotate_x(s32 angle);
extern void mathutil_mtxA_rotate_y(s32 angle);
extern void mathutil_mtxA_rotate_z(s32 angle);
void dummy_count_up(u32 *frame_count);
void game_color_approach(u8 *value, const u8 *target, int step);
uintptr_t replay_exit_gap(void);
s32 game_update_replay_quit_confirm(void);
void game_award_gp_prizes(void);
void disp_fail_record(void);
void game_format_prize_message(TicketMessage *msg);
void disp_ticket_message(TicketMessage *box);
void ticket_control(TicketMessage *obj);
void game_save_race_result(s32 finished);
s32 game_update_finish_wait(void);
void to_gameover_event(void);
void game_init_race_standings(void);
void game_calc_pilot_points(GamePlayer *player, CarBody *racer);
void game_record_racer_result(CarBody *racer);
s32 game_open_menu(u32 flags, u8 kind);
s32 game_update_menu_input(void);
void game_menu_disp(void);
void game_update_menu(void);
void car_status_check(struct CarStatusBody *car);
void game_init_stage(void);
void game_request_exit(void);
void setting_gap(void);
void next_stage_gap(void);
void GameRestart_gap(s32 is_replay);
void game_init_cars(void);
void game_update_course_records(u32 race_index);
void game_open_result_menu(void);
void game_update_retired_racer(CarBody *racer, s32 port);
int game_check_racer_retired(CarBody* obj);
void game_record_racer_lap(CarBody *racer, u32 port);
void game_update_racer(CarBody *racer);
void game_control_racer(CarBody *r);
int game_check_race_end(RaceState *race);
void game_update_pause_menu(void);
void start_countdown(u16 *timer);
void game_pick_rival_cars(s8 *arr, s8 start, s8 total, s32 from_select);
void game_preload_car_archives(void);
void sound_init(SoundStreams *obj);
void game_update_sound(void);
void game_free_sound(void* context, int reason);
void game_free_sound_noop(void);
void time_count_dec(u32* count);
void game_init_race_objects(void);
void game_reset_race(void);
void game_setup_race_start(void);
void game_init(void);
void game_set_machine_record(u8 index, void *record);
MachineRecord *game_get_machine_records_ptr(void);
void game_clear_machine_records(void);
void game_mode_main(void);
void game_mode_draw(void);
void game_exit(void);
void game_course_intro_init(void);
void game_course_intro_main(void);
void game_course_intro_exit(void);
void game_customize_init(void);
void game_customize_main(void);
void game_customize_exit(void);
void game_course_view_init(void);
void game_course_view_main(void);
void game_course_view_exit(void);
void game_race_start_init(void);
void game_race_start_main(void);
void game_race_start_exit(void);
void game_race_init(void);
void game_race_main(void);
void game_race_exit(void);
void game_race_result_init(void);
void game_race_result_main(void);
void game_race_result_exit(void);
void game_fail_result_init(void);
void game_fail_result_main(void);
void game_fail_result_exit(void);
void game_over_init(void);
void game_over_main(void);
void game_over_exit(void);
void game_pilotpoint_init(void);
void game_pilotpoint_main(void);
void game_pilotpoint_exit(void);
void game_ticket_init(void);
void game_ticket_main(void);
void game_ticket_exit(void);
void game_set_rival_cars(u8 count, u8 *cars, u8 *colors, u32 *load_flags);
void game_set_player_cars(u8 count, u8 *cars, u8 *colors, u32 *load_flags);
void game_set_player_entrants(u8 count, MachineEntrant *src);
void game_init_race_state(RaceState *setup, u8 lap_count, u8 time_limit_laps, u8 course_or_cup, u8 next_game_mode, u8 racers, u32 flags);
void game_set_demo_player_car_count(u8 value);
void game_get_race_state(RaceState *out);
void game_set_race_mode(u8 value);
s32 game_is_paused(void);
void game_request_start(void (*setup)(RaceState *), u8 hosted);
void game_set_exit_callback(void (*callback)(RaceState *gs));
int game_run_frame(void);
s16 game_get_submode(void);
CarProgress *game_get_goal_record(u8 index, f32 *max_speed, u8 *destroy_count);
u8 game_get_lap_count(void);
u32 game_get_race_mode(void);
s32 game_is_paused2(void);
u32 game_is_pause_flag_set(void);
s32 game_get_machine_stock(void);
u8 game_get_course_id(void);
u8 game_get_racer_car(u8 index);
u8 game_get_racer_color(u8 index);
u8 game_get_racer_balance(u8 index);
void game_calc_standings(void);
s32 game_get_player_at_rank(u8 index);
void game_set_time_limits(s32 start_seconds, s32 lap_seconds, s32 gate1_seconds, s32 gate2_seconds, s32 gate3_seconds, u8 decrease_seconds);
void game_preload_racer_car_archives(void);
void game_preload_customize_files(void);
void game_wait_for_loads(void);
void game_save_aram_cursor(u32* self);
u32 game_get_submode_timer(void);
u32 game_get_surviving_racer_count(void);
void game_set_target_time(u32 value);
void game_set_booster_point_params(u8 value, u32 input);
void game_set_pilot_point_rate_level(u8 value);
void game_set_max_speed_point_min(u16 value);
u32 game_get_player_count(void);
s32 game_is_sound_enabled(void);
void game_request_immediate_exit(void);
u32 game_get_race_heap(void);
void game_reset_arrow_timers(void);
void yajirushi_disp(f32 unused_value);
void game_set_pause_flag(u32 paused);
s32 game_get_countdown_timer(void);
u32 game_is_replay_enabled(void);
u8 game_is_initialized(void);
u32 game_is_rolling_start(void);
u32 game_are_effects_disabled(void);
void game_set_car_effects_enabled(s32 enabled);
u32 game_are_car_effects_disabled(void);
void game_set_start_flags(s32 value);
void game_clear_start_flags(u32 mask);
void game_reset_standings(void);
void game_start_prize_message(TaskManager *calc_manager, TaskManager *disp_manager);
void game_start_prize_message_in_game(void);
int game_is_diamond_cup_earned(void);
int game_is_master_class_earned(void);
s32 game_get_venue_bitmap_id(u32 index);
int game_is_a_pressed(void);
int game_is_start_pressed(void);
void game_draw_menu_widget_confirm(GameMenuWidget *obj);
void game_init_menu_widget(GameMenuWidget *obj);
void game_update_menu_widget(GameMenuWidget *obj);
void GameMenuWidgetDisp(GameMenuWidget *obj);
u8 *game_get_mission_display_state_ptr(void);
s32 game_get_rival_car_index(void);
s32 game_is_menu_open(void);
void game_reset_capture_count(void);
void game_capture(void);
void game_store_capture(void);
void game_start_capture(u32 frames);
u8 game_get_capture_count(void);
u32 game_get_capture_aram_addr(void);
u32 game_get_submode_frames(void);
int game_is_restart_pending(void);
void *scene_models_alloc(u32 size);
void scene_models_load_common(void);
void scene_models_preload_effects(void);
void scene_models_load_effects(void);
void scene_models_free_effects(void);
void scene_models_preload(u32 index);
void scene_models_preload_named(u32 index, char *name);
void scene_models_load(u32 index);
void scene_models_load_named(u32 index, char *name);
void scene_models_free(u32 index);

struct GameCar {
    u8 pad_0[0x324];
    s32 archive_id;
    s8 kind;
    u8 pad_329[0x7];
    GameCarLod lods[6]; /* 0xC each, the object pointer is the last word (0x338 + k * 0xC) */
    u8 pad_378[4];
    void *tex[4];
    u8 pad_38C[4];
    u32 flags;
    u8 pad_394[0xC];
    void *parts;
    u8 pad_3A4[0x14];
    s16 cv;
    u8 pad_3BA[0x6];
    /* Some member needs 8-byte alignment: the known members end at 0x43C of 0x440, and the Japanese executable pads the
       array game_customize_car_models to an 8-byte boundary. Which member it is is not known. */
    u64 pad_3C0[0x10];
};

/* Objects of other translation units that this file reads. */
// pad_any_buttons: .bss size 0x18, 2 refs from game.c
// hud_flags: .data size 0x10, referenced by 26 functions, shape {'object': 9}
#include "game/replay_state.h"
extern u32 rumble_event_id;
#include "game/pad_state.h"
extern u32 hud_flags[4];

extern u8 game_first_title_demo;

/* TU A .rodata starts with this constant (BD8). game_update_replay_quit_confirm and game_race_main copy it. */
static const GXColor game_replay_fade_color = {0xFF, 0xFF, 0xFF, 0x00};

/* TU A .data (5730..6640): file-scope objects in retail order. String literals of the functions follow them. */
char *game_replay_event_names[8] = {
    "OVERTAKE", "JUMP", "ENEMYHIT", "WALLHIT", "SIDEBYSIDE", "START", "GOAL", "LAP",
};
char *game_link_state_names[45] = {
    "NON", "MASTER RECV", "MASTER SEND", "SLAVE SEND", "SLAVE RECV",
    "INIT", "TEST", "TESTEND", "SETUP", "SETUP_DONE",
    "SETUP_COUNTER", "SETUP_CNT_DONE", "UNLINK", "COIN", "ENTRY_WAIT",
    "CHALLENGER", "CHALLENGER_OK", "ENTRY", "ENTRY_OK", "SINGLECHECK",
    "SINGLECHECK_OK", "COURSE", "COURSE_OK", "COURSE_DATA", "COURSE_DATA_OK",
    "MACHINE", "MACHINE_OK", "CONFIG", "CONFIG_OK", "COUNTERADJUST",
    "LINKWAIT", "LINKWAITOK", "LINKSEL", "LINKDELIVERYSTART", "LINKDELIVERY",
    "LINKDELIVERYOK", "LINKSELOK", "COURSEVIEW", "COURSEVIEW_OK", "LINKREQ",
    "LINKSTANDBY", "LINKOK", "LINK", "PAUSE", "ERROR",
};
typedef struct GameMode {
    void (*init)(void);
    void (*update)(void);
    void (*exit)(void);
    char *name;
} GameMode;

GameMode game_submode_table[11] = {
    {NULL, NULL, NULL, NULL},
    {game_course_intro_init, game_course_intro_main, game_course_intro_exit, "course_intro"},
    {game_customize_init, game_customize_main, game_customize_exit, "customize"},
    {game_course_view_init, game_course_view_main, game_course_view_exit, "course_view"},
    {game_race_start_init, game_race_start_main, game_race_start_exit, "race_start"},
    {game_race_init, game_race_main, game_race_exit, "race"},
    {game_race_result_init, game_race_result_main, game_race_result_exit, "race_result"},
    {game_fail_result_init, game_fail_result_main, game_fail_result_exit, "fail_result"},
    {game_pilotpoint_init, game_pilotpoint_main, game_pilotpoint_exit, "pilotpoint"},
    {game_over_init, game_over_main, game_over_exit, "over"},
    {game_ticket_init, game_ticket_main, game_ticket_exit, "ticket"},
};
f32 game_menu_x = 320.0f;
f32 game_menu_y = 160.0f;
f32 game_confirm_box_x = 320.0f;
f32 game_confirm_box_y = 280.0f;
u8 game_race_mode = 1;
s32 game_start_flags_keep_mask = -1;
u8 game_standings_reset_enabled = 1;
s16 game_previous_submode = -1;
s32 game_face_event = -1;
s32 game_face_disp_events[2] = {-1, -1};
#if VERSION == VERSION_JPN
char *game_fail_record_messages[6] = {
    "This race replay and\nghost is not save.",
    "This race replay\nis not save.",
    "This race ghost\nis not save.",
    "This race replay and\nghost is not save.",
    "This race replay\nis not save.",
    "This race ghost\nis not save.",
};
char *game_msg_new_part = "Purchase of the\n/bc00ffff/%s/bcffffff/\nwhich is the new part was attained.\nIt can purchase at a shop.";
char *game_msg_new_car = "Purchase of the\n/bc00ffff/%s/bcffffff/\nwhich is the new car was attained.\nIt can purchase at a shop.";
char *game_msg_staff_ghost = "Purchase of the staff ghost of a\n/bc00ffff/%s/bcffffff/\nwas attained.\nIt can purchase at a shop.";
char *game_msg_arcade_course = "Purchase of the\n/bc00ffff/%s/bcffffff/\nwhich is the course of\nan arcade was attained.\nIt can purchase at a shop.";
char *game_msg_story_item = "Purchase of the\n/bc00ffff/%s/bcffffff/\nof story mode was attained.\nIt can purchase at a shop.";
char *game_msg_bgm = "Purchase of BGM\n/bc00ffff/%s/bcffffff/\nwas attained.\nIt can purchase at a shop.";
char *game_msg_tickets = "%d ticket(s)\n came to hand";
char *game_menu_item_names[14] = {
    "CONTINUE",
    "FORWARD NEXT",
    "FORWARD NEXT",
    "RETRY",
    "MISSION",
    "SETTING",
    "COURSE SELECT",
    "REPLAY",
    "REPLAY SAVE",
    "GHOST SAVE",
    "STATUS",
    "FORCE WIN",
    "RESET",
    "EXIT",
};
#else
char *game_fail_record_messages[6] = {
    "This replay and ghost\n cannot be saved.",
    "This replay cannot be saved.",
    "This ghost cannot be saved.",
    "This replay and ghost\n cannot be saved.",
    "This replay cannot be saved.",
    "This ghost cannot be saved.",
};
char *game_msg_new_part = "New parts have just arrived!\n/bc00ffff/%s/bcffffff/\nYou can purchase them in the shop.";
char *game_msg_new_car = "Machine\n/bc00ffff/%s/bcffffff/\nhas arrived.\nYou can purchase it at the shop.";
char *game_msg_staff_ghost = "/bc00ffff/%s/bcffffff/\nStaff Ghosts have arrived.\nYou can purchase them at the shop.";
char *game_msg_arcade_course = "/bc00ffff/%s/bcffffff/\narcade courses have arrived.\nYou can purchase them at the shop.";
char *game_msg_story_item = "Story\n/bc00ffff/%s/bcffffff/\nhas arrived.\nYou can purchase it at the shop.";
char *game_msg_bgm = "/bc00ffff/%s/bcffffff/\nsounds have arrived.\nYou can purchase them at the shop.";
char *game_msg_tickets = "You acquired %d Tickets.";
char *game_menu_item_names[14] = {
    "Continue",
    "Proceed to Next",
    "Proceed to Next",
    "Retry",
    "Mission Display",
    "Settings",
    "Select Course",
    "Replay",
    "Save Replay",
    "Save Ghost",
    "Status",
    "Force Win",
    "Reset",
    "Quit",
};
#endif
/* Unknown retail object: .data 5F08 = 01 00 00 00. No retail code reads it (game_open_menu only forms the end address of
   game_menu_item_names, which equals 5F08). Type assumed u8. */
u8 game_unused_u8 = 1;

/* TU A .bss (3C00..38450): the unit owns these objects (address order) */
u8 game_player_car_count = 0;
u32 game_result_input_frames = 0;
u32 game_start_flags = 0;
s32 game_race_exit_pending = 0;
u8 game_is_hosted = 0;
u8 game_start_requested = 0;
u8 game_initialized = 0;
u32 game_enemy_control_event = 0;
u32 game_enemy_draw_event = 0;
void *game_capture_buffer = 0;
u8 game_menu_port = 0;
void *game_light_buffer = 0;
/* Unknown retail object: .bss 3C28, 2 bytes. No function of this file reads it. Type assumed u16. */
u16 game_unused_u16 = 0;
s16 game_submode;
RaceState game_race_state;
s16 game_next_submode;
u16 game_view_end_timers[4];
u8 game_finished_port_mask;
s32 game_paused;
s16 game_first_finished_camera_slot;
extern TaskManager *game_ui_event_manager;
extern s8 game_menu_cursor;
GameMenuWidget game_confirm_widget;
TicketMessage game_prize_message;
u8 game_record_settings_changed;
u32 game_replay_fail_shown;
u32 game_fail_message_timer;
char *game_fail_message;
u8 game_ghost_too_big;
u32 game_ghost_fail_shown;
u8 game_racer_colors[0x20];
RaceResult game_race_result;
s16 game_next_mode;
MachineEntrant *game_racer_entrants[0x22];
MachineRecord game_machine_records[4];
extern u16 game_time_limit_frame_counter;
s32 game_view_end_timer_from_goal;
TaskManager *game_main_event_manager;
u16 *game_waited_view_end_timer;
s32 game_ended_view_count;
u32 game_last_view_end_timer;
#if VERSION == VERSION_JPN
u16 game_after_finish_frames;
#else
extern u16 game_after_finish_frames;
#endif
s32 game_step_blocks_pause_menu;
extern s32 game_exit_requested;
extern s32 game_gameover_started;
u8 game_saved_race_places[30];
u8 game_saved_destroy_counts[30];
u16 game_menu_item_mask;
u16 game_menu_disabled_mask;
u8 game_menu_kind;
s32 game_menu_choice;
s32 game_reopen_pause_menu;
s32 game_menu_confirm_shown;
f32 game_menu_open_amount;
f32 game_menu_confirm_fade;
GXColor game_menu_item_colors[0xA];
GXColor game_menu_confirm_colors[2];
f32 game_menu_width;
f32 game_menu_height;
s32 game_menu_confirm_cursor;
char *game_menu_confirm_message;
GameMenuWidget *game_menu_widget;
s32 game_menu_input_enabled;
s16 game_racer_balances[30];
u32 game_heap_free_sizes[8];
TaskManager *game_draw_event_manager;
s32 game_calc_light_event;
s32 game_calc_light_late_event;
s32 game_car_calc_light_event;
s32 game_stage_calc_event;
s32 game_background_calc_event;
s32 game_fog_event;
s32 game_stage_disp_event;
s32 game_background_disp_event;
s32 game_faces_enabled;
u32 game_race_sub_heap;
CourseRecords *game_course_records;
CourseRecords game_course_records_buffer;
s32 game_yajirushi_disp_event;
s32 game_phys_obj_disp_event;
s32 game_phys_obj_post_disp_event;
s32 game_phys_shadow_event;
s32 game_phys_obj_calc_event;
u32 game_random_seed;
s32 game_going_next_stage;
s32 game_going_to_settings;
void (*game_setup_callback)(RaceState *);
extern s32 game_restart_is_replay;
extern s32 game_start_countdown_event;
extern s32 game_starter_event;
extern s32 game_starter_disp_event;
extern s32 game_faces_active;
extern s32 game_gap_countdown_frames;
#if VERSION != VERSION_JPN
extern u8 game_restart_pending;
#endif
extern s32 game_menu_blocked;
u8 game_menu_ports[4];
GameEntry game_car_entries[30];
s8 game_racer_cars[0x20];
u32 game_racer_car_flags[30];
u8 game_demo_player_car_count;
u32 game_race_heap;
u8 game_car_player_ports[4];
s16 game_car_status_check_event;
f32 game_goal_record_max_speeds[4];
CarProgress game_goal_record_laps[4];
u8 game_goal_record_destroy_counts[4];
u32 game_new_ranking_place;
u32 game_new_best_lap;
u32 game_new_max_speed;
s32 game_result_menu_opened;
u8 game_time_over_view_mask;
u8 game_energy_out_view_mask;
u8 game_course_out_view_mask;
u8 game_retired_port_mask;
u8 game_rumble_off_port_mask;
u8 game_stopped_frames;
u8 game_goal_view_mask;
u8 game_car_goal_flags[30];
f32 game_energy_at_control;
f32 game_energy_at_update;
s32 game_countdown_started;
extern u32 game_submode_frames;
s32 game_pause_menu_open;
u8 game_mission_display_state[4];
u32 game_status_item_chosen;
s8 game_preload_car_ids[0x1E];
s16 game_count_up_event;
extern u8 game_rival_car_count;
GridSlot game_grid_slots[30];
extern s8 game_course_view_exited;
extern uintptr_t game_race_heap_block;
s32 game_stage_objects_initialized;
u32 game_time_count_counter;
u8 game_race_end_reached;
extern s32 game_submode_timer;
s32 game_immediate_exit_requested;
u32 game_main_heap;
u32 game_capture_buffer_size;
u32 game_sound_init_event;
u32 game_first_sub_heap_size;
uintptr_t game_first_sub_heap_block;
u32 game_race_heap_size;
f32 game_saved_fov;
f32 game_saved_aspect;
f32 game_saved_near;
f32 game_saved_far;
u8 game_ended;
s32 game_time_limit_set;
void (*game_replay_event_reader)(void);
void (*game_exit_callback)(RaceState *gs);
u16 game_countdown_timer;
extern u8 game_came_from_course_intro;
s32 game_mini_stage_event;
GameLink game_customize_machine_config;
GameLinkSlot game_customize_player_states[4];
u8 game_customize_robs[0x1380];
u8 game_customize_partner_robs[0x2718];
GameCar game_customize_car_models[41];
GameCarData game_customize_custom_cars[4];
u8 game_customize_car_views[0x190];
u8 game_customize_rob_views[0x190];
s32 game_machine_config_rob_events[4];
s32 game_machine_config_partner_events[8];
s32 game_machine_config_disp_event;
u8 game_saved_sound_enabled;
u8 game_course_view_waiting_for_bgm;
u32 game_story_ghost_start_event;
u32 game_race_init_cleared;
u8 game_result_input_delay_frames;
u16 game_arrow_timers[4];
u8 game_capture_count;
u32 game_capture_countdown_frames;
u32 game_capture_frame_threshold;
u8 game_capture_arq_request[0x238];

/* fzgx:begin dummy_count_up */
/* Built with -fp_contract off (TU-wide build setting, MWCC's default; SMB1's game code from the same engine builds this way). */
/* LOST CODE (docs/LOST_CODE.md): STRIPPED-FUNCTION STAND-IN, not original code. A debug print that no code calls. It
 * keeps four strings in .data and the .data pool first in the file. */
static void game_debug_scenario(s32 cup) {
    OSReport("Clear Scenario8\n");
    OSReport("Not get Scenario9 yet\n");
    OSReport("Not Cleared cup %d\n", cup);
    OSReport("get scenario 9\n");
}

void dummy_count_up(u32 *frame_count) {
    if (game_submode != 0x29 || (game_race_state.flags & 0x800)) {
        return;
    }
#if VERSION != VERSION_JPN
    if (game_race_state.mode == 2 && *frame_count != game_race_state.race_frames) {
        game_race_state.mode = 6;
    }
#endif
    *frame_count += 1;
}
/* fzgx:end dummy_count_up */

/* fzgx:begin game_color_approach */
void game_color_approach(u8 *value, const u8 *target, int step) {
    if (value[0] != target[0]) {
        if (value[0] > target[0]) {
            if (value[0] > target[0] + step) {
                value[0] -= step;
            } else {
                value[0] = target[0];
            }
        } else {
            if (value[0] < target[0] - step) {
                value[0] += step;
            } else {
                value[0] = target[0];
            }
        }
    }
    if (value[1] != target[1]) {
        if (value[1] > target[1]) {
            if (value[1] > target[1] + step) {
                value[1] -= step;
            } else {
                value[1] = target[1];
            }
        } else {
            if (value[1] < target[1] - step) {
                value[1] += step;
            } else {
                value[1] = target[1];
            }
        }
    }
    if (value[2] != target[2]) {
        if (value[2] > target[2]) {
            if (value[2] > target[2] + step) {
                value[2] -= step;
            } else {
                value[2] = target[2];
            }
        } else {
            if (value[2] < target[2] - step) {
                value[2] += step;
            } else {
                value[2] = target[2];
            }
        }
    }
    if (value[3] != target[3]) {
        if (value[3] > target[3]) {
            if (value[3] > target[3] + step) {
                value[3] -= step;
            } else {
                value[3] = target[3];
            }
        } else {
            if (value[3] < target[3] - step) {
                value[3] += step;
            } else {
                value[3] = target[3];
            }
        }
    }
}
/* fzgx:end game_color_approach */

/* fzgx:begin replay_exit_gap */
uintptr_t replay_exit_gap(void) {
    uintptr_t result = fade_is_active();
    if ((intptr_t)result == 0) {
        game_next_submode = 42;
        game_race_state.flags |= 0x1000;
        game_view_end_timers[0] = 0;
        game_finished_port_mask |= 1;
        game_paused = 0;
        game_first_finished_camera_slot = 0;
        ghost_request_state(4);
        result = (uintptr_t)event_finish_current();
    }
    return result;
}
/* fzgx:end replay_exit_gap */

/* fzgx:begin game_update_replay_quit_confirm */
TaskManager *game_ui_event_manager = 0;
s8 game_menu_cursor = 0;

s32 game_update_replay_quit_confirm(void) {
    s32 cancel;
    s32 confirm;
    s16 i;

    if (fade_is_active() != 0) {
        return 4;
    }
    if (game_confirm_widget.flags & 1) {
        if (PAD_BIT(pad_buttons[game_menu_port].repeat.buttons, 0) || PAD_BIT(pad_buttons[game_menu_port].repeat.analog, 0)) {
            game_confirm_widget.answer = 0;
        } else if (PAD_BIT(pad_buttons[game_menu_port].repeat.buttons, 1) || PAD_BIT(pad_buttons[game_menu_port].repeat.analog, 1)) {
            game_confirm_widget.answer = 1;
        } else {
            cancel = 0;
            confirm = 0;
            if (PAD_BIT(pad_buttons[game_menu_port].pressed.buttons, 9) || PAD_BIT(pad_buttons[game_menu_port].pressed.buttons, 12)) {
                cancel = 1;
            } else if (PAD_BIT(pad_buttons[game_menu_port].pressed.buttons, 8)) {
                if (game_confirm_widget.answer == 0) {
                    confirm = 1;
                } else {
                    cancel = 1;
                }
            }
            if (cancel || confirm) {
                if (cancel) {
                    game_confirm_widget.flags |= 4;
                } else if (confirm) {
                    game_confirm_widget.flags |= 2;
                    if (game_submode == 0x29) {
                        event_set_manager(game_ui_event_manager);
                        event_set("replay_exit_gap", (TaskCallback)replay_exit_gap, 0, 0xD);
                        {
                            GXColor color = game_replay_fade_color;

                            fade_set_color(color);
                        }
                        if (game_is_hosted != 0) {
                            fade_begin(0, 0x78, game_ui_event_manager);
                        } else {
                            fade_begin(0, 0x1E, game_ui_event_manager);
                        }
                        if (game_race_state.mode == 1) {
                            car_get_body(0)->camera_slot = 0;
                            for (i = 1; i < car_get_count(); i++) {
                                car_get_body(i)->camera_slot = -1;
                            }
                        }
                    }
                }
                game_race_state.race_update_paused = NULL;
                game_menu_cursor = -1;
            }
            game_update_menu_widget(&game_confirm_widget);
        }
        return 4;
    }
    return 0;
}
/* fzgx:end game_update_replay_quit_confirm */

/* fzgx:begin game_award_gp_prizes */
/* game_award_gp_prizes: block-private types (p0b) */

static inline int game_is_gp_complete(void) {
    if (game_race_state.mode != 1) {
        return 0;
    }
    if (game_race_state.race_index < 4) {
        return 0;
    }
    return 1;
}

static inline void game_record_cup_win(u8 class_id, u8 cup_index, u8 car) {
    game_progress_set_cup_won(class_id, cup_index);
    if (game_is_diamond_cup_earned()) {
        game_progress_unlock_diamond_cup();
    }
    if (class_id == 2 && game_is_master_class_earned()) {
        game_progress_unlock_master_class();
    }
    if (class_id == 3) {
        game_progress_unlock_ending_movie(car);
    }
    if (cup_index + 1 == 5 && !game_progress_is_course_in_shop(0)) {
        game_prize_message.arcade_courses[game_prize_message.arcade_count++] = 0;
    }
}

static inline void game_add_prize_parts(TicketMessage *p, s16 rank, s16 class_id, s16 cup_index) {
    s32 i;
    s32 j;
    s32 level;
    s32 count;
    s32 found;
    const u16 *entry;
    u16 id;

    level = 1;
    if (rank == 0) {
        if (class_id == 0) {
            level = 2;
        } else if (class_id == 1) {
            level = 4;
        } else {
            for (i = 0; i < 3; i++) {
                int a = game_progress_is_cup_won(2, i);
                int b = game_progress_is_cup_won(3, i);
                if (cup_index != i && !a && !b) {
                    break;
                }
            }
            if (i == 3) {
                level = 5;
            } else {
                level = 4;
            }
        }
    } else if (class_id > 0) {
        level = 2;
    }
    found = 0;
    for (count = level; count > 0; count--) {
        if (level == 2 && rank == 0 && count == level) {
            entry = ranking_prize_parts[2];
        } else {
            entry = ranking_prize_parts[count - 1];
        }
        for (j = 0; j < 3; j++) {
            id = entry[j];
            if (!game_progress_is_part_in_shop(id)) {
                found = 1;
                game_prize_message.parts[p->part_count++] = id;
                if (count != 5) {
                    break;
                }
            }
        }
        if (found) {
            break;
        }
    }
}

static inline s32 game_add_special_parts(TicketMessage *p) {
    s32 i;
    s32 found;

    found = 0;
    for (i = 0; i < 3; i++) {
        s16 v = ranking_special_parts[i];
        if (!game_progress_is_part_in_shop(v)) {
            found = 1;
            game_prize_message.parts[p->part_count++] = v;
        }
    }
    return found;
}

static inline void game_add_ax_course_prizes(void) {
    s32 i;

    for (i = 1; i < 6; i++) {
        sels_get_cup_course(6, i);
        if (!game_progress_is_course_in_shop(i)) {
            game_prize_message.arcade_courses[game_prize_message.arcade_count] = i;
            game_prize_message.arcade_count++;
        }
    }
#if VERSION == VERSION_JPN
    if (!game_progress_is_cup_won(3, 4)) {
        game_prize_message.music = 1;
    }
#else
    game_prize_message.music = 1;
#endif
}

void game_award_gp_prizes(void) {
    TicketMessage *p;
    s32 i;
    s32 count;
    s32 found;
    s32 rank;
    s32 class_id;
    s32 cup_index;
    s32 n;
    s32 id;
    s32 all;
    RaceState *g;
    const u16 (*row)[2];

    g = &game_race_state;
    if (!game_is_gp_complete()) {
        return;
    }
    found = 0;
    class_id = game_get_class();
    cup_index = game_race_state.cup - 1;
    game_calc_standings();
    rank = g->players[0].rank;
    if (rank == 0) {
        game_record_cup_win(class_id, cup_index, g->players[0].car);
        n = 2;
    } else {
        n = 1;
    }
    row = ranking_gp_prize_parts[class_id];
    p = &game_prize_message;
    for (i = 0; i < 1; i++) {
        for (count = n; count > 0; count--) {
            id = row[cup_index + i][count - 1];
            if (id == 0xFFFE) {
                found = game_add_special_parts(p);
                if (found) {
                    break;
                }
            } else if (id != 0xFFFF) {
                if (!game_progress_is_car_owned_or_in_shop(id)) {
                    u8 k = p->car_count++;
                    found = 1;
                    game_prize_message.cars[k] = id;
                    break;
                }
            }
        }
        if (found) {
            break;
        }
    }
    if (!found) {
        game_add_prize_parts(p, rank, class_id, cup_index);
    }
    if (rank == 0) {
        i = 0;
    } else if (rank == 1) {
        i = 1;
    } else if (rank == 2) {
        i = 2;
    } else if (rank < 9) {
        i = 3;
    } else if (rank < 19) {
        i = 4;
    } else {
        i = 5;
    }
    game_prize_message.tickets = ranking_gp_prize_tickets[class_id][cup_index][i];
    if (class_id == 3) {
        all = 1;
        for (i = 0; i < 4; i++) {
            if (!game_progress_is_cup_won(3, i)) {
                all = 0;
            }
        }
        if (all) {
            game_add_ax_course_prizes();
        }
    }
}
/* fzgx:end game_award_gp_prizes */

/* fzgx:begin disp_fail_record */
static void game_reset_prize_message(void) {
    mem_util_set(&game_prize_message, 0, 0xec);
    game_prize_message.x = 320;
    game_prize_message.y = 180;
    game_prize_message.page = 0;
    game_prize_message.timer = 0;
    game_prize_message.tickets = 0;
    game_prize_message.part_count = 0;
    game_prize_message.car_count = 0;
    game_prize_message.open = 0.0f;
    game_prize_message.text[0] = 0;
    game_prize_message.active = 0;
    game_prize_message.staff_ghost = 0xff;
    game_prize_message.arcade_count = 0;
    game_prize_message.chapter = 0xff;
    game_prize_message.music = 0xff;
}

void disp_fail_record(void) {
    FontDrawPacket packet;
    s32 count;
    f32 alpha;
    f32 grow;
    f32 open;
    f32 height;
    f32 width;
    f32 x;
    f32 fade;
    s32 message;

    count = 0;
    message = -1;
    if (!(game_race_state.flags & 0x800000) || (replay_can_be_saved() != 0 && game_record_settings_changed == 0)) {
        game_replay_fail_shown = 0;
    } else {
        if (game_fail_message_timer == 0) {
            count = 1;
            game_replay_fail_shown = 1;
        } else if ((s32)game_replay_fail_shown == 0 && game_fail_message_timer >= 180) {
            game_replay_fail_shown = 1;
            game_fail_message_timer = 0;
            game_fail_message = 0;
        }
        if (game_fail_message_timer == 0 && (s32)game_replay_fail_shown != 0) {
            message = 1;
        }
    }
    if (game_ghost_too_big != 0 || (game_race_state.mode == 2 && ghost_is_too_big_to_save() != 0)) {
        if (game_fail_message_timer == 0) {
            count += 1;
            game_ghost_fail_shown = 1;
        } else if ((s32)game_ghost_fail_shown == 0 && game_fail_message_timer >= 180) {
            game_ghost_fail_shown = 1;
            game_fail_message_timer = 0;
            game_fail_message = 0;
        }
        if (count == 2) {
            message = 0;
            game_fail_message = 0;
        } else if (game_fail_message_timer == 0 && (s32)game_ghost_fail_shown != 0 && message == -1) {
            message = 2;
        }
    } else {
        game_ghost_fail_shown = 0;
    }
    if ((s32)game_replay_fail_shown == 0 && (s32)game_ghost_fail_shown == 0) {
        game_fail_message_timer = 0;
        game_fail_message = 0;
        return;
    }
    if (ghost_is_saving() != 0 || rep_memcard_is_busy() != 0) {
        if (game_fail_message_timer == 0) {
            return;
        }
        if (game_fail_message_timer > 15) {
            game_fail_message_timer = 15;
        } else {
            game_fail_message_timer--;
        }
    } else if (game_submode >= 0x2A) {
        if (result_mode == 10) {
            if (game_fail_message_timer == 0) {
                message += 3;
            }
            game_fail_message_timer += game_fail_message_timer < 60;
        } else {
            game_fail_message_timer = 0;
            return;
        }
    } else {
        game_fail_message_timer = 0;
        game_fail_message = 0;
        return;
    }
    if (game_fail_message_timer < 15) {
        alpha = game_fail_message_timer / 15.0f;
    } else if (game_fail_message_timer > 165) {
        alpha = 1.0f - (game_fail_message_timer - 165) / 15.0f;
    } else {
        alpha = 1.0f;
    }
    grow = 10.0f * alpha;
    if (grow > 1.0f) {
        grow = 1.0f;
    }
    open = 1.25f * (alpha - 0.1f);
    if (open < 0.0f) {
        open = 0.0f;
    }
    fade = 10.0f * (alpha - 0.9f);
    if (fade < 0.0f) {
        fade = 0.0f;
    }
    font_reset();
    font_enable_shadow();
    font_set_z(0.0006f);
#if VERSION != VERSION_JPN
    font_set_space_scale(0.4f);
#endif
    font_set_scale(0.75f, 0.75f);
    font_set_align(1);
    font_set_alpha(fade);
    font_enable_flags(0x80000000);
    if (game_fail_message == 0) {
        game_fail_message = bg_win_translate_string(game_fail_record_messages[message]);
    }
    width = font_get_max_width(game_fail_message);
    height = font_get_height(game_fail_message);
    x = 70.0f + width / 2.0f;
    font_set_pos(x, 36.0f);
    font_print(game_fail_message);
    packet = sprite_default_packet;
    packet.x = x;
    packet.y = 16.0f + 0.5f * (45.0f + height);
    packet.z = 0.0008f;
    packet.flags = 0xA;
    packet.alpha = alpha;
    packet.image = 2;
    sprite_draw_nine_slice_tiled(&packet, (s32)(18.0f * grow), (s32)(45.0f * grow), (s32)((50.0f + width) * open),
               (s32)((45.0f + height) * open));
}
/* fzgx:end disp_fail_record */

/* fzgx:begin game_format_prize_message */
#include "rel/main_rel/car_name.h"
#include "game/rand.h"
void game_format_prize_message(TicketMessage *msg) {
    u8 page;
    u16 index;
    u32 ticket_total;
    char *s;
    u32 previous_markup;

    page = msg->page;
    if (page == 0) {
        ticket_total = game_progress_get_tickets();
        sprintf(msg->text, bg_win_translate_string(game_msg_tickets), msg->tickets);
        game_progress_set_tickets(ticket_total + msg->tickets);
        msg->tickets = 0;
    } else if (page == 1) {
        s = background_course_names_by_language[msg->staff_ghost][main_language];
        sprintf(msg->text, bg_win_translate_string(game_msg_staff_ghost), s);
        ghost_add_staff_ghost_to_shop(game_race_state.course_id);
    } else if (page == 2) {
#if VERSION == VERSION_JPN
        char *tbl[10] = {
            "\x83v\x83\x8D\x83\x8D\x81[\x83O\x81@\x8B\xFC[\x82\xAD\x82\xC2 ]\x90J[\x82\xB6\x82\xE5\x82\xAD]\x82\xCC\x83u\x83\x89\x83" "b\x83N\x83V\x83\x83\x83h\x81[",
            "\x91\xE6" "1\x98" "b\x81@\x83L\x83\x83\x83v\x83" "e\x83\x93\x83t\x83@\x83\x8B\x83R\x83\x93\x82\xCC\x93\xC1[\x82\xC6\x82\xC1]\x8CP[\x82\xAD\x82\xF1]",
            "\x91\xE6" "2\x98" "b\x81@\x95\x9C[\x82\xD3\x82\xAD ]\x8FQ[\x82\xB5\x82\xE3\x82\xA4]\x82\xCC\x83T\x83\x80\x83\x89\x83" "C\x83S\x83\x8D\x81[",
            "\x91\xE6" "3\x98" "b\x81@\x83~\x83\x85\x81[\x83g\x83V\x83" "e\x83" "B\x82\xC5\x91\xE5[\x82\xA8\x82\xA8]\x8F\x9F[\x82\xB5\x82\xE5]\x95\x89[\x82\xA4\x82\xD4]",
            "\x91\xE6" "4\x98" "b\x81@\x89" "F[\x82\xA4\x82\xBF]\x92\x88[\x82\xE3\x82\xA4]\x96\x5C[\x82\xDA\x82\xA4]\x91\x96[\x82\xBB\x82\xA4]\x91\xB0[\x82\xBC\x82\xAD]\x82\xCC\x92\xA7[\x82\xBF\x82\xE5\x82\xA4]\x90\xED[ \x82\xB9\x82\xF1]",
            "\x91\xE6" "5\x98" "b\x81@\x83W\x83\x87\x83" "f\x83" "B\x82\xF0\x8B~[\x82\xB7\x82\xAD]\x82\xA6\x81I",
            "\x91\xE6" "6\x98" "b\x81@\x83u\x83\x89\x83" "b\x83N\x83V\x83\x83\x83h\x81[\x82\xCC\xE3\xA9[\x82\xED\x82\xC8]",
            "\x91\xE6" "7\x98" "b\x81@F-ZERO\x83O\x83\x89\x83\x93\x83v\x83\x8A",
            "\x91\xE6" "8\x98" "b\x81@\x83`\x83\x83\x83\x93\x83s\x83I\x83\x93\x83x\x83\x8B\x83g\x82\xCC\x94\xE9[\x82\xD0]\x96\xA7[\x82\xDD\x82\xC2]",
            "\x91\xE6" "9\x98" "b\x81@\x91n[\x83N\x83\x8A]\x91\xA2[\x83G\x83" "C]\x8E\xE5[\x83^\x81[]\x82\xC6\x82\xCC\x8D\xC5[\x82\xB3\x82\xA2 ]\x8FI[\x82\xB5\x82\xE3\x82\xA4]\x8C\x88[ \x82\xAF\x82\xC1]\x90\xED[ \x82\xB9\x82\xF1]",
        };

        sprintf(msg->text, bg_win_translate_string(game_msg_story_item), tbl[msg->chapter & 0xF]);
#else
        char *tbl[10][5] = {
#if VERSION == VERSION_PAL
            {"/bc7fffff/Prologue/bcffffff/   Black Shadow's Disgrace", "/bc7fffff/Prolog/bcffffff/   Black Shadows Schande", "/bc7fffff/Prologue/bcffffff/   La disgr\xE2" "ce de Black Shadow", "/bc7fffff/Pr\xF3logo/bcffffff/   La ca\xED" "da en desgracia de Black Shadow", "/bc7fffff/Prologo/bcffffff/   La vergogna di Black Shadow"},
            {"/bc7fffff/Chapter 1/bcffffff/   Captain Falcon Trains", "/bc7fffff/Kapitel 1/bcffffff/   Captain Falcons Training", "/bc7fffff/Chapitre 1/bcffffff/   L'entra\xEEnement de Captain Falcon", "/bc7fffff/Cap\xEDtulo 1/bcffffff/   El entrenamiento de Captain Falcon", "/bc7fffff/Capitolo 1/bcffffff/   Captain Falcon si allena"},
            {"/bc7fffff/Chapter 2/bcffffff/   Goroh: The Vengeful Samurai", "/bc7fffff/Kapitel 2/bcffffff/   Goroh: Der rachs\xFC" "chtige Samurai", "/bc7fffff/Chapitre 2/bcffffff/   Goroh: le samoura\xEF vindicatif", "/bc7fffff/Cap\xEDtulo 2/bcffffff/   Goroh: el samurai rencoroso", "/bc7fffff/Capitolo 2/bcffffff/   Goroh: il Samurai Vendicativo"},
            {"/bc7fffff/Chapter 3/bcffffff/   High Stakes in Mute City", "/bc7fffff/Kapitel 3/bcffffff/   Hohe Ziele in Mute City", "/bc7fffff/Chapitre 3/bcffffff/   Rien ne va plus \xE0 Mute City", "/bc7fffff/Cap\xEDtulo 3/bcffffff/   Doble o nada en Mute City", "/bc7fffff/Capitolo 3/bcffffff/   Posta alta a Mute City"},
            {"/bc7fffff/Chapter 4/bcffffff/   Challenge of the Bloody Chain", "/bc7fffff/Kapitel 4/bcffffff/   Herausforderung der Bloody Chain", "/bc7fffff/Chapitre 4/bcffffff/   Le d\xE9" "fi de Bloody Chain", "/bc7fffff/Cap\xEDtulo 4/bcffffff/   El desaf\xEDo de Bloody Chain", "/bc7fffff/Capitolo 4/bcffffff/   La sfida dei Bloody Chain"},
            {"/bc7fffff/Chapter 5/bcffffff/   Save Jody!", "/bc7fffff/Kapitel 5/bcffffff/   Rette Jody!", "/bc7fffff/Chapitre 5/bcffffff/   Sauvez Jody!", "/bc7fffff/Cap\xEDtulo 5/bcffffff/   Falcon salva a Jody", "/bc7fffff/Capitolo 5/bcffffff/   Salva Jody!"},
            {"/bc7fffff/Chapter 6/bcffffff/   Black Shadow's Trap", "/bc7fffff/Kapitel 6/bcffffff/   Black Shadows Falle", "/bc7fffff/Chapitre 6/bcffffff/   Le pi\xE8ge de Black Shadow", "/bc7fffff/Cap\xEDtulo 6/bcffffff/   La trampa de Black Shadow", "/bc7fffff/Capitolo 6/bcffffff/   La trappola di Black Shadow"},
            {"/bc7fffff/Chapter 7/bcffffff/   The F-ZERO Grand Prix", "/bc7fffff/Kapitel 7/bcffffff/   Der F-ZERO Grand Prix", "/bc7fffff/Chapitre 7/bcffffff/   Le Grand Prix F-ZERO", "/bc7fffff/Cap\xEDtulo 7/bcffffff/   El Grand Prix de F-ZERO", "/bc7fffff/Capitolo 7/bcffffff/   Il Gran Premio F-ZERO"},
            {"/bc7fffff/Chapter 8/bcffffff/   Secrets of the Champion Belt", "/bc7fffff/Kapitel 8/bcffffff/   Die Geheimnisse des Siegerg\xFCrtels", "/bc7fffff/Chapitre 8/bcffffff/   Le secret des ceintures", "/bc7fffff/Cap\xEDtulo 8/bcffffff/   El secreto de los cinturones", "/bc7fffff/Capitolo 8/bcffffff/   I segreti della cintura del campione"},
            {"/bc7fffff/Chapter 9/bcffffff/   Finale: Enter the Creators", "/bc7fffff/Kapitel 9/bcffffff/   Finale: Die Sch\xF6pfer warten auf dich", "/bc7fffff/Chapitre 9/bcffffff/   Finale: l'arriv\xE9" "e des cr\xE9" "ateurs", "/bc7fffff/Cap\xEDtulo 9/bcffffff/   Desenlace: los Creadores", "/bc7fffff/Capitolo 9/bcffffff/   Finale: arrivano i creatori"},
#else
            {"/bc7fffff/Prologue/bcffffff/     Black Shadow's Disgrace", "/bc7fffff/Prologue/bcffffff/     Black Shadow's Disgrace", "/bc7fffff/Prologue/bcffffff/     Black Shadow's Disgrace", "/bc7fffff/Prologue/bcffffff/     Black Shadow's Disgrace", "/bc7fffff/Prologue/bcffffff/     Black Shadow's Disgrace"},
            {"/bc7fffff/Chapter 1/bcffffff/     Captain Falcon Trains", "/bc7fffff/Chapter 1/bcffffff/     Captain Falcon Trains", "/bc7fffff/Chapter 1/bcffffff/     Captain Falcon Trains", "/bc7fffff/Chapter 1/bcffffff/     Captain Falcon Trains", "/bc7fffff/Chapter 1/bcffffff/     Captain Falcon Trains"},
            {"/bc7fffff/Chapter 2/bcffffff/     Goroh: The Vengeful Samurai", "/bc7fffff/Chapter 2/bcffffff/     Goroh: The Vengeful Samurai", "/bc7fffff/Chapter 2/bcffffff/     Goroh: The Vengeful Samurai", "/bc7fffff/Chapter 2/bcffffff/     Goroh: The Vengeful Samurai", "/bc7fffff/Chapter 2/bcffffff/     Goroh: The Vengeful Samurai"},
            {"/bc7fffff/Chapter 3/bcffffff/     High Stakes in Mute City", "/bc7fffff/Chapter 3/bcffffff/     High Stakes in Mute City", "/bc7fffff/Chapter 3/bcffffff/     High Stakes in Mute City", "/bc7fffff/Chapter 3/bcffffff/     High Stakes in Mute City", "/bc7fffff/Chapter 3/bcffffff/     High Stakes in Mute City"},
            {"/bc7fffff/Chapter 4/bcffffff/     Challenge of the Bloody Chain", "/bc7fffff/Chapter 4/bcffffff/     Challenge of the Bloody Chain", "/bc7fffff/Chapter 4/bcffffff/     Challenge of the Bloody Chain", "/bc7fffff/Chapter 4/bcffffff/     Challenge of the Bloody Chain", "/bc7fffff/Chapter 4/bcffffff/     Challenge of the Bloody Chain"},
            {"/bc7fffff/Chapter 5/bcffffff/     Save Jody!", "/bc7fffff/Chapter 5/bcffffff/     Save Jody!", "/bc7fffff/Chapter 5/bcffffff/     Save Jody!", "/bc7fffff/Chapter 5/bcffffff/     Save Jody!", "/bc7fffff/Chapter 5/bcffffff/     Save Jody!"},
            {"/bc7fffff/Chapter 6/bcffffff/     Black Shadow's Trap", "/bc7fffff/Chapter 6/bcffffff/     Black Shadow's Trap", "/bc7fffff/Chapter 6/bcffffff/     Black Shadow's Trap", "/bc7fffff/Chapter 6/bcffffff/     Black Shadow's Trap", "/bc7fffff/Chapter 6/bcffffff/     Black Shadow's Trap"},
            {"/bc7fffff/Chapter 7/bcffffff/     The F-ZERO Grand Prix", "/bc7fffff/Chapter 7/bcffffff/     The F-ZERO Grand Prix", "/bc7fffff/Chapter 7/bcffffff/     The F-ZERO Grand Prix", "/bc7fffff/Chapter 7/bcffffff/     The F-ZERO Grand Prix", "/bc7fffff/Chapter 7/bcffffff/     The F-ZERO Grand Prix"},
            {"/bc7fffff/Chapter 8/bcffffff/     Secrets of the Champion Belt", "/bc7fffff/Chapter 8/bcffffff/     Secrets of the Champion Belt", "/bc7fffff/Chapter 8/bcffffff/     Secrets of the Champion Belt", "/bc7fffff/Chapter 8/bcffffff/     Secrets of the Champion Belt", "/bc7fffff/Chapter 8/bcffffff/     Secrets of the Champion Belt"},
            {"/bc7fffff/Chapter 9/bcffffff/     Finale: Enter the Creators", "/bc7fffff/Chapter 9/bcffffff/     Finale: Enter the Creators", "/bc7fffff/Chapter 9/bcffffff/     Finale: Enter the Creators", "/bc7fffff/Chapter 9/bcffffff/     Finale: Enter the Creators", "/bc7fffff/Chapter 9/bcffffff/     Finale: Enter the Creators"},
#endif
        };

        sprintf(msg->text, bg_win_translate_string(game_msg_story_item), tbl[msg->chapter & 0xF][main_language]);
#endif
        game_progress_add_chapter_to_shop(msg->chapter & 0xF);
        game_progress_set_chapter_new(msg->chapter & 0xF);
    } else if (page == 3) {
        char *music_names[2] = {"Mute City", "Big Blue"};

        s = bg_win_translate_string(music_names[msg->music]);
        sprintf(msg->text, bg_win_translate_string(game_msg_bgm), s);
        game_progress_add_music_to_shop(msg->music);
    } else {
        index = page - 4;
        if (index < msg->car_count) {
            char car_name[0x20];

            car_get_name(msg->cars[index], main_language, car_name);
            sprintf(msg->text, bg_win_translate_string(game_msg_new_car), car_name);
            game_progress_add_car_to_shop(msg->cars[index]);
        } else if (index < msg->car_count + msg->part_count) {
            char part_name[0x40];

            index -= msg->car_count;
            parts_get_name(msg->parts[index], part_name, main_language);
            sprintf(msg->text, bg_win_translate_string(game_msg_new_part), part_name);
            game_progress_add_part_to_shop(msg->parts[index]);
        } else {
            index -= msg->car_count + msg->part_count;
            s = background_course_names_by_language[sels_get_cup_course(6, msg->arcade_courses[index])][main_language];
            sprintf(msg->text, bg_win_translate_string(game_msg_arcade_course), s);
            game_progress_add_course_to_shop(msg->arcade_courses[index]);
        }
    }
    font_reset();
    font_set_scale(VERSION_SELECT(0.8f, 0.8f, 0.75f), VERSION_SELECT(0.8f, 0.8f, 0.75f));
    font_set_space_scale(0.4f);
#if VERSION != VERSION_JPN
    font_enable_flags(0x80000000);
#endif
    font_set_align(1);
    previous_markup = font_set_furigana_markup(1);
    msg->width = 80.0f + font_get_max_width(msg->text);
    msg->height = 60.0f + font_get_height(msg->text);
    font_set_furigana_markup(previous_markup);
    sound_se_play_always(0xA9011700);
}
/* fzgx:end game_format_prize_message */

/* fzgx:begin disp_ticket_message */
void disp_ticket_message(TicketMessage *box) {
    f32 fade;
    f32 scale;
    f32 alpha;
    u32 saved;
    u32 w;
    u32 h;
    FontDrawPacket packet;

    if (box->active == 0) {
        event_finish_current();
        return;
    }

    fade = 10.0f * box->open;
    if (fade > 1.0f) {
        fade = 1.0f;
    }
    scale = 1.25f * (box->open - 0.1f);
    if (scale < 0.0f) {
        scale = 0.0f;
    }
    alpha = 10.0f * (box->open - 0.9f);
    if (alpha < 0.0f) {
        alpha = 0.0f;
    }

    font_reset();
    font_enable_shadow();
    font_set_z(0.0006f);
    font_set_align(1);
    font_enable_flags(0x80000000);
    font_set_space_scale(0.4f);
    font_set_alpha(alpha);
    font_set_scale(0.8f, 0.8f);
    font_set_pos(box->x, box->y);
    saved = font_set_furigana_visible(0);
    font_print_furigana_markup(box->text);
    font_set_furigana_visible(saved);
    font_set_pos(box->x, box->y + box->height - 45.0f);
    font_set_scale(1.0f, 1.0f);
    font_print("\x83\x9F");

    w = box->width * scale;
    h = box->height * scale;
    packet = sprite_default_packet;
    packet.x = box->x;
    packet.y = (box->y - 10) + (f32)(0.5f * box->height);
    packet.z = 0.0008f;
    packet.flags = 10;
    packet.alpha = box->open;
    packet.image = 2;
    sprite_draw_nine_slice_tiled(&packet, 18.0f * fade, 45.0f * fade, w, h);
}
/* fzgx:end disp_ticket_message */

/* fzgx:begin ticket_control */
static inline s32 ticket_has_new_ghost(TicketMessage *obj) {
    if (obj->staff_ghost == 0xff) {
        return 0;
    }
    if (ghost_is_staff_ghost_in_shop(game_race_state.course_id) != 0) {
        return 0;
    }
    return 1;
}

static inline s32 ticket_has_new_chapter(TicketMessage *obj) {
    if (obj->chapter == 0xff) {
        return 0;
    }
    if (game_progress_is_chapter_in_shop(obj->chapter & 0xf) != 0) {
        return 0;
    }
    return 1;
}

static inline s32 ticket_has_new_music(TicketMessage *obj) {
    if (obj->music == 0xff) {
        return 0;
    }
    if (game_progress_is_music_in_shop(obj->music) != 0) {
        return 0;
    }
    return 1;
}

void ticket_control(TicketMessage *obj) {
    u8 threshold;
    f32 v;
    f32 t;

    if (obj->timer == 0x78) {
        sound_se_play_always(0xA9011100);
    }
    if (++obj->timer > 0x78) {
        t = (obj->timer - 0x78);
        if (t > 15.0f) {
            threshold = obj->part_count + obj->car_count + obj->arcade_count + 4;
            obj->timer = 0;
            obj->page++;
            if (obj->page == 1 && !ticket_has_new_ghost(obj)) {
                obj->page = 2;
            }
            if (obj->page == 2 && !ticket_has_new_chapter(obj)) {
                obj->page = 3;
            }
            if (obj->page == 3 && !ticket_has_new_music(obj)) {
                obj->page = 4;
            }
            if (obj->page >= threshold) {
                game_reset_prize_message();
                event_finish_current();
                return;
            }
            t = 15.0f;
            game_format_prize_message(obj);
        }
        obj->open = 1.0f - t / 15.0f;
    } else {
        v = obj->timer / 15.0f;
        obj->open = v;
        if (v > 1.0f) {
            obj->open = 1.0f;
            if (obj->timer == 0x78) {
                obj->timer = 0x77;
            }
        }
    }
}
/* fzgx:end ticket_control */

/* fzgx:begin game_save_race_result */
static void game_save_vs_result(void)
{
    s32 k;
    GamePlayer *p;
    s32 idx;

    if (game_race_state.flags & 0x00400000) {
        return;
    }
    game_calc_standings();
    for (k = 0; k < game_race_state.player_count; k++) {
        p = &game_race_state.players[k];
        if (game_submode <= 0x29) {
            idx = p->prev_rank;
        } else {
            idx = p->rank;
        }
        game_race_result.entries[idx].type = p->stock_car;
        game_race_result.entries[idx].color = game_racer_colors[k];
        game_race_result.order[idx] = k;
    }
    game_race_result.player_count = game_race_state.player_count;
    game_race_result.flags |= 2;
    game_race_result.next_game_mode = game_race_state.next_game_mode;
    game_race_state.flags |= 0x00400000;
    game_next_mode = 0xE;
}

void game_save_race_result(s32 finished)
{
    s32 i;
    MachineRecord *buf;
    s32 j;
    RaceResultEntry *e;
    GamePlayer *p;

    if (game_race_state.flags & 0x00400000) {
        return;
    }
    game_calc_standings();
    buf = game_machine_records;
    game_race_result.player_count = 0;
    for (j = i = 0; j < 30 && i < game_race_state.racer_count; j++, i++) {
        p = &game_race_state.players[i];
        e = &game_race_result.entries[p->rank];
        e->type = p->stock_car;
        e->car = p->car;
        e->color = game_racer_colors[i];
        if (game_racer_entrants[i] != 0) {
            e->machine = &buf[i];
        } else {
            e->machine = NULL;
        }
    }
    p = &game_race_state.players[car_get_own_player_index()];
    p->total_destroy_count = 0;
    p->total_destroy_count += p->race_destroy_counts[0];
    p->total_destroy_count += p->race_destroy_counts[1];
    p->total_destroy_count += p->race_destroy_counts[2];
    p->total_destroy_count += p->race_destroy_counts[3];
    p->total_destroy_count += p->race_destroy_counts[4];
    mem_util_copy(&game_race_result.player, p, sizeof(GamePlayer));
    game_race_result.flags = 0;
    if (finished != 0) {
        game_race_result.next_game_mode = game_race_state.next_game_mode;
        game_race_state.flags |= 0x00400000;
    }
}

/* fzgx:end game_save_race_result */

/* fzgx:begin game_update_finish_wait */
u16 game_time_limit_frame_counter = 0;

s32 game_update_finish_wait(void)
{
#if VERSION != VERSION_JPN
    u32 mode;
#endif
    void *saved;
    u16 *timer;
    s32 count;
    s32 view_count;

    game_menu_cursor = -1;
    if ((game_race_state.flags & 0x800800) == 0x800800) {
        game_race_state.race_update_paused = 0;
        game_confirm_widget.flags &= 0xFE;
    }

    if ((sound_race_bgm_pending) != 0 && game_view_end_timer_from_goal != 0) {
        if (game_race_mode == 5) {
            sound_bgm_play(sound_streams->bgm, 0x18);
        } else {
            sound_bgm_play(sound_streams->bgm, 0x10);
        }
        ADXT_Stop(sound_streams->voice);
        sound_race_bgm_pending = 0;
        if (game_race_mode == 1) {
            saved = (void *)event_set_manager(game_main_event_manager);
            game_start_capture(0x12C);
            event_set_manager(saved);
        }
    }

    view_count = game_race_state.player_count;
    if (view_count < 1) view_count = 1;
    timer = game_waited_view_end_timer;
    if (timer == 0) return 1;
#if VERSION != VERSION_JPN
    mode = game_race_state.mode;
    if (mode == 0) view_count -= 1;
#endif
    count = game_ended_view_count;
    if (count >= view_count) {
        if (*timer == 0x10) {
            if (game_view_end_timer_from_goal != 0) {
                if (game_race_mode == 5) {
                    GXColor color = {0x00, 0x00, 0x00, 0x00};

                    fade_set_color(color);
                } else {
                    GXColor color = {0xFF, 0xFF, 0xFF, 0x00};

                    fade_set_color(color);
                }
            }
            fade_begin(0, 0xF, game_ui_event_manager);
        } else if (*timer == 0) {
#if VERSION != VERSION_JPN
            if (mode == 0) return count > view_count;
#endif
            return 1;
        }
        game_last_view_end_timer = *game_waited_view_end_timer;
    }
    return 0;
}
/* fzgx:end game_update_finish_wait */

/* fzgx:begin to_gameover_event */
#if VERSION != VERSION_JPN
u16 game_after_finish_frames = 0;
#endif

void to_gameover_event(void) {

    if (fade_is_active() == 0) {
        s32 active = game_race_exit_pending;
        game_next_submode = 45;
        if (active) {
            RaceState *object = &game_race_state;
            u32 result;
            game_step_blocks_pause_menu = 0;
            if (object->race_exit != 0) {
                result = object->race_exit(object);
                if (result & 4) (game_step_blocks_pause_menu) = 1;
                if (result & 2) game_request_exit();
                if (result & 1) return;
            }
            game_race_exit_pending = 0;
        }
        event_finish_current();
    }
}
/* fzgx:end to_gameover_event */

/* fzgx:begin game_init_race_standings */
void game_init_race_standings(void) {
    RaceState *state = &game_race_state;
    s32 i;
    s32 j;
    GamePlayer *player;

    for (i = 0; i < game_race_state.racer_count; i++) {
        player = &game_race_state.players[i];
        player->total_points = 0;
        player->total_score = 0;
        player->total_destroy_count = 0;
        if (game_race_state.mode == 0) {
            player->total_points = game_race_state.vs_points[i];
            player->win_count = game_race_state.vs_win_counts[i];
            player->prev_rank = player->rank;
        } else {
            for (j = 0; j < game_race_state.race_index; j++) {
                player->total_points += player->race_points[j];
                player->total_destroy_count += player->race_destroy_counts[j];
                player->total_score += player->race_scores[j];
            }
        }
        player->race_places[game_race_state.race_index] = 0xFF;
    }
    if (state->race_index != 0) {
        game_calc_standings();
    } else {
        for (i = 0; i < state->racer_count; i++) {
            u8 id = ((CarProgress *)state->records[i])->rank;

            game_race_state.standings[id] = i;
            state->players[i].rank = id;
        }
    }
}
/* fzgx:end game_init_race_standings */

/* fzgx:begin game_calc_pilot_points */
static void game_draw_replay_strip(void)
{
    u32 i;
    u32 n;
    u32 value;
    f32 s;
    FontDrawPacket packet;

    packet = sprite_default_packet;
    if (bitmap_is_loaded(0x94) != 0) {
        packet.image = VERSION_SELECT(0x942A, 0x942A, 0x9429);
    } else if (bitmap_is_loaded(0x97) != 0) {
        packet.image = VERSION_SELECT(0x9722, 0x9722, 0x9721);
    } else {
        return;
    }
    packet.y = 470.0f;
    value = (game_frame_count % 60) * 0x444;
    packet.flags = 13;
    packet.scale_x = 0.0625f;
    for (n = 0, i = 0; n < 16; n++, i += 0x800) {
        s = 1.0f + mathutil_sin((s16)(value - i));
        {
            f32 dx = 10.0f * n;
            packet.x = 14.0f + dx;
        }
        packet.u0 = packet.scale_x * n;
        packet.u1 = packet.scale_x * (n + 1);
        packet.color_add.r = 127.0f * (0.5f * s);
        packet.color_add.b = 127.0f * (0.25f * s);
        SprToBuf(&packet);
    }
}

static inline s32 packed_time_difference(u32 t1, u32 t2) {
    u32 max;
    s32 ms;
    s32 min_part;
    s32 sec;
    s32 total;

    if (t1 > t2) {
        max = t1;
        t1 = t2;
    } else {
        max = t2;
    }

    ms = (max & 0xFFF) - (t1 & 0xFFF);
    min_part = ((max >> 20) & 0xFF) - ((t1 >> 20) & 0xFF);
    sec = ((max >> 12) & 0xFF) - ((t1 >> 12) & 0xFF);

    if (ms < 0) {
        sec--;
        ms += 1000;
    }
    if (sec < 0) {
        min_part--;
        sec += 60;
    }

    total = min_part * 60 + sec;
    total = total * 1000 + ms;
    return total;
}

void game_calc_pilot_points(GamePlayer *player, CarBody *racer) {
    f32 speed;
    s32 val_e;
    f32 rate;
    s32 flag;

    val_e = player->race_places[game_race_state.race_index];
    flag = racer->flags & 0x10000;
    rate = 1.0f + (f32)(0.25f * game_race_state.pilot_point_rate_level);
    player->total_time_points = 0;

    if (val_e == 0xFE || val_e == 0xFF) {
        if (game_race_state.mode == 2) {
            player->total_time_points = 100;
            player->place_points = 0;
        } else {
            player->place_points = 100;
        }
    } else {
        switch (game_race_state.mode) {
        case 0:
            if (game_race_state.racer_count <= 4) {
                s32 num_players = game_race_state.player_count;
                s32 offset = 4 - num_players;

                if (val_e == 0 && num_players == 2) {
                    player->place_points = 500;
                } else {
                    player->place_points = game_pilot_points_by_place_small_race[offset + val_e];
                }
                break;
            }
            /* fallthrough */
        case 1:
        case 6:
            player->place_points = game_pilot_points_by_place[val_e] * rate;
            break;
        case 2:
            if (game_race_state.target_time >= player->race_times[game_race_state.race_index]) {
                u32 diff = (u32)packed_time_difference(game_race_state.target_time, player->race_times[game_race_state.race_index]) >> 1;
                diff += 1000;
                if (diff > 30000) {
                    diff = 30000;
                }
                player->total_time_points = diff;
            } else {
                s32 val = 850 - packed_time_difference(game_race_state.target_time, player->race_times[game_race_state.race_index]) / 50;
                if (val < 100) {
                    val = 100;
                }
                player->total_time_points = val;
            }
            player->place_points = 0;
            break;
        default:
            player->place_points = 100;
            break;
        }
    }

    player->destroy_points = game_pilot_points_by_destroy_count[player->race_destroy_counts[game_race_state.race_index]];

    if (flag != 0) {
        if (racer->boost_count >= game_race_state.booster_point_min) {
            player->booster_points = racer->boost_count - game_race_state.booster_point_min;
            player->booster_points *= game_race_state.booster_point_step * 10;
            player->booster_points += 500;
        } else {
            player->booster_points = 0;
        }

        if (racer->max_speed >= game_race_state.max_speed_point_min) {
            speed = racer->max_speed;
            player->max_speed_points = (speed - game_race_state.max_speed_point_min);
            if (player->max_speed_points > 1000) {
                player->max_speed_points = 1000;
            }
            player->max_speed_points *= 2;
            player->max_speed_points += 200;
        } else {
            player->max_speed_points = 0;
        }
        if (game_race_state.mode != 2) {
            player->max_speed_points = 0;
        }

        player->champion_points = 0;
        if (player->race_places[game_race_state.race_index] == 0) {
            player->champion_points = (s32)(10000.0f * rate);
        }

        player->special_points = 0;
        if ((racer->flags2 & 1) == 0) {
            player->special_points += 1000;
        }
        if ((racer->flags & 0x80) != 0) {
            player->special_points += 500;
        }
        if (racer->kind >= 41) {
            player->special_points += 1000;
        }
        if ((player->race_times[game_race_state.race_index] & 0xFFF) == 0) {
            player->special_points += 5000;
        }
        if ((player->race_times[game_race_state.race_index] & 0xFFF) == 777) {
            player->special_points += 7777;
        }

        if (game_race_state.mode == 2 && player->race_times[game_race_state.race_index] <= game_race_state.target_time) {
            player->target_time_points = (s32)(15000.0f * rate);
        }

        if (racer->restart_count >= 6) {
            player->safe_driving_points = -1000;
        } else {
            const s16 table[6] = { 1000, -300, -400, -500, -500, -500 };
            player->safe_driving_points = table[racer->restart_count];
        }
        if (player->safe_driving_points > racer->wall_hit_frames * 5) {
            player->safe_driving_points -= racer->wall_hit_frames * 5;
        } else {
            player->safe_driving_points = 0;
        }
    } else {
        player->booster_points = 0;
        player->max_speed_points = 0;
        player->champion_points = 0;
        player->special_points = 0;
        player->safe_driving_points = 0;
        player->target_time_points = 0;
    }
    player->cleared_halfword_9A = 0;
    player->cleared_halfword_8A = 0;
}

/* fzgx:end game_calc_pilot_points */

/* fzgx:begin game_record_racer_result */
void game_record_racer_result(CarBody *racer) {
    RaceState *st = &game_race_state;
    CarProgress *info = racer->progress;
    GamePlayer *e = &st->players[racer->index];
    s32 i;
    s32 mult;

    u8 k = st->race_index;

    if (e->race_places[k] != 0xFE && e->race_places[k] != 0xFF) {
        return;
    }
    e->race_times[k] = (info->total_time.min << 20) | (info->total_time.sec << 12) | info->total_time.ms;
    e->best_lap_times[st->race_index] = (info->best_lap_time.min << 20) | (info->best_lap_time.sec << 12) | info->best_lap_time.ms;
    if (racer->max_speed > 9999.0f) {
        e->max_speeds[st->race_index] = 9999;
    } else {
        e->max_speeds[st->race_index] = racer->max_speed;
    }
    if (racer->destroy_count > 30) {
        e->race_destroy_counts[st->race_index] = 30;
    } else {
        e->race_destroy_counts[st->race_index] = racer->destroy_count;
    }
    if (!(racer->flags & 0x10000)) {
        e->race_places[st->race_index] = 0xFE;
        if (game_race_state.mode != 0) {
            e->race_points[st->race_index] = 0;
            e->race_scores[st->race_index] = 0;
        }
    } else {
        s16 id = racer->index;

        for (i = 0; i < game_race_state.racer_count; i++) {
            if (id == game_race_state.rank_order[i]) {
                break;
            }
        }
        e->race_places[st->race_index] = i;
        e->race_scores[st->race_index] = 0;
        if (game_race_state.mode != 0) {
            if (i < 30) {
                e->race_points[st->race_index] = game_race_points_by_place[i];
            } else {
                e->race_points[st->race_index] = 0;
            }
        }
        e->total_points += e->race_points[st->race_index];
        mult = 4 - e->race_places[st->race_index];
        if (mult < 1) {
            mult = 1;
        } else if (mult == 4) {
            mult++;
        }
        e->race_scores[st->race_index] = mult * (racer->points + e->race_points[st->race_index] * 2);
        e->total_score += e->race_scores[st->race_index];
    }
    game_calc_pilot_points(e, racer);
}
/* fzgx:end game_record_racer_result */

/* fzgx:begin game_open_menu */
/* game_open_menu: block-private types (p0b) */

s32 game_exit_requested = 0;
s32 game_gameover_started = 0;

static void game_start_gameover_event(void) {
    TaskManager *old;

    game_gameover_started = 1;
    old = event_set_manager(game_ui_event_manager);
    event_set("to_gameover_event", (TaskCallback)to_gameover_event, 0, 13);
    fade_begin(0, 30, game_ui_event_manager);
    sound_fade_flags |= 0x2C;
    event_set_manager(old);
}

static void game_restore_race_places(void) {
    s32 i;
    GamePlayer *p;

    for (i = 0; i < game_race_state.racer_count; i++) {
        p = &game_race_state.players[i];
        p->race_places[game_race_state.race_index] = game_saved_race_places[i];
        p->race_destroy_counts[game_race_state.race_index] = game_saved_destroy_counts[i];
    }
}

s32 game_open_menu(u32 flags, u8 kind) {
    s32 i;
    s32 count;
    f32 width;
    f32 w;

    if (game_menu_cursor != -1) {
        return 0;
    }
    if (kind == 0 && (game_race_state.flags & 0x800)) {
        game_init_menu_widget(&game_confirm_widget);
        game_confirm_widget.text = bg_win_translate_string(VERSION_SELECT("Quitting Replay. OK?", "Quitting Replay. OK?", "Exit replay"));
        game_confirm_widget.state = 2;
        game_confirm_widget.answer = 1;
        game_race_state.race_update_paused = game_update_replay_quit_confirm;
    }
    if (game_race_state.machine_stock == 0 && game_race_state.mode == 1) {
        flags &= ~0x28;
    }
    if (game_race_state.flags & 0x04000000) {
        flags &= ~0x180;
    }
    game_menu_item_mask = flags;
    game_menu_disabled_mask = 0;
    game_menu_kind = kind;
    game_menu_choice = -2;
    game_reopen_pause_menu = 0;
    game_menu_confirm_shown = 0;
    game_menu_open_amount = 0.0f;
    game_menu_confirm_fade = 0.0f;
    game_menu_x = 320.0f;
    game_menu_y = 240.0f;
    game_confirm_box_x = 320.0f;
    game_confirm_box_y = 280.0f;
    {
        GXColor white = {0xFF, 0xFF, 0xFF, 0x00};
        GXColor *p = game_menu_item_colors;

        for (i = 0; i < 10; i++, p++) {
            *p = white;
        }
    }
    {
        GXColor gray = {0x80, 0x80, 0x80, 0x00};
        game_menu_confirm_colors[0] = game_menu_confirm_colors[1] = gray;
    }
#if VERSION != VERSION_JPN
    font_reset();
    font_enable_shadow();
    font_set_align(1);
    font_set_space_scale(0.4f);
    font_enable_flags(0x80000000);
    font_set_type(0x2A);
    font_set_scale(0.75f, 0.75f);
#endif
    count = 0;
    width = 0.0f;
    for (i = 14; i > 0; i--) {
        if (flags & (1 << (i - 1))) {
            game_menu_cursor = i - 1;
            count++;
            w = font_get_max_width(bg_win_translate_string(game_menu_item_names[i - 1]));
            if (width < w) {
                width = w;
            }
        }
    }
    if (width < 200.0f) {
        width = 200.0f;
    }
    game_menu_width = VERSION_SELECT(40.0f, 80.0f, 40.0f) + width;
    game_menu_height = 30.0f + (count * 24);
    game_menu_y -= (count * 10);
    return game_menu_height;
}
/* fzgx:end game_open_menu */

/* fzgx:begin game_update_menu_input */
/* game_update_menu_input: block-private types (p0b) */

/* asks to confirm the chosen item with message */

static inline s32 game_ask_menu_confirm(char *message) {
    game_menu_confirm_shown = 1;
    game_menu_choice = -2;
    game_menu_confirm_cursor = 1;
    game_menu_confirm_message = message;
    return 0;
}

s32 game_update_menu_input(void) {
    s32 decided;
    s32 i;
    s32 item;
    u16 held;

    decided = 0;
    game_menu_disabled_mask &= ~0x300;
    if (game_menu_item_mask & 0x300) {
        if (memcard_is_card_inserted(0) == 0 && memcard_is_card_inserted(1) == 0) {
            game_menu_disabled_mask |= 0x300;
        } else {
            if (replay_can_be_saved() == 0 || game_record_settings_changed != 0) {
                game_menu_disabled_mask |= 0x100;
            }
            if (ghost_is_too_big_to_save() != 0 || game_ghost_too_big != 0) {
                game_menu_disabled_mask |= 0x200;
                game_ghost_too_big = 1;
            }
        }
    }
    if (game_menu_item_mask & 0x80) {
        if (replay_can_be_saved() == 0 || game_record_settings_changed != 0) {
            game_menu_disabled_mask |= 0x80;
        }
    }

    if (PAD_BIT(pad_buttons[game_menu_port].repeat.buttons, 3) || PAD_BIT(pad_buttons[game_menu_port].repeat.analog, 3)) {
        for (i = 13; i != 0; i--) {
            item = (game_menu_cursor + i) % 14;
            if (game_menu_item_mask & (1 << item)) {
                game_menu_cursor = item;
                break;
            }
        }
        sound_se_play_always(0xA9011300);
    } else if (PAD_BIT(pad_buttons[game_menu_port].repeat.buttons, 2) || PAD_BIT(pad_buttons[game_menu_port].repeat.analog, 2)) {
        for (i = 1; i < 14; i++) {
            item = (game_menu_cursor + i) % 14;
            if (game_menu_item_mask & (1 << item)) {
                game_menu_cursor = item;
                break;
            }
        }
        sound_se_play_always(0xA9011300);
    }

    if (PAD_BIT(pad_buttons[game_menu_port].pressed.buttons, 8) && !(game_menu_disabled_mask & (1 << game_menu_cursor))) {
        game_menu_choice = 1 << game_menu_cursor;
        decided = 1;
        if (game_menu_choice == 1) {
            sound_se_play_always(0xA9011000);
        } else {
            sound_se_play_always(0xA9011100);
        }
        switch (game_menu_choice) {
        case 0x2000:
            game_menu_confirm_shown = 1;
            decided = 0;
            game_menu_confirm_cursor = 1;
            game_menu_choice = -2;
            switch (game_race_state.mode) {
            case 1:
                game_menu_confirm_message = VERSION_SELECT("Quitting Grand Prix.", "Quitting Grand Prix.", "Exit Grand Prix");
                break;
            case 2:
                game_menu_confirm_message = VERSION_SELECT("Quitting Time Attack.", "Quitting Time Attack.", "Exit time attack");
                break;
            case 5:
                game_menu_confirm_message = VERSION_SELECT("Quitting this scenario.", "Quitting this scenario.", "Exit from this scenario");
                break;
            default:
                game_menu_confirm_message = VERSION_SELECT("Quitting the race.", "Quitting the race.", "Exit from race");
                break;
            }
            break;
        case 0x8:
            if (game_submode < 0x2A) {
                decided = game_ask_menu_confirm(VERSION_SELECT("Starting race over.", "Starting race over.", "Retry race"));
            }
            break;
        case 0x20:
            if (game_submode < 0x2A) {
                decided = game_ask_menu_confirm(VERSION_SELECT("Entering Settings screen.", "Entering Settings screen.", "Goto setting"));
            }
            break;
        case 0x40:
            decided = game_ask_menu_confirm(VERSION_SELECT("Entering Select Course screen.", "Entering Select Course screen.", "Select course"));
            break;
        case 0x1000:
            decided = game_ask_menu_confirm("System reset");
            break;
        }
    } else {
        held = pad_buttons[game_menu_port].pressed.buttons;
        if ((((held >> 9) & 1) || ((held >> 12) & 1)) && (game_menu_item_mask & 1)) {
            game_menu_choice = 1;
            decided = 1;
            sound_se_play_always(0xA9011000);
        }
    }

    if (game_menu_confirm_shown != 0) {
        GXColor gray = {0x80, 0x80, 0x80, 0x00};
        game_menu_confirm_colors[0] = game_menu_confirm_colors[1] = gray;
    }
    return decided;
}
/* fzgx:end game_update_menu_input */

/* fzgx:begin game_menu_disp */
/* the closed menu's colours: every item white, both answers grey. It counts with the caller's index, which
 * retail reuses for the item loop (li r25,0; mr r27,r25 there) */

static inline void game_init_menu_colors(s32 *i) {
    GXColor white = {0xFF, 0xFF, 0xFF, 0x00};
    GXColor *p;

    for (*i = 0, p = game_menu_item_colors; *i < 10; (*i)++, p++) {
        *p = white;
    }
    {
        GXColor grey = {0x80, 0x80, 0x80, 0x00};
        game_menu_confirm_colors[0] = game_menu_confirm_colors[1] = grey;
    }
}

void game_menu_disp(void) {
    s32 keep;
    s32 i;
    s32 n;
    f32 t;
    f32 fade;
    f32 alpha;
    f32 width;
    f32 height;
    s32 w;

    if (game_menu_widget != NULL) {
        keep = (game_menu_widget->flags & 1) != 0;
        GameMenuWidgetDisp(game_menu_widget);
        if (keep == 0 && game_menu_widget->open == 0.0f) {
            game_menu_widget = NULL;
        }
    }

    if (game_menu_open_amount == 0.0f) {
        game_init_menu_colors(&i);
        return;
    }

    if (game_menu_cursor == -1 || game_menu_input_enabled == 0) {
        game_menu_open_amount -= 0.05f;
        if (game_menu_open_amount < 0.0f) {
            game_menu_open_amount = 0.0f;
            return;
        }
    } else {
        game_menu_open_amount += 0.15f;
        if (game_menu_open_amount > 1.0f) {
            game_menu_open_amount = 1.0f;
        }
    }
    if (game_menu_confirm_shown != 0) {
        game_menu_confirm_fade += 0.08f;
        if (game_menu_confirm_fade > 1.0f) {
            game_menu_confirm_fade = 1.0f;
        }
    } else {
        game_menu_confirm_fade -= 0.08f;
        if (game_menu_confirm_fade < 0.0f) {
            game_menu_confirm_fade = 0.0f;
        }
    }

    font_reset();
    font_enable_shadow();
    font_set_z(0.0006f);
    font_set_align(1);
    font_set_space_scale(0.4f);
    t = 2.0f * (game_menu_open_amount - 0.5f);
    if (t < 0.0f) {
        t = 0.0f;
    }
    fade = t * (1.0f - game_menu_confirm_fade);
    font_enable_flags(0x80000000);
    font_set_type(0x2A);
    font_set_scale(0.75f, 0.75f * fade);
    alpha = 4.0f * (fade - 0.75f);
    width = 0.0f;
    n = 0;
    for (i = 0; i < 14; i++) {
        if (game_menu_item_mask & (1 << i)) {
            GXColor color = game_menu_item_colors[n];
            f32 a;
            char *name;
            f32 name_width;

            font_set_color(color);
            a = alpha;
            if (a < 0.0f) {
                a = 0.0f;
            }
            a *= game_menu_item_colors[n].a / 255.0f;
            font_set_alpha(a);
            font_set_pos(game_menu_x, 10.0f + (game_menu_y + (n * 24)));
            name = bg_win_translate_string(game_menu_item_names[i]);
            font_print(name);
            name_width = font_get_max_width(name);
            if (width < name_width) {
                width = name_width;
            }
            n++;
        }
    }
    height = (n * 12 + 40);
    {
        GXColor white = {0xFF, 0xFF, 0xFF, 0x00};
        font_set_color(white);
    }
    fade = 1.1f * (game_menu_open_amount * (1.0f - game_menu_confirm_fade));
    if (fade > 1.0f) {
        fade = 1.0f;
    }
    font_set_alpha(fade * fade);
    font_set_type(5);
    font_set_pos(game_menu_x, (game_menu_y - 38.0f) + (1.0f - fade) * height);
    font_set_scale(1.0f, 1.0f);
    font_print("F-ZERO GX");
    font_set_pos(game_menu_x, (game_menu_y - 20.0f) + (1.0f - fade) * height);
    font_print("[ MENU ]");

    {
        FontDrawPacket packet = sprite_default_packet;

        packet.x = game_menu_x;
        packet.y = (game_menu_y + height) - 50.0f;
        packet.z = 0.0008f;
        packet.flags = 10;
        packet.image = 2;
        packet.alpha = game_menu_open_amount * (1.0f - game_menu_confirm_fade);
        if (width < 180.0f) {
            width = 180.0f;
        }
        width += 30.0f;
        w = 3.0f * (45.0f * game_menu_open_amount);
        if (w > 45) {
            w = 45;
        }
        fade = 1.1f * game_menu_open_amount * (1.0f - game_menu_confirm_fade);
        if (fade > 1.0f) {
            fade = 1.0f;
        }
        sprite_draw_nine_slice_tiled(&packet, 18, w, (s32)width, (s32)(fade * (80.0f + (n * 24))));

        if (game_menu_confirm_fade > 0.0f) {
#if VERSION == VERSION_PAL
            u8 *confirm;
            char *question;
#endif

            font_set_type(0x2A);
            font_set_scale(0.75f, 0.75f * game_menu_confirm_fade);
            font_set_align(1);
            fade = 2.0f * (game_menu_confirm_fade * game_menu_open_amount - 0.5f);
            if (fade < 0.0f) {
                fade = 0.0f;
            }
            font_set_z(0.0002f);
            {
                GXColor white = {0xFF, 0xFF, 0xFF, 0x00};
                font_set_color(white);
            }
            font_set_alpha(fade);
#if VERSION == VERSION_PAL
            /* the European text table can leave this line blank, and long questions start 10 units higher */
            confirm = (u8 *)bg_win_translate_string(VERSION_SELECT("Is this OK?", "Is this OK?", "Are you sure?"));
            if (*confirm != ' ') {
                font_set_pos(game_confirm_box_x, (60.0f + game_confirm_box_y) + 20.0f * (1.0f - fade));
                font_print((char *)confirm);
            } else {
                font_set_spacing(0.0f, 10.0f);
            }
            question = bg_win_translate_string(game_menu_confirm_message);
            if (strlen(question) < 50) {
                font_set_pos(game_confirm_box_x, (30.0f + game_confirm_box_y) + 50.0f * (1.0f - fade));
            } else {
                font_set_pos(game_confirm_box_x, (20.0f + game_confirm_box_y) + 50.0f * (1.0f - fade));
            }
            font_print(question);
            font_set_spacing(0.0f, 0.0f);
#else
            font_set_pos(game_confirm_box_x, (30.0f + game_confirm_box_y) + 50.0f * (1.0f - fade));
            font_print(bg_win_translate_string(game_menu_confirm_message));
            font_set_pos(game_confirm_box_x, (60.0f + game_confirm_box_y) + 20.0f * (1.0f - fade));
            font_print(bg_win_translate_string(VERSION_SELECT("Is this OK?", "Is this OK?", "Are you sure?")));
#endif
            for (i = 0; i < 2; i++) {
                char *answers[2] = {"YES", "NO"};
                GXColor color = game_menu_confirm_colors[i];

                font_set_color(color);
                alpha = 2.0f * (fade * (game_menu_confirm_colors[i].a / 255.0f) - 0.5f);
                if (alpha < 0.0f) {
                    alpha = 0.0f;
                }
                font_set_alpha(alpha);
                font_set_pos((game_confirm_box_x - 100.0f) + (i * 200),
                           (70.0f + game_confirm_box_y) + 30.0f * fade);
                font_print(bg_win_translate_string(answers[i]));
            }
            packet.x = game_confirm_box_x;
            packet.y = 75.0f + game_confirm_box_y;
            packet.z = 0.0004f;
            packet.alpha = game_menu_confirm_fade * game_menu_open_amount;
            width = (s32)(45.0f * game_menu_confirm_fade * game_menu_open_amount);
            height = (s32)(150.0f * game_menu_confirm_fade * game_menu_open_amount);
            sprite_draw_nine_slice_tiled(&packet, 18, (s32)width, 400, (s32)height);
        }
    }
    {
        GXColor white = {0xFF, 0xFF, 0xFF, 0x00};
        font_set_color(white);
    }
    font_disable_shadow();
}
/* fzgx:end game_menu_disp */

/* fzgx:begin game_update_menu */
/* game_update_menu: block-private types (p0b) */

/* .bss 0x9F8: the buttons of one pad port */

static inline s32 game_color_equals_rgb(GXColor a, GXColor b) {
    if (a.r != b.r) {
        return 0;
    }
    if (a.g != b.g) {
        return 0;
    }
    if (a.b != b.b) {
        return 0;
    }
    return 1;
}

static inline void game_color_fade_to(GXColor *color, GXColor target) {
    game_color_approach((u8 *)color, (u8 *)&target, 20);
}

static inline s32 game_update_menu_confirm(void) {
    s32 decided;

    decided = 0;
    if (PAD_BIT(pad_buttons[game_menu_port].repeat.buttons, 0) ||
        PAD_BIT(pad_buttons[game_menu_port].repeat.analog, 0)) {
        if (game_menu_confirm_cursor == 1) {
            sound_se_play_always(0xA9011300);
        }
        game_menu_confirm_cursor = 0;
    } else if (PAD_BIT(pad_buttons[game_menu_port].repeat.buttons, 1) ||
               PAD_BIT(pad_buttons[game_menu_port].repeat.analog, 1)) {
        if (game_menu_confirm_cursor == 0) {
            sound_se_play_always(0xA9011300);
        }
        game_menu_confirm_cursor = 1;
    }
    if (PAD_BIT(pad_buttons[game_menu_port].pressed.buttons, 8)) {
        if (game_menu_confirm_cursor == 0) {
            decided = 1;
            game_menu_choice = 1 << game_menu_cursor;
            sound_se_play_always(0xA9011100);
        } else {
            game_menu_confirm_shown = 0;
            sound_se_play_always(0xA9011000);
        }
    } else if (PAD_BIT(pad_buttons[game_menu_port].pressed.buttons, 9) ||
               PAD_BIT(pad_buttons[game_menu_port].pressed.buttons, 12)) {
        game_menu_confirm_shown = 0;
        sound_se_play_always(0xA9011000);
    }
    return decided;
}

void game_update_menu(void) {
    GXColor *color;
    s32 i;
    s32 ret;

    ret = 0;
    game_menu_choice = -2;
    game_menu_input_enabled = 1;
    if (game_menu_item_mask == 0) {
        OSPanic("game.c", VERSION_SELECT(2983, 2996, 2949), "GAME: menu mask is zero.\n");
    }
    if (game_exit_requested == 0) {
        if (game_menu_confirm_shown != 0) {
            ret = game_update_menu_confirm();
        } else {
            ret = game_update_menu_input();
        }
    }

    for (i = 0, color = game_menu_item_colors; i < 14; i++) {
        if (game_menu_item_mask & (1 << i)) {
            if (game_menu_cursor == i) {
                *color = (GXColor){0xFF, 0xF2, 0x00, 0xFF};
            } else if (game_color_equals_rgb(*color, (GXColor){0xFF, 0xF2, 0x00, 0xFF})) {
                color->b = 10;
            } else if (game_menu_disabled_mask & (1 << i)) {
                game_color_fade_to(color, (GXColor){0x80, 0x80, 0x80, 0x80});
            } else {
                game_color_fade_to(color, (GXColor){0xFF, 0xFF, 0xFF, 0x96});
            }
            color++;
        }
    }

    if (game_menu_confirm_shown != 0) {
        if (game_menu_confirm_cursor != 0) {
            game_menu_confirm_colors[1] = (GXColor){0xFF, 0xF2, 0x00, 0xFF};
            color = &game_menu_confirm_colors[0];
        } else {
            game_menu_confirm_colors[0] = (GXColor){0xFF, 0xF2, 0x00, 0xFF};
            color = &game_menu_confirm_colors[1];
        }
        game_color_fade_to(color, (GXColor){0xFF, 0xFF, 0xFF, 0x96});
    }

    if (game_menu_open_amount == 0.0f) {
        game_menu_open_amount = 0.01f;
    }
    if (ret != 0) {
        game_menu_cursor = -1;
    }
}
/* fzgx:end game_update_menu */

/* fzgx:begin car_status_check */
void car_status_check(struct CarStatusBody *car) {
    s32 sum;
    s32 flag;
    f32 frames;
    f32 t;
    MachineParameterRecord loc;

    flag = 0;
    if (game_is_paused() != 0) {
        return;
    }
    switch (game_submode) {
    case 41:
        break;
    default:
        return;
    }
    if (game_race_state.flags & 0x800) {
        return;
    }
    sum = game_scene_work->race_min;
    sum += game_scene_work->race_sec;
    sum += game_scene_work->race_ms;
    if (!(car->flags & 0x10000)) {
        car_get_machine_parameters(car->port, car->kind, &loc);
        if (game_racer_entrants[0] != NULL) {
            t = game_racer_entrants[0]->balance;
            t *= 0.01f;
            car_phys_apply_balance(&loc, t);
        } else {
            t = game_racer_balances[0];
            t *= 0.01f;
            car_phys_apply_balance(&loc, t);
        }
        if (loc.weight != car->mass) {
            flag = 1;
        }
        if (loc.grip_limit != car->grip_limit) {
            flag = 1;
        }
        if (loc.steer_torque != car->steer_torque) {
            flag = 1;
        }
        if (loc.slip_scale != car->slip_scale) {
            flag = 1;
        }
        if (loc.accel_power != car->accel_power) {
            flag = 1;
        }
        if (loc.top_speed_factor != car->top_speed_factor) {
            flag = 1;
        }
    } else if (sum == 0) {
        game_scene_work->race_min = car->progress->total_min;
        game_scene_work->race_sec = car->progress->total_sec;
        game_scene_work->race_ms = car->progress->total_ms;
        if (game_scene_work->race_min == 0 && game_scene_work->race_sec < 20) {
            flag = 1;
        }
        frames = game_scene_work->race_sec + game_scene_work->race_min * 60;
        frames *= 60.0f;
        frames += (((game_scene_work->race_ms) * (60.0f))) / 1000.0f;
        if (PPC_FABS(frames - car->progress->race_frames) > 20.0) {
            flag = 1;
        }
    }
#if VERSION != VERSION_JPN
    /* the Japanese executable makes the same checks and does nothing with the result */
    if (flag != 0) {
        game_race_state.mode = 6;
    }
#endif
}

/* Static helper: inlined five times in game_init. Its out-of-line copy registers the .bss table
   game_heap_free_sizes here, between 25C48 (car_status_check) and 25CA4 (game_init_stage), as retail has it. */
static void game_save_heap_free(u32 heap)
{
    game_heap_free_sizes[heap] = OSCheckHeap(heap);
}
/* fzgx:end car_status_check */

/* fzgx:begin game_init_stage */
static inline void *game_get_course_light_data(u8 id)
{
    BOOL special = FALSE;
    if (id == 5 || id == 0x15) {
        special = TRUE;
    }
    if (special) {
        return &light_scene_pair_course_05_21;
    }
    return background_course_lights[background_index_by_course[id]];
}

void game_init_stage(void)
{
    s16 a;
    s16 b;
    u32 t;
    void *lights;

    event_set_manager(game_draw_event_manager);
    lights = game_get_course_light_data(game_race_state.course_id);
    game_calc_light_event = event_set("GameCalcLight", GameCalcLight, lights, 5);
    lights = game_get_course_light_data(game_race_state.course_id);
    game_calc_light_late_event = event_set("GameCalcLight", GameCalcLight, lights, 0x18);
    game_car_calc_light_event = event_set("CarCalcLight", CarCalcLight, background_car_lights[background_index_by_course[game_race_state.course_id]], 0x10);
    event_set_manager(game_main_event_manager);
    game_stage_calc_event = event_set("StageCalc", (TaskCallback)StageCalc, NULL, 0x15);
    game_background_calc_event = event_set("BackGroundCalc", (TaskCallback)BackGroundCalc, NULL, 0x17);
    event_set_manager(game_draw_event_manager);
    game_fog_event = event_set("FogMain", (TaskCallback)FogMain, NULL, 4);
    game_stage_disp_event = event_set("StageDisp", (TaskCallback)StageDisp, NULL, 7);
    game_background_disp_event = event_set("BackGroundDisp", (TaskCallback)BackGroundDisp, NULL, 0xa);

    if (mode_current != 10 && mode_current != 12) {
        load_queue_set_aram_cursor(game_save_aram_cursors[1]);
        game_save_aram_cursors[4] = game_save_aram_cursors[1];
        game_wait_for_loads();
        if (game_faces_enabled != 0 && game_race_mode != 2) {
            face_preload(game_racer_colors);
        }
        load_queue_call(game_save_aram_cursor, &game_save_aram_cursors[5]);
    }

    scene_models_load(2);
    game_heap_report(__OSCurrHeap);
    t = OSSetCurrentHeap(game_race_sub_heap);
    stage_load(game_race_state.course_id);
    game_heap_report(__OSCurrHeap);
    OSSetCurrentHeap(t);

    sels_find_cup_course(game_race_state.course_id, &a, &b);
    if (a != -1) {
        game_course_records = &game_progress.courses[a][b];
    } else {
        game_course_records = &game_course_records_buffer;
        game_course_records->unread_cup_course_flag = 0;
    }

    game_reset_arrow_timers();
    event_set_manager(game_draw_event_manager);
    game_yajirushi_disp_event = event_set("yajirushi_disp", (TaskCallback)yajirushi_disp, NULL, 0x1c);
    phys_init();
    event_set_manager(game_draw_event_manager);
    game_phys_obj_disp_event = event_set("PhysObjDisp", (TaskCallback)PhysObjDisp, NULL, 9);
    game_phys_obj_post_disp_event = event_set("PhysObjPostDisp", (TaskCallback)PhysObjPostDisp, NULL, 0xb);
    game_phys_shadow_event = event_set("PhysShadowPreRend", (TaskCallback)PhysShadowPreRend, NULL, 0);
    event_set_manager(game_main_event_manager);
    game_phys_obj_calc_event = event_set("PhysObjCalc", (TaskCallback)PhysObjCalc, NULL, 8);
    game_heap_report(__OSCurrHeap);
    rep_memcard_init(game_draw_event_manager);
    game_heap_report(__OSCurrHeap);
    enemy_ctrl_init(car_get_body(0));
    event_set_manager(game_main_event_manager);
    event_set_create_mask(0x101);
    game_enemy_control_event = event_set("EnemyTotalControlMain", EnemyTotalControlMain, car_get_body(0), 2);
    event_clear_create_mask();

    game_heap_report(__OSCurrHeap);
    game_random_seed = rand15();
    game_going_next_stage = 0;
    game_going_to_settings = 0;
    game_race_state.flags &= ~0x4000;
    if (game_setup_callback != NULL) {
        game_setup_callback(&game_race_state);
    }
}
/* fzgx:end game_init_stage */

/* fzgx:begin game_request_exit */
/* game_request_exit: block-private types (p0b) */
/* GamePlayer: see GamePlayer */

void game_request_exit(void)
{
    s32 i;

    if (game_exit_requested == 0) {
        game_next_mode = game_race_state.next_game_mode;
        if (game_race_state.mode == 0) {
            for (i = 0; i < game_race_state.player_count; i++) {
                if (game_race_state.vs_points[i] != 0) {
                    game_save_vs_result();
                    break;
                }
            }
        }
        fade_begin(0, 0x1E, game_ui_event_manager);
        sound_fade_flags |= 0x2C;
        game_exit_requested = 1;
        if (game_race_state.mode == 0) {
            game_standings_reset_enabled = 1;
        }
        load_cancel_all();
        car_set_debug_enabled(0);
    }
}
/* fzgx:end game_request_exit */

/* fzgx:begin setting_gap */
/* setting_gap: block-private types (p0b) */
/* GamePlayer: see GamePlayer */

s32 game_restart_is_replay = 0;
s32 game_start_countdown_event = 0;
s32 game_starter_event = 0;
s32 game_starter_disp_event = 0;
s32 game_faces_active = 0;
s32 game_gap_countdown_frames = 0;
#if VERSION != VERSION_JPN
u8 game_restart_pending = 0;
#endif
s32 game_menu_blocked = 0;

/* The replay work release that setting_gap, next_stage_gap and GameRestart_gap share (retail holds one inlined copy in each). */
static inline void game_replay_release(void)
{
    TaskManager *manager;

    manager = event_get_manager();
    if ((game_race_state.flags & 0x00800000) && replay_state.task != 0) {
        if (replay_is_recording() != 0) {
            replay_add_goal_events();
        }
        event_set_manager(game_main_event_manager);
        event_remove(replay_state.task);
        replay_state.task = 0;
    }
    if (rumble_event_id != 0) {
        event_set_manager(game_main_event_manager);
        event_remove(rumble_event_id);
        RumbleEnd();
        rumble_event_id = 0;
    }
    if (game_race_state.flags & 0x00800000) {
        if (game_restart_is_replay != 0) {
            replay_set_mode(1);
        } else {
            replay_set_mode(0);
        }
    }
    event_set_manager(manager);
}

void setting_gap(void)
{
    GameStepFn func;
    u32 flags;

    if (--game_gap_countdown_frames == 0) {
        game_next_submode = 0x26;
        game_replay_release();
        camera_set_type(0, 0);
        phys_restart();
        ghost_setup_race(0);
        if (game_faces_active != 0) {
            event_set_manager(game_main_event_manager);
            if (game_face_event != -1) {
                event_remove(game_face_event);
                game_face_event = -1;
            }
            event_set_manager(game_draw_event_manager);
            if (game_face_disp_events[0] != -1) {
                event_remove(game_face_disp_events[0]);
                game_face_disp_events[0] = -1;
            }
            face_free_all();
            game_faces_active = 0;
        }
        game_race_state.race_frames = 0;
        if (game_race_exit_pending != 0) {
            func = game_race_state.race_exit;
            game_step_blocks_pause_menu = 0;
            if (func != NULL) {
                flags = func(&game_race_state);
                if (flags & 4) {
                    game_step_blocks_pause_menu = 1;
                }
                if (flags & 2) {
                    game_request_exit();
                }
                if (flags & 1) {
                    /* Retail skips the 3C08 clear by branching straight to the shared tail. */
                    goto keep;
                }
            }
            game_race_exit_pending = 0;
        }
    keep:
        if (game_race_state.mode == 1) {
            game_race_state.machine_stock--;
        }
        event_finish_current();
        sound_bgm_play(sound_streams->bgm, 0x2D);
#if VERSION != VERSION_JPN
        game_restart_pending = 0;
    } else {
        game_restart_pending = 1;
#endif
    }
}
/* fzgx:end setting_gap */

/* fzgx:begin next_stage_gap */
/* next_stage_gap: block-private types (p0b) */
/* GamePlayer: see GamePlayer */

static void game_goto_setting(void)
{
    TaskManager *manager;
    struct GameCar *car;

    if (game_exit_requested != 0) {
        return;
    }
    game_exit_requested = 1;
    fade_begin(0, 0x1E, game_ui_event_manager);
    game_restart_is_replay = 0;
    sound_fade_flags |= 0x2C;
    sprite_reset_objects();
    if (mode_current != 10 && mode_current != 12) {
        car = car_get_port_data((s8)car_get_own_player_index());
        if (car == NULL) {
            car = car_get_data(0);
        }
        bitmap_free_keep_heap(bitmap_chara_by_chara_id[sels_get_car_chara_id(car->kind)]);
        bitmap_free_keep_heap(0x97);
        bitmap_free_keep_heap(0x99);
        bitmap_load_to_heap(0x94, 1);
    }
    game_reset_arrow_timers();
    game_going_to_settings = 1;
    game_gap_countdown_frames = 0x3C;
    manager = event_set_manager(game_ui_event_manager);
    event_set("setting_gap", (TaskCallback)setting_gap, 0, 2);
    event_set_manager(manager);
}

void next_stage_gap(void)
{
    GameStepFn func;
    u32 flags;

    if (--game_gap_countdown_frames == 0) {
        game_next_submode = 0x25;
        game_replay_release();
        camera_set_type(0, 0);
        phys_restart();
        ghost_setup_race(0);
        if (game_faces_active != 0) {
            event_set_manager(game_main_event_manager);
            if (game_face_event != -1) {
                event_remove(game_face_event);
                game_face_event = -1;
            }
            event_set_manager(game_draw_event_manager);
            if (game_face_disp_events[0] != -1) {
                event_remove(game_face_disp_events[0]);
                game_face_disp_events[0] = -1;
            }
            face_free_all();
            game_faces_active = 0;
        }
        game_race_state.race_frames = 0;
        if (game_race_exit_pending != 0) {
            func = game_race_state.race_exit;
            game_step_blocks_pause_menu = 0;
            if (func != NULL) {
                flags = func(&game_race_state);
                if (flags & 4) {
                    game_step_blocks_pause_menu = 1;
                }
                if (flags & 2) {
                    game_request_exit();
                }
                if (flags & 1) {
                    /* Retail skips the 3C08 clear by branching straight to the shared tail. */
                    goto keep;
                }
            }
            game_race_exit_pending = 0;
        }
    keep:
        event_finish_current();
    }
}
/* fzgx:end next_stage_gap */

/* fzgx:begin GameRestart_gap */
/* GameRestart_gap: block-private types (p0b) */
/* GamePlayer: see GamePlayer */

static inline void game_save_prev_places(RaceState *gs)
{
    s32 i;
    GamePlayer *q;

    for (i = 0; i < gs->racer_count; i++) {
        q = &gs->players[i];
        q->prev_rank = q->rank;
    }
}

static void game_goto_next_stage(void)
{
    TaskManager *manager;
    struct GameCar *car;

    if (game_exit_requested != 0) {
        return;
    }
    game_exit_requested = 1;
    fade_begin(0, 0x1E, game_ui_event_manager);
    game_restart_is_replay = 0;
    sound_fade_flags |= 0x2C;
    sprite_reset_objects();
    if (mode_current != 10 && mode_current != 12) {
        car = car_get_port_data((s8)car_get_own_player_index());
        if (car == NULL) {
            car = car_get_data(0);
        }
        bitmap_free_keep_heap(bitmap_chara_by_chara_id[sels_get_car_chara_id(car->kind)]);
        bitmap_free_keep_heap(0x97);
        bitmap_free_keep_heap(0x99);
        bitmap_load_to_heap(0x94, 1);
    }
    game_reset_arrow_timers();
    game_going_next_stage = 1;
    game_gap_countdown_frames = 0x3C;
    manager = event_set_manager(game_ui_event_manager);
    event_set("next_stage_gap", (TaskCallback)next_stage_gap, 0, 2);
    event_set_manager(manager);
    game_save_prev_places(&game_race_state);
}

void GameRestart_gap(s32 is_replay)
{
    u32 old;
    s32 skip_course_view;
    GameStepFn func;
    u32 flags;

    if (--game_gap_countdown_frames == 0) {
        old = game_race_state.flags & 0x200;
        game_race_state.flags |= 0x200;
        skip_course_view = (game_race_state.flags & 0x201) != 0;
        game_race_state.flags &= ~0x200;
        game_race_state.flags |= old;
        game_next_submode = 0x27 + skip_course_view;
        game_replay_release();
        camera_set_type(0, 0);
        phys_restart();
        ghost_setup_race(is_replay);
        if (game_faces_active != 0) {
            event_set_manager(game_main_event_manager);
            if (game_face_event != -1) {
                event_remove(game_face_event);
                game_face_event = -1;
            }
            event_set_manager(game_draw_event_manager);
            if (game_face_disp_events[0] != -1) {
                event_remove(game_face_disp_events[0]);
                game_face_disp_events[0] = -1;
            }
            face_free_all();
            game_faces_active = 0;
        }
        game_race_state.race_frames = 0;
        if (game_race_exit_pending != 0) {
            func = game_race_state.race_exit;
            game_step_blocks_pause_menu = 0;
            if (func != NULL) {
                flags = func(&game_race_state);
                if (flags & 4) {
                    game_step_blocks_pause_menu = 1;
                }
                if (flags & 2) {
                    game_request_exit();
                }
                if (flags & 1) {
                    /* Retail skips the 3C08 clear by branching straight to the shared tail. */
                    goto keep;
                }
            }
            game_race_exit_pending = 0;
        }
    keep:
        if (is_replay == 0 && game_race_state.mode == 1) {
            game_race_state.machine_stock--;
        }
        event_finish_current();
#if VERSION != VERSION_JPN
        game_restart_pending = 0;
    } else {
        game_restart_pending = 1;
#endif
    }
}
/* fzgx:end GameRestart_gap */

/* fzgx:begin game_init_cars */
/* game_init_cars: block-private types (p0b) */
/* GamePlayer: see GamePlayer */

static void game_restart(s32 is_replay)
{
    TaskManager *manager;
    struct GameCar *car;

    if (game_exit_requested != 0) {
        return;
    }
    game_exit_requested = 1;
    fade_begin(0, 0x1E, game_ui_event_manager);
    game_restart_is_replay = is_replay;
    sound_fade_flags |= 0x2C;
    sprite_reset_objects();
    if (mode_current != 10 && mode_current != 12) {
        car = car_get_port_data((s8)car_get_own_player_index());
        if (car == NULL) {
            car = car_get_data(0);
        }
        bitmap_free_keep_heap(bitmap_chara_by_chara_id[sels_get_car_chara_id(car->kind)]);
        bitmap_free_keep_heap(0x97);
        bitmap_free_keep_heap(0x99);
        bitmap_load_to_heap(0x94, 1);
    }
    game_reset_arrow_timers();
    game_gap_countdown_frames = 0x3C;
    manager = event_set_manager(game_ui_event_manager);
    event_set("GameRestart_gap", (TaskCallback)GameRestart_gap, (void *)(intptr_t)is_replay, 2);
    event_set_manager(manager);
}

static void game_set_menu_port(void)
{
    if (game_race_state.player_count != 0) {
        game_menu_port = game_menu_ports[0];
    } else {
        game_menu_port = 0;
    }
}

void game_init_cars(void)
{
    s8 port_cars[4];
    u32 bits[4] = { 0x80000000, 0x40000000, 0x20000000, 0x10000000 };
    GameEntry *e;
    CarBody *res;
    MachineEntrant *sub;
    MachineRecord *record;
    int heap;
    s32 i;
    s16 port;
    GamePlayer *pl;
    s8 t;
    s32 k;

    car_get_port_cars(port_cars);
    for (i = 0; i < game_race_state.racer_count; i++) {
        e = &game_car_entries[i];
        car_init_load_entry(game_racer_cars[i], e);
        e->index = i;
        e->color = game_racer_colors[i];
        e->flags = game_racer_car_flags[i];
        e->lod_mask = car_get_load_lod_mask(1);
        port = -1;
        for (k = 0; k < 4; k++) {
            if (port_cars[k] == i) {
                port_cars[k] = -1;
                port = k;
            }
        }
        if (i < game_race_state.player_count) {
            if (game_race_state.player_count > 1) {
                e->lod_mask = car_get_load_lod_mask(2);
                switch (e->color) {
                case 1:
                    e->color = 0x10;
                    break;
                case 2:
                    e->color = 0x20;
                    break;
                case 4:
                    e->color = 0x40;
                    break;
                case 8:
                    e->color = 0x80;
                    break;
                }
            } else {
                e->lod_mask = car_get_load_lod_mask(0);
                e->flags |= bits[i];
            }
            if (port != -1) {
                record = game_get_machine_records_ptr() + port;
                parts_copy_from_record(e, record);
            }
        }
        if (game_race_state.player_count == 0) {
            if (i < game_demo_player_car_count || i == 0) {
                e->lod_mask = car_get_load_lod_mask(0);
                e->flags |= 0x80000000;
                e->color = 1;
            }
        }
    }
    heap = OSSetCurrentHeap(game_race_heap);
    res = car_init_bodies(game_main_event_manager, game_draw_event_manager, game_car_entries,
                     game_race_state.racer_count);
    game_heap_report(__OSCurrHeap);
    OSSetCurrentHeap(heap);
    for (i = 0; i < game_race_state.racer_count; i++) {
        pl = &game_race_state.players[i];
        pl->name = res[i].name;
        t = res[i].camera_slot;
        if (t != -1) {
            game_car_player_ports[t] = res[i].port;
        }
        game_race_state.standings[i] = i;
        game_race_state.records[i] = res[i].progress;
        pl->body = 0xFF;
        pl->cockpit = 0xFF;
        pl->booster = 0xFF;
        pl->stock_car = res[i].kind;
        pl->car = res[i].kind;
        pl->balance = game_racer_balances[i];
        pl->cleared_halfword_22 = 0;
        pl->place_points = 0;
        pl->cleared_halfword_8A = 0;
        pl->destroy_points = 0;
        pl->total_time_points = 0;
        pl->safe_driving_points = 0;
        pl->booster_points = 0;
        pl->max_speed_points = 0;
        pl->champion_points = 0;
        pl->target_time_points = 0;
        pl->cleared_halfword_9A = 0;
        pl->special_points = 0;
        if (game_race_state.mode == 2 && i == 0) {
            event_set_manager(game_main_event_manager);
            game_car_status_check_event = event_set("car_status_check", (TaskCallback)car_status_check, res, 0x1E);
        }
        sub = game_racer_entrants[i];
        if (sub != NULL) {
            pl->balance = sub->balance;
            if (sub->car >= 0x29) {
#if VERSION != VERSION_JPN
                t = res[i].port;
                if (t != -1)
#endif
                {
                    record = &game_machine_records[VERSION_SELECT(t, t, i)];
                    pl->stock_car = record->car;
                    pl->car = record->entrant.car;
                    pl->body = record->parts[0].id;
                    pl->cockpit = record->parts[1].id;
                    pl->booster = record->parts[2].id;
                }
            } else {
                pl->stock_car = pl->car = sub->car;
            }
        }
    }
}
/* fzgx:end game_init_cars */

/* fzgx:begin game_update_course_records */
/* game_update_course_records: block-private types (p0b) */

static void game_keep_goal_record(CarBody *racer)
{
    s8 slot = racer->camera_slot;

    if (slot != -1 && game_goal_record_max_speeds[slot] < 1.0f) {
        mem_util_copy(&game_goal_record_laps[slot], racer->progress, sizeof(CarProgress));
        game_goal_record_max_speeds[racer->camera_slot] = racer->max_speed;
        if (racer->destroy_count > 30) {
            game_goal_record_destroy_counts[racer->camera_slot] = 30;
        } else {
            game_goal_record_destroy_counts[racer->camera_slot] = racer->destroy_count;
        }
    }
}

/* the TU's .bss, addressed off one section base */

void game_update_course_records(u32 race_index) {
    GamePlayer *res = &game_race_state.players[0];
    u32 time = res->race_times[race_index];
    u32 lap = res->best_lap_times[race_index];
    u32 i;

    for (i = 0; i < 10; i++) {
        if (time < game_course_records->ranking[i].time) {
            break;
        }
    }
    game_new_ranking_place = i;

    for (i = 9; i > game_new_ranking_place; i--) {
        game_course_records->ranking[i] = game_course_records->ranking[i - 1];
    }

    if (game_new_ranking_place < 10) {
        game_course_records->ranking[game_new_ranking_place].time = time;
        game_course_records->ranking[game_new_ranking_place].lap = lap;
        game_course_records->ranking[game_new_ranking_place].speed = res->max_speeds[race_index];
        game_course_records->ranking[game_new_ranking_place].car = res->car;
        game_course_records->ranking[game_new_ranking_place].stock_car = res->stock_car;
        game_course_records->ranking[game_new_ranking_place].balance = res->balance;
        game_course_records->ranking[game_new_ranking_place].body = res->body;
        game_course_records->ranking[game_new_ranking_place].cockpit = res->cockpit;
        game_course_records->ranking[game_new_ranking_place].booster = res->booster;
    }

    if (lap < game_course_records->best_lap.time) {
        game_new_best_lap = 1;
        game_course_records->best_lap.time = lap;
        game_course_records->best_lap.lap = lap;
        game_course_records->best_lap.speed = res->max_speeds[race_index];
        game_course_records->best_lap.car = res->car;
        game_course_records->best_lap.stock_car = res->stock_car;
        game_course_records->best_lap.balance = res->balance;
        game_course_records->best_lap.body = res->body;
        game_course_records->best_lap.cockpit = res->cockpit;
        game_course_records->best_lap.booster = res->booster;
    } else {
        game_new_best_lap = 0;
    }

    if (game_course_records->max_speed < res->max_speeds[race_index]) {
        game_new_max_speed = 1;
        game_course_records->max_speed = res->max_speeds[race_index];
        game_course_records->max_speed_car = res->car;
        game_course_records->max_speed_stock_car = res->stock_car;
        game_course_records->max_speed_balance = res->balance;
        game_course_records->max_speed_body = res->body;
        game_course_records->max_speed_cockpit = res->cockpit;
        game_course_records->max_speed_booster = res->booster;
    } else {
        game_new_max_speed = 0;
    }

    game_race_state.new_record.lap = lap;
    game_race_state.new_record.speed = res->max_speeds[race_index];
    game_race_state.new_record.car = res->car;
    game_race_state.new_record.stock_car = res->stock_car;
    game_race_state.new_record.balance = res->balance;
    game_race_state.new_record.body = res->body;
    game_race_state.new_record.cockpit = res->cockpit;
    game_race_state.new_record.booster = res->booster;
    game_race_state.new_record.time = ((game_scene_work->race_min << 20) & 0xFF00000) | (game_scene_work->race_sec << 12) | game_scene_work->race_ms;

    ranking_alloc();
    ranking_load_course(race_select.course);
    if (game_new_ranking_place < 10) {
        ranking_set_has_new_record(1);
        ranking_set_new_record_index(game_new_ranking_place);
    } else {
        ranking_set_has_new_record(0);
        ranking_set_new_record_index(-1);
    }

    switch (ghost_get_staff_result()) {
    case 1:
        if (ghost_is_staff_ghost_beaten(game_race_state.course_id) == 0) {
            game_prize_message.tickets = 25;
            ghost_set_staff_ghost_beaten(game_race_state.course_id);
        }
        break;
    }

    if (ghost_is_staff_ghost_earned(game_race_state.course_id, time) & 0xFF) {
        if (ghost_is_staff_ghost_in_shop(game_race_state.course_id) == 0) {
            game_prize_message.staff_ghost = game_race_state.course_id;
            game_prize_message.tickets = 10;
        }
    }
}
/* fzgx:end game_update_course_records */

/* fzgx:begin game_open_result_menu */
/* game_open_result_menu: block-private types (p0b) */
/* GamePlayer: see GamePlayer */

static inline s32 game_is_final_gp_race(u8 mode)
{
    if (mode != 1) {
        return 0;
    }
    if (game_race_state.race_index < 4) {
        return 0;
    }
    return 1;
}

void game_open_result_menu(void)
{
    u32 flags;
    u8 mode;
    s32 r;

    flags = 0x2028;
    if (game_race_state.flags & 0x800000) {
        flags |= 0x180;
    }
    mode = game_race_state.mode;
    if (mode == 1) {
        if (game_is_final_gp_race(mode)) {
            flags |= 2;
            flags &= ~0x2000;
        } else {
            flags |= 4;
        }
        flags &= ~0x28;
    } else {
        flags |= 0x40;
        if (mode == 2) {
            flags |= 0x200;
        }
    }
    if (mode == 5) {
        flags &= ~0x180;
    }
    game_menu_cursor = -1;
    r = game_open_menu(flags, 2);
    game_menu_y = 0x1C2 - r;
    {
        f32 h = game_menu_width / 2.0f;
        game_menu_x = 620.0f - h;
    }
    game_confirm_box_y = 140.0f;
    game_set_menu_port();
    game_result_menu_opened = 1;
}
/* fzgx:end game_open_result_menu */

/* fzgx:begin game_update_retired_racer */
/* game_update_retired_racer: block-private types (p0b) */

/* one step of a player's countdown while out: cut to `start` once it is above `limit`, then count down */

static inline void game_update_retire_timer(CarBody *racer, u16 limit, u16 start) {
    s8 player = racer->camera_slot;
    u16 *timer;

    if (game_view_end_timers[player] > limit) {
        game_view_end_timers[player] = start;
        timer = &game_view_end_timers[racer->camera_slot];
#if VERSION == VERSION_JPN
        if (game_waited_view_end_timer == NULL) {
            game_waited_view_end_timer = timer;
            game_view_end_timer_from_goal = 0;
        } else if (*game_waited_view_end_timer == 0 || game_view_end_timer_from_goal == 0) {
            game_waited_view_end_timer = timer;
            game_view_end_timer_from_goal = 0;
        }
        game_ended_view_count++;
#else
        game_ended_view_count++;
        if (game_after_finish_frames == 0) {
            if (game_waited_view_end_timer == NULL) {
                game_waited_view_end_timer = timer;
                game_view_end_timer_from_goal = 0;
            } else if (*game_waited_view_end_timer == 0 || game_view_end_timer_from_goal == 0) {
                game_waited_view_end_timer = timer;
                game_view_end_timer_from_goal = 0;
            }
        }
#endif
    } else {
        game_view_end_timers[player] -= game_view_end_timers[player] != 0;
    }
}

void game_update_retired_racer(CarBody *racer, s32 port) {
    u8 mask;
    u8 cause;

    if (racer->camera_slot != -1) {
        mask = 1 << racer->camera_slot;
        cause = 0xFF;
        if (racer->flags & 0x10000000) {
            game_time_over_view_mask |= mask;
            cause = 2;
        } else if (racer->flags & 0x80) {
            game_energy_out_view_mask |= mask;
            cause = 0;
        } else if (racer->flags & 0x800) {
            game_course_out_view_mask |= mask;
            cause = 1;
        }
        switch (cause) {
        case 0:
            game_update_retire_timer(racer, 300, 300);
            break;
        case 1:
            game_update_retire_timer(racer, 300, 300);
            break;
        case 2:
            game_update_retire_timer(racer, 300, 300);
            break;
        default:
            game_update_retire_timer(racer, 60, 0);
            break;
        }
        if (game_race_mode != 5) {
            hud_flags[racer->camera_slot] = 0;
        }
    }
    if (port != -1) {
        game_retired_port_mask |= 1 << port;
        if (racer->flags2 & 0x10) {
            if (++racer->retired_rumble_timer > 60) {
                racer->retired_rumble_timer = 60;
                game_rumble_off_port_mask |= 1 << port;
            }
        }
    }
    if (racer->index < game_race_state.player_count) {
        racer->flags |= 0x08000000;
    }
    game_record_racer_result(racer);
}
/* fzgx:end game_update_retired_racer */

/* fzgx:begin game_check_racer_retired */
int game_check_racer_retired(CarBody* obj) {
    s32 cond;
    f32 lim;
    f32 fv;
    s32 flags;

    if (!(game_race_state.flags & 0x00008000)) {
        if (obj->flags & 0x08000000) {
            return 1;
        }
        if (obj->flags2 & 0x00000010) {
            return 1;
        }
        flags = obj->flags;
        if (flags & 0x00000800) {
            if (obj->camera_slot != -1) {
                game_result_hide_messages(obj->camera_slot);
            }
            return 1;
        }
        if (obj->flags & 0x00000080) {
            if (obj->camera_slot != -1) {
                game_result_hide_messages(obj->camera_slot);
            }
            if (game_race_state.mode != 5) {
                if ((obj->flags & 0x00000200) || obj->speed < 1.0f) {
                    return 1;
                }
            } else {
                return 1;
            }
        }
    }

    if ((game_race_state.flags & 0x00040000) && game_race_state.time_limit_frames == 0) {
        fv = obj->speed;
        if (game_time_limit_frame_counter < 0x12c) {
            lim = 1.0f;
        } else if (game_time_limit_frame_counter < 0x258) {
            lim = 10.0f;
        } else {
            lim = 100.0f;
            fv = 0.0f;
        }
        cond = (fv < lim);
        cond |= (obj->restart_timer != 0);
        if (obj->flags & 0x00000800) {
            cond = 1;
        }
        game_stopped_frames++;
        if (cond) {
            if (game_stopped_frames > 0x1e) {
                obj->flags |= 0x10000000;
                return 1;
            }
        }
    }

    if (((0x00080000) & game_race_state.flags)) {
        obj->flags |= 0x10000000;
        return 1;
    }
    if (!(obj->flags & 0x00010200) && game_after_finish_frames > 0x1a4) {
        return 1;
    }
    return 0;
}
/* fzgx:end game_check_racer_retired */

/* fzgx:begin game_record_racer_lap */
typedef struct LapTimeProgress {
    u8 pad_000[0x115];
    u8 rank;
    u8 pad_116[0x02];
    u32 lap;
    u8 pad_11C[0x58];
    u8 lap_time_min;
    u8 lap_time_sec;
    u16 lap_time_msec;
    u8 pad_178[0x5C];
    u8 best_lap_min;
    u8 best_lap_sec;
    u16 best_lap_msec;
    u8 pad_1D8[0x08];
    u8 total_min;
    u8 total_sec;
    u16 total_ms;
} LapTimeProgress;

void game_record_racer_lap(CarBody *racer, u32 port) {
    LapTimeProgress *progress;
    s32 camera_slot;
    u32 lap;
    u32 lap_time;
    u32 total_time;

    progress = (LapTimeProgress *)racer->progress;
    camera_slot = racer->camera_slot;
    lap_time = ((progress->lap_time_min << 20) | (progress->lap_time_sec << 12)) | progress->lap_time_msec;
    total_time = ((progress->total_min << 20) | (progress->total_sec << 12)) | progress->total_ms;
    lap = progress->lap;

    if (racer->camera_slot != -1) {
        if (lap == 1 && (game_race_state.flags & 0x10) == 0) {
            game_result_show_boost(camera_slot, game_main_event_manager);
        }
        if (lap == (game_race_state.lap_count - 1) && game_race_state.mode != 3) {
            TaskManager *a = game_main_event_manager;
            game_result_show_final_lap(racer->camera_slot, a);
        }
        hud_set_best_lap_time((u8)racer->camera_slot,
                   (((progress->best_lap_min << 20) | (progress->best_lap_sec << 12)) | progress->best_lap_msec));
        hud_start_lap_list_scroll(racer->camera_slot);
    }
    if ((s32)port != -1) {
        game_race_state.port_laps[port] = lap;
    }
    if (lap < 8) {
        game_race_state.players[racer->index].lap_times[lap] = lap_time;
    }
    if (racer->camera_slot != -1) {
        game_result_show_lap_time(racer->camera_slot, lap_time, lap, game_main_event_manager);
    }
    if (game_race_state.race_frames <= 0x50000 + 0x6ff4) {
#if VERSION != VERSION_JPN
        if ((racer->flags & 0x08000000) != 0) {
            total_time = 0;
        }
#endif
        if (progress->rank == 0) {
            if (lap > game_race_state.leader_laps_done) {
                game_race_state.leader_lap_end_times[(lap - 1) & 3] = total_time;
                game_race_state.leader_laps_done = lap;
                game_result_set_lap_leader(racer->camera_slot, total_time);
            }
        } else {
            if (progress->rank == 1) {
                if (lap > game_race_state.second_laps_done) {
                    game_race_state.second_lap_end_times[(lap - 1) & 3] = total_time;
                    game_race_state.second_laps_done = lap;
                    game_result_request_second_gap(game_main_event_manager);
                }
            }
            if (racer->camera_slot != -1) {
                game_result_show_leader_gap(racer->camera_slot, total_time, game_main_event_manager);
            }
        }
    }
}
/* fzgx:end game_record_racer_lap */

/* fzgx:begin game_update_racer */
/* game_update_racer: block-private types (p0b) */

static void game_goal_slot(CarBody *racer)
{
    s8 slot = racer->camera_slot;

    if (slot != -1) {
        u8 mask = 1 << slot;
        if (!(game_goal_view_mask & mask)) {
            game_goal_view_mask |= mask;
            game_keep_goal_record(racer);
            if (game_race_state.mode == 5) {
                game_view_end_timers[racer->camera_slot] = 180;
            } else {
                game_view_end_timers[racer->camera_slot] = 480;
            }
            if (!(racer->flags & 0x4000000)) {
                car_set_cpu_control(racer);
            }
            {
                u16 *timer = &game_view_end_timers[racer->camera_slot];
#if VERSION == VERSION_JPN
                game_waited_view_end_timer = timer;
                game_view_end_timer_from_goal = 1;
                game_ended_view_count++;
#else
                game_ended_view_count++;
                if (game_after_finish_frames == 0) {
                    game_waited_view_end_timer = timer;
                    game_view_end_timer_from_goal = 1;
                }
#endif
            }
            if (game_first_finished_camera_slot == -1) {
                game_first_finished_camera_slot = racer->camera_slot;
            }
            hud_flags[racer->camera_slot] = 0;
        } else {
            game_view_end_timers[slot] -= game_view_end_timers[slot] != 0;
        }
    }
}

static void game_goal_flag(CarBody *racer)
{
    if (!(game_race_state.flags & 0x800)) {
        game_car_goal_flags[racer->index] = 1;
    }
}

void game_update_racer(CarBody *racer) {
    s8 idx;
    s32 a;
    s32 b;
#if VERSION != VERSION_JPN
    s32 c;
#endif
    RacerStatus status;

    idx = racer->port;
    if (idx != -1 && !(game_race_state.flags & 0x800)) {
        status.flags = 0;
        status.engine_wave_index = racer->kind % 5;
        status.local_momentum_y = 0.0f;
        a = (racer->flags & 0x400) &&
            !(game_rumble_off_port_mask & (1 << idx));
        b = 0;
        if (a) {
            /* MWCC intrinsic __rlwnm: no C form emits retail's rlwnm (measured; owner 2026-12-04). */
            if ((PPC_RLWNM(memcard_game_data.rumble_mask, (32 - racer->port) & 31, 31, 31))) {
                b = 1;
            }
        }
#if VERSION != VERSION_JPN
        c = 0;
        if (b && game_submode != 42) {
            c = 1;
        }
#endif
        if (VERSION_SELECT(c, c, b)) {
            if (racer->flags & 0x8000) {
                status.flags |= 1;
            } else {
                status.flags &= ~1;
            }
            status.mass = racer->mass;
            status.speed = racer->speed;
            status.lateral_force = racer->lateral_force;
            status.angular_momentum_y = racer->angular_momentum.y;
            status.engine_speed = racer->engine_speed;
            if (racer->flags & 0x400040) {
                status.flags |= 8;
            }
            if (racer->flags & 0x10) {
                status.flags |= 4;
                status.local_momentum_y = racer->local_momentum_y;
            }
            if (racer->flags & 0x2800000) {
                status.flags |= 0x10;
            }
            if ((racer->surface_flags >> 29) & 1) {
                status.flags |= 0x20;
            }
            if (racer->flags & 0x80) {
                if (racer->flags & 0x40000000) {
                    status.flags |= 0x40;
                }
                if (!(racer->flags2 & 0x10) && racer->wreck_frames == 0xEF) {
                    status.flags |= 2;
                }
                status.flags |= 0x80;
            }
        } else {
            status.mass = 0.0f;
        }
        force_effect_set_car_state(racer->port, &status);
        force_effect_update(racer->port);
        if (game_race_state.mode == 2 && !(racer->flags & 0x10000)) {
            if (!(game_energy_at_control < racer->energy) &&
                100.0f == racer->energy && racer->boost_drain_timer != 0 &&
                !(racer->surface_flags & 0x8000000)) {
                racer->flags2 |= 0x40;
            }
        }
    }

    if (!(game_race_state.flags & 0x200000)) {
        s32 player = racer->port;

        if (racer->flags & 0x10000) {
            game_goal_slot(racer);
            if (player != -1) {
                u8 mask = 1 << player;
                if (!(game_finished_port_mask & mask)) {
                    RumbleSetUnlessRetired(player, (void *)5, 0);
                }
                game_finished_port_mask |= mask;
                game_race_state.port_laps[player] = game_race_state.lap_count;
                force_effect_reset(player);
            }
            game_goal_flag(racer);
            racer->flags |= 1;
            game_record_racer_result(racer);
        } else if (game_check_racer_retired(racer)) {
            game_update_retired_racer(racer, player);
        } else {
            CarProgress *info = racer->progress;
            if (!(racer->flags & 0x8000200) && (game_race_state.flags & 0x40000)) {
                u32 n = car_get_time_extension_gate_count(racer->index);
                u32 q;
                u32 rem;
                RaceState *sub = &game_race_state;
                if (sub->time_extension_gate_count < n) {
                    s32 v;
                    q = n >> 2;
                    rem = n & 3;
                    if (q >= sub->time_limit_laps) {
                        q = sub->time_limit_laps - 1;
                    }
                    v = game_race_state.time_limit_table[rem + 1] - game_race_state.time_extension_decrease * q * 60;
                    if (v < 0) {
                        v = 0;
                    }
                    if (v != 0) {
                        sub->time_extension_gate_count = n;
                        game_race_state.time_limit_frames += v;
                        if (racer->camera_slot != -1) {
                            game_result_show_time_extension(racer->camera_slot, game_main_event_manager);
                        }
                    }
                }
            }
            if (racer->flags & 0x40000) {
                game_record_racer_lap(racer, player);
            }
            if (racer->camera_slot != -1) {
                hud_set_lap_time((u8)racer->camera_slot,
                           info->lap_times[0].ms | ((info->lap_times[0].min << 20) | (info->lap_times[0].sec << 12)));
            }
        }

        if (game_race_state.mode == 2 && !(racer->flags & 0x10000)) {
#if VERSION != VERSION_JPN
            if (racer->flags2 & 0x40) {
                game_race_state.mode = 6;
            }
#endif
            game_energy_at_update = racer->energy;
        }
        if (racer->port != -1 && game_race_state.mode == 1) {
            u8 k = racer->destroy_count / 5;
            if (!(game_race_state.flags & 0x800) && game_race_state.destroy_bonus_stocks == 0) {
                u8 d = k - game_race_state.destroy_bonus_stocks;
                game_race_state.destroy_bonus_stocks = k;
                game_race_state.machine_stock += d;
                if (d) {
                    sound_se_play(0xA9092800);
                }
            }
        }
        if (!(game_race_state.flags & 0x20)) {
            u8 finished;
            u8 retired;
            RaceState *sub;
            s32 i;
            sub = &game_race_state;
            finished = game_finished_port_mask;
            sub->goal_player_count = 0;
            retired = game_retired_port_mask;
            sub->active_player_count = sub->player_count;
            for (i = 0; i < 4; i++) {
                u32 mask = 1 << i;
                if (finished & mask) {
                    sub->goal_player_count++;
                }
                if (retired & mask) {
                    sub->active_player_count--;
                }
            }
        }
    }
}
/* fzgx:end game_update_racer */

/* fzgx:begin game_control_racer */
/* game_control_racer: block-private types (p0b) */

#define GAME_MAIN_REL_GAME_TYPES_H

#define GAME_MAIN_REL_ADXT_STOP_TYPES_H

static inline f32 game_get_race_distance(CarProgress *t) {
 f32 distance=t->line_cross_count*t->course_length;
 return t->lap_distance+distance;
}

static void apply_handicap(MachineParameterRecord *in, CarBody *r, f32 diff) {
 if(diff>3000.0f) diff=3000.0f;
 diff*=0.00033333333f;
 in->top_speed_factor += (f32)(1.1f*diff);
 in->accel_power += (f32)(0.3f*diff);
 in->grip_limit += (f32)(0.3f*(in->grip_limit*diff));
 in->damage_scale -= (f32)(0.7f*(in->damage_scale*diff));
 in->boost_power += (f32)(0.2f*(in->boost_power*diff));
 r->boost_drain_scale=1.0f-(f32)(0.2f*diff);
}

void game_control_racer(CarBody *r) {
 MachineParameterRecord in;
 s32 freeze=0;
 s16 kind,port;
 s16 i;
 if (!(game_race_state.flags & 0x10) && r->progress->lap < 1) r->flags &= ~0x40;
 if(game_race_state.control_racer) game_race_state.control_racer(&game_race_state,r);
 if (game_race_state.time_limit_frames) r->flags &= ~0x10000000;
 if (game_race_state.mode==2) {
  if (!(r->flags & 0x10000) && (r->energy>100.0f || r->energy>game_energy_at_update)) r->flags2 |=0x40;
  game_energy_at_control=r->energy;
 }
 if ((game_race_state.flags&0x40000) && !game_race_state.time_limit_frames && !(r->flags&0x200)) {
  if(r->speed<1.0f) r->steer=0.0f;
  r->pitch=0.0f; r->brake=0.5f; r->slide=0.0f; r->accel=0.0f;
  r->flags &= 0xfff7dfff; r->flags &=0xfffdfff7; r->flags |=0x10000000;
 } else if ((game_race_state.flags&0x80) && !(r->flags&0x200)) {
  if(r->speed<1.0f) r->steer=0.0f;
  r->pitch=0.0f; r->brake=1.0f; r->slide=0.0f; r->accel=0.0f;
  r->flags &=0xfff7dfff; r->flags &=0xfffdfff7;
 } else if(game_submode<=40) {
  r->steer=0.0f; r->pitch=0.0f; r->slide=0.0f;
  if(game_race_state.flags&0x100) {
   freeze=1; if(!(r->flags&0x20000000)) r->accel=0.6f;
   r->brake=0.0f; r->flags &=0xfff7dfbf; r->flags &=0xfffdfff7;
  }
 } else if(game_race_state.flags&0x80000) {
  r->steer=0.0f; r->pitch=0.0f; r->brake=0.3f; r->slide=0.0f; r->accel=0.0f;
  r->flags &=0xfff7dfff; r->flags &=0xfffdfff7;
 }
#if VERSION != VERSION_JPN
 if(game_race_state.mode==2 && !(r->flags&0x10000) && (r->flags2&0x40)) game_race_state.mode=6;
#endif
 if(r->port!=-1 && game_countdown_started && !r->controller_kind) {
  if(game_race_state.flags&0x800000) {
   if(!replay_is_playing()) {
    r->controller_kind=pad_get_controller_kind(r->port);
    replay_state.controller_kinds[r->index]=r->controller_kind;
    replay_state.wheel_steering[r->index]=pad_wheel_steering_settings[r->index];
    pad_wheel_steering_on[r->index]=pad_wheel_steering_settings[r->index];
   } else {
    r->controller_kind=replay_state.controller_kinds[r->index];
    pad_wheel_steering_on[r->index]=replay_state.wheel_steering[r->index];
   }
  } else {
   pad_wheel_steering_on[r->index]=pad_wheel_steering_settings[r->index];
   r->controller_kind=pad_get_controller_kind(r->port);
  }
 } else if(!(game_race_state.flags&0x800) && game_countdown_started && r->port!=-1) {
  s8 controller_kind=pad_get_controller_kind(r->port);
  if(controller_kind && r->controller_kind!=controller_kind) {game_record_settings_changed=1; r->controller_kind=controller_kind;}
 }
 port=r->port; kind=r->kind;
 if(port==-1) {
  for(i=0;i<4;i++) {
   if(r->index==car_get_port_cpu_car_index(i)) {port=i;break;}
  }
 }
 car_get_machine_parameters(port,kind,&in);
 if(freeze && !(r->flags&0x4000000)) { r->accel_power=in.accel_power; r->top_speed_factor=in.top_speed_factor; }
 else {
  MachineEntrant *p=game_racer_entrants[r->index];
  if(p) { f32 v = p->balance; v *= 0.01f; car_phys_apply_balance(&in,v); }
  else { f32 v = game_racer_balances[r->index]; v *= 0.01f; car_phys_apply_balance(&in,v); }
 }
 if(game_race_state.flags&0x20000) {
  CarProgress *t=game_race_state.records[0];
  if(!(r->flags&0x4000200)) {
   apply_handicap(&in,r,game_get_race_distance(t)-game_get_race_distance(r->progress));
  }
 }
 if(!(r->flags&0x4000000) && !freeze) car_phys_set_params(r,&in);
 if(game_race_state.flags&0x8000) r->flags |=1;
 if(game_car_goal_flags[r->index] && game_submode==42) r->flags |=1;
}
/* fzgx:end game_control_racer */

/* fzgx:begin game_check_race_end */
int game_check_race_end(RaceState *race) {
    u8 count;
    u8 limit;
    u32 flags;

    if (game_exit_requested != 0) {
        return 0;
    }

    if (((flags = game_race_state.flags) & 0x800) != 0) {
        return 0;
    }

    switch (race->mode) {
    case 4:
        if (race->active_player_count == 0 || race->surviving_racer_count != 1) {
            /* Shared fallback is the irreducible default path. */
            goto fallback;
        }
        return 1;

    case 2:
        if (race->goal_player_count == 0) {
            /* Shared fallback is the irreducible default path. */
            goto fallback;
        }
        return 1;

    case 0:
    case 1:
    case 6:
        count = race->goal_player_count;
        if (count == 0) {
            /* Shared fallback is the irreducible default path. */
            goto fallback;
        }
        limit = race->active_player_count;
        if (limit <= count) {
            if (game_view_end_timer_from_goal != 0) {
                game_race_state.flags |= 0x10000;
            }
            return 1;
        }
        if (game_race_state.mode == 0 && (limit - count) <= 1) {
            game_after_finish_frames++;
            return 1;
        }
        break;

    default:
        break;
    }

fallback:
    if (game_race_state.player_count != 0) {
        if (game_race_state.active_player_count == 0) {
            return -1;
        }
    } else if (game_race_state.surviving_racer_count == 0) {
        return -1;
    }

    if ((flags & 0x04000000) == 0 && game_race_state.race_frames > 0x57030) {
        game_race_state.flags |= 0x80000;
        return -1;
    }
    return 0;
}
/* fzgx:end game_check_race_end */

/* fzgx:begin game_update_pause_menu */
/* game_update_pause_menu: block-private types (p0b) */
/* GamePlayer: see GamePlayer */

u32 game_submode_frames = 0;

void game_update_pause_menu(void)
{
    RaceState *gs;
    s32 code;
    s32 j;

    if (game_menu_open_amount > 0.0f) {
        for (j = 0; j < 4; j++) {
            force_effect_reset(j);
        }
    }
    game_update_menu();
    if (game_menu_kind != 0) {
        return;
    }
    if (!(game_race_state.flags & 0x800)) {
        game_pause_menu_open = 1;
    }
    code = -2;
    if (game_menu_kind == 0) {
        code = game_menu_choice;
    }
    if (code == -2) {
        return;
    }
    game_race_state.flags &= ~2;
    switch (code) {
    case 2:
        if (game_exit_requested != 0) {
            return;
        }
        game_save_race_result(1);
        game_race_state.next_game_mode = 0xE;
        game_request_exit();
        return;
    case 0x10:
        game_mission_display_state[0] = 1;
        if (game_menu_choice == -2) {
            return;
        }
        game_race_state.flags |= 2;
        for (j = 13; j > 0; j--) {
            if (game_menu_choice & (1 << j)) {
                game_menu_cursor = j;
                return;
            }
        }
        for (j = 0; j < 14; j++) {
            if (game_menu_item_mask & (1 << j)) {
                game_menu_cursor = j;
                return;
            }
        }
        return;
    case 4:
        game_goto_next_stage();
        return;
    case 8:
        game_restart(0);
        return;
    case 0x80:
        game_restart(1);
        return;
    case 0x20:
        game_goto_setting();
        return;
    case 0x40:
        if (game_exit_requested != 0) {
            return;
        }
        game_next_mode = 1;
        race_select.flags |= 0x20;
        fade_begin(0, 0x1E, game_ui_event_manager);
        sound_fade_flags |= 0x2C;
        game_exit_requested = 1;
        if (game_race_state.mode == 0) {
            game_standings_reset_enabled = 0;
        }
        car_set_debug_enabled(0);
        return;
    case 0x400:
        game_status_item_chosen = 1;
        return;
    case 0x800:
        {
            u8 i;

            gs = &game_race_state;
            for (i = 0; i < gs->player_count; i++) {
                game_keep_goal_record(car_get_body(i));
            }
        }
        game_next_submode = 0x2A;
        game_view_end_timers[0] = 0;
        game_goal_view_mask |= 1;
        game_finished_port_mask |= 1;
        game_paused = 0;
        game_race_state.flags |= 0x1000;
        game_first_finished_camera_slot = 0;
        ghost_request_state(4);
        return;
    case 0x1000:
        reset_force();
        return;
    case 0x2000:
        game_request_exit();
        return;
    case 0x100:
        replay_pack();
        rep_memcard_set_next_state(0);
        if (game_menu_choice == -2) {
            return;
        }
        game_race_state.flags |= 2;
        for (j = 13; j > 0; j--) {
            if (game_menu_choice & (1 << j)) {
                game_menu_cursor = j;
                return;
            }
        }
        for (j = 0; j < 14; j++) {
            if (game_menu_item_mask & (1 << j)) {
                game_menu_cursor = j;
                return;
            }
        }
        return;
    case 0x200:
        ghost_request_state(0xB);
        if (game_menu_choice == -2) {
            return;
        }
        game_race_state.flags |= 2;
        for (j = 13; j > 0; j--) {
            if (game_menu_choice & (1 << j)) {
                game_menu_cursor = j;
                return;
            }
        }
        for (j = 0; j < 14; j++) {
            if (game_menu_item_mask & (1 << j)) {
                game_menu_cursor = j;
                return;
            }
        }
        return;
    case 1:
    case 3:
        break;
    }
    if ((game_race_state.flags & 0x00800000) && !(game_race_state.flags & 0x800)) {
        replay_resume();
    }
    game_paused = 0;
    sound_enable_car_sounds();
}
/* fzgx:end game_update_pause_menu */

/* fzgx:begin start_countdown */
void start_countdown(u16 *timer) {
    s8 i;

    if (ghost_is_loading() != 0) {
        return;
    }
    if (!(game_race_state.flags & 0x800) && game_menu_cursor != -1) {
        return;
    }
    if (--*timer != 0) {
        if (*timer > 60 && *timer < 240) {
            event_set_level_skip_mask(0);
            game_race_state.flags |= 0x4000;
            if (game_race_state.flags & 0x800000) {
                if (*timer == 239) {
                    replay_start();
                    game_countdown_started = 1;
                }
            } else {
                game_countdown_started = 1;
            }
        }
        sound_countdown_play((u8)(*timer / 60));
    } else {
        event_finish_current();
        game_start_countdown_event = -1;
        event_set_manager(game_main_event_manager);
        if (game_starter_event != -1) {
            event_remove(game_starter_event);
            starter_exit();
        }
        game_starter_event = -1;
        event_set_manager(game_draw_event_manager);
        if (game_starter_disp_event != -1) {
            event_remove(game_starter_disp_event);
        }
        game_starter_disp_event = -1;
        if (game_race_state.flags & 0x10) {
            for (i = 0; i < game_race_state.player_count; i++) {
                s8 v = car_get_body(i)->camera_slot;
                if (v != -1) {
                    game_result_show_boost(v, game_main_event_manager);
                }
            }
        }
    }
}
/* fzgx:end start_countdown */

/* fzgx:begin game_pick_rival_cars */
void game_pick_rival_cars(s8 *arr, s8 start, s8 total, s32 from_select) {
    u64 mask = 0;
    s32 flag = 0;
    s16 r;
    s16 k;
    s16 j;
    s16 m;
    s16 i;
    s16 a;
    s16 b;
    s32 t;

    if (total > car_count_available_as_rival()) {
        flag = 1;
    }
    if (start == 0) {
        start = 1;
    }
    for (i = 0; i < start; i++) {
        mask |= 1ULL << sels_get_stock_car(arr[i]);
    }

    if ((from_select == 0 && game_race_state.mode == 1 && game_race_state.cup == 5) ||
        (from_select == 1 && race_select.mode == 1 && race_select.cup == 5)) {
        k = start;
        for (j = 0; j < 41; j++) {
            if ((car_get_kind_flags(j) & 0x10000000) && k < total) {
                if (flag ? 1 : (mask & (1ULL << j)) == 0) {
                    ((u32 *)game_racer_car_flags)[k] = 0;
                    arr[k] = j;
                    mask |= 1ULL << j;
                    k++;
                }
            }
        }
        for (m = 0; m < 30; m++) {
            a = rand15() % k;
            b = rand15() % k;
            if (a >= start && b >= start && a != b) {
                t = arr[a];
                arr[a] = arr[b];
                arr[b] = t;
            }
        }
        start = k;
    }

    for (k = start; k < total; k++) {
        do {
            r = rand15() % 41;
        } while ((flag ? 0 : (mask & (1ULL << r))) != 0 || car_is_available_as_rival(r) == 0);
        ((u32 *)game_racer_car_flags)[k] = 0;
        arr[k] = r;
        mask |= 1ULL << r;
    }
}
/* fzgx:end game_pick_rival_cars */

/* fzgx:begin game_preload_car_archives */
void game_preload_car_archives(void) {
    char path[32];
    s16 i;
    char name[32];
    s16 car;

    car = race_select.players[0].car;
    if (car > 40) {
        MachineRecord *record = game_get_machine_records_ptr();
        car = 50;
        if (!(record->flags & 0x40000000)) {
            car = record->car;
        }
    }
    game_preload_car_ids[0] = car;
    game_pick_rival_cars(game_preload_car_ids, 1, 30, 1);
    car_preload_crash_models();
    archive_change_dir("vehicle/");
    load_queue_file("carcmntex.tpl", 1);
    for (i = 0; i < 30; i++) {
        if (i == 0) {
            sprintf(path, "%s_p.arc.lz", car_get_file_name(game_preload_car_ids[i], name, 0));
        } else {
            sprintf(path, "%s_e.arc.lz", car_get_file_name(game_preload_car_ids[i], name, 0));
        }
        load_queue_file(path, 1);
    }
    archive_change_dir("..");
}
/* fzgx:end game_preload_car_archives */

/* fzgx:begin sound_init */
/* Inlined in retail game_mode_main (the only copy). Its place: .rodata E28 450.0f sits between the literals of game_control_racer
   and the table of sound_init. */
static void game_replay_menu_place(void)
{
    game_menu_y = 450.0f - game_menu_height;
    {
        f32 h;
        h = game_menu_width / 2.0f;
        game_menu_x = 620.0f - h;
    }
}

static const u16 sound_car_slot_values[4] = { 0, 1, 2, 3 };

static inline void sound_slot_pick(s32 i)
{
    if (game_race_state.player_count > i) {
        CarBody *racer = car_get_body(i);

        if (racer->mass <= 1100.0f) {
            sound_car_slots[i].engine_program = 4;
        } else if (racer->mass <= 1900.0f) {
            sound_car_slots[i].engine_program = 0;
        } else {
            sound_car_slots[i].engine_program = 5;
        }
    } else {
        sound_car_slots[i].engine_program = sound_car_slot_values[i];
    }
}

void sound_init(SoundStreams *obj)
{
    s8 i;

    if (obj != NULL) {
        if (obj->bgm == 0) {
            obj->bgm = ADXT_Create(2, obj->bgm_work, sizeof(obj->bgm_work));
        }
        if (obj->voice == 0) {
            obj->voice = ADXT_Create(2, obj->voice_work, sizeof(obj->voice_work));
        }
    }
    sound_send_system_command(0x10, 0xA0100000, 0x7F);
    sound_send_system_command(0x10, 0xA0110000, 0);
    SndSendControlChange(1, 0xF, 0xB0270000, 0x7F);
    for (i = 0; i < 4; i++) {
        sound_slot_pick(i);
        sound_send_track_command(i, 0xA5000000, sound_car_slots[i].engine_program);
    }
    sound_send_track_command(4, 0xA5000000, 10);
    sound_send_track_command(5, 0xA5000000, 9);
    sound_send_track_command(7, 0xA5000000, 6);
    sound_send_track_command(6, 0xA5000000, 7);
    for (i = 0; i < 16; i++) {
        sound_send_track_command(i, 0xA6000000, 0);
        sound_send_track_command(i, 0xA5100000, 0);
    }
    event_set_current_func(game_update_sound);
}
/* fzgx:end sound_init */

/* fzgx:begin game_update_sound */
void game_update_sound(void) {
    OSGetTick();
    sound_update_race();
    OSGetTick();
}
/* fzgx:end game_update_sound */

/* fzgx:begin game_free_sound */
void game_free_sound(void* context, int reason) {
    if (reason == 1) {
        game_free_sound_noop();
    }
}
/* fzgx:end game_free_sound */

/* fzgx:begin game_free_sound_noop */
// game_free_sound_noop: empty in retail (single blr).

void game_free_sound_noop(void) {
}
/* fzgx:end game_free_sound_noop */

/* fzgx:begin time_count_dec */
// Decrement the counter while the associated state is active.

void time_count_dec(u32* count) {
    if (game_is_paused() == 0) {
        switch (game_submode) {
        case 0x29:
            if ((game_race_state.flags & 0x00000800) == 0) {
                if (game_race_state.mode == 2) {
                    u32 value = -(*count);

                    if (game_race_state.dummy_frame_count != value) {
                        game_race_state.dummy_frame_count = value;
                    }
#if VERSION != VERSION_JPN
                    if (game_count_up_event == -1 ||
                        game_car_status_check_event == -1) {
                        game_race_state.mode = 6;
                    }
#endif
                }
                *count -= 1;
            }
            break;
        default:
            break;
        }
    }
}
/* fzgx:end time_count_dec */

/* fzgx:begin game_init_race_objects */
u8 game_first_title_demo = 1;
u8 game_rival_car_count = 0;

/* Static helper: inlined copies in game_init_race_objects and game_course_view_exit. Its strings (.data 644C..6480) sit before the
   strings of game_init_race_objects. */
static void game_add_car_events(void)
{
    u32 saved;

    saved = OSSetCurrentHeap(game_race_heap);
    burner_init();
    game_heap_report(__OSCurrHeap);
    event_set_manager(game_main_event_manager);
    event_set("Burner", (TaskCallback)Burner, 0, 10);
    event_set_manager(game_draw_event_manager);
    event_set("BurnerDisp", (TaskCallback)BurnerDisp, 0, 21);
    archive_set_saved_heap(saved);
    car_init_models(game_main_event_manager, game_draw_event_manager, game_car_entries, game_race_state.racer_count, 1);
    archive_take_saved_heap();
    car_create_update_event(&game_race_state, game_main_event_manager, game_update_racer);
    car_set_calc_callback(game_control_racer);
    OSSetCurrentHeap(saved);
    result_init();
    event_set_manager(game_main_event_manager);
    event_set("GameResultCtrl", (TaskCallback)GameResultCtrl, &game_race_state, 25);
    event_set_manager(game_draw_event_manager);
    event_set("GameResultDisp", (TaskCallback)GameResultDisp, &game_race_state, 28);
    event_set_manager(game_draw_event_manager);
    car_measure_lod_draw_times();
    event_set("SetAllCarLOD", (TaskCallback)SetAllCarLOD, 0, 1);
}

static void game_set_rival_cars_from_grid(void) {
    s32 i;

    for (i = game_player_car_count; i < game_race_state.racer_count; i++) {
        game_racer_cars[i] = game_grid_slots[i].car;
        game_racer_colors[i] = 0x10;
    }
}

s8 game_course_view_exited = 0;
uintptr_t game_race_heap_block = 0;

static inline void game_reset_race_counts(void) {
    s32 i;

    game_race_state.surviving_racer_count = game_race_state.racer_count;
    game_race_state.goal_player_count = game_race_state.goal_racer_count = i = 0;
    game_race_state.mode = game_race_mode;
    game_race_state.active_player_count = game_race_state.player_count;
    for (; i < game_race_state.racer_count; i++) {
        game_race_state.rank_order[i] = i;
    }
}

void game_init_race_objects(void) {
    u8 *port;
    s32 i;
    s32 random;
    u32 size;

    game_race_state.player_count = game_player_car_count;
    if (game_race_state.racer_count > 30) {
        game_race_state.racer_count = 30;
    } else if (game_player_car_count > game_race_state.racer_count) {
        game_race_state.racer_count = game_player_car_count;
    }
    game_reset_race_counts();
    if (mode_current == 12 || mode_current_submode == 160) {
        for (i = 0, port = game_menu_ports; i < game_player_car_count; port++, i++) {
            car_set_port_and_camera_slot(i, *port, i);
        }
        game_set_rival_cars_from_grid();
    } else {
        if (game_player_car_count) {
            for (i = 0, port = game_menu_ports; i < game_player_car_count; port++, i++) {
                car_set_port_and_camera_slot(i, *port, i);
            }
        } else {
            car_set_port_and_camera_slot(0, -1, 0);
            if (mode_current == 2) {
                game_racer_cars[0] = 6;
            } else if (mode_current == 10) {
                if (game_first_title_demo) {
                    game_racer_cars[0] = 6;
                    game_first_title_demo = 0;
                } else {
                    random = rand15();
                    game_racer_cars[0] = random % game_race_state.racer_count;
                }
            } else {
                random = rand15();
                game_racer_cars[0] = random % game_race_state.racer_count;
            }
            game_racer_colors[0] = 0x10;
            game_racer_balances[0] = 50;
        }
        if (mode_current == 2 && game_race_mode == 1) {
            mem_util_copy(game_racer_cars, game_preload_car_ids, 30);
        } else {
            game_pick_rival_cars(game_racer_cars, game_player_car_count + game_rival_car_count, game_race_state.racer_count, 0);
        }
    }
    game_init_cars();
    game_heap_report(__OSCurrHeap);
    if (game_race_state.player_count < 2 && mode_current != 10 && mode_current != 12) {
        game_faces_enabled = 1;
    } else {
        game_faces_enabled = 0;
    }
    effect_init();
    event_set_manager(game_main_event_manager);
    game_count_up_event = event_set("dummy_count_up", (TaskCallback)dummy_count_up, &game_race_state.dummy_frame_count, 13);
    if (!(game_race_state.flags & 0x1000000)) {
        event_set_manager(game_main_event_manager);
        event_set("Effect", (TaskCallback)Effect, 0, 11);
        event_set_manager(game_draw_event_manager);
        event_set("EffectDispBefore", (TaskCallback)EffectDispBefore, 0, 0);
        event_set_manager(game_draw_event_manager);
        event_set("EffectDisp", (TaskCallback)EffectDisp, 0, 22);
        event_set_manager(game_draw_event_manager);
        event_set("EffectDispAfter", (TaskCallback)EffectDispAfter, 0, 27);
    }
    if (mode_current != 10 && mode_current != 12) {
        check_reset();
        event_set_manager(game_main_event_manager);
        event_set("Check", (TaskCallback)Check, 0, 12);
        event_set_manager(game_draw_event_manager);
        event_set("CheckDisp", (TaskCallback)CheckDisp, 0, 22);
        game_heap_report(__OSCurrHeap);
    }
    size = light_calc_buf_size(32, 32, 64);
    game_light_buffer = alloc_from_heap(__OSCurrHeap, size, "game.c", VERSION_SELECT(6063, 6076, 6016));
    light_init_buf(game_light_buffer);
    event_set_manager(game_draw_event_manager);
    event_set("LightMain", (TaskCallback)LightMain, game_light_buffer, 3);
    game_heap_report(__OSCurrHeap);
    event_set_manager(game_draw_event_manager);
    event_set("DrawOrdSys", (TaskCallback)DrawOrdSys, 0, 25);
    event_set("FogOff", (TaskCallback)FogOff, 0, 29);
    camera_set_wide_pers_level(1);
    camera_manager_create(game_main_event_manager, game_draw_event_manager);
    camera_set_type(3, 0);
    game_heap_report(__OSCurrHeap);
    background_start();
    if (mode_current == 10 || (mode_current == 2 && game_race_mode == 1)) {
        game_add_car_events();
    }
    game_stage_objects_initialized = 1;
    game_pause_menu_open = 0;
    game_going_next_stage = 0;
    game_going_to_settings = 0;
    game_restart_is_replay = 0;
    game_reopen_pause_menu = 0;
    game_course_view_exited = 0;
    event_set_manager(game_ui_event_manager);
    event_set("game_menu_disp", (TaskCallback)game_menu_disp, 0, 30);
    game_init_menu_widget(&game_confirm_widget);
    game_confirm_widget.flags &= ~1;
    event_set("GameMenuWidgetDisp", (TaskCallback)GameMenuWidgetDisp, &game_confirm_widget, 30);
    game_reset_prize_message();
    event_set("disp_fail_record", (TaskCallback)disp_fail_record, 0, 1);
}
/* fzgx:end game_init_race_objects */

/* fzgx:begin game_reset_race */
/* game_reset_race: block-private types (p0b) */

void game_reset_race(void) {
    s32 i;

    live_camera_bgm_reset_request = 1;
    stage_reset();
    camera_reset_all_views();
    background_start();
    effect_reset();
    car_reset_flash_timers();
    burner_reset_all();
    game_countdown_started = 0;
    game_goal_view_mask = 0;
    game_finished_port_mask = 0;
    game_energy_out_view_mask = 0;
    game_course_out_view_mask = 0;
    game_retired_port_mask = 0;
    game_time_over_view_mask = 0;
    for (i = 0; i < 4; i++) {
        game_view_end_timers[i] = 0xFFFF;
        game_goal_record_max_speeds[i] = 0.0f;
        game_race_state.port_laps[i] = 0;
    }
    for (i = 0; i < 3; i++) {
        game_race_state.leader_lap_end_times[i] = 0;
        game_race_state.second_lap_end_times[i] = 0;
    }
    game_race_state.leader_laps_done = 0;
    game_race_state.second_laps_done = 0;
    game_race_state.course_map_mark_mask = 0;
    game_race_state.flags &= 0xFFF7BF59;
    game_result_reset();
    result_mode = 0;
    if (!(game_race_state.flags & 0x800)) {
        game_init_race_standings();
    }
    for (i = 0; i < game_race_state.racer_count; i++) {
        game_race_state.rank_order[car_get_rank(i)] = i;
    }
    if (!(game_race_state.flags & 0x800)) {
        for (i = 0; i < game_race_state.racer_count; i++) {
            game_car_goal_flags[i] = 0;
        }
    }
}
/* fzgx:end game_reset_race */

/* fzgx:begin game_setup_race_start */
/* game_setup_race_start: block-private types (p0b) */
/* GamePlayer: see GamePlayer */

void game_setup_race_start(void)
{
    u32 result;
    RaceState *st;

    game_wait_for_loads();
    if (mode_current != 10 && mode_current != 12) {
        load_queue_set_aram_cursor(game_save_aram_cursors[5]);
    }
    game_rand_seed = game_random_seed ^ 0xCAE87FB5;
    if (game_faces_enabled != 0) {
        game_faces_active = 1;
        face_init();
        if (game_face_event == -1) {
            event_set_manager(game_main_event_manager);
            game_face_event = event_set("Face", (TaskCallback)Face, 0, 0xC);
        }
        if (game_face_disp_events[0] == -1) {
            event_set_manager(game_draw_event_manager);
            game_face_disp_events[0] = event_set("FaceDisp", (TaskCallback)FaceDisp, 0, 0);
        }
        face_get_heap();
    }
    rumble_event_id = 0;
    if (game_race_state.flags & 0x00800000) {
        if (mode_current != 10 && mode_current != 12 && replay_is_playing() == 0) {
            event_set_manager(game_main_event_manager);
            RumbleInit();
            rumble_event_id = event_set("RumbleMain", (TaskCallback)RumbleMain, 0, 0x1F);
        }
    } else if (mode_current != 10 && mode_current != 12) {
        event_set_manager(game_main_event_manager);
        RumbleInit();
        rumble_event_id = event_set("RumbleMain", (TaskCallback)RumbleMain, 0, 0x1F);
    }
    game_race_state.flags &= ~0x800;
    if (game_race_state.flags & 0x00800000) {
        if (replay_is_playing() != 0) {
            game_race_state.flags |= 0x800;
            if (mode_current == 12) {
                game_first_finished_camera_slot = 0;
            }
            camera_set_type(1, game_first_finished_camera_slot);
        } else {
            game_race_state.flags &= ~0x1800;
            game_ghost_too_big = 0;
        }
    } else {
        game_race_state.flags &= ~0x1800;
    }
    event_set_manager(game_main_event_manager);
    car_reset_cpu_drivers();
    car_restore_all_player_control();
    st = &game_race_state;
    if (st->race_index != 0) {
        car_set_grid_race_state(st);
    } else {
        car_set_grid_race_state(NULL);
    }
    if (!(game_race_state.flags & 0x100)) {
        car_place_on_start_grid();
    } else {
        car_place_on_start_grid_at_speed(1000.0f);
    }
    game_step_blocks_pause_menu = 0;
    if (game_race_state.race_setup != NULL) {
        result = game_race_state.race_setup(&game_race_state);
        if (result & 4) {
            game_step_blocks_pause_menu = 1;
        }
        if (result & 2) {
            game_request_exit();
        }
        if (result & 1) {
            return;
        }
    }
    if (!(game_race_state.flags & 0x100)) {
        car_set_all_start_hold();
    }
    game_reset_race();
    if (game_faces_enabled != 0) {
        face_load_all();
        game_heap_report(__OSCurrHeap);
    }
    game_time_count_counter = 0;
    game_record_settings_changed = 0;
    game_race_end_reached = 0;
    game_stopped_frames = 0;
    game_start_countdown_event = -1;
    game_starter_event = -1;
    game_starter_disp_event = -1;
    game_paused = 0;
    game_exit_requested = 0;
    game_menu_cursor = -1;
    game_restart_is_replay = 0;
    game_ended_view_count = 0;
    game_waited_view_end_timer = 0;
    game_view_end_timer_from_goal = 0;
    game_first_finished_camera_slot = -1;
    game_last_view_end_timer = 0xFFFF;
    game_menu_blocked = 0;
    game_menu_open_amount = 0.0f;
    game_time_limit_frame_counter = 0;
    game_after_finish_frames = 0;
    game_energy_at_control = 100.0f;
    game_energy_at_update = 100.0f;
    game_scene_work->race_min = 0;
    game_scene_work->race_sec = 0;
    game_scene_work->race_ms = 0;
    game_rumble_off_port_mask = 0;
    mode_set_draw_before_exit(1);
    game_race_state.flags &= 0xFFF7BF59;
    game_race_state.surviving_racer_count = game_race_state.racer_count;
    game_race_state.goal_racer_count = 0;
    game_race_state.goal_player_count = 0;
    game_race_state.active_player_count = game_race_state.player_count;
    game_race_state.time_limit_frames = game_race_state.time_limit_table[0];
    game_race_state.time_extension_gate_count = 0;
    game_race_state.destroy_bonus_stocks = 0;
    game_race_state.race_frames = 0;
    game_race_state.start_time = OSGetTime();
    game_race_state.dummy_frame_count = 0;
    if (game_race_state.mode != 1) {
        st->race_index = 0;
    }
    if (!(game_race_state.flags & 1)) {
        event_set_manager(game_main_event_manager);
        if (!(game_race_state.flags & 0x100)) {
            event_set_level_skip_mask(0x2C0);
        } else {
            event_set_level_skip_mask(0);
        }
    }
    enemy_ctrl_set_enabled(1);
    fade_begin(1, 0x1E, game_ui_event_manager);
}
/* fzgx:end game_setup_race_start */

/* fzgx:begin game_init */
/* game_init: block-private types (p0b) */

s32 game_submode_timer = 0;

void game_init(void) {
    int heap;
    s16 mode;

    game_initialized = 1;
    fade_clear_active();
    game_wait_for_loads();
    mode = mode_current;
    if (mode != 10 && mode != 12 && (mode != 2 || game_race_mode != 1)) {
        load_free_unlocked_slots();
    }
    game_immediate_exit_requested = 0;
    if (game_is_hosted == 0) {
        game_main_heap = alloc_recreate_main_heap();
        mode_current_submode = 0x24;
    } else {
        game_main_heap = __OSCurrHeap;
    }
    heap = game_main_heap;
    game_save_heap_free(heap);
    debug_text_clear();
    game_main_event_manager = alloc_from_heap(__OSCurrHeap, 0x215C, "game.c", VERSION_SELECT(6545, 6558, 6498));
    game_draw_event_manager = alloc_from_heap(__OSCurrHeap, 0x161C, "game.c", VERSION_SELECT(6546, 6559, 6499));
    game_ui_event_manager = alloc_from_heap(__OSCurrHeap, TASK_MANAGER_SIZE(20), "game.c", VERSION_SELECT(6547, 6560, 6500));
    event_init(game_ui_event_manager, 20);
    event_init(game_main_event_manager, 200);
    event_set_level_skip_mask(0x2C0);
    event_init(game_draw_event_manager, 120);
    game_heap_report(__OSCurrHeap);
    scene_models_load_effects();
    game_heap_report(__OSCurrHeap);
    if (game_race_mode == 1) {
        game_capture_buffer_size = (GXGetTexBufferSize(320, 224, 1, 0, 0) + 0x1F) & ~0x1F;
        game_capture_buffer = (void *)alloc_from_heap(__OSCurrHeap, game_capture_buffer_size, "game.c", VERSION_SELECT(6564, 6577, 6517));
        DCInvalidateRange(game_capture_buffer, game_capture_buffer_size);
    }
    heap = alloc_get_system_heap();
    game_save_heap_free(heap);
    event_set_manager(game_main_event_manager);
    sound_scene_begin();
    game_sound_init_event = event_set("sound_init", (TaskCallback)sound_init, sound_streams, 5);
    event_set_free_func(game_sound_init_event, game_free_sound);
    alloc_get_system_heap();
    if (game_race_mode == 5) {
        game_first_sub_heap_size = game_chapter_first_sub_heap_extra[story_progress.chapter] + 0x630000;
    } else if (game_race_mode == 0) {
        game_first_sub_heap_size = 0xA00000;
    } else {
        game_first_sub_heap_size = 0x630000;
    }
    game_first_sub_heap_block = (uintptr_t)alloc_zeroed_from_heap(__OSCurrHeap, game_first_sub_heap_size, "game.c", VERSION_SELECT(6596, 6609, 6549));
    heap = game_race_sub_heap =
        OSCreateSubHeap((void *)game_first_sub_heap_block, (void *)(game_first_sub_heap_block + game_first_sub_heap_size));
    game_heap_report(__OSCurrHeap);
    game_save_heap_free(heap);
    if (mode_current_submode == 0xA0 || mode_current_submode == 0xA2) {
        game_race_heap_size = 0x480CC0;
    } else if (mode_current_submode == 0xA3) {
        game_race_heap_size = 0x300880;
    } else if (game_race_mode == 0) {
        game_race_heap_size = 0x231100;
    } else if (game_race_mode == 2) {
        game_race_heap_size = 0x190440;
    } else if (game_race_mode == 5) {
        game_race_heap_size = game_chapter_race_heap_extra[story_progress.chapter] + 0x601100;
    } else {
        game_race_heap_size = 0x601100;
    }
    game_race_heap_block = (uintptr_t)alloc_from_heap(__OSCurrHeap, game_race_heap_size, "game.c", VERSION_SELECT(6626, 6639, 6579));
    heap = game_race_heap =
        OSCreateSubHeap((void *)game_race_heap_block, (void *)(game_race_heap_block + game_race_heap_size));
    game_heap_report(__OSCurrHeap);
    game_save_heap_free(heap);
    get_perspective(&game_saved_fov, &game_saved_aspect, &game_saved_near,
               &game_saved_far);
    face_create_heap();
    game_heap_report(__OSCurrHeap);
    heap = face_get_heap();
    game_save_heap_free(heap);
    face_get_heap();
    mode = mode_current;
    if (mode == 12) {
        bitmap_load(150);
    } else {
        load_mode_bitmaps(mode);
    }
    game_heap_report(__OSCurrHeap);
    game_count_up_event = -1;
    game_car_status_check_event = -1;
    game_paused = 0;
    game_stage_objects_initialized = 0;
    game_menu_cursor = -1;
    game_next_mode = -1;
    hud_init();
    game_gameover_started = 0;
    game_menu_blocked = 0;
    game_countdown_started = 0;
    game_menu_open_amount = 0.0f;
    game_menu_confirm_fade = 0.0f;
    game_time_limit_frame_counter = 0;
    game_after_finish_frames = 0;
    game_race_exit_pending = 0;
    game_menu_widget = 0;
    game_ghost_too_big = 0;
    game_race_end_reached = 0;
    game_stopped_frames = 0;
    game_scene_work->race_min = 0;
    game_scene_work->race_sec = 0;
    game_scene_work->race_ms = 0;
#if VERSION != VERSION_JPN
    game_restart_pending = 0;
#endif
    game_race_state.race_update = NULL;
    game_race_state.race_setup = NULL;
    game_race_state.race_start_init = NULL;
    game_race_state.race_start_main = NULL;
    game_race_state.race_main = NULL;
    game_race_state.race_result_main = NULL;
    game_race_state.fail_result_main = NULL;
    game_race_state.race_exit = NULL;
    game_race_state.race_update_paused = NULL;
    game_race_state.check_race_end = game_check_race_end;
    game_race_state.race_index = 0;
    game_race_state.machine_stock = game_class_machine_stocks[game_get_class()];
    game_submode = -1;
    game_ended = 0;
    switch (game_race_mode) {
    case 3:
        game_race_state.flags |= 0x04008050;
        break;
    case 4:
        game_race_state.flags |= 0x40;
        break;
    case 1:
    case 2:
        game_race_state.flags |= 0x00800000;
        break;
    }
    if (game_time_limit_set != 0) {
        game_race_state.flags |= 0x40000;
    } else {
        game_race_state.time_limit_frames = 0;
        game_race_state.time_limit_table[1] = 0;
        game_race_state.time_limit_table[2] = 0;
        game_race_state.time_limit_table[3] = 0;
        game_race_state.time_limit_table[4] = 0;
        game_race_state.time_extension_decrease = 0;
    }
    if (game_race_state.mode != 0 || game_standings_reset_enabled != 0) {
        game_reset_standings();
    }
    game_standings_reset_enabled = 1;
    game_race_state.flags |= game_start_flags;
    if (mode_current_submode == 0xA2) {
        game_race_state.flags |= 0x01000000;
    }
    if ((game_race_state.flags & 0x00800000) && game_player_car_count != 0 &&
        game_race_mode != 5) {
        replay_alloc(game_player_car_count, game_menu_ports);
        if (mode_current == 12 || mode_current_submode == 0xA0) {
            replay_set_mode(1);
            game_replay_event_reader();
        } else {
            replay_set_mode(0);
        }
    }
    game_heap_report(__OSCurrHeap);
    av_file_change_dir("game");
    av_file_change_dir("..");
    if (game_is_hosted == 0) {
        game_race_state.flags |= 0x100000;
    }
    game_race_state.flags &= game_start_flags_keep_mask;
    game_init_race_objects();
    /* first phase request: 0x28 race start or 0x27 course view, else 0x25 course intro */
    if (game_race_state.player_count == 0 || game_race_mode != 1) {
        game_init_stage();
        if (game_race_state.flags & 0x201) {
            game_next_submode = 0x28;
        } else {
            game_next_submode = 0x27;
        }
    } else {
        game_next_submode = 0x25;
        game_going_to_settings = 1;
    }
    ghost_load(game_main_event_manager, game_draw_event_manager, game_race_mode,
               game_race_state.course_id);
    if (game_race_mode == 5) {
        game_get_race_heap();
    } else {
        game_heap_report(__OSCurrHeap);
    }
    game_reset_capture_count();
    event_set_manager(game_ui_event_manager);
    event_set("time_count_dec", (TaskCallback)time_count_dec, &game_time_count_counter, 2);
}
/* fzgx:end game_init */

/* fzgx:begin game_set_machine_record */
// Stores the garage machine of one player.

void game_set_machine_record(u8 index, void *record) {
    mem_util_copy(&game_machine_records[index & 0xFF], record, sizeof(MachineRecord));
}
/* fzgx:end game_set_machine_record */

/* fzgx:begin game_get_machine_records_ptr */
MachineRecord *game_get_machine_records_ptr(void) {
    return game_machine_records;
}
/* fzgx:end game_get_machine_records_ptr */

/* fzgx:begin game_clear_machine_records */
void game_clear_machine_records(void) {
    mem_util_set(game_machine_records, 0, sizeof(game_machine_records));
}
/* fzgx:end game_clear_machine_records */

/* fzgx:begin game_mode_main */
/* game_mode_main: block-private types (p0b) */
/* GamePlayer: see GamePlayer */

static inline s32 game_can_open_menu(void)
{
    if (game_submode >= 0x2A) {
        return 0;
    }
    if (game_submode < 0x28) {
        return 0;
    }
    if (game_exit_requested != 0 || game_menu_blocked != 0) {
        return 0;
    }
    if (game_menu_open_amount > 0.0f) {
        return 0;
    }
    if (ghost_is_saving() != 0 || rep_memcard_is_busy() != 0) {
        return 0;
    }
#if VERSION != VERSION_JPN
    if (game_race_state.flags & 0x08000000) {
        return 0;
    }
#endif
    if ((game_race_state.flags & 0x800) && game_submode <= 0x28) {
        return 0;
    }
    if (game_is_start_pressed() == 0) {
        if (game_race_state.flags & 0x400) {
            if (game_is_a_pressed() == 0) {
                return 0;
            }
        } else {
            return 0;
        }
    }
    return 1;
}

static inline void game_set_menu_port_from_pad(void)
{
    s32 i;
    if (game_race_state.player_count != 0) {
        for (i = 0; i < game_race_state.player_count; i++) {
            if (PAD_BIT(pad_buttons[game_menu_ports[i]].pressed.buttons, 12)) {
                game_menu_port = game_menu_ports[i];
                break;
            }
        }
    } else {
        for (i = 0; i < 4; i++) {
            if (PAD_BIT(pad_buttons[i].pressed.buttons, 12)) {
                game_menu_port = i;
                break;
            }
        }
    }
}

static inline u32 game_get_pause_menu_items(void)
{
    u32 f;
    f = 0x2029;
    switch (game_race_state.mode) {
    case 1:
        if (game_race_state.flags & 0x1000) {
            if (game_race_state.race_index < 4) {
                f |= 4;
            } else {
                f |= 2;
                f &= ~0x2000;
            }
            f &= ~0x28;
        }
        break;
    case 2:
        if (game_race_state.mode == 2) {
            f |= 0x200;
        }
    default:
        f |= 0x40;
        break;
    }
    if (game_race_state.flags & 0x00800000) {
        f |= 0x180;
    }
    return f;
}

#if VERSION == VERSION_JPN
/* The camera that the second pad selects (left and right on the direction pad step through them). */
static u8 game_selected_camera = 1;
#endif

void game_mode_main(void)
{
    u32 result;
    u32 flags;
#if VERSION == VERSION_JPN
    u8 old;
#endif

    game_pause_menu_open = 0;
    game_menu_input_enabled = 0;
#if VERSION == VERSION_JPN
    if (car_get_player_count() == 0) {
        old = game_selected_camera;
        if (PAD_BIT(pad_buttons[1].pressed.buttons, 3)) {
            game_selected_camera++;
            if (game_selected_camera > car_get_count()) {
                game_selected_camera = 1;
            }
        }
        if (PAD_BIT(pad_buttons[1].pressed.buttons, 2)) {
            game_selected_camera--;
            if (game_selected_camera == 0) {
                game_selected_camera = car_get_count();
            }
        }
        if (game_selected_camera != old) {
            camera_set_forced_view_count(game_selected_camera);
            camera_set_type(0, 0);
        }
    }
#endif
    game_step_blocks_pause_menu = 0;
    if (game_race_state.race_update != NULL) {
        result = game_race_state.race_update(&game_race_state);
        if (result & 4) {
            game_step_blocks_pause_menu = 1;
        }
        if (result & 2) {
            game_request_exit();
        }
        if (result & 1) {
            return;
        }
    }
    if (game_menu_cursor != -1) {
        game_step_blocks_pause_menu = 0;
        if (game_race_state.race_update_paused != NULL) {
            result = game_race_state.race_update_paused();
            if (result & 4) {
                game_step_blocks_pause_menu = 1;
            }
            if (result & 2) {
                game_request_exit();
            }
            if (result & 1) {
                return;
            }
        }
        if (ghost_is_saving() == 0 && rep_memcard_is_busy() == 0) {
            if (game_reopen_pause_menu != 0) {
                if (game_race_state.flags & 0x00800000) {
                    replay_resume();
                }
                game_reopen_pause_menu = 0;
                game_pause_menu_open = 1;
            } else if (game_step_blocks_pause_menu == 0) {
                game_update_pause_menu();
            } else if (game_race_state.flags & 2) {
                game_pause_menu_open = 1;
            }
        } else if (game_race_state.flags & 0x800) {
            if (game_reopen_pause_menu == 0) {
                if (game_race_state.flags & 0x00800000) {
                    replay_pause();
                }
                game_reopen_pause_menu = 1;
            }
            game_pause_menu_open = 1;
        }
    } else {
        if (game_can_open_menu()) {
            flags = 0x2029;
            if (game_race_state.flags & 0x800) {
                flags = game_get_pause_menu_items();
                game_replay_menu_place();
            }
            if (game_race_state.mode == 5) {
                flags &= ~0x180;
                flags |= 0x10;
            } else if (game_race_state.mode != 1) {
                flags |= 0x40;
            }
            if (game_open_menu(flags, 0) != 0) {
                if (!(game_race_state.flags & 0x800)) {
                    game_paused = 1;
                    game_set_menu_port_from_pad();
                    if (game_race_state.flags & 0x00800000) {
                        replay_pause();
                    }
                    game_pause_menu_open = 1;
                    game_race_state.flags |= 2;
                    sound_stop_race_sounds();
                }
                if (game_race_state.flags & 0x00100000) {
                    sound_se_play_always(0xA9011200);
                }
            }
        }
    }
    if ((game_next_mode != -1 && fade_is_active() == 0) || game_immediate_exit_requested != 0) {
        if (game_race_exit_pending != 0) {
            game_step_blocks_pause_menu = 0;
        if (game_race_state.race_exit != NULL) {
            result = game_race_state.race_exit();
            if (result & 4) {
                game_step_blocks_pause_menu = 1;
            }
            if (result & 2) {
                game_request_exit();
            }
            if (result & 1) {
                return;
            }
        }
            game_race_exit_pending = 0;
        }
        mode_set_draw_before_exit(0);
        game_ended = 1;
        if (game_is_hosted == 0) {
            mode_next = game_next_mode;
        }
    }
    if (game_pause_menu_open != 0 || game_gap_countdown_frames != 0) {
        return;
    }
    if (game_race_state.flags & 4) {
        return;
    }
    /* Debug button test whose body was removed from the retail build. Retail tests bit 10 of the held buttons and then
     * does nothing with the result; F-Zero AX (disc GFZJ8P Rev C, main.dol, address 80061794) has the same dead test at
     * the same place. The first bit is retail's. The second test (bit 11 of the pressed buttons, the pair camera_c.c
     * uses for its debug views) is not recoverable: any bit of the pressed word gives the same code, and an empty body
     * alone is deleted by the compiler, so a second one-bit test is what keeps the first alive. */
    if (PAD_BIT(pad_any_buttons.held.buttons, 10) && PAD_BIT(pad_any_buttons.pressed.buttons, 11)) {
    }
    if (game_next_submode != -1) {
        if (game_next_submode == 0x24) {
            if (game_race_state.flags & 0x201) {
                game_next_submode = 0x28;
            } else {
                game_next_submode = 0x27;
            }
        }
        if (game_submode != -1) {
            game_submode_table[game_submode - 0x24].exit();
        }
        game_previous_submode = game_submode;
        game_submode = game_next_submode;
        game_submode_table[game_submode - 0x24].init();
        game_next_submode = -1;
        game_submode_frames = 0;
    }
    game_submode_table[game_submode - 0x24].update();
    game_submode_frames++;
}
/* fzgx:end game_mode_main */

/* fzgx:begin game_mode_draw */
/* game_mode_draw: block-private types (p0b) */
/* GamePlayer: see GamePlayer */

void game_mode_draw(void)
{
    s32 paused;
    u32 n;
    u32 i;
    u32 value;
    s64 now;

    paused = game_is_paused();
    event_set_manager(game_ui_event_manager);
    event_exec();
    now = OSGetTime();
    if (paused == 0) {
        event_set_manager(game_main_event_manager);
        event_exec();
        if ((game_race_state.flags & 0x800000) && replay_state.catch_up_frames != 0) {
            value = event_get_run_mask();
            event_set_run_mask(1);
            debug_print_disable();
            while (replay_state.catch_up_frames != 0) {
                pad_update();
                event_set_manager(game_main_event_manager);
                event_exec();
                replay_state.catch_up_frames--;
            }
            debug_print_enable();
            event_set_run_mask(value);
        }
        if (game_submode >= 0x29 && game_race_state.race_frames < 0x57E40) {
            game_race_state.race_frames++;
        }
    } else {
        RumbleStopAll();
        game_race_state.paused_ticks += now - game_race_state.last_tick_time;
    }
    game_race_state.last_tick_time = now;
    timer_set_main_events_done();
    event_set_manager(game_draw_event_manager);
    if (car_is_debug_enabled() != 0) {
        get_line_update(car_get_body(0));
    }
    if (camera_is_free_active() != 0) {
        free_camera_update();
    }
    n = camera_get_view_count();
    for (i = 0; i < n; i++) {
        camera_setup_view(i);
        background_call_view_hook();
        if (game_is_hosted == 0) {
            hud_draw_view();
        }
        event_exec();
        camera_reset_viewport(i);
    }
    if ((game_race_state.flags & 0x800000) && game_submode < 0x2A &&
        (game_race_state.flags & 0x800) && mode_current != 0xC && mode_current != 0xA) {
        game_draw_replay_strip();
    }
    hud_draw_screen();
}
/* fzgx:end game_mode_draw */

/* fzgx:begin game_exit */
void game_exit(void) {
    u32 saved;

    if (game_initialized != 0) {
        event_set_manager(game_main_event_manager);
        car_restore_all_player_control();
        if (game_race_state.mode == 2) {
            event_set_manager(game_ui_event_manager);
            event_remove(game_car_status_check_event);
        }
        if (game_submode != -1) {
            game_submode_table[game_submode - 0x24].exit();
        }
        if (game_exit_callback != NULL) {
            game_exit_callback(&game_race_state);
        }
        {
            GXColor color = {0, 0, 0, 0};

            fade_set_color(color);
        }
        if (game_race_state.race_exit != NULL) {
            game_race_state.race_exit();
        }
        ghost_free();
        if (game_stage_objects_initialized != 0) {
            if (game_race_state.flags & 0x800000) {
                replay_pause();
            }
            camera_set_wide_pers_level(0);
            RumbleEnd();
            camera_manager_destroy();
            alloc_free_to_heap(__OSCurrHeap, game_light_buffer, "game.c", VERSION_SELECT(6148, 6161, 6101));
            game_light_buffer = 0;
            if (game_faces_active != 0) {
                event_set_manager(game_main_event_manager);
                if (game_face_event != -1) {
                    event_remove(game_face_event);
                    game_face_event = -1;
                }
                event_set_manager(game_draw_event_manager);
                if (game_face_disp_events[0] != -1) {
                    event_remove(game_face_disp_events[0]);
                    game_face_disp_events[0] = -1;
                }
                face_free_all();
                game_faces_active = 0;
            }
            saved = OSSetCurrentHeap(game_race_heap);
            car_exit();
            burner_exit();
            OSSetCurrentHeap(saved);
            OSDestroyHeap(game_race_heap);
            alloc_free_to_heap(__OSCurrHeap, (void *)game_race_heap_block, "game.c", VERSION_SELECT(5986, 5999, 5939));
            effect_exit();
            if (mode_current != 10 && mode_current != 12 && !(game_race_state.flags & 0x400000)) {
                mem_util_set(game_machine_records, 0, sizeof(game_machine_records));
            }
        }
        rep_memcard_exit();
        enemy_ctrl_free();
        event_set_manager(game_main_event_manager);
        if (game_enemy_control_event != 0) {
            event_remove(game_enemy_control_event);
            game_enemy_control_event = 0;
        }
        event_set_manager(game_draw_event_manager);
        if (game_enemy_draw_event != 0) {
            event_remove(game_enemy_draw_event);
            game_enemy_draw_event = 0;
        }
        enemy_ctrl_set_enabled(0);
        saved = OSSetCurrentHeap(game_race_sub_heap);
        stage_unload();
        OSSetCurrentHeap(saved);
        scene_models_free(2);
        phys_free();
        event_set_manager(game_draw_event_manager);
        event_exit();
        event_set_manager(game_main_event_manager);
        event_exit();
        event_set_manager(game_ui_event_manager);
        event_exit();
        alloc_free_to_heap(__OSCurrHeap, game_ui_event_manager, "game.c", VERSION_SELECT(7345, 7358, 7294));
        alloc_free_to_heap(__OSCurrHeap, game_main_event_manager, "game.c", VERSION_SELECT(7346, 7359, 7295));
        alloc_free_to_heap(__OSCurrHeap, game_draw_event_manager, "game.c", VERSION_SELECT(7347, 7360, 7296));
        if (game_race_state.flags & 0x800000) {
            replay_free();
            game_race_state.flags &= ~0x800000;
        }
        sound_scene_end();
        av_material_set_specular_attn(0);
        screen_effect_free_all();
        if (mode_current == 12) {
            bitmap_free(150);
        } else {
            bitmap_free_all_in_heap(1);
            bitmap_destroy_heap(1);
        }
        sprite_reset_objects();
        set_perspective(game_saved_fov, game_saved_aspect, game_saved_near, game_saved_far);
        if (game_capture_buffer != 0) {
            alloc_free_to_heap(__OSCurrHeap, game_capture_buffer, "game.c", VERSION_SELECT(7380, 7393, 7329));
            game_capture_buffer = 0;
        }
        scene_models_free_effects();
        OSDestroyHeap(game_race_sub_heap);
        alloc_free_to_heap(__OSCurrHeap, (void *)game_first_sub_heap_block, "game.c", VERSION_SELECT(7392, 7405, 7341));
        face_destroy_heap();
        if (game_is_hosted == 0) {
            game_save_race_result(0);
        }
        game_countdown_timer = 0;
        game_set_start_flags(0);
        game_clear_start_flags(0);
        game_setup_callback = 0;
        game_exit_callback = NULL;
        game_is_hosted = 0;
        game_initialized = 0;
        ranking_free();
        if (game_race_state.flags & 0x400000) {
            mode_next_submode = SCENE_ID(184);
        }
    }
}
/* fzgx:end game_exit */

/* fzgx:begin game_course_intro_init */
static inline s8 game_one_player(void)
{
    return game_race_state.player_count == 1;
}

/* game_course_intro_init: block-private types (p0b) */

u8 game_came_from_course_intro = 0;

void game_course_intro_init(void) {
    s16 i;
    u32 saved;

    debug_text_clear();
    game_race_state.course_id = game_get_course_id();
    screen_fade_set_alpha(0.0f);
    fade_begin(1, 0x1E, game_ui_event_manager);
    effect_reset();
    car_reset_flash_timers();
    burner_reset_all();
    game_submode_timer = 0;
    event_set_manager(game_main_event_manager);
    event_set_level_skip_mask(0xBFFFFFFE);
    event_set_manager(game_draw_event_manager);
    event_set_level_skip_mask(0xBFFFFFF6);
    hud_hide_all();
    game_menu_cursor = -1;
    game_race_state.flags &= ~0x17800;
    game_restart_is_replay = 0;
    game_paused = 0;
    game_race_state.flags &= 0xFFF7BF59;
    if (game_race_state.mode == 1) {
        car_get_body(0)->camera_slot = 0;
        for (i = 1; i < car_get_count(); i++) {
            car_get_body(i)->camera_slot = -1;
        }
    }
    camera_set_type(3, 0);
    game_wait_for_loads();
    load_free_all_slots();
    load_queue_reset_aram_cursor();
    bitmap_preload(0x9A);
    bitmap_preload(0x9B);
    bitmap_preload(0xA1);
    scene_models_preload(1);
    game_wait_for_loads();
    saved = OSSetCurrentHeap(game_race_sub_heap);
    bitmap_load(0x9A);
    if (game_one_player()) {
        bitmap_load(0x9B);
    } else {
        bitmap_load(0x9D);
    }
    bitmap_load(0xA1);
    bitmap_load(game_get_venue_bitmap_id(game_race_state.course_id));
    scene_models_load(1);
    sels_init_mini_stage(game_draw_event_manager, &game_mini_stage_event, 7, &game_race_state.course_id);
    OSSetCurrentHeap(saved);
    bitmap_cache_open_in_heap(2, 0, 1);
    event_set_level_skip_mask(-0x89);
    game_preload_customize_files();
    sound_bgm_play(sound_streams->bgm, 0x2D);
    sound_stop_race_sounds();
    sels_music_0_on = 0;
    sels_music_1_on = 0;
}
/* fzgx:end game_course_intro_init */

/* fzgx:begin game_course_intro_main */
void game_course_intro_main(void)
{
    sels_update_mini_stage();
    if (fade_is_active() == 0) {
        sels_update_course_music(game_race_state.course_id);
        if (game_submode_timer == 2) {
            if (load_is_busy() == 0) {
                fade_begin(0, 0x1E, game_ui_event_manager);
                game_submode_timer = 1;
            }
        } else if (game_submode_timer != 0) {
            game_next_submode = 0x26;
        } else if (game_is_a_pressed() != 0) {
            sound_se_play(0xA9010100);
            game_submode_timer = 2;
        }
    }
}
/* fzgx:end game_course_intro_main */

/* fzgx:begin game_course_intro_exit */
void game_course_intro_exit(void)
{
    u32 saved;

    debug_text_clear();
    bitmap_cache_close(2);
    saved = OSSetCurrentHeap(game_race_sub_heap);
    sels_exit_mini_stage(game_draw_event_manager, &game_mini_stage_event);
    scene_models_free(1);
    bitmap_free(0xa1);
    bitmap_free(game_get_venue_bitmap_id(game_race_state.course_id));
    if (game_one_player()) {
        bitmap_free(0x9b);
    } else {
        bitmap_free(0x9d);
    }
    bitmap_free(0x9a);
    OSSetCurrentHeap(saved);
    game_wait_for_loads();
    if (game_race_mode == 1) {
        game_came_from_course_intro = 1;
    }
}
/* fzgx:end game_course_intro_exit */

/* fzgx:begin game_customize_init */
/* game_customize_init: block-private types (p0b) */

void game_customize_init(void) {
    GameRecord records[4];
    s8 single;
    u32 saved;
    u32 lod_mask;
    s16 lod;
    s16 shift;
    struct GameCar *car;
    s16 i;
    s16 j;

    single = game_race_state.player_count == 1;
    camera_set_type(3, 0);
    game_wait_for_loads();
    bitmap_free_all_in_heap(1);
    debug_text_clear();
    fade_begin(1, 30, game_ui_event_manager);
    {
        u32 modes[5] = { 0x40000000, 0x40000000, 0x40000000, 0x20000000, 0x20000000 };
        lod_mask = modes[game_race_state.player_count];
    }
    lod = !single;
    shift = single ? GAME_SHIFT_SINGLE : GAME_SHIFT_MULTI;
    game_customize_machine_config.player_states = game_customize_player_states;
    game_customize_machine_config.robs = game_customize_robs;
    game_customize_machine_config.partner_robs = game_customize_partner_robs;
    mem_util_set(game_customize_car_models, 0, sizeof(game_customize_car_models));
    mem_util_set(game_customize_custom_cars, 0, sizeof(game_customize_custom_cars));
    for (i = 0; i < 41; i++) {
        game_customize_car_models[i].archive_id = -1;
        game_customize_car_models[i].kind = -1;
    }
    game_customize_machine_config.cars = game_customize_car_models;
    game_customize_machine_config.lod = lod;
    game_customize_machine_config.first_color = shift;
    game_customize_machine_config.rob_lod_mask = lod_mask;
    game_customize_machine_config.car_views = game_customize_car_views;
    game_customize_machine_config.rob_views = game_customize_rob_views;
    game_customize_machine_config.rob_level = 30;
    game_customize_machine_config.disp_level = 30;
    game_customize_machine_config.custom_cars = game_customize_custom_cars;
    game_customize_machine_config.rob_color_mask = 0xF0000000;
    game_customize_machine_config.tracked = 1;
    game_customize_machine_config.unread_one_word = 1;
    sels_set_machine_records(game_machine_records);
    sels_clear_screen_times();
    mem_util_copy(records, memcard_race_settings->players, sizeof(records));
    for (i = 0; i < 4; i++) {
        car = car_get_port_data((s8)i);
        sels_clear_player_state(&game_customize_machine_config.player_states[i]);
        if (car != NULL) {
            if (car->kind == records[i].car && mode_current != 9) {
                race_select.players[i].color_bit = records[i].color_bit;
            } else {
                race_select.players[i].color_bit = 1 << (car->cv % 4);
            }
            if (!(car->flags & 0x04000000)) {
                if (car->archive_id != -1) {
                    car_set_color(car, car->cv, game_customize_machine_config.first_color);
                }
                mem_util_copy(&game_customize_car_models[car->kind], car, sizeof(GameCar));
            } else {
                for (j = 0; j < 8; j++) {
                    u8 bits = race_select.players[i].color_bit;
                    if (bits & (1 << j)) {
                        break;
                    }
                }
                sels_set_part_color_set(i, j);
                mem_util_copy(&game_customize_custom_cars[i], car->parts, sizeof(GameCarData));
            }
        }
    }
    saved = OSSetCurrentHeap(game_race_sub_heap);
    sels_init_machine_config(&game_customize_machine_config, game_main_event_manager, game_draw_event_manager,
                game_machine_config_rob_events, game_machine_config_partner_events,
                &game_machine_config_disp_event);
    bitmap_load(0x9A);
    if (single) {
        bitmap_load(0x9B);
    } else {
        bitmap_load(0x9D);
    }
    scene_models_load(1);
    OSSetCurrentHeap(saved);
    bitmap_cache_open_in_heap(2, 0, 1);
    game_wait_for_loads();
    if (game_came_from_course_intro != 0) {
        load_queue_call(game_save_aram_cursor, &game_save_aram_cursors[0]);
        load_set_lock_new_slots(1);
        stage_preload(game_race_state.course_id, 1);
        background_preload(game_race_state.course_id, 1);
        load_queue_call(game_save_aram_cursor, &game_save_aram_cursors[1]);
        load_set_lock_new_slots(0);
        game_came_from_course_intro = 0;
    }
    effect_reset();
    car_reset_flash_timers();
    burner_reset_all();
    game_submode_timer = 0;
    event_set_manager(game_main_event_manager);
    event_set_level_skip_mask(0xBFFFFFFE);
    event_set_manager(game_draw_event_manager);
    event_set_level_skip_mask(0xBFFFFFF6);
    hud_hide_all();
    game_menu_cursor = -1;
    game_race_state.flags &= ~0x17800;
    game_restart_is_replay = 0;
    game_paused = 0;
    game_race_state.flags &= 0xFFF7BF59;
    if (game_race_state.mode == 1) {
        car_get_body(0)->camera_slot = 0;
        for (i = 1; i < car_get_count(); i++) {
            car_get_body(i)->camera_slot = -1;
        }
    }
    if (game_race_state.flags & 0x100000) {
        game_race_state.flags &= ~0x100000;
        game_saved_sound_enabled = 1;
    } else {
        game_saved_sound_enabled = 0;
    }
}
/* fzgx:end game_customize_init */

/* fzgx:begin game_customize_main */
/* game_customize_main: block-private types (p0b) */
/* GameLink: see GameLink */

void game_customize_main(void) {
    s16 i;
    s16 result;

    if (fade_is_active() != 0) {
        return;
    }
    for (i = 0; i < 4; i++) {
        sels_update_player_wait(&game_customize_machine_config.player_states[i]);
    }
    result = sels_update_machine_config(&game_customize_machine_config, game_main_event_manager, game_draw_event_manager,
                         game_machine_config_rob_events, game_machine_config_partner_events,
                         &game_machine_config_disp_event, 0);
    if (fade_is_active() == 0) {
        if (game_submode_timer == 1) {
            game_wait_for_loads();
            if (game_race_state.flags & 0x201) {
                game_next_submode = 0x28;
            } else {
                game_next_submode = 0x27;
            }
        } else if (game_submode_timer == -1) {
            game_wait_for_loads();
            game_next_submode = 0x25;
        }
    }
    if (result == 1 && game_submode_timer == 0) {
        game_submode_timer = 1;
        fade_begin(0, 30, game_ui_event_manager);
        sound_fade_flags |= 0x2C;
        bitmap_preload(0x94);
    }
}
/* fzgx:end game_customize_main */

/* fzgx:begin game_customize_exit */
/* game_customize_exit: block-private types (p0b) */

void game_customize_exit(void) {
    s16 i;
    s16 k;
    s8 single;
    struct GameCar *drv;
    void *obj;
    u32 save;
    s32 old;
    u32 word;
    u32 any;
    u32 save2;
    struct GameCar *car;

    single = (game_race_state.player_count == 1);
    for (i = 0; i < game_race_state.player_count; i++) {
        if (game_racer_entrants[i] == NULL) {
            game_racer_balances[i] = race_select.balance[i];
        } else {
            game_racer_entrants[i]->balance = race_select.balance[i];
        }
    }
    if (game_race_state.mode == 2) {
        if (game_racer_entrants[0] == NULL) {
            game_race_state.players[0].balance = game_racer_balances[0];
        } else {
            game_race_state.players[0].balance = game_racer_entrants[0]->balance;
        }
    }

    for (i = 0; i < 4; i++) {
        drv = car_get_port_data((s8)i);
        if (drv != NULL && !(drv->flags & 0x04000000)) {
            game_customize_car_models[drv->kind].cv = drv->cv;
            for (k = 0; k < 6; k++) {
                obj = drv->lods[k].obj;
                if (obj != NULL) {
                    av_load_init_archive_textures(obj, drv->tex[drv->cv % 4]);
                    car_init_common_textures(obj);
                }
            }
        }
    }

    save = OSSetCurrentHeap(game_race_sub_heap);
    sels_exit_machine_config(&game_customize_machine_config, game_main_event_manager, game_draw_event_manager,
                game_machine_config_rob_events, game_machine_config_partner_events, &game_machine_config_disp_event);
    OSSetCurrentHeap(save);

    for (i = 0; i < 4; i++) {
        car = car_get_port_data((s8)i);
        if (car != NULL) {
            if (race_select.players[i].color_bit != (u8)(1 << car->cv)) {
                if (car->flags & 0x04000000) {
                    for (k = 0; k < 8; k++) {
                        if ((1 << k) == race_select.players[i].color_bit) {
                            break;
                        }
                    }
                    car->cv = k;
                } else {
                    car_set_color_by_mask(car, 1 << car->cv, race_select.players[i].color_bit << (single ? 0 : 4));
                }
            }
            for (k = 0; k < 32; k++) {
                if ((1 << k) == race_select.players[i].color_bit) {
                    break;
                }
            }
            driver_set_color_for_car(car, k);
            game_racer_colors[i] = 1 << car->cv;
        }
    }

    bitmap_cache_close(2);
    bitmap_free(0xA1);
    save2 = OSSetCurrentHeap(game_race_sub_heap);
    scene_models_free(1);
    if (single) {
        bitmap_free(0x9B);
    } else {
        bitmap_free(0x9D);
    }
    bitmap_free(0x9A);
    OSSetCurrentHeap(save2);
    debug_text_clear();
    if (game_going_to_settings != 0) {
        game_init_stage();
    }
    if (game_previous_submode >= 40) {
        /* set bit 9 temporarily, sample bits 0/9, then restore it */
        old = game_race_state.flags;
        word = old | 0x200;
        game_race_state.flags = word;
        any = word & 0x201;
        game_race_state.flags = word & ~0x200;
        game_race_state.flags = (word & ~0x200) | (old & 0x200);
        game_next_submode = (any != 0) + 39;
    }
    camera_set_type(0, 0);
    emb_projection_reset_view_counts();
    if (game_saved_sound_enabled != 0) {
        game_race_state.flags |= 0x100000;
    }
}
/* fzgx:end game_customize_exit */

/* fzgx:begin game_course_view_init */
void game_course_view_init(void) {
    u32 long_wait;
    SoundStreams *streams;
    s32 duration;
    event_set_manager(game_main_event_manager);
    event_set_level_skip_mask(-1);
    event_set_manager(game_draw_event_manager);
    event_set_level_skip_mask(-1);
    car_place_on_start_grid();
    switch (game_race_state.course_id) {
case 31: case 32: case 33: case 34: case 35: case 36: {

    long_wait = 1;

} break;
default: {

    long_wait = 0;

} break;
}
    sound_reset_race();
    hud_hide_all();
    game_menu_cursor = -1;
    duration = live_camera_get_table_duration();
    game_submode_timer = duration;    if (duration < 0) {
    game_submode_timer = 0xf0;
    }
    if (mode_current == 9 || (long_wait & 0xFF) != 0) {
    game_submode_timer = 350;
    sound_bgm_play(sound_streams->bgm, 7);
    } else {
    sound_bgm_play(sound_streams->bgm, 6);
    }
    game_race_state.race_frames = 0;
    streams = sound_streams;
    game_course_view_waiting_for_bgm = 1;
    ADXT_Pause(streams->bgm, 1);
    if (game_race_state.mode == 1) {
    bitmap_load_to_heap(187, 1);
    }
}
/* fzgx:end game_course_view_init */

/* fzgx:begin game_course_view_main */
void game_course_view_main(void)
{
    s32 bgm_ready;
    u8 long_wait;
    s32 skip;
    u32 idle;
    s32 can_skip;

    if (sound_streams_disabled != 0) {
        bgm_ready = 1;
    } else {
        bgm_ready = ADXT_IsReadyPlayStart(sound_streams->bgm);
    }
    if (bgm_ready == 0 && (s8)game_course_view_waiting_for_bgm != 0) {
        return;
    }
    if ((s8)game_course_view_waiting_for_bgm != 0) {
        switch (game_race_state.course_id) {
        case 31:
        case 32:
        case 33:
        case 34:
        case 35:
        case 36:
            long_wait = 1;
            break;
        default:
            long_wait = 0;
            break;
        }
        ADXT_Pause(sound_streams->bgm, 0);
        event_set_manager(game_main_event_manager);
        event_set_level_skip_mask(0);
        event_set_manager(game_draw_event_manager);
        event_set_level_skip_mask(0);
        event_set_level_skip_mask(0x10020000);
        event_set_manager(game_main_event_manager);
        event_set_level_skip_mask(707);
        game_course_view_waiting_for_bgm = 0;
        fade_begin(1, 142, game_ui_event_manager);
        camera_set_type(4, 0);
        if (long_wait) {
            game_submode_timer = 350;
        } else {
            game_submode_timer = live_camera_get_table_duration();
        }
        if (game_race_state.mode != 1) {
            game_preload_racer_car_archives();
        }
    }
    game_submode_timer--;
    idle = !load_is_busy();
    skip = 0;
    if (idle && ghost_is_loading() == 0) {
        skip = 1;
    }
    can_skip = 0;
    if (skip && fade_is_active() == 0) {
        can_skip = 1;
    }
    if (can_skip) {
        if (PAD_BIT(pad_buttons[game_menu_ports[0]].pressed.buttons, 8) || PAD_BIT(pad_buttons[game_menu_ports[0]].pressed.buttons, 12)) {
            if (game_submode_timer > 30) {
                game_submode_timer = 30;
            }
        }
    }
    if (game_submode_timer == 30) {
        fade_begin(0, 30, game_ui_event_manager);
        sound_fade_flags |= 12;
    }
    if (game_submode_timer == 0) {
        game_next_submode = 40;
    }
}
/* fzgx:end game_course_view_main */

/* fzgx:begin game_course_view_exit */
void game_course_view_exit(void)
{
    debug_text_clear();
    event_set_manager(game_main_event_manager);
    event_set_level_skip_mask(0);
    camera_set_type(0, 0);
    game_wait_for_loads();
    if (game_race_state.mode != 1) {
        game_add_car_events();
        game_course_view_exited = 1;
    }
    event_set_manager(game_draw_event_manager);
    event_set_level_skip_mask(0);
}
/* fzgx:end game_course_view_exit */

/* fzgx:begin game_race_start_init */
/* game_race_start_init: block-private types (p0b) */
/* GamePlayer: see GamePlayer */

void game_race_start_init(void)
{
    GameStepFn func;
    u32 j;
    u32 flags;

    event_set_manager(game_main_event_manager);
    event_set_level_skip_mask(0);
    event_set_manager(game_draw_event_manager);
    event_set_level_skip_mask(0);
    sound_enable_car_sounds();
    live_camera_bgm_reset_request = 1;
    game_setup_race_start();
    if (game_race_state.flags & 0x800) {
        hud_hide_all();
    } else {
        hud_init();
        if (game_race_state.mode == 3) {
            for (j = 0; j < camera_get_view_count(); j++) {
                hud_flags[j] &= ~0x04000000;
            }
        }
        if (game_race_state.racer_count == 1) {
            for (j = 0; j < camera_get_view_count(); j++) {
                hud_flags[j] &= ~0x20000000;
            }
        }
    }
    if (game_race_exit_pending == 0) {
        func = game_race_state.race_start_init;
        game_step_blocks_pause_menu = 0;
        if (func != NULL) {
            flags = func(&game_race_state);
            if (flags & 4) {
                game_step_blocks_pause_menu = 1;
            }
            if (flags & 2) {
                game_request_exit();
            }
            if (flags & 1) {
                return;
            }
        }
        game_race_exit_pending = 1;
    }
    game_submode_timer = 0x3C;
    event_set_manager(game_main_event_manager);
    if (game_race_state.flags & 0x00800000) {
        if (replay_is_playing() != 0) {
            replay_state.task = event_set("ReplayInfoDecode", ReplayInfoDecode, &replay_state, 0);
            replay_init_playback();
        } else if (replay_is_recording() != 0) {
            replay_state.task = event_set("ReplayInfoEncode", ReplayInfoEncode, &replay_state, 0);
            replay_init_recording();
        } else {
            replay_state.task = 0;
        }
        replay_state.frame = 0;
    }
    if (mode_current != 10 && mode_current != 12) {
        bitmap_free_keep_heap(0xBB);
        bitmap_load_to_heap(0x94, 1);
    }
    ghost_setup_race(1);
    if (!(game_race_state.flags & 1)) {
        game_countdown_timer = 0x1A4;
        load_set_lock_new_slots(1);
        starter_init();
        load_set_lock_new_slots(0);
        game_heap_report(__OSCurrHeap);
        event_set_manager(game_main_event_manager);
        event_set_create_mask(1);
        event_set_manager(game_main_event_manager);
        game_start_countdown_event = event_set("start_countdown", (TaskCallback)start_countdown, &game_countdown_timer, 0xD);
        game_starter_event = event_set("Starter", (TaskCallback)Starter, &game_countdown_timer, 0xD);
        event_set_manager(game_draw_event_manager);
        game_starter_disp_event = event_set("StarterDisp", (TaskCallback)StarterDisp, NULL, 0x1A);
        event_clear_create_mask();
    } else {
        game_countdown_timer = 0;
        game_start_countdown_event = -1;
        game_starter_event = -1;
        game_starter_disp_event = -1;
        event_set_manager(game_main_event_manager);
        event_set_level_skip_mask(0);
    }
    game_result_reset();
    sound_reset_race();
    sound_play_course_bgm(game_race_state.course_id);
    game_preload_customize_files();
    game_story_ghost_start_event = -1;
    event_set_manager(game_draw_event_manager);
    game_story_ghost_start_event = event_set("StoryGhostStartDisp", (TaskCallback)StoryGhostStartDisp, NULL, 0x1A);
    ghost_reset_story_start_timer();
}
/* fzgx:end game_race_start_init */

/* fzgx:begin game_race_start_main */
/* game_race_start_main: block-private types (p0b) */
/* GamePlayer: see GamePlayer */

void game_race_start_main(void)
{
    GameStepFn func;
    u32 flags;

    if (ghost_is_loading() == 0) {
        func = game_race_state.race_start_main;
        game_step_blocks_pause_menu = 0;
        if (func != NULL) {
            flags = func(&game_race_state);
            if (flags & 4) {
                game_step_blocks_pause_menu = 1;
            }
            if (flags & 2) {
                game_request_exit();
            }
            if (flags & 1) {
                return;
            }
        }
        sound_prepare_final_lap_bgm(game_race_state.course_id);
        if (game_countdown_timer < 0x3C || (game_race_state.flags & 1)) {
            game_next_submode = 0x29;
        }
    }
}
/* fzgx:end game_race_start_main */

/* fzgx:begin game_race_start_exit */
void game_race_start_exit(void) {
    u32 v;

    if ((s32)game_story_ghost_start_event != -1) {
        event_set_manager(game_draw_event_manager);
        event_remove(game_story_ghost_start_event);
    }
    debug_text_clear();
    if (game_going_next_stage != 0) {
        game_going_to_settings = 1;
    }
    if (game_going_to_settings != 0) {
        game_restore_race_places();
        game_race_state.target_time = 0;
        game_race_state.booster_point_min = 0;
        game_race_state.booster_point_step = 0;
        game_race_state.pilot_point_rate_level = 0;
        game_race_state.max_speed_point_min = 0x5DC;
        rep_memcard_exit();
        enemy_ctrl_free();
        event_set_manager(game_main_event_manager);
        if (game_enemy_control_event != 0) {
            event_remove(game_enemy_control_event);
            game_enemy_control_event = 0;
        }
        event_set_manager(game_draw_event_manager);
        if (game_enemy_draw_event != 0) {
            event_remove(game_enemy_draw_event);
            game_enemy_draw_event = 0;
        }
        enemy_ctrl_set_enabled(0);
        v = OSSetCurrentHeap(game_race_sub_heap);
        stage_unload();
        OSSetCurrentHeap(v);
        scene_models_free(2);
        phys_free();
        event_set_manager(game_main_event_manager);
        event_remove(game_stage_calc_event);
        event_remove(game_background_calc_event);
        event_remove(game_phys_obj_calc_event);
        event_set_manager(game_draw_event_manager);
        event_remove(game_calc_light_event);
        event_remove(game_calc_light_late_event);
        event_remove(game_car_calc_light_event);
        event_remove(game_fog_event);
        event_remove(game_stage_disp_event);
        event_remove(game_background_disp_event);
        event_remove(game_phys_obj_disp_event);
        event_remove(game_phys_obj_post_disp_event);
        event_remove(game_phys_shadow_event);
        event_remove(game_yajirushi_disp_event);
    }
    if (game_going_next_stage != 0) {
        game_race_state.race_index++;
    }
    if (game_next_submode != 0x29) {
        event_set_manager(game_main_event_manager);
        if (game_start_countdown_event != -1) {
            event_remove(game_start_countdown_event);
        }
        if (game_starter_event != -1) {
            event_remove(game_starter_event);
            starter_exit();
        }
        event_set_manager(game_draw_event_manager);
        if (game_starter_disp_event != -1) {
            event_remove(game_starter_disp_event);
        }
        game_start_countdown_event = -1;
        game_starter_event = -1;
        game_starter_disp_event = -1;
        if (game_race_state.flags & 0x800000) {
            replay_pause();
        }
    }
}
/* fzgx:end game_race_start_exit */

/* fzgx:begin game_race_init */
void game_race_init(void) {

    car_clear_all_start_hold();
    game_race_init_cleared = 0;
    ghost_request_state(1);
    game_race_state.start_time = game_race_state.last_tick_time = OSGetTime();
    game_race_state.paused_ticks = 0;
    game_result_input_delay_frames = 0xff;
}
/* fzgx:end game_race_init */

/* fzgx:begin game_race_main */
/* game_race_main: block-private types (p0b) */
/* GamePlayer: see GamePlayer */

static inline void game_update_time_limit(void)
{
    s32 flag;

    if (game_race_state.flags & 0x40000) {
        flag = 1;
        if (game_race_state.active_player_count == 0) {
            flag = 0;
        } else if (game_race_state.active_player_count <= game_race_state.goal_player_count) {
            flag = 0;
            if (game_race_state.time_limit_frames == 0) {
                game_race_state.time_limit_frames = 1;
            }
        }
        if (flag && game_race_state.time_limit_frames != 0) {
            game_race_state.time_limit_frames--;
            if (game_race_state.time_limit_frames % 60 == 0 && (u16)(game_race_state.time_limit_frames / 60) < 10) {
                sound_se_play(0xA9092700);
            }
        } else if (flag && game_race_state.time_limit_frames == 0) {
            game_time_limit_frame_counter++;
        }
    }
}

static inline void game_reset_camera_slots(void)
{
    s16 r;

    car_get_body(0)->camera_slot = 0;
    for (r = 1; r < car_get_count(); r++) {
        car_get_body(r)->camera_slot = -1;
    }
}

static inline void game_keep_goal_records(void)
{
    s32 j;

    for (j = 0; (u8)j < game_race_state.player_count; j++) {
        game_keep_goal_record(car_get_body((u8)j));
    }
}

void game_race_main(void)
{
    u32 limit;
    GXColor color;
    u32 result;

    if (game_race_state.player_count == 0) {
        camera_change_view_car();
    }
    game_update_time_limit();
    if ((game_race_state.flags & 0x800) && fade_is_active() == 0) {
        replay_get_total_frames();
        limit = replay_get_total_frames();
        if ((replay_get_frame() >= limit || replay_state.desynced != 0) && game_submode == 0x29) {
            event_set_manager(game_ui_event_manager);
            event_set("replay_exit_gap", (TaskCallback)replay_exit_gap, 0, 0xD);
            color = game_replay_fade_color;
            fade_set_color(color);
            if (game_is_hosted != 0) {
                fade_begin(0, 0x78, game_ui_event_manager);
            } else {
                fade_begin(0, 0x1E, game_ui_event_manager);
            }
            if (game_race_state.mode == 1) {
                game_reset_camera_slots();
            }
        }
    }
    game_step_blocks_pause_menu = 0;
    if (game_race_state.race_main != NULL) {
        result = game_race_state.race_main(&game_race_state);
        if (result & 4) {
            game_step_blocks_pause_menu = 1;
        }
        if (result & 2) {
            game_request_exit();
        }
        if (result & 1) {
            return;
        }
    }
    game_result_show_second_gap();
    if (game_race_state.check_race_end == NULL) {
        return;
    }
    switch (game_race_state.check_race_end(&game_race_state)) {
    case 1:
        ghost_request_state(4);
        ghost_set_run_failed(0);
        if (game_update_finish_wait() != 0) {
            game_keep_goal_records();
            game_next_submode = 0x2A;
            game_menu_blocked = 0;
        } else {
            game_menu_blocked = 1;
        }
        game_race_end_reached = 1;
        break;
    case -1:
        ghost_request_state(4);
        ghost_set_run_failed(1);
        game_keep_goal_records();
        if (game_race_state.mode == 5) {
            ADXT_Stop(sound_streams->voice);
            sound_fail_bgm_pending = 0;
        } else if (sound_fail_bgm_pending != 0) {
            sound_bgm_play(sound_streams->bgm, 0x27);
            ADXT_Stop(sound_streams->voice);
            sound_fail_bgm_pending = 0;
            sound_pending_flags |= 1;
        }
        if (game_race_state.player_count > 1) {
            game_next_submode = 0x2B;
        } else {
            game_next_submode = 0x2B;
        }
        break;
    case -2:
        game_race_state.next_game_mode = 10;
        game_request_exit();
        break;
    }
}
/* fzgx:end game_race_main */

/* fzgx:begin game_race_exit */
/* Release of the stage data under its heap. Retail has it inlined in game_race_exit, game_race_result_exit and game_fail_result_exit. */
static inline void game_stage_release(void)
{
    u32 saved;

    saved = OSSetCurrentHeap(game_race_sub_heap);
    stage_unload();
    OSSetCurrentHeap(saved);
}

void game_race_exit(void) {

    event_set_manager(game_main_event_manager);
    if (game_start_countdown_event != -1) {
        event_remove(game_start_countdown_event);
    }
    if (game_starter_event != -1) {
        event_remove(game_starter_event);
        starter_exit();
    }
    event_set_manager(game_draw_event_manager);
    if (game_starter_disp_event != -1) {
        event_remove(game_starter_disp_event);
    }
    game_start_countdown_event = -1;
    game_starter_event = -1;
    game_starter_disp_event = -1;
    if (game_race_state.flags & 0x800000) {
        if (game_next_submode != 0x2A) {
            replay_pause();
        }
    }
    debug_text_clear();
    if (game_going_next_stage != 0) {
        game_going_to_settings = 1;
    }
    if (game_going_to_settings != 0) {
        game_restore_race_places();
        game_race_state.target_time = 0;
        game_race_state.booster_point_min = 0;
        game_race_state.booster_point_step = 0;
        game_race_state.pilot_point_rate_level = 0;
        game_race_state.max_speed_point_min = 0x5DC;
        rep_memcard_exit();
        enemy_ctrl_free();
        event_set_manager(game_main_event_manager);
        if (game_enemy_control_event != 0) {
            event_remove(game_enemy_control_event);
            game_enemy_control_event = 0;
        }
        event_set_manager(game_draw_event_manager);
        if (game_enemy_draw_event != 0) {
            event_remove(game_enemy_draw_event);
            game_enemy_draw_event = 0;
        }
        enemy_ctrl_set_enabled(0);
        game_stage_release();
        scene_models_free(2);
        phys_free();
        event_set_manager(game_main_event_manager);
        event_remove(game_stage_calc_event);
        event_remove(game_background_calc_event);
        event_remove(game_phys_obj_calc_event);
        event_set_manager(game_draw_event_manager);
        event_remove(game_calc_light_event);
        event_remove(game_calc_light_late_event);
        event_remove(game_car_calc_light_event);
        event_remove(game_fog_event);
        event_remove(game_stage_disp_event);
        event_remove(game_background_disp_event);
        event_remove(game_phys_obj_disp_event);
        event_remove(game_phys_obj_post_disp_event);
        event_remove(game_phys_shadow_event);
        event_remove(game_yajirushi_disp_event);
    }
    if (game_going_next_stage != 0) {
        game_race_state.race_index++;
    }
}
/* fzgx:end game_race_exit */

/* fzgx:begin game_race_result_init */
/* game_race_result_init: block-private types (p0b) */
/* GamePlayer: see GamePlayer */

static inline void game_award_vs_points(void)
{
    s32 k;
    s32 slot;
    GamePlayer *p;

    for (k = 0; k < game_race_state.racer_count; k++) {
        slot = game_race_state.rank_order[k];
        p = &game_race_state.players[slot];
        game_race_state.vs_points[slot] += ranking_vs_points[k];
        if (k == 0) {
            game_race_state.vs_win_counts[slot]++;
        }
        p->race_points[0] = ranking_vs_points[k];
    }
}

void game_race_result_init(void)
{
    s32 class_id;
    struct GameCar *car;
    s16 v;
#if VERSION != VERSION_JPN
    s32 j;
#endif

    event_set_manager(game_main_event_manager);
    car_set_all_cpu_control();
    camera_set_type(1, game_first_finished_camera_slot);
    sound_stop_race_sounds();
    result_list_reset_scroll();
#if VERSION != VERSION_JPN
    for (j = 0; j < 4; j++) {
        force_effect_reset(j);
    }
    RumbleStopAll();
#endif
    if (game_race_state.flags & 0x00100000) {
        game_race_state.flags &= ~0x00100000;
        game_saved_sound_enabled = 1;
    } else {
        game_saved_sound_enabled = 0;
    }
    if (game_race_state.flags & 0x00800000) {
        if (replay_state.task != 0) {
            if (replay_is_recording() != 0) {
                replay_add_goal_events();
            }
            event_remove(replay_state.task);
            replay_state.task = 0;
        }
        replay_pause();
    }
    if (rumble_event_id != 0) {
        event_set_manager(game_main_event_manager);
        event_remove(rumble_event_id);
        RumbleEnd();
        rumble_event_id = 0;
    }
    game_result_menu_opened = 0;
    hud_hide_all();
    mode_set_draw_before_exit(0);
    {
        GXColor color = {0x00, 0x00, 0x00, 0x00};

        fade_set_color(color);
    }
    fade_begin(1, 0x1E, game_ui_event_manager);
    game_result_input_frames = 0;
    game_race_state.flags |= 0x1000;
    if (game_race_state.flags & 0x800) {
        if (game_is_hosted != 0) {
            game_request_exit();
        } else {
            result_mode = 8;
            game_menu_cursor = -1;
            game_race_state.race_update_paused = 0;
            game_init_menu_widget(&game_confirm_widget);
            game_confirm_widget.flags &= ~1;
        }
    } else if (!(game_race_state.flags & 0x04000000)) {
        switch (game_race_state.mode) {
        case 0:
            game_award_vs_points();
        case 6:
            if (game_race_state.racer_count <= 4) {
                result_mode = 3;
            }
            break;
        case 2:
            game_update_course_records(0);
            break;
        case 5:
            result_mode = 9;
            break;
        case 1:
            class_id = game_get_class();
            game_progress_set_gp_race_finished(game_race_state.players[0].car, class_id, game_race_state.cup - 1, game_race_state.race_index);
            break;
        }
    }
    if (mode_current != 10 && mode_current != 12 && bitmap_is_loaded(0x97) == 0) {
        car = car_get_port_data((s8)car_get_own_player_index());
        if (car == NULL) {
            car = car_get_data(0);
        }
        v = sels_get_car_chara_id(car->kind);
        bitmap_free_keep_heap(0x94);
        bitmap_load_to_heap(0x97, 1);
        bitmap_load_to_heap(0x99, 1);
        bitmap_load_to_heap(bitmap_chara_by_chara_id[v], 1);
    }
    car_set_debug_enabled(0);
    game_result_input_delay_frames = (game_race_state.flags & 0x800) ? 0 : 0x3C;
}
/* fzgx:end game_race_result_init */

/* fzgx:begin game_race_result_main */
/* game_race_result_main: block-private types (p0b) */
/* GamePlayer: see GamePlayer */

static inline void game_hold_menu_cursor(void)
{
    s32 i;
    s32 mask;

    mask = game_menu_choice;
    if (mask == -2) {
        return;
    }
    game_race_state.flags |= 2;
    for (i = 13; i > 0; i--) {
        if (mask & (1 << i)) {
            game_menu_cursor = i;
            return;
        }
    }
    for (i = 0; i < 14; i++) {
        if (game_menu_item_mask & (1 << i)) {
            game_menu_cursor = i;
            return;
        }
    }
}

void game_race_result_main(void)
{
    u32 result;
    s32 code;

    game_step_blocks_pause_menu = 0;
    if (game_race_state.race_result_main != NULL) {
        result = game_race_state.race_result_main(&game_race_state);
        if (result & 4) {
            game_step_blocks_pause_menu = 1;
        }
        if (result & 2) {
            game_request_exit();
        }
        if (result & 1) {
            return;
        }
    }
    if (game_result_input_delay_frames != 0) {
        game_result_input_delay_frames--;
    }
    if (game_exit_requested != 0) {
        return;
    }
    if (game_result_menu_opened == 0) {
        return;
    }
    if (game_gameover_started != 0) {
        return;
    }
    code = game_menu_kind == 2 ? game_menu_choice : -2;
    if (ghost_is_saving() != 0 || rep_memcard_is_busy() != 0) {
        game_race_state.flags |= 2;
        return;
    }
    game_race_state.flags &= ~2;
    if (code == -2) {
        return;
    }
    event_set_manager(game_main_event_manager);
    game_hold_menu_cursor();
    switch (code) {
    case 0x2:
        if (game_exit_requested != 0) {
            break;
        }
        game_save_race_result(1);
        game_race_state.next_game_mode = 0xE;
        game_request_exit();
        break;
    case 0x4:
        game_goto_next_stage();
        break;
    case 0x8:
        game_restart(0);
        break;
    case 0x20:
        game_goto_setting();
        break;
    case 0x40:
        if (game_exit_requested != 0) {
            break;
        }
        game_next_mode = 1;
        race_select.flags |= 0x20;
        fade_begin(0, 0x1E, game_ui_event_manager);
        sound_fade_flags |= 0x2C;
        game_exit_requested = 1;
        if (game_race_state.mode == 0) {
            game_standings_reset_enabled = 0;
        }
        car_set_debug_enabled(0);
        break;
    case 0x80:
        game_restart(1);
        break;
    case 0x100:
        replay_pack();
        rep_memcard_set_next_state(0);
        game_hold_menu_cursor();
        break;
    case 0x2000:
        game_request_exit();
        break;
    case 0x200:
        ghost_request_state(0xB);
        break;
    }
}
/* fzgx:end game_race_result_main */

/* fzgx:begin game_race_result_exit */
/* game_race_result_exit: block-private types (p0b) */
/* GamePlayer: see GamePlayer */

static inline void game_fill_unfinished_places(void)
{
    s32 k;
    s32 i;
    GamePlayer *p;
    for (i = 0; i < game_race_state.racer_count; i++) {
        p = &game_race_state.players[i];
        if (p->race_places[game_race_state.race_index] == 0xFF) {
            for (k = 0; k < game_race_state.racer_count; k++) {
                if (i == game_race_state.rank_order[k]) {
                    break;
                }
            }
            p->race_places[game_race_state.race_index] = k;
            p->race_scores[game_race_state.race_index] = 0;
            if (game_race_state.mode != 0) {
                if (k < 30) {
                    p->race_points[game_race_state.race_index] = game_race_points_by_place[k];
                } else {
                    p->race_points[game_race_state.race_index] = 0;
                }
            }
            p->total_points += p->race_points[game_race_state.race_index];
        }
    }
}

static inline void game_save_race_places(void)
{
    s32 k;
    for (k = 0; k < game_race_state.racer_count; k++) {
        game_saved_race_places[game_race_state.rank_order[k]] = k;
    }
    for (k = 0; k < game_race_state.racer_count; k++) {
        game_saved_destroy_counts[k] = game_race_state.players[k].race_destroy_counts[game_race_state.race_index];
    }
}

void game_race_result_exit(void)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        force_effect_reset(i);
    }
    RumbleStopAll();
    sound_enable_car_sounds();
    event_set_manager(game_main_event_manager);
    car_restore_all_player_control();
    debug_text_clear();
    if (!(game_race_state.flags & 0x800)) {
        game_fill_unfinished_places();
        game_save_race_places();
        game_award_gp_prizes();
    }
    if (game_going_next_stage != 0) {
        game_going_to_settings = 1;
    }
    if (game_going_to_settings != 0) {
        game_restore_race_places();
        game_race_state.target_time = 0;
        game_race_state.booster_point_min = 0;
        game_race_state.booster_point_step = 0;
        game_race_state.pilot_point_rate_level = 0;
        game_race_state.max_speed_point_min = 1500;
        rep_memcard_exit();
        enemy_ctrl_free();
        event_set_manager(game_main_event_manager);
        if (game_enemy_control_event != 0) {
            event_remove(game_enemy_control_event);
            game_enemy_control_event = 0;
        }
        event_set_manager(game_draw_event_manager);
        if (game_enemy_draw_event != 0) {
            event_remove(game_enemy_draw_event);
            game_enemy_draw_event = 0;
        }
        enemy_ctrl_set_enabled(0);
        game_stage_release();
        scene_models_free(2);
        phys_free();
        event_set_manager(game_main_event_manager);
        event_remove(game_stage_calc_event);
        event_remove(game_background_calc_event);
        event_remove(game_phys_obj_calc_event);
        event_set_manager(game_draw_event_manager);
        event_remove(game_calc_light_event);
        event_remove(game_calc_light_late_event);
        event_remove(game_car_calc_light_event);
        event_remove(game_fog_event);
        event_remove(game_stage_disp_event);
        event_remove(game_background_disp_event);
        event_remove(game_phys_obj_disp_event);
        event_remove(game_phys_obj_post_disp_event);
        event_remove(game_phys_shadow_event);
        event_remove(game_yajirushi_disp_event);
    }
    if (game_going_next_stage != 0) {
        game_race_state.race_index++;
    }
    if (game_faces_active != 0) {
        event_set_manager(game_main_event_manager);
        if (game_face_event != -1) {
            event_remove(game_face_event);
            game_face_event = -1;
        }
        event_set_manager(game_draw_event_manager);
        if (game_face_disp_events[0] != -1) {
            event_remove(game_face_disp_events[0]);
            game_face_disp_events[0] = -1;
        }
        face_free_all();
        game_faces_active = 0;
    }
    game_race_state.flags &= ~0x01000000;
    if (game_saved_sound_enabled != 0) {
        game_race_state.flags |= 0x00100000;
    }
}
/* fzgx:end game_race_result_exit */

/* fzgx:begin game_fail_result_init */
/* game_fail_result_init: block-private types (p0b) */

void game_fail_result_init(void) {
    mode_set_draw_before_exit(0);
    if (game_race_state.mode != 5) {
        hud_hide_all();
    }
    game_race_state.flags |= 0x2000;
    event_set_manager(game_main_event_manager);
    if (game_race_state.flags & 0x800000) {
        if (replay_state.task != 0) {
            if (replay_is_recording() != 0) {
                replay_add_goal_events();
            }
            event_remove(replay_state.task);
            replay_state.task = 0;
        }
        replay_pause();
    }
    game_menu_cursor = -1;
    game_set_menu_port();
    game_submode_timer = 0;
}
/* fzgx:end game_fail_result_init */

/* fzgx:begin game_fail_result_main */
/* game_fail_result_main: block-private types (p0b) */
/* GamePlayer: see GamePlayer */

void game_fail_result_main(void)
{
    u32 result;
    u32 flags;
    s32 ok;
    u32 j;
    s32 r;

    game_step_blocks_pause_menu = 0;
    if (game_race_state.fail_result_main != NULL) {
        result = game_race_state.fail_result_main(&game_race_state);
        if (result & 4) {
            game_step_blocks_pause_menu = 1;
        }
        if (result & 2) {
            game_request_exit();
        }
        if (result & 1) {
            return;
        }
    }
    if (game_race_state.machine_stock == 0) {
#if VERSION != VERSION_JPN
        if (++game_submode_timer > 300) {
            game_submode_timer = 300;
        }
#endif
        if (
#if VERSION != VERSION_JPN
            game_submode_timer >= 300 &&
#endif
            game_is_a_pressed() != 0 && game_exit_requested == 0 &&
            game_next_submode != 0x2D && game_submode != 0x2D && fade_is_active() == 0 &&
            game_gameover_started == 0) {
            game_start_gameover_event();
        }
        return;
    }
    if (game_menu_cursor == -1 && game_submode_timer == 0) {
        ok = 1;
        flags = 0x2028;
        if (game_race_state.mode != 5 && game_race_state.mode != 1) {
            flags |= 0x40;
        }
        for (j = 0; j < game_race_state.player_count; j++) {
            if (game_view_end_timers[j] != 0) {
                ok = 0;
                break;
            }
        }
        if (ok == 0) {
            return;
        }
        r = game_open_menu(flags, 1);
        game_menu_y = (f32)(450 - r);
        game_menu_x = 620.0f - game_menu_width / 2.0f;
        game_submode_timer = 1;
    }
    if (game_exit_requested != 0 || game_gameover_started != 0) {
        return;
    }
    if (ghost_is_saving() != 0 || rep_memcard_is_busy() != 0) {
        game_race_state.flags |= 2;
        return;
    }
    game_race_state.flags &= ~2;
    switch (game_menu_kind == 1 ? game_menu_choice : -2) {
    case 0x8:
        game_restart(0);
        break;
    case 0x20:
        game_goto_setting();
        break;
    case 0x40:
        if (game_exit_requested != 0) {
            break;
        }
        game_next_mode = 1;
        race_select.flags |= 0x20;
        fade_begin(0, 0x1E, game_ui_event_manager);
        sound_fade_flags |= 0x2C;
        game_exit_requested = 1;
        if (game_race_state.mode == 0) {
            game_standings_reset_enabled = 0;
        }
        car_set_debug_enabled(0);
        break;
    case 0x80:
        game_restart(1);
        break;
    case 0x100:
        replay_pack();
        rep_memcard_set_next_state(0);
        game_hold_menu_cursor();
        break;
    case 0x2000:
        game_request_exit();
        break;
    }
}
/* fzgx:end game_fail_result_main */

/* fzgx:begin game_fail_result_exit */
void game_fail_result_exit(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        force_effect_reset(i);
    }
    RumbleStopAll();
    game_race_state.flags &= ~0x2000;
    debug_text_clear();
    if (game_going_next_stage != 0) {
        game_going_to_settings = 1;
    }
    if (game_going_to_settings != 0) {
        game_restore_race_places();
        game_race_state.target_time = 0;
        game_race_state.booster_point_min = 0;
        game_race_state.booster_point_step = 0;
        game_race_state.pilot_point_rate_level = 0;
        game_race_state.max_speed_point_min = 0x5DC;
        rep_memcard_exit();
        enemy_ctrl_free();
        event_set_manager(game_main_event_manager);
        if (game_enemy_control_event != 0) {
            event_remove(game_enemy_control_event);
            game_enemy_control_event = 0;
        }
        event_set_manager(game_draw_event_manager);
        if (game_enemy_draw_event != 0) {
            event_remove(game_enemy_draw_event);
            game_enemy_draw_event = 0;
        }
        enemy_ctrl_set_enabled(0);
        game_stage_release();
        scene_models_free(2);
        phys_free();
        event_set_manager(game_main_event_manager);
        event_remove(game_stage_calc_event);
        event_remove(game_background_calc_event);
        event_remove(game_phys_obj_calc_event);
        event_set_manager(game_draw_event_manager);
        event_remove(game_calc_light_event);
        event_remove(game_calc_light_late_event);
        event_remove(game_car_calc_light_event);
        event_remove(game_fog_event);
        event_remove(game_stage_disp_event);
        event_remove(game_background_disp_event);
        event_remove(game_phys_obj_disp_event);
        event_remove(game_phys_obj_post_disp_event);
        event_remove(game_phys_shadow_event);
        event_remove(game_yajirushi_disp_event);
    }
    if (game_going_next_stage != 0) {
        game_race_state.race_index++;
    }
}
/* fzgx:end game_fail_result_exit */

/* fzgx:begin game_over_init */
// Starts the game over screen.

void game_over_init(void) {
    fade_begin(1, 0x1e, game_ui_event_manager);
    camera_set_type(3, 0);
    game_result_reset();

    game_submode_timer = 0;
    hud_hide_all();

    game_race_state.flags |= 0x8;
    sound_fade_flags |= 0x2c;
    bitmap_free_keep_heap(0x94);

    bitmap_load_to_heap(0x8a, 1);
    event_set_manager(game_draw_event_manager);
    event_set_level_skip_mask(0x20000);
    event_set_manager(game_main_event_manager);
    event_set_level_skip_mask(0x2c3);

    sound_bgm_play(sound_streams->bgm, 0x1e);
}
/* fzgx:end game_over_init */

/* fzgx:begin game_over_main */
/* game_over_main: block-private types (p0b) */
/* GamePlayer: see GamePlayer */

#define GAME_CLAMP_UNIT(x) ((x) < 0.0f ? 0.0f : ((x) > 1.0f ? 1.0f : (x)))

void game_over_main(void)
{
    FontDrawPacket packet;
    GameVec eye;
    GameVec at;
    GameVec up;
    f32 t;

    burner_reset_all();
    effect_reset();
    game_set_car_effects_enabled(0);
    t = (s32)game_submode_timer / 600.0f;
    if (t > 1.0f) {
        t = 1.0f;
    }
    {
        f32 dx, dy, dz, ay, az;
        dx = -60.0f * t;
        dy = -1.0f * t;
        dz = -11.0f * t;
        ay = 3.5f * t;
        az = -10.0f * t;
        eye.x = 30.0f + dx;
        eye.y = 3.0f + dy;
        eye.z = 35.0f + dz;
        at.x = 16.0f;
        at.y = 0.5f + ay;
        at.z = 3.0f + az;
    }
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    fix_camera_set_pose(&eye, &at, &up);
#if VERSION == VERSION_JPN
    game_submode_timer++;
#else
    if ((s32)++game_submode_timer > 1200) {
        game_submode_timer = 1200;
    }
#endif

    packet = sprite_default_packet;
    packet.image = 0x12;
    packet.x = 320.0f;
    packet.y = 240.0f;
    packet.scale_x = packet.scale_x * (640.0f / bitmap_get_image_width(0x12));
    packet.scale_y = packet.scale_y * (480.0f / bitmap_get_image_height(packet.image));
    {
        GXColor color = {0x00, 0x00, 0x00, 0x00};

        packet.color = color;
    }
    packet.flags = 10;
    packet.alpha = GAME_CLAMP_UNIT(0.25f * ((s32)game_submode_timer - 240) / 60.0f);
    packet.z = 60.0f;
    SprToBuf(&packet);

    packet = sprite_default_packet;
    packet.image = 0x8A01;
    packet.x = 320.0f;
    packet.y = 240.0f;
    packet.scale_x *= 6.5f;
    packet.scale_y *= 3.0f;
    {
        GXColor color = {0x50, 0x00, 0x00, 0x00};

        packet.color = color;
    }
    packet.flags = 10;
    packet.alpha = GAME_CLAMP_UNIT(0.25f * ((s32)game_submode_timer - 240) / 60.0f);
    packet.z = 50.0f;
    SprToBuf(&packet);

    packet = sprite_default_packet;
    packet.image = 0x8A00;
    packet.x = 320.0f;
    packet.y = 240.0f;
    packet.flags = 10;
    packet.alpha = GAME_CLAMP_UNIT(0.5f * ((s32)game_submode_timer - 60) / 60.0f);
    packet.z = 40.0f;
    SprToBuf(&packet);

    if (game_exit_requested == 0 &&
#if VERSION != VERSION_JPN
        game_submode_timer > 60 &&
#endif
        game_is_a_pressed() != 0) {
        game_request_exit();
    }
}
/* fzgx:end game_over_main */

/* fzgx:begin game_over_exit */
// Lets both event managers run again and frees the game over screen.

void game_over_exit(void) {
    event_set_manager(game_main_event_manager);
    event_set_level_skip_mask(0);
    event_set_manager(game_draw_event_manager);
    event_set_level_skip_mask(0);
    bitmap_free_keep_heap(0x8a);
    debug_text_clear();
}
/* fzgx:end game_over_exit */

/* fzgx:begin game_pilotpoint_init */
// game_pilotpoint_init: empty in retail (single blr).

void game_pilotpoint_init(void) {
}
/* fzgx:end game_pilotpoint_init */

/* fzgx:begin game_pilotpoint_main */
void game_pilotpoint_main(void) {
    if (game_exit_requested == 0) {
        game_next_mode = 0xD;
        sound_fade_flags |= 0x2C;
        game_exit_requested = 1;
    }
}
/* fzgx:end game_pilotpoint_main */

/* fzgx:begin game_pilotpoint_exit */
// game_pilotpoint_exit: empty in retail (single blr).

void game_pilotpoint_exit(void) {
}
/* fzgx:end game_pilotpoint_exit */

/* fzgx:begin game_ticket_init */
void game_ticket_init(void) {
    fade_begin(1, 0x1e, game_ui_event_manager);
    game_submode_timer = 0;
    hud_hide_all();
    game_race_state.flags |= 8;
    sound_fade_flags |= 0x2c;
}
/* fzgx:end game_ticket_init */

/* fzgx:begin game_ticket_main */
/* game_ticket_main: block-private types (p0b) */
/* GamePlayer: see GamePlayer */

void game_ticket_main(void)
{
    if (!game_exit_requested && ((pad_any_buttons.pressed.buttons >> 8) & 1)) {
        game_request_exit();
    }
}
/* fzgx:end game_ticket_main */

/* fzgx:begin game_ticket_exit */
void game_ticket_exit(void) {
    debug_text_clear();
}
/* fzgx:end game_ticket_exit */

/* fzgx:begin game_set_rival_cars */
void game_set_rival_cars(u8 count, u8 *cars, u8 *colors, u32 *load_flags) {
    u8 slot = game_player_car_count;
    s32 i;

    for (i = 0; i < count; i++) {
        game_racer_cars[slot + i] = cars[i];
        if (colors == NULL || colors[i] == 0xFF) {
            game_racer_colors[slot + i] = 0x10;
        } else {
            game_racer_colors[slot + i] = colors[i];
        }
        if (load_flags == NULL) {
            game_racer_car_flags[slot + i] = 0;
        } else {
            game_racer_car_flags[slot + i] = load_flags[i];
        }
        game_racer_balances[slot + i] = 50;
    }
    game_rival_car_count = count;
}
/* fzgx:end game_set_rival_cars */

/* fzgx:begin game_set_player_cars */
/* game_set_player_cars: block-private types (p0b) */

void game_set_player_cars(u8 count, u8 *cars, u8 *colors, u32 *load_flags) {
    s32 i;
    s32 n;

    n = 0;
    for (i = 0; n < count && i < 4; i++) {
        if (cars[i] == 0xFF) {
            continue;
        }
        game_racer_cars[n] = cars[i];
        if (colors == NULL || colors[i] == 0xFF) {
            game_racer_colors[n] = 1;
        } else {
            game_racer_colors[n] = colors[i];
        }
        if (load_flags == NULL) {
            game_racer_car_flags[n] = 0;
        } else {
            game_racer_car_flags[n] = load_flags[i];
        }
        game_menu_ports[n] = i;
        game_racer_balances[n] = race_select.balance[i];
        n++;
    }
    game_player_car_count = n;
    game_race_state.player_count = n;
}
/* fzgx:end game_set_player_cars */

/* fzgx:begin game_set_player_entrants */
/* game_set_player_entrants: block-private types (p0b) */

void game_set_player_entrants(u8 count, MachineEntrant *src) {
    s16 i;
    s16 n;

    n = 0;
    for (i = 0; n < count && i < 4; i++) {
        if (src[i].car == 0xFF) {
            continue;
        }
        game_racer_cars[n] = src[i].car;
        if (src[i].color == 0xFF) {
            game_racer_colors[n] = 1;
        } else {
            game_racer_colors[n] = src[i].color;
        }
        game_racer_car_flags[n] = 0;
        game_menu_ports[n] = i;
        mem_util_copy(&game_machine_records[n].entrant, &src[i], sizeof(MachineEntrant));
        game_racer_entrants[n] = &game_machine_records[n].entrant;
        n++;
    }
    game_player_car_count = n;
    game_race_state.player_count = n;
}
/* fzgx:end game_set_player_entrants */

/* fzgx:begin game_init_race_state */
/* game_init_race_state: block-private types (p0b) */

void game_init_race_state(RaceState *setup, u8 lap_count, u8 time_limit_laps, u8 course_or_cup, u8 next_game_mode, u8 racers, u32 flags) {
    u32 i;

    if (setup == NULL) {
        setup = &game_race_state;
    }
    setup->flags = flags;
    setup->lap_count = lap_count;
    setup->time_limit_laps = time_limit_laps;
    setup->mode = game_race_mode;
    if (game_race_mode == 1) {
        setup->cup = course_or_cup;
        setup->course_id = 0;
    } else {
        setup->cup = 0xFF;
        setup->course_id = course_or_cup;
    }
    setup->next_game_mode = next_game_mode;
    setup->racer_count = racers;
    setup->player_count = 0;
    setup->target_time = 0;
    setup->booster_point_min = 0;
    setup->booster_point_step = 0;
    setup->pilot_point_rate_level = 0;
    setup->max_speed_point_min = 1500;
    game_time_limit_set = 0;
    /* retail stores one byte at 0x26B7C (stb), though symbols.txt types game_count_up_event as 2-byte data */
    game_rival_car_count = 0;
    game_player_car_count = 0;
    game_demo_player_car_count = 1;
    for (i = 0; i < 30; i++) {
        game_racer_cars[i] = i;
        game_racer_colors[i] = 0x10;
        game_racer_car_flags[i] = 0;
        game_racer_entrants[i] = NULL;
    }
    setup->pilot_point_player = 0xFF;
    setup->pilot_point_use_first_player = 0xFF;
}
/* fzgx:end game_init_race_state */

/* fzgx:begin game_set_demo_player_car_count */
void game_set_demo_player_car_count(u8 value) {
    game_demo_player_car_count = value;
}
/* fzgx:end game_set_demo_player_car_count */

/* fzgx:begin game_get_race_state */
static inline s16 current_mode(void) {
    return mode_current;
}

// Copies the race state, or a default one when no game runs.

void game_get_race_state(RaceState *out) {
    if (game_initialized != 0 ||
        (u16)(current_mode() - 13) <= 1 ||
#if VERSION != VERSION_JPN
        current_mode() == 10 ||
#endif
        current_mode() == 16) {
        mem_util_copy(out, &game_race_state, sizeof(RaceState));
    } else {
        mem_util_set(out, 0, sizeof(RaceState));
    }
}
/* fzgx:end game_get_race_state */

/* fzgx:begin game_set_race_mode */
// Stores the value unless initialization has already occurred.

void game_set_race_mode(u8 value) {
    if (game_initialized == 0) {
        game_race_mode = value;
    }
}
/* fzgx:end game_set_race_mode */

/* fzgx:begin game_is_paused */
// Reports whether the relevant state is active and enabled.

s32 game_is_paused(void) {
    s32 result = 0;

    if (game_paused != 0 || (game_race_state.flags & 2) != 0 || game_pause_menu_open != 0) {
        if (game_initialized != 0) {
            result = 1;
        }
    }
    return result;
}
/* fzgx:end game_is_paused */

/* fzgx:begin game_request_start */
void game_request_start(void (*setup)(RaceState *), u8 hosted) {
    game_setup_callback = setup;
    game_is_hosted = hosted;
    game_start_requested = 1;
    game_ended = 0;
    game_exit_callback = 0;
}
/* fzgx:end game_request_start */

/* fzgx:begin game_set_exit_callback */
void game_set_exit_callback(void (*callback)(RaceState *gs)) {
    game_exit_callback = callback;
}
/* fzgx:end game_set_exit_callback */

/* fzgx:begin game_run_frame */
// Runs one frame of the game; returns 1 after it has ended.

int game_run_frame(void) {
    if (game_ended != 0) {
        return 1;
    }

    if (game_start_requested != 0) {
        game_init();
        game_start_requested = 0;
    }

    game_mode_main();
    timer_set_main_done();
    if ((game_race_state.flags & 4) == 0) {
        game_mode_draw();
    }

    if (game_ended != 0) {
        game_exit();
        return 1;
    }
    return 0;
}
/* fzgx:end game_run_frame */

/* fzgx:begin game_get_submode */
s16 game_get_submode(void) {
    return game_submode;
}
/* fzgx:end game_get_submode */

/* fzgx:begin game_get_goal_record */
CarProgress *game_get_goal_record(u8 index, f32 *max_speed, u8 *destroy_count) {
    u8 idx = index;
    *max_speed = game_goal_record_max_speeds[idx];
    *destroy_count = game_goal_record_destroy_counts[idx];
    return &game_goal_record_laps[idx];
}
/* fzgx:end game_get_goal_record */

/* fzgx:begin game_get_lap_count */
// Returns the current global status byte when the subsystem is enabled.

u8 game_get_lap_count(void) {
    if (game_initialized != 0) {
        return game_race_state.lap_count;
    }
    return 0;
}
/* fzgx:end game_get_lap_count */

/* fzgx:begin game_get_race_mode */
u32 game_get_race_mode(void) {
    if (game_initialized != 0) {
        return game_race_state.mode;
    }
    return 0xff;
}
/* fzgx:end game_get_race_mode */

/* fzgx:begin game_is_paused2 */
// Returns whether the running game is paused.

s32 game_is_paused2(void) {
    s32 result = 0;

    if (game_paused != 0 || (game_race_state.flags & 2) != 0 || game_pause_menu_open != 0) {
        if (game_initialized != 0) {
            result = 1;
        }
    }
    return result;
}
/* fzgx:end game_is_paused2 */

/* fzgx:begin game_is_pause_flag_set */
u32 game_is_pause_flag_set(void) {
    if (game_initialized == 0) {
        return 0;
    }
    return (game_race_state.flags & 2) ? 1 : 0;
}
/* fzgx:end game_is_pause_flag_set */

/* fzgx:begin game_get_machine_stock */
// Return the stored status byte when the game state is initialized.

s32 game_get_machine_stock(void) {
    if (game_race_state.mode == 1) {
        return game_race_state.machine_stock;
    }
    return -1;
}
/* fzgx:end game_get_machine_stock */

/* fzgx:begin game_get_course_id */
u8 game_get_course_id(void) {
    if (game_race_state.cup != 0xff) {
        return sels_get_cup_course(game_race_state.cup, game_race_state.race_index);
    }
    return game_race_state.course_id;
}
/* fzgx:end game_get_course_id */

/* fzgx:begin game_get_racer_car */
// Reads the byte selected by the low eight bits of the index.

u8 game_get_racer_car(u8 index) {
    return game_racer_cars[index & 0xff];
}
/* fzgx:end game_get_racer_car */

/* fzgx:begin game_get_racer_color */
u8 game_get_racer_color(u8 index) {
    return game_racer_colors[index & 0xff];
}
/* fzgx:end game_get_racer_color */

/* fzgx:begin game_get_racer_balance */
// Return the stored entry byte, or the indexed fallback when no entry exists.

u8 game_get_racer_balance(u8 index) {
    u32 masked = index & 0xff;
    MachineEntrant *entry = game_racer_entrants[masked];

    if (entry != 0) {
        return entry->balance;
    }

    return game_racer_balances[masked];
}
/* fzgx:end game_get_racer_balance */

/* fzgx:begin game_calc_standings */
void game_calc_standings(void)
{
    s32 lim = !((StandingsRaceState *)&game_race_state)->mode ? (s32)((StandingsRaceState *)&game_race_state)->player_count : ((StandingsRaceState *)&game_race_state)->racer_count;
    u8 mode;
    s32 kid;
    s32 j;
    s32 i = 0;
    s32 k;
    s32 id;
    s32 cnt;
    s32 score;
    s32 other;
    StandingsPlayer *p;

    for (j = 0; j < lim; i++, j++) {
        if (!((StandingsRaceState *)&game_race_state)->mode) {
            while (((StandingsRaceState *)&game_race_state)->rank_order[i] >= lim) {
                i++;
            }
        }
        id = ((StandingsRaceState *)&game_race_state)->rank_order[i];
        cnt = 0;
        p = &((StandingsRaceState *)&game_race_state)->players[id];
        if (!((StandingsRaceState *)&game_race_state)->mode) {
            score = ((StandingsRaceState *)&game_race_state)->vs_points[id];
            p->total_points = score;
            p->win_count = ((StandingsRaceState *)&game_race_state)->vs_win_counts[id];
        } else {
            score = p->total_points;
        }
        mode = ((StandingsRaceState *)&game_race_state)->mode;
        for (k = 0; k < ((StandingsRaceState *)&game_race_state)->racer_count; k++) {
            if (i == k) {
                continue;
            }
            kid = ((StandingsRaceState *)&game_race_state)->rank_order[k];
            if (!mode) {
                if (kid >= lim) {
                    continue;
                }
                other = ((StandingsRaceState *)&game_race_state)->vs_points[kid];
            } else {
                other = ((StandingsRaceState *)&game_race_state)->players[kid].total_points;
            }
            if (score < other) {
                cnt++;
            } else if (score == other && i > k) {
                cnt++;
            }
        }
        ((StandingsRaceState *)&game_race_state)->standings[cnt] = id;
        p->rank = cnt;
        if (!((StandingsRaceState *)&game_race_state)->race_index && ((StandingsRaceState *)&game_race_state)->mode) {
            p->prev_rank = cnt;
        }
    }
}
/* fzgx:end game_calc_standings */

/* fzgx:begin game_get_player_at_rank */
// Returns the player at this rank, -1 when a rival holds it.

s32 game_get_player_at_rank(u8 index) {
    if (index > 0x1d) {
        OSPanic("game.c", VERSION_SELECT(9812, 9825, 9747), "Error: Rank is wrong.\n");
    }

    if (game_race_state.player_count > game_race_state.rank_order[index]) {
        return game_race_state.rank_order[index];
    }

    return -1;
}
/* fzgx:end game_get_player_at_rank */

/* fzgx:begin game_set_time_limits */
/* game_set_time_limits: block-private types (p0b) */

void game_set_time_limits(s32 start_seconds, s32 lap_seconds, s32 gate1_seconds, s32 gate2_seconds, s32 gate3_seconds, u8 decrease_seconds)
{
    game_race_state.time_limit_table[0] = start_seconds * 60;
    game_race_state.time_extension_decrease = decrease_seconds;
    game_race_state.time_limit_table[1] = lap_seconds * 60;
    game_race_state.time_limit_table[2] = gate1_seconds * 60;
    game_race_state.time_limit_table[3] = gate2_seconds * 60;
    game_race_state.time_limit_table[4] = gate3_seconds * 60;
    game_time_limit_set = 1;
}
/* fzgx:end game_set_time_limits */

/* fzgx:begin game_preload_racer_car_archives */
void game_preload_racer_car_archives(void) {
    s16 i;
    s32 mode;
    u32 flags;
    char buffer[0x20];
    char file_name[0x20];

    archive_change_dir("vehicle/");
    load_queue_file("carcmntex.tpl", 1);

    i = 0;
    while (i < game_race_state.racer_count) {
        flags = game_car_entries[i].flags;
        mode = 0;
        if (flags & 0x100000) {
            mode = 1;
        }

        if (flags & 0xf0000000) {
            sprintf(buffer, "%s_p.arc.lz", car_get_file_name(game_car_entries[i].car, file_name, mode));
        } else {
            sprintf(buffer, "%s_e.arc.lz", car_get_file_name(game_car_entries[i].car, file_name, mode));
        }

        load_queue_file(buffer, 1);
        i++;
    }

    archive_change_dir("..");
}
/* fzgx:end game_preload_racer_car_archives */

/* fzgx:begin game_preload_customize_files */
static inline s32 game_car_lod_base(void)
{
    s32 lod = 4;
    s8 single;

    single = game_one_player();
    if (single) {
        lod = 0;
    }
    return lod;
}

void game_preload_customize_files(void)
{
    s16 lod;
    s8 i;
    s16 j;
    s32 lod_mask;
    s16 car;
    char name[0x40];
    char path[0x44];

    lod = game_car_lod_base();
    {
        s32 modes[5] = { 0x40000000, 0x40000000, 0x40000000, 0x20000000, 0x20000000 };

        lod_mask = modes[game_race_state.player_count];
    }
    if (mode_current == 10 || mode_current == 12) {
        return;
    }
    for (i = 0; i < game_race_state.player_count; i++) {
        car = game_racer_cars[i];
        if (car <= 40) {
            load_queue_file(sels_get_rob_arc_path(car, lod_mask), 1);
            av_file_change_dir("vehicle/");
            av_file_change_dir(car_get_file_name(car, path, 0));
            for (j = lod; j <= lod + 3; j++) {
                load_queue_file(car_get_tex_file_name(car, name, j, 0), 1);
            }
            av_file_change_dir("../../");
        }
    }
}
/* fzgx:end game_preload_customize_files */

/* fzgx:begin game_wait_for_loads */
void game_wait_for_loads(void) {
    while (load_is_busy() || som_is_thread_running()) {
        load_update();
        reset_exec();
        VIWaitForRetrace();
    }
}
/* fzgx:end game_wait_for_loads */

/* fzgx:begin game_save_aram_cursor */
void game_save_aram_cursor(u32* self) {
    self[0] = load_get_aram_cursor();
}
/* fzgx:end game_save_aram_cursor */

/* fzgx:begin game_get_submode_timer */
u32 game_get_submode_timer(void) {
    return game_submode_timer;
}
/* fzgx:end game_get_submode_timer */

/* fzgx:begin game_get_surviving_racer_count */
// Selects the mode-specific byte from the shared game state.

u32 game_get_surviving_racer_count(void) {
    if (game_race_state.flags & 0x00008000) {
        return game_race_state.racer_count;
    }
    return game_race_state.surviving_racer_count;
}
/* fzgx:end game_get_surviving_racer_count */

/* fzgx:begin game_set_target_time */
// Stores the value in the shared game state.

void game_set_target_time(u32 value) {
    game_race_state.target_time = value;
}
/* fzgx:end game_set_target_time */

/* fzgx:begin game_set_booster_point_params */
// Stores a value and its scaled companion in the shared game state.

void game_set_booster_point_params(u8 value, u32 input) {
    game_race_state.booster_point_min = value;
    game_race_state.booster_point_step = ((input / 5) >> 1);
}
/* fzgx:end game_set_booster_point_params */

/* fzgx:begin game_set_pilot_point_rate_level */
// Stores the byte value in the shared game state.

void game_set_pilot_point_rate_level(u8 value) {
    game_race_state.pilot_point_rate_level = value;
}
/* fzgx:end game_set_pilot_point_rate_level */

/* fzgx:begin game_set_max_speed_point_min */
// Store the current 16-bit value in the shared game state.

void game_set_max_speed_point_min(u16 value) {
    game_race_state.max_speed_point_min = value;
}
/* fzgx:end game_set_max_speed_point_min */

/* fzgx:begin game_get_player_count */
// Return the current game-state byte.

u32 game_get_player_count(void) {
    return game_race_state.player_count;
}
/* fzgx:end game_get_player_count */

/* fzgx:begin game_is_sound_enabled */
// Returns whether race sounds are on.

s32 game_is_sound_enabled(void) {
    if ((game_race_state.flags & 0x00100000) != 0 ||
        mode_current == 0x000c) {
        return 1;
    }
    return 0;
}
/* fzgx:end game_is_sound_enabled */

/* fzgx:begin game_request_immediate_exit */
// Leaves the game at once for the next mode.

void game_request_immediate_exit(void) {
    game_next_mode = game_race_state.next_game_mode;
    game_exit_requested = 1;
    game_immediate_exit_requested = 1;
}
/* fzgx:end game_request_immediate_exit */

/* fzgx:begin game_get_race_heap */
u32 game_get_race_heap(void) {
    return game_race_heap;
}
/* fzgx:end game_get_race_heap */

/* fzgx:begin game_reset_arrow_timers */
void game_reset_arrow_timers(void) {
    game_arrow_timers[0] = 0;
    game_arrow_timers[1] = 0;
    game_arrow_timers[2] = 0;
    game_arrow_timers[3] = 0;
}
/* fzgx:end game_reset_arrow_timers */

/* fzgx:begin yajirushi_disp */
#include "mathutil_mtxA_z_axis_scaled.h"

void yajirushi_disp(f32 unused_value) {
    s16 e;
    CarBody *a;
    u32 id;
    CarProgress *b;
    s32 cnt;
    u16 arrow_timer;
    s32 d;
    s16 xa;
    s16 ya;
    Vec3 vec;

    if (camera_is_free_active() == 0 && (s16)camera_get_current_view_kind() == 1 && game_submode < 42) {
        id = camera_get_current_view();
        e = camera_get_game_view_car((u8)id);
        if (e != -1) {
            a = (CarBody *)car_get_body(e);
            if (a != 0 && (a->flags & 0x800) == 0) {
                b = (CarProgress *)car_get_progress(e);
                if (b != 0) {
                    mathutil_mtxA_from_mtx(&a->body_mtx[0][0]);
                    mathutil_mtxA_z_axis_scaled(&vec, -1.0f);
                    if (a->restart_timer == 0 &&
                        mathutil_vec_cos_between_unchecked(&vec, &b->road_forward) < 0.5) {
                        if (game_arrow_timers[id] < 110) {
                            game_arrow_timers[id] += 1;
                        }
                    } else if (game_arrow_timers[id] != 0) {
                        game_arrow_timers[id] -= 1;
                    }
                    arrow_timer = game_arrow_timers[id];
                    d = arrow_timer - 60;
                    if (d < 0) {
                        cnt = 0;
                    } else {
                        cnt = 20;
                        if (d <= 20) {
                            cnt = d;
                        }
                    }
                    if (cnt != 0) {
                        psvec_scale(&b->road_forward, (1000000.0f), &vec.x);
                        psvec_add(&a->pos, &vec.x, &vec.x);
                        mathutil_mtxA_from_mtxB();
                        mathutil_mtxA_tf_point(&vec, &vec);
                        mathutil_vec_to_pitch_yaw(&vec, &xa, &ya);
                        mathutil_mtxA_from_translate_xyz((0.0f), (game_frame_count % 15) / (14.0f), (0.0f));
                        mathutil_mtxA_to_mtx(av_system_mathutil_data->scratchMtx);
                        mathutil_mtxA_from_translate_xyz((0.0f), (-0.100000001f), (-2.0f));
                        mathutil_mtxA_rotate_y(ya);
                        mathutil_mtxA_rotate_x(xa);
                        mathutil_mtxA_rigid_inv_tf_origin(&vec);
                        mathutil_mtxA_rotate_z((s16)-mathutil_atan2(vec.x, vec.y));
                        gxutil_load_pos_nrm_mtxA();
                        if (cnt < 20) {
                            objput_set_alpha(cnt / (20.0f));
                        }
                        objput_load_or_clear_tex_mtxs(1);
                        objput_set_tex_mtx(0, av_system_mathutil_data->scratchMtx);
                        objput_draw_model_immediate(scene_models[SCENE_MODELS_RACE]->entries[33].model);
                        objput_load_or_clear_tex_mtxs(0);
                    }
                }
            }
        }
    }
}

/* fzgx:end yajirushi_disp */

/* fzgx:begin game_set_pause_flag */
void game_set_pause_flag(u32 paused) {
    u32 flags;
    flags = (game_race_state.flags & 0xFFFFFFFD);
    if ((s32)paused != 0) {
    flags = (game_race_state.flags | 2);
    }
    game_race_state.flags = flags;
}
/* fzgx:end game_set_pause_flag */

/* fzgx:begin game_get_countdown_timer */
s32 game_get_countdown_timer(void) {
    return game_countdown_timer;
}
/* fzgx:end game_get_countdown_timer */

/* fzgx:begin game_is_replay_enabled */
u32 game_is_replay_enabled(void) {
    return game_race_state.flags & 0x00800000;
}
/* fzgx:end game_is_replay_enabled */

/* fzgx:begin game_is_initialized */
u8 game_is_initialized(void) {
    return game_initialized;
}
/* fzgx:end game_is_initialized */

/* fzgx:begin game_is_rolling_start */
u32 game_is_rolling_start(void) {
    return game_race_state.flags & 0x100;
}
/* fzgx:end game_is_rolling_start */

/* fzgx:begin game_are_effects_disabled */
u32 game_are_effects_disabled(void) {
    return game_race_state.flags & 0x01000000;
}
/* fzgx:end game_are_effects_disabled */

/* fzgx:begin game_set_car_effects_enabled */
// Toggles the 0x02000000 status flag according to the requested state.

void game_set_car_effects_enabled(s32 enabled) {
    game_race_state.flags = enabled != 0
        ? game_race_state.flags & ~0x02000000
        : game_race_state.flags | 0x02000000;
}
/* fzgx:end game_set_car_effects_enabled */

/* fzgx:begin game_are_car_effects_disabled */
// Returns whether the car effects are switched off.

u32 game_are_car_effects_disabled(void) {
    return game_race_state.flags & 0x02000000;
}
/* fzgx:end game_are_car_effects_disabled */

/* fzgx:begin game_get_class */
// Returns the chosen class, 0-3.

u8 game_get_class(void) {
    return race_select.class_id;
}
/* fzgx:end game_get_class */

/* fzgx:begin game_set_start_flags */
void game_set_start_flags(s32 value) {
    if (value != 0) {
        game_start_flags |= value;
    } else {
        game_start_flags = 0;
    }
}
/* fzgx:end game_set_start_flags */

/* fzgx:begin game_clear_start_flags */
void game_clear_start_flags(u32 mask) {
    if (mask == 0) {
        game_start_flags_keep_mask = 0xffffffff;
    } else {
        game_start_flags_keep_mask &= ~mask;
    }
}
/* fzgx:end game_clear_start_flags */

/* fzgx:begin game_reset_standings */
void game_reset_standings(void) {
    u32 i;
    RaceState *p;
    game_race_state.vs_points[0] = 0;
    game_race_state.vs_win_counts[0] = 0;
    game_race_state.vs_points[1] = 0;
    game_race_state.vs_win_counts[1] = 0;
    game_race_state.vs_points[2] = 0;
    game_race_state.vs_win_counts[2] = 0;
    game_race_state.vs_points[3] = 0;
    game_race_state.vs_win_counts[3] = 0;
    p = &game_race_state;
    for (i = 5; i != 0; i--) {
        p->players[0].prev_rank = 0;
        p->players[0].rank = 0;
        p->players[0].total_points = 0;
        p->players[1].prev_rank = 0;
        p->players[1].rank = 0;
        p->players[1].total_points = 0;
        p->players[2].prev_rank = 0;
        p->players[2].rank = 0;
        p->players[2].total_points = 0;
        p->players[3].prev_rank = 0;
        p->players[3].rank = 0;
        p->players[3].total_points = 0;
        p->players[4].prev_rank = 0;
        p->players[4].rank = 0;
        p->players[4].total_points = 0;
        p->players[5].prev_rank = 0;
        p->players[5].rank = 0;
        p->players[5].total_points = 0;
        p = (RaceState *)((u8 *)p + 6 * sizeof(GamePlayer));
    }
    mmu_set_write_protect(0x80000000, 8192, 1);
}
/* fzgx:end game_reset_standings */

/* fzgx:begin game_start_prize_message */
void game_start_prize_message(TaskManager *calc_manager, TaskManager *disp_manager) {
    TaskManager *value;

    if (game_prize_message.tickets != 0) {
        game_prize_message.page = 0;
    } else if (ticket_has_new_ghost(&game_prize_message)) {
        game_prize_message.page = 1;
    } else if (ticket_has_new_chapter(&game_prize_message)) {
        game_prize_message.page = 2;
    } else if (ticket_has_new_music(&game_prize_message)) {
        game_prize_message.page = 3;
    } else if (game_prize_message.car_count + game_prize_message.part_count + game_prize_message.arcade_count == 0) {
        return;
    } else {
        game_prize_message.page = 4;
    }

    value = event_set_manager(calc_manager);
    event_set("ticket_control", (TaskCallback)ticket_control, &game_prize_message, 30);
    event_set_manager(disp_manager);
    event_set("disp_ticket_message", (TaskCallback)disp_ticket_message, &game_prize_message, 30);
    event_set_manager(value);
    game_prize_message.active = 1;
    game_format_prize_message(&game_prize_message);
}
/* fzgx:end game_start_prize_message */

/* fzgx:begin game_start_prize_message_in_game */
void game_start_prize_message_in_game(void) {
    game_start_prize_message(game_main_event_manager, game_draw_event_manager);
}
/* fzgx:end game_start_prize_message_in_game */

/* fzgx:begin game_is_diamond_cup_earned */
int game_is_diamond_cup_earned(void) {
    int i;
    int won_class1;
    int won_class2;
    int won_class3;

    if ((int)game_progress_is_diamond_cup_unlocked() != 0) {
        return 1;
    }
    for (i = 0; i < 3; i++) {
        won_class1 = game_progress_is_cup_won(1, i);
        won_class2 = game_progress_is_cup_won(2, i);
        won_class3 = game_progress_is_cup_won(3, i);
        if (won_class1 == 0 && won_class2 == 0 && won_class3 == 0) {
            return 0;
        }
    }
    return 1;
}
/* fzgx:end game_is_diamond_cup_earned */

/* fzgx:begin game_is_master_class_earned */
int game_is_master_class_earned(void) {
    int result;

    if ((int)game_progress_is_master_class_unlocked() != 0) {
        return 1;
    }
    if (game_progress_is_cup_won(2, 0) == 0) {
        return 0;
    }
    if (game_progress_is_cup_won(2, 1) == 0) {
        return 0;
    }
    result = game_progress_is_cup_won(2, 2);
    return result != 0;
}
/* fzgx:end game_is_master_class_earned */

/* fzgx:begin game_get_venue_bitmap_id */
s32 game_get_venue_bitmap_id(u32 index) {
    static const s16 table[14] = {
        0xB5, 0xB6, 0xAD, 0xB3, 0xB8, 0xB2, 0xB1, 0xAE, 0xB4, 0xB9, 0xB0, 0xAF, 0xB7, -1,
    };

    return table[background_venue_ids[background_index_by_course[index]] - 1];
}
/* fzgx:end game_get_venue_bitmap_id */

/* fzgx:begin game_is_a_pressed */
int game_is_a_pressed(void) {
    s32 i;

    if (game_race_state.player_count != 0) {
        for (i = 0; i < game_race_state.player_count; i++) {
            if ((pad_buttons[game_menu_ports[i]].pressed.buttons >> 8) & 1) {
                return 1;
            }
        }
    } else if ((pad_buttons[0].pressed.buttons >> 12) & 1) {
        return 1;
    }
    return 0;
}
/* fzgx:end game_is_a_pressed */

/* fzgx:begin game_is_start_pressed */
int game_is_start_pressed(void) {
    s32 i;

    if (game_race_state.player_count != 0) {
        for (i = 0; i < game_race_state.player_count; i++) {
            if ((pad_buttons[game_menu_ports[i]].pressed.buttons >> 12) & 1) {
                return 1;
            }
        }
    } else if ((pad_buttons[0].pressed.buttons >> 12) & 1) {
        return 1;
    }
    return 0;
}
/* fzgx:end game_is_start_pressed */

/* fzgx:begin game_draw_menu_widget_confirm */
/* The colour step of the menu widget. Retail has it inlined in game_update_menu_widget. Its ten colour constants (.rodata
 * ED0..EF4) come before the constants of game_draw_menu_widget_confirm, so its place is here. */
static inline void game_step_menu_widget_colors(GameMenuWidget *self) {
    GXColor *other;

    self->answer &= 1;
    if (self->answer != 0) {
        GXColor selected = {0xFF, 0xF2, 0x00, 0xFF};

        self->no_color = selected;
        other = &self->yes_color;
    } else {
        GXColor selected = {0xFF, 0xF2, 0x00, 0xFF};

        self->yes_color = selected;
        other = &self->no_color;
    }
    {
        GXColor limit = {0xFF, 0xFF, 0xFF, 0x96};

        if (other->r < limit.r - 0x14) {
            other->r += 0x14;
        } else {
            GXColor end = {0xFF, 0xFF, 0xFF, 0x96};

            other->r = end.r;
        }
    }
    {
        GXColor limit = {0xFF, 0xFF, 0xFF, 0x96};

        if (other->g < limit.g - 0x14) {
            other->g += 0x14;
        } else {
            GXColor end = {0xFF, 0xFF, 0xFF, 0x96};

            other->g = end.g;
        }
    }
    {
        GXColor limit = {0xFF, 0xFF, 0xFF, 0x96};

        if (other->b < limit.b - 0x14) {
            other->b += 0x14;
        } else {
            GXColor end = {0xFF, 0xFF, 0xFF, 0x96};

            other->b = end.b;
        }
    }
    {
        GXColor limit = {0xFF, 0xFF, 0xFF, 0x96};

        if (other->a > limit.a + 0x14) {
            other->a -= 0x14;
        } else {
            GXColor end = {0xFF, 0xFF, 0xFF, 0x96};

            other->a = end.a;
        }
    }
}

void game_draw_menu_widget_confirm(GameMenuWidget *obj) {
    f32 h;
    f32 fade;
    f32 lineH;
    s32 i;
    char *text;

    fade = obj->open;
    text = bg_win_translate_string(obj->text);
    font_reset();
    font_enable_shadow();
    font_set_z(obj->z - 0.001f);
    font_set_align(1);
    font_set_space_scale(0.4f);
    font_enable_flags(0x80000000);
    font_set_type(0x2a);
    font_set_scale(0.75f, 0.75f * obj->open);
    obj->width = (s32)(150.0f + font_get_max_width(text));
    if (obj->width < 360.0f) {
        obj->width = 360.0f;
    }
    h = font_get_height(text);
    lineH = 30.0f + h;
    h *= 0.3f;
    obj->height = 90.0f + lineH;
    {
        GXColor color = {0xFF, 0xFF, 0xFF, 0x00};

        font_set_color(color);
    }
    font_set_alpha(obj->open);
    font_set_pos(obj->x, h + ((obj->y - lineH) + (1.0f - fade) * lineH));
    font_print(text);
    font_set_pos(obj->x, h + ((obj->y - 10.0f) + 10.0f * (1.0f - fade)));
#if VERSION == VERSION_JPN
    font_print(bg_win_translate_string("Are you sure?"));
#endif
    for (i = 0; i < 2; i++) {
        char *labels[2] = {"YES", "NO"};
        GXColor color = (&obj->yes_color)[i];
        f32 alpha;

        font_set_color(color);
        alpha = fade * ((&obj->yes_color)[i].a / 255.0f);
        if (alpha < 0.0f) {
            alpha = 0.0f;
        }
        font_set_alpha(alpha);
        font_set_pos((obj->x - 90.0f) + (i * 180), h + (obj->y + 20.0f * fade));
        font_print(bg_win_translate_string(labels[i]));
    }
}
/* fzgx:end game_draw_menu_widget_confirm */

/* fzgx:begin game_init_menu_widget */
void game_init_menu_widget(GameMenuWidget *obj) {
    mem_util_set(obj, 0, 0x30);
    obj->z = 0.0006f;
    {
        GXColor color = {0xFF, 0xFF, 0xFF, 0x96};
        obj->no_color = color;
    }
    obj->yes_color = obj->no_color;
    obj->x = 320.0f;
    obj->y = 240.0f;
    obj->width = 200.0f;
    obj->height = 200.0f;
    obj->flags |= 1;
}
/* fzgx:end game_init_menu_widget */

/* fzgx:begin game_update_menu_widget */
void game_update_menu_widget(GameMenuWidget *obj) {
    switch (obj->state) {
    case 2:
        game_step_menu_widget_colors(obj);
        break;
    case 0:
    case 1:
        break;
    default:
        return;
    }
    if (obj->answer != obj->last_answer) {
        sound_se_play_always(0xA9011300);
        obj->last_answer = obj->answer;
    }
    if (obj->flags & 2) {
        sound_se_play_always(0xA9011100);
        obj->flags &= ~3;
    } else if (obj->flags & 4) {
        sound_se_play_always(0xA9011000);
        obj->flags &= ~5;
    }
}
/* fzgx:end game_update_menu_widget */

/* fzgx:begin GameMenuWidgetDisp */

void GameMenuWidgetDisp(GameMenuWidget *obj) {
    f32 scale;
    s32 width;
    s32 height;
    s32 frameWidth;
    s32 frameHeight;
    FontDrawPacket packet;

    if (obj->flags & 1) {
        if (obj->open < 0.92f) {
            obj->open += 0.08f;
        } else {
            obj->open = 1.0f;
        }
    } else {
        if (obj->open > 0.08f) {
            obj->open -= 0.08f;
        } else {
            obj->open = 0.0f;
            return;
        }
    }
    scale = 1.1f * obj->open;
    if (scale > 1.0f) {
        scale = 1.0f;
    }
    switch (obj->state) {
    case 1:
        if (obj->state1_size_skip != 0) {
            break;
        }
    case 0:
        width = obj->width * scale;
        height = obj->height * scale;
        break;
    case 2:
        game_draw_menu_widget_confirm(obj);
        width = obj->width;
        height = obj->height * scale;
        break;
    default:
        return;
    }
    packet = sprite_default_packet;
    packet.x = obj->x;
    packet.y = obj->y;
    packet.z = obj->z;
    packet.flags = 10;
    packet.image = 2;
    packet.alpha = obj->open;
    frameWidth = 3.0f * (18.0f * obj->open);
    frameHeight = 3.0f * (45.0f * obj->open);
    if (frameWidth > 18 || width > 18) {
        frameWidth = 18;
    }
    if (frameHeight > 45 || height > 45) {
        frameHeight = 45;
    }
    sprite_draw_nine_slice_tiled(&packet, frameWidth, frameHeight, width, height);
    {
        GXColor color = {0xFF, 0xFF, 0xFF, 0x00};

        font_set_color(color);
    }
    font_disable_shadow();
}
/* fzgx:end GameMenuWidgetDisp */

/* fzgx:begin game_get_mission_display_state_ptr */
u8 *game_get_mission_display_state_ptr(void) {
    return game_mission_display_state;
}
/* fzgx:end game_get_mission_display_state_ptr */

/* fzgx:begin game_get_rival_car_index */
s32 game_get_rival_car_index(void) {
    s32 i;
    s32 n;
    u8 race_index;
    u8 min;
    u8 v;

    if (game_race_state.mode == 5) {
        return story_progress.rival_car;
    }
    if (game_race_state.mode != 1) {
        return -1;
    }
    race_index = game_race_state.race_index;
    if (race_index == 0) {
        return -1;
    }
    n = game_race_state.racer_count;
    min = game_race_state.player_count;
    for (i = 0; i < n; i++) {
        v = game_race_state.standings[i];
        if ((s32)v >= min) {
            if (game_race_state.players[v].race_places[race_index] != 254) {
                return v;
            }
        }
    }
    return -1;
}
/* fzgx:end game_get_rival_car_index */

/* fzgx:begin game_is_menu_open */
s32 game_is_menu_open(void) {
    return (s8)game_menu_cursor != -1;
}
/* fzgx:end game_is_menu_open */

/* fzgx:begin game_reset_capture_count */
void game_reset_capture_count(void) {
    game_capture_count = 0;
}
/* fzgx:end game_reset_capture_count */

/* fzgx:begin game_capture */
typedef struct GameCaptureRect {
    s16 x;
    s16 y;
    s16 width;
    s16 height;
    s32 offset;
    s32 half_size;
} GameCaptureRect;

void game_capture(void) {
    u8 ok = 1;
    u32 n;
    void *buf;
    u8 sel;

    if (mode_current == 2) {
        f32 r;

        if (car_get_body(0)->kind > 0x29) {
            r = car_calc_screen_size(car_get_data(0), 0, 1, 0.5f);
        } else {
            r = car_calc_screen_size(car_get_data(0), 0, 0, 0.5f);
        }
        if (r < 80.0f || r > 400.0f) {
            ok = 0;
        }
    }
    if (game_capture_countdown_frames == 0) {
        return;
    }
    {
        GameCaptureRect rect = {0, 0, 640, 480, 0, 1};

        sel = ScrefcSetMode(0x25, &rect, 0);
    }
    if (game_capture_buffer == (void *)-1) {
        buf = boot_picture_image_ptr;
    } else {
        buf = game_capture_buffer;
    }
    screen_effect_set_image(sel, 0, buf);
    n = game_capture_countdown_frames - 1;
    game_capture_countdown_frames = n;
    if ((n < game_capture_frame_threshold && ok) || n == 0) {
        event_set_current_func(game_store_capture);
    }
}
/* fzgx:end game_capture */

/* fzgx:begin game_store_capture */
void game_store_capture(void) {
    u32 result;
    void *buffer;
    void *source;

    result = game_get_capture_aram_addr();
    buffer = game_capture_buffer;
    if (buffer == (void *)-1) {
        game_capture_buffer = NULL;
        source = boot_picture_image_ptr;
    } else {
        source = buffer;
    }

    ARQPostRequest((struct ARQRequest *)game_capture_arq_request, 0, 0, 1, (uintptr_t)source, result,
                game_capture_buffer_size, 0);

    game_capture_count = game_capture_count + 1;
    if (game_capture_count > 6 || result >= 0x00f95fff) {
        game_capture_count = 6;
    }

    event_finish_current();
}
/* fzgx:end game_store_capture */

/* fzgx:begin game_start_capture */
// Plans a picture capture at a random time in the race.

void game_start_capture(u32 frames) {
    u32 value;
    u32 half;
    u32 max;
    u32 remainder;

    if (mode_current == 0x10) {
        game_capture_buffer = (void *)-1;
    }

    game_capture_countdown_frames = frames;
    if (frames < 5) {
        game_capture_countdown_frames = 5;
    }

    value = (game_rand_seed) * 0x676A4B6B + 0x33CB;
    game_rand_seed = value;

    half = game_capture_countdown_frames >> 1;
    max = game_capture_countdown_frames - 5;
    remainder = ((value >> 16) & 0x7FFF) % half;
    game_capture_frame_threshold = half + remainder;
    if (game_capture_frame_threshold > max) {
        game_capture_frame_threshold = max;
    }

    event_set("game_capture", (TaskCallback)game_capture, 0, 1);
}
/* fzgx:end game_start_capture */

/* fzgx:begin game_get_capture_count */
u8 game_get_capture_count(void) {
    return game_capture_count;
}
/* fzgx:end game_get_capture_count */

/* fzgx:begin game_get_capture_aram_addr */
u32 game_get_capture_aram_addr(void) {
    return (((game_capture_count * (((GXGetTexBufferSize(320, 224, 1, 0, 0)) + 31) & ~0x1F)) + 0xF20000) + 16384);
}
/* fzgx:end game_get_capture_aram_addr */

/* fzgx:begin game_get_submode_frames */
u32 game_get_submode_frames(void) {
    return game_submode_frames;
}
/* fzgx:end game_get_submode_frames */

/* fzgx:begin game_is_restart_pending */
#if VERSION != VERSION_JPN
int game_is_restart_pending(void) {
    return game_restart_pending;
}
#endif
/* fzgx:end game_is_restart_pending */
