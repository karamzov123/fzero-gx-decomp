#include "types.h"
#include "dol/av_model.h"
#include "layout_check.h"
#include "game/accessory.h"
#include "game/name_tables.h"
#include "rel/main_rel/load_api.h"
#include "rel/main_rel/objput_api.h"
#include "rel/main_rel/frustum.h"
#include "dolphin/gx/GXFunc.h"
#include "dol/gxutil.h"
#include "dolphin/os/OSCache.h"
#include "dol/mathutil.h"
#include "dol/mem_util.h"
#include "msl/string.h"
#include "msl/stdio.h"
#include "rel/main_rel/heap.h"
#include "dolphin/gx/GXStruct.h"
#include "rel/main_rel/archive_load.h"
#include "version.h"
#include "ppc_intrinsics.h"
#include "rel/main_rel/globals.h"
#include "dolphin/types.h"
#include "game/vec3.h"
#include "game/pad.h"
#include "psvec.h"
#include "fpscr_floorf.h"
#include "sofdec/sj.h"
#include "game/rand.h"
#include "game/rob.h"

/* A model file a character wears or carries besides its own models. */
typedef struct {
    u16 chara_id;
    u16 index;
    char *name;
    char *motion_suffix;
} PartEntry;

/* The motions the debug viewer plays one after another. */
typedef struct RobMotionQueue {
    u8 count;
    u8 current;
    u16 motions[10];
    f32 blend[10];  /* frames over which the next motion blends in */
    f32 length[10];
    f32 frame;
    f32 total;
} RobMotionQueue;
CHECK_SIZE(RobMotionQueue, 0x70);

typedef struct RobTestCamera {
    u8 pad_0[0x1C];
    f32 fov;
} RobTestCamera;

/* A .ltt file. */
typedef struct RobLipFile {
    s32 count;
    RobLipFrame frames[1];
} RobLipFile;

/* One of the flames of TANAKA's rocket. */
typedef struct RobFlame {
    Vec3 pos;
    const char *name;
} RobFlame;

struct ADXTHandle;
void rob_set_motion(Rob *rob, RobSlot *slot, s32 motion); /* see game/rob_motion.h */
extern void ADXT_Stop(struct ADXTHandle *);
extern void *free_camera_get(void);
extern void camera_setup_view_mtx(void *);
extern s32 winning_get_spade_count(void);
extern void *archive_get_data(s32);
extern void archive_set_enabled(u32 value);
extern void ArchiveSetCurrent(intptr_t value);
extern s32 archive_load(const char *path);
extern u8 *archive_open_start_addr(const char *path);
extern void ArchiveFreeARC(s32 value);
extern s32 alloc_read(const char *path, void *file);
extern s32 archive_try_alloc_read(const char *path, void *file);
extern u32 archive_get_file_size(const char *path);
extern void archive_change_dir(const char *directory);
extern void archive_free_file_data(void *);
extern struct AvTextureList *archive_load_tpl(const char *path);
extern void offset_table_relocate(MotionArchive *archive);
#ifdef __MWERKS__
extern char *strtable_get(StringTable *table, u16 index);
#else
extern char *strtable_get(StringTable *table, u32 index);
#endif
extern s32 strtable_find(StringTable *table, const char *name);
extern MotaList *motasglist_create(void *file);
#ifdef __MWERKS__
extern void skl_blend_to_motion(Skeleton *skeleton, const MotionRange *range, u16 motion, s32 blend, u16 flags);
#else
extern void skl_blend_to_motion(Skeleton *skeleton, const MotionRange *range, u32 motion, u16 blend, u32 flags);
#endif
extern void skl_aim_joint_at(Skeleton *skeleton, u32 joint, Vec3 *target);
extern void *ord_tbl_get_entry_for_pos(Vec3 *);
extern s32 ord_tbl_get_entry_index(void *entry);
extern void objput_queue_model(AvModel *);
extern void objput_queue_model_at_entry(AvModel *, s32);
extern void objput_load_or_clear_tex_mtxs(s32);
extern void objput_set_tex_mtx(s32, void *);
extern void objput_set_tex_mtx_from_translate_xy(s32 value, f32 value1, f32 value2);
extern void objput_set_add_color(f32, f32, f32, f32);
extern void get_perspective(f32 *fovy, f32 *aspect, f32 *near, f32 *far);
extern void debug_text_printf(const char *format, ...);
extern void debug_text_set_pos_in_cells(int, int);
extern void debug_text_set_color(u8 color_code);
extern void free_camera_set_view(Vec3 *, Vec3 *, s16);
extern void render_claim_clear_color(GXColor color);
extern void OSResizeAlloc(void *, u32);
extern long OSGetAllocCellSize(void *);
extern void ADXT_StartFname(struct ADXTHandle *, const char *);
extern void av_load_free_model_archive(AvModelArchive *archive);
extern AvModel *av_load_find_model(AvModelArchive *archive, const char *name);
extern void av_load_init_archive_textures(AvModelArchive *archive, struct AvTextureList *textures);
extern void av_load_free_texture_list(struct AvTextureList *textures);
extern void gxutil_set_mat_color0(GXColor color);
extern void gxutil_set_amb_color0(GXColor color);
extern f32 (**av_disp_get_mtx_table(void))[4];
extern void *av_disp_reset_model_mtxs(AvModel *model, void **table);
#include "game/pad_state.h"
extern void mathutil_mtxA_set_3x3_identity(void);
extern void mathutil_mtxA_rigid_inv_tf_vec_xyz(Vec3 *, f32, f32, f32);
extern u32 game_rand_seed;
#include "game/game_main.h"
#include "mathutil_data.h"
extern void mathutil_mtxA_rotate_x(int value);
extern void mathutil_mtxA_rotate_y(int value);
extern void mathutil_mtxA_rotate_z(int value);
void car_draw_emblem_part_common(void * car, u32 part, u32 flags, f32 alpha);
void car_draw_emblem_part_animated(void *car, u32 part, f32 alpha);
void car_draw_emblem_part_placed(void *car, u32 part, f32 alpha);
void car_draw_emblem_part(void *car, u32 part, f32 alpha);
void *car_load_emblem_models(void *machine_record, s16 lod_mask);
uintptr_t car_get_emblem_work(u32 port);
void *car_get_name(s16 car, s16 language, void *name);
char *car_get_file_name(s16 car_type, char *name, s32 initialize);
char *car_get_tex_file_name(s16 car_type, char *name, u8 suffix, s32 initialize);
void car_free(void *car);
void car_free_stock_array(void *cars);
void car_preload_common_textures(void);
void car_preload_crash_models(void);
void car_init_load_entry(s8 car_id, u8 *entry);
void car_init_load_entry_e(u16 car_id, u8 *entry);
void car_init_load_entry_p(u16 car_id, u8 *entry);
void car_init_common_textures(void *model);
void car_get_common_file_name(s16 car_type, void *name);
void car_load(void *entry, void *car);
void car_load_array(u8 *cars, u8 *entries, s8 count);
s32 car_load_from_archive(s32 id, s32 mode, s32 use_common_name, void *car);
void car_free_with_archive(s32 arc, void *car);
void car_load_stock_emblem_models(void **p, s16 idx, s16 mask);
void car_free_stock_emblem_models(uintptr_t models);
s32 car_get_load_lod_mask(s32 value);
void car_set_all_start_hold(void);
void car_clear_all_start_hold(void);
void car_get_port_cars(void *out);
void car_set_port_and_camera_slot(u8 car_index, s8 port, s8 camera_slot);
void *car_get_machine_parameters(s16 port, s16 car_type, void *out);
void car_create_update_event(void *race, void *manager, void *car_callback);
void car_set_race_active(s32 enabled);
void car_apply_wheel_input(u8 *car);
u8 car_get_port_cpu_car_index(s16 index);
s16 car_get_crash_model_index(s16 value, s16 divisor);
void car_free_bodies(void);
void car_free_models(void);
void car_exit(void);
void car_set_grid_race_state(void *value);
s32 car_compare_grid_order(s16 *a, s16 *b);
void car_place_on_start_grid_common(f32 speed);
void car_calc_mtxA_from_grid_slot(s32 index, f32 road_flat_width);
void car_reset_at_speed(void *car, f32 speed);
void car_place_on_course(void *obj, f32 a, f32 b, f32 c, f32 d, int mode);
void car_place_on_start_grid(void);
void car_place_on_start_grid_at_speed(f32 speed);
void car_reset_cpu_drivers(void);
int car_get_own_player_index(void);
uintptr_t car_get_bodies(void);
void *car_get_body(int index);
void *car_get_progress(s32 index);
void car_get_body_mtx(int index, void *mtx);
void car_get_tilt_mtx(int index, void *mtx);
void car_get_model_mtx(int index, void *out_mtx);
u32 car_get_flags(int index);
u32 car_get_flags2(u32 index);
u32 car_get_surface_flags(int index);
f32 car_get_speed(int index);
f32 car_get_engine_speed(s32 index);
f32 car_get_camera_follow_rate(int index);
f32 car_get_camera_up_rate(int index);
u8 car_get_count(void);
u8 car_get_camera_slot(int index);
u16 car_get_restart_timer(int index);
u8 car_get_port(int index);
s8 car_get_kind(s8 index);
s32 car_get_port_car_index(u32 port);
u32 car_has_drifting_corner(u32 index);
f32 car_get_energy(int index);
u8 car_get_rank(int index);
u8 car_get_index_at_rank(int index);
s16 car_get_camera_road_up_flag(int index);
void *car_get_data(s8 index);
void *car_get_port_data(s32 port);
void car_get_road_forward(int index, u32 *out);
void car_get_road_up(int index, u32 *out);
u8 car_get_destroy_count(u32 index);
void car_reset_flash_timers(void);
void car_draw_parts(void *self, void *joint_source, s8 lod, f32 value);
void car_draw_parts_immediate(void *self, void *joint_source, s8 lod, f32 value);
void car_clear_time(u32 *p, u32 val);
void car_calc_mtxA_from_restart_pos(void *car);
void car_init_ranking_without_race(void);
void car_init_ranking(void *race);
u8 car_get_best_player_rank(void);
u8 car_get_worst_player_rank(void);
f32 car_get_best_player_race_distance(void);
f32 car_get_worst_player_race_distance(void);
f32 car_get_road_forward_x(u32 index);
f32 car_get_road_forward_y(u32 index);
f32 car_get_road_forward_z(u32 index);
f32 car_get_road_up_x(u32 index);
f32 car_get_road_up_y(u32 index);
f32 car_get_road_up_z(u32 index);
f32 car_get_road_flat_width(u32 index);
u32 car_get_lap(u32 index);
u32 car_get_branch_record_count(u32 index);
u32 car_get_branch(u32 index);
u32 car_get_sect(u32 index);
f32 car_get_sect_ratio(u32 index);
u32 car_get_followed_sect(u32 index);
u32 car_get_nearest_sect(u32 index);
f32 car_get_race_distance(u32 index);
f32 car_get_course_length(u32 index);
f32 car_get_lap_distance(u32 index);
u8 car_get_progress_rank(u32 index);
u8 car_get_unread_progress_byte(u32 index);
u16 car_get_yaw_on_road(u32 index);
f32 car_get_rel_xpos(u32 index);
u32 car_get_time_extension_gate_count(u32 index);
f32 car_get_pitch_input(u32 index);
f32 car_get_slide_input(u32 index);
f32 car_get_steer_input(u32 index);
f32 car_get_accel_input(s32 index);
f32 car_get_brake_input(s32 index);
s32 car_get_cpu_flags(s32 index);
s32 car_get_cpu_mode(s32 index);
CarBodyView *car_get_first_body(void);
void *car_get_kind_ptr(void);
void *car_get_pos_ptr(void);
u32 *car_get_pos_y_ptr(void);
u32 *car_get_pos_z_ptr(void);
u8 *car_get_count_ptr(void);
u32 *car_get_unread_data_bytes_ptr(void);
void *car_get_data_kind_ptr(void);
void *car_get_tex_size_ptr(void);
void *car_get_tex_percent_ptr(void);
void *car_get_vtx_num_ptr(void);
void *car_get_vtx_percent_ptr(void);
f32 car_get_side_gap(u32 a, s32 b);
f32 car_get_course_gap(u32 a, s32 b);
u32 car_get_kind_flags(s16 index);
s16 car_get_cost(s16 index);
u32 car_is_owned(s16 car_type);
u32 car_is_available_as_rival(s16 index);
s16 car_count_available_as_rival(void);
void car_set_cpu_control(CarBodyView *car);
void car_set_all_cpu_control(void);
void car_restore_all_player_control(void);
s32 car_is_debug_enabled(void);
void car_set_debug_enabled(u8 value);
void car_measure_lod_draw_times(void);
void SetAllCarLOD(void);
void car_load_story_model(void);
void car_free_story_model(void);
void car_draw_story_model(void *mtx);
void car_begin_color_override(uintptr_t value);
void car_end_color_override(void);
void rob_init(Rob *rob, s32 idx, u32 mask, u32 mask2);
void rob_free_motions(Rob *rob);
void rob_test_print_part(Rob *rob, RobSlot *slot, s32 is_selected);
u32 rob_test_is_viewing(void);
void rob_test_init(void);
void rob_test_exec(Rob *rob);
void rob_test_exec_list_play(Rob *rob);
void rob_test_set_bg_color(void);
void rob_draw_common(Rob *rob, s32 is_clip);
void rob_set_part_motions(Rob *rob, const char *name);
void rob_blend_part_motions(Rob *rob, const char *name, f32 blend);
void rob_apply_root_motion(Rob *rob);
void rob_test_clear_motion_list(RobMotionQueue *queue);
void rob_test_init_motion_list(Rob *rob, RobMotionQueue *queue);
void rob_test_play_motion_list(Rob *rob, RobMotionQueue *queue);
void rob_test_advance_motion_list(RobMotionQueue *queue);
void rob_preload_skeletons(s32 id, u32 mask);
void rob_load_skeletons(Rob *rob);
void rob_free_skeletons(Rob *rob);
void rob_preload_motion_file(const char *path);
void rob_load_motion_table(RobSlot *slot, const char *path);
void rob_free_motion_table(RobSlot *slot);
void rob_load_or_preload_models(Rob *rob, s32 idx, u32 mask1, u32 mask2, s32 flag);
void rob_load_models(Rob *rob, u32 lod_mask, u32 color_mask);
void rob_preload_models(s32 character, u32 lod_mask, u32 color_mask);
void rob_free_models(Rob *rob);
void rob_load_motasglist(Rob *rob, const char *path);
void rob_free_motasglist(Rob *rob);
u16 rob_find_hand_motion_id(void *context, const char *name);
u16 rob_find_face_motion_id(void *context, const char *name);
u16 rob_find_eye_motion_id(void *context, const char *name);
u16 rob_find_acce_motion_id(void *context, const char *name);
u16 rob_find_acce_motion_id_by_index(Rob *rob, const char *name, s32 index);
u16 rob_find_lip_motion_id(void *context, const char *name);
void rob_draw_floor_grid(void *context);
void rob_test_focus_camera(Rob *rob);
s32 rob_find_motasglist_item(MotaList *list, s32 track_index, const char *name);
void rob_update_talk(Rob *rob);
void rob_draw_meka_fire(Rob *rob, Skeleton *skeleton);
u8 rob_load_talk(Rob *rob, const char *name);
s16 rob_free_talk(Rob *rob);
s32 rob_free_lip_archive(s16 archive);

/* sound_streams (sound/stcoli object, rel/main_rel/stcoli.h layout) */
#include "game/sound_streams.h"

/* TU B .bss 6E960..6EA00 */
s32 rob_test_cursor = 0;
s32 rob_test_chara_id = 0;
s32 rob_test_lod = 0;
s32 rob_test_color = 0;
s32 rob_test_is_bg_gray = 0;
s32 rob_test_talk_index = 0;
s32 rob_test_is_view_on = 0;
s32 rob_test_is_first_exec = 0;
s32 rob_test_is_list_play = 0;
s32 rob_test_needs_gray_clear = 0;
s16 rob_wheel_angle = 0;
u32 rob_find_acce_index = 0;
RobMotionQueue rob_test_motion_list_data;
/* TU B (retail rob.c) .data 209C0..27DE0, phase 1: every object in retail order (generated by gdata.py) */
char rob_test_name_str_gazelle[] = "GAZELLE";
char rob_test_name_str_jody[] = "JODY";
char rob_test_name_str_stewart[] = "STEWART";
char rob_chara_name_str_baba[] = "BABA";
char rob_test_name_str_goroh[] = "GOROH";
char rob_chara_name_str_pico[] = "PICO";
char rob_test_name_str_falcon[] = "FALCON";
char rob_test_name_str_octman[] = "OCTMAN";
char rob_test_name_str_ead[] = "EAD";
char rob_test_name_str_james[] = "JAMES";
char rob_chara_name_str_billy[] = "BILLY";
char rob_test_name_str_kate[] = "KATE";
char rob_chara_name_str_zoda[] = "ZODA";
char rob_test_name_str_jack[] = "JACK";
char rob_test_name_str_rex[] = "REX";
char rob_test_name_str_gordon[] = "GORDON";
char rob_test_name_str_guster[] = "GUSTER";
char rob_chara_name_str_beastman[] = "BEASTMAN";
char rob_chara_name_str_leon[] = "LEON";
char rob_test_name_str_arrow[] = "ARROW";
char rob_test_name_str_mrs[] = "MRS";
char rob_test_name_str_shio[] = "SHIO";
char rob_test_name_str_neelsen[] = "NEELSEN";
char rob_test_name_str_michael[] = "MICHAEL";
char rob_test_name_str_blood[] = "BLOOD";
char rob_test_name_str_tanaka[] = "TANAKA";
char rob_chara_name_str_draq[] = "DRAQ";
char rob_test_name_str_roger[] = "ROGER";
char rob_test_name_str_clash[] = "CLASH";
char rob_test_name_str_shadow[] = "SHADOW";
char rob_test_name_str_boss[] = "BOSS";
char rob_test_name_str_don[] = "DON";
char rob_test_name_str_digiboy[] = "DIGIBOY";
char rob_test_name_str_dai[] = "DAI";
char rob_chara_name_str_spade[] = "SPADE";
char rob_chara_name_str_daigoroh[] = "DAIGOROH";
char rob_test_name_str_prisia[] = "PRISIA";
char rob_chara_name_str_lily[] = "LILY";
char rob_chara_name_str_pj[] = "PJ";
char rob_chara_name_str_qqq[] = "QQQ";
char rob_test_name_str_sherlock[] = "SHERLOCK";
char rob_test_name_str_goma[] = "GOMA";
char rob_chara_name_str_san[] = "SAN";
char rob_chara_name_str_gen[] = "GEN";
char rob_chara_name_str_interviewer[] = "INTERVIEWER";
char *rob_test_chara_names[45] = { rob_test_name_str_gazelle, rob_test_name_str_jody, rob_test_name_str_stewart, rob_chara_name_str_baba, rob_test_name_str_goroh, rob_chara_name_str_pico, rob_test_name_str_falcon, rob_test_name_str_octman, rob_test_name_str_ead, rob_test_name_str_james, rob_chara_name_str_billy, rob_test_name_str_kate, rob_chara_name_str_zoda, rob_test_name_str_jack, rob_test_name_str_rex, rob_test_name_str_gordon, rob_test_name_str_guster, rob_chara_name_str_beastman, rob_chara_name_str_leon, rob_test_name_str_arrow, rob_test_name_str_mrs, rob_test_name_str_shio, rob_test_name_str_neelsen, rob_test_name_str_michael, rob_test_name_str_blood, rob_test_name_str_tanaka, rob_chara_name_str_draq, rob_test_name_str_roger, rob_test_name_str_clash, rob_test_name_str_shadow, rob_test_name_str_boss, rob_test_name_str_don, rob_test_name_str_digiboy, rob_test_name_str_dai, rob_chara_name_str_spade, rob_chara_name_str_daigoroh, rob_test_name_str_prisia, rob_chara_name_str_lily, rob_chara_name_str_pj, rob_chara_name_str_qqq, rob_test_name_str_sherlock, rob_test_name_str_goma, rob_chara_name_str_san, rob_chara_name_str_gen, rob_chara_name_str_interviewer };
char rob_file_name_str_gazelle[] = "gazelle";
char rob_file_name_str_jody[] = "jody";
char rob_file_name_str_stewart[] = "stewart";
char rob_file_name_str_baba[] = "baba";
char rob_file_name_str_goroh[] = "goroh";
char rob_file_name_str_pico[] = "pico";
char rob_file_name_str_falcon[] = "falcon";
char rob_file_name_str_octman[] = "octman";
char rob_file_name_str_ead[] = "ead";
char rob_file_name_str_james[] = "james";
char rob_file_name_str_billy[] = "billy";
char rob_file_name_str_kate[] = "kate";
char rob_file_name_str_zoda[] = "zoda";
char rob_file_name_str_jack[] = "jack";
char rob_file_name_str_rex[] = "rex";
char rob_file_name_str_gordon[] = "gordon";
char rob_file_name_str_guster[] = "guster";
char rob_file_name_str_beastman[] = "beastman";
char rob_file_name_str_leon[] = "leon";
char rob_file_name_str_arrow[] = "arrow";
char rob_file_name_str_mrs[] = "mrs";
char rob_file_name_str_shio[] = "shio";
char rob_file_name_str_neelsen[] = "neelsen";
char rob_file_name_str_michael[] = "michael";
char rob_file_name_str_blood[] = "blood";
char rob_file_name_str_tanaka[] = "tanaka";
char rob_file_name_str_draq[] = "draq";
char rob_file_name_str_roger[] = "roger";
char rob_file_name_str_clash[] = "clash";
char rob_file_name_str_shadow[] = "shadow";
char rob_file_name_str_boss[] = "boss";
char rob_file_name_str_don[] = "don";
char rob_file_name_str_digiboy[] = "digiboy";
char rob_file_name_str_dai[] = "dai";
char rob_file_name_str_spade[] = "spade";
char rob_file_name_str_daigoroh[] = "daigoroh";
char rob_file_name_str_prisia[] = "prisia";
char rob_file_name_str_lily[] = "lily";
char rob_file_name_str_pj[] = "pj";
char rob_file_name_str_qqq[] = "qqq";
char rob_file_name_str_sherlock[] = "sherlock";
char rob_file_name_str_goma[] = "goma";
char rob_file_name_str_san[] = "san";
char rob_file_name_str_gen[] = "gen";
char rob_file_name_str_interviewer[] = "interviewer";
char *rob_chara_file_names[45] = { rob_file_name_str_gazelle, rob_file_name_str_jody, rob_file_name_str_stewart, rob_file_name_str_baba, rob_file_name_str_goroh, rob_file_name_str_pico, rob_file_name_str_falcon, rob_file_name_str_octman, rob_file_name_str_ead, rob_file_name_str_james, rob_file_name_str_billy, rob_file_name_str_kate, rob_file_name_str_zoda, rob_file_name_str_jack, rob_file_name_str_rex, rob_file_name_str_gordon, rob_file_name_str_guster, rob_file_name_str_beastman, rob_file_name_str_leon, rob_file_name_str_arrow, rob_file_name_str_mrs, rob_file_name_str_shio, rob_file_name_str_neelsen, rob_file_name_str_michael, rob_file_name_str_blood, rob_file_name_str_tanaka, rob_file_name_str_draq, rob_file_name_str_roger, rob_file_name_str_clash, rob_file_name_str_shadow, rob_file_name_str_boss, rob_file_name_str_don, rob_file_name_str_digiboy, rob_file_name_str_dai, rob_file_name_str_spade, rob_file_name_str_daigoroh, rob_file_name_str_prisia, rob_file_name_str_lily, rob_file_name_str_pj, rob_file_name_str_qqq, rob_file_name_str_sherlock, rob_file_name_str_goma, rob_file_name_str_san, rob_file_name_str_gen, rob_file_name_str_interviewer };
char rob_japanese_name_str_gazelle[] = "\203}\203C\203e\203B\201[ \203K\203[\203\213";
char rob_japanese_name_str_jody[] = "\203W\203\207\203f\203B \203T\203}\201[";
char rob_japanese_name_str_stewart[] = "\203h\203N\203^\201[ \203X\203`\203\205\203\217\201[\203g";
char rob_japanese_name_str_baba[] = "\203o\203o";
char rob_japanese_name_str_goroh[] = "\203T\203\200\203\211\203C \203S\203\215\201[";
char rob_japanese_name_str_pico[] = "\203s\203R";
char rob_japanese_name_str_falcon[] = "\203L\203\203\203v\203e\203\223 \203t\203@\203\213\203R\203\223";
char rob_japanese_name_str_octman[] = "\203I\203N\203g\203}\203\223";
char rob_japanese_name_str_ead[] = "\203~\203X\203^\201[ \203C\201[\201E\203G\203C\201E\203f\203B";
char rob_japanese_name_str_james[] = "\203W\203F\201[\203\200\203Y \203}\203N\203\211\203E\203h";
char rob_japanese_name_str_billy[] = "\203r\203\212\201[";
char rob_japanese_name_str_kate[] = "\203P\203C\203g \203A\203\214\203\223";
char rob_japanese_name_str_zoda[] = "\203]\201[\203_";
char rob_japanese_name_str_jack[] = "\203W\203\203\203b\203N \203\214\203r\203\223";
char rob_japanese_name_str_rex[] = "\203o\203C\203I \203\214\203b\203N\203X";
char rob_japanese_name_str_gordon[] = "\203U \203X\203J\203\213";
char rob_japanese_name_str_guster[] = "\203A\203\223\203g\203j\203I \203K\203X\203^\201[";
char rob_japanese_name_str_beastman[] = "\203r\201[\203X\203g\203}\203\223";
char rob_japanese_name_str_leon[] = "\203\214\203I\203\223";
char rob_japanese_name_str_arrow[] = "\203X\201[\203p\201[ \203A\203\215\201[";
char rob_japanese_name_str_mrs[] = "\203~\203Z\203X \203A\203\215\201[";
char rob_japanese_name_str_shio[] = "\203S\203}\201[\201\225\203V\203I\201[";
char rob_japanese_name_str_neelsen[] = "\203V\203\213\203o\201[ \203j\201[\203\213\203Z\203\223";
char rob_japanese_name_str_michael[] = "\203}\203C\203P\203\213 \203`\203F\201[\203\223";
char rob_japanese_name_str_blood[] = "\203u\203\211\203b\203h \203t\203@\203\213\203R\203\223";
char rob_japanese_name_str_tanaka[] = "\203W\203\207\203\223 \203^\203i\203J";
char rob_japanese_name_str_draq[] = "\203h\203\211\203N";
char rob_japanese_name_str_roger[] = "\203\215\203W\203\203\201[ \203o\203X\203^\201[";
char rob_japanese_name_str_clash[] = "\203h\203N\203^\201[ \203N\203\211\203b\203V\203\205";
char rob_japanese_name_str_shadow[] = "\203u\203\211\203b\203N \203V\203\203\203h\201[";
char rob_japanese_name_str_boss[] = "\203f\203X\203{\201[\203\223";
char rob_japanese_name_str_don[] = "\203h\203\223 \203W\201[\203j\201[";
char rob_japanese_name_str_digiboy[] = "\203f\203W \203{\201[\203C";
char rob_japanese_name_str_dai[] = "\203_\203C\201E\203T\203\223\201E\203Q\203\223";
char rob_japanese_name_str_spade[] = "\203X\203y\201[\203h";
char rob_japanese_name_str_daigoroh[] = "\203_\203C\203S\203\215\201[";
char rob_japanese_name_str_prisia[] = "\203v\203\212\203\223\203V\203A";
char rob_japanese_name_str_lily[] = "\203\212\203\212\201[";
char rob_japanese_name_str_pj[] = "\203s\201[\203W\203F\203C";
char rob_japanese_name_str_qqq[] = "\203L\203\205\201[\203X\203\212\201[";
char rob_japanese_name_str_sherlock[] = "\203t\203F\203j\203b\203N\203X";
char rob_japanese_name_str_goma[] = "\203S\203}\201[";
char rob_japanese_name_str_san[] = "\203T\203\223";
char rob_japanese_name_str_gen[] = "\203Q\203\223";
char rob_japanese_name_str_interviewer[] = "\203C\203\223\203^\203r\203\205\203\217\201[";
char *rob_chara_names_japanese[45] = { rob_japanese_name_str_gazelle, rob_japanese_name_str_jody, rob_japanese_name_str_stewart, rob_japanese_name_str_baba, rob_japanese_name_str_goroh, rob_japanese_name_str_pico, rob_japanese_name_str_falcon, rob_japanese_name_str_octman, rob_japanese_name_str_ead, rob_japanese_name_str_james, rob_japanese_name_str_billy, rob_japanese_name_str_kate, rob_japanese_name_str_zoda, rob_japanese_name_str_jack, rob_japanese_name_str_rex, rob_japanese_name_str_gordon, rob_japanese_name_str_guster, rob_japanese_name_str_beastman, rob_japanese_name_str_leon, rob_japanese_name_str_arrow, rob_japanese_name_str_mrs, rob_japanese_name_str_shio, rob_japanese_name_str_neelsen, rob_japanese_name_str_michael, rob_japanese_name_str_blood, rob_japanese_name_str_tanaka, rob_japanese_name_str_draq, rob_japanese_name_str_roger, rob_japanese_name_str_clash, rob_japanese_name_str_shadow, rob_japanese_name_str_boss, rob_japanese_name_str_don, rob_japanese_name_str_digiboy, rob_japanese_name_str_dai, rob_japanese_name_str_spade, rob_japanese_name_str_daigoroh, rob_japanese_name_str_prisia, rob_japanese_name_str_lily, rob_japanese_name_str_pj, rob_japanese_name_str_qqq, rob_japanese_name_str_sherlock, rob_japanese_name_str_goma, rob_japanese_name_str_san, rob_japanese_name_str_gen, rob_japanese_name_str_interviewer };
char rob_chara_name_str_mighty_gazelle[] = "MIGHTY GAZELLE";
char rob_chara_name_str_jody_summer[] = "JODY SUMMER";
char rob_chara_name_str_dr_stewart[] = "Dr. STEWART";
char rob_chara_name_str_samurai_goroh[] = "SAMURAI GOROH";
char rob_chara_name_str_captain_falcon[] = "CAPTAIN FALCON";
char rob_chara_name_str_octoman[] = "OCTOMAN";
char rob_chara_name_str_mr_ead[] = "Mr. EAD";
char rob_chara_name_str_james_mccloud[] = "JAMES McCLOUD";
char rob_chara_name_str_kate_alen[] = "KATE ALEN";
char rob_chara_name_str_jack_levin[] = "JACK LEVIN";
char rob_chara_name_str_bio_rex[] = "BIO REX";
char rob_chara_name_str_the_skull[] = "THE SKULL";
char rob_chara_name_str_antonio_guster[] = "ANTONIO GUSTER";
char rob_chara_name_str_super_arrow[] = "SUPER ARROW";
char rob_chara_name_str_mrs_arrow[] = "Mrs. ARROW";
char rob_chara_name_str_gomar_shioh[] = "GOMAR & SHIOH";
char rob_chara_name_str_silver_neelsen[] = "SILVER NEELSEN";
char rob_chara_name_str_michael_chain[] = "MICHAEL CHAIN";
char rob_chara_name_str_blood_falcon[] = "BLOOD FALCON";
char rob_chara_name_str_john_tanaka[] = "JOHN TANAKA";
char rob_chara_name_str_roger_buster[] = "ROGER BUSTER";
char rob_chara_name_str_dr_clash[] = "Dr. CLASH";
char rob_chara_name_str_black_shadow[] = "BLACK SHADOW";
char rob_chara_name_str_deathborn[] = "DEATHBORN";
char rob_chara_name_str_don_genie[] = "DON GENIE";
char rob_chara_name_str_digi_boy[] = "DIGI-BOY";
char rob_chara_name_str_dai_san_gen[] = "DAI SAN GEN";
char rob_chara_name_str_princia[] = "PRINCIA";
char rob_chara_name_str_phoenix[] = "PHOENIX";
char rob_chara_name_str_gomar[] = "GOMAR";
char *rob_chara_names[45] = { rob_chara_name_str_mighty_gazelle, rob_chara_name_str_jody_summer, rob_chara_name_str_dr_stewart, rob_chara_name_str_baba, rob_chara_name_str_samurai_goroh, rob_chara_name_str_pico, rob_chara_name_str_captain_falcon, rob_chara_name_str_octoman, rob_chara_name_str_mr_ead, rob_chara_name_str_james_mccloud, rob_chara_name_str_billy, rob_chara_name_str_kate_alen, rob_chara_name_str_zoda, rob_chara_name_str_jack_levin, rob_chara_name_str_bio_rex, rob_chara_name_str_the_skull, rob_chara_name_str_antonio_guster, rob_chara_name_str_beastman, rob_chara_name_str_leon, rob_chara_name_str_super_arrow, rob_chara_name_str_mrs_arrow, rob_chara_name_str_gomar_shioh, rob_chara_name_str_silver_neelsen, rob_chara_name_str_michael_chain, rob_chara_name_str_blood_falcon, rob_chara_name_str_john_tanaka, rob_chara_name_str_draq, rob_chara_name_str_roger_buster, rob_chara_name_str_dr_clash, rob_chara_name_str_black_shadow, rob_chara_name_str_deathborn, rob_chara_name_str_don_genie, rob_chara_name_str_digi_boy, rob_chara_name_str_dai_san_gen, rob_chara_name_str_spade, rob_chara_name_str_daigoroh, rob_chara_name_str_princia, rob_chara_name_str_lily, rob_chara_name_str_pj, rob_chara_name_str_qqq, rob_chara_name_str_phoenix, rob_chara_name_str_gomar, rob_chara_name_str_san, rob_chara_name_str_gen, rob_chara_name_str_interviewer };
u8 rob_arrow_hi_body_joints[40] = { 1, 5, 6, 7, 8, 11, 12, 13, 16, 23, 24, 26, 27, 18, 19, 21, 22, 0, 0, 0, 1, 5, 6, 7, 8, 11, 12, 13, 16, 23, 24, 26, 27, 18, 19, 21, 22, 0, 0, 0 };
u8 rob_arrow_hi_face_joints[20] = { 0, 1, 7, 8, 9, 3, 4, 5, 10, 16, 17, 18, 12, 13, 14, 29, 30, 31, 32, 33 };
char rob_arrow_hi_face_joints_tail[] = "\"#$'(+,";
u8 rob_arrow_hi_hand_joints[16] = { 0, 14, 15, 16, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };
u8 rob_arrow_owl_joints[20] = { 2, 5, 8, 11, 14, 15, 17, 19, 20, 22, 27, 30, 34, 35, 36, 37, 41, 42, 43, 44 };
u8 rob_arrow_1000_c_hara_joints[16] = { 16, 23, 24, 26, 18, 19, 21, 1, 5, 7, 8, 10, 12, 13, 15, 0 };
u8 rob_arrow_500_c_hara_joints[16] = { 16, 23, 24, 26, 18, 19, 21, 1, 5, 7, 8, 10, 12, 13, 15, 0 };
u8 rob_arrow_100_c_hara_joints[8] = { 16, 1, 5, 7, 8, 12, 13, 0 };
u8 rob_baba_hi_body_joints[40] = { 1, 3, 5, 6, 7, 8, 11, 12, 13, 16, 23, 24, 26, 27, 18, 19, 21, 22, 0, 0, 1, 3, 5, 6, 7, 8, 11, 12, 13, 16, 23, 24, 26, 27, 18, 19, 21, 22, 0, 0 };
u8 rob_baba_hi_face_joints[20] = { 0, 1, 3, 4, 5, 7, 8, 9, 10, 12, 13, 14, 16, 17, 18, 29, 30, 31, 32, 33 };
char rob_baba_hi_face_joints_tail[] = "\"#$&'()*+,-";
u8 rob_baba_hi_hand_joints[16] = { 0, 14, 15, 16, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };
u8 rob_baba_1000_c_hara_joints[16] = { 16, 23, 24, 26, 18, 19, 21, 1, 5, 7, 8, 10, 12, 13, 15, 0 };
u8 rob_baba_500_c_hara_joints[16] = { 16, 23, 24, 26, 18, 19, 21, 1, 5, 7, 8, 10, 12, 13, 15, 0 };
u8 rob_baba_100_c_hara_joints[8] = { 16, 1, 5, 7, 8, 12, 13, 0 };
u8 rob_beastman_hi_body_joints[40] = { 1, 5, 6, 7, 8, 11, 12, 13, 16, 23, 24, 26, 27, 18, 19, 21, 22, 0, 0, 0, 1, 5, 6, 7, 8, 11, 12, 13, 16, 23, 24, 26, 27, 18, 19, 21, 22, 0, 0, 0 };
u8 rob_beastman_hi_face_joints[20] = { 0, 1, 3, 4, 5, 7, 8, 9, 10, 16, 17, 18, 12, 13, 14, 29, 30, 31, 32, 33 };
char rob_beastman_hi_face_joints_tail[] = "\"#$&'()*+,-";
u8 rob_beastman_hi_hand_joints[16] = { 0, 14, 15, 16, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };
u8 rob_beastman_1000_c_hara_joints[16] = { 16, 23, 24, 26, 18, 19, 21, 1, 5, 7, 8, 10, 12, 13, 15, 0 };
u8 rob_beastman_500_c_hara_joints[16] = { 16, 23, 24, 26, 18, 19, 21, 1, 5, 7, 8, 10, 12, 13, 15, 0 };
u8 rob_beastman_100_c_hara_joints[8] = { 16, 1, 5, 7, 8, 12, 13, 0 };
u8 rob_billy_hi_body_joints[40] = { 1, 5, 6, 7, 8, 11, 12, 13, 16, 23, 24, 26, 27, 18, 19, 21, 22, 0, 0, 0, 1, 5, 6, 7, 8, 11, 12, 13, 16, 23, 24, 26, 27, 18, 19, 21, 22, 0, 0, 0 };
u8 rob_billy_hi_face_joints[40] = { 0, 1, 7, 8, 9, 3, 4, 5, 10, 12, 13, 14, 16, 17, 18, 29, 30, 31, 32, 33, 34, 35, 36, 38, 39, 40, 41, 42, 43, 44, 45, 25, 26, 27, 21, 22, 23, 0, 0, 0 };
u8 rob_billy_hi_hand_joints[16] = { 0, 14, 15, 16, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };
u8 rob_billy_1000_c_hara_joints[16] = { 1, 5, 7, 8, 10, 12, 13, 15, 16, 23, 24, 26, 18, 19, 21, 0 };
u8 rob_billy_500_c_hara_joints[16] = { 16, 23, 24, 26, 18, 19, 21, 1, 5, 7, 8, 10, 12, 13, 15, 0 };
u8 rob_billy_100_c_hara_joints[8] = { 16, 1, 5, 7, 8, 12, 13, 0 };
u8 rob_blood_hi_body_joints[40] = { 1, 5, 6, 7, 8, 11, 12, 13, 16, 18, 19, 21, 22, 23, 24, 26, 27, 0, 0, 0, 1, 5, 6, 7, 8, 11, 12, 13, 16, 18, 19, 21, 22, 23, 24, 26, 27, 0, 0, 0 };
u8 rob_blood_hi_face_joints[28] = { 0, 1, 3, 4, 5, 7, 8, 9, 10, 16, 17, 18, 12, 13, 14, 43, 44, 39, 40, 34, 35, 36, 30, 31, 32, 0, 0, 0 };
u8 rob_blood_hi_hand_joints[16] = { 0, 14, 15, 16, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };
u8 rob_blood_1000_c_hara_joints[16] = { 1, 3, 5, 7, 8, 10, 12, 13, 15, 16, 18, 19, 21, 23, 24, 26 };
u8 rob_blood_500_c_hara_joints[16] = { 16, 18, 19, 21, 23, 24, 26, 1, 3, 5, 7, 8, 10, 12, 13, 15 };
u8 rob_blood_100_c_hara_joints[8] = { 1, 3, 5, 7, 8, 12, 13, 16 };
u8 rob_boss_hi_body_joints[40] = { 1, 11, 12, 13, 6, 7, 8, 5, 16, 18, 19, 21, 22, 23, 24, 26, 27, 0, 0, 0, 1, 11, 12, 13, 6, 7, 8, 5, 16, 18, 19, 21, 22, 23, 24, 26, 27, 0, 0, 0 };
u8 rob_boss_hi_face_joints[16] = { 0, 30, 31, 32, 34, 35, 36, 44, 40, 19, 25, 26, 27, 21, 22, 23 };
u8 rob_boss_hi_hand_joints[16] = { 0, 14, 15, 16, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };
u8 rob_boss_1000_c_hara_joints[16] = { 16, 18, 19, 21, 23, 24, 26, 1, 12, 13, 15, 7, 8, 10, 3, 5 };
u8 rob_boss_500_c_hara_joints[16] = { 16, 18, 19, 21, 23, 24, 26, 1, 12, 13, 15, 7, 8, 10, 3, 5 };
u8 rob_boss_100_c_hara_joints[8] = { 16, 1, 12, 13, 7, 8, 3, 5 };
u8 rob_clash_hi_body_joints[72] = { 1, 11, 12, 13, 5, 6, 7, 8, 29, 30, 32, 37, 38, 33, 34, 35, 36, 40, 41, 43, 46, 47, 44, 45, 48, 49, 16, 18, 19, 21, 22, 23, 24, 26, 27, 0, 1, 11, 12, 13, 5, 6, 7, 8, 29, 30, 32, 37, 38, 33, 34, 35, 36, 40, 41, 43, 46, 47, 44, 45, 48, 49, 16, 18, 19, 21, 22, 23, 24, 26, 27, 0 };
u8 rob_clash_hi_face_joints[24] = { 0, 1, 3, 4, 5, 7, 8, 9, 10, 12, 13, 14, 16, 17, 18, 25, 26, 27, 21, 22, 23, 0, 0, 0 };
u8 rob_clash_hi_hand_joints[16] = { 0, 14, 15, 16, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };
u8 rob_clash_1000_c_hara_joints[20] = { 16, 18, 19, 21, 23, 24, 26, 1, 12, 13, 15, 5, 7, 8, 10, 29, 30, 40, 41, 0 };
u8 rob_clash_500_c_hara_joints[20] = { 16, 18, 19, 21, 23, 24, 26, 1, 12, 13, 15, 5, 7, 8, 10, 29, 30, 40, 41, 0 };
u8 rob_clash_100_c_hara_joints[8] = { 16, 1, 12, 13, 5, 7, 8, 0 };
u8 rob_dai_hi_body_joints[40] = { 1, 3, 5, 11, 12, 13, 6, 7, 8, 16, 18, 19, 21, 22, 23, 24, 26, 27, 0, 0, 1, 3, 5, 11, 12, 13, 6, 7, 8, 16, 18, 19, 21, 22, 23, 24, 26, 27, 0, 0 };
u8 rob_dai_hi_face_joints[36] = { 0, 1, 3, 4, 5, 7, 8, 9, 16, 17, 18, 12, 13, 14, 19, 25, 26, 27, 21, 22, 23, 43, 44, 45, 39, 40, 41, 34, 35, 36, 30, 31, 32, 0, 0, 0 };
u8 rob_dai_hi_hand_joints[16] = { 0, 14, 15, 16, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };
u8 rob_dai_1000_c_hara_joints[16] = { 16, 18, 19, 21, 23, 24, 26, 1, 3, 5, 12, 13, 7, 8, 0, 0 };
u8 rob_dai_1000_hand_joints[16] = { 0, 15, 16, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 0 };
u8 rob_dai_500_c_hara_joints[16] = { 1, 3, 5, 12, 13, 15, 7, 8, 10, 16, 18, 19, 21, 23, 24, 26 };
u8 rob_dai_100_c_hara_joints[12] = { 1, 5, 12, 13, 7, 8, 16, 18, 23, 0, 0, 0 };
u8 rob_daigoroh_hi_body_joints[40] = { 1, 5, 11, 12, 13, 6, 7, 8, 16, 18, 19, 21, 22, 23, 24, 26, 27, 0, 0, 0, 1, 5, 11, 12, 13, 6, 7, 8, 16, 18, 19, 21, 22, 23, 24, 26, 27, 0, 0, 0 };
u8 rob_daigoroh_hi_face_joints[24] = { 0, 1, 7, 8, 9, 3, 4, 5, 10, 12, 13, 14, 16, 17, 18, 25, 26, 27, 21, 22, 23, 29, 30, 31 };
char rob_daigoroh_hi_face_joints_tail[] = " !\"#$&'()*+,-/0";
u8 rob_daigoroh_hi_hand_joints[16] = { 0, 14, 15, 16, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };
u8 rob_daigoroh_katana_joints[4] = { 1, 0, 0, 0 };
u8 rob_daigoroh_1000_c_hara_joints[20] = { 16, 18, 19, 21, 22, 23, 24, 26, 27, 1, 5, 12, 13, 15, 7, 8, 10, 0, 0, 0 };
u8 rob_daigoroh_500_c_hara_joints[20] = { 16, 18, 19, 21, 22, 23, 24, 26, 27, 1, 5, 12, 13, 14, 7, 8, 9, 0, 0, 0 };
u8 rob_daigoroh_100_c_hara_joints[12] = { 16, 18, 23, 1, 5, 12, 13, 7, 8, 0, 0, 0 };
u8 rob_digiboy_hi_body_joints[48] = { 1, 6, 7, 8, 11, 12, 13, 3, 5, 16, 18, 19, 21, 22, 29, 30, 32, 23, 24, 26, 27, 0, 0, 0, 1, 6, 7, 8, 11, 12, 13, 3, 5, 16, 18, 19, 21, 22, 29, 30, 32, 23, 24, 26, 27, 0, 0, 0 };
u8 rob_digiboy_hi_face_joints[24] = { 0, 1, 3, 4, 5, 7, 8, 9, 10, 16, 17, 18, 12, 13, 14, 21, 22, 23, 25, 26, 27, 0, 0, 0 };
u8 rob_digiboy_hi_hand_joints[16] = { 0, 14, 15, 16, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };
u8 rob_digiboy_1000_c_hara_joints[20] = { 1, 7, 8, 10, 12, 13, 15, 5, 16, 18, 19, 21, 29, 30, 31, 23, 24, 26, 0, 0 };
u8 rob_digiboy_500_c_hara_joints[20] = { 1, 7, 8, 10, 12, 13, 15, 5, 16, 18, 19, 21, 29, 30, 31, 23, 24, 26, 0, 0 };
u8 rob_digiboy_100_c_hara_joints[8] = { 1, 7, 8, 12, 13, 5, 16, 0 };
u8 rob_don_hi_body_joints[32] = { 1, 6, 7, 8, 11, 12, 13, 16, 18, 19, 21, 22, 23, 24, 26, 27, 1, 6, 7, 8, 11, 12, 13, 16, 18, 19, 21, 22, 23, 24, 26, 27 };
u8 rob_don_hi_face_joints[40] = { 0, 1, 3, 4, 5, 7, 8, 9, 10, 12, 13, 14, 16, 17, 18, 29, 30, 31, 32, 33, 34, 35, 36, 42, 43, 44, 45, 38, 39, 40, 41, 25, 26, 27, 21, 22, 23, 0, 0, 0 };
u8 rob_don_hi_hand_joints[16] = { 0, 14, 15, 16, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };
u8 rob_don_stick_joints[4] = { 1, 0, 0, 0 };
u8 rob_don_1000_c_hara_joints[16] = { 1, 5, 7, 8, 10, 12, 13, 15, 16, 18, 19, 21, 23, 24, 26, 0 };
u8 rob_don_500_c_hara_joints[16] = { 1, 5, 7, 8, 10, 12, 13, 15, 16, 18, 19, 21, 23, 24, 26, 0 };
u8 rob_don_100_c_hara_joints[8] = { 1, 5, 7, 8, 12, 13, 16, 0 };
u8 rob_draq_hi_body_joints[16] = { 1, 5, 7, 8, 12, 13, 16, 23, 24, 26, 27, 18, 19, 21, 22, 29 };
u8 rob_draq_hi_body_joints_tail[20] = { 32, 33, 0, 0, 1, 5, 7, 8, 12, 13, 16, 23, 24, 26, 27, 18, 19, 21, 22, 29 };
char rob_draq_hi_body_joints_tail2[] = " !";
u8 rob_draq_hi_face_joints[20] = { 0, 1, 3, 4, 5, 7, 8, 9, 12, 13, 14, 16, 17, 18, 29, 30, 31, 32, 33, 34 };
u8 rob_draq_hi_face_joints_tail[8] = { 35, 36, 39, 40, 41, 43, 44, 45 };
u8 rob_draq_hi_hand_joints[16] = { 0, 14, 15, 16, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };
u8 rob_draq_1000_c_hara_joints[20] = { 16, 23, 24, 26, 18, 19, 21, 29, 32, 1, 3, 5, 7, 8, 10, 12, 13, 15, 0, 0 };
u8 rob_draq_500_c_hara_joints[20] = { 16, 23, 24, 26, 18, 19, 21, 29, 32, 1, 3, 5, 7, 8, 10, 12, 13, 15, 0, 0 };
u8 rob_draq_100_c_hara_joints[8] = { 16, 1, 5, 7, 8, 10, 12, 13 };
u8 rob_ead_hi_body_joints[40] = { 1, 5, 6, 7, 8, 11, 12, 13, 16, 23, 24, 26, 27, 18, 19, 21, 22, 0, 0, 0, 1, 5, 6, 7, 8, 11, 12, 13, 16, 23, 24, 26, 27, 18, 19, 21, 22, 0, 0, 0 };
u8 rob_ead_hi_face_joints[24] = { 0, 1, 7, 8, 9, 3, 4, 5, 10, 12, 13, 14, 16, 17, 18, 21, 22, 23, 25, 26, 27, 30, 31, 32 };
char rob_ead_hi_face_joints_tail[] = "\"#$";
u8 rob_ead_hi_hand_joints[16] = { 0, 14, 15, 16, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };
u8 rob_ead_1000_c_hara_joints[16] = { 16, 23, 24, 26, 18, 19, 21, 1, 3, 5, 7, 8, 10, 12, 13, 15 };
u8 rob_ead_500_c_hara_joints[16] = { 16, 23, 24, 26, 18, 19, 21, 1, 5, 7, 8, 10, 12, 13, 15, 0 };
u8 rob_ead_100_c_hara_joints[8] = { 16, 1, 5, 7, 8, 12, 13, 0 };
u8 rob_falcon_hi_body_joints[40] = { 1, 5, 6, 7, 8, 11, 12, 13, 16, 18, 19, 21, 22, 23, 24, 26, 27, 0, 0, 0, 1, 5, 6, 7, 8, 11, 12, 13, 16, 18, 19, 21, 22, 23, 24, 26, 27, 0, 0, 0 };
u8 rob_falcon_hi_face_joints[28] = { 0, 1, 3, 4, 5, 7, 8, 9, 10, 16, 17, 18, 12, 13, 14, 43, 44, 45, 39, 40, 41, 34, 35, 36, 30, 31, 32, 0 };
u8 rob_falcon_hi_hand_joints[16] = { 0, 14, 15, 16, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };
u8 rob_falcon_1000_c_hara_joints[16] = { 16, 18, 19, 21, 23, 24, 26, 1, 3, 5, 7, 8, 10, 12, 13, 15 };
u8 rob_falcon_500_c_hara_joints[16] = { 16, 18, 19, 21, 23, 24, 26, 1, 3, 5, 7, 8, 10, 12, 13, 15 };
u8 rob_falcon_100_c_hara_joints[8] = { 16, 1, 5, 7, 8, 12, 13, 0 };
u8 rob_gazelle_hi_body_joints[32] = { 1, 6, 7, 8, 11, 12, 13, 16, 23, 24, 26, 27, 18, 19, 21, 22, 1, 6, 7, 8, 11, 12, 13, 16, 23, 24, 26, 27, 18, 19, 21, 22 };
u8 rob_gazelle_hi_face_joints[4] = { 0, 47, 48, 0 };
u8 rob_gazelle_hi_hand_joints[16] = { 0, 14, 15, 16, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };
u8 rob_gazelle_1000_c_hara_joints[16] = { 16, 23, 24, 26, 18, 19, 21, 1, 5, 7, 8, 10, 12, 13, 15, 0 };
u8 rob_gazelle_500_c_hara_joints[16] = { 16, 23, 24, 26, 18, 19, 21, 1, 5, 7, 8, 10, 12, 13, 15, 0 };
u8 rob_gazelle_100_c_hara_joints[8] = { 16, 1, 5, 7, 8, 12, 13, 0 };
u8 rob_gen_hi_body_joints[40] = { 1, 3, 5, 11, 12, 13, 6, 7, 8, 16, 18, 19, 21, 22, 23, 24, 26, 27, 0, 0, 1, 3, 5, 11, 12, 13, 6, 7, 8, 16, 18, 19, 21, 22, 23, 24, 26, 27, 0, 0 };
u8 rob_gen_hi_face_joints[36] = { 0, 1, 3, 4, 5, 7, 8, 9, 16, 17, 18, 12, 13, 14, 19, 25, 26, 27, 21, 22, 23, 43, 44, 45, 39, 40, 41, 34, 35, 36, 30, 31, 32, 0, 0, 0 };
u8 rob_gen_hi_hand_joints[16] = { 0, 14, 15, 16, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };
u8 rob_gen_1000_c_hara_joints[16] = { 16, 18, 19, 21, 23, 24, 26, 1, 3, 5, 12, 13, 7, 8, 0, 0 };
u8 rob_gen_1000_hand_joints[16] = { 0, 15, 16, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 0 };
u8 rob_gen_500_c_hara_joints[16] = { 1, 3, 5, 12, 13, 15, 7, 8, 10, 16, 18, 19, 21, 23, 24, 26 };
u8 rob_gen_100_c_hara_joints[12] = { 1, 5, 12, 13, 7, 8, 16, 18, 23, 0, 0, 0 };
u8 rob_goma_hi_body_joints[40] = { 1, 5, 11, 12, 13, 6, 7, 8, 16, 23, 24, 26, 27, 18, 19, 21, 22, 0, 0, 0, 1, 5, 11, 12, 13, 6, 7, 8, 16, 23, 24, 26, 27, 18, 19, 21, 22, 0, 0, 0 };
u8 rob_goma_hi_face_joints[28] = { 0, 16, 17, 18, 12, 13, 14, 1, 3, 4, 5, 7, 8, 9, 43, 44, 45, 39, 40, 41, 34, 35, 36, 30, 31, 32, 0, 0 };
u8 rob_goma_hi_hand_joints[16] = { 0, 14, 15, 16, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };
u8 rob_goma_1000_c_hara_joints[16] = { 1, 3, 5, 12, 13, 7, 8, 16, 23, 24, 26, 18, 19, 21, 0, 0 };
u8 rob_goma_1000_hand_joints[16] = { 0, 15, 16, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 0 };
u8 rob_goma_500_c_hara_joints[16] = { 1, 3, 5, 12, 13, 15, 7, 8, 10, 16, 23, 24, 26, 18, 19, 21 };
u8 rob_goma_100_c_hara_joints[8] = { 1, 5, 12, 13, 7, 8, 16, 0 };
u8 rob_gordon_hi_body_joints[40] = { 1, 3, 5, 7, 8, 10, 12, 13, 16, 23, 24, 26, 27, 18, 19, 21, 22, 0, 0, 0, 1, 3, 5, 7, 8, 10, 12, 13, 16, 23, 24, 26, 27, 18, 19, 21, 22, 0, 0, 0 };
u8 rob_gordon_hi_face_joints[24] = { 0, 1, 7, 8, 9, 3, 4, 5, 10, 15, 16, 17, 18, 11, 12, 13, 14, 19, 25, 26, 27, 21, 22, 23 };
char rob_gordon_hi_face_joints_tail[] = "/0";
u8 rob_gordon_hi_hand_joints[16] = { 0, 14, 15, 16, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };
u8 rob_gordon_1000_c_hara_joints[16] = { 16, 23, 24, 26, 18, 19, 21, 1, 5, 7, 8, 10, 12, 13, 15, 0 };
u8 rob_gordon_500_c_hara_joints[16] = { 16, 23, 24, 26, 18, 19, 21, 1, 5, 7, 8, 10, 12, 13, 15, 0 };
u8 rob_gordon_100_c_hara_joints[8] = { 16, 1, 5, 7, 8, 12, 13, 0 };
u8 rob_goroh_hi_body_joints[40] = { 1, 11, 12, 13, 6, 7, 8, 3, 5, 16, 18, 19, 21, 22, 23, 24, 26, 27, 0, 0, 1, 11, 12, 13, 6, 7, 8, 3, 5, 16, 18, 19, 21, 22, 23, 24, 26, 27, 0, 0 };
u8 rob_goroh_hi_face_joints[24] = { 0, 1, 3, 4, 5, 7, 8, 9, 10, 12, 13, 14, 16, 17, 18, 19, 21, 22, 23, 25, 26, 27, 0, 0 };
u8 rob_goroh_hi_hand_joints[20] = { 0, 13, 14, 15, 16, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 0, 0, 0 };
u8 rob_goroh_1000_c_hara_joints[16] = { 16, 18, 19, 21, 23, 24, 26, 1, 12, 13, 15, 7, 8, 10, 3, 5 };
u8 rob_goroh_500_c_hara_joints[16] = { 16, 18, 19, 21, 23, 24, 26, 1, 12, 13, 15, 7, 8, 10, 3, 5 };
u8 rob_goroh_100_c_hara_joints[8] = { 16, 1, 12, 13, 7, 8, 5, 0 };
u8 rob_guster_hi_body_joints[40] = { 1, 5, 6, 7, 8, 11, 12, 13, 16, 23, 24, 26, 27, 18, 19, 21, 22, 0, 0, 0, 1, 5, 6, 7, 8, 11, 12, 13, 16, 23, 24, 26, 27, 18, 19, 21, 22, 0, 0, 0 };
u8 rob_guster_hi_face_joints[24] = { 0, 1, 3, 4, 5, 7, 8, 9, 10, 16, 17, 18, 12, 13, 14, 25, 26, 27, 21, 22, 23, 0, 0, 0 };
u8 rob_guster_hi_hand_joints[16] = { 0, 14, 15, 16, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };
u8 rob_guster_1000_c_hara_joints[16] = { 16, 23, 24, 26, 18, 19, 21, 1, 5, 7, 8, 10, 12, 13, 15, 0 };
u8 rob_guster_500_c_hara_joints[16] = { 16, 23, 24, 26, 18, 19, 21, 1, 5, 7, 8, 10, 12, 13, 15, 0 };
u8 rob_guster_100_c_hara_joints[8] = { 16, 1, 5, 7, 8, 12, 13, 0 };
u8 rob_interviewer_hi_body_joints[20] = { 1, 3, 5, 6, 7, 8, 11, 12, 13, 16, 18, 19, 21, 22, 23, 24, 26, 27, 0, 0 };
u8 rob_interviewer_hi_face_joints[20] = { 0, 1, 7, 8, 9, 3, 4, 5, 10, 15, 16, 17, 18, 11, 12, 13, 14, 0, 0, 0 };
u8 rob_interviewer_hi_hand_joints[16] = { 0, 14, 15, 16, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };
u8 rob_interviewer_1000_c_hara_joints[16] = { 16, 23, 24, 26, 18, 19, 21, 1, 5, 7, 8, 10, 12, 13, 15, 0 };
u8 rob_interviewer_500_c_hara_joints[16] = { 16, 23, 24, 26, 18, 19, 21, 1, 5, 7, 8, 10, 12, 13, 15, 0 };
u8 rob_interviewer_100_c_hara_joints[8] = { 16, 1, 5, 7, 8, 12, 13, 0 };
u8 rob_jack_hi_body_joints[40] = { 1, 5, 11, 12, 13, 6, 7, 8, 16, 18, 19, 21, 22, 23, 24, 26, 27, 0, 0, 0, 1, 5, 11, 12, 13, 6, 7, 8, 16, 18, 19, 21, 22, 23, 24, 26, 27, 0, 0, 0 };
u8 rob_jack_hi_face_joints[28] = { 0, 1, 7, 8, 9, 3, 4, 5, 10, 12, 13, 14, 16, 17, 18, 25, 26, 27, 21, 22, 23, 47, 48, 34, 35, 36, 30, 31 };
char rob_jack_hi_face_joints_tail[] = " +,-'()";
u8 rob_jack_hi_hand_joints[16] = { 0, 14, 15, 16, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };
u8 rob_jack_1000_c_hara_joints[16] = { 16, 18, 19, 21, 23, 24, 26, 1, 3, 5, 12, 13, 15, 7, 8, 10 };
u8 rob_jack_500_c_hara_joints[16] = { 16, 18, 19, 21, 23, 24, 26, 1, 3, 5, 12, 13, 15, 7, 8, 10 };
u8 rob_jack_100_c_hara_joints[8] = { 16, 1, 3, 5, 12, 13, 7, 8 };
u8 rob_james_hi_body_joints[40] = { 1, 5, 6, 7, 8, 11, 12, 13, 16, 18, 19, 21, 22, 23, 24, 26, 27, 0, 0, 0, 1, 5, 6, 7, 8, 11, 12, 13, 16, 18, 19, 21, 22, 23, 24, 26, 27, 0, 0, 0 };
u8 rob_james_hi_face_joints[24] = { 0, 1, 7, 8, 9, 3, 4, 5, 10, 16, 17, 18, 12, 13, 14, 21, 22, 23, 25, 26, 27, 0, 0, 0 };
u8 rob_james_hi_hand_joints[16] = { 0, 14, 15, 16, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };
u8 rob_james_1000_c_hara_joints[16] = { 16, 18, 19, 21, 23, 24, 26, 1, 3, 5, 7, 8, 10, 12, 13, 15 };
u8 rob_james_500_c_hara_joints[16] = { 16, 18, 19, 21, 23, 24, 26, 1, 3, 5, 7, 8, 10, 12, 13, 15 };
u8 rob_james_100_c_hara_joints[8] = { 16, 1, 5, 7, 8, 12, 13, 0 };
u8 rob_jody_hi_body_joints[40] = { 1, 5, 11, 12, 13, 6, 7, 8, 16, 18, 19, 21, 22, 23, 24, 26, 27, 0, 0, 0, 1, 5, 11, 12, 13, 6, 7, 8, 16, 18, 19, 21, 22, 23, 24, 26, 27, 0, 0, 0 };
u8 rob_jody_hi_face_joints[24] = { 0, 1, 7, 8, 9, 3, 4, 5, 10, 12, 13, 14, 16, 17, 18, 25, 26, 27, 21, 22, 23, 30, 31, 32 };
char rob_jody_hi_face_joints_tail[] = "\"#$'()+,-0/";
u8 rob_jody_hi_hand_joints[16] = { 0, 14, 15, 16, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };
u8 rob_jody_1000_c_hara_joints[16] = { 16, 18, 19, 21, 23, 24, 26, 1, 5, 12, 13, 15, 7, 8, 10, 0 };
u8 rob_jody_500_c_hara_joints[16] = { 16, 18, 19, 21, 23, 24, 26, 1, 5, 12, 13, 15, 7, 8, 10, 0 };
u8 rob_jody_100_c_hara_joints[8] = { 16, 1, 5, 12, 13, 7, 8, 0 };
u8 rob_kate_hi_body_joints[40] = { 1, 5, 6, 7, 8, 11, 12, 13, 16, 23, 24, 26, 27, 18, 19, 21, 22, 0, 0, 0, 1, 5, 6, 7, 8, 11, 12, 13, 16, 23, 24, 26, 27, 18, 19, 21, 22, 0, 0, 0 };
u8 rob_kate_hi_face_joints[28] = { 0, 1, 7, 8, 9, 3, 4, 5, 10, 12, 13, 14, 16, 17, 18, 19, 21, 22, 23, 25, 26, 27, 47, 48, 30, 31, 32, 34 };
u8 rob_kate_hi_face_joints_tail[8] = { 35, 36, 39, 40, 41, 43, 44, 45 };
u8 rob_kate_hi_hand_joints[16] = { 0, 14, 15, 16, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };
u8 rob_kate_1000_c_hara_joints[16] = { 16, 23, 24, 26, 18, 19, 21, 1, 5, 7, 8, 10, 12, 13, 15, 0 };
u8 rob_kate_500_c_hara_joints[16] = { 16, 23, 24, 26, 18, 19, 21, 1, 5, 7, 8, 10, 12, 13, 15, 0 };
u8 rob_kate_100_c_hara_joints[8] = { 16, 1, 5, 7, 8, 12, 13, 0 };
u8 rob_leon_hi_body_joints[48] = { 1, 5, 6, 7, 8, 11, 12, 13, 16, 23, 24, 26, 27, 18, 19, 21, 22, 29, 32, 35, 36, 0, 0, 0, 1, 5, 6, 7, 8, 11, 12, 13, 16, 23, 24, 26, 27, 18, 19, 21, 22, 29, 32, 35, 36, 0, 0, 0 };
u8 rob_leon_hi_face_joints[24] = { 0, 1, 8, 9, 3, 4, 5, 10, 12, 13, 14, 16, 17, 18, 47, 48, 34, 35, 36, 30, 31, 32, 43, 44 };
char rob_leon_hi_face_joints_tail[] = "-'(";
u8 rob_leon_hi_hand_joints[16] = { 0, 14, 15, 16, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };
u8 rob_leon_1000_c_hara_joints[20] = { 16, 23, 24, 26, 29, 32, 35, 36, 18, 19, 21, 1, 5, 7, 8, 10, 12, 13, 15, 0 };
u8 rob_leon_500_c_hara_joints[20] = { 16, 23, 24, 26, 29, 32, 35, 36, 18, 19, 21, 1, 5, 7, 8, 10, 12, 13, 15, 0 };
u8 rob_leon_100_c_hara_joints[8] = { 16, 1, 5, 7, 8, 12, 13, 0 };
u8 rob_lily_hi_body_joints[40] = { 1, 6, 7, 8, 11, 12, 13, 3, 5, 16, 18, 19, 21, 22, 23, 24, 26, 27, 0, 0, 1, 6, 7, 8, 11, 12, 13, 3, 5, 16, 18, 19, 21, 22, 23, 24, 26, 27, 0, 0 };
u8 rob_lily_hi_face_joints[40] = { 0, 1, 7, 8, 9, 3, 4, 5, 47, 48, 43, 44, 45, 39, 40, 41, 21, 22, 23, 25, 26, 27, 10, 15, 16, 17, 18, 11, 12, 13, 14, 33, 34, 35, 36, 29, 30, 31, 32, 0 };
u8 rob_lily_hi_hand_joints[16] = { 0, 14, 15, 16, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };
u8 rob_lily_1000_c_hara_joints[16] = { 16, 18, 19, 21, 23, 24, 26, 1, 7, 8, 10, 12, 13, 15, 5, 0 };
u8 rob_lily_500_c_hara_joints[16] = { 16, 18, 19, 21, 23, 24, 26, 1, 7, 8, 10, 12, 13, 15, 5, 0 };
u8 rob_lily_100_c_hara_joints[8] = { 16, 1, 7, 8, 12, 13, 5, 0 };
u8 rob_michael_hi_body_joints[40] = { 1, 5, 6, 7, 8, 11, 12, 13, 16, 23, 24, 26, 27, 18, 19, 21, 22, 0, 0, 0, 1, 5, 6, 7, 8, 11, 12, 13, 16, 23, 24, 26, 27, 18, 19, 21, 22, 0, 0, 0 };
u8 rob_michael_hi_face_joints[24] = { 0, 1, 7, 8, 9, 3, 4, 5, 10, 12, 13, 14, 16, 17, 18, 21, 22, 23, 25, 26, 27, 0, 0, 0 };
u8 rob_michael_hi_hand_joints[16] = { 0, 14, 15, 16, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };
u8 rob_michael_1000_c_hara_joints[16] = { 16, 23, 24, 26, 18, 19, 21, 1, 5, 7, 8, 10, 12, 13, 15, 0 };
u8 rob_michael_500_c_hara_joints[16] = { 16, 23, 24, 26, 18, 19, 21, 1, 5, 7, 8, 10, 12, 13, 15, 0 };
u8 rob_michael_100_c_hara_joints[8] = { 1, 5, 7, 8, 12, 13, 16, 0 };
u8 rob_mrs_hi_body_joints[40] = { 1, 5, 6, 7, 8, 11, 12, 13, 16, 23, 24, 26, 27, 18, 19, 21, 22, 0, 0, 0, 1, 5, 6, 7, 8, 11, 12, 13, 16, 23, 24, 26, 27, 18, 19, 21, 22, 0, 0, 0 };
u8 rob_mrs_hi_face_joints[28] = { 0, 1, 7, 8, 9, 3, 4, 5, 10, 12, 13, 14, 16, 17, 18, 21, 22, 23, 25, 26, 27, 47, 48, 30, 31, 32, 34, 35 };
char rob_mrs_hi_face_joints_tail[] = "$'()+,-";
u8 rob_mrs_hi_hand_joints[16] = { 0, 14, 15, 16, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };
u8 rob_mrs_1000_c_hara_joints[16] = { 16, 23, 24, 26, 18, 19, 21, 1, 5, 7, 8, 10, 12, 13, 15, 0 };
u8 rob_mrs_500_c_hara_joints[16] = { 16, 23, 24, 26, 18, 19, 21, 1, 5, 7, 8, 10, 12, 13, 15, 0 };
u8 rob_mrs_100_c_hara_joints[8] = { 16, 1, 5, 7, 8, 12, 13, 0 };
u8 rob_neelsen_hi_body_joints[40] = { 1, 5, 6, 7, 8, 11, 12, 13, 16, 18, 19, 21, 22, 23, 24, 26, 27, 0, 0, 0, 1, 5, 6, 7, 8, 11, 12, 13, 16, 18, 19, 21, 22, 23, 24, 26, 27, 0, 0, 0 };
u8 rob_neelsen_hi_face_joints[32] = { 0, 1, 7, 8, 9, 3, 4, 5, 10, 16, 17, 18, 12, 13, 14, 19, 25, 26, 27, 21, 22, 23, 33, 34, 35, 36, 29, 30, 31, 32, 0, 0 };
u8 rob_neelsen_hi_hand_joints[16] = { 0, 14, 15, 16, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };
u8 rob_neelsen_stick_joints[4] = { 1, 0, 0, 0 };
u8 rob_neelsen_1000_c_hara_joints[16] = { 16, 18, 19, 21, 23, 24, 26, 1, 5, 7, 8, 10, 12, 13, 15, 0 };
u8 rob_neelsen_500_c_hara_joints[16] = { 16, 18, 19, 21, 23, 24, 26, 1, 5, 7, 8, 10, 12, 13, 15, 0 };
u8 rob_neelsen_100_c_hara_joints[8] = { 16, 1, 5, 7, 8, 12, 13, 0 };
u8 rob_octman_hi_body_joints[52] = { 16, 23, 24, 26, 27, 18, 19, 21, 22, 43, 46, 47, 38, 41, 42, 1, 12, 13, 15, 7, 8, 10, 28, 31, 32, 33, 36, 37, 16, 23, 24, 26, 27, 18, 19, 21, 22, 43, 46, 47, 38, 41, 42, 1, 12, 13, 15, 7, 8, 10, 28, 31 };
u8 rob_octman_hi_body_joints_tail[4] = { 32, 33, 36, 37 };
u8 rob_octman_hi_face_joints[16] = { 0, 3, 4, 5, 7, 8, 9, 12, 13, 14, 16, 17, 18, 30, 31, 32 };
char rob_octman_hi_face_joints_tail[] = "\"#$+,-'()";
u8 rob_octman_1000_c_hara_joints[24] = { 1, 12, 13, 15, 7, 8, 10, 5, 28, 31, 32, 33, 36, 37, 16, 23, 24, 26, 18, 19, 21, 43, 46, 47 };
char rob_octman_1000_c_hara_joints_tail[] = "&)*";
u8 rob_octman_500_c_hara_joints[24] = { 1, 12, 13, 15, 7, 8, 10, 5, 28, 31, 32, 33, 36, 37, 16, 23, 24, 26, 18, 19, 21, 43, 46, 47 };
char rob_octman_500_c_hara_joints_tail[] = "&)*";
u8 rob_octman_100_c_hara_joints[8] = { 1, 12, 13, 7, 8, 5, 16, 0 };
u8 rob_pico_hi_body_joints[40] = { 1, 11, 12, 13, 6, 7, 8, 3, 5, 16, 18, 19, 21, 22, 23, 24, 26, 27, 0, 0, 1, 11, 12, 13, 6, 7, 8, 3, 5, 16, 18, 19, 21, 22, 23, 24, 26, 27, 0, 0 };
u8 rob_pico_hi_face_joints[4] = { 0, 1, 10, 0 };
u8 rob_pico_hi_hand_joints[20] = { 0, 13, 14, 15, 16, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 0, 0, 0 };
u8 rob_pico_1000_c_hara_joints[16] = { 16, 18, 19, 21, 23, 24, 26, 1, 12, 13, 15, 7, 8, 10, 5, 0 };
u8 rob_pico_500_c_hara_joints[16] = { 16, 18, 19, 21, 23, 24, 26, 1, 12, 13, 15, 7, 8, 10, 5, 0 };
u8 rob_pico_100_c_hara_joints[12] = { 16, 18, 23, 1, 12, 13, 7, 8, 5, 0, 0, 0 };
u8 rob_pj_hi_body_joints[20] = { 1, 6, 7, 8, 11, 12, 13, 5, 16, 18, 19, 21, 22, 23, 24, 26, 27, 0, 0, 0 };
u8 rob_pj_op_joints[24] = { 1, 0, 0, 0, 1, 6, 7, 8, 11, 12, 13, 5, 16, 18, 19, 21, 22, 23, 24, 26, 27, 0, 0, 0 };
u8 rob_pj_hi_face_joints[4] = { 0, 1, 10, 0 };
u8 rob_pj_hi_hand_joints[12] = { 0, 14, 15, 16, 4, 5, 6, 10, 11, 12, 0, 0 };
u8 rob_pj_1000_c_hara_joints[16] = { 1, 7, 8, 10, 12, 13, 15, 5, 16, 18, 19, 21, 23, 24, 26, 0 };
u8 rob_pj_500_c_hara_joints[16] = { 1, 7, 8, 10, 12, 13, 15, 5, 16, 18, 19, 21, 23, 24, 26, 0 };
u8 rob_pj_100_c_hara_joints[8] = { 1, 7, 8, 12, 13, 5, 16, 0 };
u8 rob_prisia_hi_body_joints[40] = { 1, 5, 11, 12, 13, 6, 7, 8, 16, 18, 19, 21, 22, 23, 24, 26, 27, 0, 0, 0, 1, 5, 11, 12, 13, 6, 7, 8, 16, 18, 19, 21, 22, 23, 24, 26, 27, 0, 0, 0 };
u8 rob_prisia_hi_face_joints[28] = { 0, 1, 3, 4, 5, 7, 8, 9, 10, 16, 17, 18, 12, 13, 14, 21, 22, 23, 25, 26, 27, 34, 35, 36, 29, 30, 31, 32 };
char rob_prisia_hi_face_joints_tail[] = "*+,-&'()0/";
u8 rob_prisia_hi_hand_joints[16] = { 0, 14, 15, 16, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };
u8 rob_prisia_1000_c_hara_joints[16] = { 1, 5, 12, 13, 15, 7, 8, 10, 16, 18, 19, 21, 23, 24, 26, 0 };
u8 rob_prisia_500_c_hara_joints[16] = { 1, 5, 12, 13, 15, 7, 8, 10, 16, 18, 19, 21, 23, 24, 26, 0 };
u8 rob_prisia_100_c_hara_joints[8] = { 16, 1, 5, 12, 13, 7, 8, 0 };
u8 rob_qqq_hi_body_joints[32] = { 1, 3, 7, 8, 12, 13, 16, 23, 24, 26, 27, 18, 19, 21, 22, 0, 1, 3, 7, 8, 12, 13, 16, 23, 24, 26, 27, 18, 19, 21, 22, 0 };
u8 rob_qqq_hi_face_joints[8] = { 0, 1, 18, 14, 46, 0, 0, 0 };
u8 rob_qqq_hi_hand_joints[4] = { 0, 14, 10, 0 };
u8 rob_qqq_1000_c_hara_joints[16] = { 16, 23, 24, 26, 18, 19, 21, 1, 5, 7, 8, 10, 12, 13, 15, 0 };
u8 rob_qqq_500_c_hara_joints[16] = { 16, 23, 24, 26, 18, 19, 21, 1, 5, 7, 8, 10, 12, 13, 15, 0 };
u8 rob_qqq_100_c_hara_joints[12] = { 16, 23, 18, 1, 5, 7, 8, 9, 12, 13, 14, 0 };
u8 rob_rex_hi_body_joints[48] = { 1, 5, 6, 7, 8, 11, 12, 13, 16, 23, 24, 26, 27, 18, 19, 21, 22, 29, 32, 35, 38, 0, 0, 0, 1, 5, 6, 7, 8, 11, 12, 13, 16, 23, 24, 26, 27, 18, 19, 21, 22, 29, 32, 35, 38, 0, 0, 0 };
u8 rob_rex_hi_face_joints[12] = { 0, 1, 10, 12, 13, 14, 16, 17, 18, 0, 0, 0 };
u8 rob_rex_hi_hand_joints[8] = { 0, 14, 15, 4, 5, 10, 11, 12 };
u8 rob_rex_1000_c_hara_joints[20] = { 16, 23, 24, 26, 18, 19, 21, 29, 32, 35, 38, 1, 5, 7, 8, 10, 12, 13, 15, 0 };
u8 rob_rex_500_c_hara_joints[20] = { 16, 23, 24, 26, 18, 19, 21, 29, 32, 35, 38, 1, 5, 7, 8, 10, 12, 13, 15, 0 };
u8 rob_rex_100_c_hara_joints[12] = { 16, 29, 32, 35, 1, 5, 7, 8, 12, 13, 0, 0 };
u8 rob_roger_hi_body_joints[40] = { 1, 5, 6, 7, 8, 11, 12, 13, 16, 23, 24, 26, 27, 18, 19, 21, 22, 0, 0, 0, 1, 5, 6, 7, 8, 11, 12, 13, 16, 23, 24, 26, 27, 18, 19, 21, 22, 0, 0, 0 };
u8 rob_roger_hi_face_joints[40] = { 0, 1, 7, 8, 9, 3, 4, 5, 10, 16, 17, 18, 12, 13, 14, 47, 48, 29, 30, 31, 32, 33, 34, 35, 36, 38, 39, 40, 41, 42, 43, 44, 45, 25, 26, 27, 21, 22, 23, 0 };
u8 rob_roger_hi_hand_joints[16] = { 0, 14, 15, 16, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };
u8 rob_roger_1000_c_hara_joints[16] = { 1, 5, 7, 8, 10, 12, 13, 15, 16, 23, 24, 26, 18, 19, 21, 0 };
u8 rob_roger_500_c_hara_joints[16] = { 16, 23, 24, 26, 18, 19, 21, 1, 5, 7, 8, 10, 12, 13, 15, 0 };
u8 rob_roger_100_c_hara_joints[8] = { 16, 1, 5, 7, 8, 12, 13, 0 };
u8 rob_san_hi_body_joints[40] = { 1, 3, 5, 11, 12, 13, 6, 7, 8, 16, 18, 19, 21, 22, 23, 24, 26, 27, 0, 0, 1, 3, 5, 11, 12, 13, 6, 7, 8, 16, 18, 19, 21, 22, 23, 24, 26, 27, 0, 0 };
u8 rob_san_hi_face_joints[36] = { 0, 1, 3, 4, 5, 7, 8, 9, 16, 17, 18, 12, 13, 14, 19, 25, 26, 27, 21, 22, 23, 43, 44, 45, 39, 40, 41, 34, 35, 36, 30, 31, 32, 0, 0, 0 };
u8 rob_san_hi_hand_joints[16] = { 0, 14, 15, 16, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };
u8 rob_san_1000_c_hara_joints[16] = { 16, 18, 19, 21, 23, 24, 26, 1, 3, 5, 12, 13, 7, 8, 0, 0 };
u8 rob_san_1000_hand_joints[16] = { 0, 15, 16, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 0 };
u8 rob_san_500_c_hara_joints[16] = { 1, 3, 5, 12, 13, 15, 7, 8, 10, 16, 18, 19, 21, 23, 24, 26 };
u8 rob_san_100_c_hara_joints[12] = { 1, 5, 12, 13, 7, 8, 16, 18, 23, 0, 0, 0 };
u8 rob_shadow_hi_body_joints[40] = { 1, 11, 12, 13, 6, 7, 8, 5, 16, 23, 24, 26, 27, 18, 19, 21, 22, 0, 0, 0, 1, 11, 12, 13, 6, 7, 8, 5, 16, 23, 24, 26, 27, 18, 19, 21, 22, 0, 0, 0 };
u8 rob_shadow_hi_face_joints[20] = { 0, 1, 7, 8, 9, 3, 4, 5, 10, 16, 17, 18, 12, 13, 14, 34, 35, 36, 30, 31 };
char rob_shadow_hi_face_joints_tail[] = " '()+,-";
u8 rob_shadow_hi_hand_joints[20] = { 0, 13, 14, 15, 16, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 0, 0, 0 };
u8 rob_shadow_1000_c_hara_joints[16] = { 16, 23, 24, 26, 18, 19, 21, 1, 12, 13, 15, 7, 8, 10, 5, 0 };
u8 rob_shadow_500_c_hara_joints[16] = { 1, 12, 13, 15, 7, 8, 10, 5, 16, 23, 24, 26, 18, 19, 21, 0 };
u8 rob_shadow_100_c_hara_joints[8] = { 1, 12, 13, 7, 8, 5, 16, 0 };
u8 rob_sherlock_hi_body_joints[40] = { 1, 5, 6, 7, 8, 11, 12, 13, 16, 23, 24, 26, 27, 18, 19, 21, 22, 0, 0, 0, 1, 5, 6, 7, 8, 11, 12, 13, 16, 23, 24, 26, 27, 18, 19, 21, 22, 0, 0, 0 };
u8 rob_sherlock_hi_face_joints[28] = { 0, 1, 7, 8, 9, 3, 4, 5, 10, 12, 13, 14, 16, 17, 18, 38, 39, 40, 41, 42, 43, 44, 45, 29, 30, 31, 32, 33 };
char rob_sherlock_hi_face_joints_tail[] = "\"#$";
u8 rob_sherlock_hi_hand_joints[16] = { 0, 14, 15, 16, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };
u8 rob_sherlock_1000_c_hara_joints[16] = { 16, 23, 24, 26, 18, 19, 21, 1, 5, 7, 8, 10, 12, 13, 15, 0 };
u8 rob_sherlock_500_c_hara_joints[16] = { 16, 23, 24, 26, 18, 19, 21, 1, 5, 7, 8, 10, 12, 13, 15, 0 };
u8 rob_sherlock_100_c_hara_joints[8] = { 16, 1, 5, 7, 8, 12, 13, 0 };
u8 rob_shio_hi_body_joints[40] = { 1, 6, 7, 8, 5, 11, 12, 13, 16, 23, 24, 26, 27, 18, 19, 21, 22, 0, 0, 0, 1, 6, 7, 8, 5, 11, 12, 13, 16, 23, 24, 26, 27, 18, 19, 21, 22, 0, 0, 0 };
u8 rob_shio_hi_face_joints[24] = { 0, 15, 16, 17, 18, 11, 12, 13, 14, 1, 3, 4, 5, 7, 8, 9, 34, 35, 36, 30, 31, 32, 43, 44 };
u8 rob_shio_hi_face_joints_tail[4] = { 45, 39, 40, 41 };
u8 rob_shio_hi_hand_joints[16] = { 0, 14, 15, 16, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };
u8 rob_shio_1000_c_hara_joints[16] = { 1, 7, 8, 3, 5, 12, 13, 16, 23, 24, 26, 18, 19, 21, 0, 0 };
u8 rob_shio_1000_hand_joints[16] = { 0, 15, 16, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 0 };
u8 rob_shio_500_c_hara_joints[16] = { 1, 7, 8, 10, 3, 5, 12, 13, 15, 16, 23, 24, 26, 18, 19, 21 };
u8 rob_shio_100_c_hara_joints[8] = { 1, 7, 8, 3, 5, 12, 13, 16 };
u8 rob_spade_hi_body_joints[20] = { 1, 11, 12, 13, 3, 5, 6, 7, 8, 16, 18, 19, 21, 22, 23, 24, 26, 27, 0, 0 };
u8 rob_spade_card_ball_joints[24] = { 1, 0, 0, 0, 1, 11, 12, 13, 3, 5, 6, 7, 8, 16, 18, 19, 21, 22, 23, 24, 26, 27, 0, 0 };
u8 rob_spade_hi_face_joints[16] = { 0, 25, 26, 27, 21, 22, 23, 39, 40, 41, 43, 44, 45, 30, 31, 32 };
char rob_spade_hi_face_joints_tail[] = "\"#$.0/";
u8 rob_spade_hi_hand_joints[16] = { 0, 14, 15, 16, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };
u8 rob_spade_1000_c_hara_joints[16] = { 16, 18, 19, 21, 23, 24, 26, 1, 12, 13, 15, 3, 5, 7, 8, 10 };
u8 rob_spade_500_c_hara_joints[16] = { 16, 18, 19, 21, 23, 24, 26, 1, 12, 13, 15, 3, 5, 7, 8, 10 };
u8 rob_spade_100_c_hara_joints[8] = { 16, 1, 12, 13, 5, 7, 8, 0 };
u8 rob_stewart_hi_body_joints[40] = { 1, 11, 12, 13, 6, 7, 8, 3, 5, 16, 18, 19, 21, 22, 23, 24, 26, 27, 0, 0, 1, 11, 12, 13, 6, 7, 8, 3, 5, 16, 18, 19, 21, 22, 23, 24, 26, 27, 0, 0 };
u8 rob_stewart_hi_face_joints[32] = { 0, 1, 3, 4, 5, 7, 8, 9, 10, 12, 13, 14, 16, 17, 18, 20, 21, 22, 23, 24, 25, 26, 27, 33, 34, 35, 36, 29, 30, 31, 32, 0 };
u8 rob_stewart_hi_hand_joints[16] = { 0, 14, 15, 16, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };
u8 rob_stewart_1000_c_hara_joints[16] = { 16, 18, 19, 21, 23, 24, 26, 1, 12, 13, 15, 7, 8, 10, 5, 0 };
u8 rob_stewart_500_c_hara_joints[16] = { 16, 18, 19, 21, 23, 24, 26, 1, 12, 13, 15, 7, 8, 10, 5, 0 };
u8 rob_stewart_100_c_hara_joints[8] = { 16, 1, 12, 13, 7, 8, 5, 0 };
u8 rob_tanaka_hi_body_joints[40] = { 1, 5, 6, 7, 8, 11, 12, 13, 16, 23, 24, 26, 27, 18, 19, 21, 22, 0, 0, 0, 1, 5, 6, 7, 8, 11, 12, 13, 16, 23, 24, 26, 27, 18, 19, 21, 22, 0, 0, 0 };
u8 rob_tanaka_hi_face_joints[28] = { 0, 1, 7, 8, 9, 3, 4, 5, 10, 16, 17, 18, 12, 13, 14, 19, 25, 26, 27, 21, 22, 23, 29, 30, 31, 32, 33, 34 };
char rob_tanaka_hi_face_joints_tail[] = "#$";
u8 rob_tanaka_hi_hand_joints[16] = { 0, 14, 15, 16, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };
u8 rob_tanaka_meka_joints[8] = { 2, 11, 12, 6, 7, 0, 0, 0 };
u8 rob_tanaka_1000_c_hara_joints[16] = { 16, 23, 24, 26, 18, 19, 21, 1, 3, 5, 7, 8, 10, 12, 13, 15 };
u8 rob_tanaka_500_c_hara_joints[16] = { 16, 23, 24, 26, 18, 19, 21, 1, 3, 5, 7, 8, 10, 12, 13, 15 };
u8 rob_tanaka_100_c_hara_joints[8] = { 16, 1, 5, 7, 8, 12, 13, 0 };
u8 rob_zoda_hi_body_joints[40] = { 1, 11, 12, 13, 6, 7, 8, 5, 16, 23, 24, 26, 27, 18, 19, 21, 22, 0, 0, 0, 1, 11, 12, 13, 6, 7, 8, 5, 16, 23, 24, 26, 27, 18, 19, 21, 22, 0, 0, 0 };
u8 rob_zoda_hi_face_joints[36] = { 0, 1, 7, 8, 9, 3, 4, 5, 10, 16, 17, 18, 12, 13, 14, 19, 25, 26, 27, 21, 22, 23, 43, 44, 45, 39, 40, 41, 34, 35, 36, 30, 31, 32, 48, 47 };
u8 rob_zoda_hi_hand_joints[16] = { 0, 14, 15, 16, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };
u8 rob_zoda_1000_c_hara_joints[16] = { 16, 23, 24, 26, 18, 19, 21, 1, 12, 13, 15, 7, 8, 10, 3, 5 };
u8 rob_zoda_500_c_hara_joints[16] = { 16, 23, 24, 26, 18, 19, 21, 1, 12, 13, 15, 7, 8, 10, 3, 5 };
u8 rob_zoda_100_c_hara_joints[8] = { 16, 1, 12, 13, 7, 8, 5, 0 };
u8 rob_board_joints[4] = { 1, 0, 0, 0 };
u8 rob_kataate_joints[4] = { 12, 0, 0, 0 };
u8 rob_kataate_l_joints[4] = { 7, 0, 0, 0 };
char rob_str_part_body[] = "BODY";
char rob_str_part_face[] = "FACE";
char rob_str_part_handl[] = "HANDL";
char rob_str_part_handr[] = "HANDR";
char rob_str_part_kataate[] = "KATAATE";
char rob_str_part_board[] = "_BOARD";
CharacterPart rob_falcon_hi_parts[6] = { { 0, 0, rob_str_part_body, rob_falcon_hi_body_joints }, { 0, 5, rob_str_part_face, rob_falcon_hi_face_joints }, { 0, 10, rob_str_part_handl, rob_falcon_hi_hand_joints }, { 0, 15, rob_str_part_handr, rob_falcon_hi_hand_joints }, { 0, 0, rob_str_part_kataate, rob_kataate_joints }, { 0, 0, rob_str_part_board, rob_board_joints } };  /* fzgx-allow: A2 retail table words, not addresses */
CharacterPart rob_boss_hi_parts[5] = { { 0, 0, rob_str_part_body, rob_boss_hi_body_joints }, { 0, 5, rob_str_part_face, rob_boss_hi_face_joints }, { 0, 10, rob_str_part_handl, rob_boss_hi_hand_joints }, { 0, 15, rob_str_part_handr, rob_boss_hi_hand_joints }, { 0, 0, rob_str_part_board, rob_board_joints } };  /* fzgx-allow: A2 retail table words, not addresses */
CharacterPart rob_goroh_hi_parts[5] = { { 0, 0, rob_str_part_body, rob_goroh_hi_body_joints }, { 0, 5, rob_str_part_face, rob_goroh_hi_face_joints }, { 0, 10, rob_str_part_handl, rob_goroh_hi_hand_joints }, { 0, 15, rob_str_part_handr, rob_goroh_hi_hand_joints }, { 0, 0, rob_str_part_board, rob_board_joints } };  /* fzgx-allow: A2 retail table words, not addresses */
CharacterPart rob_pico_hi_parts[5] = { { 0, 0, rob_str_part_body, rob_pico_hi_body_joints }, { 0, 5, rob_str_part_face, rob_pico_hi_face_joints }, { 0, 10, rob_str_part_handl, rob_pico_hi_hand_joints }, { 0, 15, rob_str_part_handr, rob_pico_hi_hand_joints }, { 0, 0, rob_str_part_board, rob_board_joints } };  /* fzgx-allow: A2 retail table words, not addresses */
CharacterPart rob_stewart_hi_parts[5] = { { 0, 0, rob_str_part_body, rob_stewart_hi_body_joints }, { 0, 5, rob_str_part_face, rob_stewart_hi_face_joints }, { 0, 10, rob_str_part_handl, rob_stewart_hi_hand_joints }, { 0, 15, rob_str_part_handr, rob_stewart_hi_hand_joints }, { 0, 0, rob_str_part_board, rob_board_joints } };  /* fzgx-allow: A2 retail table words, not addresses */
char rob_str_part_kataate_r[] = "KATAATE_R";
char rob_str_part_kataate_l[] = "KATAATE_L";
CharacterPart rob_jody_hi_parts[7] = { { 0, 0, rob_str_part_body, rob_jody_hi_body_joints }, { 0, 5, rob_str_part_face, rob_jody_hi_face_joints }, { 0, 10, rob_str_part_handl, rob_jody_hi_hand_joints }, { 0, 15, rob_str_part_handr, rob_jody_hi_hand_joints }, { 0, 0, rob_str_part_kataate_r, rob_kataate_joints }, { 0, 0, rob_str_part_kataate_l, rob_kataate_l_joints }, { 0, 0, rob_str_part_board, rob_board_joints } };  /* fzgx-allow: A2 retail table words, not addresses */
CharacterPart rob_jack_hi_parts[5] = { { 0, 0, rob_str_part_body, rob_jack_hi_body_joints }, { 0, 5, rob_str_part_face, rob_jack_hi_face_joints }, { 0, 10, rob_str_part_handl, rob_jack_hi_hand_joints }, { 0, 15, rob_str_part_handr, rob_jack_hi_hand_joints }, { 0, 0, rob_str_part_board, rob_board_joints } };  /* fzgx-allow: A2 retail table words, not addresses */
CharacterPart rob_octman_hi_parts[3] = { { 0, 0, rob_str_part_body, rob_octman_hi_body_joints }, { 0, 5, rob_str_part_face, rob_octman_hi_face_joints }, { 0, 0, rob_str_part_board, rob_board_joints } };  /* fzgx-allow: A2 retail table words, not addresses */
CharacterPart rob_clash_hi_parts[5] = { { 0, 0, rob_str_part_body, rob_clash_hi_body_joints }, { 0, 5, rob_str_part_face, rob_clash_hi_face_joints }, { 0, 10, rob_str_part_handl, rob_clash_hi_hand_joints }, { 0, 15, rob_str_part_handr, rob_clash_hi_hand_joints }, { 0, 0, rob_str_part_board, rob_board_joints } };  /* fzgx-allow: A2 retail table words, not addresses */
CharacterPart rob_draq_hi_parts[5] = { { 0, 0, rob_str_part_body, rob_draq_hi_body_joints }, { 0, 5, rob_str_part_face, rob_draq_hi_face_joints }, { 0, 10, rob_str_part_handl, rob_draq_hi_hand_joints }, { 0, 15, rob_str_part_handr, rob_draq_hi_hand_joints }, { 0, 0, rob_str_part_board, rob_board_joints } };  /* fzgx-allow: A2 retail table words, not addresses */
char rob_str_part_stick[] = "_STICK";
CharacterPart rob_neelsen_hi_parts[6] = { { 0, 0, rob_str_part_body, rob_neelsen_hi_body_joints }, { 0, 5, rob_str_part_face, rob_neelsen_hi_face_joints }, { 0, 10, rob_str_part_handl, rob_neelsen_hi_hand_joints }, { 0, 15, rob_str_part_handr, rob_neelsen_hi_hand_joints }, { 0, 0, rob_str_part_stick, rob_neelsen_stick_joints }, { 0, 0, rob_str_part_board, rob_board_joints } };  /* fzgx-allow: A2 retail table words, not addresses */
CharacterPart rob_roger_hi_parts[5] = { { 0, 0, rob_str_part_body, rob_roger_hi_body_joints }, { 0, 5, rob_str_part_face, rob_roger_hi_face_joints }, { 0, 10, rob_str_part_handl, rob_roger_hi_hand_joints }, { 0, 15, rob_str_part_handr, rob_roger_hi_hand_joints }, { 0, 0, rob_str_part_board, rob_board_joints } };  /* fzgx-allow: A2 retail table words, not addresses */
CharacterPart rob_beastman_hi_parts[7] = { { 0, 0, rob_str_part_body, rob_beastman_hi_body_joints }, { 0, 5, rob_str_part_face, rob_beastman_hi_face_joints }, { 0, 10, rob_str_part_handl, rob_beastman_hi_hand_joints }, { 0, 15, rob_str_part_handr, rob_beastman_hi_hand_joints }, { 0, 0, rob_str_part_kataate_r, rob_kataate_joints }, { 0, 0, rob_str_part_kataate_l, rob_kataate_l_joints }, { 0, 0, rob_str_part_board, rob_board_joints } };  /* fzgx-allow: A2 retail table words, not addresses */
char rob_str_part_meka[] = "_MEKA";
CharacterPart rob_tanaka_hi_parts[6] = { { 0, 0, rob_str_part_body, rob_tanaka_hi_body_joints }, { 0, 5, rob_str_part_face, rob_tanaka_hi_face_joints }, { 0, 10, rob_str_part_handl, rob_tanaka_hi_hand_joints }, { 0, 15, rob_str_part_handr, rob_tanaka_hi_hand_joints }, { 0, 0, rob_str_part_meka, rob_tanaka_meka_joints }, { 0, 0, rob_str_part_board, rob_board_joints } };  /* fzgx-allow: A2 retail table words, not addresses */
CharacterPart rob_baba_hi_parts[7] = { { 0, 0, rob_str_part_body, rob_baba_hi_body_joints }, { 0, 5, rob_str_part_face, rob_baba_hi_face_joints }, { 0, 10, rob_str_part_handl, rob_baba_hi_hand_joints }, { 0, 15, rob_str_part_handr, rob_baba_hi_hand_joints }, { 0, 0, rob_str_part_kataate_r, rob_kataate_joints }, { 0, 0, rob_str_part_kataate_l, rob_kataate_l_joints }, { 0, 0, rob_str_part_board, rob_board_joints } };  /* fzgx-allow: A2 retail table words, not addresses */
CharacterPart rob_kate_hi_parts[5] = { { 0, 0, rob_str_part_body, rob_kate_hi_body_joints }, { 0, 5, rob_str_part_face, rob_kate_hi_face_joints }, { 0, 10, rob_str_part_handl, rob_kate_hi_hand_joints }, { 0, 15, rob_str_part_handr, rob_kate_hi_hand_joints }, { 0, 0, rob_str_part_board, rob_board_joints } };  /* fzgx-allow: A2 retail table words, not addresses */
char rob_str_part_owl[] = "_OWL";
CharacterPart rob_arrow_hi_parts[6] = { { 0, 0, rob_str_part_body, rob_arrow_hi_body_joints }, { 0, 5, rob_str_part_face, rob_arrow_hi_face_joints }, { 0, 10, rob_str_part_handl, rob_arrow_hi_hand_joints }, { 0, 15, rob_str_part_handr, rob_arrow_hi_hand_joints }, { 0, 0, rob_str_part_owl, rob_arrow_owl_joints }, { 0, 0, rob_str_part_board, rob_board_joints } };  /* fzgx-allow: A2 retail table words, not addresses */
CharacterPart rob_leon_hi_parts[5] = { { 0, 0, rob_str_part_body, rob_leon_hi_body_joints }, { 0, 5, rob_str_part_face, rob_leon_hi_face_joints }, { 0, 10, rob_str_part_handl, rob_leon_hi_hand_joints }, { 0, 15, rob_str_part_handr, rob_leon_hi_hand_joints }, { 0, 0, rob_str_part_board, rob_board_joints } };  /* fzgx-allow: A2 retail table words, not addresses */
CharacterPart rob_gordon_hi_parts[5] = { { 0, 0, rob_str_part_body, rob_gordon_hi_body_joints }, { 0, 5, rob_str_part_face, rob_gordon_hi_face_joints }, { 0, 10, rob_str_part_handl, rob_gordon_hi_hand_joints }, { 0, 15, rob_str_part_handr, rob_gordon_hi_hand_joints }, { 0, 0, rob_str_part_board, rob_board_joints } };  /* fzgx-allow: A2 retail table words, not addresses */
CharacterPart rob_michael_hi_parts[5] = { { 0, 0, rob_str_part_body, rob_michael_hi_body_joints }, { 0, 5, rob_str_part_face, rob_michael_hi_face_joints }, { 0, 10, rob_str_part_handl, rob_michael_hi_hand_joints }, { 0, 15, rob_str_part_handr, rob_michael_hi_hand_joints }, { 0, 0, rob_str_part_board, rob_board_joints } };  /* fzgx-allow: A2 retail table words, not addresses */
CharacterPart rob_guster_hi_parts[5] = { { 0, 0, rob_str_part_body, rob_guster_hi_body_joints }, { 0, 5, rob_str_part_face, rob_guster_hi_face_joints }, { 0, 10, rob_str_part_handl, rob_guster_hi_hand_joints }, { 0, 15, rob_str_part_handr, rob_guster_hi_hand_joints }, { 0, 0, rob_str_part_board, rob_board_joints } };  /* fzgx-allow: A2 retail table words, not addresses */
CharacterPart rob_james_hi_parts[5] = { { 0, 0, rob_str_part_body, rob_james_hi_body_joints }, { 0, 5, rob_str_part_face, rob_james_hi_face_joints }, { 0, 10, rob_str_part_handl, rob_james_hi_hand_joints }, { 0, 15, rob_str_part_handr, rob_james_hi_hand_joints }, { 0, 0, rob_str_part_board, rob_board_joints } };  /* fzgx-allow: A2 retail table words, not addresses */
CharacterPart rob_blood_hi_parts[5] = { { 0, 0, rob_str_part_body, rob_blood_hi_body_joints }, { 0, 5, rob_str_part_face, rob_blood_hi_face_joints }, { 0, 10, rob_str_part_handl, rob_blood_hi_hand_joints }, { 0, 15, rob_str_part_handr, rob_blood_hi_hand_joints }, { 0, 0, rob_str_part_board, rob_board_joints } };  /* fzgx-allow: A2 retail table words, not addresses */
CharacterPart rob_shadow_hi_parts[5] = { { 0, 0, rob_str_part_body, rob_shadow_hi_body_joints }, { 0, 5, rob_str_part_face, rob_shadow_hi_face_joints }, { 0, 10, rob_str_part_handl, rob_shadow_hi_hand_joints }, { 0, 15, rob_str_part_handr, rob_shadow_hi_hand_joints }, { 0, 0, rob_str_part_board, rob_board_joints } };  /* fzgx-allow: A2 retail table words, not addresses */
CharacterPart rob_mrs_hi_parts[5] = { { 0, 0, rob_str_part_body, rob_mrs_hi_body_joints }, { 0, 5, rob_str_part_face, rob_mrs_hi_face_joints }, { 0, 10, rob_str_part_handl, rob_mrs_hi_hand_joints }, { 0, 15, rob_str_part_handr, rob_mrs_hi_hand_joints }, { 0, 0, rob_str_part_board, rob_board_joints } };  /* fzgx-allow: A2 retail table words, not addresses */
CharacterPart rob_goma_hi_parts[5] = { { 0, 0, rob_str_part_body, rob_goma_hi_body_joints }, { 0, 5, rob_str_part_face, rob_goma_hi_face_joints }, { 0, 10, rob_str_part_handl, rob_goma_hi_hand_joints }, { 0, 15, rob_str_part_handr, rob_goma_hi_hand_joints }, { 0, 0, rob_str_part_board, rob_board_joints } };  /* fzgx-allow: A2 retail table words, not addresses */
CharacterPart rob_shio_hi_parts[5] = { { 0, 0, rob_str_part_body, rob_shio_hi_body_joints }, { 0, 5, rob_str_part_face, rob_shio_hi_face_joints }, { 0, 10, rob_str_part_handl, rob_shio_hi_hand_joints }, { 0, 15, rob_str_part_handr, rob_shio_hi_hand_joints }, { 0, 0, rob_str_part_board, rob_board_joints } };  /* fzgx-allow: A2 retail table words, not addresses */
CharacterPart rob_ead_hi_parts[5] = { { 0, 0, rob_str_part_body, rob_ead_hi_body_joints }, { 0, 5, rob_str_part_face, rob_ead_hi_face_joints }, { 0, 10, rob_str_part_handl, rob_ead_hi_hand_joints }, { 0, 15, rob_str_part_handr, rob_ead_hi_hand_joints }, { 0, 0, rob_str_part_board, rob_board_joints } };  /* fzgx-allow: A2 retail table words, not addresses */
CharacterPart rob_zoda_hi_parts[5] = { { 0, 0, rob_str_part_body, rob_zoda_hi_body_joints }, { 0, 5, rob_str_part_face, rob_zoda_hi_face_joints }, { 0, 10, rob_str_part_handl, rob_zoda_hi_hand_joints }, { 0, 15, rob_str_part_handr, rob_zoda_hi_hand_joints }, { 0, 0, rob_str_part_board, rob_board_joints } };  /* fzgx-allow: A2 retail table words, not addresses */
CharacterPart rob_billy_hi_parts[5] = { { 0, 0, rob_str_part_body, rob_billy_hi_body_joints }, { 0, 5, rob_str_part_face, rob_billy_hi_face_joints }, { 0, 10, rob_str_part_handl, rob_billy_hi_hand_joints }, { 0, 15, rob_str_part_handr, rob_billy_hi_hand_joints }, { 0, 0, rob_str_part_board, rob_board_joints } };  /* fzgx-allow: A2 retail table words, not addresses */
CharacterPart rob_gazelle_hi_parts[5] = { { 0, 0, rob_str_part_body, rob_gazelle_hi_body_joints }, { 0, 5, rob_str_part_face, rob_gazelle_hi_face_joints }, { 0, 10, rob_str_part_handl, rob_gazelle_hi_hand_joints }, { 0, 15, rob_str_part_handr, rob_gazelle_hi_hand_joints }, { 0, 0, rob_str_part_board, rob_board_joints } };  /* fzgx-allow: A2 retail table words, not addresses */
CharacterPart rob_rex_hi_parts[5] = { { 0, 0, rob_str_part_body, rob_rex_hi_body_joints }, { 0, 5, rob_str_part_face, rob_rex_hi_face_joints }, { 0, 10, rob_str_part_handl, rob_rex_hi_hand_joints }, { 0, 15, rob_str_part_handr, rob_rex_hi_hand_joints }, { 0, 0, rob_str_part_board, rob_board_joints } };  /* fzgx-allow: A2 retail table words, not addresses */
CharacterPart rob_prisia_hi_parts[7] = { { 0, 0, rob_str_part_body, rob_prisia_hi_body_joints }, { 0, 5, rob_str_part_face, rob_prisia_hi_face_joints }, { 0, 10, rob_str_part_handl, rob_prisia_hi_hand_joints }, { 0, 15, rob_str_part_handr, rob_prisia_hi_hand_joints }, { 0, 0, rob_str_part_kataate_r, rob_kataate_joints }, { 0, 0, rob_str_part_kataate_l, rob_kataate_l_joints }, { 0, 0, rob_str_part_board, rob_board_joints } };  /* fzgx-allow: A2 retail table words, not addresses */
char rob_str_part_katana[] = "_KATANA";
CharacterPart rob_daigoroh_hi_parts[6] = { { 0, 0, rob_str_part_body, rob_daigoroh_hi_body_joints }, { 0, 5, rob_str_part_face, rob_daigoroh_hi_face_joints }, { 0, 10, rob_str_part_handl, rob_daigoroh_hi_hand_joints }, { 0, 15, rob_str_part_handr, rob_daigoroh_hi_hand_joints }, { 0, 0, rob_str_part_katana, rob_daigoroh_katana_joints }, { 0, 0, rob_str_part_board, rob_board_joints } };  /* fzgx-allow: A2 retail table words, not addresses */
CharacterPart rob_qqq_hi_parts[5] = { { 0, 0, rob_str_part_body, rob_qqq_hi_body_joints }, { 0, 5, rob_str_part_face, rob_qqq_hi_face_joints }, { 0, 10, rob_str_part_handl, rob_qqq_hi_hand_joints }, { 0, 15, rob_str_part_handr, rob_qqq_hi_hand_joints }, { 0, 0, rob_str_part_board, rob_board_joints } };  /* fzgx-allow: A2 retail table words, not addresses */
CharacterPart rob_digiboy_hi_parts[5] = { { 0, 0, rob_str_part_body, rob_digiboy_hi_body_joints }, { 0, 5, rob_str_part_face, rob_digiboy_hi_face_joints }, { 0, 10, rob_str_part_handl, rob_digiboy_hi_hand_joints }, { 0, 15, rob_str_part_handr, rob_digiboy_hi_hand_joints }, { 0, 0, rob_str_part_board, rob_board_joints } };  /* fzgx-allow: A2 retail table words, not addresses */
CharacterPart rob_don_hi_parts[6] = { { 0, 0, rob_str_part_body, rob_don_hi_body_joints }, { 0, 5, rob_str_part_face, rob_don_hi_face_joints }, { 0, 10, rob_str_part_handl, rob_don_hi_hand_joints }, { 0, 15, rob_str_part_handr, rob_don_hi_hand_joints }, { 0, 0, rob_str_part_stick, rob_don_stick_joints }, { 0, 0, rob_str_part_board, rob_board_joints } };  /* fzgx-allow: A2 retail table words, not addresses */
char rob_str_part_op[] = "_OP";
CharacterPart rob_pj_hi_parts[6] = { { 0, 0, rob_str_part_body, rob_pj_hi_body_joints }, { 0, 5, rob_str_part_face, rob_pj_hi_face_joints }, { 0, 10, rob_str_part_handl, rob_pj_hi_hand_joints }, { 0, 15, rob_str_part_handr, rob_pj_hi_hand_joints }, { 0, 0, rob_str_part_op, rob_pj_op_joints }, { 0, 0, rob_str_part_board, rob_board_joints } };  /* fzgx-allow: A2 retail table words, not addresses */
CharacterPart rob_dai_hi_parts[5] = { { 0, 0, rob_str_part_body, rob_dai_hi_body_joints }, { 0, 5, rob_str_part_face, rob_dai_hi_face_joints }, { 0, 10, rob_str_part_handl, rob_dai_hi_hand_joints }, { 0, 15, rob_str_part_handr, rob_dai_hi_hand_joints }, { 0, 0, rob_str_part_board, rob_board_joints } };  /* fzgx-allow: A2 retail table words, not addresses */
CharacterPart rob_san_hi_parts[5] = { { 0, 0, rob_str_part_body, rob_san_hi_body_joints }, { 0, 5, rob_str_part_face, rob_san_hi_face_joints }, { 0, 10, rob_str_part_handl, rob_san_hi_hand_joints }, { 0, 15, rob_str_part_handr, rob_san_hi_hand_joints }, { 0, 0, rob_str_part_board, rob_board_joints } };  /* fzgx-allow: A2 retail table words, not addresses */
CharacterPart rob_gen_hi_parts[5] = { { 0, 0, rob_str_part_body, rob_gen_hi_body_joints }, { 0, 5, rob_str_part_face, rob_gen_hi_face_joints }, { 0, 10, rob_str_part_handl, rob_gen_hi_hand_joints }, { 0, 15, rob_str_part_handr, rob_gen_hi_hand_joints }, { 0, 0, rob_str_part_board, rob_board_joints } };  /* fzgx-allow: A2 retail table words, not addresses */
CharacterPart rob_lily_hi_parts[5] = { { 0, 0, rob_str_part_body, rob_lily_hi_body_joints }, { 0, 5, rob_str_part_face, rob_lily_hi_face_joints }, { 0, 10, rob_str_part_handl, rob_lily_hi_hand_joints }, { 0, 15, rob_str_part_handr, rob_lily_hi_hand_joints }, { 0, 0, rob_str_part_board, rob_board_joints } };  /* fzgx-allow: A2 retail table words, not addresses */
char rob_str_part_card_joker01[] = "_CARD_JOKER01";
char rob_str_part_card_joker02[] = "_CARD_JOKER02";
char rob_str_part_card_joker03[] = "_CARD_JOKER03";
char rob_str_part_card_joker04[] = "_CARD_JOKER04";
char rob_str_part_card_ace01[] = "_CARD_ACE01";
char rob_str_part_card_ace02[] = "_CARD_ACE02";
char rob_str_part_card_ace03[] = "_CARD_ACE03";
char rob_str_part_card_ace04[] = "_CARD_ACE04";
char rob_str_part_ball01[] = "_BALL01";
char rob_str_part_ball02[] = "_BALL02";
char rob_str_part_ball03[] = "_BALL03";
char rob_str_part_ball04[] = "_BALL04";
char rob_str_part_ball05[] = "_BALL05";
char rob_str_part_ball06[] = "_BALL06";
char rob_str_part_ball07[] = "_BALL07";
char rob_str_part_ball08[] = "_BALL08";
CharacterPart rob_spade_hi_parts[21] = { { 0, 0, rob_str_part_body, rob_spade_hi_body_joints }, { 0, 5, rob_str_part_face, rob_spade_hi_face_joints }, { 0, 10, rob_str_part_handl, rob_spade_hi_hand_joints }, { 0, 15, rob_str_part_handr, rob_spade_hi_hand_joints }, { 0, 0, rob_str_part_card_joker01, rob_spade_card_ball_joints }, { 0, 0, rob_str_part_card_joker02, rob_spade_card_ball_joints }, { 0, 0, rob_str_part_card_joker03, rob_spade_card_ball_joints }, { 0, 0, rob_str_part_card_joker04, rob_spade_card_ball_joints }, { 0, 0, rob_str_part_card_ace01, rob_spade_card_ball_joints }, { 0, 0, rob_str_part_card_ace02, rob_spade_card_ball_joints }, { 0, 0, rob_str_part_card_ace03, rob_spade_card_ball_joints }, { 0, 0, rob_str_part_card_ace04, rob_spade_card_ball_joints }, { 0, 0, rob_str_part_ball01, rob_spade_card_ball_joints }, { 0, 0, rob_str_part_ball02, rob_spade_card_ball_joints }, { 0, 0, rob_str_part_ball03, rob_spade_card_ball_joints }, { 0, 0, rob_str_part_ball04, rob_spade_card_ball_joints }, { 0, 0, rob_str_part_ball05, rob_spade_card_ball_joints }, { 0, 0, rob_str_part_ball06, rob_spade_card_ball_joints }, { 0, 0, rob_str_part_ball07, rob_spade_card_ball_joints }, { 0, 0, rob_str_part_ball08, rob_spade_card_ball_joints }, { 0, 0, rob_str_part_board, rob_board_joints } };  /* fzgx-allow: A2 retail table words, not addresses */
CharacterPart rob_sherlock_hi_parts[5] = { { 0, 0, rob_str_part_body, rob_sherlock_hi_body_joints }, { 0, 5, rob_str_part_face, rob_sherlock_hi_face_joints }, { 0, 10, rob_str_part_handl, rob_sherlock_hi_hand_joints }, { 0, 15, rob_str_part_handr, rob_sherlock_hi_hand_joints }, { 0, 0, rob_str_part_board, rob_board_joints } };  /* fzgx-allow: A2 retail table words, not addresses */
CharacterPart rob_interviewer_hi_parts[5] = { { 0, 0, rob_str_part_body, rob_interviewer_hi_body_joints }, { 0, 5, rob_str_part_face, rob_interviewer_hi_face_joints }, { 0, 10, rob_str_part_handl, rob_interviewer_hi_hand_joints }, { 0, 15, rob_str_part_handr, rob_interviewer_hi_hand_joints }, { 0, 0, rob_str_part_board, rob_board_joints } };  /* fzgx-allow: A2 retail table words, not addresses */
char rob_str_part_c_hara[] = "c_hara";
CharacterPart rob_falcon_1000_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_falcon_1000_c_hara_joints } };
CharacterPart rob_boss_1000_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_boss_1000_c_hara_joints } };
CharacterPart rob_goroh_1000_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_goroh_1000_c_hara_joints } };
CharacterPart rob_pico_1000_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_pico_1000_c_hara_joints } };
CharacterPart rob_stewart_1000_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_stewart_1000_c_hara_joints } };
CharacterPart rob_jody_1000_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_jody_1000_c_hara_joints } };
CharacterPart rob_octman_1000_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_octman_1000_c_hara_joints } };
CharacterPart rob_clash_1000_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_clash_1000_c_hara_joints } };
CharacterPart rob_draq_1000_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_draq_1000_c_hara_joints } };
CharacterPart rob_jack_1000_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_jack_1000_c_hara_joints } };
CharacterPart rob_neelsen_1000_parts[2] = { { 0, 0, rob_str_part_c_hara, rob_neelsen_1000_c_hara_joints }, { 0, 0, rob_str_part_stick, rob_neelsen_stick_joints } };
CharacterPart rob_roger_1000_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_roger_1000_c_hara_joints } };
CharacterPart rob_beastman_1000_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_beastman_1000_c_hara_joints } };
CharacterPart rob_tanaka_1000_parts[2] = { { 0, 0, rob_str_part_c_hara, rob_tanaka_1000_c_hara_joints }, { 0, 0, rob_str_part_meka, rob_tanaka_meka_joints } };
CharacterPart rob_baba_1000_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_baba_1000_c_hara_joints } };
CharacterPart rob_kate_1000_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_kate_1000_c_hara_joints } };
CharacterPart rob_leon_1000_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_leon_1000_c_hara_joints } };
CharacterPart rob_arrow_1000_parts[2] = { { 0, 0, rob_str_part_c_hara, rob_arrow_1000_c_hara_joints }, { 0, 0, rob_str_part_owl, rob_arrow_owl_joints } };
CharacterPart rob_gordon_1000_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_gordon_1000_c_hara_joints } };
CharacterPart rob_michael_1000_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_michael_1000_c_hara_joints } };
CharacterPart rob_guster_1000_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_guster_1000_c_hara_joints } };
CharacterPart rob_james_1000_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_james_1000_c_hara_joints } };
CharacterPart rob_blood_1000_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_blood_1000_c_hara_joints } };
CharacterPart rob_shadow_1000_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_shadow_1000_c_hara_joints } };
CharacterPart rob_mrs_1000_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_mrs_1000_c_hara_joints } };
CharacterPart rob_goma_1000_parts[3] = { { 0, 0, rob_str_part_c_hara, rob_goma_1000_c_hara_joints }, { 0, 10, rob_str_part_handl, rob_goma_1000_hand_joints }, { 0, 15, rob_str_part_handr, rob_goma_1000_hand_joints } };  /* fzgx-allow: A2 retail table words, not addresses */
CharacterPart rob_shio_1000_parts[3] = { { 0, 0, rob_str_part_c_hara, rob_shio_1000_c_hara_joints }, { 0, 10, rob_str_part_handl, rob_shio_1000_hand_joints }, { 0, 15, rob_str_part_handr, rob_shio_1000_hand_joints } };  /* fzgx-allow: A2 retail table words, not addresses */
CharacterPart rob_ead_1000_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_ead_1000_c_hara_joints } };
CharacterPart rob_zoda_1000_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_zoda_1000_c_hara_joints } };
CharacterPart rob_gazelle_1000_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_gazelle_1000_c_hara_joints } };
CharacterPart rob_billy_1000_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_billy_1000_c_hara_joints } };
CharacterPart rob_rex_1000_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_rex_1000_c_hara_joints } };
CharacterPart rob_prisia_1000_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_prisia_1000_c_hara_joints } };
CharacterPart rob_daigoroh_1000_parts[2] = { { 0, 0, rob_str_part_c_hara, rob_daigoroh_1000_c_hara_joints }, { 0, 0, rob_str_part_katana, rob_daigoroh_katana_joints } };
CharacterPart rob_qqq_1000_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_qqq_1000_c_hara_joints } };
CharacterPart rob_digiboy_1000_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_digiboy_1000_c_hara_joints } };
CharacterPart rob_don_1000_parts[2] = { { 0, 0, rob_str_part_c_hara, rob_don_1000_c_hara_joints }, { 0, 0, rob_str_part_stick, rob_don_stick_joints } };
CharacterPart rob_pj_1000_parts[2] = { { 0, 0, rob_str_part_c_hara, rob_pj_1000_c_hara_joints }, { 0, 0, rob_str_part_op, rob_pj_op_joints } };
CharacterPart rob_dai_1000_parts[3] = { { 0, 0, rob_str_part_c_hara, rob_dai_1000_c_hara_joints }, { 0, 10, rob_str_part_handl, rob_dai_1000_hand_joints }, { 0, 15, rob_str_part_handr, rob_dai_1000_hand_joints } };  /* fzgx-allow: A2 retail table words, not addresses */
CharacterPart rob_san_1000_parts[3] = { { 0, 0, rob_str_part_c_hara, rob_san_1000_c_hara_joints }, { 0, 10, rob_str_part_handl, rob_san_1000_hand_joints }, { 0, 15, rob_str_part_handr, rob_san_1000_hand_joints } };  /* fzgx-allow: A2 retail table words, not addresses */
CharacterPart rob_gen_1000_parts[3] = { { 0, 0, rob_str_part_c_hara, rob_gen_1000_c_hara_joints }, { 0, 10, rob_str_part_handl, rob_gen_1000_hand_joints }, { 0, 15, rob_str_part_handr, rob_gen_1000_hand_joints } };  /* fzgx-allow: A2 retail table words, not addresses */
CharacterPart rob_lily_1000_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_lily_1000_c_hara_joints } };
CharacterPart rob_spade_1000_parts[17] = { { 0, 0, rob_str_part_c_hara, rob_spade_1000_c_hara_joints }, { 0, 0, rob_str_part_card_joker01, rob_spade_card_ball_joints }, { 0, 0, rob_str_part_card_joker02, rob_spade_card_ball_joints }, { 0, 0, rob_str_part_card_joker03, rob_spade_card_ball_joints }, { 0, 0, rob_str_part_card_joker04, rob_spade_card_ball_joints }, { 0, 0, rob_str_part_card_ace01, rob_spade_card_ball_joints }, { 0, 0, rob_str_part_card_ace02, rob_spade_card_ball_joints }, { 0, 0, rob_str_part_card_ace03, rob_spade_card_ball_joints }, { 0, 0, rob_str_part_card_ace04, rob_spade_card_ball_joints }, { 0, 0, rob_str_part_ball01, rob_spade_card_ball_joints }, { 0, 0, rob_str_part_ball02, rob_spade_card_ball_joints }, { 0, 0, rob_str_part_ball03, rob_spade_card_ball_joints }, { 0, 0, rob_str_part_ball04, rob_spade_card_ball_joints }, { 0, 0, rob_str_part_ball05, rob_spade_card_ball_joints }, { 0, 0, rob_str_part_ball06, rob_spade_card_ball_joints }, { 0, 0, rob_str_part_ball07, rob_spade_card_ball_joints }, { 0, 0, rob_str_part_ball08, rob_spade_card_ball_joints } };
CharacterPart rob_sherlock_1000_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_sherlock_1000_c_hara_joints } };
CharacterPart rob_interviewer_1000_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_interviewer_1000_c_hara_joints } };
CharacterPart rob_falcon_500_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_falcon_500_c_hara_joints } };
CharacterPart rob_boss_500_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_boss_500_c_hara_joints } };
CharacterPart rob_goroh_500_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_goroh_500_c_hara_joints } };
CharacterPart rob_pico_500_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_pico_500_c_hara_joints } };
CharacterPart rob_stewart_500_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_stewart_500_c_hara_joints } };
CharacterPart rob_jody_500_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_jody_500_c_hara_joints } };
CharacterPart rob_octman_500_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_octman_500_c_hara_joints } };
CharacterPart rob_clash_500_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_clash_500_c_hara_joints } };
CharacterPart rob_draq_500_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_draq_500_c_hara_joints } };
CharacterPart rob_jack_500_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_jack_500_c_hara_joints } };
CharacterPart rob_neelsen_500_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_neelsen_500_c_hara_joints } };
CharacterPart rob_roger_500_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_roger_500_c_hara_joints } };
CharacterPart rob_beastman_500_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_beastman_500_c_hara_joints } };
CharacterPart rob_tanaka_500_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_tanaka_500_c_hara_joints } };
CharacterPart rob_baba_500_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_baba_500_c_hara_joints } };
CharacterPart rob_kate_500_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_kate_500_c_hara_joints } };
CharacterPart rob_leon_500_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_leon_500_c_hara_joints } };
CharacterPart rob_arrow_500_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_arrow_500_c_hara_joints } };
CharacterPart rob_gordon_500_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_gordon_500_c_hara_joints } };
CharacterPart rob_michael_500_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_michael_500_c_hara_joints } };
CharacterPart rob_guster_500_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_guster_500_c_hara_joints } };
CharacterPart rob_james_500_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_james_500_c_hara_joints } };
CharacterPart rob_blood_500_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_blood_500_c_hara_joints } };
CharacterPart rob_shadow_500_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_shadow_500_c_hara_joints } };
CharacterPart rob_mrs_500_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_mrs_500_c_hara_joints } };
CharacterPart rob_goma_500_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_goma_500_c_hara_joints } };
CharacterPart rob_shio_500_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_shio_500_c_hara_joints } };
CharacterPart rob_ead_500_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_ead_500_c_hara_joints } };
CharacterPart rob_zoda_500_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_zoda_500_c_hara_joints } };
CharacterPart rob_gazelle_500_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_gazelle_500_c_hara_joints } };
CharacterPart rob_billy_500_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_billy_500_c_hara_joints } };
CharacterPart rob_rex_500_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_rex_500_c_hara_joints } };
CharacterPart rob_prisia_500_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_prisia_500_c_hara_joints } };
CharacterPart rob_daigoroh_500_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_daigoroh_500_c_hara_joints } };
CharacterPart rob_qqq_500_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_qqq_500_c_hara_joints } };
CharacterPart rob_digiboy_500_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_digiboy_500_c_hara_joints } };
CharacterPart rob_don_500_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_don_500_c_hara_joints } };
CharacterPart rob_pj_500_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_pj_500_c_hara_joints } };
CharacterPart rob_dai_500_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_dai_500_c_hara_joints } };
CharacterPart rob_san_500_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_san_500_c_hara_joints } };
CharacterPart rob_gen_500_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_gen_500_c_hara_joints } };
CharacterPart rob_lily_500_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_lily_500_c_hara_joints } };
CharacterPart rob_spade_500_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_spade_500_c_hara_joints } };
CharacterPart rob_sherlock_500_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_sherlock_500_c_hara_joints } };
CharacterPart rob_interviewer_500_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_interviewer_500_c_hara_joints } };
CharacterPart rob_falcon_100_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_falcon_100_c_hara_joints } };
CharacterPart rob_boss_100_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_boss_100_c_hara_joints } };
CharacterPart rob_goroh_100_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_goroh_100_c_hara_joints } };
CharacterPart rob_pico_100_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_pico_100_c_hara_joints } };
CharacterPart rob_stewart_100_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_stewart_100_c_hara_joints } };
CharacterPart rob_jody_100_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_jody_100_c_hara_joints } };
CharacterPart rob_octman_100_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_octman_100_c_hara_joints } };
CharacterPart rob_clash_100_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_clash_100_c_hara_joints } };
CharacterPart rob_draq_100_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_draq_100_c_hara_joints } };
CharacterPart rob_jack_100_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_jack_100_c_hara_joints } };
CharacterPart rob_neelsen_100_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_neelsen_100_c_hara_joints } };
CharacterPart rob_roger_100_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_roger_100_c_hara_joints } };
CharacterPart rob_beastman_100_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_beastman_100_c_hara_joints } };
CharacterPart rob_tanaka_100_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_tanaka_100_c_hara_joints } };
CharacterPart rob_baba_100_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_baba_100_c_hara_joints } };
CharacterPart rob_kate_100_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_kate_100_c_hara_joints } };
CharacterPart rob_leon_100_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_leon_100_c_hara_joints } };
CharacterPart rob_arrow_100_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_arrow_100_c_hara_joints } };
CharacterPart rob_gordon_100_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_gordon_100_c_hara_joints } };
CharacterPart rob_michael_100_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_michael_100_c_hara_joints } };
CharacterPart rob_guster_100_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_guster_100_c_hara_joints } };
CharacterPart rob_james_100_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_james_100_c_hara_joints } };
CharacterPart rob_blood_100_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_blood_100_c_hara_joints } };
CharacterPart rob_shadow_100_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_shadow_100_c_hara_joints } };
CharacterPart rob_mrs_100_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_mrs_100_c_hara_joints } };
CharacterPart rob_goma_100_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_goma_100_c_hara_joints } };
CharacterPart rob_shio_100_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_shio_100_c_hara_joints } };
CharacterPart rob_ead_100_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_ead_100_c_hara_joints } };
CharacterPart rob_zoda_100_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_zoda_100_c_hara_joints } };
CharacterPart rob_gazelle_100_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_gazelle_100_c_hara_joints } };
CharacterPart rob_billy_100_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_billy_100_c_hara_joints } };
CharacterPart rob_rex_100_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_rex_100_c_hara_joints } };
CharacterPart rob_prisia_100_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_prisia_100_c_hara_joints } };
CharacterPart rob_daigoroh_100_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_daigoroh_100_c_hara_joints } };
CharacterPart rob_qqq_100_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_qqq_100_c_hara_joints } };
CharacterPart rob_digiboy_100_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_digiboy_100_c_hara_joints } };
CharacterPart rob_don_100_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_don_100_c_hara_joints } };
CharacterPart rob_pj_100_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_pj_100_c_hara_joints } };
CharacterPart rob_dai_100_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_dai_100_c_hara_joints } };
CharacterPart rob_san_100_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_san_100_c_hara_joints } };
CharacterPart rob_gen_100_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_gen_100_c_hara_joints } };
CharacterPart rob_lily_100_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_lily_100_c_hara_joints } };
CharacterPart rob_spade_100_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_spade_100_c_hara_joints } };
CharacterPart rob_sherlock_100_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_sherlock_100_c_hara_joints } };
CharacterPart rob_interviewer_100_parts[1] = { { 0, 0, rob_str_part_c_hara, rob_interviewer_100_c_hara_joints } };
u32 rob_chara_part_masks[45] = { 0xF4000000, 0xFC000000, 0xF4000000, 0xF4000000, 0xF4000000, 0xF4000000, 0xF4000000, 0xB4000000, 0xF4000000, 0xF4000000, 0xF4000000, 0xFC000000, 0xF4000000, 0xFC000000, 0xF4000000, 0xF4000000, 0xF4000000, 0xF4000000, 0xFC000000, 0xF4000000, 0xFC000000, 0xF4000000, 0xF4000000, 0xF4000000, 0xF4000000, 0xF4000000, 0xF4000000, 0xFC000000, 0xF4000000, 0xF4000000, 0xF4000000, 0xF4000000, 0xF4000000, 0xF4000000, 0xF4000000, 0xFC000000, 0xFC000000, 0xFC000000, 0xF4000000, 0xF4000000, 0xF4000000, 0xF4000000, 0xF4000000, 0xF4000000, 0xF0000000 };
CharacterPart *rob_hi_part_tables[45] = { rob_gazelle_hi_parts, rob_jody_hi_parts, rob_stewart_hi_parts, rob_baba_hi_parts, rob_goroh_hi_parts, rob_pico_hi_parts, rob_falcon_hi_parts, rob_octman_hi_parts, rob_ead_hi_parts, rob_james_hi_parts, rob_billy_hi_parts, rob_kate_hi_parts, rob_zoda_hi_parts, rob_jack_hi_parts, rob_rex_hi_parts, rob_gordon_hi_parts, rob_guster_hi_parts, rob_beastman_hi_parts, rob_leon_hi_parts, rob_arrow_hi_parts, rob_mrs_hi_parts, rob_shio_hi_parts, rob_neelsen_hi_parts, rob_michael_hi_parts, rob_blood_hi_parts, rob_tanaka_hi_parts, rob_draq_hi_parts, rob_roger_hi_parts, rob_clash_hi_parts, rob_shadow_hi_parts, rob_boss_hi_parts, rob_don_hi_parts, rob_digiboy_hi_parts, rob_dai_hi_parts, rob_spade_hi_parts, rob_daigoroh_hi_parts, rob_prisia_hi_parts, rob_lily_hi_parts, rob_pj_hi_parts, rob_qqq_hi_parts, rob_sherlock_hi_parts, rob_goma_hi_parts, rob_san_hi_parts, rob_gen_hi_parts, rob_interviewer_hi_parts };
s32 rob_hi_part_counts[45] = { 0x5, 0x7, 0x5, 0x7, 0x5, 0x5, 0x6, 0x3, 0x5, 0x5, 0x5, 0x5, 0x5, 0x5, 0x5, 0x5, 0x5, 0x7, 0x5, 0x6, 0x5, 0x5, 0x6, 0x5, 0x5, 0x6, 0x5, 0x5, 0x5, 0x5, 0x5, 0x6, 0x5, 0x5, 0x15, 0x6, 0x7, 0x5, 0x6, 0x5, 0x5, 0x5, 0x5, 0x5, 0x5 };
CharacterPart *rob_1000_part_tables[45] = { rob_gazelle_1000_parts, rob_jody_1000_parts, rob_stewart_1000_parts, rob_baba_1000_parts, rob_goroh_1000_parts, rob_pico_1000_parts, rob_falcon_1000_parts, rob_octman_1000_parts, rob_ead_1000_parts, rob_james_1000_parts, rob_billy_1000_parts, rob_kate_1000_parts, rob_zoda_1000_parts, rob_jack_1000_parts, rob_rex_1000_parts, rob_gordon_1000_parts, rob_guster_1000_parts, rob_beastman_1000_parts, rob_leon_1000_parts, rob_arrow_1000_parts, rob_mrs_1000_parts, rob_shio_1000_parts, rob_neelsen_1000_parts, rob_michael_1000_parts, rob_blood_1000_parts, rob_tanaka_1000_parts, rob_draq_1000_parts, rob_roger_1000_parts, rob_clash_1000_parts, rob_shadow_1000_parts, rob_boss_1000_parts, rob_don_1000_parts, rob_digiboy_1000_parts, rob_dai_1000_parts, rob_spade_1000_parts, rob_daigoroh_1000_parts, rob_prisia_1000_parts, rob_lily_1000_parts, rob_pj_1000_parts, rob_qqq_1000_parts, rob_sherlock_1000_parts, rob_goma_1000_parts, rob_san_1000_parts, rob_gen_1000_parts, rob_interviewer_1000_parts };
s32 rob_1000_part_counts[45] = { 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x2, 0x1, 0x3, 0x2, 0x1, 0x1, 0x2, 0x1, 0x1, 0x1, 0x1, 0x1, 0x2, 0x1, 0x3, 0x11, 0x2, 0x1, 0x1, 0x2, 0x1, 0x1, 0x3, 0x3, 0x3, 0x1 };
CharacterPart *rob_500_part_tables[45] = { rob_gazelle_500_parts, rob_jody_500_parts, rob_stewart_500_parts, rob_baba_500_parts, rob_goroh_500_parts, rob_pico_500_parts, rob_falcon_500_parts, rob_octman_500_parts, rob_ead_500_parts, rob_james_500_parts, rob_billy_500_parts, rob_kate_500_parts, rob_zoda_500_parts, rob_jack_500_parts, rob_rex_500_parts, rob_gordon_500_parts, rob_guster_500_parts, rob_beastman_500_parts, rob_leon_500_parts, rob_arrow_500_parts, rob_mrs_500_parts, rob_shio_500_parts, rob_neelsen_500_parts, rob_michael_500_parts, rob_blood_500_parts, rob_tanaka_500_parts, rob_draq_500_parts, rob_roger_500_parts, rob_clash_500_parts, rob_shadow_500_parts, rob_boss_500_parts, rob_don_500_parts, rob_digiboy_500_parts, rob_dai_500_parts, rob_spade_500_parts, rob_daigoroh_500_parts, rob_prisia_500_parts, rob_lily_500_parts, rob_pj_500_parts, rob_qqq_500_parts, rob_sherlock_500_parts, rob_goma_500_parts, rob_san_500_parts, rob_gen_500_parts, rob_interviewer_500_parts };
s32 rob_500_part_counts[45] = { 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1 };
CharacterPart *rob_100_part_tables[45] = { rob_gazelle_100_parts, rob_jody_100_parts, rob_stewart_100_parts, rob_baba_100_parts, rob_goroh_100_parts, rob_pico_100_parts, rob_falcon_100_parts, rob_octman_100_parts, rob_ead_100_parts, rob_james_100_parts, rob_billy_100_parts, rob_kate_100_parts, rob_zoda_100_parts, rob_jack_100_parts, rob_rex_100_parts, rob_gordon_100_parts, rob_guster_100_parts, rob_beastman_100_parts, rob_leon_100_parts, rob_arrow_100_parts, rob_mrs_100_parts, rob_shio_100_parts, rob_neelsen_100_parts, rob_michael_100_parts, rob_blood_100_parts, rob_tanaka_100_parts, rob_draq_100_parts, rob_roger_100_parts, rob_clash_100_parts, rob_shadow_100_parts, rob_boss_100_parts, rob_don_100_parts, rob_digiboy_100_parts, rob_dai_100_parts, rob_spade_100_parts, rob_daigoroh_100_parts, rob_prisia_100_parts, rob_lily_100_parts, rob_pj_100_parts, rob_qqq_100_parts, rob_sherlock_100_parts, rob_goma_100_parts, rob_san_100_parts, rob_gen_100_parts, rob_interviewer_100_parts };
s32 rob_100_part_counts[45] = { 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1 };
JointMirror rob_handl_mirror_table[17] = { { 0x18, 0, 0, 0, 0 }, { 0x18, 0, 0, 0, 1 }, { 0x18, 0, 0, 0, 2 }, { 0x18, 0, 0, 0, 3 }, { 0x18, 0, 0, 0, 4 }, { 0x18, 0, 0, 0, 5 }, { 0x18, 0, 0, 0, 6 }, { 0x18, 0, 0, 0, 7 }, { 0x18, 0, 0, 0, 8 }, { 0x18, 0, 0, 0, 9 }, { 0x18, 0, 0, 0, 10 }, { 0x18, 0, 0, 0, 11 }, { 0x18, 0, 0, 0, 12 }, { 0x18, 0, 0, 0, 13 }, { 0x18, 0, 0, 0, 14 }, { 0x18, 0, 0, 0, 15 }, { 0x18, 0, 0, 0, 16 } };
char rob_str_empty[] = "";
char rob_str_suffix_1000[] = "_1000";
char rob_str_suffix_500[] = "_500";
char rob_str_suffix_100[] = "_100";
char rob_str_suffix_3000[] = "_3000";
char rob_str_suffix_cv1[] = "_cv1";
char rob_str_suffix_cv2[] = "_cv2";
char rob_str_suffix_cv3[] = "_cv3";
char rob_str_lip_a[] = "LIP_A";
char rob_str_lip_i[] = "LIP_I";
char rob_str_lip_u[] = "LIP_U";
char rob_str_lip_e[] = "LIP_E";
char rob_str_lip_o[] = "LIP_O";
char rob_str_face_def[] = "FACE_DEF";
char *rob_mouth_motion_names[6] = { rob_str_lip_a, rob_str_lip_i, rob_str_lip_u, rob_str_lip_e, rob_str_lip_o, rob_str_face_def };
f32 rob_talk_volume_max = 50.0f;
char rob_test_talk_str_int_02[] = "int_02";
char rob_test_talk_str_int_03[] = "int_03";
char rob_test_talk_str_int_04[] = "int_04";
char rob_test_talk_str_int_04_fear[] = "int_04_fear";
char rob_test_talk_str_int_05_fear[] = "int_05_fear";
char rob_test_talk_str_int_14[] = "int_14";
char rob_test_talk_str_int_15[] = "int_15";
char rob_test_talk_str_int_16[] = "int_16";
char rob_test_talk_str_int_18[] = "int_18";
char rob_test_talk_str_int_20[] = "int_20";
char rob_test_talk_str_int_21[] = "int_21";
char rob_test_talk_str_int_23[] = "int_23";
char rob_test_talk_str_int_24[] = "int_24";
char rob_test_talk_str_int_27[] = "int_27";
char rob_test_talk_str_int_28[] = "int_28";
char rob_test_talk_str_int_31[] = "int_31";
char rob_test_talk_str_int_33[] = "int_33";
char rob_test_talk_str_int_34[] = "int_34";
char rob_test_talk_str_int_35[] = "int_35";
char rob_test_talk_str_int_36[] = "int_36";
char rob_test_talk_str_int_37[] = "int_37";
char rob_test_talk_str_int_50[] = "int_50";
char rob_test_talk_str_int_51[] = "int_51";
char rob_test_talk_str_int_52[] = "int_52";
char rob_test_talk_str_int_com_1[] = "int_com_1";
char rob_test_talk_str_int_com_2[] = "int_com_2";
char rob_test_talk_str_int_com_3[] = "int_com_3";
char rob_test_talk_str_int_com_4[] = "int_com_4";
char rob_test_talk_str_int_com_5[] = "int_com_5";
char rob_test_talk_str_int_com_6[] = "int_com_6";
char rob_test_talk_str_int_com_7[] = "int_com_7";
char rob_test_talk_str_int_com_8[] = "int_com_8";
char rob_test_talk_str_int_com_9[] = "int_com_9";
char rob_test_talk_str_int_com_10[] = "int_com_10";
char rob_test_talk_str_int_com2_1[] = "int_com2_1";
char rob_test_talk_str_int_com2_2[] = "int_com2_2";
char rob_test_talk_str_int_com2_3[] = "int_com2_3";
char rob_test_talk_str_int_com2_4[] = "int_com2_4";
char rob_test_talk_str_int_com2_5[] = "int_com2_5";
char rob_test_talk_str_int_com2_6[] = "int_com2_6";
char rob_test_talk_str_int_com2_7[] = "int_com2_7";
char rob_test_talk_str_int_com2_8[] = "int_com2_8";
char rob_test_talk_str_int_com2_9[] = "int_com2_9";
char rob_test_talk_str_int_com2_10[] = "int_com2_10";
char *rob_test_interviewer_talk_names[45] = { rob_test_talk_str_int_02, rob_test_talk_str_int_03, rob_test_talk_str_int_04, rob_test_talk_str_int_04_fear, rob_test_talk_str_int_05_fear, rob_test_talk_str_int_14, rob_test_talk_str_int_15, rob_test_talk_str_int_16, rob_test_talk_str_int_18, rob_test_talk_str_int_20, rob_test_talk_str_int_21, rob_test_talk_str_int_23, rob_test_talk_str_int_24, rob_test_talk_str_int_27, rob_test_talk_str_int_28, rob_test_talk_str_int_31, rob_test_talk_str_int_31, rob_test_talk_str_int_33, rob_test_talk_str_int_34, rob_test_talk_str_int_35, rob_test_talk_str_int_36, rob_test_talk_str_int_37, rob_test_talk_str_int_50, rob_test_talk_str_int_51, rob_test_talk_str_int_52, rob_test_talk_str_int_com_1, rob_test_talk_str_int_com_2, rob_test_talk_str_int_com_3, rob_test_talk_str_int_com_4, rob_test_talk_str_int_com_5, rob_test_talk_str_int_com_6, rob_test_talk_str_int_com_7, rob_test_talk_str_int_com_8, rob_test_talk_str_int_com_9, rob_test_talk_str_int_com_10, rob_test_talk_str_int_com2_1, rob_test_talk_str_int_com2_2, rob_test_talk_str_int_com2_3, rob_test_talk_str_int_com2_4, rob_test_talk_str_int_com2_5, rob_test_talk_str_int_com2_6, rob_test_talk_str_int_com2_7, rob_test_talk_str_int_com2_8, rob_test_talk_str_int_com2_9, rob_test_talk_str_int_com2_10 };
char rob_acce_file_str_gazelle_board[] = "gazelle_board";
char rob_acce_suffix_str_board[] = "BOARD";
char rob_acce_file_str_jody_board[] = "jody_board";
char rob_acce_file_str_stewart_board[] = "stewart_board";
char rob_acce_file_str_baba_board[] = "baba_board";
char rob_acce_file_str_goroh_board[] = "goroh_board";
char rob_acce_file_str_pico_board[] = "pico_board";
char rob_acce_file_str_falcon_board[] = "falcon_board";
char rob_acce_file_str_octman_board[] = "octman_board";
char rob_acce_file_str_ead_board[] = "ead_board";
char rob_acce_file_str_james_board[] = "james_board";
char rob_acce_file_str_billy_board[] = "billy_board";
char rob_acce_file_str_kate_board[] = "kate_board";
char rob_acce_file_str_zoda_board[] = "zoda_board";
char rob_acce_file_str_jack_board[] = "jack_board";
char rob_acce_file_str_rex_board[] = "rex_board";
char rob_acce_file_str_gordon_board[] = "gordon_board";
char rob_acce_file_str_guster_board[] = "guster_board";
char rob_acce_file_str_beastman_board[] = "beastman_board";
char rob_acce_file_str_leon_board[] = "leon_board";
char rob_acce_file_str_arrow_board[] = "arrow_board";
char rob_acce_file_str_mrs_board[] = "mrs_board";
char rob_acce_file_str_shio_board[] = "shio_board";
char rob_acce_file_str_neelsen_board[] = "neelsen_board";
char rob_acce_file_str_michael_board[] = "michael_board";
char rob_acce_file_str_blood_board[] = "blood_board";
char rob_acce_file_str_tanaka_board[] = "tanaka_board";
char rob_acce_file_str_draq_board[] = "draq_board";
char rob_acce_file_str_roger_board[] = "roger_board";
char rob_acce_file_str_clash_board[] = "clash_board";
char rob_acce_file_str_shadow_board[] = "shadow_board";
char rob_acce_file_str_boss_board[] = "boss_board";
char rob_acce_file_str_don_board[] = "don_board";
char rob_acce_file_str_digiboy_board[] = "digiboy_board";
char rob_acce_file_str_dai_board[] = "dai_board";
char rob_acce_file_str_spade_board[] = "spade_board";
char rob_acce_file_str_daigoroh_board[] = "daigoroh_board";
char rob_acce_file_str_prisia_board[] = "prisia_board";
char rob_acce_file_str_lily_board[] = "lily_board";
char rob_acce_file_str_pj_board[] = "pj_board";
char rob_acce_file_str_qqq_board[] = "qqq_board";
char rob_acce_file_str_sherlock_board[] = "sherlock_board";
char rob_acce_file_str_goma_board[] = "goma_board";
char rob_acce_file_str_san_board[] = "san_board";
char rob_acce_file_str_gen_board[] = "gen_board";
char rob_acce_file_str_tanaka_meka[] = "tanaka_meka";
char rob_acce_suffix_str_meka[] = "MEKA";
char rob_acce_file_str_arrow_owl[] = "arrow_owl";
char rob_acce_suffix_str_owl[] = "OWL";
char rob_acce_file_str_neelsen_stick[] = "neelsen_stick";
char rob_acce_suffix_str_tue[] = "TUE";
char rob_acce_file_str_daigoroh_katana[] = "daigoroh_katana";
char rob_acce_suffix_str_katana[] = "KATANA";
char rob_acce_file_str_don_stick[] = "don_stick";
char rob_acce_file_str_pj_op[] = "pj_op";
char rob_acce_suffix_str_op[] = "OP";
char rob_acce_file_str_spade_card_ace01[] = "spade_card_ace01";
char rob_acce_suffix_str_card_ace01[] = "CARD_ACE01";
char rob_acce_file_str_spade_card_ace02[] = "spade_card_ace02";
char rob_acce_suffix_str_card_ace02[] = "CARD_ACE02";
char rob_acce_file_str_spade_card_ace03[] = "spade_card_ace03";
char rob_acce_suffix_str_card_ace03[] = "CARD_ACE03";
char rob_acce_file_str_spade_card_ace04[] = "spade_card_ace04";
char rob_acce_suffix_str_card_ace04[] = "CARD_ACE04";
char rob_acce_file_str_spade_card_joker01[] = "spade_card_joker01";
char rob_acce_suffix_str_card_joker01[] = "CARD_JOKER01";
char rob_acce_file_str_spade_card_joker02[] = "spade_card_joker02";
char rob_acce_suffix_str_card_joker02[] = "CARD_JOKER02";
char rob_acce_file_str_spade_card_joker03[] = "spade_card_joker03";
char rob_acce_suffix_str_card_joker03[] = "CARD_JOKER03";
char rob_acce_file_str_spade_card_joker04[] = "spade_card_joker04";
char rob_acce_suffix_str_card_joker04[] = "CARD_JOKER04";
char rob_acce_file_str_spade_ball01[] = "spade_ball01";
char rob_acce_suffix_str_ball01[] = "BALL01";
char rob_acce_file_str_spade_ball02[] = "spade_ball02";
char rob_acce_suffix_str_ball02[] = "BALL02";
char rob_acce_file_str_spade_ball03[] = "spade_ball03";
char rob_acce_suffix_str_ball03[] = "BALL03";
char rob_acce_file_str_spade_ball04[] = "spade_ball04";
char rob_acce_suffix_str_ball04[] = "BALL04";
char rob_acce_file_str_spade_ball05[] = "spade_ball05";
char rob_acce_suffix_str_ball05[] = "BALL05";
char rob_acce_file_str_spade_ball06[] = "spade_ball06";
char rob_acce_suffix_str_ball06[] = "BALL06";
char rob_acce_file_str_spade_ball07[] = "spade_ball07";
char rob_acce_suffix_str_ball07[] = "BALL07";
char rob_acce_file_str_spade_ball08[] = "spade_ball08";
char rob_acce_suffix_str_ball08[] = "BALL08";
PartEntry rob_acce_table[66] = { { 0x0, 0, rob_acce_file_str_gazelle_board, rob_acce_suffix_str_board }, { 0x1, 0, rob_acce_file_str_jody_board, rob_acce_suffix_str_board }, { 0x2, 0, rob_acce_file_str_stewart_board, rob_acce_suffix_str_board }, { 0x3, 0, rob_acce_file_str_baba_board, rob_acce_suffix_str_board }, { 0x4, 0, rob_acce_file_str_goroh_board, rob_acce_suffix_str_board }, { 0x5, 0, rob_acce_file_str_pico_board, rob_acce_suffix_str_board }, { 0x6, 0, rob_acce_file_str_falcon_board, rob_acce_suffix_str_board }, { 0x7, 0, rob_acce_file_str_octman_board, rob_acce_suffix_str_board }, { 0x8, 0, rob_acce_file_str_ead_board, rob_acce_suffix_str_board }, { 0x9, 0, rob_acce_file_str_james_board, rob_acce_suffix_str_board }, { 0xA, 0, rob_acce_file_str_billy_board, rob_acce_suffix_str_board }, { 0xB, 0, rob_acce_file_str_kate_board, rob_acce_suffix_str_board }, { 0xC, 0, rob_acce_file_str_zoda_board, rob_acce_suffix_str_board }, { 0xD, 0, rob_acce_file_str_jack_board, rob_acce_suffix_str_board }, { 0xE, 0, rob_acce_file_str_rex_board, rob_acce_suffix_str_board }, { 0xF, 0, rob_acce_file_str_gordon_board, rob_acce_suffix_str_board }, { 0x10, 0, rob_acce_file_str_guster_board, rob_acce_suffix_str_board }, { 0x11, 0, rob_acce_file_str_beastman_board, rob_acce_suffix_str_board }, { 0x12, 0, rob_acce_file_str_leon_board, rob_acce_suffix_str_board }, { 0x13, 0, rob_acce_file_str_arrow_board, rob_acce_suffix_str_board }, { 0x14, 0, rob_acce_file_str_mrs_board, rob_acce_suffix_str_board }, { 0x15, 0, rob_acce_file_str_shio_board, rob_acce_suffix_str_board }, { 0x16, 0, rob_acce_file_str_neelsen_board, rob_acce_suffix_str_board }, { 0x17, 0, rob_acce_file_str_michael_board, rob_acce_suffix_str_board }, { 0x18, 0, rob_acce_file_str_blood_board, rob_acce_suffix_str_board }, { 0x19, 0, rob_acce_file_str_tanaka_board, rob_acce_suffix_str_board }, { 0x1A, 0, rob_acce_file_str_draq_board, rob_acce_suffix_str_board }, { 0x1B, 0, rob_acce_file_str_roger_board, rob_acce_suffix_str_board }, { 0x1C, 0, rob_acce_file_str_clash_board, rob_acce_suffix_str_board }, { 0x1D, 0, rob_acce_file_str_shadow_board, rob_acce_suffix_str_board }, { 0x1E, 0, rob_acce_file_str_boss_board, rob_acce_suffix_str_board }, { 0x1F, 0, rob_acce_file_str_don_board, rob_acce_suffix_str_board }, { 0x20, 0, rob_acce_file_str_digiboy_board, rob_acce_suffix_str_board }, { 0x21, 0, rob_acce_file_str_dai_board, rob_acce_suffix_str_board }, { 0x22, 0, rob_acce_file_str_spade_board, rob_acce_suffix_str_board }, { 0x23, 0, rob_acce_file_str_daigoroh_board, rob_acce_suffix_str_board }, { 0x24, 0, rob_acce_file_str_prisia_board, rob_acce_suffix_str_board }, { 0x25, 0, rob_acce_file_str_lily_board, rob_acce_suffix_str_board }, { 0x26, 0, rob_acce_file_str_pj_board, rob_acce_suffix_str_board }, { 0x27, 0, rob_acce_file_str_qqq_board, rob_acce_suffix_str_board }, { 0x28, 0, rob_acce_file_str_sherlock_board, rob_acce_suffix_str_board }, { 0x29, 0, rob_acce_file_str_goma_board, rob_acce_suffix_str_board }, { 0x2A, 0, rob_acce_file_str_san_board, rob_acce_suffix_str_board }, { 0x2B, 0, rob_acce_file_str_gen_board, rob_acce_suffix_str_board }, { 0x19, 1, rob_acce_file_str_tanaka_meka, rob_acce_suffix_str_meka }, { 0x13, 1, rob_acce_file_str_arrow_owl, rob_acce_suffix_str_owl }, { 0x16, 1, rob_acce_file_str_neelsen_stick, rob_acce_suffix_str_tue }, { 0x23, 1, rob_acce_file_str_daigoroh_katana, rob_acce_suffix_str_katana }, { 0x1F, 1, rob_acce_file_str_don_stick, rob_acce_suffix_str_tue }, { 0x26, 1, rob_acce_file_str_pj_op, rob_acce_suffix_str_op }, { 0x22, 1, rob_acce_file_str_spade_card_ace01, rob_acce_suffix_str_card_ace01 }, { 0x22, 2, rob_acce_file_str_spade_card_ace02, rob_acce_suffix_str_card_ace02 }, { 0x22, 3, rob_acce_file_str_spade_card_ace03, rob_acce_suffix_str_card_ace03 }, { 0x22, 4, rob_acce_file_str_spade_card_ace04, rob_acce_suffix_str_card_ace04 }, { 0x22, 5, rob_acce_file_str_spade_card_joker01, rob_acce_suffix_str_card_joker01 }, { 0x22, 6, rob_acce_file_str_spade_card_joker02, rob_acce_suffix_str_card_joker02 }, { 0x22, 7, rob_acce_file_str_spade_card_joker03, rob_acce_suffix_str_card_joker03 }, { 0x22, 8, rob_acce_file_str_spade_card_joker04, rob_acce_suffix_str_card_joker04 }, { 0x22, 9, rob_acce_file_str_spade_ball01, rob_acce_suffix_str_ball01 }, { 0x22, 10, rob_acce_file_str_spade_ball02, rob_acce_suffix_str_ball02 }, { 0x22, 11, rob_acce_file_str_spade_ball03, rob_acce_suffix_str_ball03 }, { 0x22, 12, rob_acce_file_str_spade_ball04, rob_acce_suffix_str_ball04 }, { 0x22, 13, rob_acce_file_str_spade_ball05, rob_acce_suffix_str_ball05 }, { 0x22, 14, rob_acce_file_str_spade_ball06, rob_acce_suffix_str_ball06 }, { 0x22, 15, rob_acce_file_str_spade_ball07, rob_acce_suffix_str_ball07 }, { 0x22, 16, rob_acce_file_str_spade_ball08, rob_acce_suffix_str_ball08 } };
u32 rob_acce_table_num = 0x42;
u32 rob_board_rand_seed = 0xC7382A7E;
/* TU B .rodata 3E48: the lod and colour suffix tables */
static const char *const sTexLodSuffixes[5] = { rob_str_empty, rob_str_empty, rob_str_suffix_1000, rob_str_suffix_500, rob_str_suffix_100 };
static const char *const sModelLodSuffixes[5] = { rob_str_empty, rob_str_suffix_3000, rob_str_suffix_1000, rob_str_suffix_500, rob_str_suffix_100 };
static const char *const sColorSuffixes[4] = { rob_str_empty, rob_str_suffix_cv1, rob_str_suffix_cv2, rob_str_suffix_cv3 };

/* fzgx:begin rob_preload */
/* flag masks: the top two (or three, for special ids) bits select a lod */

#define FLAGS_HI2 (~0x3FFFFFFFu)

#define FLAGS_HI3 (~0x1FFFFFFFu)

static inline char *rob_get_acce_file_name(u32 id, u32 index) {
    u32 i;
    PartEntry *e = rob_acce_table;
    for (i = 0; i < rob_acce_table_num; i++) {
        if (id == e[i].chara_id && index == e[i].index) {
            return rob_acce_table[i].name;
        }
    }
    return NULL;
}

static inline int rob_has_hands_at_lod2(s32 id) {
    return id == 0x15 || id == 0x29 || id == 0x21 || id == 0x2a || id == 0x2b;
}

void rob_preload(s32 chara_id, u32 lod_mask, u32 color_mask) {
    char buf[64];

    char *name = rob_chara_file_names[chara_id];
    u32 hi;
    u32 i;
    int special;

    rob_preload_models(chara_id, lod_mask, color_mask);
    rob_preload_skeletons(chara_id, lod_mask);

    if (mode_current == 14 && lod_mask == 0x10000000) {
        sprintf(buf, "%s_win.mta", name);
        rob_preload_motion_file(buf);
    } else {
        sprintf(buf, "%s_test.mta", name);
        rob_preload_motion_file(buf);
        special = rob_has_hands_at_lod2(chara_id);
        if ((lod_mask & (special ? FLAGS_HI3 : FLAGS_HI2)) &&
            (rob_chara_part_masks[chara_id] & 0x40000000)) {
            sprintf(buf, "%s_hand.mta", name);
            rob_preload_motion_file(buf);
        }
        hi = lod_mask & FLAGS_HI2;
        if (hi && (rob_chara_part_masks[chara_id] & 0x20000000)) {
            sprintf(buf, "%s_face.mta", name);
            rob_preload_motion_file(buf);
        }
        if (hi && (rob_chara_part_masks[chara_id] & 0x10000000)) {
            sprintf(buf, "%s_lip.mta", name);
            rob_preload_motion_file(buf);
        }
        if (hi && (rob_chara_part_masks[chara_id] & 0x08000000)) {
            sprintf(buf, "%s_eye.mta", name);
            rob_preload_motion_file(buf);
        }
        if ((lod_mask & FLAGS_HI3) && (rob_chara_part_masks[chara_id] & 0x04000000)) {
            for (i = 0; i < 20; i++) {
                sprintf(buf, "%s.mta", rob_get_acce_file_name(chara_id, i));
                if (strcmp(buf, ".mta")) {
                    rob_preload_motion_file(buf);
                }
            }
        }
    }
    sprintf(buf, "%s_common.mal", name);
    rob_preload_motion_file(buf);
}
/* fzgx:end rob_preload */

/* fzgx:begin rob_set_color */
void rob_set_color(Rob *rob, u8 idx) {
    s32 i;

    if (rob != 0) {
        idx %= 4;
        /* MWCC intrinsic __rlwnm: no C form emits retail's rlwnm (measured; owner 2026-12-04). */
        if ((PPC_RLWNM(rob->color_mask, ((idx + 1) & 31), 31, 31) != 0)) {
            for (i = 0; i < 5; i++) {
                AvModelArchive *archive = rob->models[i];
                struct AvTextureList *texture_list = rob->textures[i][idx];
                if (archive != 0 && texture_list != 0) {
                    av_load_init_archive_textures(archive, texture_list);
                }
            }
            rob->color = idx;
        }
    }
}
#undef FLAGS_HI2
#undef FLAGS_HI3
/* fzgx:end rob_set_color */

/* fzgx:begin rob_init */
/* VIEWS */
/* The first archive slot in use, or -1. */
static inline s32 rob_get_first_arc(s32 *slots) {
    s32 value = -1;
    s32 i;

    for (i = 0; i < 5; i++) {
        if (slots[i] != -1) {
            value = slots[i];
            break;
        }
    }
    return value;
}

void rob_init(Rob *rob, s32 chara_id, u32 mask, u32 mask2) {
    char *name;
    s32 i;
    u32 face;
    u32 j;
    s32 handle;
    s32 k;
    char buf[0x40];
    s32 special;

    name = rob_chara_file_names[chara_id];
    rob->loaded = 1;
    handle = rob_get_first_arc(rob->archives);
    if (handle != -1) {
        archive_set_enabled(1);
        ArchiveSetCurrent(handle);
    } else {
        archive_set_enabled(0);
    }
    if (mask == 0) {
        mask = 0x80000000;
    }
    rob->motion_list = 0;
    rob->motion_list_file = 0;
    rob->cleared_24 = 0;
    rob->hand_motion = 0;
    rob->flags = 0;
    rob->character = chara_id;
    if (mask >> 31) {
        rob->lod = 0;
    } else if ((mask >> 30) & 1) {
        rob->lod = 1;
    } else if ((mask >> 29) & 1) {
        rob->lod = 2;
    } else if ((mask >> 28) & 1) {
        rob->lod = 3;
    } else if ((mask >> 27) & 1) {
        rob->lod = 4;
    } else {
        rob->lod = 0;
        mask = 0x80000000;
    }
    rob->lod_mask = mask;
    if (mask2 >> 31) {
        rob->color = 0;
    } else if ((mask2 >> 30) & 1) {
        rob->color = 1;
    } else if ((mask2 >> 29) & 1) {
        rob->color = 2;
    } else if ((mask2 >> 28) & 1) {
        rob->color = 3;
    } else {
        rob->color = 0;
        mask2 = 0x80000000;
    }
    rob->color_mask = mask2;
    rob->prev_lod = rob->lod;
    rob->rot_z = 0;
    rob->rot_x = 0;
    rob->rot_y = 0;
    {
        Vec3 zero = {0.0f, 0.0f, 0.0f};

        rob->pos = zero;
    }
    rob->height = 0.0f;
    rob->scale = 1.0f;
    for (k = 0; k < 5; k++) {
        if (k == 0) {
            rob->parts[k] = rob_hi_part_tables[chara_id];
            rob->part_count[k] = rob_hi_part_counts[chara_id];
        } else if (k == 1) {
            rob->parts[k] = rob_hi_part_tables[chara_id];
            rob->part_count[k] = rob_hi_part_counts[chara_id];
        } else if (k == 2) {
            rob->parts[k] = rob_1000_part_tables[chara_id];
            rob->part_count[k] = rob_1000_part_counts[chara_id];
        } else if (k == 3) {
            rob->parts[k] = rob_500_part_tables[chara_id];
            rob->part_count[k] = rob_500_part_counts[chara_id];
        } else if (k == 4) {
            rob->parts[k] = rob_100_part_tables[chara_id];
            rob->part_count[k] = rob_100_part_counts[chara_id];
        } else {
            rob->parts[k] = 0;
            rob->part_count[k] = 0;
        }
        rob->models[k] = 0;
        rob->textures[k][0] = 0;
        rob->textures[k][1] = 0;
        rob->textures[k][2] = 0;
        rob->textures[k][3] = 0;
    }
    rob_load_models(rob, mask, mask2);
    {
        RobSlot slot = {0};

        rob->slots[ROB_BODY] = slot;
    }
    {
        RobSlot slot = {0};

        rob->slots[ROB_HAND_R] = slot;
    }
    {
        RobSlot slot = {0};

        rob->slots[ROB_HAND_L] = slot;
    }
    {
        RobSlot slot = {0};

        rob->slots[ROB_FACE] = slot;
    }
    {
        RobSlot slot = {0};

        rob->slots[ROB_LIP] = slot;
    }
    {
        RobSlot slot = {0};

        rob->slots[ROB_EYE] = slot;
    }
    for (k = 0; k < 20; k++) {
        RobSlot slot = {0};

        rob->accessories[k] = slot;
    }
    rob_load_skeletons(rob);
    if (mode_current == 14 && mask == 0x10000000) {
        sprintf(buf, "%s_win.mta", name);
    } else {
        sprintf(buf, "%s_test.mta", name);
    }
    rob_load_motion_table(&rob->slots[ROB_BODY], buf);
    special = chara_id == 0x15 || chara_id == 0x29 || chara_id == 0x21 || chara_id == 0x2A || chara_id == 0x2B;
    if ((mask & (special ? (1U << 31) | (1U << 30) | (1U << 29) : (1U << 31) | (1U << 30))) && (rob_chara_part_masks[chara_id] & 0x40000000)) {
        sprintf(buf, "%s_hand.mta", name);
        rob_load_motion_table(&rob->slots[ROB_HAND_R], buf);
        rob->slots[ROB_HAND_L].motions = rob->slots[ROB_HAND_R].motions;
        if (rob->slots[ROB_HAND_L].skeleton != NULL && rob->slots[ROB_HAND_L].motions != NULL) {
            skl_set_motion_table(rob->slots[ROB_HAND_L].skeleton, rob->slots[ROB_HAND_L].motions);
        }
    }
    face = mask & ((1U << 31) | (1U << 30));
    if (face && (rob_chara_part_masks[chara_id] & 0x20000000)) {
        sprintf(buf, "%s_face.mta", name);
        rob_load_motion_table(&rob->slots[ROB_FACE], buf);
    }
    if (face && (rob_chara_part_masks[chara_id] & 0x10000000)) {
        sprintf(buf, "%s_lip.mta", name);
        rob_load_motion_table(&rob->slots[ROB_LIP], buf);
    }
    if (face && (rob_chara_part_masks[chara_id] & 0x08000000)) {
        sprintf(buf, "%s_eye.mta", name);
        rob_load_motion_table(&rob->slots[ROB_EYE], buf);
    }
    if ((mask & ((1U << 31) | (1U << 30) | (1U << 29))) && (rob_chara_part_masks[chara_id] & 0x04000000)) {
        for (j = 0; j < 20; j++) {
            if (rob->accessories[j].skeleton != NULL) {
                sprintf(buf, "%s.mta", rob_get_acce_file_name(rob->character, j));
                if (strcmp(buf, ".mta")) {
                    rob_load_motion_table(&rob->accessories[j], buf);
                }
            }
        }
    }
    sprintf(buf, "%s_common.mal", name);
    rob_load_motasglist(rob, buf);
    if (rob->slots[ROB_BODY].skeleton != NULL && rob->slots[ROB_BODY].motions != NULL) {
        rob_set_motion(rob, &rob->slots[ROB_BODY], 0);
    }
    if (rob->slots[ROB_HAND_R].skeleton != NULL && rob->slots[ROB_HAND_R].motions != NULL) {
        rob_set_motion_by_name(rob, &rob->slots[ROB_HAND_R], "TE_R");
    }
    if (rob->slots[ROB_HAND_L].skeleton != NULL && rob->slots[ROB_HAND_L].motions != NULL) {
        rob_set_motion_by_name(rob, &rob->slots[ROB_HAND_L], "TE_RM");
    }
    if (rob->slots[ROB_FACE].skeleton != NULL && rob->slots[ROB_FACE].motions != NULL) {
        rob_set_motion_by_name(rob, &rob->slots[ROB_FACE], rob_str_part_face);
    }
    if (rob->slots[ROB_LIP].skeleton != NULL && rob->slots[ROB_LIP].motions != NULL) {
        rob_set_motion_by_name(rob, &rob->slots[ROB_LIP], "LIP");
    }
    if (rob->slots[ROB_EYE].skeleton != NULL && rob->slots[ROB_EYE].motions != NULL) {
        rob_set_motion_by_name(rob, &rob->slots[ROB_EYE], "EYE");
    }
    for (i = 0; i < 20; i++) {
        if (rob->accessories[i].skeleton != NULL && rob->accessories[i].motions != NULL) {
            rob_set_motion_by_name(rob, &rob->accessories[i], "ACCE");
        }
    }
    accessory_create_for_rob(rob);
    mem_util_set(&rob->speech, 0, sizeof(RobSpeech));
    rob->blink_wait = 0;
    rob->texture_scroll[0] = 0;
    rob->texture_scroll[1] = 0;
    rob->winner = 0;
    if (handle != -1) {
        archive_set_enabled(0);
    }
}
/* fzgx:end rob_init */

/* fzgx:begin rob_load */
void rob_load(Rob *rob, s32 chara_id, u32 lod_mask, u32 color_mask) {
    char buf[0x40];
    s32 i;
    s32 j;
    u32 size;
    char *name;
    u8 *src;
    u8 *dst;
    u32 orig;
    u32 total;

    name = rob_chara_file_names[chara_id];
    if (lod_mask == 0) {
        lod_mask = 0x80000000;
    }
    if (color_mask == 0) {
        color_mask = 0x80000000;
    }
    rob->archives[0] = -1;
    rob->archives[1] = -1;
    rob->archives[2] = -1;
    rob->archives[3] = -1;
    rob->archives[4] = -1;

    for (i = 0; i < 5; i++) {
        /* MWCC intrinsic __rlwnm: no C form emits retail's rlwnm (measured; owner 2026-12-04). */
        if (!PPC_RLWNM(lod_mask, (i + 1) & 0x1F, 31, 31)) {
            continue;
        }
        if (chara_id == 0x2C || i == 4) {
            continue;
        }
        strcpy(buf, "/chara/arc/");
        strcat(buf, name);
        strcat(buf, "_sel");
        switch (i) {
        case 1:
            strcat(buf, rob_str_suffix_3000);
            break;
        case 2:
            strcat(buf, rob_str_suffix_1000);
            break;
        case 3:
            strcat(buf, rob_str_suffix_500);
            break;
        case 4:
            strcat(buf, rob_str_suffix_100);
            break;
        }
        strcat(buf, ".arc.lz");
        rob->archives[i] = archive_load(buf);
        if (rob->archives[i] == -1) {
            continue;
        }
        if (color_mask == 0x80000000 || color_mask == 0x40000000 || color_mask == 0x20000000 || color_mask == 0x10000000) {
            archive_set_enabled(1);
            ArchiveSetCurrent(rob->archives[i]);
            archive_change_dir("chara");
            total = OSGetAllocCellSize(archive_get_data(rob->archives[i]));
            orig = total;
            sprintf(buf, "%s%s%s.tpl", name, sTexLodSuffixes[i], sColorSuffixes[0]);
            dst = archive_open_start_addr(buf);
            for (j = 0; j < 4; j++) {
                sprintf(buf, "%s%s%s.tpl", name, sTexLodSuffixes[i], sColorSuffixes[j]);
                src = archive_open_start_addr(buf);
                size = archive_get_file_size(buf);
                /* MWCC intrinsic __rlwnm: no C form emits retail's rlwnm (measured; owner 2026-12-04). */
                if (!PPC_RLWNM(color_mask, (j + 1) & 0x1F, 31, 31)) {
                    total -= size;
                } else {
                    if (dst != src) {
                        mem_util_copy(dst, src, size);
                        DCFlushRange(dst, size);
                    }
                    dst += size;
                }
            }
            if (orig != total) {
                OSResizeAlloc(archive_get_data(rob->archives[i]), total);
            }
            archive_change_dir("..");
            archive_set_enabled(0);
        }
    }
    rob_init(rob, chara_id, lod_mask, color_mask);
}
/* fzgx:end rob_load */

/* fzgx:begin rob_load_without_arc */
void rob_load_without_arc(Rob *rob, s32 idx, u32 mask, u32 color_mask) {
    rob->archives[0] = -1;
    rob->archives[1] = -1;
    rob->archives[2] = -1;
    rob->archives[3] = -1;
    rob->archives[4] = -1;
    rob_init(rob, idx, mask, color_mask);
}
/* fzgx:end rob_load_without_arc */

/* fzgx:begin rob_free */
static inline void rob_free_arc(s32 *slot) {
    if (*slot != -1) {
        ArchiveFreeARC(*slot);
        *slot = -1;
    }
}

/* Frees everything the rob holds.
 * REVIEW NOTE: the two helpers above are inferred. Retail inlines this function in rob_test_exec and rob_test_exec_list_play and also
 * keeps it on its own. MWCC does both unasked only if the function is small before its own inlines are expanded; with
 * the two loop bodies as helpers it is, and all three match. F-Zero AX (disc GFZJ8P Rev C, main.dol, 800a2a4c) has the
 * same two loops and calls the function from its counterparts of both callers. */
void rob_free(Rob *rob) {
    s32 value;
    s32 k;

    if (rob->loaded != 0) {
        value = rob_get_first_arc(rob->archives);
        if (value != -1) {
            archive_set_enabled(1);
            ArchiveSetCurrent(value);
        } else {
            archive_set_enabled(0);
        }
        rob_stop_talk(rob);
        accessory_destroy_for_rob(rob);
        rob_free_models(rob);
        rob_free_skeletons(rob);
        rob_free_motions(rob);
        GXInvalidateTexAll();
        for (k = 0; k < 5; k++) {
            rob_free_arc(&rob->archives[k]);
        }
        if (value != -1) {
            archive_set_enabled(0);
        }
        rob->loaded = 0;
    }
}
/* fzgx:end rob_free */

/* fzgx:begin rob_free_motions */
void rob_free_motions(Rob *rob) {
    u32 i;

    rob_free_motion_table(&rob->slots[ROB_BODY]);
    rob_free_motion_table(&rob->slots[ROB_HAND_R]);
    rob_free_motion_table(&rob->slots[ROB_FACE]);
    rob_free_motion_table(&rob->slots[ROB_LIP]);
    rob_free_motion_table(&rob->slots[ROB_EYE]);
    for (i = 0; i < ROB_ACCESSORY_COUNT; i++) {
        rob_free_motion_table(&rob->accessories[i]);
    }
    rob_free_motasglist(rob);
}
/* fzgx:end rob_free_motions */

/* fzgx:begin RobExec */
/* Static helper. MWCC inlines it into RobExec. The retail link removed its out-of-line copy (strip_allow.txt). */
static void rob_blend_lip(Rob *rob) {
    f32 saved = rob->slots[ROB_LIP].skeleton->blend_frame;

    rob->slots[ROB_LIP].skeleton->blend_frame = 100.0f * (1.0f - rob->speech.blend);
    skl_update(rob->slots[ROB_LIP].skeleton);
    rob->slots[ROB_LIP].skeleton->blend_frame = 1.0f + saved;
}

/* Static helper. MWCC inlines it into RobExec. The retail link removed its out-of-line copy (strip_allow.txt). */
static void rob_set_blink_wait(Rob *rob) {
    rob->blink_wait = (s32)(180.0f * (rand15() / 32767.0f));
}

static inline void rob_update_part(Rob *rob, RobSlot *slot, u32 index) {
    MotaPose result;

    if (slot->own_motion != 0) {
        skl_update(slot->skeleton);
        {
            MotaPose init = {0xFFFF, 0xFFFF, -1.0f, 0xFFFF, 0xFFFF};

            slot->key = init;
        }
        return;
    }
    motasglist_interp_keys(rob->motion_list, index, &result);
    if (slot->key.next_motion != result.next_motion || slot->key.flags != result.flags || slot->key.value != result.value) {
        rob_set_motion(rob, slot, result.next_motion != 0 ? (u16)(result.next_motion - 1) : 0);
        slot->key = result;
    }
    if (slot->key.flags & 2) {
        skl_update(slot->skeleton);
    } else {
        skl_update_lerp_frames(slot->skeleton, 0, 100, result.value);
    }
}

void RobExec(void *context) {
    Rob *rob = context;
    u8 match[20];
    Vec3 vec;
    u32 i;
    Skeleton *object;

    if (rob == NULL) {
        return;
    }
    if (rob->flags & (1U << 31)) {
        return;
    }
    if (rob->slots[ROB_BODY].skeleton->motion.flags & 4) {
        rob_apply_root_motion(rob);
    }
    for (i = 0; i < 20; i++) {
        if (rob->accessories[i].skeleton != NULL && rob->accessories[i].motions != NULL
            && ((char *)strstr(strtable_get(&rob->accessories[i].motions->names, rob->accessories[i].motion),
                           strtable_get(&rob->slots[ROB_BODY].motions->names, rob->slots[ROB_BODY].motion))) != NULL) {
            match[i] = 1;
        } else {
            match[i] = 0;
        }
    }
    for (i = 0; i < 20; i++) {
        if (match[i] && rob->accessories[i].skeleton != NULL && rob->accessories[i].motions != NULL) {
            rob->accessories[i].skeleton->motion.frame = rob->slots[ROB_BODY].skeleton->motion.frame;
        }
    }
    if (rob->slots[ROB_BODY].skeleton != NULL && rob->slots[ROB_BODY].motions != NULL) {
        motasglist_update(rob->motion_list);
        if (rob->flags & 0x10000000) {
            object = rob->motion_list->skeleton;
            mathutil_mtxA_push();
            mathutil_mtxA_from_identity();
            mathutil_mtxA_translate_xyz(rob->pos.x, rob->pos.y + rob->height, rob->pos.z);
            mathutil_mtxA_rotate_z(rob->rot_z);
            mathutil_mtxA_rotate_y(rob->rot_y);
            mathutil_mtxA_rotate_x(rob->rot_x);
            mathutil_mtxA_scale_uniform(rob->scale);
            mathutil_mtxA_rigid_inv_tf_point(&rob->look_at, &vec);
            skl_aim_joint_at(object, 5, &vec);
            mathutil_mtxA_pop();
        }
    }
    if (rob->slots[ROB_HAND_R].skeleton != NULL && rob->slots[ROB_HAND_R].motions != NULL) {
        rob_update_part(rob, &rob->slots[ROB_HAND_R], 1);
    }
    if (rob->slots[ROB_HAND_L].skeleton != NULL && rob->slots[ROB_HAND_L].motions != NULL) {
        rob_update_part(rob, &rob->slots[ROB_HAND_L], 0);
    }
    if (rob->slots[ROB_FACE].skeleton != NULL && rob->slots[ROB_FACE].motions != NULL) {
        if (strcmp(strtable_get(&rob->slots[ROB_FACE].motions->names, rob->slots[ROB_FACE].motion), "FACE_LAUGH") == 0) {
            Skeleton *skeleton = rob->slots[ROB_FACE].skeleton;

            if (skeleton->motion.frame >= skeleton->motion.length - 1.0f) {
                skeleton->motion.frame = skeleton->motion.length - 1.0f;
            }
        }
        rob_update_part(rob, &rob->slots[ROB_FACE], 2);
    }
    for (i = 0; i < 20; i++) {
        if (match[i] && rob->accessories[i].skeleton != NULL && rob->accessories[i].motions != NULL) {
            skl_update(rob->accessories[i].skeleton);
        }
    }
    if (rob->speech.active != 0
        && (rob->slots[ROB_LIP].skeleton == NULL || rob->slots[ROB_LIP].motions == NULL
            || (rob->speech.active != 0 && rob->speech.index >= rob->speech.frame_count - 1))) {
        rob_stop_talk(rob);
    }
    if (rob->speech.active != 0) {
        rob_update_talk(rob);
    }
    if (rob->slots[ROB_LIP].skeleton != NULL && rob->slots[ROB_LIP].motions != NULL) {
        if (rob->speech.active != 0) {
            if (rob->speech.blend > 0.0f) {
                rob_blend_lip(rob);
            } else {
                rob->slots[ROB_LIP].skeleton->blend_frame = rob->slots[ROB_LIP].skeleton->blend_length;
                skl_update(rob->slots[ROB_LIP].skeleton);
            }
        } else {
            rob_update_part(rob, &rob->slots[ROB_LIP], 3);
        }
    }
    if (rob->slots[ROB_EYE].skeleton != NULL && rob->slots[ROB_EYE].motions != NULL) {
        if (rob->blink_wait != 0) {
            rob->blink_wait--;
        } else {
            if (rob->speech.active != 0 || mode_current == 1) {
                skl_update(rob->slots[ROB_EYE].skeleton);
            } else {
                skl_update_lerp_frames(rob->slots[ROB_EYE].skeleton, rob->slots[ROB_EYE].skeleton->motion.start, rob->slots[ROB_EYE].skeleton->motion.end, 0.0f);
            }
            if (rob->slots[ROB_EYE].skeleton->motion.flags & 4) {
                rob_set_blink_wait(rob);
            }
        }
    }
    if (!(rob->flags & 0x20000000)) {
        accessory_update_for_rob(rob);
    }
    rob->prev_lod = rob->lod;
}
/* fzgx:end RobExec */

/* fzgx:begin rob_test_print_part */
void rob_test_print_part(Rob *rob, RobSlot *slot, s32 is_selected) {
    char *name;
    char *fmt;
    s32 i;

    if (slot->skeleton == NULL || slot->motions == NULL) {
        return;
    }
    if (slot == &rob->slots[ROB_BODY]) {
        name = "body ";
    } else if (slot == &rob->slots[ROB_HAND_R]) {
        name = "handr";
    } else if (slot == &rob->slots[ROB_HAND_L]) {
        name = "handl";
    } else if (slot == &rob->slots[ROB_FACE]) {
        name = "face ";
    } else if (slot == &rob->slots[ROB_LIP]) {
        name = "lip  ";
    } else if (slot == &rob->slots[ROB_EYE]) {
        name = "eye  ";
    } else {
        for (i = 0; i < 20; i++) {
            if (slot == &rob->accessories[i]) {
                name = "acce ";
                break;
            }
        }
    }
    if (is_selected) {
        fmt = ">";
    } else {
        fmt = " ";
    }
    debug_text_printf(fmt);
    debug_text_set_color(0x33);
    debug_text_printf("%s", name);
    debug_text_set_color(0xFF);
    debug_text_printf(":[%03d]", slot->motion);
    debug_text_set_color(0xF3);
    debug_text_printf("[%5.1f/%5.1f]", slot->skeleton->motion.frame, slot->skeleton->motion.length);
    debug_text_set_color(0xFF);
    debug_text_printf("%s \n", strtable_get(&slot->motions->names, slot->motion));
}
/* fzgx:end rob_test_print_part */

/* fzgx:begin rob_test_is_viewing */
u32 rob_test_is_viewing(void) {
    return rob_test_is_view_on;
}
/* fzgx:end rob_test_is_viewing */

/* fzgx:begin rob_test_init */
RobMotionQueue *rob_test_motion_list = &rob_test_motion_list_data;
s32 rob_test_is_part_info_on = 1;
void rob_test_init(void) {
    rob_test_is_first_exec = 1;
    rob_test_is_view_on = 0;
    rob_test_is_list_play = 0;
    rob_test_cursor = 0;
    rob_test_chara_id = 0;
    rob_test_lod = 0;
    rob_test_color = 0;
    rob_test_is_part_info_on = 1;
    rob_test_is_bg_gray = 0;
    rob_test_talk_index = 0;
    rob_test_clear_motion_list(rob_test_motion_list);
}
/* fzgx:end rob_test_init */

/* fzgx:begin rob_test_exec */
static inline int rob_test_step_part_motion(Rob *rob, RobSlot *slot, s32 step) {
    s32 count;
    s32 id;

    count = (u16)slot->motions->names.count;
    id = slot->motion + step;
    id = (id + count) % count;
    if (slot->motion != id) {
        rob_set_motion(rob, slot, id & 0xFFFF);
        return 1;
    }
    return 0;
}

void rob_test_exec(Rob *rob) {
    MotaPose first_channel_keys;
    s32 step;
    s32 id148;
    s32 id168;
    u32 i;
    MotaPose other_channel_keys;
    char buf[0x40];
    RobSlot *slot;
    u16 ids[20];
    s32 id188;
    s32 lines;
    RobTestCamera *cam;
    s32 cur;
    s32 dir;
    s32 part3_motion_id;
    s32 part5_motion_id;
    s32 part4_motion_id;
    s32 same;

    cam = free_camera_get();
    if (rob_test_is_view_on != 0 && rob_test_is_list_play != 0) {
        rob_test_exec_list_play(rob);
        return;
    }
    if (rob_test_is_first_exec != 0) {
        rob_test_is_first_exec = 0;
    }
    lines = 6;
    if (rob_test_is_part_info_on != 0) {
        lines = 0x22;
    }
    if (rob->slots[ROB_LIP].skeleton != NULL && rob->slots[ROB_LIP].motions != NULL && ((pad_buttons[0].pressed.buttons >> 10) & 1)) {
        strcpy(buf, rob_str_empty);
        if (rob->character != 0x2C) {
            sprintf(buf, "%s_%d", rob_chara_file_names[rob_test_chara_id % 45], rob_test_talk_index % 16 + 1);
        } else {
            strcpy(buf, rob_test_interviewer_talk_names[rob_test_talk_index]);
        }
        rob_start_talk(rob, buf);
    }
    if (rob_test_is_view_on != 0 && PAD_BIT(pad_any_buttons.pressed.buttons, 9)) {
        rob_test_cursor = 0;
        rob_test_is_view_on = 0;
    }
    if (rob_test_is_view_on == 0 && PAD_BIT(pad_any_buttons.pressed.buttons, 8)) {
        rob_test_cursor = 0;
        rob_test_is_view_on = 1;
    }
    if (rob_test_is_view_on == 0) {
        dir = 0;
    } else if (PAD_BIT(pad_any_buttons.repeat.buttons, 3)) {
        dir = -1;
    } else if (PAD_BIT(pad_any_buttons.repeat.buttons, 2)) {
        dir = 1;
    } else {
        dir = 0;
    }
    while (dir != 0) {
        rob_test_cursor = (rob_test_cursor + dir + lines) % lines;
        switch (rob_test_cursor) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
            dir = 0;
            break;
        case 7:
            if (rob->slots[ROB_HAND_R].skeleton != NULL && rob->slots[ROB_HAND_R].motions != NULL) {
                dir = 0;
            }
            break;
        case 8:
            if (rob->slots[ROB_HAND_L].skeleton != NULL && rob->slots[ROB_HAND_L].motions != NULL) {
                dir = 0;
            }
            break;
        case 9:
            if (rob->slots[ROB_FACE].skeleton != NULL && rob->slots[ROB_FACE].motions != NULL) {
                dir = 0;
            }
            break;
        case 10:
            if (rob->slots[ROB_EYE].skeleton != NULL && rob->slots[ROB_EYE].motions != NULL) {
                dir = 0;
            }
            break;
        case 11:
        case 12:
        case 13:
            if (rob->slots[ROB_LIP].skeleton != NULL && rob->slots[ROB_LIP].motions != NULL) {
                dir = 0;
            }
            break;
        default:
            slot = &rob->accessories[rob_test_cursor - 14];
            if (slot->skeleton != NULL && slot->motions != NULL) {
                dir = 0;
            }
            break;
        }
    }
    step = 0;
    if (rob_test_is_view_on) {
        if (PAD_BIT(pad_any_buttons.repeat.buttons, 1)) {
            step = 1;
        } else if (PAD_BIT(pad_any_buttons.repeat.buttons, 0)) {
            step = -1;
        }
    } else {
        if (PAD_BIT(pad_any_buttons.repeat.buttons, 2)) {
            step = 1;
        } else if (PAD_BIT(pad_any_buttons.repeat.buttons, 3)) {
            step = -1;
        }
        if (PAD_BIT(pad_any_buttons.repeat.buttons, 1) || PAD_BIT(pad_any_buttons.repeat.buttons, 0)) {
            rob_test_is_list_play ^= 1;
        }
    }
    if (step != 0) {
        switch (rob_test_cursor) {
        case 0:
            rob_test_chara_id = (rob_test_chara_id + step + 45) % 45;
            break;
        case 1:
            rob_test_lod = (rob_test_lod + step + 5) % 5;
            break;
        case 2:
            rob_test_color = (rob_test_color + step + 4) % 4;
            break;
        case 3:
            rob_test_is_part_info_on = (rob_test_is_part_info_on + 1) % 2;
            break;
        case 4:
            rob_test_is_bg_gray = (rob_test_is_bg_gray + 1) % 2;
            break;
        case 5:
            cam->fov += step;
            if (cam->fov > 55.0f) {
                cam->fov = 55.0f;
            }
            if (cam->fov < 30.0f) {
                cam->fov = 30.0f;
            }
            break;
        case 6:
            {
                s32 count = (u16)rob->slots[ROB_BODY].motions->names.count;
                s32 id;

                slot = &rob->slots[ROB_BODY];
                id = slot->motion + step;
                id = (id + count) % count;
                if (slot->motion != id) {
                    rob_set_motion(rob, slot, id & 0xFFFF);
                }
            }
            break;
        case 7:
            slot = &rob->slots[ROB_HAND_R];
            if (slot->skeleton != NULL && slot->motions != NULL && rob_test_step_part_motion(rob, slot, step)) {
                slot->own_motion = 1;
            }
            break;
        case 8:
            slot = &rob->slots[ROB_HAND_L];
            if (slot->skeleton != NULL && slot->motions != NULL && rob_test_step_part_motion(rob, slot, step)) {
                slot->own_motion = 1;
            }
            break;
        case 9:
            slot = &rob->slots[ROB_FACE];
            if (slot->skeleton != NULL && slot->motions != NULL && rob_test_step_part_motion(rob, slot, step)) {
                slot->own_motion = 1;
            }
            break;
        case 10:
            slot = &rob->slots[ROB_EYE];
            if (slot->skeleton != NULL && slot->motions != NULL && rob_test_step_part_motion(rob, slot, step)) {
                slot->own_motion = 1;
            }
            break;
        case 11:
            slot = &rob->slots[ROB_LIP];
            if (slot->skeleton != NULL && slot->motions != NULL && rob_test_step_part_motion(rob, slot, step)) {
                slot->own_motion = 1;
            }
            break;
        case 12:
            if (rob->character == 0x2C) {
                rob_test_talk_index = (rob_test_talk_index + step + 45) % 45;
            } else {
                rob_test_talk_index = (rob_test_talk_index + step + 16) % 16;
            }
            break;
        case 13:
            rob_talk_volume_max = (((rob_talk_volume_max + step) < (1.0f)) ? (1.0f) : (((rob_talk_volume_max + step) > (100.0f)) ? (100.0f) : (rob_talk_volume_max + step)));
            break;
        default:
            slot = &rob->accessories[rob_test_cursor - 14];
            if (slot->skeleton != NULL && slot->motions != NULL && rob_test_step_part_motion(rob, slot, step)) {
                slot->own_motion = 1;
            }
            break;
        }
    }
    if (rob_test_is_view_on == 0) {
        debug_text_set_pos_in_cells(1, 4);
        debug_text_set_color(0xF3);
        debug_text_printf(">[%2d]%s \n", rob_test_chara_id, rob_test_chara_names[rob_test_chara_id]);
        debug_text_set_color(0xFF);
        for (i = 1; i < 20; i++) {
            debug_text_set_pos_in_cells(1, (s16)(i + 4));
            debug_text_printf(" [%2d]%s \n", (rob_test_chara_id + i) % 45, rob_test_chara_names[(rob_test_chara_id + i) % 45]);
        }
        debug_text_set_pos_in_cells(0xF, 4);
        debug_text_set_color(0xF3);
        if (rob_test_is_list_play != 0) {
            debug_text_printf("-> List Play   (LR button)");
        } else {
            debug_text_printf("-> Normal Play (LR button)");
        }
        debug_text_set_color(0xFF);
        return;
    }
    cur = rob_test_chara_id;
    rob_test_needs_gray_clear = rob_test_is_bg_gray != 0;
    if (cur != rob->character) {
        same = cur == rob->character;
        part4_motion_id = 0;
        part5_motion_id = 0;
        part3_motion_id = 0;
        id188 = 0;
        id168 = 0;
        id148 = 0;
        for (i = 0; i < 20; i++) {
            ids[i] = 0;
        }
        if (same) {
            if (rob->slots[ROB_BODY].skeleton != NULL && rob->slots[ROB_BODY].motions != NULL) {
                id148 = rob->slots[ROB_BODY].motion;
            }
            if (rob->slots[ROB_HAND_R].skeleton != NULL && rob->slots[ROB_HAND_R].motions != NULL) {
                id168 = rob->slots[ROB_HAND_R].motion;
            }
            if (rob->slots[ROB_HAND_L].skeleton != NULL && rob->slots[ROB_HAND_L].motions != NULL) {
                id188 = rob->slots[ROB_HAND_L].motion;
            }
            if (rob->slots[ROB_FACE].skeleton != NULL && rob->slots[ROB_FACE].motions != NULL) {
                part3_motion_id = rob->slots[ROB_FACE].motion;
            }
            if (rob->slots[ROB_LIP].skeleton != NULL && rob->slots[ROB_LIP].motions != NULL) {
                part4_motion_id = rob->slots[ROB_LIP].motion;
            }
            if (rob->slots[ROB_EYE].skeleton != NULL && rob->slots[ROB_EYE].motions != NULL) {
                part5_motion_id = rob->slots[ROB_EYE].motion;
            }
            for (i = 0; i < 20; i++) {
                if (rob->accessories[i].skeleton != NULL && rob->accessories[i].motions != NULL) {
                    ids[i] = rob->accessories[i].motion;
                }
            }
        }
        rob_free(rob);
        rob_load(rob, rob_test_chara_id, 0xF8000000, 0xF0000000);
        if (same) {
            if (rob->slots[ROB_BODY].skeleton != NULL && rob->slots[ROB_BODY].motions != NULL) {
                rob_set_motion(rob, &rob->slots[ROB_BODY], id148);
            }
            if (rob->slots[ROB_HAND_R].skeleton != NULL && rob->slots[ROB_HAND_R].motions != NULL) {
                rob_set_motion(rob, &rob->slots[ROB_HAND_R], id168);
            }
            if (rob->slots[ROB_HAND_L].skeleton != NULL && rob->slots[ROB_HAND_L].motions != NULL) {
                rob_set_motion(rob, &rob->slots[ROB_HAND_L], id188);
            }
            if (rob->slots[ROB_FACE].skeleton != NULL && rob->slots[ROB_FACE].motions != NULL) {
                rob_set_motion(rob, &rob->slots[ROB_FACE], part3_motion_id);
            }
            if (rob->slots[ROB_LIP].skeleton != NULL && rob->slots[ROB_LIP].motions != NULL) {
                rob_set_motion(rob, &rob->slots[ROB_LIP], part4_motion_id);
            }
            if (rob->slots[ROB_EYE].skeleton != NULL && rob->slots[ROB_EYE].motions != NULL) {
                rob_set_motion(rob, &rob->slots[ROB_EYE], part5_motion_id);
            }
            for (i = 0; i < 20; i++) {
                if (rob->accessories[i].skeleton != NULL && rob->accessories[i].motions != NULL) {
                    rob_set_motion(rob, &rob->accessories[i], ids[i]);
                }
            }
        }
    }
    if (rob_test_lod != rob->lod) {
        rob->lod = rob_test_lod;
    }
    if (rob_test_color != rob->color) {
        rob_set_color(rob, rob_test_color);
    }
    motasglist_interp_keys(rob->motion_list, 0, &first_channel_keys);
    motasglist_interp_keys(rob->motion_list, 1, &other_channel_keys);
    motasglist_interp_keys(rob->motion_list, 2, &other_channel_keys);
    motasglist_interp_keys(rob->motion_list, 3, &other_channel_keys);
    motasglist_interp_keys(rob->motion_list, 4, &other_channel_keys);
    motasglist_interp_keys(rob->motion_list, 5, &other_channel_keys);
    debug_text_set_pos_in_cells(1, 3);
    debug_text_printf(rob_test_cursor == 0 ? ">" : " ");
    debug_text_set_color(0xC3);
    debug_text_printf("[%s] \n", rob_test_chara_names[rob_test_chara_id]);
    debug_text_set_color(0xFF);
    debug_text_printf(rob_test_cursor == 1 ? ">" : " ");
    debug_text_printf("[%s] \n",
               rob_test_lod == 0 ? "HI"
               : rob_test_lod == 1 ? "3000"
               : rob_test_lod == 2 ? "1000"
               : rob_test_lod == 3 ? "500"
                                  : "100");
    debug_text_printf(rob_test_cursor == 2 ? ">" : " ");
    debug_text_printf("chara_col : [%d]\n", rob_test_color);
    debug_text_printf(rob_test_cursor == 3 ? ">" : " ");
    debug_text_printf("char_disp : [%s]\n", rob_test_is_part_info_on == 0 ? "ON" : "OFF");
    debug_text_printf(rob_test_cursor == 4 ? ">" : " ");
    debug_text_printf("bg_color  : [%s]\n", rob_test_is_bg_gray != 0 ? "GRAY" : "BLACK");
    debug_text_printf(rob_test_cursor == 5 ? ">" : " ");
    debug_text_printf("perspect  : [%4.1f]\n", cam->fov);
    if (rob_test_is_part_info_on != 0) {
        rob_test_print_part(rob, &rob->slots[ROB_BODY], rob_test_cursor == 6);
        rob_test_print_part(rob, &rob->slots[ROB_HAND_R], rob_test_cursor == 7);
        rob_test_print_part(rob, &rob->slots[ROB_HAND_L], rob_test_cursor == 8);
        rob_test_print_part(rob, &rob->slots[ROB_FACE], rob_test_cursor == 9);
        rob_test_print_part(rob, &rob->slots[ROB_EYE], rob_test_cursor == 10);
        rob_test_print_part(rob, &rob->slots[ROB_LIP], rob_test_cursor == 11);
        if (rob->slots[ROB_LIP].skeleton != NULL && rob->slots[ROB_LIP].motions != NULL) {
            debug_text_printf(rob_test_cursor == 12 ? ">" : " ");
            if (rob->character == 0x2C) {
                debug_text_printf("[%s] \n", rob_test_interviewer_talk_names[rob_test_talk_index]);
            } else {
                debug_text_printf("[%s_%d] \n", rob_chara_file_names[rob_test_chara_id], rob_test_talk_index % 16 + 1);
            }
            debug_text_printf(rob_test_cursor == 13 ? ">" : " ");
            debug_text_printf("VOL : %4.2f \n", rob_talk_volume_max);
        }
        for (i = 0; i < 20; i++) {
            if (rob->accessories[i].skeleton != NULL && rob->accessories[i].motions != NULL) {
                rob_test_print_part(rob, &rob->accessories[i], rob_test_cursor == i + 14);
            }
        }
    }
    RobExec(rob);
    rob->pos.x = 0.0f;
    rob->pos.y = 0.0f;
    rob->pos.z = 0.0f;
    if (PAD_BIT(pad_any_buttons.held.buttons, 11)) {
        rob_test_focus_camera(rob);
    }
}
/* fzgx:end rob_test_exec */

/* fzgx:begin rob_test_exec_list_play */
void rob_test_exec_list_play(Rob *rob) {
    char buf[0x40];
    u16 ids[20];
    MotaPose motion0;
    MotaPose motion;
    RobTestCamera *cam;
    s32 count;
    s32 move;
    s32 step;
    u32 i;
    u32 id148;
    u32 id168;
    u32 id188;
    u32 part3_motion_id;
    u32 part5_motion_id;
    u32 part4_motion_id;
    s32 scratch_flag;
    u16 max;
    s32 total;

    cam = free_camera_get();
    if (rob_test_is_first_exec != 0) {
        rob_test_is_first_exec = 0;
    }
    if (rob_test_is_part_info_on != 0) {
        count = rob_test_motion_list->count * 2 + 7;
    } else {
        count = 6;
    }

    if (rob->slots[ROB_LIP].skeleton != NULL && rob->slots[ROB_LIP].motions != NULL && ((pad_buttons[0].pressed.buttons >> 10) & 1)) {
        strcpy(buf, rob_str_empty);
        if (rob->character != 0x2C) {
            sprintf(buf, "%s_%d", rob_chara_file_names[rob_test_chara_id % 45],
                    rob_test_talk_index % 16 + 1);
        } else {
            strcpy(buf, rob_test_interviewer_talk_names[rob_test_talk_index]);
        }
        rob_start_talk(rob, buf);
    }

    if (rob_test_is_view_on != 0 && PAD_BIT(pad_any_buttons.pressed.buttons, 9) && rob_test_motion_list->count == 0) {
        rob_test_cursor = 0;
        rob_test_is_view_on = 0;
    } else if (rob_test_is_view_on != 0 && PAD_BIT(pad_any_buttons.pressed.buttons, 9) && rob_test_motion_list->count != 0) {
        rob_test_motion_list->motions[rob_test_motion_list->count - 1] = 0;
        rob_test_motion_list->blend[rob_test_motion_list->count - 1] = 0.0f;
        rob_test_motion_list->length[rob_test_motion_list->count - 1] = 0.0f;
        rob_test_motion_list->count--;
    }
    if (rob_test_is_view_on == 0 && PAD_BIT(pad_any_buttons.pressed.buttons, 8)) {
        rob_test_cursor = 0;
        rob_test_is_view_on = 1;
    }

    if (rob_test_is_view_on == 0) {
        move = 0;
    } else if (PAD_BIT(pad_any_buttons.repeat.buttons, 3)) {
        move = -1;
    } else if (PAD_BIT(pad_any_buttons.repeat.buttons, 2)) {
        move = 1;
    } else {
        move = 0;
    }
    rob_test_cursor = (rob_test_cursor + move + count) % count;

    step = 0;
    if (rob_test_is_view_on != 0) {
        if (PAD_BIT(pad_any_buttons.repeat.buttons, 1)) {
            step = 1;
        } else if (PAD_BIT(pad_any_buttons.repeat.buttons, 0)) {
            step = -1;
        }
    } else {
        if (PAD_BIT(pad_any_buttons.repeat.buttons, 2)) {
            step = 1;
        } else if (PAD_BIT(pad_any_buttons.repeat.buttons, 3)) {
            step = -1;
        }
    }

    if (step != 0) {
        switch (rob_test_cursor) {
        case 0:
            rob_test_chara_id = (rob_test_chara_id + step + 45) % 45;
            rob_test_clear_motion_list(rob_test_motion_list);
            break;
        case 1:
            rob_test_lod = (rob_test_lod + step + 5) % 5;
            break;
        case 2:
            rob_test_color = (rob_test_color + step + 4) % 4;
            break;
        case 3:
            rob_test_is_part_info_on = (rob_test_is_part_info_on + 1) % 2;
            break;
        case 4:
            rob_test_is_bg_gray = (rob_test_is_bg_gray + 1) % 2;
            break;
        case 5:
            cam->fov += step;
            if (cam->fov > 55.0f) {
                cam->fov = 55.0f;
            }
            if (cam->fov < 30.0f) {
                cam->fov = 30.0f;
            }
            break;
        }
    }

    if (rob_test_is_view_on == 0) {
        debug_text_set_pos_in_cells(1, 3);
        debug_text_set_color(0xF3);
        debug_text_printf(">[%2d]%s \n", rob_test_chara_id,
                   rob_test_chara_names[rob_test_chara_id]);
        debug_text_set_color(0xFF);
        for (i = 1; i < 20; i++) {
            debug_text_set_pos_in_cells(1, (s16)(i + 3));
            debug_text_printf(" [%2d]%s \n", (rob_test_chara_id + i) % 45,
                       rob_test_chara_names[(rob_test_chara_id + i) % 45]);
        }
        return;
    }

    rob_test_needs_gray_clear = rob_test_is_bg_gray != 0;
    if (rob_test_chara_id != rob->character) {
        scratch_flag = rob_test_chara_id == rob->character;
        for (i = 0; i < 20; i++) {
            ids[i] = 0;
        }
        part4_motion_id = 0;
        part5_motion_id = 0;
        part3_motion_id = 0;
        id188 = 0;
        id168 = 0;
        id148 = 0;
        if (scratch_flag) {
            if (rob->slots[ROB_BODY].skeleton != NULL && rob->slots[ROB_BODY].motions != NULL) {
                id148 = rob->slots[ROB_BODY].motion;
            }
            if (rob->slots[ROB_HAND_R].skeleton != NULL && rob->slots[ROB_HAND_R].motions != NULL) {
                id168 = rob->slots[ROB_HAND_R].motion;
            }
            if (rob->slots[ROB_HAND_L].skeleton != NULL && rob->slots[ROB_HAND_L].motions != NULL) {
                id188 = rob->slots[ROB_HAND_L].motion;
            }
            if (rob->slots[ROB_FACE].skeleton != NULL && rob->slots[ROB_FACE].motions != NULL) {
                part3_motion_id = rob->slots[ROB_FACE].motion;
            }
            if (rob->slots[ROB_LIP].skeleton != NULL && rob->slots[ROB_LIP].motions != NULL) {
                part4_motion_id = rob->slots[ROB_LIP].motion;
            }
            if (rob->slots[ROB_EYE].skeleton != NULL && rob->slots[ROB_EYE].motions != NULL) {
                part5_motion_id = rob->slots[ROB_EYE].motion;
            }
            for (i = 0; i < 20; i++) {
                if (rob->accessories[i].skeleton != NULL && rob->accessories[i].motions != NULL) {
                    ids[i] = rob->accessories[i].motion;
                }
            }
        }
        rob_free(rob);
        rob_load(rob, rob_test_chara_id, 0xF8000000, 0xF0000000);
        if (scratch_flag) {
            if (rob->slots[ROB_BODY].skeleton != NULL && rob->slots[ROB_BODY].motions != NULL) {
                rob_set_motion(rob, &rob->slots[ROB_BODY], id148);
            }
            if (rob->slots[ROB_HAND_R].skeleton != NULL && rob->slots[ROB_HAND_R].motions != NULL) {
                rob_set_motion(rob, &rob->slots[ROB_HAND_R], id168);
            }
            if (rob->slots[ROB_HAND_L].skeleton != NULL && rob->slots[ROB_HAND_L].motions != NULL) {
                rob_set_motion(rob, &rob->slots[ROB_HAND_L], id188);
            }
            if (rob->slots[ROB_FACE].skeleton != NULL && rob->slots[ROB_FACE].motions != NULL) {
                rob_set_motion(rob, &rob->slots[ROB_FACE], part3_motion_id);
            }
            if (rob->slots[ROB_LIP].skeleton != NULL && rob->slots[ROB_LIP].motions != NULL) {
                rob_set_motion(rob, &rob->slots[ROB_LIP], part4_motion_id);
            }
            if (rob->slots[ROB_EYE].skeleton != NULL && rob->slots[ROB_EYE].motions != NULL) {
                rob_set_motion(rob, &rob->slots[ROB_EYE], part5_motion_id);
            }
            for (i = 0; i < 20; i++) {
                if (rob->accessories[i].skeleton != NULL && rob->accessories[i].motions != NULL) {
                    rob_set_motion(rob, &rob->accessories[i], ids[i]);
                }
            }
        }
    }

    if (rob_test_lod != rob->lod) {
        rob->lod = rob_test_lod;
    }
    if (rob_test_color != rob->color) {
        rob_set_color(rob, rob_test_color);
    }

    motasglist_interp_keys(rob->motion_list, 0, &motion0);
    motasglist_interp_keys(rob->motion_list, 1, &motion);
    motasglist_interp_keys(rob->motion_list, 2, &motion);
    motasglist_interp_keys(rob->motion_list, 3, &motion);
    motasglist_interp_keys(rob->motion_list, 4, &motion);
    motasglist_interp_keys(rob->motion_list, 5, &motion);

    debug_text_set_pos_in_cells(1, 3);
    debug_text_printf(rob_test_cursor == 0 ? ">" : " ");
    debug_text_set_color(0xC3);
    debug_text_printf("[%s] \n", rob_test_chara_names[rob_test_chara_id]);
    debug_text_set_color(0xFF);
    debug_text_printf(rob_test_cursor == 1 ? ">" : " ");
    debug_text_printf("[%s] \n", rob_test_lod == 0   ? "HI"
                                                : rob_test_lod == 1 ? "3000"
                                                : rob_test_lod == 2 ? "1000"
                                                : rob_test_lod == 3 ? "500"
                                                                                      : "100");
    debug_text_printf(rob_test_cursor == 2 ? ">" : " ");
    debug_text_printf("chara_col : [%d]\n", rob_test_color);
    debug_text_printf(rob_test_cursor == 3 ? ">" : " ");
    debug_text_printf("char_disp : [%s]\n", rob_test_is_part_info_on == 0 ? "ON" : "OFF");
    debug_text_printf(rob_test_cursor == 4 ? ">" : " ");
    debug_text_printf("bg_color  : [%s]\n", rob_test_is_bg_gray != 0 ? "GRAY" : "BLACK");
    debug_text_printf(rob_test_cursor == 5 ? ">" : " ");
    debug_text_printf("perspect  : [%4.1f]\n", cam->fov);
    debug_text_set_pos_in_cells(1, 0xB);

    for (i = 0; i < rob_test_motion_list->count; i++) {
        if (rob_test_cursor == i * 2 + 6) {
            if (PAD_BIT(pad_any_buttons.repeat.buttons, 0)) {
                total = rob->slots[ROB_BODY].motions->names.count & 0x7FFFFFFF;
                rob_test_motion_list->motions[i] = (rob_test_motion_list->motions[i] - 1 + total) % total;
            } else if (PAD_BIT(pad_any_buttons.repeat.buttons, 1)) {
                total = rob->slots[ROB_BODY].motions->names.count & 0x7FFFFFFF;
                rob_test_motion_list->motions[i] = (rob_test_motion_list->motions[i] + 1 + total) % total;
            }
            if (PAD_BIT(pad_any_buttons.repeat.buttons, 0) || PAD_BIT(pad_any_buttons.repeat.buttons, 1)) {
                rob_test_motion_list->frame = 0.0f;
                rob_test_motion_list->total = 0.0f;
                rob_set_motion(rob, &rob->slots[ROB_BODY], rob_test_motion_list->motions[i]);
            }
        } else if (rob_test_cursor == i * 2 + 7) {
            if (PAD_BIT(pad_any_buttons.repeat.buttons, 0)) {
                if (rob_test_motion_list->blend[i] > 0.0f) {
                    rob_test_motion_list->blend[i] -= 1.0f;
                }
            } else if (PAD_BIT(pad_any_buttons.repeat.buttons, 1)) {
                if (rob_test_motion_list->blend[i] < 1000.0f) {
                    rob_test_motion_list->blend[i] += 1.0f;
                }
            }
        }
        debug_text_printf(rob_test_cursor == i * 2 + 6 ? ">" : " ");
        if (i == rob_test_motion_list->current) {
            debug_text_set_color(0xF3);
        }
        debug_text_printf("[%s]\n", strtable_get(&rob->slots[ROB_BODY].motions->names, rob_test_motion_list->motions[i]));
        debug_text_set_color(0xFF);
        debug_text_printf(rob_test_cursor == i * 2 + 7 ? ">" : " ");
        debug_text_printf("   \037 %4.1lf\n", rob_test_motion_list->blend[i]);
    }

    if (rob_test_cursor == rob_test_motion_list->count * 2 + 6) {
        max = 0xFFFF;
        if (PAD_BIT(pad_any_buttons.pressed.buttons, 8)) {
            max = rob->slots[ROB_BODY].motions->names.count;
            if (rob_test_motion_list->count < 10 &&
                max != rob_test_motion_list->motions[rob_test_motion_list->count]) {
                rob_test_motion_list->count++;
            }
        } else if (PAD_BIT(pad_any_buttons.repeat.buttons, 0)) {
            max = rob->slots[ROB_BODY].motions->names.count;
            rob_test_motion_list->motions[rob_test_motion_list->count] =
                (rob_test_motion_list->motions[rob_test_motion_list->count] - 1 + (max + 1)) % (max + 1);
        } else if (PAD_BIT(pad_any_buttons.repeat.buttons, 1)) {
            max = rob->slots[ROB_BODY].motions->names.count;
            rob_test_motion_list->motions[rob_test_motion_list->count] =
                (rob_test_motion_list->motions[rob_test_motion_list->count] + 1 + (max + 1)) % (max + 1);
        }
        if (PAD_BIT(pad_any_buttons.repeat.buttons, 0) || PAD_BIT(pad_any_buttons.repeat.buttons, 1)) {
            if (max != rob_test_motion_list->motions[rob_test_motion_list->count]) {
                rob_set_motion(rob, &rob->slots[ROB_BODY], rob_test_motion_list->motions[rob_test_motion_list->count]);
            }
        }
    }
    debug_text_printf(rob_test_cursor == rob_test_motion_list->count * 2 + 6 ? ">"
                                                                                             : " ");
    if ((s32)(rob->slots[ROB_BODY].motions->names.count & 0x7FFFFFFF) != rob_test_motion_list->motions[rob_test_motion_list->count]) {
        if (game_frame_count % 60 > 20) {
            debug_text_printf("[%s]\n",
                       strtable_get(&rob->slots[ROB_BODY].motions->names, rob_test_motion_list->motions[rob_test_motion_list->count]));
        }
        scratch_flag = 0;
    } else {
        debug_text_printf("[END]\n");
        scratch_flag = 1;
    }
    if (rob_test_motion_list->count == 0) {
        scratch_flag = 0;
    }
    debug_text_set_pos_in_cells(1, 0xA);
    if (scratch_flag) {
        if (0.0f == rob_test_motion_list->total) {
            rob_test_init_motion_list(rob, rob_test_motion_list);
        } else {
            rob_test_play_motion_list(rob, rob_test_motion_list);
        }
        debug_text_printf("TOTAL[%5.1lf/%5.1lf]", rob_test_motion_list->frame, rob_test_motion_list->total);
    } else {
        rob_test_motion_list->frame = 0.0f;
        rob_test_motion_list->total = 0.0f;
        debug_text_printf("TOTAL[-----/-----]");
    }
    RobExec(rob);
    rob_test_advance_motion_list(rob_test_motion_list);
    rob->pos.x = 0.0f;
    rob->pos.y = 0.0f;
    rob->pos.z = 0.0f;
    if (PAD_BIT(pad_any_buttons.held.buttons, 11)) {
        rob_test_focus_camera(rob);
    }
}
/* fzgx:end rob_test_exec_list_play */

/* fzgx:begin rob_test_set_bg_color */
void rob_test_set_bg_color(void) {
    if (rob_test_needs_gray_clear != 0) {
        GXColor color = {0x40, 0x40, 0x40, 0xFF};
        render_claim_clear_color(color);
    }
}
/* fzgx:end rob_test_set_bg_color */

/* fzgx:begin rob_draw */
void rob_draw(Rob *rob) {
    rob_draw_common(rob, 0);
}
/* fzgx:end rob_draw */

/* fzgx:begin RobDispClip */
void RobDispClip(void *rob) {
    rob_draw_common(rob, 1);
}
/* fzgx:end RobDispClip */

/* fzgx:begin rob_draw_common */
#include "mathutil_lc.h"
#include "mathutil_mtxA_get_translate_vec.h"
f32 rob_wheel_prev_z_pos_x[2] = {0};
f32 rob_wheel_prev_z_neg_x[2] = {0};

/* the skl_file a slot points at: its data block at unk_8 */

/* one 0x20-byte skl_file slot of the rob object */

/* one 0x24-byte part record */

/* one 0x20-byte item of a node */

static inline void rob_calc_mtxA_world(Rob *rob) {
    mathutil_mtxA_from_mtxB();
    mathutil_mtxA_translate_xyz(rob->pos.x, rob->pos.y + rob->height, rob->pos.z);
    mathutil_mtxA_rotate_z(rob->rot_z);
    mathutil_mtxA_rotate_y(rob->rot_y);
    mathutil_mtxA_rotate_x(rob->rot_x);
    mathutil_mtxA_scale_uniform(rob->scale);
}

static inline void rob_scroll_board_tex_mtxs(AvModel *node, Rob *rob) {
    AvTexture *item;
    u32 e;
    f32 t;

    for (e = 0, item = (AvTexture *)(node + 1); e < node->textureCount; item++, e++) {
        if (item->flags & 0x20000) {
            u16 w = item->blend;
            u32 m = (w >> 8) & 3;

            t = (rob->texture_scroll[m] % 1000) / 1000.0f;
            if (e == 1) {
                rob->texture_scroll[m] += rand15() % 2 + 18;
            } else {
                rob->texture_scroll[m] += rand15() % 2 + 30;
            }
            objput_set_tex_mtx_from_translate_xy(m, 0.0f, t);
        }
    }
}

void rob_draw_common(Rob *rob, s32 is_clip) {
    f32 (**o)[4];
    s32 i;
    s32 j;
    s32 k;
    s32 n;
    AvModelArchive *nodes;
    CharacterPart *part;
    AvModel *node;
    Skeleton *skeleton;
    Skeleton *lip;
    Skeleton *eye;
    f32 (**out)[4];
    SkeletonJoint *p;
    f32 *mtx;
    SkeletonJoint *base;
    s32 slot_part;
    s32 found;
    s32 scratch_flag;
    u8 flag;
    f32 zero;
    f32 t;
    AvModel *extra_model;
    AvModelArchive *nodes2;
    char buf[0x100];
    char base_model_name[0x100];
    char accessory_motion_name[0x100];

    zero = 0.0f;
    objput_set_add_color(zero, zero, zero, zero);
    if (rob->flags & 0x40000000) {
        return;
    }
    out = av_disp_get_mtx_table();
    nodes = rob->models[rob->lod];
    for (i = 0; i < rob->part_count[rob->lod]; i++) {
        part = &rob->parts[rob->lod][i];
        slot_part = 1;
        scratch_flag = 0;
        if (strcmp(part->model_name, rob_str_part_stick) == 0 ||
            strcmp(part->model_name, rob_str_part_meka) == 0 ||
            strcmp(part->model_name, rob_str_part_owl) == 0 ||
            strcmp(part->model_name, rob_str_part_katana) == 0 ||
            strcmp(part->model_name, rob_str_part_op) == 0 || strstr(part->model_name, "_CARD_JOKER") != NULL ||
            strstr(part->model_name, "_CARD_ACE") != NULL || strstr(part->model_name, "_BALL") != NULL) {
            scratch_flag = 1;
        }
        if (scratch_flag == 0 && strstr(part->model_name, rob_str_part_board) == NULL) {
            slot_part = 0;
        }
        found = 0;
        for (j = 0; j < 20; j++) {
            if (rob->accessories[j].skeleton != NULL && rob->accessories[j].motions != NULL && slot_part != 0) {
                if (strcmp(part->model_name, rob_str_part_stick) == 0) {
                    sprintf(buf, "%s_TUE", strtable_get(&rob->slots[ROB_BODY].motions->names, rob->slots[ROB_BODY].motion));
                } else {
                    sprintf(buf, "%s%s", strtable_get(&rob->slots[ROB_BODY].motions->names, rob->slots[ROB_BODY].motion), part->model_name);
                }
                if (strcmp(strtable_get(&rob->accessories[j].motions->names, rob->accessories[j].motion), buf) == 0) {
                    found = 1;
                }
                if (strncmp(strtable_get(&rob->slots[ROB_BODY].motions->names, rob->slots[ROB_BODY].motion), "INT_", 4) == 0 &&
                    strstr(part->model_name, rob_str_part_katana) != NULL) {
                    found = 1;
                }
            }
        }
        if (found == 0 && slot_part != 0) {
            continue;
        }
        if (strstr(part->model_name, "_CARD_JOKER") != NULL || strstr(part->model_name, "_CARD_ACE") != NULL ||
            strstr(part->model_name, "_BALL") != NULL) {
            strncpy(base_model_name, part->model_name, strlen(part->model_name) - 2);
            scratch_flag = 0;
            base_model_name[strlen(part->model_name) - 2] = scratch_flag;
            node = av_load_find_model(nodes, base_model_name);
        } else {
            node = av_load_find_model(nodes, part->model_name);
        }
        if (node == NULL) {
            continue;
        }
        rob_calc_mtxA_world(rob);
        mathutil_mtxA_push();
        scratch_flag = 0;
        if (slot_part != 0) {
            scratch_flag = 1;
        } else {
            mathutil_mtxA_mult_right(rob->slots[ROB_BODY].skeleton->joints[part->joint].mtx);
        }
        if (test_sphere_in_frustum(&node->center, node->radius) != 0 || scratch_flag != 0) {
            scratch_flag = 1;
        } else {
            scratch_flag = 0;
        }
        if (part->joint != 0) {
            mathutil_mtx_stack_drop();
        } else {
            mathutil_mtxA_pop();
        }
        mathutil_mtxA_translate(&part->pos);
        mathutil_mtxA_rotate_z(182.04445f * part->rot_z);
        mathutil_mtxA_rotate_y(182.04445f * part->rot_y);
        mathutil_mtxA_rotate_x(182.04445f * part->rot_x);
        if (strstr(part->model_name, rob_acce_suffix_str_katana) != NULL &&
            ((char *)strstr(strtable_get(&rob->slots[ROB_BODY].motions->names, rob->slots[ROB_BODY].motion), "INT_")) != NULL) {
            av_disp_reset_model_mtxs(node, 0);
            mathutil_mtxA_mult_right(rob->slots[ROB_BODY].skeleton->joints[1].mtx);
            mathutil_mtxA_translate_xyz(0.2025f, 0.065f, 0.085f);
            mathutil_mtxA_rotate_z(-0x8000);
            mathutil_mtxA_rotate_y(0x560B);
            mathutil_mtxA_rotate_x(0x8000);
        } else if ((node->flags & 0xC) && part->joints != NULL) {
            if (strstr(part->model_name, rob_str_part_body) != NULL ||
                strstr(part->model_name, rob_str_part_c_hara) != NULL) {
                skeleton = rob->slots[ROB_BODY].skeleton;
            } else if (strstr(part->model_name, rob_str_part_handl) != NULL) {
                skeleton = rob->slots[ROB_HAND_L].skeleton;
            } else if (strstr(part->model_name, rob_str_part_handr) != NULL) {
                skeleton = rob->slots[ROB_HAND_R].skeleton;
            } else if (slot_part != 0) {
                if (strcmp(part->model_name, rob_str_part_stick) == 0) {
                    sprintf(accessory_motion_name, "%s_TUE", strtable_get(&rob->slots[ROB_BODY].motions->names, rob->slots[ROB_BODY].motion));
                } else {
                    sprintf(accessory_motion_name, "%s%s", strtable_get(&rob->slots[ROB_BODY].motions->names, rob->slots[ROB_BODY].motion), part->model_name);
                }
                for (j = 0; j < 20; j++) {
                    if (rob->accessories[j].skeleton != NULL && rob->accessories[j].motions != NULL &&
                        strcmp(strtable_get(&rob->accessories[j].motions->names, rob->accessories[j].motion), accessory_motion_name) == 0) {
                        skeleton = rob->accessories[j].skeleton;
                        break;
                    }
                }
            } else {
                skeleton = rob->slots[ROB_FACE].skeleton;
            }
            if (mode_current == 1) {
                eye = rob->slots[ROB_EYE].skeleton;
                lip = NULL;
            } else if (rob->speech.active != 0) {
                lip = rob->slots[ROB_LIP].skeleton;
                eye = rob->slots[ROB_EYE].skeleton;
            } else {
                lip = NULL;
                eye = NULL;
            }
            for (k = 0, o = out; k < node->matrixCount; k++, o++) {
                if (lip != NULL && skeleton == rob->slots[ROB_FACE].skeleton && part->joints[k] >= 1 && part->joints[k] <= 18) {
                    p = &lip->joints[part->joints[k]];
                } else if (eye != NULL && skeleton == rob->slots[ROB_FACE].skeleton && part->joints[k] >= 28 &&
                           part->joints[k] <= 48) {
                    p = &eye->joints[part->joints[k]] - 27;
                } else {
                    p = &skeleton->joints[part->joints[k]];
                }
                *o = p->mtx;
            }
        } else if (node->flags & 0xC) {
            av_disp_reset_model_mtxs(node, 0);
        }
        if (strstr(part->model_name, rob_str_part_kataate) != NULL) {
            continue;
        }
        if (is_clip != 0 && scratch_flag == 0) {
            continue;
        }
        gxutil_load_pos_nrm_mtxA();
        if (strcmp(part->model_name, rob_str_part_board) == 0 && !(rob->flags & 0x08000000)) {
            rob_board_rand_seed = rob_board_rand_seed * 0x676A4B6B + 0x33CB;
            objput_load_or_clear_tex_mtxs(0);
            rob_scroll_board_tex_mtxs(node, rob);
            objput_load_or_clear_tex_mtxs(1);
            objput_queue_model(node);
            objput_load_or_clear_tex_mtxs(0);
        } else {
            objput_draw_model_immediate(node);
        }
        if (rob->flags & 0x08000000) {
            av_disp_reset_model_mtxs(node, 0);
        }
        if (rob->character == 25 && strcmp(part->model_name, rob_str_part_meka) == 0) {
            rob_draw_meka_fire(rob, skeleton);
        }
    }
    if (is_clip != 0) {
        accessory_draw_clip_for_rob(rob);
    } else {
        accessory_draw_for_rob(rob);
    }
    if (rob->character == 16 && (rob->lod == 0 || rob->lod == 1)) {
        flag = 1;
        if (strncmp(strtable_get(&rob->slots[ROB_BODY].motions->names, rob->slots[ROB_BODY].motion), "INT_14", 6) == 0) {
            n = rob->slots[ROB_BODY].skeleton->motion.frame;
            if (n >= 0 && n < 72) {
                extra_model = av_load_find_model(rob->models[rob->lod], "GUSTER_HELMET");
            } else if (n >= 72 && n < 164) {
                extra_model = av_load_find_model(rob->models[rob->lod], "GUSTER_MOHI");
                flag = 0;
            } else if (n >= 164 && n < 234) {
                extra_model = av_load_find_model(rob->models[rob->lod], "GUSTER_AFRO");
                flag = 0;
            } else if (n >= 234 && n < 330) {
                extra_model = NULL;
            } else if (n >= 330 && n < 460) {
                extra_model = av_load_find_model(rob->models[rob->lod], "GUSTER_HELMET");
            } else {
                extra_model = av_load_find_model(rob->models[rob->lod], "GUSTER_MOHI_D");
                flag = 0;
            }
        } else {
            extra_model = av_load_find_model(rob->models[rob->lod], "GUSTER_HELMET");
        }
        if (extra_model != NULL) {
            base = rob->slots[ROB_BODY].skeleton->joints;
            rob_calc_mtxA_world(rob);
            mathutil_mtxA_mult_right(base[5].mtx);
            mathutil_mtxA_translate_xyz(0.05 * zero, 0.05 * zero, 0.05 * zero);
            mathutil_mtxA_rotate_z(0);
            mathutil_mtxA_rotate_y(0);
            mathutil_mtxA_rotate_x(0);
            gxutil_load_pos_nrm_mtxA();
            n = ord_tbl_get_entry_index(ord_tbl_get_entry_for_pos(&extra_model->center));
            if (flag) {
                objput_draw_model_immediate(extra_model);
            } else {
                objput_queue_model_at_entry(extra_model, n + j);
            }
        }
    }
    if (rob->character == 35 && rob->lod == 0 &&
        strncmp(strtable_get(&rob->slots[ROB_BODY].motions->names, rob->slots[ROB_BODY].motion), "INT_15", 6) == 0) {
        n = rob->slots[ROB_BODY].skeleton->motion.frame;
        extra_model = av_load_find_model(rob->models[rob->lod], "GOROH_FIGURE");
        if (extra_model != NULL && n >= 86 && n <= 357) {
            base = rob->slots[ROB_BODY].skeleton->joints;
            rob_calc_mtxA_world(rob);
            mathutil_mtxA_mult_right(base[15].mtx);
            mathutil_mtxA_translate_xyz(0.05f, 0.005f, -0.0175f);
            mathutil_mtxA_rotate_z(-0x2000);
            mathutil_mtxA_rotate_y(-0x293E);
            mathutil_mtxA_rotate_x(0xB60);
            gxutil_load_pos_nrm_mtxA();
            objput_draw_model_immediate(extra_model);
        }
    }
    if (rob != NULL && rob->character == 32) {
        Vec3 v = {0.0f, 0.0f, 0.0f};
        Vec3 ra[2] = {{0.004585f, -0.05806f, -0.072865f}, {0.004585f, -0.05806f, 0.02932f}};
        Vec3 rb[2] = {{-0.004585f, -0.05806f, -0.072865f}, {-0.004585f, -0.05806f, 0.02932f}};

        if (rob->lod == 0 || rob->lod == 1) {
            p = rob->slots[ROB_BODY].skeleton->joints;
            nodes2 = rob->models[rob->lod];
            {
                Vec3 *r;
                f32 *prev;
                s32 w;

                for (r = ra, prev = rob_wheel_prev_z_pos_x, w = 0, mtx = &mathutilData->mtxA[0][0];
                     w < 2; w++, r++, prev++) {
                    mathutil_mtxA_from_mtxB_translate(&rob->pos);
                    mathutil_mtxA_mult_right(p[21].mtx);
                    mathutil_mtxA_get_translate_vec(mtx, &v);
                    mathutil_mtxA_translate(r);
                    mathutil_mtxA_rotate_x(rob_wheel_angle);
                    gxutil_load_pos_nrm_mtxA();
                    t = v.z - *prev;
                    *prev = v.z;
                    rob_wheel_angle -= (s16)(65535.0f * t);
                    objput_draw_model_immediate(av_load_find_model(nodes2, "SYARIN_R_F"));
                }
            }
            p = rob->slots[ROB_BODY].skeleton->joints;
            {
                Vec3 *r;
                f32 *prev;
                s32 w;

                for (r = rb, prev = rob_wheel_prev_z_neg_x, w = 0, mtx = &mathutilData->mtxA[0][0];
                     w < 2; w++, r++, prev++) {
                    mathutil_mtxA_from_mtxB_translate(&rob->pos);
                    mathutil_mtxA_mult_right(p[26].mtx);
                    mathutil_mtxA_get_translate_vec(mtx, &v);
                    mathutil_mtxA_translate(r);
                    mathutil_mtxA_rotate_x(rob_wheel_angle);
                    gxutil_load_pos_nrm_mtxA();
                    t = v.z - *prev;
                    *prev = v.z;
                    rob_wheel_angle -= (s16)(65535.0f * t);
                    objput_draw_model_immediate(av_load_find_model(nodes2, "SYARIN_R_F"));
                }
            }
        }
    }
}
/* fzgx:end rob_draw_common */

/* fzgx:begin rob_set_motion */
void rob_set_motion(Rob *rob, RobSlot *slot, s32 motion) {
    MotaList *list;
    s32 value;
    MotaGroup *group;

    if (slot == &rob->slots[ROB_BODY]) {
        list = rob->motion_list;
        rob_apply_root_motion(rob);
        if (list != 0) {
            value = rob_find_motasglist_item(list, 0, strtable_get(&slot->skeleton->motions->names, motion));
            if (value < 0) {
                value = 0;
            }
            list->group = 0;
            if ((s32)list->group_count > 0) {
                group = list->groups;
            } else {
                group = list->extra_groups + -list->extra_group_base;
            }
            group->current = (u16)value;
        }
        rob_set_part_motions(rob, strtable_get(&slot->motions->names, motion));
    }
    skl_set_motion(slot->skeleton, 0, motion);
    slot->motion = motion;
}
/* fzgx:end rob_set_motion */

/* fzgx:begin rob_set_motion_by_name */
void rob_set_motion_by_name(Rob *rob, RobSlot *slot, const char *name) {
    s32 value;
    MotaList *list;
    s32 result;
    MotaGroup *group;

    result = strtable_find(&slot->skeleton->motions->names, name);
    if (result + 0x10000u == 0xffff) {
        result = 0;
    }
    if (slot == &rob->slots[ROB_BODY]) {
        list = rob->motion_list;
        rob_apply_root_motion(rob);
        if (list != 0) {
            value = rob_find_motasglist_item(list, 0, strtable_get(&slot->skeleton->motions->names, result & 0xffff));
            if (value < 0) {
                value = 0;
            }
            list->group = 0;
            if ((s32)list->group_count > 0) {
                group = list->groups;
            } else {
                group = list->extra_groups + -list->extra_group_base;
            }
            group->current = (u16)value;
        }
        rob_set_part_motions(rob, strtable_get(&slot->motions->names, result & 0xffff));
    }
    skl_set_motion(slot->skeleton, 0, result & 0xffff);
    slot->motion = (u16)result;
}
/* fzgx:end rob_set_motion_by_name */

/* fzgx:begin rob_blend_to_motion_by_name */
// Starts the named motion on a slot, blending from the current one over the given number of frames.

void rob_blend_to_motion_by_name(Rob *rob, RobSlot *slot, const char *name, f32 blend) {
    u16 flags;
    u32 id;
    u16 short_value;
    MotaList *list;
    MotaGroup *group;
    s32 value;

    id = strtable_find(&slot->skeleton->motions->names, name);
    if (id + 0x10000 == 0xffff) {
        id = 0;
    }

    flags = 0;
    if (slot == &rob->slots[ROB_BODY]) {
        list = rob->motion_list;
        if (list != 0) {
            value = rob_find_motasglist_item(list, 0, strtable_get(&slot->skeleton->motions->names, id));
            if (value < 0) {
                value = 0;
            }

            short_value = value;
            list->group = 0;
            if ((s32)list->group_count > 0) {
                group = list->groups;
            } else {
                group = list->extra_groups + -list->extra_group_base;
            }
            group->current = short_value;
        }

        rob_blend_part_motions(rob, strtable_get(&slot->motions->names, id), blend);
    }

    if (blend > 50.0f) {
        flags |= 0xc0;
    } else {
        flags |= 0x60;
    }

    skl_blend_to_motion(slot->skeleton, 0, id, blend, flags);
    slot->motion = id;
}
/* fzgx:end rob_blend_to_motion_by_name */

/* fzgx:begin rob_set_part_motions */
static inline char *rob_get_acce_motion_suffix(PartEntry *tbl, u32 n, u32 chara_id, u32 idx) {
    u32 j;
    for (j = 0; j < n; j++) {
        if (chara_id == tbl[j].chara_id && idx == tbl[j].index) {
            return tbl[j].motion_suffix;
        }
    }
    return 0;
}

/* Sets motion ID on a part; the body part also moves the motasglist to it. */

#define APPLY(S, ID, F) \
    do { \
        if (S == &rob->slots[ROB_BODY]) { \
            MotaList *list = rob->motion_list; s32 value; MotaGroup *group; \
            rob_apply_root_motion(rob); \
            if (list != 0) { \
                value = rob_find_motasglist_item(list, 0, strtable_get(&(S)->skeleton->motions->names, (ID) & 0xffff)); \
                if (value < 0) { \
                    value = 0; \
                } \
                list->group = 0; \
                if ((s32)list->group_count > 0) { \
                    group = list->groups; \
                } else { \
                    group = list->extra_groups + -list->extra_group_base; \
                } \
                group->current = (u16)value; \
            } \
            rob_set_part_motions(rob, strtable_get(&(S)->motions->names, (ID) & 0xffff)); \
        } \
        skl_set_motion((S)->skeleton, 0, (ID) & 0xffff); \
        (S)->motion = ID; \
        (S)->own_motion = F; \
    } while (0)

void rob_set_part_motions(Rob *rob, const char *name) {
    char buf[0x40];
    u8 suffix_copy[0x40];
    u32 id;
    RobSlot *sa;
    RobSlot *sc;
    RobSlot *sd;
    RobSlot *se;
    RobSlot *slot;
    RobSlot *sb;
    u32 i;
    sa = &rob->slots[ROB_HAND_L];
    if (sa->skeleton != 0 && sa->motions != 0) {
        sprintf(buf, "%s_TE_RM", name);
        id = strtable_find(&sa->skeleton->motions->names, buf);
        if (id != -1) {
            APPLY(sa, id, 1);
        } else {
            strcpy(buf, "TE_RM");
            id = strtable_find(&sa->skeleton->motions->names, buf);
            if (id == -1) {
                APPLY(sa, 0, 0);
            } else {
                APPLY(sa, id, 1);
            }
        }
    }

    sb = &rob->slots[ROB_HAND_R];
    if (sb->skeleton != 0 && sb->motions != 0) {
        sprintf(buf, "%s_TE_R", name);
        id = strtable_find(&sb->skeleton->motions->names, buf);
        if (id != -1) {
            APPLY(sb, id, 1);
        } else {
            strcpy(buf, "TE_R");
            id = strtable_find(&sb->skeleton->motions->names, buf);
            if (id == -1) {
                id = 0;
            }
            APPLY(sb, id, 0);
        }
    }

    sc = &rob->slots[ROB_FACE];
    if (sc->skeleton != 0 && sc->motions != 0) {
        sprintf(buf, "%s_FACE", name);
        if (strstr(name, "INT") != 0 && rob->character != 0x2c) {
            if ((u32)strtable_find(&sc->skeleton->motions->names, buf) == -1) {
                sprintf(buf, "INT_FACE_TEST", rob_str_empty);
            }
        }
        id = strtable_find(&sc->skeleton->motions->names, buf);
        if (id != -1) {
            APPLY(sc, id, 1);
        } else {
            APPLY(sc, 0, 0);
        }
    }

    sd = &rob->slots[ROB_LIP];
    if (sd->skeleton != 0 && sd->motions != 0) {
        sprintf(buf, "%s_LIP", name);
        id = strtable_find(&sd->skeleton->motions->names, buf);
        if (id != -1) {
            APPLY(sd, id, 1);
        } else {
            APPLY(sd, 0, 0);
        }
    }

    se = &rob->slots[ROB_EYE];
    if (se->skeleton != 0 && se->motions != 0) {
        sprintf(buf, "%s_EYE", name);
        id = strtable_find(&se->skeleton->motions->names, buf);
        if (id != -1) {
            APPLY(se, id, 1);
        } else {
            APPLY(se, 0, 0);
        }
    }

    for (i = 0; i < 20; i++) {
        slot = &rob->accessories[i];
        if (slot->skeleton != 0 && slot->motions != 0) {
            strcpy((char *)suffix_copy, rob_get_acce_motion_suffix(rob_acce_table, rob_acce_table_num, rob->character, i));
            if (suffix_copy[0] != 0) {
                sprintf(buf, "%s_%s", name, suffix_copy);
                id = strtable_find(&slot->skeleton->motions->names, buf);
                if (id != -1) {
                    APPLY(slot, id, 1);
                } else {
                    APPLY(slot, 0, 0);
                }
            }
        }
    }
}
#undef APPLY
/* fzgx:end rob_set_part_motions */

/* fzgx:begin rob_blend_part_motions */
/* Sets motion ID on a part; the body part also moves the motasglist to it. */

#define APPLY(S, ID, F) \
    do { \
        if (S == &rob->slots[ROB_BODY]) { \
            MotaList *list = rob->motion_list; s32 value; MotaGroup *group; \
            rob_apply_root_motion(rob); \
            if (list != 0) { \
                value = rob_find_motasglist_item(list, 0, strtable_get(&(S)->skeleton->motions->names, (ID) & 0xffff)); \
                if (value < 0) { \
                    value = 0; \
                } \
                list->group = 0; \
                if ((s32)list->group_count > 0) { \
                    group = list->groups; \
                } else { \
                    group = list->extra_groups + -list->extra_group_base; \
                } \
                group->current = (u16)value; \
            } \
            rob_set_part_motions(rob, strtable_get(&(S)->motions->names, (ID) & 0xffff)); \
        } \
        skl_set_motion((S)->skeleton, 0, (ID) & 0xffff); \
        (S)->motion = ID; \
        (S)->own_motion = F; \
    } while (0)

#define APPLYF(S, ID, F) \
    do { flags = 0; \
        if (S == &rob->slots[ROB_BODY]) { \
            MotaList *list = rob->motion_list; s32 value; MotaGroup *group; \
            if (list != 0) { \
                value = rob_find_motasglist_item(list, 0, strtable_get(&(S)->skeleton->motions->names, (ID) & 0xffff)); \
                if (value < 0) { \
                    value = 0; \
                } \
                list->group = 0; \
                if ((s32)list->group_count > 0) { \
                    group = list->groups; \
                } else { \
                    group = list->extra_groups + -list->extra_group_base; \
                } \
                group->current = (u16)value; \
            } \
            rob_blend_part_motions(rob, strtable_get(&(S)->motions->names, (ID) & 0xffff), blend); \
        } \
        if (blend > 50.0f) flags |= 0xc0; else flags |= 0x60; \
        skl_blend_to_motion((S)->skeleton, 0, ID, blend, flags); \
        (S)->motion = ID; \
        (S)->own_motion = F; \
    } while (0)

void rob_blend_part_motions(Rob *rob, const char *name, f32 blend) {
    char buf[0x40];
    u8 suffix_copy[0x40];
    u16 flags;
    u32 id;
    RobSlot *sc;
    RobSlot *sd;
    RobSlot *se;
    RobSlot *slot;
    RobSlot *sa;
    RobSlot *sb;
    u32 i;
    sa = &rob->slots[ROB_HAND_L];
    if (sa->skeleton != 0 && sa->motions != 0) {
        sprintf(buf, "%s_TE_RM", name);
        id = strtable_find(&sa->skeleton->motions->names, buf);
        if (id != -1) {
            APPLYF(sa, id, 1);
        } else {
            u32 fallback;
            strcpy(buf, "TE_RM");
            fallback = strtable_find(&sa->skeleton->motions->names, buf);
            if (fallback == -1) fallback = 0;
            APPLYF(sa, fallback, 0);
        }
    }

    sb = &rob->slots[ROB_HAND_R];
    if (sb->skeleton != 0 && sb->motions != 0) {
        sprintf(buf, "%s_TE_R", name);
        id = strtable_find(&sb->skeleton->motions->names, buf);
        if (id != -1) {
            APPLYF(sb, id, 1);
        } else {
            u32 fallback;
            strcpy(buf, "TE_R");
            fallback = strtable_find(&sb->skeleton->motions->names, buf);
            if (fallback == -1) {
                fallback = 0;
            }
            APPLYF(sb, fallback, 0);
        }
    }

    sc = &rob->slots[ROB_FACE];
    if (sc->skeleton != 0 && sc->motions != 0) {
        sprintf(buf, "%s_FACE", name);
        if (strstr(name, "INT") != 0 && rob->character != 0x2c) {
            if ((u32)strtable_find(&sc->skeleton->motions->names, buf) == -1) {
                sprintf(buf, "INT_FACE_TEST", rob_str_empty);
            }
        }
        id = strtable_find(&sc->skeleton->motions->names, buf);
        if (id != -1) {
            APPLY(sc, id, 1);
        } else {
            APPLY(sc, 0, 0);
        }
    }

    sd = &rob->slots[ROB_LIP];
    if (sd->skeleton != 0 && sd->motions != 0) {
        sprintf(buf, "%s_LIP", name);
        id = strtable_find(&sd->skeleton->motions->names, buf);
        if (id != -1) {
            APPLY(sd, id, 1);
        } else {
            APPLY(sd, 0, 0);
        }
    }

    se = &rob->slots[ROB_EYE];
    if (se->skeleton != 0 && se->motions != 0) {
        sprintf(buf, "%s_EYE", name);
        id = strtable_find(&se->skeleton->motions->names, buf);
        if (id != -1) {
            APPLY(se, id, 1);
        } else {
            APPLY(se, 0, 0);
        }
    }

    for (i = 0; i < 20; i++) {
        slot = &rob->accessories[i];
        if (slot->skeleton != 0 && slot->motions != 0) {
            strcpy((char *)suffix_copy, rob_get_acce_motion_suffix(rob_acce_table, rob_acce_table_num, rob->character, i));
            if (suffix_copy[0] != 0) {
                sprintf(buf, "%s_%s", name, suffix_copy);
                id = strtable_find(&slot->skeleton->motions->names, buf);
                if (id != -1) {
                    APPLY(slot, id, 1);
                } else {
                    APPLY(slot, 0, 0);
                }
            }
        }
    }
}
#undef APPLY
#undef APPLYF
/* fzgx:end rob_blend_part_motions */

/* fzgx:begin rob_get_motion_name */
/* The name of the motion a slot plays. */
char *rob_get_motion_name(RobSlot *slot) {
    if (slot == 0) {
        return 0;
    }
    return strtable_get(&slot->motions->names, slot->motion);
}
/* fzgx:end rob_get_motion_name */

/* fzgx:begin rob_is_motion_at_end */
/* Has the motion of a slot ended? */
s32 rob_is_motion_at_end(RobSlot *slot) {
    s32 result;

    if (slot == 0) {
        return 0;
    }
    if (slot->skeleton->motion.frame >= slot->skeleton->motion.length) {
        result = 1;
    } else {
        result = 0;
    }
    return result;
}
/* fzgx:end rob_is_motion_at_end */

/* fzgx:begin rob_apply_root_motion */
void rob_apply_root_motion(Rob *rob) {
    f32 new_x;
    f32 new_z;

    mathutil_mtxA_push();
    mathutil_mtxA_from_identity();
    mathutil_mtxA_translate_xyz(rob->pos.x, rob->pos.y + rob->height, rob->pos.z);
    mathutil_mtxA_rotate_z(rob->rot_z);
    mathutil_mtxA_rotate_y(rob->rot_y);
    mathutil_mtxA_rotate_x(rob->rot_x);
    mathutil_mtxA_scale_uniform(rob->scale);
    mathutil_mtxA_mult_right(rob->slots[ROB_BODY].skeleton->joints->mtx);
    new_x = av_system_mathutil_data->mtxA[0][3];
    new_z = av_system_mathutil_data->mtxA[2][3];
    mathutil_mtxA_pop();
    rob->pos.x = new_x;
    rob->pos.z = new_z;
}
/* fzgx:end rob_apply_root_motion */

/* fzgx:begin rob_test_clear_motion_list */
void rob_test_clear_motion_list(RobMotionQueue *queue) {
    mem_util_set(queue, 0, sizeof(RobMotionQueue));
}
/* fzgx:end rob_test_clear_motion_list */

/* fzgx:begin rob_test_init_motion_list */
static inline void rob_set_body_motion(Rob *rob, u16 id) {
    s32 value;
    MotaGroup *group;
    f32 (*mtx)[4];
    f32 z;
    f32 x;
    MotaList *list;

    list = rob->motion_list;
    mathutil_mtxA_push();
    mathutil_mtxA_from_identity();
    mathutil_mtxA_translate_xyz(rob->pos.x, rob->pos.y + rob->height, rob->pos.z);
    mathutil_mtxA_rotate_z(rob->rot_z);
    mathutil_mtxA_rotate_y(rob->rot_y);
    mathutil_mtxA_rotate_x(rob->rot_x);
    mathutil_mtxA_scale_uniform(rob->scale);
    mathutil_mtxA_mult_right(rob->slots[ROB_BODY].skeleton->joints->mtx);
    mtx = av_system_mathutil_data->mtxA;
    x = mtx[0][3];
    z = mtx[2][3];
    mathutil_mtxA_pop();
    rob->pos.x = x;
    rob->pos.z = z;
    if (list) {
        value = rob_find_motasglist_item(list, 0, strtable_get(&rob->slots[ROB_BODY].skeleton->motions->names, id));
        if (value < 0) {
            value = 0;
        }
        list->group = 0;
        if ((s32)list->group_count > 0) {
            group = list->groups;
        } else {
            group = list->extra_groups + -list->extra_group_base;
        }
        group->current = (u16)value;
    }
    rob_set_part_motions(rob, strtable_get(&rob->slots[ROB_BODY].motions->names, id));
    skl_set_motion(rob->slots[ROB_BODY].skeleton, 0, id);
    rob->slots[ROB_BODY].motion = id;
}

/* Starts a motion queue: measures every motion in it and goes back to the first. */
void rob_test_init_motion_list(Rob *rob, RobMotionQueue *queue) {
    u32 i;

    queue->current = 0;
    queue->frame = 0.0f;
    queue->total = 0.0f;
    for (i = 0; i < queue->count; i++) {
        rob_set_body_motion(rob, queue->motions[i]);
        queue->total = queue->total + rob->slots[ROB_BODY].skeleton->motion.length;
        queue->length[i] = rob->slots[ROB_BODY].skeleton->motion.length;
    }
    rob_set_body_motion(rob, queue->motions[0]);
}
/* fzgx:end rob_test_init_motion_list */

/* fzgx:begin rob_test_play_motion_list */
/* Moves on to the motion that the queue's clock points at, blending over the previous entry's time. */
void rob_test_play_motion_list(Rob *rob, RobMotionQueue *queue) {
    s32 track_count;
    f32 value;
    s32 tmp_ra1;
    u16 flags;
    u16 id;

    value = queue->frame;
    {
        u32 i;
        for (i = 0; i < queue->count; i++) {
            MotaList *list;
            f32 blend;

            value -= queue->length[i];
            if (value < (0.0f)) {
                tmp_ra1 = queue->current;

                if (tmp_ra1 == i) {
                    break;
                }
                if (i != 0) {
                    rob->slots[ROB_BODY].skeleton->blend_frame = (0.0f);
                    rob->slots[ROB_BODY].skeleton->blend_length = queue->blend[i - 1];
                }
                list = rob->motion_list;
                blend = rob->slots[ROB_BODY].skeleton->blend_length;
                id = queue->motions[i];
                flags = 0;
                if (list != 0) {
                    MotaGroup *group;
                    s32 result;

                    result = rob_find_motasglist_item(list, 0, strtable_get(&rob->slots[ROB_BODY].skeleton->motions->names, id));
                    if (result < 0) {
                        result = 0;
                    }
                    list->group = 0;
                    track_count = list->group_count;
                    if (track_count > 0) {
                        group = list->groups;
                    } else {
                        group = list->extra_groups + -list->extra_group_base;
                    }
                    group->current = (u16)result;
                }
                rob_blend_part_motions(rob, strtable_get(&rob->slots[ROB_BODY].motions->names, id), blend);
                if (blend > (50.0f)) {
                    flags |= 0xc0;
                } else {
                    flags |= 0x60;
                }
                skl_blend_to_motion(rob->slots[ROB_BODY].skeleton, 0, id, blend, flags);
                rob->slots[ROB_BODY].motion = id;
                queue->current = i;
                break;
            }
        }
    }
}
/* fzgx:end rob_test_play_motion_list */

/* fzgx:begin rob_test_advance_motion_list */
void rob_test_advance_motion_list(RobMotionQueue *queue) {
    queue->frame += 1.0f;
    if (queue->frame >= queue->total) {
        queue->frame -= queue->total;
    }
}
/* fzgx:end rob_test_advance_motion_list */

/* fzgx:begin rob_preload_skeletons */

void rob_preload_skeletons(s32 id, u32 mask) {
    char *name;
    u32 hi;
    u32 i;
    s32 special;
    char buf[64];

    name = rob_chara_file_names[id];
    archive_change_dir("motion");
    sprintf(buf, "%s.skl", name);
    load_queue_file(buf, 1);

    special = rob_has_hands_at_lod2(id);
    if ((mask & (special ? (7u << 29) : (3u << 30))) &&
        (rob_chara_part_masks[id] & 0x40000000)) {
        sprintf(buf, "%s_handr.skl", name);
        load_queue_file(buf, 1);
        sprintf(buf, "%s_handl.skl", name);
        load_queue_file(buf, 1);
    }
    hi = mask & (3u << 30);
    if (hi && (rob_chara_part_masks[id] & 0x20000000)) {
        sprintf(buf, "%s_face.skl", name);
        load_queue_file(buf, 1);
    }
    if (hi && (rob_chara_part_masks[id] & 0x10000000)) {
        sprintf(buf, "%s_lip.skl", name);
        load_queue_file(buf, 1);
    }
    if (hi && (rob_chara_part_masks[id] & 0x08000000)) {
        sprintf(buf, "%s_eye.skl", name);
        load_queue_file(buf, 1);
    }
    if ((mask & (7u << 29)) && (rob_chara_part_masks[id] & 0x04000000)) {
        for (i = 0; i < 20; i++) {
            sprintf(buf, "%s.skl", rob_get_acce_file_name(id, i));
            if (strcmp(buf, ".skl")) {
                load_queue_file(buf, 1);
            }
        }
    }
    archive_change_dir("..");
}
/* fzgx:end rob_preload_skeletons */

/* fzgx:begin rob_load_skeletons */
void rob_load_skeletons(Rob *rob) {
    u32 face_lod_mask;
    RaceSelect *race_setup;
    char **names;
    char *chara_name;
    u32 lod_mask;
    u32 i;
    Skeleton *skl_file;
    s32 special;
    s32 chara_id;
    u32 mask;
    char *name;
    char path[64];
    names = rob_chara_file_names;
    lod_mask = rob->lod_mask;
    chara_name = names[rob->character];
    archive_change_dir("motion");
    sprintf(path, "%s.skl", chara_name);
    alloc_read(path, &rob->slots[ROB_BODY].skeleton_file);
    rob->slots[ROB_BODY].skeleton = alloc_zeroed_from_heap(__OSCurrHeap, *rob->slots[ROB_BODY].skeleton_file * sizeof(SkeletonJoint) + sizeof(Skeleton), "rob.c", 0xae0);
    skl_file = rob->slots[ROB_BODY].skeleton;
    skl_init(skl_file, (SkeletonJoint *)(skl_file + 1), rob->slots[ROB_BODY].skeleton_file);
    special = rob->character == 0x15 || rob->character == 0x29 || rob->character == 0x21 || rob->character == 0x2a || rob->character == 0x2b;
    mask = special ? ~0x1fffffffU : ~0x3fffffffU;
    if ((lod_mask & mask) && (rob_chara_part_masks[rob->character] & 0x40000000)) {
        sprintf(path, "%s_handr.skl", chara_name);
        if (alloc_read(path, &rob->slots[ROB_HAND_R].skeleton_file)) {
            rob->slots[ROB_HAND_R].skeleton = alloc_zeroed_from_heap(__OSCurrHeap, *rob->slots[ROB_HAND_R].skeleton_file * sizeof(SkeletonJoint) + sizeof(Skeleton), "rob.c", 0xaef);
            skl_file = rob->slots[ROB_HAND_R].skeleton;
            skl_init(skl_file, (SkeletonJoint *)(skl_file + 1), rob->slots[ROB_HAND_R].skeleton_file);
        }
        sprintf(path, "%s_handl.skl", chara_name);
        if (alloc_read(path, &rob->slots[ROB_HAND_L].skeleton_file)) {
            rob->slots[ROB_HAND_L].skeleton = alloc_zeroed_from_heap(__OSCurrHeap, *rob->slots[ROB_HAND_L].skeleton_file * sizeof(SkeletonJoint) + sizeof(Skeleton), "rob.c", 0xaf6);
            skl_file = rob->slots[ROB_HAND_L].skeleton;
            skl_init(skl_file, (SkeletonJoint *)(skl_file + 1), rob->slots[ROB_HAND_L].skeleton_file);
            skl_set_mirror_table(rob->slots[ROB_HAND_L].skeleton, rob_handl_mirror_table);
            skl_file = rob->slots[ROB_HAND_L].skeleton;
            skl_file->flags |= 2;
        }
    }
    face_lod_mask = lod_mask & ~0x3fffffffU;
    if (face_lod_mask && (rob_chara_part_masks[rob->character] & 0x20000000)) {
        sprintf(path, "%s_face.skl", chara_name);
        if (alloc_read(path, &rob->slots[ROB_FACE].skeleton_file)) {
            rob->slots[ROB_FACE].skeleton = alloc_zeroed_from_heap(__OSCurrHeap, *rob->slots[ROB_FACE].skeleton_file * sizeof(SkeletonJoint) + sizeof(Skeleton), "rob.c", 0xb03);
            skl_file = rob->slots[ROB_FACE].skeleton;
            skl_init(skl_file, (SkeletonJoint *)(skl_file + 1), rob->slots[ROB_FACE].skeleton_file);
        }
    }
    if (face_lod_mask && (rob_chara_part_masks[rob->character] & 0x10000000)) {
        sprintf(path, "%s_lip.skl", chara_name);
        if (alloc_read(path, &rob->slots[ROB_LIP].skeleton_file)) {
            rob->slots[ROB_LIP].skeleton = alloc_zeroed_from_heap(__OSCurrHeap, *rob->slots[ROB_LIP].skeleton_file * sizeof(SkeletonJoint) + sizeof(Skeleton), "rob.c", 0xb0d);
            skl_file = rob->slots[ROB_LIP].skeleton;
            skl_init(skl_file, (SkeletonJoint *)(skl_file + 1), rob->slots[ROB_LIP].skeleton_file);
        }
    }
    if (face_lod_mask && (rob_chara_part_masks[rob->character] & 0x8000000)) {
        sprintf(path, "%s_eye.skl", chara_name);
        if (alloc_read(path, &rob->slots[ROB_EYE].skeleton_file)) {
            rob->slots[ROB_EYE].skeleton = alloc_zeroed_from_heap(__OSCurrHeap, *rob->slots[ROB_EYE].skeleton_file * sizeof(SkeletonJoint) + sizeof(Skeleton), "rob.c", 0xb17);
            skl_file = rob->slots[ROB_EYE].skeleton;
            skl_init(skl_file, (SkeletonJoint *)(skl_file + 1), rob->slots[ROB_EYE].skeleton_file);
        }
    }
    if ((lod_mask & ~0x1fffffffU) && (rob_chara_part_masks[rob->character] & 0x4000000)) {
        race_setup = &race_select;
        for (i = 0; i < 20; i++) {
            RobSlot *slot = &rob->accessories[i];
            chara_id = rob->character;
            if (chara_id == 34 && rob->lod == 2 && mode_current == 1 && race_setup->player_num == 4) {
                if (i != 1 && i != 5 && i != 9 && i != 11 && i != 13 && i != 15) continue;
            } else if (chara_id == 34 && rob->lod == 1 && mode_current == 14) {
                if (i - 1 > 3 && (u8)winning_get_spade_count() == 4) continue;
            } else if (chara_id == 19 && rob->lod == 2 && mode_current == 1 && race_setup->player_num == 4) continue;
            name = rob_get_acce_file_name(rob->character, i);
            sprintf(path, "%s.skl", name);
            if (strcmp(path, "san_board.skl") == 0 || strcmp(path, "gen_board.skl") == 0 || strcmp(path, "goma_board.skl") == 0) {
                slot->skeleton = 0;
            } else if (strcmp(path, ".skl") != 0 && archive_try_alloc_read(path, &slot->skeleton_file)) {
                slot->skeleton = alloc_zeroed_from_heap(__OSCurrHeap, *slot->skeleton_file * sizeof(SkeletonJoint) + sizeof(Skeleton), "rob.c", 0xb30);
                skl_file = slot->skeleton;
                skl_init(skl_file, (SkeletonJoint *)(skl_file + 1), slot->skeleton_file);
            }
        }
    }
    archive_change_dir("..");
}
/* fzgx:end rob_load_skeletons */

/* fzgx:begin rob_free_skeletons */
static inline void rob_free_skeleton(RobSlot *slot, s32 line) {
    if (slot->skeleton_file != NULL) {
        archive_free_file_data(slot->skeleton_file);
        slot->skeleton_file = NULL;
    }
    if (slot->skeleton != NULL) {
        alloc_free_to_heap(__OSCurrHeap, slot->skeleton, "rob.c", line);
        slot->skeleton = NULL;
    }
}

void rob_free_skeletons(Rob *rob) {
    u32 i;

    rob_free_skeleton(&rob->slots[ROB_BODY], 0xB44);
    rob_free_skeleton(&rob->slots[ROB_HAND_R], 0xB49);
    rob_free_skeleton(&rob->slots[ROB_HAND_L], 0xB4B);
    rob_free_skeleton(&rob->slots[ROB_FACE], 0xB4D);
    rob_free_skeleton(&rob->slots[ROB_LIP], 0xB4F);
    rob_free_skeleton(&rob->slots[ROB_EYE], 0xB51);
    for (i = 0; i < ROB_ACCESSORY_COUNT; i++) {
        rob_free_skeleton(&rob->accessories[i], 0xB54);
    }
}
/* fzgx:end rob_free_skeletons */

/* fzgx:begin rob_preload_motion_file */
void rob_preload_motion_file(const char *path) {
    archive_change_dir("motion");
    load_queue_file(path, 1);
    archive_change_dir("..");
}
/* fzgx:end rob_preload_motion_file */

/* fzgx:begin rob_load_motion_table */
/* Loads the motions of a slot. */
void rob_load_motion_table(RobSlot *slot, const char *path) {
    archive_change_dir("motion");
    if (alloc_read(path, &slot->motions) != 0) {
        offset_table_relocate(slot->motions);
        skl_set_motion_table(slot->skeleton, slot->motions);
    }
    archive_change_dir("..");
}
/* fzgx:end rob_load_motion_table */

/* fzgx:begin rob_free_motion_table */
void rob_free_motion_table(RobSlot *slot) {
    if (slot->motions != 0) {
        archive_free_file_data(slot->motions);
        slot->motions = 0;
    }
}
/* fzgx:end rob_free_motion_table */

/* fzgx:begin rob_load_or_preload_models */
/* bit n of a mask counted from the most significant bit */

/* MWCC intrinsic __rlwnm: no C form emits retail's rlwnm (measured; owner 2026-12-04). */
#define MASK_BIT(mask, n) PPC_RLWNM((mask), ((n) + 1) & 0x1F, 31, 31)

void rob_load_or_preload_models(Rob *rob, s32 idx, u32 lod_mask, u32 color_mask, s32 is_preload) {
    char buf[0x40];
    s32 ok[5][4];
    const char *name;
    s32 i;
    s32 j;
    s32 id;

    for (i = 0; i < 5; i++) {
        for (j = 0; j < 4; j++) {
            ok[i][j] = 0;
        }
    }
    name = rob_chara_file_names[idx];
    for (i = 0; i < 5; i++) {
        if (!MASK_BIT(lod_mask, i)) {
            continue;
        }
        for (j = 0; j < 4; j++) {
            if (!MASK_BIT(color_mask, j)) {
                continue;
            }
            if (is_preload == 0 && rob->archives[i] != -1 &&
                (color_mask == 0x80000000 || color_mask == 0x40000000 || color_mask == 0x20000000 ||
                 color_mask == 0x10000000)) {
                sprintf(buf, "%s%s%s.tpl", name, sTexLodSuffixes[i], sColorSuffixes[0]);
            } else {
                sprintf(buf, "%s%s%s.tpl", name, sTexLodSuffixes[i], sColorSuffixes[j]);
            }
            if (is_preload) {
                archive_change_dir("chara");
                ok[i][j] = load_queue_file(buf, 1) >= 0;
                archive_change_dir("..");
            } else {
                struct AvTextureList *file;

                if (rob->archives[i] != -1) {
                    archive_set_enabled(1);
                    ArchiveSetCurrent(rob->archives[i]);
                } else {
                    archive_set_enabled(0);
                }
                archive_change_dir("chara");
                file = archive_load_tpl(buf);
                rob->textures[i][j] = file;
                ok[i][j] = NULL != file;
                archive_change_dir("..");
            }
            if (ok[i][j] == 0) {
                sprintf(buf, "%s%s.tpl", name, sTexLodSuffixes[i]);
                if (is_preload) {
                    archive_change_dir("chara");
                    ok[i][j] = load_queue_file(buf, 1) >= 0;
                    archive_change_dir("..");
                } else {
                    struct AvTextureList *file;

                    if (rob->archives[i] != -1) {
                        archive_set_enabled(1);
                        ArchiveSetCurrent(rob->archives[i]);
                    } else {
                        archive_set_enabled(0);
                    }
                    archive_change_dir("chara");
                    file = archive_load_tpl(buf);
                    rob->textures[i][j] = file;
                    ok[i][j] = NULL != file;
                    archive_change_dir("..");
                }
            }
        }
        for (j = 0; j < 4; j++) {
            if (ok[i][j]) {
                sprintf(buf, "%s%s.gma", name, sModelLodSuffixes[i]);
                if (is_preload) {
                    archive_change_dir("chara");
                    load_queue_file(buf, 1);
                    archive_change_dir("..");
                } else {
                    if (rob->archives[i] != -1) {
                        archive_set_enabled(1);
                        ArchiveSetCurrent(rob->archives[i]);
                    } else {
                        archive_set_enabled(0);
                    }
                    archive_change_dir("chara");
                    rob->models[i] = archive_load_gma(buf, rob->textures[i][j]);
                    archive_change_dir("..");
                }
                break;
            }
        }
    }
    if (is_preload == 0) {
        id = rob_get_first_arc(rob->archives);
        if (id != -1) {
            archive_set_enabled(1);
            ArchiveSetCurrent(id);
        } else {
            archive_set_enabled(0);
        }
    }
}
#undef MASK_BIT
/* fzgx:end rob_load_or_preload_models */

/* fzgx:begin rob_load_models */
/* Retail .data 27C50..27C87 holds these five formats right after rob_load_or_preload_models's strings and no retail function
   reads them: a static loader of the lod models that the retail link removed (strip.txt). Its body is a
   reconstruction from its strings only. */
static void rob_format_lod_model_names(char *buf, char *name) {
    sprintf(buf, "%s_100.gma", name);
    sprintf(buf, "%s_500.gma", name);
    sprintf(buf, "%s_1000.gma", name);
    sprintf(buf, "%s_3000.gma", name);
    sprintf(buf, "%s.gma", name);
}
void rob_load_models(Rob *rob, u32 lod_mask, u32 color_mask) {
    rob_load_or_preload_models(rob, rob->character, lod_mask, color_mask, 0);
}
/* fzgx:end rob_load_models */

/* fzgx:begin rob_preload_models */
void rob_preload_models(s32 character, u32 lod_mask, u32 color_mask) {
    rob_load_or_preload_models(NULL, character, lod_mask, color_mask, 1);
}
/* fzgx:end rob_preload_models */

/* fzgx:begin rob_free_models */
void rob_free_models(Rob *rob) {
    int i;
    int j;
    s32 value;

    for (i = 0; i < 5; i++) {
        for (j = 0; j < 4; j++) {
            if (rob->textures[i][j] != 0) {
                if (rob->archives[i] != -1) {
                    ArchiveSetCurrent(rob->archives[i]);
                }
                av_load_free_texture_list(rob->textures[i][j]);
                rob->textures[i][j] = 0;
            }
        }
        if (rob->models[i] != 0) {
            if (rob->archives[i] != -1) {
                ArchiveSetCurrent(rob->archives[i]);
            }
            av_load_free_model_archive(rob->models[i]);
            rob->models[i] = 0;
        }
    }

    value = rob_get_first_arc(rob->archives);
    if (value != -1) {
        ArchiveSetCurrent(value);
    }
}
/* fzgx:end rob_free_models */

/* fzgx:begin rob_load_motasglist */
/* Loads the motion list and resolves the motion names it uses. */
void rob_load_motasglist(Rob *rob, const char *path) {
    u32 i;

    archive_change_dir("motion");
    alloc_read(path, &rob->motion_list_file);
    rob->motion_list = motasglist_create(rob->motion_list_file);
    rob->motion_list->skeleton_file = rob->slots[ROB_BODY].skeleton_file;
    rob->motion_list->skeleton = rob->slots[ROB_BODY].skeleton;
    rob->motion_list->character = rob->character;
    motasglist_set_motion_table(rob->motion_list, rob->slots[ROB_BODY].motions);
    motasglist_for_each_key_of_type(rob->motion_list, 0, rob_find_hand_motion_id, rob);
    motasglist_for_each_key_of_type(rob->motion_list, 1, rob_find_hand_motion_id, rob);
    motasglist_for_each_key_of_type(rob->motion_list, 2, rob_find_face_motion_id, rob);
    motasglist_for_each_key_of_type(rob->motion_list, 3, rob_find_lip_motion_id, rob);
    motasglist_for_each_key_of_type(rob->motion_list, 4, rob_find_eye_motion_id, rob);
    for (i = 0; i < ROB_ACCESSORY_COUNT; i++) {
        rob_find_acce_index = i;
        motasglist_for_each_key_of_type(rob->motion_list, 5, rob_find_acce_motion_id, rob);
    }
    archive_change_dir("..");
}
/* fzgx:end rob_load_motasglist */

/* fzgx:begin rob_free_motasglist */
void rob_free_motasglist(Rob *rob) {
    if (rob->motion_list_file != 0) {
        archive_free_file_data(rob->motion_list_file);
        rob->motion_list_file = 0;
    }

    if (rob->motion_list != 0) {
        rob->motion_list->skeleton_file = 0;
        rob->motion_list->skeleton = 0;
        motasglist_free(rob->motion_list);
        rob->motion_list = 0;
    }
}
/* fzgx:end rob_free_motasglist */

/* fzgx:begin rob_find_hand_motion_id */
/* The hand motion of that name, plus one (motasglist_for_each_key_of_type callback). */
u16 rob_find_hand_motion_id(void *context, const char *name) {
    Rob *rob = context;

    if (rob->slots[ROB_HAND_R].skeleton != 0 && rob->slots[ROB_HAND_R].motions != 0) {
        rob->hand_motion = strtable_find(&rob->slots[ROB_HAND_R].motions->names, "TE_R");
        return (strtable_find(&rob->slots[ROB_HAND_R].motions->names, name) + 1);
    }

    rob->hand_motion = 0;
    return 0;
}
/* fzgx:end rob_find_hand_motion_id */

/* fzgx:begin rob_find_face_motion_id */
/* The face motion of that name, plus one (motasglist_for_each_key_of_type callback). */
u16 rob_find_face_motion_id(void *context, const char *name) {
    Rob *rob = context;

    if (rob->slots[ROB_FACE].skeleton != 0 && rob->slots[ROB_FACE].motions != 0) {
        rob->face_motion = strtable_find(&rob->slots[ROB_FACE].motions->names, rob_str_part_face);
        return (strtable_find(&rob->slots[ROB_FACE].motions->names, name) + 1);
    }

    rob->face_motion = 0;
    return 0;
}
/* fzgx:end rob_find_face_motion_id */

/* fzgx:begin rob_find_eye_motion_id */
/* The eye motion of that name, plus one (motasglist_for_each_key_of_type callback). */
u16 rob_find_eye_motion_id(void *context, const char *name) {
    Rob *rob = context;

    if (rob->slots[ROB_EYE].skeleton != 0 && rob->slots[ROB_EYE].motions != 0) {
        rob->eye_motion = strtable_find(&rob->slots[ROB_EYE].motions->names, "EYE");
        return (strtable_find(&rob->slots[ROB_EYE].motions->names, name) + 1);
    }

    rob->eye_motion = 0;
    return 0;
}
/* fzgx:end rob_find_eye_motion_id */

/* fzgx:begin rob_find_acce_motion_id */
u16 rob_find_acce_motion_id(void *context, const char *name) {
    return rob_find_acce_motion_id_by_index(context, name, rob_find_acce_index);
}
/* fzgx:end rob_find_acce_motion_id */

/* fzgx:begin rob_find_acce_motion_id_by_index */
u16 rob_find_acce_motion_id_by_index(Rob *rob, const char *name, s32 index) {
    if (rob->accessories[index].skeleton != 0 && rob->accessories[index].motions != 0) {
        rob->accessory_motions[index] = strtable_find(&rob->accessories[index].motions->names, "ACCE");
        return (strtable_find(&rob->accessories[index].motions->names, name) + 1);
    }

    rob->accessory_motions[index] = 0;
    return 0;
}
/* fzgx:end rob_find_acce_motion_id_by_index */

/* fzgx:begin rob_find_lip_motion_id */
/* The lip motion of that name, plus one (motasglist_for_each_key_of_type callback). */
u16 rob_find_lip_motion_id(void *context, const char *name) {
    Rob *rob = context;

    if (rob->slots[ROB_LIP].skeleton != 0 && rob->slots[ROB_LIP].motions != 0) {
        rob->lip_motion = strtable_find(&rob->slots[ROB_LIP].motions->names, "LIP");
        return (strtable_find(&rob->slots[ROB_LIP].motions->names, name) + 1);
    }

    rob->lip_motion = 0;
    return 0;
}
/* fzgx:end rob_find_lip_motion_id */

/* fzgx:begin rob_draw_floor_grid */
/* Unknown retail object: .rodata 4014 (-1.0f) between the 935E4 and rob_draw_floor_grid constants; no retail function reads it. */
const f32 rob_pad_1 = -1.0f;
#include "dolphin/GXVert.h"

void rob_draw_floor_grid(void *context) {
    Rob *rob = context;
    GXColor grid_mat_color = {0x40, 0x40, 0x60, 0x80};
    GXColor grid_amb_color = {0x00, 0x00, 0x00, 0x00};
    s32 pass;
    s32 i;
    s32 j;
    s32 cx;
    s32 cz;
    f32 x0;
    f32 x1;
    f32 z0;
    f32 z1;

    mathutil_mtxA_from_mtxB();
    GXLoadPosMtxImm(av_system_mathutil_data->mtxA, 0);
    cx = (s32)rob->pos.x;
    cz = (s32)rob->pos.z;
    gxutil_draw_noop();
    gxutil_set_vtx_desc_direct(0x2200);
    gx_cache_set_num_chans(1);
    gxutil_set_mat_color0(grid_mat_color);
    gxutil_set_amb_color0(grid_amb_color);
    gx_cache_set_chan_ctrl(4, 0, 0, 0, 0, 0, 2);
    gx_cache_set_num_tex_gens(0);
    gx_cache_set_num_tev_stages(1);
    gx_cache_set_tev_direct(0);
    gx_cache_set_tev_swap_mode(0, 0, 0);
    gx_cache_set_tev_order(0, 255, 255, 4);
    gx_cache_set_tev_op(0, 4);
    gx_cache_set_cull_mode(0);
    for (pass = 0; pass < 2; pass++) {
        for (i = -10; i <= 10; i++) {
            x0 = (cx + i) - 0.5f;
            x1 = 0.5f + (cx + i);
            for (j = -10; j <= 10; j++) {
                if ((u32)pass == ((i + j) & 1)) {
                    continue;
                }
                z0 = (cz + j) - 0.5f;
                z1 = 0.5f + (cz + j);
                GXBegin(0x80, 7, 4);
                GXPosition3f32(x0, 0.0f, z0);
                GXTexCoord2f32(0.0f, 0.0f);
                GXPosition3f32(x1, 0.0f, z0);
                GXTexCoord2f32(1.0f, 0.0f);
                GXPosition3f32(x1, 0.0f, z1);
                GXTexCoord2f32(1.0f, 1.0f);
                GXPosition3f32(x0, 0.0f, z1);
                GXTexCoord2f32(0.0f, 1.0f);
            }
        }
        {
            GXColor restore_mat_color = {0x00, 0x20, 0x40, 0x80};

            gxutil_set_mat_color0(restore_mat_color);
        }
    }
}

/* fzgx:end rob_draw_floor_grid */

/* fzgx:begin rob_test_focus_camera */
/* Unknown retail object: .rodata 4028..407B, seven vectors between rob_draw_floor_grid's and rob_test_focus_camera's literals; no
   retail function reads them. */
static const Vec3 rob_pad_2[7] = {
    {0.0f, 0.0f, -0.085f}, {0.0f, -0.085f, 0.0f}, {0.0f, 1.0f, 0.0f}, {1.0f, 0.0f, 0.0f},
    {0.0f, 1.0f, 0.0f}, {0.0f, 0.0f, 1.0f}, {0.0f, 0.0f, 1.0f},
};
/* VIEWS */
void rob_test_focus_camera(Rob *rob) {
    Vec3 eye;
    Vec3 at;
    Vec3 eye_view;
    Vec3 look_offset;
    Vec3 up;
    f32 fovy;
    f32 far;
    AvModel *head;
    void *cam;
    SkeletonJoint *joint;
    f32 f31_val;
    f32 mtx_x, mtx_y, mtx_z;

    cam = free_camera_get();
    head = av_load_find_model(rob->models[rob->lod], rob_str_part_body);
    if (!head) {
        head = av_load_find_model(rob->models[rob->lod], rob_str_part_c_hara);
    }
    if (!head) {
        return;
    }

    camera_setup_view_mtx(cam);
    mathutil_mtxA_tf_vec_xyz(&up, 0.0f, 1.0f, 0.0f);
    get_perspective(&fovy, 0, 0, &far);

    f31_val = mathutil_tan((0.5f * fovy * 182.04445f));

    mathutil_mtxA_push();
    joint = rob->slots[ROB_BODY].skeleton->joints;
    mathutil_mtxA_translate_xyz(rob->pos.x, rob->pos.y + rob->height, rob->pos.z);
    mathutil_mtxA_rotate_z(rob->rot_z);
    mathutil_mtxA_rotate_y(rob->rot_y);
    mathutil_mtxA_rotate_x(rob->rot_x);
    mathutil_mtxA_scale_uniform(rob->scale);
    mathutil_mtxA_mult_right(joint->mtx);

    mtx_x = av_system_mathutil_data->mtxA[0][3];
    mtx_y = av_system_mathutil_data->mtxA[1][3];
    mtx_z = av_system_mathutil_data->mtxA[2][3];
    mathutil_mtxA_pop();

    eye_view.x = mtx_x;
    eye_view.y = mtx_y;
    eye_view.z = mtx_z + (1.25f * head->radius) / f31_val;
    eye_view.x *= 0.15f;
    eye_view.y *= 0.15f;
    eye_view.z *= 0.15f;
    if (eye_view.z > far + (mtx_z - head->radius)) {
        eye_view.z = far + (mtx_z - head->radius);
    }

    mathutil_mtxA_rigid_inv_tf_vec_xyz(&look_offset, 0.0f, 0.0f, mtx_z - eye_view.z);
    mathutil_mtxA_rigid_inv_tf_point((void *)&eye_view, (void *)&eye);

    at.x = eye.x + look_offset.x;
    at.y = eye.y + look_offset.y;
    at.z = eye.z + look_offset.z;

    free_camera_set_view(&eye, &at, 0);
}
/* fzgx:end rob_test_focus_camera */

/* fzgx:begin rob_find_motasglist_item */
/* The entry of a motion list group that is called name, or -1. */
s32 rob_find_motasglist_item(MotaList *list, s32 track_index, const char *name) {
    MotaGroup *group = motasglist_get_track(list, track_index);
    s32 index = 0;

    while (index < group->count) {
        MotaMotion *entry = motasglist_get_track_item(list, track_index, index);
        if (strcmp(list->names + entry->name, name) == 0) {
            return index;
        }
        index++;
    }
    return -1;
}
/* fzgx:end rob_find_motasglist_item */

/* fzgx:begin rob_start_talk */
/* Says the named line. */
void rob_start_talk(Rob *rob, const char *name) {
    rob_stop_talk(rob);
    if (rob_load_talk(rob, name)) {
        return;
    }
}
/* fzgx:end rob_start_talk */

/* fzgx:begin rob_stop_talk */
void rob_stop_talk(Rob *rob) {
    if (rob_free_talk(rob) == 0) {
        ADXT_Stop(sound_streams->voice);
    }
}
/* fzgx:end rob_stop_talk */

/* fzgx:begin rob_update_talk */
void rob_update_talk(Rob *rob) {
    char path[64];
    MotionRange blendIn;
    MotionRange current;
    MotionRange sub;
    u32 id;
    f32 vol;
    s32 i;
    s32 n;
    s32 rate;

    rob->slots[ROB_LIP].own_motion = 0;
    if (rob->speech.start != 0) {
        id = strtable_find(&rob->slots[ROB_LIP].skeleton->motions->names, rob_mouth_motion_names[rob->speech.frames[rob->speech.index].vowel]);
        if (id == -1) {
            id = 0;
        }
        skl_set_motion(rob->slots[ROB_LIP].skeleton, 0, rob->slots[ROB_LIP].motion = id);
        ADXT_Stop(sound_streams->voice);
        if (strstr(rob->speech.name, "int_")) {
            sprintf(path, "snd/ahx/%s.ahx", rob->speech.name);
        } else if (strstr(rob->speech.name, rob_file_name_str_goma) || strstr(rob->speech.name, rob_file_name_str_shio)) {
            sprintf(path, "snd/ahx/gomar_shioh_%s.ahx", rob->speech.name + 5);
        } else if (strstr(rob->speech.name, "dai_") || strstr(rob->speech.name, rob_file_name_str_san) ||
                   strstr(rob->speech.name, rob_file_name_str_gen)) {
            sprintf(path, "snd/ahx/daisangen_%s.ahx", rob->speech.name + 4);
        } else {
            sprintf(path, "snd/ahx/%s.ahx", rob->speech.name);
        }
        ADXT_StartFname(sound_streams->voice, path);
        rob->speech.start = 0;
        rob->speech.vowel = rob->speech.prev_vowel = rob->speech.frames[rob->speech.index].vowel;
        rob->speech.count = 0;
    } else if (rob->speech.index < rob->speech.frame_count - 1) {
        rob->speech.index++;
        vol = rob->speech.frames[rob->speech.index].volume / 65536.0f;
        vol = vol < 0.0f ? 0.0f : vol > rob_talk_volume_max ? rob_talk_volume_max : vol;
        if (rob->speech.vowel == rob->speech.frames[rob->speech.index].vowel) {
            rob->speech.count++;
        } else {
            rob->speech.count = 1;
            rob->speech.prev_vowel = rob->speech.vowel;
            rob->speech.prev_volume = rob->speech.volume;
            rob->speech.vowel = rob->speech.frames[rob->speech.index].vowel;
            rob->speech.blend = 0.0f;
            for (i = rob->speech.index; i < rob->speech.frame_count - 1; i++) {
                if (rob->speech.vowel != rob->speech.frames[i].vowel) {
                    break;
                }
            }
            n = i - rob->speech.index;
            rob->speech.length = n < 2 ? 2 : n > 8 ? 8 : n;
        }
        rob->speech.blend = ((f32)rob->speech.length - (f32)rob->speech.count) / (f32)rob->speech.length;
        if (rob->speech.blend < 0.0f) {
            rob->speech.blend = 0.0f;
        }
        rob->speech.volume = vol / rob_talk_volume_max;
        if (rob->speech.volume < 0.0f) {
            rob->speech.volume = 0.0f;
        }
        if (rob->speech.blend > 0.0f) {
            id = strtable_find(&rob->slots[ROB_LIP].skeleton->motions->names, rob_mouth_motion_names[rob->speech.prev_vowel]);
            if (id == -1) {
                id = 0;
            }
            rate = 100.0f * rob->speech.prev_volume;
            blendIn.end = 0xFFFF;
            blendIn.restart = rate;
            blendIn.start = rate;
            skl_set_motion(rob->slots[ROB_LIP].skeleton, &blendIn, rob->slots[ROB_LIP].motion = id);
            skl_update(rob->slots[ROB_LIP].skeleton);
        }
        id = strtable_find(&rob->slots[ROB_LIP].skeleton->motions->names, rob_mouth_motion_names[rob->speech.vowel]);
        if (id == -1) {
            id = 0;
        }
        rate = 100.0f * rob->speech.volume;
        current.end = 0xFFFF;
        current.restart = rate;
        current.start = rate;
        if (rob->speech.blend <= 0.0f) {
            skl_set_motion(rob->slots[ROB_LIP].skeleton, &current, rob->slots[ROB_LIP].motion = id);
        } else {
            skl_blend_to_motion(rob->slots[ROB_LIP].skeleton, &current, rob->slots[ROB_LIP].motion = id, 100, 84);
        }
        if (rob->slots[ROB_FACE].skeleton != NULL && rob->slots[ROB_FACE].motions != NULL) {
            rate = 100.0f * rob->speech.volume;
            sub.end = 0xFFFF;
            sub.restart = rate;
            sub.start = rate;
            skl_set_motion(rob->slots[ROB_FACE].skeleton, &sub, rob->slots[ROB_FACE].motion);
        }
    }
}
/* fzgx:end rob_update_talk */

/* fzgx:begin rob_draw_meka_fire */
RobFlame rob_meka_fire_points[8] = {
    {{-0.019215f, 0.004005f, 0.0265f}, "FIRE1"},
    {{-0.019215f, 0.004005f, -0.0265f}, "FIRE1"},
    {{-0.019215f, -0.016995f, 0.0265f}, "FIRE2"},
    {{-0.019215f, -0.016995f, -0.0265f}, "FIRE2"},
    {{0.009785f, 0.033005f, 0.013f}, "FIRE2"},
    {{0.009785f, 0.033005f, -0.013f}, "FIRE2"},
    {{0.009785f, 0.046005f, 0.0165f}, "FIRE2"},
    {{0.009785f, 0.046005f, -0.0165f}, "FIRE2"},
};
static inline char *rob_get_motion_name_inline(RobSlot *slot) {
    return slot == 0 ? 0 : strtable_get(&slot->motions->names, slot->motion);
}

static inline void rob_calc_mtxA_joint(Rob *rob, SkeletonJoint *joint) {
    mathutil_mtxA_from_mtxB();
    mathutil_mtxA_translate_xyz(rob->pos.x, rob->pos.y + rob->height, rob->pos.z);
    mathutil_mtxA_rotate_z(rob->rot_z);
    mathutil_mtxA_rotate_y(rob->rot_y);
    mathutil_mtxA_rotate_x(rob->rot_x);
    mathutil_mtxA_scale_uniform(rob->scale);
    mathutil_mtxA_mult_right(joint->mtx);
}

static inline void rob_set_fire_tex_mtx(AvModel *model) {
    AvTexture *material;
    f32 offset;
    u32 j;
    f32 matrix[3][4];
        offset = 0.5f * (rand15() / 32767.0f);
        material = (AvTexture *)(model + 1);
        for (j = 0; j < model->textureCount; material++, j++) {
            if (material->flags & 0x20000) {
                objput_load_or_clear_tex_mtxs(1);
                mathutil_mtx_from_identity(matrix);
                matrix[1][3] = offset;
                matrix[0][0] = 1.0f;
                matrix[1][1] = 1.0f;
                matrix[2][2] = 1.0f;
                objput_set_tex_mtx(0, matrix);
            }
        }
}

void rob_draw_meka_fire(Rob *rob, Skeleton *skeleton) {
    f32 depth[8];
    u32 order[8];
    u32 i;
    u32 j;
    u32 draw_i;
    u32 index;
    AvModelArchive *model_set;
    SkeletonJoint *joint;
    f32 scale;
    RobFlame *parts;
    scale = 1.0f;
    joint = &skeleton->joints[2];
    model_set = rob->models[rob->lod];
    if (strcmp(rob_get_motion_name_inline(&rob->slots[ROB_BODY]), "WIN_3RD") == 0) {
        f32 t = rob->slots[ROB_BODY].skeleton->motion.frame;
        if (320.0f <= t && t <= 420.0f) return;
        if (315.0f <= t && t <= 320.0f) scale = (320.0f - t) / 5.0f;
        else if (420.0f <= t && t <= 435.0f) scale = (4.0f * (t - 420.0f)) / 15.0f;
        else if (435.0f <= t && t <= 450.0f) scale = 1.0f + (3.0f * (450.0f - t)) / 15.0f;
    } else if (strcmp(rob_get_motion_name_inline(&rob->slots[ROB_BODY]), "SEL_DEC") == 0) {
        f32 t = rob->slots[ROB_BODY].skeleton->motion.frame;
        if (80.0f <= t && t <= 175.0f) return;
        if (175.0f <= t && t <= 195.0f) scale = (4.0f * (t - 175.0f)) / 20.0f;
        else if (195.0f <= t && t <= 215.0f) scale = 1.0f + (3.0f * (215.0f - t)) / 20.0f;
    } else if (strcmp(rob_get_motion_name_inline(&rob->slots[ROB_BODY]), "WIN_1ST") == 0) {
        f32 t = rob->slots[ROB_BODY].skeleton->motion.frame;
        if (330.0f <= t && t <= 355.0f) return;
        if (355.0f <= t && t <= 375.0f) scale = (4.0f * (t - 355.0f)) / 20.0f;
        else if (375.0f <= t && t <= 390.0f) scale = 1.0f + (3.0f * (390.0f - t)) / 15.0f;
    } else if (strcmp(rob_get_motion_name_inline(&rob->slots[ROB_BODY]), "WIN_2ND") == 0) {
        f32 t = rob->slots[ROB_BODY].skeleton->motion.frame;
        if (395.0f <= t && t <= 482.0f) return;
        if (482.0f <= t && t <= 500.0f) scale = (4.0f * (t - 482.0f)) / 18.0f;
        else if (500.0f <= t && t <= 520.0f) scale = 1.0f + (3.0f * (520.0f - t)) / 20.0f;
    }
    parts = rob_meka_fire_points;
    for (i = 0; i < 8; i++) {
        order[i] = i;
        {
        Vec3 pos = { 0.0f, 0.0f, 0.0f };
        rob_calc_mtxA_joint(rob, joint);
        mathutil_mtxA_translate(&parts[i]);
        gxutil_load_pos_nrm_mtxA();
        mathutil_mtxA_tf_point(&pos, &pos);
        depth[i] = pos.z;
        }
    }
    for (i = 0; i < 8; i++) {
        for (j = i; j < 8; j++) {
            if (depth[j] > depth[i]) {
                f32 z = depth[i];
                u32 k = order[i];
                depth[i] = depth[j];
                order[i] = order[j];
                depth[j] = z;
                order[j] = k;
            }
        }
    }
    for (draw_i = 0; draw_i < 8; draw_i++) {
{
    AvModel *model;
        model = av_load_find_model(model_set, rob_meka_fire_points[order[draw_i]].name);
        rob_set_fire_tex_mtx(model);
        rob_calc_mtxA_joint(rob, joint);
        {
            RobFlame *p = rob_meka_fire_points;
            mathutil_mtxA_translate(p + order[draw_i]);
        }
        mathutil_mtxA_set_3x3_identity();
        mathutil_mtxA_scale_xyz(scale * (2.5f + (f32)(0.4f * (rand15() / 32767.0f))),
                    scale * (1.4f + (f32)(0.5f * (rand15() / 32767.0f))), 1.0f);
        gxutil_load_pos_nrm_mtxA();
        if (draw_i == 0) index = ord_tbl_get_entry_index(ord_tbl_get_entry_for_pos(&model->center));
        if (index + draw_i < 0x1000) objput_queue_model_at_entry(model, index + draw_i);
}
    }
}
/* fzgx:end rob_draw_meka_fire */

/* fzgx:begin rob_load_lip_archive */
#if VERSION == VERSION_PAL
extern u32 OSGetEuRgb60Mode(void);
#endif
/* Loads the lip archive of a talk. */

s16 rob_load_lip_archive(Rob *rob, s16 index) {
    char buffer[0x80];

#if VERSION == VERSION_PAL
    /* PAL looks for a 50 Hz variant of the lip archive. */
    if (OSGetEuRgb60Mode()) {
        sprintf(buffer, "lip/%s.lip.arc", rob_chara_file_names[index]);
    } else {
        sprintf(buffer, "lip/%s_p.lip.arc", rob_chara_file_names[index]);
    }
#else
    sprintf(buffer, "lip/%s.lip.arc", rob_chara_file_names[index]);
#endif
    rob->speech.archive = archive_load(buffer);
    return rob->speech.archive;
}
/* fzgx:end rob_load_lip_archive */

/* fzgx:begin rob_load_talk */
u8 rob_load_talk(Rob *rob, const char *name) {
    RobLipFile *file = 0;
    char path[0x40];
    u32 length;

    if (name == 0 || strstr(name, rob_str_empty) == 0) {
        return 0;
    }

    sprintf(path, "%s.ltt", name);
    if (strcmp(path, "san_12.ltt") == 0 ||
        strcmp(path, "dai_9.ltt") == 0 ||
        strcmp(path, "gen_8.ltt") == 0 ||
        strcmp(path, "gen_9.ltt") == 0) {
        return 1;
    }

    ArchiveSetCurrent(rob->speech.archive);
    archive_set_enabled(1);
    archive_change_dir("lip/");
    if (alloc_read(path, &file) == 0) {
        return 0;
    }

    archive_change_dir("..");
    archive_set_enabled(0);
    length = strlen(name);
    rob->speech.active = 1;
    rob->speech.start = 1;
    rob->speech.file = file;
    rob->speech.frame_count = file->count;
    rob->speech.frames = file->frames;
    rob->speech.name = alloc_zeroed_from_heap(__OSCurrHeap,
                            (length + 0x20) & ~0x1f,
                            "rob.c", VERSION_SELECT(0xfa9, 0xfb0, 0xfa9));
    strcpy(rob->speech.name, name);
    return 1;
}
/* fzgx:end rob_load_talk */

/* fzgx:begin rob_free_talk */
s16 rob_free_talk(Rob *rob) {
    RobSpeech *speech = &rob->speech;
    s32 archive;

    if (speech == 0) {
        return 0;
    }

    archive = speech->archive;
    if (speech->name != 0) {
        alloc_free_to_heap(__OSCurrHeap, speech->name, "rob.c", VERSION_SELECT(0xfc0, 0xfc7, 0xfc0));
        speech->name = 0;
    }

    mem_util_set(speech, 0, sizeof(RobSpeech));
    speech->archive = archive;
    return 1;
}
/* fzgx:end rob_free_talk */

/* fzgx:begin rob_free_lip_archive */
s32 rob_free_lip_archive(s16 archive) {
    s16 id = archive;

    if (id != -1) {
        ArchiveFreeARC(id);
        return 1;
    }
    return 0;
}
/* fzgx:end rob_free_lip_archive */
