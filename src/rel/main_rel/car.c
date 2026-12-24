#include "game/light.h"
#include "game/machine_parameters.h"
#include "rel/main_rel/course_background.h"
#include "game/race_result.h"
#include "game/save_data.h"
#include "rel/main_rel/load_api.h"
#include "rel/main_rel/objput_api.h"
#include "rel/main_rel/frustum.h"
#include "rel/main_rel/camera_view.h"
#include "dolphin/gx/GXFunc.h"
#include "dol/gxutil.h"
#include "dolphin/os/OSCache.h"
#include "dol/mathutil.h"
#include "dol/mem_util.h"
#include "msl/string.h"
#include "msl/stdio.h"
#include "dolphin/os/OSError.h"
#include "types.h"
#include "game/render_view.h"
#include "rel/main_rel/heap.h"
#include "dolphin/gx/GXStruct.h"
#include "rel/main_rel/archive_load.h"
#include "version.h"
#include "ppc_intrinsics.h"
#define car_debug_enabled car_debug_enabled_header_decl
#define car_bodies car_bodies_header_decl
#include "rel/main_rel/globals.h"
#undef car_debug_enabled
#undef car_bodies
#include "dolphin/types.h"
#include "dolphin/hw_regs.h"
#include "game/vec3.h"
#include "game/main_rel/car_types.h"
#include "game/driver.h"
#include "game/scene_models.h"
#include "rel/main_rel/pad_analog.h"
#include "psvec.h"
#include "lc_mtx.h"
#include "mathutil_mtxA_set_translate.h"
#include "mathutil_vec_cross_prod.h"
#include "fpscr_floorf.h"
#include "sofdec/sj.h"
#include "rel/main_rel/task_manager.h"

/* car_draw_body_emblem */
typedef struct {
    void *model;
    void *tex;
} ListEntry;

/* car_draw_body_emblem */
typedef struct {
    u32 count;
    u32 models;
    void *entries;
} MidEntry;

/* car_draw_body_emblem */
typedef struct {
    void *first_model;
    u32 first_name;
    void *second_model;
} SubEntry;

/* car_free_emblem_models */
typedef struct {
    u32 entries[41];
} FnTable;

/* car_free_emblem_models */
typedef struct {
    u8 pad[0x15];
    u8 code;
} State;

/* car_free_emblem_models */
typedef struct {
    u8 pad[4];
    State *state;
} CarColorCallbackObj;

/* car_free_emblem_models */
typedef struct {
    u8 pad_00[0x1C];
    u16 translucentCount;
} CarDrawModelHeader;

/* car_free_emblem_models */
typedef struct CarCpuDriverFlagsView {
    u32 cpu_flags;
} CarCpuDriverFlagsView;

/* car_free_emblem_models */
typedef struct {
    u8 pad_00[2];
    s8 part_count;
} CarJointSource;




/* car_calc_load_size */
typedef struct {
    u32 flags;
    s32 id;
    u32 addr;
    u32 size;
} CarLoadFileEntry;

/* car_calc_load_size */
typedef struct {
    u32 kind;
    u8 pad_4[0x48];
    CarLoadFileEntry entry;
} CarLoadHandle;

/* car_calc_load_size */
typedef struct {
    u8 index[2];
    s16 id;
    u32 lod_mask;
    u8 color_mask;
    u8 pad_9[3];
    u32 flags;
    u8 pad_10[0x10];
} CarListEntry;

/* car_preload */
typedef struct {
    s16 index;
    s16 id;
    u32 lod_mask;
    u8 color_mask;
    u32 flags;
} CarPreloadEntry;


/* key -> texture slot pairs, 0xFFFF ends the list (av_load_init_external_textures) */
typedef struct CarTexRemap {
    u16 key;
    u16 value;
} CarTexRemap;

typedef struct CarTexRemapTable {
    CarTexRemap entries[58];
} CarTexRemapTable;


/* car_load_data */
typedef struct CarDataEntry {
    s16 index;
    s16 id;
    u32 lod_mask;
    u8 color_mask;
    u8 pad_9[0x3];
    u32 flags;
    PartSelection parts;
} CarDataEntry;

/* car_load_data */
typedef struct CarCrashModel {
    void *model;
    void *tex;
} CarCrashModel;


/* car_load_from_archive */
typedef struct {
    u16 index;
    s16 id;
    s32 lod_mask;
    u8 color_mask;
    u8 pad_9[0x17];
} CarArcEntry;

/* car_get_port_cars */
typedef struct {
    u8 pad0[2];
    s16 id;
    u8 pad4[8];
    u32 flags;
} CarPortEntry;

/* car_load_race_cars */
typedef struct {
    u16 index;
    s16 id;
    s32 lod_mask;
    u8 color_mask;
    u8 pad_9[0x3];
    u32 flags;
    u8 pad_10[0x10];
} CarRaceEntry;

/* car_init_models */
typedef struct CarInitInput {
    u8 pad0[0xc];
    u32 flags;
    u8 pad10[0x10];
} CarInitInput;

/* car_init_models */
typedef struct CarShadow {
    u8 pad[0x4c];
} CarShadow;

/* car_init_models */
#include "game/effect.h"

/* car_init_emblem_projection */
typedef struct {
    Car *car;
    u8 count;
    u8 pad_5[0x3];
    f32 unread_float;
    u32 flags;
    u8 pad_10[0x10410];
    u32 should_skip;
    s32 (*can_draw)(void **);
    void (*render)(void *, void *, f32);
    void (*draw)(void *, void *);
    u8 pad_10430[0x10];
} CarEmblemProjection;

/* car_init_bodies */
typedef struct CarBodySetup {
    s16 index;
    s16 type;
    u8 pad004[0x1C];
} CarBodySetup;

/* CarCalc */




/* car_calc_screen_size */
typedef struct {
    u8 _pad[8];
    f32 value;
} CarScreenPoint;


/* car_is_seen_from_behind */
typedef struct {
    u8 _pad[0x6];
    s16 kind;
} CarGarageRef;

/* CarDisp */
typedef struct {
    s32 count;
    u8 pad_4[0x4];
    void **items;
} BurnerList;

/* CarUpdate, car_update_ranking: the race state (defined with car_update_ranking) */
typedef struct RaceRanking RaceRanking;

/* CarUpdate */
typedef struct CarUpdateStateView {
u8 pad0[0x18];
CarBody *cars;
u8 pad1C[0xe];
s8 count;
u8 pad2B[0x125];
void (*carHook)(CarBody *);
void (*ranking_callback)(struct RaceRanking *);
s32 refill_energy;
s32 refill_energy_request;
} CarUpdateStateView;

/* car_free_models */
typedef struct {
    u8 pad_0[0xE];
    u8 rank_order[0x1E];
    u8 pad_2C[0x7B];
    u8 race_index;
    u8 pad_A8[0x3A];
    u8 race_places[0xA0];
} GridRaceState;

/* car_place_on_start_grid_common */
typedef struct {
    u8 pad[0x468];
    f32 value;
} CarGridColiState;


/* car_get_own_player_index */
struct CarGroundNormalOut {
    u32 x;
    u32 y;
    u32 z;
};



/* car_copy_time */
typedef struct { u32 a, b, c; } V3;


/* car_calc_mtxA_from_course_pos */
typedef struct {
    u8 pad_0[0x1C];
    s32 branch_record_count;
    u8 pad_20[0xEC];
    s32 hit_branch;
    s32 hit_sect;
    f32 hit_ratio;
    u8 pad_118[0x2E8];
    u8 probes[1][0x80];
} CarColiState;


/* car_update_progress */
typedef struct {
    u8 pad_0[0x1474];
    u32 race_frames;
} CarRaceClock;

/* car_update_ranking, CarUpdate */
struct RaceRanking {
    u32 flags;
    u8 lap;
    u8 pad_5[0x5];
    u8 surviving_racer_count;
    u8 goal_racer_count;
    u8 pad_C[0x2];
    u8 rank_order[0x1E];
    CarProgress *records[30];
    u8 pad_A4[0x1361];
    u8 slotMask;
    u8 pad_1406[0x2];
    Vec3 slots[5];
};

/* car_print_tex_list */
typedef struct {
    u32 count;
    u8 *data;
} EntryTable;

/* car_print_tex_list */
typedef struct {
    u8 pad0[4];
    u32 data_offset;
    u16 width;
    u16 height;
} CarTexEntry;

/* car_draw_model_tex_info */
typedef struct CarDebugTexObj CarDebugTexObj;

/* car_draw_model_tex_info */
typedef struct CarDbgEntry {
    u32 flags;
    u16 id;
    u8 pad_06[2];
    CarDebugTexObj *data;
    u8 pad_0C[0x14];
} CarDbgEntry;

/* car_draw_model_tex_info */
typedef struct CarDbgObj {
    u8 pad_00[0x18];
    u16 count;
    u8 pad_1A[0x26];
    CarDbgEntry entries[1];
} CarDbgObj;

/* car_draw_model_tex_info */
typedef struct CarDbgRect {
    f32 z;
    f32 x1;
    f32 y1;
    f32 x0;
    f32 y0;
    u32 flag;
    u32 value;
    u8 pad_1C[0x34];
} CarDbgRect;


/* render_view_draw_common */
typedef struct {
    u32 data[41];
} Table;

/* render_view_draw_common */
typedef struct {
    s16 values[41];
} CarCostTable;

/* car_is_available_as_rival */
typedef struct {
    u32 w[41];
} Table164;

/* car_count_available_as_rival */
typedef struct {
    u32 values[41];
} CarKindFlagTable;

/* car_coarsen_lod */
typedef struct {
    void *ptr;
    s32 pad_4;
} Elem;

/* car_coarsen_lod */
typedef struct {
    s32 count;
    s32 pad_4;
    Elem *items;
} CarList;

extern void C_MTXPerspective(f32 *out, f32 fovY, f32 aspect, f32 near_z, f32 far_z);
extern u32 GXGetTexBufferSize(u16 width, u16 height, u32 format, u8 mipmap, u8 max_lod);
extern s16 camera_get_view_preset_id(u32);
extern s32 camera_get_current_viewport_scale(f32 *, f32 *);
extern void get_line_clear(void);
extern void archive_set_enabled(u32 value);
extern void archive_set_disc_fallback(u32);
extern void ArchiveSetCurrent(intptr_t);
extern s32 archive_load(char *);
extern void ArchiveFreeARC(s32 value);
extern void archive_change_dir(void *);
extern void *archive_load_tpl(void *data);
extern void *archive_load_tpl_copy(const char *path, void **out_copy, u32 *out_size);
extern void *coli_get_state(void);
extern MachineParameterRecord *parts_calc_car_parameters(s16 body, s16 cockpit, s16 booster, MachineParameterRecord *out);
extern char *parts_get_car_name(s16, s16, s16, char *, s16);
extern void parts_load_car_emblems(void *, void *, s16);
extern void parts_free_car_emblems(void *emblems);
extern void parts_set_color_record(MachineRecord *);
extern s32 coli_sweep_course(Vec3 *end, Vec3 *start, f32 *outT, Vec3 *outNrm, u32 flags, s32 *sects, s32 branch_record_count, TrackQuery *ctx, CurveCache *curve_cache, CarBody *racer);
/* float first: car_update_progress loads t before index */
#ifdef __MWERKS__
extern void coli_calc_road_frames(f32 ratio, s32 index, void *curve_cache);
#else
extern void coli_calc_road_frames(s32 index, f32 ratio, void *curve_cache);
#define coli_calc_road_frames(t, index, curve_cache) (coli_calc_road_frames)((index), (t), (curve_cache))
#endif
extern s32 coli_find_nearest_branch(Vec3 *);
extern s32 coli_is_sect_range_joined(s32, s32, s32);
extern s32 coli_is_sect_range_without_cylinder_change(s32, s32, s32);
extern s32 coli_is_sect_range_without_split(s32, s32, s32);
extern s32 coli_is_sect_range_without_merge(s32, s32, s32);
extern u32 coli_get_trigger_area_flags(void *, s32);
extern f32 coli_calc_point_lineseg_distance(Vec3 *, Vec3 *, Vec3 *, Vec3 *);
extern int coli_find_sect_near_start(void *pos, f32 *out);
extern int coli_find_nearest_sect(f32 *, f32 *);
extern s32 coli_find_sect_on_branch(Vec3 *, f32 *, s32, s32, Vec3 *);
extern s32 coli_find_sect_at_distance(f32 *, s32, f32);
extern s32 coli_follow_sect_or_keep(void *point, f32 *ratio, s32 index);
extern s32 coli_follow_sect(Vec3 *, f32 *, intptr_t);
extern s32 coli_check_in_sect(Vec3 *, s32, s32);
extern s32 coli_pass_time_extension_gate(Vec3 *, Vec3 *, u32 *);
extern void car_phys_init(CarBody *, MachineParameterRecord *);
extern void car_phys_reset_at_speed();
extern void car_phys_update(CarBody *b);
extern s32 car_phys_collide_cars(CarBody *, CarBody *);
extern void car_phys_end_frame(CarBody *);
extern void car_phys_crash(void *);
extern void car_phys_finish_race(CarBody *);
extern void car_phys_collide_course(CarBody *);
extern MachineRecord *game_get_machine_records_ptr(void);
extern void timer_slot_start(s32);
extern u32 timer_slot_elapsed_us(s32);
extern void game_get_race_state(RaceState *);
extern s32 game_is_paused(void);
extern s16 game_get_submode(void);
extern u32 game_get_player_count(void);
extern s32 game_get_countdown_timer(void);
extern void motasglist_for_each_key_of_type(void *, s32, void (*callback)(void), void *context);
extern s32 load_get_file_addr();
extern s32 sprite_add_pixels(const FontDrawPacket *, u32, u16, u16, void *);
s32 render_view_draw_common(RenderView *view, RenderViewCallback callback, void *context, s32 enable);
extern void DrawOrdSys(void);
extern void frustum_save(void);
extern void frustum_restore(void);
extern void objput_draw_model(void *);
extern void objput_draw_model_unsplit(CarDrawModelHeader *);
extern void objput_set_ambient_color(f32, f32, f32);
extern void objput_set_alpha(f32);
extern void objput_load_or_clear_tex_mtxs(s32);
extern void objput_set_tex_mtx(s32, void *);
extern void objput_set_add_color(f32, f32, f32, f32);
extern void objput_set_add_color_u8(GXColor *);
extern void objput_set_fog_enable(u32);
extern void objput_set_dst_alpha(s32, u8);
extern void shadowmap_init(void *, int);
extern void shadowmap_free(void *, int);
extern void shadowmap_set_target(void *, void *, void *);
extern void shadowmap_render(void *);
extern void shadowmap_update(void *);
extern void shadowmap_queue_quad(void *, GXColor *);
extern void effect_free_type(s32 id);
extern void effect_car_spawn_car_hit(s8, s8);
extern void camera_get_view_interest(u8 index, u32 *output);
extern u32 camera_is_view_driving(u8);
extern s16 stage_get_course_id(void);
void car_test_init_cars(Car *cars);
extern void burner_create_car_burners(void *, void *);
extern s8 screen_is_wide(void);
extern f32 get_perspective_tan(void);
#ifdef __MWERKS__
extern s32 car_is_forced_mid_lod(u8);
#else
extern int car_is_forced_mid_lod(void);
#define car_is_forced_mid_lod(idx) (car_is_forced_mid_lod)()
#endif
extern void driver_load_for_cars(Car *, u32);
extern void driver_set_color_for_cars(Car *, u32);
extern void driver_free_for_car(Car *);
extern void driver_update_for_car(Car *);
extern void driver_draw_for_car(Car *, s32);
extern void debug_text_printf(const char *format, ...);
extern void debug_text_set_pos(s16, s16);
extern void enemy_ctrl_setup_cars(CarBody *);
extern void enemy_ctrl_reset_ai_wrapper(CarBody *);
extern void enemy_ctrl_reset_ai(CarBody *);
extern void EnemyControlMain(void *car);
extern void enemy_ctrl_apply_ai_output(CarBody *);
extern void enemy_ctrl_set_enabled(u8);
extern CarTexList *mdlload_texture_list(char *);
extern int game_progress_is_car_owned(s16 car);
extern void emb_projection_init(void *, u32);
extern void emb_projection_reset_view_counts(void);
extern void EmbProjectionDummyObjPutMain(void *);
extern u8 emb_projection_setup_machine(MachineRecord *record, CarEmblemProjection *work);
extern s32 emb_projection_can_draw_car(void **);
extern void emb_projection_draw_depth_part(void *, void *, f32);
extern void emb_projection_draw_on_car(void *, void *);
extern void emb_projection_disable_draw(void);
extern void emb_projection_enable_draw(void);
extern void av_file_change_dir(const char *path);
extern u32 mathutil_vec_is_nan_or_inf(f32 *vec);
extern u32 mathutil_mtx_is_nan_or_inf(f32 *mtx);
extern void render_fill_view(void *);
extern void render_draw_texture_preview(void *texture, void *rect);
extern void GXCopyTex(void* dest, u8 clear);
extern void GXGetTexObjAll(CarDebugTexObj *, u32 *, u16 *, u16 *, u32 *, u32 *, u32 *, u8 *);
extern s16 mathutil_mtxA_get_z_axis_yaw(void);
extern s32 av_frame_wait_draw_done(void);
extern void av_frame_show_buffer(void);
extern void av_load_free_model_archive(void *);
extern void av_load_init_external_textures(void *archive, void *textures, void *remap);
extern void av_load_init_archive_textures(void *archive, void *textures);
extern uintptr_t av_load_get_texture_data(struct AvTextureDataFile *file, u32 index);
extern void av_load_free_texture_list(void *);
extern void gxutil_set_projectionv(void *);
extern void gx_cache_set_projection(void *, s32);
extern void gx_cache_set_tex_copy_src();
extern void gx_cache_set_tex_copy_dst(u16 width, u16 height, s32 format, u8 mipmap);
extern void (*av_material_set_callback(void (*)(void)))(void);
extern u32 av_disp_calc_vtx_num(void *);
extern u32 av_disp_calc_tex_size(void *);
extern void *av_copy_memset_lc(void *, u32, u32);
extern u8 sel_half_size_views[0x18];
#include "game/story_progress.h"
#include "game/pad_state.h"
#ifdef __MWERKS__
extern f32 mathutil_sin(s16);
#else
extern f32 mathutil_sin(s32);
#endif
extern s16 mathutil_acos(f32 x);
extern f32 mathutil_vec_cos_between(Vec3 *a, Vec3 *b);
extern void mathutil_mtxA_from_scale_uniform(f32);
extern void mathutil_mtxA_invert(void);
extern void mathutil_mtxA_rigid_invert(void);
extern void mathutil_mtxA_tf_point_xyz(Vec3 *, f32, f32, f32);
#include "game/game_main.h"
#include "game/scene_work.h"
#include "mathutil_data.h"
extern void mathutil_mtxA_rotate_y(int value);
extern void mathutil_mtxA_rotate_z(int value);
#include "msl/stdlib.h"
void car_draw_body_emblem(Car *car);
void car_draw_emblem_part_common(Car *car, u32 part, u32 flags, f32 alpha);
void car_draw_emblem_part_animated(void *car, u32 part, f32 alpha);
void car_draw_emblem_part_placed(void *car, u32 part, f32 alpha);
void car_draw_emblem_part(void *car, u32 part, f32 alpha);
void *car_load_emblem_models(void *machine_record, s16 lod_mask);
void car_free_emblem_models(Car *car);
uintptr_t car_get_emblem_work(u32 port);
char *car_get_file_name(s16 car_type, char *name, s32 initialize);
char *car_get_tex_file_name(s16 car_type, char *name, u8 suffix, s32 initialize);
void car_free_data(Car *car);
void car_free(void *car);
void car_free_array(Car *cars, s8 count);
void car_free_stock_array(Car *cars);
s32 car_calc_load_size(CarListEntry *list, s32 count);
void car_preload(CarPreloadEntry *entry);
void car_preload_common_textures(void);
void car_preload_crash_models(void);
void car_init_load_entry(s8 car_id, u8 *entry);
void car_init_load_entry_e(u16 car_id, u8 *entry);
void car_init_load_entry_p(u16 car_id, u8 *entry);
void car_init_common_textures(void *model);
void car_get_common_file_name(s16 car_type, void *name);
void car_load(void *entry, void *car);
void car_load_data(CarDataEntry *entry, Car *car, s32 keep_copies);
void car_load_array(Car *cars, u8 *entries, s8 count);
s32 car_load_from_archive(s32 id, s32 mode, s32 use_common_name, void *car);
void car_free_with_archive(s32 arc, void *car);
void car_load_stock_emblem_models(void **p, s16 idx, s16 mask);
void car_free_stock_emblem_models(uintptr_t models);
void car_set_color(Car *car, s16 from, s16 to);
void car_set_color_by_mask(Car *car, u8 fromMask, u8 toMask);
s8 car_get_lod_model_count(Car *car, s8 lod);
s32 car_get_load_lod_mask(s32 value);
void car_set_calc_callback(CarHook hook);
void car_set_all_start_hold(void);
void car_clear_all_start_hold(void);
void car_get_port_cars(void *out);
void car_set_port_and_camera_slot(u8 car_index, s8 port, s8 camera_slot);
s32 car_compare_load_entry(CarPortEntry *a, CarPortEntry *b);
s32 car_compare_index(Car *a, Car *b);
void car_load_race_cars(CarRaceEntry *entries, u32 count, s32 mode);
void car_init_models(TaskManager *update_manager, TaskManager *draw_manager, CarInitInput *input, u32 count, u32 load_mode);
void car_init_emblem_projection(void *manager, u8 index, Car *car, CarEmblemProjection *work_base, u8 flag);
void *car_get_machine_parameters(s16 port, s16 car_type, void *out);
CarBody *car_init_bodies(TaskManager *manager, TaskManager *unused, CarBodySetup *items, u32 count);
void car_create_update_event(void *race, TaskManager *manager, void *car_callback);
void car_set_race_active(s32 enabled);
void car_apply_wheel_input(CarBody *car);
void CarCalc(CarBody *car);
void car_calc_effect_pos(CarBody *obj);
s8 car_calc_lod(Car *car, f32 scale);
f32 car_calc_screen_size(Car *obj, s16 index, u8 is_custom, f32 value);
s8 car_find_loaded_lod(Car *obj, s8 direction, s8 index, s8 *count);
s8 car_get_loaded_lod(Car *car, s8 level);
f32 car_get_alpha(Car *obj);
s8 car_select_lod(Car *car);
s8 car_is_seen_from_behind(CarBody *obj);
void *car_get_garage_record(CarGarageRef *obj);
u8 car_get_port_cpu_car_index(s16 index);
s16 car_get_crash_model_index(s16 value, s16 divisor);
void CarDisp(Car *car);
void CarUpdate(struct RaceRanking *race);
void car_free_bodies(void);
void car_free_models(void);
void car_exit(void);
void car_set_grid_race_state(GridRaceState *value);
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
CarProgress *car_get_progress(s32 index);
u32 car_get_ground_normal(u32 index, struct CarGroundNormalOut *out);
void car_get_pos(int index, Vec3 *out);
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
void car_get_prev_pos(int index, Vec3 *out);
u8 car_get_count(void);
u8 car_get_camera_slot(int index);
u16 car_get_restart_timer(int index);
u8 car_get_port(int index);
s8 car_get_kind(s8 index);
s32 car_get_port_car_index(u32 port);
u32 car_has_drifting_corner(u32 index);
void car_get_effect_pos(u32 index, Vec3 *out);
f32 car_get_energy(int index);
u8 car_get_rank(int index);
u8 car_get_index_at_rank(int index);
s16 car_get_camera_road_up_flag(int index);
Car *car_find_data_by_kind(int id);
Car *car_get_data(s8 index);
void *car_get_port_data(s32 port);
void car_get_road_forward(int index, u32 *out);
void car_get_road_up(int index, u32 *out);
u8 car_get_destroy_count(u32 index);
f32 car_calc_fade_alpha(CarBody *car);
void car_set_flash_add_color(CarBody *car);
void car_reset_flash_timers(void);
void car_draw(Car *car, s8 a, Car *b, s16 c, u8 d, f32 x);
void car_draw_main_model(Car *car, s8 index, f32 alpha);
void car_draw_parts_common(Car *self, CarJointSource *joint_source, s8 lod, int flag, f32 f);
void car_draw_parts(Car *self, CarJointSource *joint_source, s8 lod, f32 value);
void car_draw_parts_immediate(Car *self, CarJointSource *joint_source, s8 lod, f32 value);
void car_calc_part_mtxs_from_joints(Car *object, Car *data);
void car_calc_part_mtxs_rgaze(Car *object);
void car_calc_part_mtxs_wcat(Car *object);
void car_calc_part_mtxs_gfox(Car *object);
void car_calc_part_mtxs_itiger(Car *object);
void car_calc_part_mtxs_fsting(Car *object);
void car_calc_part_mtxs_wgoose(Car *object);
void car_calc_part_mtxs_bfalcon(Car *object);
void car_calc_part_mtxs_dclaw(Car *object);
void car_calc_part_mtxs_gstar(Car *object);
void car_calc_part_mtxs_lwy(Car *object);
void car_calc_part_mtxs_mwolf(Car *object);
void car_calc_part_mtxs_spira(Car *object);
void car_calc_part_mtxs_danc(Car *object);
void car_calc_part_mtxs_arobin(Car *object);
void car_calc_part_mtxs_bfang(Car *object);
void car_calc_part_mtxs_sphan(Car *object);
void car_calc_part_mtxs_gpan(Car *object);
void car_calc_part_mtxs_hspeed(Car *object);
void car_calc_part_mtxs_sang(Car *object);
void car_calc_part_mtxs_kmete(Car *object);
void car_calc_part_mtxs_qmete(Car *object);
void car_calc_part_mtxs_tnori(Car *object);
void car_calc_part_mtxs_nthun(Car *object);
void car_calc_part_mtxs_wboar(Car *object);
void car_calc_part_mtxs_hhawk(Car *object);
void car_calc_part_mtxs_wwasp(Car *object);
void car_calc_part_mtxs_mty(Car *object);
void car_calc_part_mtxs_mhurr(Car *object);
void car_calc_part_mtxs_cbear(Car *object);
void car_calc_part_mtxs_bbull(Car *object);
void car_calc_part_mtxs_darks(Car *object);
void car_calc_part_mtxs_fats(Car *object);
void car_calc_part_mtxs_scarp(Car *object);
void car_calc_part_mtxs_pinks(Car *object);
void car_calc_part_mtxs_mgull(Car *object);
void car_calc_part_mtxs_srat(Car *object);
void car_calc_part_mtxs_smoon(Car *object);
void car_calc_part_mtxs_prabbit(Car *object);
void car_calc_part_mtxs_gtaxi(Car *object);
void car_calc_part_mtxs_rrock(Car *object);
void car_calc_part_mtxs_rainp(Car *car);
void car_copy_time(V3 *dst, V3 *src, u32 a, u32 b);
void car_clear_time(u32 *p, u32 val);
void car_calc_mtxA_from_course_pos(CarBody *car, f32 *pos_x, f32 *pos_z);
void car_calc_mtxA_from_restart_pos(void *car);
void car_update_progress_without_race(CarBody *car, s32 reset);
void car_update_progress(CarBody *car, s32 reset, CarRaceClock *race);
void car_init_ranking_without_race(void);
void car_init_ranking(void *race);
void car_update_ranking(struct RaceRanking *race);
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
CarBody *car_get_first_body(void);
void *car_get_kind_ptr(void);
void *car_get_pos_ptr(void);
f32 *car_get_pos_y_ptr(void);
f32 *car_get_pos_z_ptr(void);
s8 *car_get_count_ptr(void);
u32 *car_get_unread_data_bytes_ptr(void);
void *car_get_data_kind_ptr(void);
void *car_get_tex_size_ptr(void);
void *car_get_tex_percent_ptr(void);
void *car_get_vtx_num_ptr(void);
void *car_get_vtx_percent_ptr(void);
f32 car_get_side_gap(u32 a, s32 b);
f32 car_get_course_gap(u32 a, s32 b);
void car_print_tex_list(EntryTable *table);
void car_draw_model_tex_info(CarDbgObj *obj, s8 tex_index, s16 x, s16 y, u32 value, f32 scale);
u32 car_get_kind_flags(s16 index);
s16 car_get_cost(s16 index);
u32 car_is_owned(s16 car_type);
u32 car_is_available_as_rival(s16 index);
s16 car_count_available_as_rival(void);
void car_set_cpu_control(CarBody *car);
void car_set_all_cpu_control(void);
void car_restore_all_player_control(void);
s32 car_is_debug_enabled(void);
void car_set_debug_enabled(u8 value);
void car_measure_lod_draw_times(void);
void SetAllCarLOD(void);
void car_coarsen_lod(Car *car, s32 *value, s32 row);
void car_load_story_model(void);
void car_free_story_model(void);
void car_draw_story_model(void *mtx);
void car_override_color_callback(CarColorCallbackObj *obj);
void car_set_override_color(Car *obj, u32 value);
void car_begin_color_override(uintptr_t value);
void car_end_color_override(void);

/* TU A data */
/* TU A .rodata objects defined at file scope (parse time, before every literal) */
/* read by coli/game functions (car_phys_collide_cars, car_phys_calc_draw_mtx) */
const f32 car_enlarged_scales[4] = {3.0f, 2.0f, 2.0f, 1.5f};
/* TU A .bss (6D820..6E960), retail address order. Types from the uses in main's units (a2 fixes merged). */
static u8 car_debug_enabled = 0;
static Car *car_override_color_car = 0;
static u8 *car_emb_projection_buffer;
void *car_common_textures;
static u32 car_total_vtx_num;
static u32 car_total_tex_size;
static CarHook car_calc_callback;
static u8 car_has_emb_projection;
static s32 car_uses_story_model;
static CarCrashModel car_crash_model;
static GridRaceState *car_grid_race_state;
static u8 car_port_cpu_car_indexes[4];
static s32 car_port_ai_events[4];
static s32 car_dark_fade_timers[30];
static s32 car_hit_flash_timers[30];
static u8 car_player_count;
static uintptr_t car_update_callback;
static u8 car_can_skip_draw[32];
static u8 car_lod_prefers_coarser[0x20];
static s32 car_is_in_dark_area[0x1E];
static u8 car_fade_disabled;
static u8 car_rank_of_index[0x20];
static s8 car_index_at_rank[0x1E];
static f32 car_course_gaps[440];
static f32 car_side_gaps[435];
static u16 car_lod_draw_times[30][5];
static struct { CarList *list; void *texture; } car_story_models;

/* TU A .data (1F1D8..209C0), retail order */
static char car_code_str_rgaze[8] = "RGAZE";
static char car_code_str_wcat[8] = "WCAT";
static char car_code_str_gfox[8] = "GFOX";
static char car_code_str_itiger[8] = "ITIGER";
static char car_code_str_fsting[8] = "FSTING";
static char car_code_str_wgoose[8] = "WGOOSE";
static char car_code_str_bfalcon[8] = "BFALCON";
static char car_code_str_dclaw[8] = "DCLAW";
static char car_code_str_gstar[8] = "GSTAR";
static char car_code_str_lwy[4] = "LWY";
static char car_code_str_mwolf[8] = "MWOLF";
static char car_code_str_spira[8] = "SPIRA";
static char car_code_str_danc[8] = "DANC";
static char car_code_str_arobin[8] = "AROBIN";
static char car_code_str_bfang[8] = "BFANG";
static char car_code_str_sphan[8] = "SPHAN";
static char car_code_str_gpan[8] = "GPAN";
static char car_code_str_hspeed[8] = "HSPEED";
static char car_code_str_sang[8] = "SANG";
static char car_code_str_kmete[8] = "KMETE";
static char car_code_str_qmete[8] = "QMETE";
static char car_code_str_tnori[8] = "TNORI";
static char car_code_str_nthun[8] = "NTHUN";
static char car_code_str_wboar[8] = "WBOAR";
static char car_code_str_hhawk[8] = "HHAWK";
static char car_code_str_wwasp[8] = "WWASP";
static char car_code_str_mty[4] = "MTY";
static char car_code_str_mhurr[8] = "MHURR";
static char car_code_str_cbear[8] = "CBEAR";
static char car_code_str_bbull[8] = "BBULL";
static char car_code_str_darks[8] = "DARKS";
static char car_code_str_fats[8] = "FATS";
static char car_code_str_scarp[8] = "SCARP";
static char car_code_str_pinks[8] = "PINKS";
static char car_code_str_mgull[8] = "MGULL";
static char car_code_str_srat[8] = "SRAT";
static char car_code_str_smoon[8] = "SMOON";
static char car_code_str_prabbit[8] = "PRABBIT";
static char car_code_str_gtaxi[8] = "GTAXI";
static char car_code_str_rrock[8] = "RROCK";
static char car_code_str_rainp[8] = "RAINP";
char *car_code_names[41] = {car_code_str_rgaze, car_code_str_wcat, car_code_str_gfox, car_code_str_itiger, car_code_str_fsting, car_code_str_wgoose, car_code_str_bfalcon, car_code_str_dclaw, car_code_str_gstar, car_code_str_lwy, car_code_str_mwolf, car_code_str_spira, car_code_str_danc, car_code_str_arobin, car_code_str_bfang, car_code_str_sphan, car_code_str_gpan, car_code_str_hspeed, car_code_str_sang, car_code_str_kmete, car_code_str_qmete, car_code_str_tnori, car_code_str_nthun, car_code_str_wboar, car_code_str_hhawk, car_code_str_wwasp, car_code_str_mty, car_code_str_mhurr, car_code_str_cbear, car_code_str_bbull, car_code_str_darks, car_code_str_fats, car_code_str_scarp, car_code_str_pinks, car_code_str_mgull, car_code_str_srat, car_code_str_smoon, car_code_str_prabbit, car_code_str_gtaxi, car_code_str_rrock, car_code_str_rainp};
static char car_file_str_rgaze[8] = "rgaze";
static char car_file_str_wcat[8] = "wcat";
static char car_file_str_gfox[8] = "gfox";
static char car_file_str_itiger[8] = "itiger";
static char car_file_str_fsting[8] = "fsting";
static char car_file_str_wgoose[8] = "wgoose";
static char car_file_str_bfalcon[8] = "bfalcon";
static char car_file_str_dclaw[8] = "dclaw";
static char car_file_str_gstar[8] = "gstar";
static char car_file_str_lwy[4] = "lwy";
static char car_file_str_mwolf[8] = "mwolf";
static char car_file_str_spira[8] = "spira";
static char car_file_str_danc[8] = "danc";
static char car_file_str_arobin[8] = "arobin";
static char car_file_str_bfang[8] = "bfang";
static char car_file_str_sphan[8] = "sphan";
static char car_file_str_gpan[8] = "gpan";
static char car_file_str_hspeed[8] = "hspeed";
static char car_file_str_sang[8] = "sang";
static char car_file_str_kmete[8] = "kmete";
static char car_file_str_qmete[8] = "qmete";
static char car_file_str_tnori[8] = "tnori";
static char car_file_str_nthun[8] = "nthun";
static char car_file_str_wboar[8] = "wboar";
static char car_file_str_hhawk[8] = "hhawk";
static char car_file_str_wwasp[8] = "wwasp";
static char car_file_str_mty[4] = "mty";
static char car_file_str_mhurr[8] = "mhurr";
static char car_file_str_cbear[8] = "cbear";
static char car_file_str_bbull[8] = "bbull";
static char car_file_str_darks[8] = "darks";
static char car_file_str_fats[8] = "fats";
static char car_file_str_scarp[8] = "scarp";
static char car_file_str_pinks[8] = "pinks";
static char car_file_str_mgull[8] = "mgull";
static char car_file_str_srat[8] = "srat";
static char car_file_str_smoon[8] = "smoon";
static char car_file_str_prabbit[8] = "prabbit";
static char car_file_str_gtaxi[8] = "gtaxi";
static char car_file_str_rrock[8] = "rrock";
static char car_file_str_rainp[8] = "rainp";
static char *car_file_names[41] = {car_file_str_rgaze, car_file_str_wcat, car_file_str_gfox, car_file_str_itiger, car_file_str_fsting, car_file_str_wgoose, car_file_str_bfalcon, car_file_str_dclaw, car_file_str_gstar, car_file_str_lwy, car_file_str_mwolf, car_file_str_spira, car_file_str_danc, car_file_str_arobin, car_file_str_bfang, car_file_str_sphan, car_file_str_gpan, car_file_str_hspeed, car_file_str_sang, car_file_str_kmete, car_file_str_qmete, car_file_str_tnori, car_file_str_nthun, car_file_str_wboar, car_file_str_hhawk, car_file_str_wwasp, car_file_str_mty, car_file_str_mhurr, car_file_str_cbear, car_file_str_bbull, car_file_str_darks, car_file_str_fats, car_file_str_scarp, car_file_str_pinks, car_file_str_mgull, car_file_str_srat, car_file_str_smoon, car_file_str_prabbit, car_file_str_gtaxi, car_file_str_rrock, car_file_str_rainp};
static void (*car_part_mtx_funcs[41])(Car *) = {car_calc_part_mtxs_rgaze, car_calc_part_mtxs_wcat, car_calc_part_mtxs_gfox, car_calc_part_mtxs_itiger, car_calc_part_mtxs_fsting, car_calc_part_mtxs_wgoose, car_calc_part_mtxs_bfalcon, car_calc_part_mtxs_dclaw, car_calc_part_mtxs_gstar, car_calc_part_mtxs_lwy, car_calc_part_mtxs_mwolf, car_calc_part_mtxs_spira, car_calc_part_mtxs_danc, car_calc_part_mtxs_arobin, car_calc_part_mtxs_bfang, car_calc_part_mtxs_sphan, car_calc_part_mtxs_gpan, car_calc_part_mtxs_hspeed, car_calc_part_mtxs_sang, car_calc_part_mtxs_kmete, car_calc_part_mtxs_qmete, car_calc_part_mtxs_tnori, car_calc_part_mtxs_nthun, car_calc_part_mtxs_wboar, car_calc_part_mtxs_hhawk, car_calc_part_mtxs_wwasp, car_calc_part_mtxs_mty, car_calc_part_mtxs_mhurr, car_calc_part_mtxs_cbear, car_calc_part_mtxs_bbull, car_calc_part_mtxs_darks, car_calc_part_mtxs_fats, car_calc_part_mtxs_scarp, car_calc_part_mtxs_pinks, car_calc_part_mtxs_mgull, car_calc_part_mtxs_srat, car_calc_part_mtxs_smoon, car_calc_part_mtxs_prabbit, car_calc_part_mtxs_gtaxi, car_calc_part_mtxs_rrock, car_calc_part_mtxs_rainp};
static u8 car_color_list_rgaze[12] = {0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
static u8 car_color_list2_rgaze[12] = {0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
static u8 car_color_list_wcat[12] = {0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
static u8 car_color_list2_wcat[12] = {0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
static u8 car_color_list_gfox[12] = {0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
static u8 car_color_list2_gfox[12] = {0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
static u8 car_color_list_itiger[12] = {0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
static u8 car_color_list2_itiger[12] = {0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
static u8 car_color_list_fsting[12] = {0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
static u8 car_color_list2_fsting[12] = {0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
static u8 car_color_list_wgoose[12] = {0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
static u8 car_color_list2_wgoose[12] = {0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
static u8 car_color_list_bfalcon[12] = {0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
static u8 car_color_list2_bfalcon[12] = {0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
static u8 car_color_list_dclaw[12] = {0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
static u8 car_color_list2_dclaw[12] = {0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
static u8 car_color_list_gstar[12] = {0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
static u8 car_color_list2_gstar[12] = {0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
static u8 car_color_list_lwy[12] = {0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
static u8 car_color_list2_lwy[12] = {0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
static u8 car_color_list_mwolf[12] = {0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
static u8 car_color_list2_mwolf[12] = {0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
static u8 car_color_list_spira[12] = {0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
static u8 car_color_list2_spira[12] = {0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
static u8 car_color_list_danc[12] = {0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
static u8 car_color_list2_danc[12] = {0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
static u8 car_color_list_arobin[12] = {0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
static u8 car_color_list2_arobin[12] = {0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
static u8 car_color_list_bfang[12] = {0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
static u8 car_color_list2_bfang[12] = {0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
static u8 car_color_list_sphan[24] = {0x00, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
static u8 car_color_list2_sphan[24] = {0x00, 0x03, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00, 0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
static u8 car_color_list_gpan[12] = {0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
static u8 car_color_list2_gpan[12] = {0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
static u8 car_color_list_hspeed[168] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x07, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x09, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0A, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0B, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0C, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
static u8 car_color_list2_hspeed[168] = {0x00, 0x00, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0x00, 0xFF, 0xFF, 0xFF, 0x00, 0x00, 0x01, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0x00, 0xFF, 0xFF, 0xFF, 0x00, 0x00, 0x02, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0x00, 0xFF, 0xFF, 0xFF, 0x00, 0x00, 0x03, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0x00, 0xFF, 0xFF, 0xFF, 0x00, 0x00, 0x04, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0x00, 0xFF, 0xFF, 0xFF, 0x00, 0x00, 0x05, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0x00, 0xFF, 0xFF, 0xFF, 0x00, 0x00, 0x06, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0x00, 0xFF, 0xFF, 0xFF, 0x00, 0x00, 0x07, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0x00, 0xFF, 0xFF, 0xFF, 0x00, 0x00, 0x08, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0x00, 0xFF, 0xFF, 0xFF, 0x00, 0x00, 0x09, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0x00, 0xFF, 0xFF, 0xFF, 0x00, 0x00, 0x0A, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0x00, 0xFF, 0xFF, 0xFF, 0x00, 0x00, 0x0B, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0x00, 0xFF, 0xFF, 0xFF, 0x00, 0x00, 0x0C, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0x00, 0xFF, 0xFF, 0xFF, 0x00, 0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
static u8 car_color_list_sang[12] = {0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
static u8 car_color_list2_sang[12] = {0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
static u8 car_color_list_kmete[12] = {0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
static u8 car_color_list2_kmete[12] = {0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
static u8 car_color_list_qmete[12] = {0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
static u8 car_color_list2_qmete[12] = {0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
static u8 car_color_list_tnori[12] = {0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
static u8 car_color_list2_tnori[12] = {0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
static u8 car_color_list_nthun[12] = {0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
static u8 car_color_list2_nthun[12] = {0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
static u8 car_color_list_wboar[12] = {0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
static u8 car_color_list2_wboar[12] = {0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
static u8 car_color_list_hhawk[12] = {0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
static u8 car_color_list2_hhawk[12] = {0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
static u8 car_color_list_wwasp[12] = {0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
static u8 car_color_list2_wwasp[12] = {0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
static u8 car_color_list_mty[12] = {0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
static u8 car_color_list2_mty[12] = {0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
static u8 car_color_list_mhurr[12] = {0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
static u8 car_color_list2_mhurr[12] = {0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
static u8 car_color_list_cbear[12] = {0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
static u8 car_color_list2_cbear[12] = {0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
static u8 car_color_list_bbull[12] = {0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
static u8 car_color_list2_bbull[12] = {0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
static u8 car_color_list_darks[12] = {0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
static u8 car_color_list2_darks[12] = {0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
static u8 car_color_list_fats[12] = {0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
static u8 car_color_list2_fats[12] = {0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
static u8 car_color_list_scarp[12] = {0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
static u8 car_color_list2_scarp[12] = {0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
static u8 car_color_list_pinks[12] = {0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
static u8 car_color_list2_pinks[12] = {0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
static u8 car_color_list_mgull[12] = {0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
static u8 car_color_list2_mgull[12] = {0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
static u8 car_color_list_srat[12] = {0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
static u8 car_color_list2_srat[12] = {0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
static u8 car_color_list_smoon[12] = {0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
static u8 car_color_list2_smoon[12] = {0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
static u8 car_color_list_prabbit[12] = {0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
static u8 car_color_list2_prabbit[12] = {0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
static u8 car_color_list_gtaxi[12] = {0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
static u8 car_color_list2_gtaxi[12] = {0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
static u8 car_color_list_rrock[12] = {0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
static u8 car_color_list2_rrock[12] = {0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
static u8 car_color_list_rainp[12] = {0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
/* 0xFFFF-terminated u16 list, the last entry of car_color_lists points to it */
static u16 car_color_list2_rainp[6] = {0xFFFF, 0, 0, 0, 0, 0};
/* read by car_colchg.rel */
void *car_color_lists[82] = {car_color_list_rgaze, car_color_list_wcat, car_color_list_gfox, car_color_list_itiger, car_color_list_fsting, car_color_list_wgoose, car_color_list_bfalcon, car_color_list_dclaw, car_color_list_gstar, car_color_list_lwy, car_color_list_mwolf, car_color_list_spira, car_color_list_danc, car_color_list_arobin, car_color_list_bfang, car_color_list_sphan, car_color_list_gpan, car_color_list_hspeed, car_color_list_sang, car_color_list_kmete, car_color_list_qmete, car_color_list_tnori, car_color_list_nthun, car_color_list_wboar, car_color_list_hhawk, car_color_list_wwasp, car_color_list_mty, car_color_list_mhurr, car_color_list_cbear, car_color_list_bbull, car_color_list_darks, car_color_list_fats, car_color_list_scarp, car_color_list_pinks, car_color_list_mgull, car_color_list_srat, car_color_list_smoon, car_color_list_prabbit, car_color_list_gtaxi, car_color_list_rrock, car_color_list_rainp, car_color_list2_rgaze, car_color_list2_wcat, car_color_list2_gfox, car_color_list2_itiger, car_color_list2_fsting, car_color_list2_wgoose, car_color_list2_bfalcon, car_color_list2_dclaw, car_color_list2_gstar, car_color_list2_lwy, car_color_list2_mwolf, car_color_list2_spira, car_color_list2_danc, car_color_list2_arobin, car_color_list2_bfang, car_color_list2_sphan, car_color_list2_gpan, car_color_list2_hspeed, car_color_list2_sang, car_color_list2_kmete, car_color_list2_qmete, car_color_list2_tnori, car_color_list2_nthun, car_color_list2_wboar, car_color_list2_hhawk, car_color_list2_wwasp, car_color_list2_mty, car_color_list2_mhurr, car_color_list2_cbear, car_color_list2_bbull, car_color_list2_darks, car_color_list2_fats, car_color_list2_scarp, car_color_list2_pinks, car_color_list2_mgull, car_color_list2_srat, car_color_list2_smoon, car_color_list2_prabbit, car_color_list2_gtaxi, car_color_list2_rrock, car_color_list2_rainp};
static char car_link_state_str_non[4] = "NON";
static char car_link_state_str_master_recv[12] = "MASTER RECV";
static char car_link_state_str_master_send[12] = "MASTER SEND";
static char car_link_state_str_slave_send[12] = "SLAVE SEND";
static char car_link_state_str_slave_recv[12] = "SLAVE RECV";
static char car_link_state_str_init[8] = "INIT";
static char car_link_state_str_test[8] = "TEST";
static char car_link_state_str_testend[8] = "TESTEND";
static char car_link_state_str_setup[8] = "SETUP";
static char car_link_state_str_setup_done[12] = "SETUP_DONE";
static char car_link_state_str_setup_counter[16] = "SETUP_COUNTER";
static char car_link_state_str_setup_cnt_done[16] = "SETUP_CNT_DONE";
static char car_link_state_str_unlink[8] = "UNLINK";
static char car_link_state_str_coin[8] = "COIN";
static char car_link_state_str_entry_wait[12] = "ENTRY_WAIT";
static char car_link_state_str_challenger[12] = "CHALLENGER";
static char car_link_state_str_challenger_ok[16] = "CHALLENGER_OK";
static char car_link_state_str_entry[8] = "ENTRY";
static char car_link_state_str_entry_ok[12] = "ENTRY_OK";
static char car_link_state_str_singlecheck[12] = "SINGLECHECK";
static char car_link_state_str_singlecheck_ok[16] = "SINGLECHECK_OK";
static char car_link_state_str_course[8] = "COURSE";
static char car_link_state_str_course_ok[12] = "COURSE_OK";
static char car_link_state_str_course_data[12] = "COURSE_DATA";
static char car_link_state_str_course_data_ok[16] = "COURSE_DATA_OK";
static char car_link_state_str_machine[8] = "MACHINE";
static char car_link_state_str_machine_ok[12] = "MACHINE_OK";
static char car_link_state_str_config[8] = "CONFIG";
static char car_link_state_str_config_ok[12] = "CONFIG_OK";
static char car_link_state_str_counteradjust[16] = "COUNTERADJUST";
static char car_link_state_str_linkwait[12] = "LINKWAIT";
static char car_link_state_str_linkwaitok[12] = "LINKWAITOK";
static char car_link_state_str_linksel[8] = "LINKSEL";
static char car_link_state_str_linkdeliverystart[20] = "LINKDELIVERYSTART";
static char car_link_state_str_linkdelivery[16] = "LINKDELIVERY";
static char car_link_state_str_linkdeliveryok[16] = "LINKDELIVERYOK";
static char car_link_state_str_linkselok[12] = "LINKSELOK";
static char car_link_state_str_courseview[12] = "COURSEVIEW";
static char car_link_state_str_courseview_ok[16] = "COURSEVIEW_OK";
static char car_link_state_str_linkreq[8] = "LINKREQ";
static char car_link_state_str_linkstandby[12] = "LINKSTANDBY";
static char car_link_state_str_linkok[8] = "LINKOK";
static char car_link_state_str_link[8] = "LINK";
static char car_link_state_str_pause[8] = "PAUSE";
static void *car_link_state_names[50] = {(void *)0x4552524F, (void *)0x52000000, car_link_state_str_non, car_link_state_str_master_recv, car_link_state_str_master_send, car_link_state_str_slave_send, car_link_state_str_slave_recv, car_link_state_str_init, car_link_state_str_test, car_link_state_str_testend, car_link_state_str_setup, car_link_state_str_setup_done, car_link_state_str_setup_counter, car_link_state_str_setup_cnt_done, car_link_state_str_unlink, car_link_state_str_coin, car_link_state_str_entry_wait, car_link_state_str_challenger, car_link_state_str_challenger_ok, car_link_state_str_entry, car_link_state_str_entry_ok, car_link_state_str_singlecheck, car_link_state_str_singlecheck_ok, car_link_state_str_course, car_link_state_str_course_ok, car_link_state_str_course_data, car_link_state_str_course_data_ok, car_link_state_str_machine, car_link_state_str_machine_ok, car_link_state_str_config, car_link_state_str_config_ok, car_link_state_str_counteradjust, car_link_state_str_linkwait, car_link_state_str_linkwaitok, car_link_state_str_linksel, car_link_state_str_linkdeliverystart, car_link_state_str_linkdelivery, car_link_state_str_linkdeliveryok, car_link_state_str_linkselok, car_link_state_str_courseview, car_link_state_str_courseview_ok, car_link_state_str_linkreq, car_link_state_str_linkstandby, car_link_state_str_linkok, car_link_state_str_link, car_link_state_str_pause, car_link_state_names, (void *)0x10507, (void *)0x80C0D10, (void *)0x12170000};  /* fzgx-allow: A2 retail table words, not addresses */
static char car_replay_event_str_overtake[12] = "OVERTAKE";
static char car_replay_event_str_jump[8] = "JUMP";
static char car_replay_event_str_enemyhit[12] = "ENEMYHIT";
static char car_replay_event_str_wallhit[8] = "WALLHIT";
static char car_replay_event_str_sidebyside[12] = "SIDEBYSIDE";
static char car_replay_event_str_start[8] = "START";
static char car_replay_event_str_goal[8] = "GOAL";
static void *car_replay_event_names[9] = {(void *)0x4C415000, car_replay_event_str_overtake, car_replay_event_str_jump, car_replay_event_str_enemyhit, car_replay_event_str_wallhit, car_replay_event_str_sidebyside, car_replay_event_str_start, car_replay_event_str_goal, car_replay_event_names};  /* fzgx-allow: A2 retail table words, not addresses */
static u8 car_unread_4_bytes[4] = {0x06, 0x08, 0x00, 0x00};
static f32 car_skip_draw_screen_size = 5.0f;
static char car_str_vehicle_dir[12] = "vehicle/";
static char car_str_file[8] = "car.c";
static char car_str_parent_dir[4] = "..";
static char car_name_str_red_gazelle[12] = "Red Gazelle";
static char car_japanese_name_str_red_gazelle[16] = "\203\214\203b\203h\203K\203[\203\213";
static char car_name_str_white_cat[12] = "White Cat";
static char car_japanese_name_str_white_cat[20] = "\203z\203\217\203C\203g\203L\203\203\203b\203g";
static char car_name_str_golden_fox[12] = "Golden Fox";
static char car_japanese_name_str_golden_fox[24] = "\203S\201[\203\213\203f\203\223\203t\203H\203b\203N\203X";
static char car_name_str_iron_tiger[12] = "Iron Tiger";
static char car_japanese_name_str_iron_tiger[20] = "\203A\203C\203A\203\223\203^\203C\203K\201[";
static char car_name_str_fire_stingray[16] = "Fire Stingray";
static char car_japanese_name_str_fire_stingray[24] = "\203t\203@\203C\203A\203X\203e\203B\203\223\203O\203\214\203C";
static char car_name_str_wild_goose[12] = "Wild Goose";
static char car_japanese_name_str_wild_goose[16] = "\203\217\203C\203\213\203h\203O\201[\203X";
static char car_name_str_blue_falcon[12] = "Blue Falcon";
static char car_japanese_name_str_blue_falcon[20] = "\203u\203\213\201[\203t\203@\203\213\203R\203\223";
static char car_name_str_deep_claw[12] = "Deep Claw";
static char car_japanese_name_str_deep_claw[16] = "\203f\203B\201[\203v\203N\203\215\201[";
static char car_name_str_great_star[12] = "Great Star";
static char car_japanese_name_str_great_star[16] = "\203O\203\214\201[\203g\203X\203^\201[";
static char car_name_str_little_wyvern[16] = "Little Wyvern";
static char car_japanese_name_str_little_wyvern[20] = "\203\212\203g\203\213\203\217\203C\203o\201[\203\223";
static char car_name_str_mad_wolf[12] = "Mad Wolf";
static char car_japanese_name_str_mad_wolf[16] = "\203}\203b\203h\203E\203\213\203t";
static char car_name_str_super_piranha[16] = "Super Piranha";
static char car_japanese_name_str_super_piranha[20] = "\203X\201[\203p\201[\203s\203\211\203j\203A";
static char car_name_str_death_anchor[16] = "Death Anchor";
static char car_japanese_name_str_death_anchor[16] = "\203f\203X\203A\203\223\203J\201[";
static char car_name_str_astro_robin[12] = "Astro Robin";
static char car_japanese_name_str_astro_robin[16] = "\203A\203X\203g\203\215\203\215\203r\203\223";
static char car_name_str_big_fang[12] = "Big Fang";
static char car_japanese_name_str_big_fang[16] = "\203r\203b\203O\203t\203@\203\223\203O";
static char car_name_str_sonic_phantom[16] = "Sonic Phantom";
static char car_japanese_name_str_sonic_phantom[20] = "\203\\\203j\203b\203N\203t\203@\203\223\203g\203\200";
static char car_name_str_green_panther[16] = "Green Panther";
static char car_japanese_name_str_green_panther[20] = "\203O\203\212\201[\203\223\203p\203\223\203T\201[";
static char car_name_str_hyper_speeder[16] = "Hyper Speeder";
static char car_japanese_name_str_hyper_speeder[20] = "\203n\203C\203p\201[\203X\203s\201[\203_\201[";
static char car_name_str_space_angler[16] = "Space Angler";
static char car_japanese_name_str_space_angler[20] = "\203X\203y\201[\203X\203A\203\223\203O\203\211\201[";
static char car_name_str_king_meteor[12] = "King Meteor";
static char car_japanese_name_str_king_meteor[16] = "\203L\203\223\203O\203\201\203e\203I";
static char car_name_str_queen_meteor[16] = "Queen Meteor";
static char car_japanese_name_str_queen_meteor[16] = "\203N\203C\201[\203\223\203\201\203e\203I";
static char car_name_str_twin_noritta[16] = "Twin Noritta";
static char car_japanese_name_str_twin_noritta[16] = "\203c\203C\203\223\203m\203\212\203b\203^";
static char car_name_str_night_thunder[16] = "Night Thunder";
static char car_japanese_name_str_night_thunder[16] = "\203i\203C\203g\203T\203\223\203_\201[";
static char car_name_str_wild_boar[12] = "Wild Boar";
static char car_japanese_name_str_wild_boar[16] = "\203\217\203C\203\213\203h\203{\203A";
static char car_name_str_blood_hawk[12] = "Blood Hawk";
static char car_japanese_name_str_blood_hawk[16] = "\203u\203\211\203b\203h\203z\201[\203N";
static char car_name_str_wonder_wasp[12] = "Wonder Wasp";
static char car_japanese_name_str_wonder_wasp[16] = "\203\217\203\223\203_\201[\203\217\203X\203v";
static char car_name_str_mighty_typhoon[16] = "Mighty Typhoon";
static char car_japanese_name_str_mighty_typhoon[24] = "\203}\203C\203e\203B\201[\203^\203C\203t\201[\203\223";
static char car_name_str_mighty_hurricane[20] = "Mighty Hurricane";
static char car_japanese_name_str_mighty_hurricane[20] = "\203}\203C\203e\203B\203n\203\212\203P\201[\203\223";
static char car_name_str_crazy_bear[12] = "Crazy Bear";
static char car_japanese_name_str_crazy_bear[16] = "\203N\203\214\203C\203W\201[\203x\203A";
static char car_name_str_black_bull[12] = "Black Bull";
static char car_japanese_name_str_black_bull[16] = "\203u\203\211\203b\203N\203u\203\213";
static char car_name_str_dark_schneider[16] = "Dark Schneider";
static char car_japanese_name_str_dark_schneider[20] = "\203_\201[\203N\203V\203\205\203i\203C\203_\201[";
static char car_name_str_fat_shark[12] = "Fat Shark";
static char car_japanese_name_str_fat_shark[20] = "\203t\203@\203b\203g\203V\203\203\201[\203N";
static char car_name_str_cosmic_dolphin[16] = "Cosmic Dolphin";
static char car_japanese_name_str_cosmic_dolphin[24] = "\203R\203Y\203~\203b\203N\203h\203\213\203t\203B\203\223";
static char car_name_str_pink_spider[12] = "Pink Spider";
static char car_japanese_name_str_pink_spider[20] = "\203s\203\223\203N\203X\203p\203C\203_\201[";
static char car_name_str_magic_seagull[16] = "Magic Seagull";
static char car_japanese_name_str_magic_seagull[20] = "\203}\203W\203b\203N\203V\201[\203K\203\213";
static char car_name_str_silver_rat[12] = "Silver Rat";
static char car_japanese_name_str_silver_rat[16] = "\203V\203\213\203o\201[\203\211\203b\203g";
static char car_name_str_spark_moon[12] = "Spark Moon";
static char car_japanese_name_str_spark_moon[16] = "\203X\203p\201[\203N\203\200\201[\203\223";
static char car_name_str_bunny_flash[12] = "Bunny Flash";
static char car_japanese_name_str_bunny_flash[20] = "\203o\203j\201[\203t\203\211\203b\203V\203\205";
static char car_name_str_groovy_taxi[12] = "Groovy Taxi";
static char car_japanese_name_str_groovy_taxi[20] = "\203O\203\213\201[\203r\201[\203^\203N\203V\201[";
static char car_name_str_rolling_turtle[16] = "Rolling Turtle";
static char car_japanese_name_str_rolling_turtle[20] = "\203\215\201[\203\212\203\223\203O\203^\201[\203g\203\213";
static char car_name_str_rainbow_phoenix[16] = "Rainbow Phoenix";
static char car_japanese_name_str_rainbow_phoenix[24] = "\203\214\203C\203\223\203{\201[\203t\203F\203j\203b\203N\203X";
static char car_str_fmt_sv_tpl[12] = "%s_sv%d.tpl";
static char car_str_fmt_cv_tpl[12] = "%s_cv%d.tpl";
static char car_str_fmt_tpl[8] = "%s.tpl";
static char car_str_fmt_gma[8] = "%s.gma";
static char car_str_fmt_crash_gma[16] = "%s_crash.gma";
static char car_str_fmt_lod_gma[12] = "%s_0%d.gma";
static char car_str_fmt_fmi[8] = "%s.fmi";
static char car_str_common_tex_path[24] = "vehicle/carcmntex.tpl";
static char car_str_crash_model_tpl[20] = "init/crashmdl.tpl";
static char car_str_crash_model_gma[20] = "init/crashmdl.gma";
static char car_str_cmn_a[8] = "cmn_a";
static char car_str_cmn_b[8] = "cmn_b";
static char car_str_cmn_c[8] = "cmn_c";
static char car_str_vehicle_parts_dir[16] = "vehicle_parts/";
static char car_str_common_tex_file[16] = "carcmntex.tpl";
static char car_str_fmt_e_arc[20] = "vehicle/%s_e.arc.lz";
static char car_str_fmt_p_arc[20] = "vehicle/%s_p.arc.lz";
static char car_str_fmt_lod_emb_tpl[16] = "%s_0%demb.tpl";
static char car_str_fmt_emb_tpl[12] = "%s_emb.tpl";
static char car_str_fmt_lod_emb_gma[16] = "%s_0%demb.gma";
static char car_str_fmt_emb_gma[12] = "%s_emb.gma";
static char car_str_two_dirs_up[8] = "../..";
static s8 car_pending_port_cars[4] = {-1, -1, -1, -1};
static s8 car_pending_camera_cars[4] = {-1, -1, -1, -1};
static s8 car_port_car_indexes[4] = {-1, -1, -1, -1};
static char car_str_fmt_player_checksum[20] = "[P %2d] %08x %s\n";
static char car_str_fmt_enemy_checksum[20] = "[E %2d] %08x %s\n";
static char car_str_fmt_final_total[28] = "---- Final Total %08x ----\n";
static char car_str_car_shadow_calc[16] = "CarShadowCalc";
static char car_str_car_shadow_pre_rend[20] = "CarShadowPreRend";
static char car_str_car_disp[8] = "CarDisp";
static char car_str_emb_projection_dummy_obj_put_main[32] = "EmbProjectionDummyObjPutMain";
static char car_str_car_calc[8] = "CarCalc";
static char car_str_enemy_control_main[20] = "EnemyControlMain";
static char car_str_car_update[12] = "CarUpdate";
static char car_str_carcv0[8] = "CARCV0";
static char car_str_carcv1[8] = "CARCV1";
static char car_str_carcv2[8] = "CARCV2";
static char car_str_carcv3[8] = "CARCV3";
static char car_str_carsv0[8] = "CARSV0";
static char car_str_carsv1[8] = "CARSV1";
static char car_str_carsv2[8] = "CARSV2";
static char car_str_carsv3[8] = "CARSV3";
static char car_str_carlod_hi[12] = "CARLOD_HI";
static char car_str_carlod_mhi[12] = "CARLOD_MHI";
static char car_str_carlod_mlow[12] = "CARLOD_MLOW";
static char car_str_carlod_low[12] = "CARLOD_LOW";
static char car_str_carlod_crash[16] = "CARLOD_CRASH";
static char car_str_carlod_nodisp[16] = "CARLOD_NODISP";
static char car_str_fmt_name_count[12] = "%s(%2d)\n";
static char car_str_fmt_line[4] = "%s\n";
static char car_str_fmt_tex_percent[16] = "tex (%2.2f%)\n";
static char car_str_fmt_mdl_percent[16] = "mdl (%2.2f%)\n";
static char car_str_fmt_pxl_percent[16] = "pxl (%2.2f)\n";
/* 207F0..20894: jump table of a switch (compiler-generated) */

/* fzgx:begin car_draw_body_emblem */
#include "game/pad.h"
extern GamePad pad_buttons[4];
#include "mathutil_lc.h"
/* Plain static helper that the retail link removed (strip.txt). Its literals are the only trace: .rodata 3528 f64 0.1,
   created after 7EB8C's 0.0f / 1.19e-7 and before 1.0f. Body inferred from the car_calc_emblem_depth_scale family below (no retail copy). */
static f32 depth_fade_far(f32 z, f64 absZ) {
    f32 result = 0.0f;
    if (absZ < 1.1920928955078125e-07)
        return result;
    if (z < 0.1)
        result = z;
    return 1.0f - result;
}

 
/* car_test.c: the machine test scene (main.rel, one translation unit) */

/* one model of a machine */

/* one level of detail of a machine */

/* the body state of a machine (0x620 bytes) */

/* one machine (0x440 bytes) */

/* one light of the test scene (0xC bytes) */

/* the state of the test scene (0x2C bytes) */

/* one pad's button words */

/* degrees to the 0x10000-per-turn angle unit; folds to an int constant (315 gives 0xE000) */

#define DEG_TO_S16(deg) ((s16)(182.04445f * (deg)))

#define pad_buttons pad_buttons_header_decl


#undef pad_buttons


#define car_test_scene car_test_scene_header_decl

#undef car_test_scene

/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */

#define pad_buttons pad_buttons_header_decl


#undef pad_buttons


#define car_test_scene car_test_scene_header_decl

#undef car_test_scene

// FogOff: main_rel .text:0x0007EAE8 size 0x24

// Wrapper that calls objput_set_fog_enable with argument 0.

#define pad_buttons pad_buttons_header_decl


#undef pad_buttons


#define car_test_scene car_test_scene_header_decl

#undef car_test_scene


void car_draw_body_emblem(Car *car) {
    ListEntry *table;
    s8 index;
    void *value;
    f32 emblem_scale;
    Vec3 vec;

    table = car->emblem_models;
    index = car->lod;

    if (table == 0) {
        return;
    }

    if (car->flags & 0x04000000) {
        value = ((SubEntry *)((MidEntry *)table[index].model)->entries)->first_model;
    } else if (car->kind == 4) {
        value = ((SubEntry *)((MidEntry *)table[index].model)->entries)->second_model;
    } else {
        value = ((SubEntry *)((MidEntry *)table[index].model)->entries)->first_model;
    }


    psvec_set(&vec, mathutilData->mtxA[2][3], mathutilData->mtxA[1][3], mathutilData->mtxA[0][3]);

    emblem_scale = 0.0f;

    if (PPC_FABSF(mathutilData->mtxA[2][3]) < 0.00000011920928955078125) {
        emblem_scale = 0.0f;
    } else if (mathutilData->mtxA[2][3] < 0.15000000074505807) {
        emblem_scale = 1.0f + 0.05f / mathutilData->mtxA[2][3];
    }

    mathutil_mtxA_to_mtx(av_system_mathutil_data->scratchMtx);
    mathutil_mtxA_from_scale_uniform(emblem_scale);
    mathutil_mtxA_mult_right(av_system_mathutil_data->scratchMtx);
    gxutil_load_pos_nrm_mtxA();
    objput_draw_model_immediate(value);
}
/* fzgx:end car_draw_body_emblem */

/* fzgx:begin car_draw_emblem_part_common */
/* 0 when |z| is below epsilon or z is not below the limit, else 1 + k / z. */
static inline f32 car_calc_emblem_depth_scale(f32 z, f64 absZ, f64 limit, f32 k) {
    f32 result = 0.0f;
    if (absZ < 1.1920928955078125e-07) {
        result = 0.0f;
    } else if (z < limit) {
        result = 1.0f + k / z;
    }
    return result;
}

/* The low bound is the result variable itself: retail keeps both in f3. */

static inline f32 car_clampf(f32 x, f32 low, f32 high) {
    if (x < low)
        return low;
    if (x > high)
        return high;
    return x;
}

typedef struct {
    CarModelInfo *set;
    u32 tex;
} CarModelSetRef;

/* depth fade of the current matrix's translation */
static inline f32 car_calc_emblem_part_depth_scale(f32 z, f64 limit, f32 k) {
    Vec3 pos;

    psvec_set(&pos, z, mathutilData->mtxA[1][3], mathutilData->mtxA[0][3]);
    return car_calc_emblem_depth_scale(z, PPC_FABS(z), limit, k);
}

static inline void car_scale_mtxA(f32 fade) {
    mathutil_mtxA_to_mtx(av_system_mathutil_data->scratchMtx);
    mathutil_mtxA_from_scale_uniform(fade);
    mathutil_mtxA_mult_right(av_system_mathutil_data->scratchMtx);
}

void car_draw_emblem_part_common(Car *car, u32 part, u32 flags, f32 alpha) {
    CarModelSetRef (*models)[6];
    void *model;
    f32 lim;
    f32 t;
    f32 rate;
    f32 angle;
    f32 z;

    models = car->emblem_models;
    if (car->flags & 0x4000000) {
        if (flags & 0x40000000) {
            model = NULL;
            if ((s16)part == 1) {
                model = parts_get_cockpit_point(car->parts);
            } else if ((s16)part == 2) {
                model = (void *)parts_get_booster_point(car->parts);
            }
            mathutil_mtxA_translate(model);
        }
        car_scale_mtxA(car_calc_emblem_part_depth_scale(mathutilData->mtxA[2][3], 0.15000000074505807, 0.05000000074505806f));
        gxutil_load_pos_nrm_mtxA();
        gxutil_load_pos_nrm_mtxA();
        objput_draw_model_immediate(models[(s16)part][car->lod].set->entries[0].model);
    } else if (car->kind == 4) {
        if (flags & 0x80000000) {
            Vec3 pos;

            mem_util_copy(&pos, &car->joints[0].pos, sizeof(Vec3));
            mathutil_mtxA_translate(&pos);
            if (car->body != NULL) {
                lim = 30.0f;
                lim = car_clampf(-lim * car->body->angular_momentum.y / 256.0f, -lim, lim);
                mathutil_mtxA_rotate_y(182.04444885253906f * lim);
            }
        } else if (flags & 0x40000000) {
            Vec3 pos;

            mem_util_copy(&pos, &car->joints[0].pos, sizeof(Vec3));
            mathutil_mtxA_translate(&pos);
        }
        car_scale_mtxA(car_calc_emblem_part_depth_scale(mathutilData->mtxA[2][3], 0.15000000074505807, 0.05000000074505806f));
        gxutil_load_pos_nrm_mtxA();
        gxutil_load_pos_nrm_mtxA();
        objput_draw_model_immediate((void *)models[0][car->lod].set->entries[0].model);
    } else if (car->kind == 40) {
        if (flags & 0xC0000000) {  /* fzgx-allow: A1 flag bits, not an address */
            Vec3 pos;

            mem_util_copy(&pos, &car->joints[(s16)part - 1].pos, sizeof(Vec3));
            mathutil_mtxA_translate(&pos);
        }
        if (flags & 0x80000000) {
            t = 0.0f;
            if (car->body != NULL) {
                if (car->body->flags & 0x60) {
                    rate = 180.0f / ((car->body->flags & 0x600000) ? 44.0f : 89.0f);
                    angle = (angle = rate * car->body->boost_timer) < 0.0f ? 0.0f : (angle > 180.0f ? 180.0f : angle);
                    t = mathutil_sin(DEG_TO_S16((s16)angle));
                }
                rate = 60.0f;
                if ((s16)part == 1) {
                    angle = t * rate;
                    mathutil_mtxA_rotate_y(182.04444885253906f * (s16)(360.0f - angle));
                } else {
                    mathutil_mtxA_rotate_y(182.04444885253906f * (s16)(t * rate));
                }
            }
        }
        if (car->lod == 0) {
            z = mathutilData->mtxA[2][3];
            model = models[0][car->lod].set->entries[(s16)part].model;
            car_scale_mtxA(car_calc_emblem_part_depth_scale(z, 0.12999999932944775, 0.029999999329447746f));
            gxutil_load_pos_nrm_mtxA();
        } else {
            model = car->lods[car->lod].info->entries[(s16)part].model;
        }
        gxutil_load_pos_nrm_mtxA();
        objput_draw_model_immediate(model);
    }
}
/* fzgx:end car_draw_emblem_part_common */

/* fzgx:begin car_draw_emblem_part_animated */
void car_draw_emblem_part_animated(void *car, u32 part, f32 alpha) {
    car_draw_emblem_part_common((void *)car, part, 0x80000000, alpha); // retail sentinel
}
/* fzgx:end car_draw_emblem_part_animated */

/* fzgx:begin car_draw_emblem_part_placed */
void car_draw_emblem_part_placed(void *car, u32 part, f32 alpha) {
    car_draw_emblem_part_common((void *)car, part, 0x40000000, alpha); // retail sentinel
}
/* fzgx:end car_draw_emblem_part_placed */

/* fzgx:begin car_draw_emblem_part */
void car_draw_emblem_part(void *car, u32 part, f32 alpha) {
    car_draw_emblem_part_common((void *)car, part, 0, alpha);
}
/* fzgx:end car_draw_emblem_part */

/* fzgx:begin car_load_emblem_models */
#include "game/pad.h"
extern GamePad pad_buttons[4];
#define pad_buttons pad_buttons_header_decl


#undef pad_buttons


#define car_test_scene car_test_scene_header_decl

#undef car_test_scene

void *car_load_emblem_models(void *machine_record, s16 lod_mask) {
    MachineRecord *record = machine_record;
    u8 kind = record->entrant.car;
    s16 count;
    s32 size;
    void *result;

    if (kind == 4) {
        count = 2;
    } else if (kind == 0x28 || kind >= 0x29) {
        count = 3;
    } else {
        count = 1;
    }

    if (!(record->flags & 0x40000000)) {
        archive_change_dir(car_str_vehicle_dir);
        size = count * 0x30;
        result = alloc_from_heap(__OSCurrHeap, size, car_str_file, 0x1d5);
        mem_util_set(result, 0, size);
        car_load_stock_emblem_models(result, record->car, lod_mask);
        archive_change_dir(car_str_parent_dir);
    } else {
        s16 parts[3] = {0, 0, 0};
        s32 i;
        MachinePart *part;

        part = record->parts;
        for (i = 0; i < 3; i++) {
            parts[i] = part->id;
            part++;
        }
        size = 3 * 0x30;
        result = alloc_from_heap(__OSCurrHeap, size, car_str_file, 0x1e2);
        mem_util_set(result, 0, size);
        parts_load_car_emblems(result, parts, lod_mask);
    }
    return result;
}
 
#undef DEG_TO_S16
/* fzgx:end car_load_emblem_models */

/* fzgx:begin car_free_emblem_models */
void car_free_emblem_models(Car *car) {
    u32 shift;
    u32 flags;
    if (car != 0 && car->emblem_models != 0) {
        shift = 6;
        flags = car->flags;
        /* MWCC intrinsic __rlwnm: no C form emits retail's rlwnm (measured; owner 2026-12-04). */
        if ((PPC_RLWNM(flags, shift, 31, 31) != 0)) {
            parts_free_car_emblems(car->emblem_models);
        } else {
            car_free_stock_emblem_models((uintptr_t)car->emblem_models);
        }
        alloc_free_to_heap(__OSCurrHeap, car->emblem_models, (const char *)(&car_str_file), 0x1F7);
        car->emblem_models = 0;
    }
}
/* fzgx:end car_free_emblem_models */

/* fzgx:begin car_get_emblem_work */
uintptr_t car_get_emblem_work(u32 port) {
    s32 player_count;

    if (car_emb_projection_buffer == 0) {
        return 0;
    }

    player_count = game_get_player_count();
    if ((u8)port > player_count) {
        return 0;
    }

    return (uintptr_t)(car_emb_projection_buffer + (u8)port * (0x10000 + 0x440));
}
/* fzgx:end car_get_emblem_work */

/* fzgx:begin car_get_name */
#include "rel/main_rel/car_name.h"
char *car_get_name(s16 car, s16 language, char *name) {
    char *local[41][6] = {
        {(char *)car_name_str_red_gazelle, (char *)car_name_str_red_gazelle, (char *)car_name_str_red_gazelle, (char *)car_name_str_red_gazelle, (char *)car_name_str_red_gazelle, (char *)car_japanese_name_str_red_gazelle},
        {(char *)car_name_str_white_cat, (char *)car_name_str_white_cat, (char *)car_name_str_white_cat, (char *)car_name_str_white_cat, (char *)car_name_str_white_cat, (char *)car_japanese_name_str_white_cat},
        {(char *)car_name_str_golden_fox, (char *)car_name_str_golden_fox, (char *)car_name_str_golden_fox, (char *)car_name_str_golden_fox, (char *)car_name_str_golden_fox, (char *)car_japanese_name_str_golden_fox},
        {(char *)car_name_str_iron_tiger, (char *)car_name_str_iron_tiger, (char *)car_name_str_iron_tiger, (char *)car_name_str_iron_tiger, (char *)car_name_str_iron_tiger, (char *)car_japanese_name_str_iron_tiger},
        {(char *)car_name_str_fire_stingray, (char *)car_name_str_fire_stingray, (char *)car_name_str_fire_stingray, (char *)car_name_str_fire_stingray, (char *)car_name_str_fire_stingray, (char *)car_japanese_name_str_fire_stingray},
        {(char *)car_name_str_wild_goose, (char *)car_name_str_wild_goose, (char *)car_name_str_wild_goose, (char *)car_name_str_wild_goose, (char *)car_name_str_wild_goose, (char *)car_japanese_name_str_wild_goose},
        {(char *)car_name_str_blue_falcon, (char *)car_name_str_blue_falcon, (char *)car_name_str_blue_falcon, (char *)car_name_str_blue_falcon, (char *)car_name_str_blue_falcon, (char *)car_japanese_name_str_blue_falcon},
        {(char *)car_name_str_deep_claw, (char *)car_name_str_deep_claw, (char *)car_name_str_deep_claw, (char *)car_name_str_deep_claw, (char *)car_name_str_deep_claw, (char *)car_japanese_name_str_deep_claw},
        {(char *)car_name_str_great_star, (char *)car_name_str_great_star, (char *)car_name_str_great_star, (char *)car_name_str_great_star, (char *)car_name_str_great_star, (char *)car_japanese_name_str_great_star},
        {(char *)car_name_str_little_wyvern, (char *)car_name_str_little_wyvern, (char *)car_name_str_little_wyvern, (char *)car_name_str_little_wyvern, (char *)car_name_str_little_wyvern, (char *)car_japanese_name_str_little_wyvern},
        {(char *)car_name_str_mad_wolf, (char *)car_name_str_mad_wolf, (char *)car_name_str_mad_wolf, (char *)car_name_str_mad_wolf, (char *)car_name_str_mad_wolf, (char *)car_japanese_name_str_mad_wolf},
        {(char *)car_name_str_super_piranha, (char *)car_name_str_super_piranha, (char *)car_name_str_super_piranha, (char *)car_name_str_super_piranha, (char *)car_name_str_super_piranha, (char *)car_japanese_name_str_super_piranha},
        {(char *)car_name_str_death_anchor, (char *)car_name_str_death_anchor, (char *)car_name_str_death_anchor, (char *)car_name_str_death_anchor, (char *)car_name_str_death_anchor, (char *)car_japanese_name_str_death_anchor},
        {(char *)car_name_str_astro_robin, (char *)car_name_str_astro_robin, (char *)car_name_str_astro_robin, (char *)car_name_str_astro_robin, (char *)car_name_str_astro_robin, (char *)car_japanese_name_str_astro_robin},
        {(char *)car_name_str_big_fang, (char *)car_name_str_big_fang, (char *)car_name_str_big_fang, (char *)car_name_str_big_fang, (char *)car_name_str_big_fang, (char *)car_japanese_name_str_big_fang},
        {(char *)car_name_str_sonic_phantom, (char *)car_name_str_sonic_phantom, (char *)car_name_str_sonic_phantom, (char *)car_name_str_sonic_phantom, (char *)car_name_str_sonic_phantom, (char *)car_japanese_name_str_sonic_phantom},
        {(char *)car_name_str_green_panther, (char *)car_name_str_green_panther, (char *)car_name_str_green_panther, (char *)car_name_str_green_panther, (char *)car_name_str_green_panther, (char *)car_japanese_name_str_green_panther},
        {(char *)car_name_str_hyper_speeder, (char *)car_name_str_hyper_speeder, (char *)car_name_str_hyper_speeder, (char *)car_name_str_hyper_speeder, (char *)car_name_str_hyper_speeder, (char *)car_japanese_name_str_hyper_speeder},
        {(char *)car_name_str_space_angler, (char *)car_name_str_space_angler, (char *)car_name_str_space_angler, (char *)car_name_str_space_angler, (char *)car_name_str_space_angler, (char *)car_japanese_name_str_space_angler},
        {(char *)car_name_str_king_meteor, (char *)car_name_str_king_meteor, (char *)car_name_str_king_meteor, (char *)car_name_str_king_meteor, (char *)car_name_str_king_meteor, (char *)car_japanese_name_str_king_meteor},
        {(char *)car_name_str_queen_meteor, (char *)car_name_str_queen_meteor, (char *)car_name_str_queen_meteor, (char *)car_name_str_queen_meteor, (char *)car_name_str_queen_meteor, (char *)car_japanese_name_str_queen_meteor},
        {(char *)car_name_str_twin_noritta, (char *)car_name_str_twin_noritta, (char *)car_name_str_twin_noritta, (char *)car_name_str_twin_noritta, (char *)car_name_str_twin_noritta, (char *)car_japanese_name_str_twin_noritta},
        {(char *)car_name_str_night_thunder, (char *)car_name_str_night_thunder, (char *)car_name_str_night_thunder, (char *)car_name_str_night_thunder, (char *)car_name_str_night_thunder, (char *)car_japanese_name_str_night_thunder},
        {(char *)car_name_str_wild_boar, (char *)car_name_str_wild_boar, (char *)car_name_str_wild_boar, (char *)car_name_str_wild_boar, (char *)car_name_str_wild_boar, (char *)car_japanese_name_str_wild_boar},
        {(char *)car_name_str_blood_hawk, (char *)car_name_str_blood_hawk, (char *)car_name_str_blood_hawk, (char *)car_name_str_blood_hawk, (char *)car_name_str_blood_hawk, (char *)car_japanese_name_str_blood_hawk},
        {(char *)car_name_str_wonder_wasp, (char *)car_name_str_wonder_wasp, (char *)car_name_str_wonder_wasp, (char *)car_name_str_wonder_wasp, (char *)car_name_str_wonder_wasp, (char *)car_japanese_name_str_wonder_wasp},
        {(char *)car_name_str_mighty_typhoon, (char *)car_name_str_mighty_typhoon, (char *)car_name_str_mighty_typhoon, (char *)car_name_str_mighty_typhoon, (char *)car_name_str_mighty_typhoon, (char *)car_japanese_name_str_mighty_typhoon},
        {(char *)car_name_str_mighty_hurricane, (char *)car_name_str_mighty_hurricane, (char *)car_name_str_mighty_hurricane, (char *)car_name_str_mighty_hurricane, (char *)car_name_str_mighty_hurricane, (char *)car_japanese_name_str_mighty_hurricane},
        {(char *)car_name_str_crazy_bear, (char *)car_name_str_crazy_bear, (char *)car_name_str_crazy_bear, (char *)car_name_str_crazy_bear, (char *)car_name_str_crazy_bear, (char *)car_japanese_name_str_crazy_bear},
        {(char *)car_name_str_black_bull, (char *)car_name_str_black_bull, (char *)car_name_str_black_bull, (char *)car_name_str_black_bull, (char *)car_name_str_black_bull, (char *)car_japanese_name_str_black_bull},
        {(char *)car_name_str_dark_schneider, (char *)car_name_str_dark_schneider, (char *)car_name_str_dark_schneider, (char *)car_name_str_dark_schneider, (char *)car_name_str_dark_schneider, (char *)car_japanese_name_str_dark_schneider},
        {(char *)car_name_str_fat_shark, (char *)car_name_str_fat_shark, (char *)car_name_str_fat_shark, (char *)car_name_str_fat_shark, (char *)car_name_str_fat_shark, (char *)car_japanese_name_str_fat_shark},
        {(char *)car_name_str_cosmic_dolphin, (char *)car_name_str_cosmic_dolphin, (char *)car_name_str_cosmic_dolphin, (char *)car_name_str_cosmic_dolphin, (char *)car_name_str_cosmic_dolphin, (char *)car_japanese_name_str_cosmic_dolphin},
        {(char *)car_name_str_pink_spider, (char *)car_name_str_pink_spider, (char *)car_name_str_pink_spider, (char *)car_name_str_pink_spider, (char *)car_name_str_pink_spider, (char *)car_japanese_name_str_pink_spider},
        {(char *)car_name_str_magic_seagull, (char *)car_name_str_magic_seagull, (char *)car_name_str_magic_seagull, (char *)car_name_str_magic_seagull, (char *)car_name_str_magic_seagull, (char *)car_japanese_name_str_magic_seagull},
        {(char *)car_name_str_silver_rat, (char *)car_name_str_silver_rat, (char *)car_name_str_silver_rat, (char *)car_name_str_silver_rat, (char *)car_name_str_silver_rat, (char *)car_japanese_name_str_silver_rat},
        {(char *)car_name_str_spark_moon, (char *)car_name_str_spark_moon, (char *)car_name_str_spark_moon, (char *)car_name_str_spark_moon, (char *)car_name_str_spark_moon, (char *)car_japanese_name_str_spark_moon},
        {(char *)car_name_str_bunny_flash, (char *)car_name_str_bunny_flash, (char *)car_name_str_bunny_flash, (char *)car_name_str_bunny_flash, (char *)car_name_str_bunny_flash, (char *)car_japanese_name_str_bunny_flash},
        {(char *)car_name_str_groovy_taxi, (char *)car_name_str_groovy_taxi, (char *)car_name_str_groovy_taxi, (char *)car_name_str_groovy_taxi, (char *)car_name_str_groovy_taxi, (char *)car_japanese_name_str_groovy_taxi},
        {(char *)car_name_str_rolling_turtle, (char *)car_name_str_rolling_turtle, (char *)car_name_str_rolling_turtle, (char *)car_name_str_rolling_turtle, (char *)car_name_str_rolling_turtle, (char *)car_japanese_name_str_rolling_turtle},
        {(char *)car_name_str_rainbow_phoenix, (char *)car_name_str_rainbow_phoenix, (char *)car_name_str_rainbow_phoenix, (char *)car_name_str_rainbow_phoenix, (char *)car_name_str_rainbow_phoenix, (char *)car_japanese_name_str_rainbow_phoenix}
    };
    strcpy(name, local[car][language]);
    return name;
}
/* fzgx:end car_get_name */

/* fzgx:begin car_get_file_name */
// Initializes the name test entry and optionally performs its follow-up setup.

char *car_get_file_name(s16 car_type, char *name, s32 use_common_name) {
    strcpy(name, car_file_names[car_type]);
    if (use_common_name == 1) {
        car_get_common_file_name(car_type, name);
    }
    return name;
}
/* fzgx:end car_get_file_name */

/* fzgx:begin car_get_tex_file_name */
char *car_get_tex_file_name(s16 car_type, char *name, u8 suffix, s32 use_common_name) {
    strcpy(name, car_file_names[car_type]);
    if (use_common_name == 1) {
        car_get_common_file_name(car_type, name);
    }
    if (suffix) {
        if (suffix >= 4) {
            sprintf(name, car_str_fmt_sv_tpl, name, suffix - 4);
        } else {
            sprintf(name, car_str_fmt_cv_tpl, name, suffix);
        }
    } else {
        sprintf(name, car_str_fmt_tpl, name);
    }
    return name;
}
#undef GAME_MAIN_REL_CAR_TEST_TYPES_H
/* fzgx:end car_get_tex_file_name */

/* fzgx:begin car_free_data */
static inline s8 car_has_data(Car *car) {
    s32 i;

    if (car == 0) {
        return 0;
    }
    if ((car->flags & 0x4000000) != 0 && car->parts->textures != 0) {
        return 1;
    }
    for (i = 0; i < 4; i++) {
        if (car->tex[i] != 0) {
            return 1;
        }
    }
    return 0;
}

static inline void car_free_tex_lists(Car *car) {
    s16 i;
    uintptr_t tex;

    car->body = 0;
    i = 0;
    while (i < 4) {
        tex = (uintptr_t)car->tex[i];
        if (tex != 0) {
            av_load_free_texture_list((void *)tex);
            car->tex[i] = 0;
        }
        i++;
    }
}

static inline void car_free_lod_models(Car *car) {
    s16 i;
    uintptr_t ptr;

    i = 0;
    while (i < 5) {
        ptr = (uintptr_t)car->lods[i].info;
        if (ptr != 0) {
            av_load_free_model_archive((void *)ptr);
            car->lods[i].info = 0;
        }
        ptr = (uintptr_t)car->lods[i].models;
        if (ptr != 0) {
            alloc_free_to_heap(__OSCurrHeap, (void *)ptr, (const char *)car_str_file, 0x290);
            car->lods[i].models = 0;
        }
        i++;
    }
}

void car_free_data(Car *car) {
    void *ptr;
    s8 flag;
    s16 i;

    if (car != 0) {
        flag = car_has_data(car);
        if (flag) {
            i = 0;
            while (i < 8) {
                ptr = car->tex_copies[i];
                if (ptr != 0) {
                    alloc_free_to_heap(__OSCurrHeap, ptr, (const char *)car_str_file, 0x27D);
                    car->tex_copies[i] = 0;
                    car->tex_copy_sizes[i] = 0;
                }
                i++;
            }
            i = 0;
            while (i < 5) {
                ptr = car->gma_copies[i];
                if (ptr != 0) {
                    alloc_free_to_heap(__OSCurrHeap, ptr, (const char *)car_str_file, 0x284);
                    car->gma_copies[i] = 0;
                    car->gma_copy_sizes[i] = 0;
                }
                i++;
            }
            car_free_tex_lists(car);
            car_free_lod_models(car);
            ptr = car->part_mtxs;
            if (ptr != 0) {
                alloc_free_to_heap(__OSCurrHeap, ptr, (const char *)car_str_file, 0x292);
                car->part_mtxs = 0;
            }
            /* always true: drivers is an array, so this tests its address (retail addic.), not drivers[0] */
            if (car->drivers != 0) {
                driver_free_for_car(car);
            }
            if ((car->flags & 0x4000000) != 0) {
                if (car->parts != 0) {
                    parts_free_car(car->parts);
                }
            }
            if (car != 0) {
                car_free_emblem_models(car);
            }
            car->flags &= ~0x400000;
        }
    }
}
/* fzgx:end car_free_data */

/* fzgx:begin car_free */
// Frees one car.

void car_free(void *car) {
    car_free_data((void *)car);
}
/* fzgx:end car_free */

/* fzgx:begin car_free_array */
void car_free_array(Car *cars, s8 count) {
    s8 i;

    for (i = 0; i < count; i++) {
        car_free_data(&cars[i]);
    }
    alloc_free_to_heap(__OSCurrHeap, cars, (const char *)&car_str_file, 691);
    if (car_common_textures != 0) {
        av_load_free_texture_list(car_common_textures);
        car_common_textures = 0;
    }
}
/* fzgx:end car_free_array */

/* fzgx:begin car_free_stock_array */
void car_free_stock_array(Car *cars) {
    Car *car;
    s32 i;
    void *common_tex;
    void *ptr;
    i = 0;
    car = cars;
    while ((s8)i < 41) {
    car_free_data(car);
    car++;
    i++;
    }
    alloc_free_to_heap(__OSCurrHeap, cars, (const char *)&car_str_file, 709);
    common_tex = car_common_textures;
    ptr = common_tex;
    if (common_tex != 0) {
    av_load_free_texture_list(ptr);
    car_common_textures = 0;
    }
}
/* fzgx:end car_free_stock_array */

/* fzgx:begin car_calc_load_size */
/* Loads every listed machine's parts and returns their total size.
 * REVIEW NOTE: inferred helper. Its s8 parameter is retail's `extsb` of the count, and its own copy of the list pointer
 * and of the per-entry zero are the two register copies retail makes; written directly in car_calc_load_size, 45 words differ. */
static inline s32 load_all(CarListEntry *list, s8 count) {
    u8 *base = (u8 *)car_code_str_rgaze;
    s32 total;
    s8 i;
    u8 j;
    s32 slot;
    char **names;
    CarListEntry *entry;
    s32 sub;
    s16 id;
    s32 bit;
    s16 k;
    s32 flag;
    CarLoadHandle res;
    char buf[0x20];

    total = 0;
    av_file_change_dir((const char *)(base + 0xe0c));
    entry = list;
    names = (char **)(base + 0x324);
    for (i = 0; i < count; entry++, i++) {
        sub = 0;
        flag = 0;
        id = entry->id;
        if (entry->flags & 0x100000) {
            flag = 1;
        }
        strcpy(buf, names[id]);
        if (flag == 1) {
            car_get_common_file_name(id, (void *)buf);
        }
        av_file_change_dir(buf);
        for (j = 0; j < 8; j++) {
            bit = j;
            if (entry->color_mask & (1 << bit)) {
                strcpy(buf, names[id]);
                if (flag == 1) {
                    car_get_common_file_name(id, (void *)buf);
                }
                if (j != 0) {
                    if (j >= 4) {
                        sprintf(buf, (const char *)(base + 0x1358), buf, bit - 4);
                    } else {
                        sprintf(buf, (const char *)(base + 0x1364), buf, bit);
                    }
                } else {
                    sprintf(buf, (const char *)(base + 0x1370), buf);
                }
                if (load_open(buf, &res)) {
                    sub += load_get_size(&res);
                    load_close(&res);
                }
            }
        }
        for (k = 0; k < 5; k++) {
            slot = k;
            if (entry->lod_mask & (1 << slot)) {
                strcpy(buf, names[id]);
                if (flag == 1) {
                    car_get_common_file_name(id, (void *)buf);
                }
                if (k == 0) {
                    sprintf(buf, (const char *)(base + 0x1378), buf);
                } else if (k == 4) {
                    sprintf(buf, (const char *)(base + 0x1380), buf);
                } else {
                    sprintf(buf, (const char *)(base + 0x1390), buf, slot + 1);
                }
                if (load_open(buf, &res)) {
                    sub += load_get_size(&res);
                    load_close(&res);
                }
            }
        }
        strcpy(buf, names[id]);
        if (flag == 1) {
            car_get_common_file_name(id, (void *)buf);
        }
        sprintf(buf, (const char *)(base + 0x139c), buf);
        if (load_open(buf, &res)) {
            sub += load_get_size(&res);
            load_close(&res);
        }
        av_file_change_dir((const char *)(base + 0xe20));
        total += sub;
    }
    av_file_change_dir((const char *)(base + 0xe20));
    return total;
}

s32 car_calc_load_size(CarListEntry *list, s32 count) {
    return load_all(list, count);
}
/* fzgx:end car_calc_load_size */

/* fzgx:begin car_preload */
void car_preload(CarPreloadEntry *entry)
{
    char buf[32];
    s16 id;
    s32 common;
    u8 n;
    s16 i;

    id = entry->id;
    common = 0;
    if (entry->flags & 0x100000) {
        common = 1;
    }
    car_get_file_name(id, buf, common);
    av_file_change_dir(buf);
    for (n = 0; n < 8; n++) {
        if (entry->color_mask & (1 << n)) {
            car_get_file_name(id, buf, common);
            if (n != 0) {
                if (n >= 4) {
                    sprintf(buf, car_str_fmt_sv_tpl, buf, n - 4);
                } else {
                    sprintf(buf, car_str_fmt_cv_tpl, buf, n);
                }
            } else {
                sprintf(buf, car_str_fmt_tpl, buf);
            }
            if (load_get_file_addr(buf) == 0xFFFFFFFF) {
                load_queue_file(buf, 1);
            }
        }
    }
    for (i = 0; i < 5; i++) {
        if (entry->lod_mask & (1 << i)) {
            car_get_file_name(id, buf, common);
            if (i == 0) {
                sprintf(buf, car_str_fmt_gma, buf);
            } else if (i == 4) {
                sprintf(buf, car_str_fmt_crash_gma, buf);
            } else {
                sprintf(buf, car_str_fmt_lod_gma, buf, i + 1);
            }
            if (load_get_file_addr(buf) == 0xFFFFFFFF) {
                load_queue_file(buf, 1);
            }
        }
    }
    car_get_file_name(id, buf, common);
    sprintf(buf, car_str_fmt_fmi, buf);
    if (load_get_file_addr(buf) == 0xFFFFFFFF) {
        load_queue_file(buf, 1);
    }
    av_file_change_dir(car_str_parent_dir);
}
/* fzgx:end car_preload */

/* fzgx:begin car_preload_common_textures */
// Queues the common car texture file.

void car_preload_common_textures(void) {
    load_queue_file(car_str_common_tex_path, 1);
}
/* fzgx:end car_preload_common_textures */

/* fzgx:begin car_preload_crash_models */
void car_preload_crash_models(void) {
    load_queue_file(car_str_crash_model_tpl, 1);
    load_queue_file(car_str_crash_model_gma, 1);
}
/* fzgx:end car_preload_crash_models */

typedef struct {
    u8 pad_0[0x4];
    u32 lod_mask;
} CarEntryLodField;

typedef struct {
    u8 pad_0[0x2];
    u16 id;
} CarEntryIdField;

/* fzgx:begin car_init_load_entry */
void car_init_load_entry(s8 car_id, u8 *entry) {
    u8 data[0x20];

    mem_util_set((void *)data, 0, 0x20);
    ((CarEntryLodField *)data)->lod_mask = 0xF;
    data[8] = 1;
    mem_util_copy(entry, data, 0x20);
    ((CarEntryIdField *)entry)->id = car_id;
}
/* fzgx:end car_init_load_entry */

/* fzgx:begin car_init_load_entry_e */
void car_init_load_entry_e(u16 car_id, u8 *entry) {
    u8 data[0x20];

    mem_util_set((void *)data, 0, 0x20);
    ((CarEntryLodField *)data)->lod_mask = car_get_load_lod_mask(1);
    data[8] = 0x10;
    mem_util_copy(entry, data, 0x20);
    ((CarEntryIdField *)entry)->id = car_id;
}
/* fzgx:end car_init_load_entry_e */

/* fzgx:begin car_init_load_entry_p */
void car_init_load_entry_p(u16 car_id, u8 *entry) {
    u8 data[0x20];

    mem_util_set((void *)data, 0, 0x20);
    ((CarEntryLodField *)data)->lod_mask = car_get_load_lod_mask(0);
    data[8] = 1;
    mem_util_copy(entry, data, 0x20);
    ((CarEntryIdField *)entry)->id = car_id;
}
/* fzgx:end car_init_load_entry_p */

/* fzgx:begin car_init_common_textures */
/* key -> texture slot pairs, 0xFFFF ends the list (av_load_init_external_textures); copied by car_init_common_textures, car_load_data, car_draw */
static const CarTexRemapTable car_tex_remap = {{
        {51, 0}, {1, 1}, {2, 2}, {3, 3}, {4, 47}, {5, 4}, {6, 5}, {7, 6},
        {8, 7}, {9, 8}, {10, 42}, {11, 9}, {12, 43}, {13, 10}, {14, 44}, {15, 11},
        {16, 45}, {17, 12}, {18, 46}, {19, 13}, {20, 14}, {61, 15}, {62, 16}, {63, 17},
        {64, 18}, {65, 19}, {66, 20}, {67, 21}, {68, 22}, {69, 23}, {70, 24}, {71, 25},
        {72, 26}, {73, 27}, {74, 28}, {75, 29}, {76, 52}, {77, 53}, {78, 54}, {79, 55},
        {31, 30}, {32, 31}, {33, 32}, {34, 33}, {35, 34}, {36, 35}, {37, 36}, {38, 37},
        {39, 38}, {40, 39}, {41, 40}, {42, 41}, {80, 56}, {81, 48}, {82, 49}, {83, 50},
        {84, 51}, {0xFFFF, 0}
}};

void car_init_common_textures(void *model) {
    CarTexRemapTable data = car_tex_remap;
    av_load_init_external_textures(model, car_common_textures, data.entries);
}
/* fzgx:end car_init_common_textures */

/* fzgx:begin car_get_common_file_name */
void car_get_common_file_name(s16 car_type, void *name) {
    switch (car_type) {
    case 6:
        strcpy(name, car_str_cmn_a);
        break;
    case 0:
        strcpy(name, car_str_cmn_b);
        break;
    case 1:
        strcpy(name, car_str_cmn_c);
        break;
    }
}
/* fzgx:end car_get_common_file_name */

/* fzgx:begin car_load */
void car_load(void *entry, void *car) {
    car_load_data((void *)entry, (void *)car, 0);
}
/* fzgx:end car_load */

/* fzgx:begin car_load_data */
/* percentage of the arena that *size bytes take */
extern void *OSGetArenaHi(void);
extern void *OSGetArenaLo(void);

static f32 car_calc_arena_percent(u32 *size) {
    return 100.0f * (s32)*size / (u32)((u8 *)OSGetArenaHi() - (u8 *)OSGetArenaLo());
}

static inline void car_init_model_common_textures(CarModelInfo *model) {
    CarTexRemapTable table = car_tex_remap;

    av_load_init_external_textures((void *)model, car_common_textures, table.entries);
}

static inline void car_load_custom_parts(CarDataEntry *entry, Car *car) {
    s16 j;
    s16 k;
    u8 n;

    archive_change_dir((void *)car_str_parent_dir);
    archive_change_dir((void *)car_str_vehicle_parts_dir);
    car->lod_mask = entry->parts.lod_mask = entry->lod_mask;
    parts_load_car(&entry->parts, car->parts);
    car->tex_size = 0;
    car->vtx_num = 0;
    for (j = 0; j < 3U; j++) {
        if (car->parts[j].textures != NULL) {
            car->tex_size += av_disp_calc_tex_size((void *)car->parts[j].textures);
        }
        for (k = 0; k < 6; k++) {
            if ((1 << k) & entry->parts.lod_mask) {
                car_total_vtx_num += av_disp_calc_vtx_num((void *)car->parts[j].lods[k]);
            }
        }
    }
    car_total_tex_size += car->tex_size;
    car->tex_percent = car_calc_arena_percent(&car->tex_size);
    car->vtx_percent = car_calc_arena_percent(&car->vtx_num);
    archive_change_dir((void *)car_str_parent_dir);
    archive_change_dir((void *)car_str_vehicle_dir);
    for (n = 0; n < 8; n++) {
        if ((entry->color_mask & (1 << n)) && !(car->flags & 0x400000)) {
            car->cv = n;
        }
    }
}

void car_load_data(CarDataEntry *entry, Car *car, s32 keep_copies) {
    char name[0x20];
    char buf[0x20];
    char fmi[0x20];
    s16 id;
    u8 n;
    s16 i;
    u8 slot;
    void *texture;
    s32 common;
    CarModelInfo *model;
    CarModel **list;
    s8 count;
    s8 m;

    common = 0;
    if (entry->flags & 0x100000) {
        common = 1;
    }
    if (!(car->flags & 0x400000)) {
        car->index = entry->index;
        car->flags |= entry->flags & 0xF0000000;
        {
            s16 min_screen_sizes[6] = {0x32, 0x1E, 0x14, 0x4, -1, -1};

            car->lods[0].min_screen_size = min_screen_sizes[0];
            car->lods[1].min_screen_size = min_screen_sizes[1];
            car->lods[2].min_screen_size = min_screen_sizes[2];
            car->lods[3].min_screen_size = min_screen_sizes[3];
            car->lods[4].min_screen_size = min_screen_sizes[4];
            car->lods[5].min_screen_size = min_screen_sizes[5];
        }
        car->override_color = -1;
    }
    if (car->flags & 0x04000000) {
        car_load_custom_parts(entry, car);
        return;
    }
    id = entry->id;
    if (id == -1 || id >= 0x29 || id < 0) {
        return;
    }
    if (car_common_textures == 0) {
        car_common_textures = archive_load_tpl((void *)car_str_common_tex_file);
    }
    if (entry->flags & 0x100000) {
        car->flags |= 0x100000;
        common = 1;
    }
    car_get_file_name(id, name, common);
    archive_change_dir((void *)name);
    for (n = 0; n < 8; n++) {
        slot = n % 4;
        if (entry->color_mask & (1 << n)) {
            if (car->tex[slot] != NULL) {
                texture = car->tex[slot];
                continue;
            }
            if (!(car->flags & 0x400000)) {
                car->cv = n;
            }
            car_get_file_name(id, buf, common);
            if (n != 0) {
                if (n >= 4) {
                    sprintf((void *)buf, (void *)car_str_fmt_sv_tpl, buf, n - 4);
                } else {
                    sprintf((void *)buf, (void *)car_str_fmt_cv_tpl, buf, n);
                }
            } else {
                sprintf((void *)buf, (void *)car_str_fmt_tpl, buf);
            }
            if (keep_copies != 0) {
                texture = archive_load_tpl_copy(buf, &car->tex_copies[n], &car->tex_copy_sizes[n]);
            } else {
                car->tex_copies[n] = 0;
                texture = ((void *)archive_load_tpl((void *)buf));
            }
            car_total_tex_size += car->tex_size = av_disp_calc_tex_size((void *)texture);
            car->tex_percent = car_calc_arena_percent(&car->tex_size);
            car->tex[slot] = texture;
        }
    }
    for (i = 0; i < 5; i++) {
        if (!(entry->lod_mask & (1 << i)) || car->lods[i].info != NULL) {
            continue;
        }
        car->lod_mask |= 1 << i;
        if (car->lods[i].info != NULL) {
            continue;
        }
        car_get_file_name(id, buf, common);
        if (i == 0) {
            sprintf((void *)buf, (void *)car_str_fmt_gma, buf);
        } else if (i == 4) {
            sprintf((void *)buf, (void *)car_str_fmt_crash_gma, buf);
        } else {
            sprintf((void *)buf, (void *)car_str_fmt_lod_gma, buf, i + 1);
        }
        if (keep_copies != 0) {
            model = archive_load_gma_copy(buf, texture, &car->gma_copies[i], &car->gma_copy_sizes[i]);
        } else {
            car->gma_copies[i] = 0;
            model = archive_load_gma(buf, texture);
        }
        car_total_vtx_num += av_disp_calc_vtx_num((void *)model);
        car->vtx_num = av_disp_calc_vtx_num((void *)model);
        car->vtx_percent = car_calc_arena_percent(&car->vtx_num);
        count = model->count;
        list = alloc_from_heap(__OSCurrHeap, count * 4, (const char *)car_str_file, 0x49B);
        for (m = 0; m < count; m++) {
            list[m] = model->entries[m].model;
        }
        car_init_model_common_textures(model);
        car->kind = id;
        car->lods[i].info = model;
        car->lods[i].models = list;
    }
    if (!(car->flags & 0x400000)) {
        car_get_file_name(id, fmi, common);
        sprintf((void *)fmi, (void *)car_str_fmt_fmi, fmi);
        archive_copy_file(fmi, car, 0x320);
    }
    if (car->part_count != 0 && car->part_mtxs == NULL) {
        car->part_mtxs = alloc_from_heap(__OSCurrHeap, car->part_count * 0x30, (const char *)car_str_file, 0x4C0);
    }
    archive_change_dir((void *)car_str_parent_dir);
    car->flags |= 0x400000;
}
/* fzgx:end car_load_data */

/* fzgx:begin car_load_array */
void car_load_array(Car *cars, u8 *entries, s8 count) {
    u8 *data;
    Car *car_ptr;
    u8 *entry_ptr;
    s8 i;

    data = (u8 *)&car_code_str_rgaze;
    archive_change_dir((void *)(data + 0xe0c));
    car_ptr = cars;
    entry_ptr = entries;
    if (car_common_textures == 0) {
        car_common_textures = archive_load_tpl( (unsigned char *)(data + 0x140c));
    }

    i = 0;
    while (i < count) {
        if (car_ptr == 0) {
            break;
        }
        car_load_data((void *)entry_ptr, car_ptr, 0);
        car_ptr++;
        entry_ptr += 0x20;
        i++;
    }

    archive_change_dir((void *)(data + 0xe20));
}
/* fzgx:end car_load_array */

/* fzgx:begin car_load_from_archive */
s32 car_load_from_archive(s32 id, s32 mode, s32 use_common_name, void *car)
{
    s16 result;
    char name[0x20];
    CarArcEntry info;
    char path[0x28];

    if (car == NULL) {
        return -1;
    }
    if (mode != 0) {
        CarArcEntry info_init;
        mem_util_set((void *)&info_init, 0, 0x20);
        info_init.lod_mask = car_get_load_lod_mask(1);
        info_init.color_mask = 0x10;
        mem_util_copy(&info, &info_init, 0x20);
        info.id = id;
        car_get_file_name(id, name, use_common_name);
        sprintf((void *)path, (void *)((char *)(((u8 *)car_str_fmt_e_arc))), name);
    } else {
        CarArcEntry info_init;
        mem_util_set((void *)&info_init, 0, 0x20);
        info_init.lod_mask = car_get_load_lod_mask(0);
        info_init.color_mask = 1;
        mem_util_copy(&info, &info_init, 0x20);
        info.id = id;
        car_get_file_name(id, name, use_common_name);
        sprintf((void *)path, (void *)((char *)(((u8 *)car_str_fmt_p_arc))), name);
    }
    result = archive_load(path);
    if (car_common_textures == 0) {
        archive_change_dir((void *)(((u8 *)car_str_vehicle_dir)));
        car_common_textures = archive_load_tpl(((u8 *)car_str_common_tex_file));
        archive_change_dir((void *)(((u8 *)car_str_parent_dir)));
    }
    archive_set_enabled(1);
    archive_change_dir((void *)(((u8 *)car_str_vehicle_dir)));
    car_load_data((void *)&info, (void *)car, 0);
    archive_change_dir((void *)(((u8 *)car_str_parent_dir)));
    archive_set_enabled(0);
    return result;
}
/* fzgx:end car_load_from_archive */

/* fzgx:begin car_free_with_archive */
void car_free_with_archive(s32 arc, void *car) {
    car_free_data((void *)car);
    if ((s16)arc != -1) {
        ArchiveFreeARC((s16)arc);
    }
    if (car_common_textures != 0) {
        av_load_free_texture_list( (car_common_textures));
        car_common_textures = 0;
    }
}
/* fzgx:end car_free_with_archive */

/* fzgx:begin car_load_stock_emblem_models */
void car_load_stock_emblem_models(void **p, s16 idx, s16 mask)
{
    char buf[0x40];
    char name[0x40];

    char **tbl = (char **)car_file_names;
    s32 off = idx;
    void **q;
    s16 i;

    strcpy(name, tbl[off]);
    archive_change_dir(name);
    for (i = 0; i < 3; i++) {
        s16 j = i;
        q = p + i * 2;
        if ((mask & (1 << j)) && q[0] == 0) {
            if (i != 0) {
                strcpy(name, tbl[off]);
                sprintf(buf, (char *)(((u8 *)car_str_fmt_lod_emb_tpl)), name, j + 1);
            } else {
                strcpy(name, tbl[off]);
                sprintf(buf, (char *)(((u8 *)car_str_fmt_emb_tpl)), name);
            }
            q[1] = archive_load_tpl(buf);
            if (i != 0) {
                strcpy(name, tbl[off]);
                sprintf(buf, (char *)(((u8 *)car_str_fmt_lod_emb_gma)), name, j + 1);
            } else {
                strcpy(name, tbl[off]);
                sprintf(buf, (char *)(((u8 *)car_str_fmt_emb_gma)), name);
            }
            q[0] = archive_load_gma(buf, q[1]);
        }
    }
    archive_change_dir(((u8 *)car_str_parent_dir));
}
/* fzgx:end car_load_stock_emblem_models */

/* fzgx:begin car_free_stock_emblem_models */
typedef struct CarEmblemModel {
    void *model;
    void *tex;
} CarEmblemModel;

void car_free_stock_emblem_models(uintptr_t models) {
    CarEmblemModel *emblem;
    void *tex;
    void *model;
    {
        s32 i;
        i = 0;
        emblem = (CarEmblemModel *)models;
        while ((s16)i < 3) {
            tex = emblem->tex;
            if (tex != 0) {
                av_load_free_texture_list(tex);
                emblem->tex = 0;
            }
            model = emblem->model;
            if (model != 0) {
                av_load_free_model_archive(model);
                emblem->model = 0;
            }
            emblem++;
            i++;
        }
    }
}
/* fzgx:end car_free_stock_emblem_models */

/* fzgx:begin car_set_color */
void car_set_color(Car *car, s16 from, s16 to) {
    char buf[0x20];
    s16 fromSlot;
    s16 toSlot;
    s32 flag;
    uintptr_t a;
    CarTexList *model;

    if (car->flags & 0x04000000) {
        car->cv = to;
        return;
    }
    if (from == to) {
        return;
    }
    fromSlot = from % 4;
    toSlot = to % 4;
    if (from / 4 != to / 4) {
        return;
    }
    from = fromSlot;
    if (car->tex[from] == NULL || car->tex[toSlot] != NULL) {
        return;
    }
    flag = 0;
    av_file_change_dir((char *)(((u8 *)car_str_vehicle_dir)));
    if (car->flags & 0x100000) {
        flag = 1;
    }
    av_file_change_dir(car_get_file_name(car->kind, buf, flag));
    model = mdlload_texture_list(car_get_tex_file_name(car->kind, buf, to, flag));
    av_file_change_dir((char *)(((u8 *)car_str_two_dirs_up)));
    car->tex_size = av_disp_calc_tex_size((void *)model);
    a = av_load_get_texture_data((void *)model->file, 0);
    mem_util_copy((void *)(av_load_get_texture_data((void *)car->tex[from]->file, 0)), (void *)a, car->tex_size);
    av_load_free_texture_list(model);
    car->tex[toSlot] = car->tex[from];
    car->tex[from] = NULL;
    car->cv = to;
}
/* fzgx:end car_set_color */

/* fzgx:begin car_set_color_by_mask */
void car_set_color_by_mask(Car *car, u8 fromMask, u8 toMask) {
    s16 i;
    s16 from;
    s16 to;

    for (i = 0; i < 8; i++) {
        u8 bit = 1 << i;
        if (bit == fromMask) {
            from = i;
        }
        if (bit == toMask) {
            to = i;
        }
    }
    car_set_color(car, from, to);
}
/* fzgx:end car_set_color_by_mask */

/* fzgx:begin car_get_lod_model_count */
/* TU A .bss defined here (retail .bss order) */
static CarBody *car_bodies = 0;
static Car *car_records = 0;
static MachineParts *car_part_buffers = 0;
static CarShadow *car_shadows = 0;
static s16 car_custom_car_count = 0;
static s8 car_body_count = 0;
static u8 car_surviving_count = 0;
static u8 car_goal_count = 0;

s8 car_get_lod_model_count(Car *car, s8 lod) {
    if (car == 0 || car->lods[lod].info == 0) {
        return -1;
    }
    return car->lods[lod].info->count;
}
/* fzgx:end car_get_lod_model_count */

/* fzgx:begin car_get_load_lod_mask */
// Returns the mask of the lods to load.

s32 car_get_load_lod_mask(s32 value) {
    switch (value) {
    case 0:
        return 0xD;
    case 1:
        return 0xE;
    case 2:
        return 0xE;
    case 3:
        return 0xF;
    default:
        return -1;
    }
}
/* fzgx:end car_get_load_lod_mask */

/* fzgx:begin car_set_calc_callback */
void car_set_calc_callback(CarHook hook) {
    car_calc_callback = hook;
}
/* fzgx:end car_set_calc_callback */

/* fzgx:begin car_set_all_start_hold */
void car_set_all_start_hold(void) {
    s32 i;
    i = 0;
    while (i < (s8)car_body_count) {
        car_bodies[i].flags |= 0x8000;
        i++;
    }
}
/* fzgx:end car_set_all_start_hold */

/* fzgx:begin car_clear_all_start_hold */
void car_clear_all_start_hold(void) {
    s32 i;

    i = 0;
    while (i < (s8)car_body_count) {
        car_bodies[i].flags &= 0xFFFF7FFF;
        i++;
    }
}
/* fzgx:end car_clear_all_start_hold */

/* fzgx:begin car_get_port_cars */
void car_get_port_cars(void *out) {
    mem_util_copy(out, &car_pending_port_cars, 4);
}
/* fzgx:end car_get_port_cars */

/* fzgx:begin car_set_port_and_camera_slot */
void car_set_port_and_camera_slot(u8 car_index, s8 port, s8 camera_slot) {
    if (port != -1) {
        *((u8 *)&car_pending_port_cars + port) = car_index;
    }
    *((u8 *)&car_pending_camera_cars + camera_slot) = car_index;
}
/* fzgx:end car_set_port_and_camera_slot */

/* fzgx:begin car_compare_load_entry */
s32 car_compare_load_entry(CarPortEntry *a, CarPortEntry *b) {
    u32 flags_a = a->flags & 0xF0000000;
    if (flags_a != 0 && (b->flags & 0xF0000000) == 0) {
        return 1;
    }
    if ((b->flags & 0xF0000000) != 0 && flags_a == 0) {
        return -1;
    }
    return a->id - b->id;
}
/* fzgx:end car_compare_load_entry */

/* fzgx:begin car_compare_index */
s32 car_compare_index(Car *a, Car *b) {
    return a->index - b->index;
}
/* fzgx:end car_compare_index */

/* fzgx:begin car_load_race_cars */
/* car_get_common_file_name: the common file name of cars 0, 1 and 6 */


static inline void car_load_entry_list(Car *car, CarRaceEntry **entry, s8 count) {
    s8 i;

    archive_change_dir(car_str_vehicle_dir);
    if (car_common_textures == 0) {
        car_common_textures = archive_load_tpl((void *)car_str_common_tex_file);
    }
    for (i = 0; i < count; i++) {
        if (car == NULL) {
            break;
        }
        car_load_data((void *)(*entry), car, 0);
        car++;
        (*entry)++;
    }
    archive_change_dir(car_str_parent_dir);
}


/* the part name of a seat entry, with its suffix */

/* the slot numbers of the first bit and of the selected bit */

/* moves a car's part from its first slot to the selected one */

void car_load_race_cars(CarRaceEntry *entries, u32 count, s32 mode) {
    CarRaceEntry sorted[41];
    CarRaceEntry *list;
    CarRaceEntry work[41];
    s16 player_count = 0;
    s16 cpu_count;
    s16 i;
    s16 n;
    s32 flag;
    char path[0x20];
    char name[0x20];
    char path2[0x20];
    char name2[0x20];

    if (mode == 0) {
        mem_util_copy((void *)sorted, (void *)entries, count << 5);
        qsort(sorted, count, 0x20, (int (*)(const void *, const void *))car_compare_load_entry);
        list = sorted;
        for (i = 0, n = 0; i < count; i++) {
            if (list[i].flags & 0x04000000) {
                car_records[i].parts = car_part_buffers[n++];
                car_records[i].kind = list[i].id;
                car_records[i].flags |= 0x04000000;
            }
        }
        car_load_entry_list(car_records, &list, count);
        return;
    }

    mem_util_copy((void *)sorted, (void *)entries, count << 5);
    mem_util_copy((void *)work, (void *)entries, count << 5);
    for (i = 0; i < count; i++) {
        work[i].lod_mask = 0xE;
        work[i].color_mask = 0x10;
        if (work[i].flags & 0xF0000000) {
            work[i].lod_mask = 0xD;
            player_count++;
            work[i].color_mask = 1;
        }
    }
    cpu_count = count - player_count;
    qsort(sorted, count, 0x20, (int (*)(const void *, const void *))car_compare_load_entry);
    qsort(work, count, 0x20, (int (*)(const void *, const void *))car_compare_load_entry);
    for (i = 0, n = 0; i < count; i++) {
        if (work[i].flags & 0x04000000) {
            car_records[i].parts = car_part_buffers[n++];
            car_records[i].kind = sorted[i].id;
            car_records[i].flags |= 0x04000000;
        }
    }
    archive_change_dir(car_str_vehicle_dir);
    if (car_common_textures == 0) {
        car_common_textures = archive_load_tpl((void *)car_str_common_tex_file);
    }
    archive_change_dir(car_str_parent_dir);

    for (i = 0; i < cpu_count; i++) {
        if (!(work[i].flags & 0x04000000)) {
            flag = 0;
            if (work[i].flags & 0x100000) {
                flag = 1;
            }
            car_get_file_name(work[i].id, name, flag);
            sprintf(path, (char *)(car_str_fmt_e_arc), name);
            car_records[i].archive_id = archive_load(path);
        }
    }
    for (i = 0; i < cpu_count; i++) {
        if (car_records[i].flags & 0x04000000) {
            archive_change_dir(car_str_vehicle_dir);
            car_load_data((void *)&work[i], &car_records[i], 0);
            archive_change_dir(car_str_parent_dir);
        } else {
            Car *car;
            archive_set_enabled(1);
            archive_set_disc_fallback(1);
            ArchiveSetCurrent(car_records[i].archive_id);
            archive_change_dir(car_str_vehicle_dir);
            car = &car_records[i];
            if (car == NULL) {
                break;
            }
            car_load_data((void *)&work[i], (void *)car, 0);
            archive_change_dir(car_str_parent_dir);
            archive_set_enabled(0);
            archive_set_disc_fallback(0);
        }
    }
    for (i = 0; i < cpu_count; i++) {
        u8 sel = sorted[i].color_mask;
        if (sel != 0x10) {
            car_set_color_by_mask(&car_records[i], 0x10, sel);
        }
    }

    for (i = cpu_count; i < count; i++) {
        flag = 0;
        if (!(work[i].flags & 0x04000000)) {
            if (work[i].flags & 0x100000) {
                flag = 1;
            }
            car_get_file_name(work[i].id, name2, flag);
            sprintf(path2, (char *)(car_str_fmt_p_arc), name2);
            car_records[i].archive_id = archive_load(path2);
        }
    }
    for (i = cpu_count; i < count; i++) {
        if (car_records[i].flags & 0x04000000) {
            archive_change_dir(car_str_vehicle_dir);
            car_load_data((void *)&work[i], &car_records[i], 0);
            archive_change_dir(car_str_parent_dir);
        } else {
            Car *car;
            archive_set_enabled(1);
            archive_set_disc_fallback(1);
            ArchiveSetCurrent(car_records[i].archive_id);
            archive_change_dir(car_str_vehicle_dir);
            car = &car_records[i];
            if (car == NULL) {
                break;
            }
            car_load_data((void *)&work[i], (void *)car, 0);
            archive_change_dir(car_str_parent_dir);
            archive_set_enabled(0);
            archive_set_disc_fallback(0);
        }
    }
    for (i = cpu_count; i < count; i++) {
        u32 sel = sorted[i].color_mask;
        if (sel & 0xE) {
            car_set_color_by_mask(&car_records[i], 1, sel);
        } else if (sel & 0xE0) {
            car_set_color_by_mask(&car_records[i], 0x10, sel);
        }
    }
}
/* fzgx:end car_load_race_cars */

/* fzgx:begin car_init_models */

// functions or living in its .data block), layouts recovered from every access in the module.

// car_code_str_rgaze: .data size 0x8, 15 refs from car.c


void car_init_models(TaskManager *update_manager, TaskManager *draw_manager, CarInitInput *input, u32 count, u32 load_mode)
{

    u8 *data = (u8 *)&car_code_str_rgaze;
    CarBody *runtimeBase;
    Car *objectBase;
    u32 player_count = 0;
    CarShadow *shadowBase;
    u32 i;
    CarBody *runtime;
    Car *object;
    CarShadow *shadow;
    EffectObject effect;

    car_has_emb_projection = 0;
    if (mode_current == 9 && story_progress.chapter == 6) {
        car_uses_story_model = 1;
        car_load_story_model();
    } else {
        car_uses_story_model = 0;
    }
    if (car_crash_model.tex == 0) {
        car_crash_model.model = archive_load_gma((const char *)(data + 0x13d0), (void *)(car_crash_model.tex = archive_load_tpl(data + 0x13bc)));
    }
    if (count > 30)
        count = 30;
    if (car_records == 0 && car_shadows == 0) {
    car_total_tex_size = 0;
    car_total_vtx_num = 0;
    car_records = alloc_zeroed_from_heap(__OSCurrHeap, count * sizeof(Car), (const char *)(data + 0xe18), 0x7a1);
    for (i = 0; i < count; i++)
        car_records[i].archive_id = -1;
    car_custom_car_count = 0;
    for (i = 0; i < count; i++) {
        if (input[i].flags & 0x04000000)
            car_custom_car_count++;
    }
    if (car_custom_car_count != 0) {
        car_part_buffers = alloc_zeroed_from_heap(__OSCurrHeap, car_custom_car_count * sizeof(MachineParts), (const char *)(data + 0xe18), 0x7aa);
    }
    car_load_race_cars((void *)input, count, load_mode);
    qsort(car_records, count, sizeof(Car), (int (*)(const void *, const void *))car_compare_index);
    runtime = car_bodies;
    object = car_records;
    for (i = 0; i < count; i++, runtime++, object++) {
        object->body = runtime;
        if (object->flags & 0x04000000)
            burner_create_car_burners(runtime, (u8 *)object->parts + 0x6e0);
        else
            burner_create_car_burners(runtime, object);
        mem_util_set(&effect, 0, sizeof(effect));
        effect.type = 1;
        effect.car_index = i;
        effect.user_data = runtime;
        effect_spawn(&effect);
    }
    shadow = alloc_zeroed_from_heap(__OSCurrHeap, count * 0x4c, (const char *)(data + 0xe18), 0x7cc);
    {
        int shadow_count = car_body_count;
        car_shadows = shadow;
        shadowmap_init(shadow, shadow_count);
    }
    driver_load_for_cars(car_records, count);
    driver_set_color_for_cars(car_records, count);
    runtime = car_bodies;
    for (i = 0; i < count; i++) {
        if (runtime[i].port != -1)
            player_count++;
    }
    if (mode_current == 2 || mode_current == 14) {
        if (race_select.mode == 1 || race_select.mode == 3 || race_select.mode == 2) {
            emb_projection_init(car_emb_projection_buffer = alloc_from_heap(__OSCurrHeap, 0x10440, (const char *)(data + 0xe18), 0x7e2), 1);
        } else {
            emb_projection_init(car_emb_projection_buffer = alloc_from_heap(__OSCurrHeap, 0x41100, (const char *)(data + 0xe18), 0x7e7), 4);
        }
        emb_projection_reset_view_counts();
    } else if (mode_current == 12) {
        emb_projection_init(car_emb_projection_buffer = alloc_from_heap(__OSCurrHeap, 0x10440, (const char *)(data + 0xe18), 0x7ee), 1);
        emb_projection_reset_view_counts();
    }
    {
    runtimeBase = car_bodies;
    shadowBase = car_shadows;
    objectBase = car_records;
    for (i = 0; i < count; i++, runtimeBase++, shadowBase++, objectBase++) {
        event_set_manager(update_manager);
        event_set((const char *)(data + 0x14d4), shadowmap_update, shadowBase, 0x16);
        event_set_manager(draw_manager);
        shadowmap_set_target(shadowBase, runtimeBase, objectBase);
        event_set((const char *)(data + 0x14e4), shadowmap_render, shadowBase, 0);
        event_set((const char *)(data + 0x14f8), (TaskCallback)CarDisp, objectBase, 0x11);
        if (mode_current == 10)
            continue;
        if (mode_current == 2 || mode_current == 14 || mode_current == 12) {
            if (mode_current == 14) {
                if (i != game_race_result.player.rank && (game_race_result.player.rank < 3 || count != 1))
                    continue;
            } else if (mode_current != 12 && i >= 4) {
                continue;
            }
            car_init_emblem_projection((void *)draw_manager, i, (void *)objectBase, (void *)car_emb_projection_buffer, player_count);
        }
    }
    }
    }
}

#undef REL_MAIN_REL_CAR_H
#undef REL_MAIN_REL_GLOBALS_H
/* fzgx:end car_init_models */

/* fzgx:begin car_init_emblem_projection */
/* the racer block (0x620 bytes); +0x474 is the controller port, -1 when none */

/* the car object (0x440 bytes a machine) */

/* the emblem projection work area (0x10440 bytes a machine) */

void car_init_emblem_projection(void *manager, u8 index, Car *car, CarEmblemProjection *work_base, u8 player_count) {
    u8 port;
    MachineRecord *record;
    CarEmblemProjection *work;
    s16 lod_mask;
    u8 ok;

    record = NULL;
    if (race_select.flags & 0x40000000) {
        port = car_get_own_player_index();
        if (index != port) {
            return;
        }
    } else {
        port = car->body->port;
    }
    if (mode_current == 2) {
        if (port == 0xFF) {
            return;
        }
        record = &game_get_machine_records_ptr()[port];
    } else if (mode_current == 14) {
        if (game_race_result.player.rank >= 3) {
            record = game_race_result.entries[game_race_result.player.rank].machine;
        } else {
            record = game_race_result.entries[index].machine;
        }
        if (record == NULL) {
            return;
        }
        port = 0;
    } else if (mode_current == 12) {
        port = 0;
        player_count = 1;
        record = game_get_machine_records_ptr();
        if (record->flags & 0x80000000) {
            if (record->flags & 0x40000000) {
                if (car->kind != record->entrant.car) {
                    return;
                }
            } else if (car->kind != record->car) {
                return;
            }
        }
    }
    if (record->entrant.emblem_count == 0) {
        return;
    }
    /* retail forms these four addresses from work_base + 0x10000 and the rest from the work pointer */
    work_base[port].should_skip = 0;
    work_base[port].render = emb_projection_draw_depth_part;
    work_base[port].draw = emb_projection_draw_on_car;
    work_base[port].can_draw = emb_projection_can_draw_car;
    work = &work_base[port];
    work->count = 4;
    work->car = car;
    work->unread_float = 1.0f;
    work->flags = 0x40000000;
    if (mode_current == 14) {
        car->lod = 1;
        work->flags = 0x20000000;
        lod_mask = 2;
    } else if (player_count == 1) {
        car->lod = 0;
        lod_mask = 5;
    } else {
        car->lod = 1;
        lod_mask = 6;
    }
    car->emblem_models = car_load_emblem_models((void *)record, lod_mask);
    if (car->emblem_models == NULL) {
        return;
    }
    ok = emb_projection_setup_machine(record, work);
    if (ok) {
        event_set_manager(manager);
        emb_projection_enable_draw();
        event_set(car_str_emb_projection_dummy_obj_put_main, EmbProjectionDummyObjPutMain, work, 0x12);
    }
    car_has_emb_projection = ok;
}
/* fzgx:end car_init_emblem_projection */

/* fzgx:begin car_get_machine_parameters */
void *car_get_machine_parameters(s16 port, s16 car_type, void *out) {
    MachineRecord *record;
    u32 i;
    u32 *dst;
    u32 *src;

    if (car_type < 41) {
        dst = out;
        src = (u32 *)(0x23800000 + car_type * 0xB4);
        for (i = 0; i < 45; i++) {
            dst[i] = src[i];
        }
    } else {
        if (port == -1) {
            return 0;
        }
        record = &game_get_machine_records_ptr()[port];
        parts_calc_car_parameters(record->parts[0].id, record->parts[1].id, record->parts[2].id, out);
    }
    return out;
}
/* fzgx:end car_get_machine_parameters */

typedef struct {
    u8 pad_0[0x40];
    u32 heap;
} CarUnk484;

/* fzgx:begin car_init_bodies */
/* the name of a custom machine, built from its three parts */

/* REVIEW NOTE: inferred helper. No symbol or string names it; retail's registers in car_init_bodies need the extra copy
 * that inlining a call like this leaves. */
static inline char *machine_name(MachineRecord *record, char *name)
{
    return parts_get_car_name(record->parts[0].id, record->parts[1].id, record->parts[2].id, name, 0);
}

CarBody *car_init_bodies(TaskManager *manager, TaskManager *unused, CarBodySetup *items, u32 count)
{
    s8 selection[4];
    char name[32];
    MachineParameterRecord desc;
    u32 i;
    CarBody *car;
    u32 j;
    s16 port;
    MachineRecord *machine_records;
    u32 size;

    car_grid_race_state = 0;
    car_body_count = count;
    for (i = 0; i < 4; i++) {
        ((u8 *)car_port_cpu_car_indexes)[i] = 0xFF;
    }
    size = count * sizeof(CarBody);
    car_bodies = alloc_from_heap(__OSCurrHeap, size, car_str_file, 0x8DC);
    av_copy_memset_lc(car_bodies, 0, size);
    car_surviving_count = car_body_count;
    car = car_bodies;
    car_goal_count = 0;
    for (i = 0; i < 4; i++) {
        car_port_ai_events[i] = -1;
        car_dark_fade_timers[i] = 0;
    }

    for (i = 0; i < count; i++, car++) {
        car_hit_flash_timers[car->index] = 0;
        for (j = 0; j < 4; j++) {
            car->track_queries[j] = alloc_from_heap(__OSCurrHeap, sizeof(TrackQuery), car_str_file, 0x8EE);
        }
        car->curve_cache = alloc_from_heap(__OSCurrHeap, sizeof(CurveCache), car_str_file, 0x8EF);
        car->progress = alloc_from_heap(__OSCurrHeap, sizeof(CarProgress), car_str_file, 0x8F0);
        machine_records = game_get_machine_records_ptr();
        port = 0;
        car_get_port_cars(selection);
        for (j = 0; j < 4; j++) {
            if (selection[j] == i) {
                selection[j] = -1;
                port = j;
            }
        }
        car_get_machine_parameters(port, items[i].type, &desc);
        car_phys_init(car, &desc);
        if (items[i].type >= 41) {
#if VERSION == VERSION_JPN
            /* the car index, not the player's: fixed in the later versions */
            strncpy(car->name, machine_name(&machine_records[i], name), 31);
#else
            strncpy(car->name, machine_name(&machine_records[port], name), 31);
#endif
            car->name[31] = 0;
        }
        for (j = 0; j < 4; j++) {
            if (car_pending_port_cars[j] == i) {
                car_pending_port_cars[j] = -1;
                car->port = j;
                car_port_car_indexes[j] = i;
            }
            if (car_pending_camera_cars[j] == i) {
                car_pending_camera_cars[j] = -1;
                car->camera_slot = j;
            }
        }
        car->index = i;
        car->kind = items[i].type;
        event_set_manager(manager);
        event_set_create_mask(1);
        event_set(car_str_car_calc, (TaskCallback)CarCalc, car, 7);
        event_clear_create_mask();
        if (car->port == -1) {
            car->flags |= 0x04000200;
            car->cpu_driver = alloc_from_heap(__OSCurrHeap, 0x88, car_str_file, 0x919);
            ((CarUnk484 *)car->cpu_driver)->heap = __OSCurrHeap;
            car->cpu_takeover = 0;
            enemy_ctrl_reset_ai_wrapper(car);
            event_set_create_mask(1);
            event_set(car_str_enemy_control_main, EnemyControlMain, car, 3);
            event_clear_create_mask();
        } else {
            car->flags &= 0xFBFFFDFF;
            car->cpu_driver = 0;
            car_player_count++;
        }
    }
    car_set_race_active(1);
    car_set_calc_callback(NULL);
    car_update_callback = 0;
    DCFlushRange(car_bodies, car_body_count * sizeof(CarBody));
    enemy_ctrl_set_enabled(0);
    return car_bodies;
}
/* fzgx:end car_init_bodies */

/* fzgx:begin car_create_update_event */
/* TU A .bss 6D974..6D97C: defined here (retail .bss order; car_set_race_active stores 6D97C before 6D978) */
static uintptr_t car_init_ranking_callback = 0;
static s32 car_race_inactive = 0;
static u32 car_race_inactive_copy = 0;

// Creates the CarUpdate event and stores the per-car callback.

void car_create_update_event(void *race, TaskManager *manager, void *car_callback) {
    event_set_manager(manager);
    car_update_callback = (uintptr_t)car_callback;
    event_set_create_mask(1);
    event_set(car_str_car_update, (TaskCallback)CarUpdate, race, 9);
    car_init_ranking_callback = (uintptr_t)car_init_ranking;
    event_clear_create_mask();
}
/* fzgx:end car_create_update_event */

/* fzgx:begin car_set_race_active */
void car_set_race_active(s32 enabled) {
    u32 value;

    if (enabled != 0) {
        car_race_inactive_copy = 0;
        value = 0;
    } else {
        car_race_inactive_copy = 1;
        value = 1;
    }
    car_race_inactive = value;
}
/* fzgx:end car_set_race_active */

/* fzgx:begin car_apply_wheel_input */
static inline void car_ramp_slide_up(CarBody *car, f32 a, f32 b, f32 limit)
{
    b = a + b;
    car->slide = b;
    b = car->slide;
    if (b > limit) {
        car->slide = limit;
    }
}

static inline void car_ramp_slide_down(CarBody *car, f32 a, f32 b, f32 limit)
{
    b = a - b;
    car->slide = b;
    b = car->slide;
    if (b < limit) {
        car->slide = limit;
    }
}

void car_apply_wheel_input(CarBody *car)
{
    f32 a;
    s32 idx;
    f32 slide_input;
    u8 b;
    u32 flags;

    idx = car->port;
    slide_input = pad_analog[idx].slide;

    if ((pad_controls[idx].requests >> 4) & 1) {
        a = car->steer;
        if (PPC_FABS(a) > 0.5 && PPC_FABS(a - car->prev_steer) > 0.20000000298023224) {
            car->flags|= 8;
        }
    }
    if (slide_input > 0.1f) {
        car_ramp_slide_up((CarBody *)car, car->slide, 0.12f, 1.0f);
    } else if (slide_input < -0.1f) {
        car_ramp_slide_down((CarBody *)car, car->slide, 0.12f, -1.0f);
    } else {
        car->slide *= 0.9f;
    }
    flags = 0;
    if (slide_input < -0.1f) {
        flags |= 0x10;
    }
    if (slide_input > 0.1f) {
        flags |= 0x20;
    }
    if (flags == 0x10 || flags == 0x20) {
        b = car->side_attack_tap;
        if ((b & 0xf0) == flags) {
            if ((b & 0xf) < 9) {
                car->flags|= 0x20000;
                if (slide_input > 0.0f) {
                    car->side_attack_dir = 1;
                } else {
                    car->side_attack_dir = -1;
                }
                car->side_attack_kick = 0.49f * slide_input;
            } else {
                car->side_attack_tap = flags | 0xa;
            }
        } else {
            car->side_attack_tap = flags | 0xa;
        }
    }
    if (car->brake > 0.1f && car->brake_frames < 0x1e) {
        car->flags|= 0x1000;
    }
    car->flags2 |= 4;
}
/* fzgx:end car_apply_wheel_input */

/* fzgx:begin CarCalc */
#include "game/pad.h"
extern GamePad pad_buttons[4];

static inline void car_clear_input(CarBody *car) {
    car->steer = 0.0f;
    car->pitch = 0.0f;
    car->accel = 0.0f;
    car->brake = 0.0f;
    car->slide = 0.0f;
}

static inline void car_apply_pad_input(CarBody *car) {
    car->slide = pad_analog[car->port].slide;
    car->steer = car->steer * PPC_FABS(car->steer);
    if ((pad_controls[car->port].requests >> 4) & 1) {
        car->flags |= 0x1000;
    }
    car->flags2 &= ~4;
}

void CarCalc(CarBody *car) {
    s32 port;

    car->side_attack_dir = 0;
    car->side_attack_kick = 0.0f;
    if (car->flags & 0x80) {
        car_clear_input(car);
    } else if (car->flags & 0x4000000) {
        enemy_ctrl_apply_ai_output(car);
        if (car_debug_enabled != 0 && ((pad_buttons[1].pressed.buttons >> 10) & 1)) {
            car_restore_all_player_control();
        }
    } else {
        port = (s8)car->port;
        if (port == -1) {
            car_clear_input(car);
        } else {
            if (car_debug_enabled != 0 && ((pad_buttons[1].pressed.buttons >> 10) & 1)) {
                car_set_cpu_control(car);
            }
            car->steer = pad_analog[port].steer;
            car->pitch = pad_analog[port].pitch;
            car->accel = pad_analog[port].accel;
            car->brake = pad_analog[port].brake;
            if (((pad_controls[port].requests >> 7) & 1) && PPC_FABS(car->steer) > 0.8f) {
                car->flags |= 0x20000;
                car->side_attack_kick = 0.4f * car->steer;
                if (car->steer > 0.0f) {
                    car->side_attack_dir = 1;
                } else {
                    car->side_attack_dir = -1;
                }
            }
            if (!(car->flags & 0x8000) && car->run_frames > 60 && ((pad_controls[port].requests >> 5) & 1) &&
                PPC_FABS(car->steer) > 0.2f) {
                car->flags |= 8;
            }
            if ((pad_new_requests[port] >> 2) & 1) {
                car->flags |= 0x2000;
            }
            if ((pad_new_requests[port] >> 6) & 1) {
                car->flags |= 0x40;
            }
            switch (car->controller_kind) {
            case 1:
                car_apply_pad_input(car);
                break;
            case 2:
                if (pad_wheel_steering_on[car->port] != 0) {
                    car_apply_wheel_input((CarBody *)car);
                } else {
                    car_apply_pad_input(car);
                }
                break;
            case 3:
                if (pad_wheel_steering_on[car->port] != 0) {
                    car_apply_wheel_input((CarBody *)car);
                } else {
                    car_apply_pad_input(car);
                }
                break;
            case 4:
                car_apply_wheel_input((CarBody *)car);
                break;
            default:
                car_clear_input(car);
                break;
            }
        }
    }
    if (car_race_inactive != 0) {
        car->flags |= 1;
    }
    if (car_calc_callback != 0) {
        car_calc_callback(car);
    }
    car_phys_update(car);
    car_calc_effect_pos(car);
    if (car_hit_flash_timers[car->index] != 0) {
        car_hit_flash_timers[car->index]--;
    }
}

/* fzgx:end CarCalc */

/* fzgx:begin car_calc_effect_pos */
void car_calc_effect_pos(CarBody *obj) {
    Vec3 local = {0.0f, 0.5f, 0.5f};
    f32 z;
    f32 y;
    f32 x;

    mathutil_mtxA_set_3x3(obj->body_mtx);
    x = obj->pos.x;
    y = obj->pos.y;
    z = obj->pos.z;
    mtx_set_translate((void *)LC_BASE, x, y, z);
    mathutil_mtxA_tf_point(&local, &obj->effect_pos_x);
}
/* fzgx:end car_calc_effect_pos */

/* fzgx:begin car_calc_lod */
s8 car_calc_lod(Car *car, f32 scale)
{
    s8 result = -1;
    s8 level;
    CarModel *object;
    s8 mode;
    s8 value;
    f32 viewport_scale_x;
    f32 viewport_scale_y;
    struct { f32 x, y, z; } vector;
    f32 diameter;
    f32 depth;
    f32 screen_size;
    f32 threshold;

    level = car_find_loaded_lod(car, 1, 0, &value);
    if (car->flags & 0x04000000) {
        object = *car->parts->lods[level]->entries;
    } else {
        object = *car->lods[level].models;
    }
    if (object == 0) {
        return -1;
    }
    diameter = 2.0f * object->radius * scale;
    mathutil_mtxA_from_mtxB_mult_right(car->body->mtx);
    if (test_sphere_in_frustum(&object->center, object->radius) == 0) {
        return 5;
    }
    mathutil_mtxA_tf_point(&object->center, &vector);
    if (vector.z > -1.1920928955078125e-7f) {
        return level;
    }
    depth = -vector.z * get_perspective_tan();
    mode = car_is_seen_from_behind(car->body);
    car_can_skip_draw[car->index] = 0;
    screen_size = 240.0f * diameter / depth;
    if (camera_get_current_viewport_scale(&viewport_scale_x, &viewport_scale_y)) {
        screen_size *= viewport_scale_y;
    }
    if ((s8)screen_is_wide()) {
        screen_size *= 0.75f;
    }
    {
    s8 i;
for (i = 0; i < 6; i++) {
        threshold = car->lods[i].min_screen_size;
        if (i == 3) {
            if (mode == 0) {
                threshold = 2.0f;
            } else if (screen_size < car_skip_draw_screen_size) {
                car_can_skip_draw[car->index] = 1;
            }
        }
        if (screen_size > threshold) {
            if (i > 0) {
                f32 ratio = screen_size / (car->lods[i - 1].min_screen_size + threshold);
                if (ratio > 0.5f) {
                    ((u8 *)&car_lod_prefers_coarser)[car->index] = 0;
                } else {
                    ((u8 *)&car_lod_prefers_coarser)[car->index] = 1;
                }
            } else {
                ((u8 *)&car_lod_prefers_coarser)[car->index] = 1;
            }
            if (i == 4) {
                i = 5;
            }
            result = i;
            break;
        }
        if (threshold < 0.0f) {
            result = i;
            break;
        }
    }
    level = i;
}
    if (result == 5 && car->body != 0 && car->body->accel == 0.0f) {
        car_can_skip_draw[car->index] = 0;
        result--;
    }
    return result;
}
/* fzgx:end car_calc_lod */

/* fzgx:begin car_calc_screen_size */
f32 car_calc_screen_size(Car *obj, s16 index, u8 is_custom, f32 value) {
    f32 saved_value = value;
    CarModel *model;
    CarScreenPoint result;

    if (is_custom != 0) {
        model = obj->parts->lods[index]->models;
    } else {
        model = obj->lods[index].models[0];
    }

    if (model == NULL) {
        return (-1.0f);
    }

    mathutil_mtxA_from_mtxB_mult_right(obj->body->mtx);
    mathutil_mtxA_tf_point(&model->center, &result);

    if (result.value > (-1.1920929e-07f)) {
        return (1000.0f);
    }

    return (240.0f) * ((2.0f) * model->radius * saved_value) / (-result.value * get_perspective_tan());
}
/* fzgx:end car_calc_screen_size */

/* fzgx:begin car_find_loaded_lod */
s8 car_find_loaded_lod(Car *obj, s8 direction, s8 index, s8 *count) {
    s8 i;

    *count = 0;

    if (index == 5) {
        return index;
    }

    if (index < 0 || index > 5) {
        return index < 0 ? 0 : (index > 5 ? 5 : index);
    }

    if (direction == 1) {
        for (i = index; i < 5; i++, (*count)++) {
            if (obj->lod_mask & (1 << i)) {
                return i;
            }
        }
    } else if (direction == -1) {
        for (i = index; i > -1; i--, (*count)++) {
            if (obj->lod_mask & (1 << i)) {
                return i;
            }
        }
    }

    return -1;
}
/* fzgx:end car_find_loaded_lod */

/* fzgx:begin car_get_loaded_lod */
s8 car_get_loaded_lod(Car *car, s8 level) {
    s8 downCount;
    s8 upCount;
    s8 down;
    s8 up;

    up = car_find_loaded_lod(car, 1, level, &upCount);
    down = car_find_loaded_lod(car, -1, level, &downCount);
    if (up == -1 && down == -1) {
        return 3;
    }
    if (up == -1) {
        level = down;
    } else if (down == -1) {
        level = up;
    } else if (upCount > downCount) {
        level = up;
    } else if (upCount < downCount) {
        level = down;
    } else if (car_lod_prefers_coarser[car->index] == 1) {
        level = up;
    } else {
        level = down;
    }
    return level;
}
/* fzgx:end car_get_loaded_lod */

/* fzgx:begin car_get_alpha */
f32 car_get_alpha(Car *obj) {
    if (obj == NULL) {
        return 1.0f;
    }

    if (obj->body == NULL) {
        return 1.0f;
    }

    return car_calc_fade_alpha(obj->body);
}
/* fzgx:end car_get_alpha */

/* fzgx:begin car_select_lod */

s8 car_select_lod(Car *car) {
    if (car->body == NULL) {
        car_get_loaded_lod(car, 3);
    }
    return car_get_loaded_lod(car, car_calc_lod(car, 0.5f));
}
#undef GAME_MAIN_REL_CAR_TEST_TYPES_H
/* fzgx:end car_select_lod */

/* fzgx:begin car_is_seen_from_behind */
/* Unknown retail object: .rodata 3AB8..3B1F, no retail function reads it (s32 -1 pair, then 1.0f / 0.0f words) */
static const u32 car_pad_1[26] = {
    0xFFFFFFFF, 0xFFFFFFFF, 0x3F800000, 0x3F800000, 0x3F800000, 0x3F800000, 0x3F800000, 0x00000000,
    0x00000000, 0x3F800000, 0x00000000, 0x3F800000, 0x00000000, 0x3F800000, 0x00000000, 0x00000000,
    0x3F800000, 0x3F800000, 0x00000000, 0x3F800000, 0x3F800000, 0x3F800000, 0x00000000, 0x00000000,
    0x00000000, 0x3F800000,
};

s8 car_is_seen_from_behind(CarBody *obj) {
    Vec3 view_pos;
    Vec3 interest;
    Vec3 front_point;
    Vec3 delta0;
    Vec3 delta1;
    u32 index;
    f32 result;

    index = (u8)(camera_get_current_view());
    camera_get_view_pos( (u8)(index), (void *)((u32 *)(Vec3 *)(&view_pos)));
    camera_get_view_interest( (u8)(index), (u32 *)(Vec3 *)(&interest));

    psvec_sub(&interest.x, &view_pos.x, &delta0.x);
    mathutil_mtxA_from_mtx((void *)obj->mtx);

    {
        Vec3 basis = {0.0f, 0.0f, -1.0f};
        mathutil_mtxA_tf_point(&basis, (Vec3 *)(&front_point));
    }

    psvec_sub(&front_point.x, &obj->pos.x, &delta1.x);
    result = mathutil_vec_cos_between(&delta0, &delta1);
    return (result > 0.8f);
}
/* fzgx:end car_is_seen_from_behind */

/* fzgx:begin car_get_garage_record */
void *car_get_garage_record(CarGarageRef *obj) {
    s16 index;

    index = -1;
    if (obj->kind >= 0x29) {
        index = obj->kind - 0x32;
    }

    if (index == -1) {
        return NULL;
    }

    return ((u8 *)game_get_machine_records_ptr()) + index * 0x81c0;
}
/* fzgx:end car_get_garage_record */

/* fzgx:begin car_get_port_cpu_car_index */
u8 car_get_port_cpu_car_index(s16 index) {
    return car_port_cpu_car_indexes[(s16)index];
}
/* fzgx:end car_get_port_cpu_car_index */

/* fzgx:begin car_get_crash_model_index */
s16 car_get_crash_model_index(s16 value, s16 divisor) {
    s16 selected = 0;

    switch (value) {
    case 0:
    case 12:
    case 19:
    case 20:
        selected = 0;
        break;
    case 1:
    case 3:
    case 6:
    case 7:
    case 9:
    case 13:
    case 14:
    case 15:
    case 17:
    case 30:
        selected = 1;
        break;
    case 8:
    case 28:
    case 31:
        selected = 2;
        break;
    case 2:
    case 4:
    case 5:
    case 10:
    case 11:
    case 16:
    case 18:
    case 23:
    case 37:
        selected = 3;
        break;
    case 22:
    case 24:
    case 38:
        selected = 4;
        break;
    case 21:
        selected = 5;
        break;
    case 26:
    case 27:
        selected = 6;
        break;
    case 29:
        selected = 7;
        break;
    case 32:
        selected = 8;
        break;
    case 25:
    case 33:
        selected = 9;
        break;
    case 34:
        selected = 10;
        break;
    case 35:
        selected = 11;
        break;
    case 36:
        selected = 12;
        break;
    case 39:
        selected = 13;
        break;
    case 40:
        selected = 14;
        break;
    }

    return (selected % divisor);
}
/* fzgx:end car_get_crash_model_index */

/* fzgx:begin CarDisp */
/* .rodata 3B30..3B67: 14 pointers to the .data strings 20720..207A0 ("CARCV0" .. "CARLOD_NODISP"), from the retail
   relocations. No retail function reads the table (inferred: a debug print that the retail link removed used it).
   The strings stay the named .data objects of the TU data model. */
static char *const car_color_and_lod_names[14] = {
    car_str_carcv0, car_str_carcv1, car_str_carcv2, car_str_carcv3,
    car_str_carsv0, car_str_carsv1, car_str_carsv2, car_str_carsv3,
    car_str_carlod_hi, car_str_carlod_mhi, car_str_carlod_mlow, car_str_carlod_low,
    car_str_carlod_crash, car_str_carlod_nodisp,
};


static inline f64 clamp_01(f32 x) {
    if (x < 0.0) {
        return 0.0;
    }
    return x > 1.0 ? 1.0 : x;
}
/* The TU's .bss objects starting at car_debug_enabled, addressed off one section base. */

/* Nearest set bit of car->lod_mask above (2..4) and at/below (2..0) slot 2. */

void CarDisp(Car *car) {
    GXColor color;
    GXColor shadow;
    u32 flags;
    CarBody *body;
    CarModel *target;
    s8 idx;
    s32 enable;
    s16 mode;
    f32 t;
    f32 scale;
    s16 record_index;

    flags = car->flags;
    body = car->body;
    if (flags & 0x1000000) {
        return;
    }
    idx = car->lod;
    if (idx == 5) {
        return;
    }
    if (flags & 0x4000000) {
        target = *car->parts->lods[idx]->entries;
    } else {
        target = *car->lods[idx].models;
    }
    if (target == NULL) {
        OSReport("No LOD\n");
        return;
    }

    enable = 0;
    if (stcoli_data != NULL && coli_get_trigger_area_flags(&body->pos, 0x2000) != 0) {
        enable = 1;
    }
    car_is_in_dark_area[body->index] = enable;
    if (car_is_in_dark_area[body->index] != 0) {
        mode = stage_get_course_id();
        color = *(GXColor *)background_course_lights[background_index_by_course[mode]]->light->ambient;
        if (mode == 40) {
            if (car_dark_fade_timers[body->index] < 15) {
                car_dark_fade_timers[body->index]++;
            }
            /* fade progress */
            t = car_dark_fade_timers[body->index];
            t = clamp_01(t / 15.0f);
            color.r *= 1.0f - t;
            color.g *= 1.0f - t;
            color.b *= 1.0f - t;
        } else {
            color.r *= 0.01f;
            color.g *= 0.01f;
            color.b *= 0.01f;
        }
        objput_set_ambient_color(color.r / 255.0f, color.g / 255.0f, color.b / 255.0f);
    } else {
        mode = stage_get_course_id();
        if (mode == 40 && car_dark_fade_timers[body->index] > 0) {
            car_dark_fade_timers[body->index]--;
            t = car_dark_fade_timers[body->index];
            t = clamp_01(t / 15.0f);
            color = *(GXColor *)background_course_lights[background_index_by_course[mode]]->light->ambient;
            color.r *= 1.0f - t;
            color.g *= 1.0f - t;
            color.b *= 1.0f - t;
            objput_set_ambient_color(color.r / 255.0f, color.g / 255.0f, color.b / 255.0f);
        }
    }

    if (car_fade_disabled != 0) {
        scale = 1.0f;
    } else {
        scale = car_calc_fade_alpha((void *)body);
    }
    if (car_uses_story_model != 0 && body->index == 0 && !(body->flags & 0x80)) {
        car_draw_story_model((void *)body->mtx);
    }
    if (0.0f != scale) {
        mathutil_mtxA_from_mtxB_mult_right((void *)body->mtx);
        if (test_sphere_in_frustum((void *)&target->center, target->radius) != 0) {
            objput_set_dst_alpha(1, 0xff);
            if (!(car->flags & 0x200000) && 1.0f == scale) {
                if (game_is_paused() == 0) {
                    driver_update_for_car(car);
                }
                driver_draw_for_car(car, 0);
            }
            record_index = -1;
            if (body->kind >= 41) {
                record_index = body->kind - 50;
            }
            parts_set_color_record(record_index == -1 ? NULL : &game_get_machine_records_ptr()[record_index]);
            car_set_flash_add_color(car->body);
            if (car->flags & 0x40000) {
                GXColor zero_flash_add_color = {0, 0, 0, 0};
                objput_set_add_color_u8(&zero_flash_add_color);
            }
            if (car->flags & 0x200000) {
                gxutil_load_pos_nrm_mtxA();
                objput_draw_model(((BurnerList *)car_crash_model.model)->items[car_get_crash_model_index(car->kind, ((BurnerList *)car_crash_model.model)->count) * 2]);
            } else {
                if (car_is_forced_mid_lod(body->index)) {
                    idx = car_get_loaded_lod(car, 2);
                }
                car_draw(car, idx, car, 1, car->cv, scale);
            }
            {
                GXColor reset_add_color = {0, 0, 0, 0};
                objput_set_add_color_u8(&reset_add_color);
            }
            objput_set_dst_alpha(0, 0);
        }
        if (!(car->flags & 0x200000)) {
            shadow.r = 0;
            shadow.g = 0;
            shadow.b = 0;
            shadow.a = 128.0f * scale;
            shadowmap_queue_quad((u8 *)car_shadows + body->index * 0x4c, &shadow);
        }
    }

    if (car_is_in_dark_area[body->index] != 0) {
        color = *(GXColor *)background_course_lights[background_index_by_course[mode]]->light->ambient;
        objput_set_ambient_color(color.r / 255.0f, color.g / 255.0f, color.b / 255.0f);
    }
}
/* fzgx:end CarDisp */

/* fzgx:begin CarUpdate */
/* Unknown retail object: .data 2089C, a debug format string no retail function reads (after CarDisp's literal) */
static char car_str_fmt_speed_per_frame[12] = "%2.2f m/f\n";

void CarUpdate(struct RaceRanking *race) {
CarUpdateStateView *state;
u32 i;
u32 j;
u8 forced;
s32 wasSet;
u32 flags;
u32 bit;
Car *a;
Car *b;
CarBody *car;
s32 slot;
u8 best;
u8 rank;
state = (CarUpdateStateView *)&car_debug_enabled;
forced = 0;
flags = race->flags;
bit = flags & 0x200000;
wasSet = (flags >> 21) & 1;
if (race != ((void *)0) ) {
if (flags & 0x20) {
race = ((void *)0) ;
} else if (!(flags & 0x4000) || bit) {
forced = 1;
race->flags |= 0x200000;
}
}
for (i = 0; i < state->count; i++) {
for (j = i + 1; j < state->count; j++) {
if (car_phys_collide_cars(&state->cars[i], &state->cars[j]) != 0) {
a = car_get_data((state->cars)[i].index);
b = car_get_data((state->cars)[j].index);
if (a->flags & 0x200000) {
car_phys_crash((void *)&state->cars[i]);
}
if (b->flags & 0x200000) {
car_phys_crash((void *)&state->cars[j]);
}
effect_car_spawn_car_hit(i, j);
}
}
}
for (car = (state->cars), j = 0; j < state->count; j++, car++) {
if (car->flags2 & 8) {
mathutil_mtxA_from_mtx((void *)car->body_mtx);
mathutil_mtxA_set_translate(&car->pos);
car_phys_collide_course(car);
}
}
for (car = state->cars, i = 0; i < state->count; i++, car++) {
car_phys_end_frame(car);
}
for (car = state->cars, i = 0; i < state->count; i++, car++) {
car_update_progress(car, 0, (void *)race);
}
if (!forced && state->refill_energy == 0) {
for (car = state->cars, i = 0; i < state->count; i++, car++) {
CarProgress *info = car->progress;
if (!(car->flags & 0x08010000) && race != ((void *)0) ) {
s32 ok = info->lap >= race->lap;
ok &= state->refill_energy == 0 && !(race->flags & 0x40);
if (ok) {
car_phys_finish_race(car);
}
}
}
} else {
for (car = state->cars, i = 0; i < state->count; i++, car++) {
car->energy = 100.0f;
}
}
if (race != ((void *)0) ) {
state->ranking_callback(race);
state->ranking_callback = car_update_ranking;
race->slotMask = 0;
best = state->count;
for (car = state->cars, i = 0; i < state->count; i++, car++) {
slot = -1;
if (!(car->flags & 0x20000000)) {
if (i < ((u32)game_get_player_count())) {
slot = i;
} else {
rank = car->progress->rank;
if (rank < best) {
slot = 4;
best = rank;
}
}
if (slot != -1) {
race->slotMask |= 1 << slot;
race->slots[slot] = car->pos;
}
}
}
}
if (state->carHook != ((void *)0) ) {
for (car = state->cars, i = 0; i < state->count; i++, car++) {
state->carHook(car);
}
}
state->refill_energy = state->refill_energy_request != 0;
if (race != ((void *)0) && wasSet == 0) {
race->flags &= ~0x200000;
}
}
/* fzgx:end CarUpdate */

/* fzgx:begin car_free_bodies */
void car_free_bodies(void) {

    u32 i;
    CarBody *car;
    u32 j;
    u32 t;
    ((s8 *)(((u8 *)car_pending_port_cars)))[0] = -1;
    ((s8 *)(((u8 *)car_pending_camera_cars)))[0] = -1;
    ((s8 *)(((u8 *)car_port_car_indexes)))[0] = -1;
    ((s8 *)(((u8 *)car_pending_port_cars)))[1] = -1;
    ((s8 *)(((u8 *)car_pending_camera_cars)))[1] = -1;
    ((s8 *)(((u8 *)car_port_car_indexes)))[1] = -1;
    ((s8 *)(((u8 *)car_pending_port_cars)))[2] = -1;
    ((s8 *)(((u8 *)car_pending_camera_cars)))[2] = -1;
    ((s8 *)(((u8 *)car_port_car_indexes)))[2] = -1;
    ((s8 *)(((u8 *)car_pending_port_cars)))[3] = -1;
    ((s8 *)(((u8 *)car_pending_camera_cars)))[3] = -1;
    ((s8 *)(((u8 *)car_port_car_indexes)))[3] = -1;
    car = car_bodies;
    for (i = 0; i < car_body_count; i++, car++) {
        if (car->cpu_driver != 0) {
            t = OSSetCurrentHeap(((CarUnk484 *)car->cpu_driver)->heap);
            alloc_free_to_heap(__OSCurrHeap, car->cpu_driver, (const char *)car_str_file, 0xdd2);
            car->cpu_driver = 0;
            OSSetCurrentHeap(t);
        }
        for (j = 0; j < 4; j++) {
            if (car->track_queries[j] != 0) {
                alloc_free_to_heap(__OSCurrHeap, car->track_queries[j], (const char *)car_str_file, 0xdd9);
                car->track_queries[j] = 0;
            }
        }
        if (car->curve_cache != 0) {
            alloc_free_to_heap(__OSCurrHeap, car->curve_cache, (const char *)car_str_file, 0xddf);
            car->curve_cache = 0;
        }
        if (car->progress != 0) {
            alloc_free_to_heap(__OSCurrHeap, car->progress, (const char *)car_str_file, 0xde4);
            car->progress = 0;
        }
    }
    get_line_clear();
    alloc_free_to_heap(__OSCurrHeap, car_bodies, (const char *)car_str_file, 0xdeb);
    car_bodies = 0;
    car_body_count = 0;
    car_player_count = 0;
}
/* fzgx:end car_free_bodies */

/* fzgx:begin car_free_models */
void car_free_models(void) {
    s16 i;
    uintptr_t emb_buffer;
    uintptr_t t;

    shadowmap_free((void *)car_shadows, car_body_count);
    alloc_free_to_heap(__OSCurrHeap, car_shadows, car_str_file, 0xdfa);

    for (i = 0; i < car_body_count; i++) {
        if (car_records[i].archive_id != -1) {
            ArchiveFreeARC(car_records[i].archive_id);
            car_records[i].archive_id = -1;
        }
    }
    car_free_array(car_records, car_body_count);

    t = (uintptr_t)car_part_buffers;
    if (t) {
        alloc_free_to_heap(__OSCurrHeap, (void *)t, car_str_file, 0xdff);
        car_part_buffers = 0;
    }
    car_custom_car_count = 0;
    effect_free_type(1);
    car_shadows = 0;
    car_records = 0;
    if (car_crash_model.tex) {
        av_load_free_texture_list((void *)car_crash_model.tex);
        av_load_free_model_archive((void *)car_crash_model.model);
        car_crash_model.tex = 0;
        car_crash_model.model = 0;
    }
    if (car_uses_story_model != 0) {
        car_free_story_model();
    }
    if (mode_current == 14 || mode_current == 2 || mode_current == 12) {
        emb_projection_disable_draw();
        emb_buffer = (uintptr_t)car_emb_projection_buffer;
        if (emb_buffer) {
            alloc_free_to_heap(__OSCurrHeap, (void *)emb_buffer, car_str_file, 0xe1b);
            car_emb_projection_buffer = 0;
        }
    }
}
/* fzgx:end car_free_models */

/* fzgx:begin car_exit */
void car_exit(void) {
    car_free_models();
    car_free_bodies();
}
/* fzgx:end car_exit */

/* fzgx:begin car_set_grid_race_state */
void car_set_grid_race_state(GridRaceState *value) {
    car_grid_race_state = value;
}
/* fzgx:end car_set_grid_race_state */

/* fzgx:begin car_compare_grid_order */
s32 car_compare_grid_order(s16 *a, s16 *b) {
    GridRaceState *obj;
    CarBody *entry_a;
    CarBody *entry_b;
    s16 ia = *a;
    s16 ib = *b;

    entry_a = &car_bodies[ia];
    obj = car_grid_race_state;
    entry_b = &car_bodies[ib];

    if (((0) != obj) && obj->race_index != 0) {
        u16 index = obj->race_index - 1;
        u8 *data = obj->race_places;

        return (data + entry_b->index * 0xA0)[index] -
               (data + entry_a->index * 0xA0)[index];
    }
    return (s8)entry_a->port - (s8)entry_b->port;
}
/* fzgx:end car_compare_grid_order */

/* fzgx:begin car_place_on_start_grid_common */
void car_place_on_start_grid_common(f32 speed) {
    s16 order[48];
    CarGridColiState *result;
    CarBody *car;
    s32 count;
    s32 i;
    f32 value;

    value = 0.0f;
    if (mode_current == 12) {
        for (i = 0; i < car_body_count; i++) {
            order[i] = game_grid_slots[i].car_index;
        }
    } else {
        for (i = 0; i < car_body_count; i++) {
            order[i] = i;
        }
        qsort(order, car_body_count, 2, (int (*)(const void *, const void *))car_compare_grid_order);
    }

    if (stcoli_data != 0) {
        result = (CarGridColiState *)coli_get_state();
        count = stcoli_data->segment_count;
        if (count > 0) {
            count--;
        } else {
            count = 0;
        }
        coli_calc_road_frames(1.0f, count, 0);
        value = result->value;
    }

    for (i = 0; i < car_body_count; i++) {
        car = &car_bodies[order[i]];
        if (car_records != 0) {
            car_records[order[i]].flags &= ~0x200000;
            car_records[order[i]].flags &= ~0x1000000;
        }
        if (car_grid_race_state != 0) {
            car_grid_race_state->rank_order[order[i]] = i;
        }
        car_rank_of_index[i] = order[i];
        car_index_at_rank[order[i]] = i;
        car_calc_mtxA_from_grid_slot(i, value);
        car_reset_at_speed(car, speed);
    }
    car_init_ranking_without_race();
}
/* fzgx:end car_place_on_start_grid_common */

typedef struct {
    u8 pad_0[0x68];
    f32 road_flat_width;
} CarRoadFrame;

/* fzgx:begin car_calc_mtxA_from_grid_slot */
void car_calc_mtxA_from_grid_slot(s32 index, f32 road_flat_width) {
    f32 *px;
    f32 base[5] = {19.0f, 15.0f, 19.0f, 19.0f, 19.0f};
    f32 step[5] = {12.9f, 13.0f, 13.0f, 13.0f, 13.0f};
    u8 count[5] = {6, 1, 4, 6, 2};
    f32 scale[5] = {0.5f, 0.5f, 0.5f, 0.5f, 0.2f};
    f32 sign[5] = {1.0f, 1.0f, -1.0f, -1.0f, 1.0f};
    u8 kind;
    u8 *p;
    int hit;
    f32 z;
    u8 n;
    Vec3 pos;
    f32 height;
    f32 k;
    f32 offset;
    f32 start;

    /* course 37, 39 or 43 in story mode (mode 9), or course 45, picks its own table entry */
    if (mode_current == 9 && stage_get_course_id() == 37) {
        kind = 1;
    } else if (mode_current == 9 && stage_get_course_id() == 39) {
        kind = 2;
    } else if (mode_current == 9 && stage_get_course_id() == 43) {
        kind = 3;
    } else if (stage_get_course_id() == 45) {
        kind = 4;
    } else {
        kind = 0;
    }

    if (stcoli_data != NULL) {
        p = ((u8 *)coli_get_state()) + 0x400;
        k = 0.0f;
        px = (f32 *)&pos;
        px[0] = 0.0f;
        px[1] = 0.0f;
        start = base[kind];
        offset = index * step[kind];
        px[2] = z = start + offset;
        hit = coli_find_sect_near_start(&pos, &height);
        coli_calc_road_frames(height, hit, 0);
        mathutil_mtxA_from_mtx((void *)((Vec3 *)p));
        if (stcoli_data->is_loop != 0 && hit == 0 && height < 0.0f) {
            mathutil_mtxA_translate_xyz(0.0f, 0.0f, z);
        }
        n = count[kind];
        if (n > 1) {
            f32 side_offset = k * (((CarRoadFrame *)p)->road_flat_width - road_flat_width);
            f32 spread = sign[kind] * (scale[kind] * (road_flat_width * (0.5f - (f32)(index % n) / (n - 1))));
            mathutil_mtxA_translate_xyz(side_offset + spread, 0.1f, 0.0f);
        } else {
            mathutil_mtxA_translate_xyz(0.0f, 0.1f, 0.0f);
        }
    } else {
        mathutil_mtxA_from_identity();
    }
}
/* fzgx:end car_calc_mtxA_from_grid_slot */

/* fzgx:begin car_reset_at_speed */
void car_reset_at_speed(void *car, f32 speed) {
    car_phys_reset_at_speed(car, speed);
}
/* fzgx:end car_reset_at_speed */

/* fzgx:begin car_place_on_course */
void car_place_on_course(void *obj, f32 a, f32 b, f32 c, f32 d, int mode) {
    f32 *pos;
    int active;
    int result;
    f32 value;
    f32 *base;
    f32 dd;
    u8 *p;
    CarProgress *child;

    child = ((CarBody *)obj)->progress;
    if (((0) == stcoli_data) || ((0) == child)) {
        mathutil_mtxA_from_translate_xyz(0.0f, 1.0f, -0.1f);
        active = 1;
    } else {
        pos = &child->restart_pos.x;
        dd = d;
        *pos = b;
        pos[1] = c;
        pos[2] = dd;
        base = &child->restart_pos.x;
        if (mode < 0) {
            result = coli_find_nearest_sect(base, &value);
        } else {
            result = coli_follow_sect_or_keep(base, &value, mode);
        }
        child->restart_sect = result;
        child->restart_ratio = value;
        if (stcoli_data->is_loop != 0 && ((0) == result) && value < 0.0f) {
            p = ((u8 *)coli_get_state()) + 0x400;
            coli_calc_road_frames(0.0f, 0, 0);
            mathutil_mtxA_from_mtx( (void *)((Vec3 *)(p)));
            mathutil_mtxA_translate(p + 0x70);
            mathutil_mtxA_translate_xyz(b, (mode_current == 9 && !(*(u32 *)obj & (1 << 10))) ? 0.1f : 1.0f, d);
            active = 0;
        } else {
            car_calc_mtxA_from_course_pos((void *)obj, &b, &d);
            if (0 != stcoli_data->is_loop) {
                active = 1;
            } else {
                active = 0;
            }
        }
    }
    car_phys_reset_at_speed(obj, a);
    if (child != 0 && active) {
        (child->line_cross_count = (0));
        child->lap = 0;
    }
}
/* fzgx:end car_place_on_course */

/* fzgx:begin car_place_on_start_grid */
// Places the cars on the grid at speed 0.

void car_place_on_start_grid(void) {
    car_place_on_start_grid_common(0.0f);
}
/* fzgx:end car_place_on_start_grid */

/* fzgx:begin car_place_on_start_grid_at_speed */
// car_place_on_start_grid_at_speed: main_rel .text:0x00086194 size 0x20

// Wrapper that calls car_place_on_start_grid_common.

void car_place_on_start_grid_at_speed(f32 speed) {
    car_place_on_start_grid_common(speed);
}
/* fzgx:end car_place_on_start_grid_at_speed */

/* fzgx:begin car_reset_cpu_drivers */
// Resets the CPU drivers of all cars.

void car_reset_cpu_drivers(void) {
    u32 i;
    CarBody *car;

    i = 0;
    car = car_bodies;
    while (i < (s8)car_body_count) {
        if (car->flags & 0x04000000) {
            enemy_ctrl_reset_ai(car);
        }
        i++;
        car++;
    }
    enemy_ctrl_setup_cars(car_bodies);
}
/* fzgx:end car_reset_cpu_drivers */

/* fzgx:begin car_get_own_player_index */
// car_get_own_player_index: returns a constant.

int car_get_own_player_index(void) {
    return 0;
}
/* fzgx:end car_get_own_player_index */

/* fzgx:begin car_get_bodies */
#if VERSION != VERSION_JPN
uintptr_t car_get_bodies(void) {
    return (uintptr_t)car_bodies;
}
#endif
/* fzgx:end car_get_bodies */

/* fzgx:begin car_get_body */
void *car_get_body(int index) {
    if (car_bodies != 0) {
        return &car_bodies[index];
    }
    return 0;
}
/* fzgx:end car_get_body */

/* fzgx:begin car_get_progress */
CarProgress *car_get_progress(s32 index) {
    return (car_bodies != NULL) ? car_bodies[index].progress : NULL;
}
/* fzgx:end car_get_progress */

/* fzgx:begin car_get_ground_normal */
u32 car_get_ground_normal(u32 index, struct CarGroundNormalOut *out) {
    CarBody *car;
    u32 x;
    u32 y;
    car = &car_bodies[index];
    x = FLOAT_BITS(car->ground_normal.x);
    y = FLOAT_BITS(car->ground_normal.y);
    out->x = x;
    out->y = y;
    out->z = FLOAT_BITS(car->ground_normal.z);
    return x;
}
/* fzgx:end car_get_ground_normal */

/* fzgx:begin car_get_pos */
void car_get_pos(int index, Vec3 *out) {
    if ((int)mathutil_vec_is_nan_or_inf((f32 *)&car_bodies[index].pos) != 0) {
        Vec3 zero = {0.0f, 0.0f, 0.0f};

        *out = zero;
    } else {
        *out = car_bodies[index].pos;
    }
}
/* fzgx:end car_get_pos */

/* fzgx:begin car_get_body_mtx */
// Copies the body matrix, or identity when it holds NaN or infinity.

void car_get_body_mtx(int index, void *mtx) {

    if ((int)mathutil_mtx_is_nan_or_inf( car_bodies[index].body_mtx[0]) != 0) {
        mathutil_mtx_from_identity(mtx);
    } else {
        mathutil_mtx_copy(car_bodies[index].body_mtx, mtx);
    }
}
/* fzgx:end car_get_body_mtx */

/* fzgx:begin car_get_tilt_mtx */
// Copies the tilt matrix, or identity when it holds NaN or infinity.

void car_get_tilt_mtx(int index, void *mtx) {

    if ((int)mathutil_mtx_is_nan_or_inf( car_bodies[index].tilt_mtx[0]) != 0) {
        mathutil_mtx_from_identity(mtx);
    } else {
        mathutil_mtx_copy(car_bodies[index].tilt_mtx, mtx);
    }
}
/* fzgx:end car_get_tilt_mtx */

/* fzgx:begin car_get_model_mtx */
void car_get_model_mtx(int index, void *out_mtx) {
    f32 (*mtx)[4] = (f32 (*)[4])out_mtx;
    f32 v;

    if ((int)mathutil_mtx_is_nan_or_inf( car_bodies[index].mtx[0]) != 0) {
        mathutil_mtx_from_identity(out_mtx);
        v = 0.0f;
        mtx[0][3] = v;
        mtx[1][3] = v;
        mtx[2][3] = v;
    } else {
        mathutil_mtx_copy(car_bodies[index].mtx, out_mtx);
    }
}
/* fzgx:end car_get_model_mtx */

/* fzgx:begin car_get_flags */
// Returns the first flag word of a car.

u32 car_get_flags(int index) {
    return car_bodies[index].flags;
}
/* fzgx:end car_get_flags */

/* fzgx:begin car_get_flags2 */
u32 car_get_flags2(u32 index) {
    return car_bodies[index].flags2;
}
/* fzgx:end car_get_flags2 */

/* fzgx:begin car_get_surface_flags */
u32 car_get_surface_flags(int index) {
    return car_bodies[index].surface_flags;
}
/* fzgx:end car_get_surface_flags */

/* fzgx:begin car_get_speed */
f32 car_get_speed(int index) {
    return car_bodies[index].speed;
}
/* fzgx:end car_get_speed */

/* fzgx:begin car_get_engine_speed */
f32 car_get_engine_speed(s32 index) {
    CarBody *array;

    array = car_bodies;
    return array[index].engine_speed;
}
/* fzgx:end car_get_engine_speed */

/* fzgx:begin car_get_camera_follow_rate */
// Returns the requested car record's stored value.

f32 car_get_camera_follow_rate(int index) {
    return car_bodies[index].camera_follow_rate;
}
/* fzgx:end car_get_camera_follow_rate */

/* fzgx:begin car_get_camera_up_rate */
f32 car_get_camera_up_rate(int index) {
    return car_bodies[index].camera_up_rate;
}
/* fzgx:end car_get_camera_up_rate */

/* fzgx:begin car_get_prev_pos */
void car_get_prev_pos(int index, Vec3 *out) {
    if ((int)mathutil_vec_is_nan_or_inf((f32 *)&car_bodies[index].prev_pos) != 0) {
        Vec3 zero = {0.0f, 0.0f, 0.0f};

        *out = zero;
    } else {
        *out = car_bodies[index].prev_pos;
    }
}
/* fzgx:end car_get_prev_pos */

/* fzgx:begin car_get_count */
u8 car_get_count(void) {
    return car_body_count;
}
/* fzgx:end car_get_count */

/* fzgx:begin car_get_camera_slot */
u8 car_get_camera_slot(int index) {
    return car_bodies[index].camera_slot;
}
/* fzgx:end car_get_camera_slot */

/* fzgx:begin car_get_restart_timer */
u16 car_get_restart_timer(int index) {
    if (car_bodies != 0) {
        return car_bodies[index].restart_timer;
    }
    return 0;
}
/* fzgx:end car_get_restart_timer */

/* fzgx:begin car_get_port */
u8 car_get_port(int index) {
    return car_bodies[index].port;
}
/* fzgx:end car_get_port */

/* fzgx:begin car_get_kind */
s8 car_get_kind(s8 index) {
    return car_bodies[index].kind;
}
/* fzgx:end car_get_kind */

/* fzgx:begin car_get_port_car_index */
s32 car_get_port_car_index(u32 port) {
    s16 i;

    for (i = 0; i < car_body_count; i++) {
        if ((s8)port == car_records[i].body->port) {
            Car *cars = car_records;
            return (s8)cars[i].body->index;
        }
    }
    for (i = 0; i < car_body_count; i++) {
        if (car_port_cpu_car_indexes[(s8)port] == car_records[i].body->index) {
            Car *cars = car_records;
            return (s8)cars[i].body->index;
        }
    }
    return -1;
}
/* fzgx:end car_get_port_car_index */

/* fzgx:begin car_has_drifting_corner */
u32 car_has_drifting_corner(u32 index) {
    CarBody *car;
    u8 i;

    car = &car_bodies[index];
    i = 0;
    while (i < 4) {
        if ((car->corners[i].flags & 0x4) != 0) {
            return 1;
        }
        i++;
    }
    return 0;
}
/* fzgx:end car_has_drifting_corner */

/* fzgx:begin car_get_effect_pos */
void car_get_effect_pos(u32 index, Vec3 *out) {
    *out = car_bodies[index].effect_pos_x;
}
/* fzgx:end car_get_effect_pos */

/* fzgx:begin car_get_energy */
// Return the indexed car's stored float value.

f32 car_get_energy(int index) {
    return car_bodies[index].energy;
}
/* fzgx:end car_get_energy */

/* fzgx:begin car_get_rank */
// Returns the place in the race, 0 = first.

u8 car_get_rank(int index) {
    return car_bodies[index].progress->rank;
}
/* fzgx:end car_get_rank */

/* fzgx:begin car_get_index_at_rank */
u8 car_get_index_at_rank(int index) {
    return car_index_at_rank[index];
}
/* fzgx:end car_get_index_at_rank */

/* fzgx:begin car_get_camera_road_up_flag */
// Return the indexed car object's stored halfword value.

s16 car_get_camera_road_up_flag(int index) {
    return car_bodies[index].camera_road_up_flag;
}
/* fzgx:end car_get_camera_road_up_flag */

/* fzgx:begin car_find_data_by_kind */
Car *car_find_data_by_kind(int id) {
    Car *base = car_records;
    s8 count = car_body_count;
    s8 i;

    for (i = 0; i < count; i++) {
        Car *entry = &base[i];

        if (entry == 0) {
            break;
        }
        if ((s8)id == entry->kind) {
            return &base[i];
        }
    }
    return 0;
}
/* fzgx:end car_find_data_by_kind */

/* fzgx:begin car_get_data */
Car *car_get_data(s8 index) {
    if (index < car_body_count) {
        if (car_records != 0) {
            return &car_records[index];
        }
    }
    return 0;
}
/* fzgx:end car_get_data */

/* fzgx:begin car_get_port_data */
void *car_get_port_data(s32 port) {

    s8 i;
    u8 *base = (u8 *)car_records;
    s16 count = car_body_count;
    {
        s16 j;
        for (j = 0; j < count; j++) {
            if ((s8)port == ((Car *)(base + j * 0x440))->body->port) {
                return base + j * 0x440;
            }
        }
        i = j;
    }
    {
        s32 id;
        s16 k;
        id = ((s8)port);
        for (k = 0; k < count; k++) {
            if (car_port_cpu_car_indexes[id] == ((Car *)(base + k * 0x440))->body->index) {
                return base + k * 0x440;
            }
        }
        i = k;
    }
    return 0;
}
/* fzgx:end car_get_port_data */

/* fzgx:begin car_get_road_forward */
void car_get_road_forward(int index, u32 *out) {
    CarProgress *data = car_bodies[index].progress;
    *(Vec3 *)out = data->road_forward;
}
/* fzgx:end car_get_road_forward */

/* fzgx:begin car_get_road_up */
void car_get_road_up(int index, u32 *out) {
    CarProgress *data = car_bodies[index].progress;
    *(Vec3 *)out = data->road_up;
}
/* fzgx:end car_get_road_up */

/* fzgx:begin car_get_destroy_count */
u8 car_get_destroy_count(u32 index) {
    return ((u8 *)car_bodies)[index * sizeof(CarBody) + (uintptr_t)&((CarBody *)0)->destroy_count];
}
/* fzgx:end car_get_destroy_count */

/* fzgx:begin car_calc_fade_alpha */
#include "mathutil_lc.h"
#define CLAMP(x, lo, hi) ((x) < (lo) ? (lo) : ((x) > (hi) ? (hi) : (x)))


f32 car_calc_fade_alpha(CarBody *car) {
    f32 result;
    s8 slot;
    Car *entry;
    Driver *obj;
    f32 dz;
    f32 dy;
    f32 dx;
    f32 dist_sq;
    f32 z;
    f32 y;
    f32 x;
    u16 timer;
    s32 camera;
    f32 cam[3];
    f32 view_pos[3];
    f32 ofs[3];

    result = 1.0f;
    camera = (u8)car->camera_slot;
    if ((s32)camera_is_view_driving(camera) != 0) {
        if (car->flags & 0x10000) {
            result = 1.0f;
        } else if ((u32)camera_get_current_view() == car->camera_slot) {
            if (camera_get_view_preset_id((u8)car->camera_slot) != 0 && camera_get_view_preset_id((u8)car->camera_slot) != 1) {
                result = 1.0f;
            } else {
                slot = car->index;
                if (slot < (s8)car_body_count && car_records != NULL) {
                    entry = &car_records[slot];
                } else {
                    entry = NULL;
                }
                obj = entry->drivers[0];
                if (obj == NULL) {
                    camera_get_view_pos(car->camera_slot, (void *)((u32 *)view_pos));
                    dx = view_pos[0] - car->pos.x;
                    dy = view_pos[1];
                    dy -= car->pos.y;
                    dz = view_pos[2];
                    dz = dz - car->pos.z;
                    dist_sq = dx * dx;
                    dist_sq += dy * dy;
                    dist_sq += dz * dz;
                    result = CLAMP(CLAMP(dist_sq - 2.3f, 0.0f, 17.0f) / 14.7f, 0.0f, 1.0f);
                } else {
                    f32 dz2;
                    f32 dy2;
                    f32 seat_dist_sq;
                    ofs[0] = 0.0f;
                    ofs[1] = 0.3f + obj->seat.y;
                    ofs[2] = obj->seat.z;
                    mathutil_mtxA_set_3x3(car->body_mtx);
                    x = car->pos.x;
                    y = car->pos.y;
                    z = car->pos.z;
                    /* translation column of the locked-cache current matrix */
                    mathutilData->mtxA[0][3] = x;
                    mathutilData->mtxA[1][3] = y;
                    mathutilData->mtxA[2][3] = z;
                    mathutil_mtxA_tf_point((void *)((Vec3 *)ofs), (void *)((Vec3 *)ofs));
                    camera_get_view_pos(car->camera_slot, (void *)((u32 *)cam));
                    x = cam[0] - ofs[0];
                    dy2 = cam[1];
                    dy2 = dy2 - ofs[1];
                    dz2 = cam[2];
                    dz2 = dz2 - ofs[2];
                    seat_dist_sq = x * x;
                    seat_dist_sq += dy2 * dy2;
                    seat_dist_sq += dz2 * dz2;
                    result = CLAMP(CLAMP(seat_dist_sq - 2.3f, 0.0f, 10.0f) / 7.7f, 0.0f, 1.0f);
                }
            }
        }
    }
    timer = car->restart_timer;
    if (timer != 0 && timer < 160.0f) {
        if (timer > 160.0f) {
            result = (timer - 160.0f) / 100.0f;
        } else if (timer <= 20) {
            result = 1.0f - timer / 30.0f;
        } else {
            result = 0.0f;
        }
    }
    return result;
}


#undef CLAMP
/* fzgx:end car_calc_fade_alpha */

/* fzgx:begin car_set_flash_add_color */
void car_set_flash_add_color(CarBody *car) {

    Car *machine;
    s32 *timer;
    s32 idx;
    s32 period;
    f32 t;
    f32 v;
    f64 d;
    u32 frame;

    if (car != NULL && !(car->flags & 0x20000000)) {
        idx = (s8)car->index;
        if (idx < car_body_count && car_records != NULL) {
            machine = &car_records[idx];
        } else {
            machine = NULL;
        }
        if (!(machine->flags & 0x200000)) {
            if (car->energy < 25.0f) {
                period = 30;
                if (car->energy < 15.0f) {
                    period = 20;
                }
                t = (s32)(game_frame_count % period) / (f32)period;
                objput_set_add_color(t < 0.1f ? 0.1f : (t > 0.3f ? 0.3f : t), 0.0f, 0.0f, 0.0f);
            }
            if (car->flags & 0x2800000) {
                timer = (s32 *)car_hit_flash_timers;
                timer[car->index] = 18;
            }
            timer = (s32 *)car_hit_flash_timers;
            if (timer[car->index] != 0) {
                d = car->damage < 0.2 ? 0.2 : (car->damage > 0.4f ? 0.4f : car->damage);
                v = d;
                frame = game_frame_count;
                if (frame % 3 == 0) {
                    objput_set_add_color(v, v, v, 0.0f);
                } else if (car->energy < 25.0f) {
                    t = (frame % 15) / 15.0f;
                    objput_set_add_color(t < 0.1f ? 0.1f : (t > 0.3f ? 0.3f : t), 0.0f, 0.0f, 0.0f);
                } else {
                    objput_set_add_color(0.1f, 0.1f, 0.1f, 0.0f);
                }
            }
        }
    }
}
/* fzgx:end car_set_flash_add_color */

/* fzgx:begin car_reset_flash_timers */
void car_reset_flash_timers(void) {
    u8 i;

    for (i = 0; i < 30; i++) {
        car_hit_flash_timers[i] = 0;
    }
}
/* fzgx:end car_reset_flash_timers */

/* fzgx:begin car_draw */
void car_draw(Car *car, s8 a, Car *joint_source, s16 is_animated, u8 color, f32 alpha)
{
    s32 i;
    s8 signed_a = a;
    car->lod = signed_a;
    if (car->flags & 0x04000000) {
        parts_draw_car(car->parts, signed_a, alpha);
        return;
    }
    i = color;
    if (car->cv != i) {
        void *v = car->tex[i % 4];
        if (v != 0) {
            uintptr_t s;
            av_load_init_archive_textures(car->lods[signed_a].info, v);
            s = (uintptr_t)car->lods[signed_a].info;
            {
                CarTexRemapTable remap = car_tex_remap;
                av_load_init_external_textures((void *)s, car_common_textures, remap.entries);
            }
        }
        car->cv = color;
    }
    mathutil_mtxA_push();
    car_begin_color_override((uintptr_t)car);
    if (is_animated != 0) {
        car_part_mtx_funcs[car->kind](car);
    } else {
        car_calc_part_mtxs_from_joints(car, joint_source);
    }
    car_draw_parts(car, (CarJointSource *)joint_source, a, alpha);
    mathutil_mtxA_peek();
    car_draw_main_model(car, a, alpha);
    car_end_color_override();
    mathutil_mtxA_pop();
}
/* fzgx:end car_draw */

/* fzgx:begin car_draw_main_model */
void car_draw_main_model(Car *car, s8 index, f32 alpha) {
    CarModelItem *item;
    int i;
    int kind;
    u32 flag;
    int is_one;
    CarModel *model;

    if (alpha == 0.0f) {
        return;
    }

    is_one = (alpha == 1.0f);
    model = *car->lods[index].models;
    if (model == NULL) {
        return;
    }

    kind = car->kind;
    item = model->items;
    flag = car->flags & 0x00100000;

    for (i = 0; i < model->ntex; i++, item++) {
        if (!(item->flags & 0x00020000)) {
            continue;
        }

        if (kind == 0x26) {
            objput_load_or_clear_tex_mtxs(1);
            mathutil_mtx_from_identity(av_system_mathutil_data->scratchMtx);
            av_system_mathutil_data->scratchMtx[0][3] = (u8)game_frame_count / 255.0f;
            objput_set_tex_mtx(0, (void *)(av_system_mathutil_data->scratchMtx));
        } else if (flag) {
            objput_load_or_clear_tex_mtxs(1);
            mathutil_mtx_from_identity(av_system_mathutil_data->scratchMtx);
            av_system_mathutil_data->scratchMtx[1][3] = mathutil_sin(((int)((game_frame_count % 180) * 182.04445f) + 0x4000));
            objput_set_tex_mtx(0, (void *)(av_system_mathutil_data->scratchMtx));
        }
    }

    gxutil_load_pos_nrm_mtxA();
    if (is_one) {
        objput_draw_model_immediate((void *)model);
    } else {
        objput_set_alpha(alpha);
        objput_draw_model((void *)model);
    }
    objput_load_or_clear_tex_mtxs(0);
}
/* fzgx:end car_draw_main_model */

/* fzgx:begin car_draw_parts_common */
void car_draw_parts_common(Car *self, CarJointSource *joint_source, s8 lod, int flag, f32 f) {
    s32 k;
    CarModel **row;
    s32 n;
    CarModelInfo *tab;
    s32 below;
    CarModel *p;
    s16 lim;

    lim = 0;
    tab = self->lods[lod].info;
    if (f <= 0.0f) {
        return;
    }
    below = f < 1.0f;
    if (joint_source != 0) {
        lim = joint_source->part_count;
    }
    k = 1;
    n = 0;
    for (; k < tab->count; k++) {
        if (n > lim - 1) {
            break;
        }
        if (((u8 *)strstr((void *)((*((k) + tab->entries)).name), (void *)((u8 *)"pos_"))) != (u8 *)tab->entries[k].name) {
            row = self->lods[lod].models;
            p = row[k];
            if (p == 0) {
                n += 1;
                continue;
            }
            if (below != 0) {
                objput_set_alpha(f);
            }
            mathutil_mtxA_peek();
            mathutil_mtxA_mult_right((void *)(self->part_mtxs + n * 0x30));
            gxutil_load_pos_nrm_mtxA();
            if (flag != 0) {
                objput_draw_model_immediate(p);
            } else {
                objput_draw_model_unsplit((CarDrawModelHeader *)p);
            }
            n += 1;
        }
    }
}
/* fzgx:end car_draw_parts_common */

/* fzgx:begin car_draw_parts */
/* Unknown retail objects: .data 208B0..2090B, debug format strings no retail function reads (after car_draw_parts_common's "pos_") */
static char car_str_fmt_sect[16] = "SECT:%4d [%d]\n";
static char car_str_fmt_c_line[16] = "C   :%4d %f\n";
static char car_str_fmt_a_line[16] = "A   :%4d %f\n";
static char car_str_fmt_r_line[16] = "R   :%4d %f\n";
static char car_str_fmt_number_line[16] = "%d   :%4d %f\n";
static char car_str_fmt_trip[12] = "TRIP:%f\n";

/* Unknown retail object: .rodata 3C28, no retail function reads it (between car_set_flash_add_color's and car_calc_part_mtxs_rgaze's literals) */
const f32 car_pad_2 = 0.25f;

void car_draw_parts(Car *self, CarJointSource *joint_source, s8 lod, f32 value) {
    car_draw_parts_common(self, joint_source, lod, value >= 1.0f, value);
}
/* fzgx:end car_draw_parts */

/* fzgx:begin car_draw_parts_immediate */
void car_draw_parts_immediate(Car *self, CarJointSource *joint_source, s8 lod, f32 value) {
    car_draw_parts_common(self, joint_source, lod, 1, value);
}
/* fzgx:end car_draw_parts_immediate */

/* fzgx:begin car_calc_part_mtxs_from_joints */
void car_calc_part_mtxs_from_joints(Car *object, Car *data) {
    u8 value[12];
    int i;
    s16 result;

    if (data != 0) {
        for (i = 0; i < data->part_count; i++) {
            switch (object->kind) {
            case 40:
                switch (object->lod) {
                case 0:
                    switch (i) {
                    case 0:
                        result = 1;
                        break;
                    case 1:
                        result = 2;
                        break;
                    case 2:
                        result = 0;
                        break;
                    default:
                        result = 0;
                        break;
                    }
                    break;
                case 1:
                case 2:
                case 3:
                    switch (i) {
                    case 0:
                        result = 0;
                        break;
                    case 1:
                        result = 1;
                        break;
                    case 2:
                        result = 2;
                        break;
                    default:
                        result = 0;
                        break;
                    }
                    break;
                }
                break;
            default:
                result = i;
                break;
            }

            mem_util_copy(value, &data->joints[i], 12);
            mathutil_mtxA_from_translate((void *)value);
            mathutil_mtxA_to_mtx((void *)(object->part_mtxs + result * 0x30));
        }
    }
}
/* fzgx:end car_calc_part_mtxs_from_joints */

/* fzgx:begin car_calc_part_mtxs_rgaze */
void car_calc_part_mtxs_rgaze(Car *object) {
    u8 value[12];

    if (object == 0) {
        return;
    }
    if (object->lod != 0) {
        return;
    }
    if (object->part_count - 1 < 0) {
        return;
    }

    mem_util_copy(value, &object->joints[0], 12);
    mathutil_mtxA_from_translate((void *)value);

    if (object->body != 0) {
        mathutil_mtxA_rotate_z((8192.0f * -object->body->steer));
    }

    mathutil_mtxA_to_mtx((void *)object->part_mtxs);
}
/* fzgx:end car_calc_part_mtxs_rgaze */

/* fzgx:begin car_calc_part_mtxs_wcat */
void car_calc_part_mtxs_wcat(Car *object) {
    u8 value[12];

    if (object == 0) {
        return;
    }
    if (object->lod != 0) {
        return;
    }
    if (object->part_count - 1 < 0) {
        return;
    }

    mem_util_copy(value, &object->joints[0], 12);
    mathutil_mtxA_from_translate((void *)value);

    if (object->body != 0) {
        mathutil_mtxA_rotate_z((8192.0f * -object->body->steer));
    }

    mathutil_mtxA_to_mtx((void *)object->part_mtxs);
}
/* fzgx:end car_calc_part_mtxs_wcat */

/* fzgx:begin car_calc_part_mtxs_gfox */
void car_calc_part_mtxs_gfox(Car *object) {
    u8 value[12];

    if (object == 0) {
        return;
    }
    if (object->lod != 0) {
        return;
    }
    if (object->part_count - 1 < 0) {
        return;
    }

    mem_util_copy(value, &object->joints[0], 12);
    mathutil_mtxA_from_translate((void *)value);

    if (object->body != 0) {
        mathutil_mtxA_rotate_z((8192.0f * -object->body->steer));
    }

    mathutil_mtxA_to_mtx((void *)object->part_mtxs);
}
/* fzgx:end car_calc_part_mtxs_gfox */

/* fzgx:begin car_calc_part_mtxs_itiger */
void car_calc_part_mtxs_itiger(Car *object) {
    u8 value[12];

    if (object == 0) {
        return;
    }
    if (object->lod != 0) {
        return;
    }
    if (object->part_count - 1 < 0) {
        return;
    }

    mem_util_copy(value, &object->joints[0], 12);
    mathutil_mtxA_from_translate((void *)value);

    if (object->body != 0) {
        mathutil_mtxA_rotate_z((8192.0f * -object->body->steer));
    }

    mathutil_mtxA_to_mtx((void *)object->part_mtxs);
}
/* fzgx:end car_calc_part_mtxs_itiger */

/* fzgx:begin car_calc_part_mtxs_fsting */
#define CLAMP(x, lo, hi) ((x) < (lo) ? (lo) : ((x) > (hi) ? (hi) : (x)))

void car_calc_part_mtxs_fsting(Car *object) {
    u8 first_pos[12];
    u8 second_pos[12];

    mem_util_copy(first_pos, &object->joints[0], 12);
    mathutil_mtxA_from_translate((void *)first_pos);

    if (object->body != 0) {
        mathutil_mtxA_rotate_y(182.04445f * CLAMP(-30.0f * object->body->angular_momentum.y / 256.0f, -30.0f, 30.0f));
    }

    mathutil_mtxA_to_mtx((void *)object->part_mtxs);

    if (object != 0 && object->lod == 0 && object->part_count - 1 >= 1) {
        mem_util_copy(second_pos, (u8 *)object + 0x21c, 12);
        mathutil_mtxA_from_translate((void *)second_pos);
        if (object->body != 0) {
            mathutil_mtxA_rotate_z((8192.0f * -object->body->steer));
        }
        mathutil_mtxA_to_mtx((void *)(object->part_mtxs + 0x30));
    }
}
/* fzgx:end car_calc_part_mtxs_fsting */

/* fzgx:begin car_calc_part_mtxs_wgoose */
#undef CLAMP

void car_calc_part_mtxs_wgoose(Car *object) {
    u8 value[12];

    if (object == 0) {
        return;
    }
    if (object->lod != 0) {
        return;
    }
    if (object->part_count - 1 < 0) {
        return;
    }

    mem_util_copy(value, &object->joints[0], 12);
    mathutil_mtxA_from_translate((void *)value);

    if (object->body != 0) {
        mathutil_mtxA_rotate_z((8192.0f * -object->body->steer));
    }

    mathutil_mtxA_to_mtx((void *)object->part_mtxs);
}
/* fzgx:end car_calc_part_mtxs_wgoose */

/* fzgx:begin car_calc_part_mtxs_bfalcon */
void car_calc_part_mtxs_bfalcon(Car *object) {
    u8 value[12];

    if (object == 0) {
        return;
    }
    if (object->lod != 0) {
        return;
    }
    if (object->part_count - 1 < 0) {
        return;
    }

    mem_util_copy(value, &object->joints[0], 12);
    mathutil_mtxA_from_translate((void *)value);

    if (object->body != 0) {
        mathutil_mtxA_rotate_z((8192.0f * -object->body->steer));
    }

    mathutil_mtxA_to_mtx((void *)object->part_mtxs);
}
/* fzgx:end car_calc_part_mtxs_bfalcon */

/* fzgx:begin car_calc_part_mtxs_dclaw */
void car_calc_part_mtxs_dclaw(Car *object) {
    u8 value[12];

    if (object == 0) {
        return;
    }
    if (object->lod != 0) {
        return;
    }
    if (object->part_count - 1 < 0) {
        return;
    }

    mem_util_copy(value, &object->joints[0], 12);
    mathutil_mtxA_from_translate((void *)value);

    if (object->body != 0) {
        mathutil_mtxA_rotate_z((8192.0f * -object->body->steer));
    }

    mathutil_mtxA_to_mtx((void *)object->part_mtxs);
}
/* fzgx:end car_calc_part_mtxs_dclaw */

/* fzgx:begin car_calc_part_mtxs_gstar */
void car_calc_part_mtxs_gstar(Car *object) {
    u8 value[12];

    if (object == 0) {
        return;
    }
    if (object->lod != 0) {
        return;
    }
    if (object->part_count - 1 < 0) {
        return;
    }

    mem_util_copy(value, &object->joints[0], 12);
    mathutil_mtxA_from_translate((void *)value);

    if (object->body != 0) {
        mathutil_mtxA_rotate_z((8192.0f * -object->body->steer));
    }

    mathutil_mtxA_to_mtx((void *)object->part_mtxs);
}
/* fzgx:end car_calc_part_mtxs_gstar */

/* fzgx:begin car_calc_part_mtxs_lwy */
void car_calc_part_mtxs_lwy(Car *object) {
    u8 value[12];

    if (object == 0) {
        return;
    }
    if (object->lod != 0) {
        return;
    }
    if (object->part_count - 1 < 0) {
        return;
    }

    mem_util_copy(value, &object->joints[0], 12);
    mathutil_mtxA_from_translate((void *)value);

    if (object->body != 0) {
        mathutil_mtxA_rotate_z((8192.0f * -object->body->steer));
    }

    mathutil_mtxA_to_mtx((void *)object->part_mtxs);
}
/* fzgx:end car_calc_part_mtxs_lwy */

/* fzgx:begin car_calc_part_mtxs_mwolf */
void car_calc_part_mtxs_mwolf(Car *object) {
    u8 value[12];

    if (object == 0) {
        return;
    }
    if (object->lod != 0) {
        return;
    }
    if (object->part_count - 1 < 0) {
        return;
    }

    mem_util_copy(value, &object->joints[0], 12);
    mathutil_mtxA_from_translate((void *)value);

    if (object->body != 0) {
        mathutil_mtxA_rotate_z((8192.0f * -object->body->steer));
    }

    mathutil_mtxA_to_mtx((void *)object->part_mtxs);
}
/* fzgx:end car_calc_part_mtxs_mwolf */

/* fzgx:begin car_calc_part_mtxs_spira */
void car_calc_part_mtxs_spira(Car *object) {
    u8 value[12];

    if (object == 0) {
        return;
    }
    if (object->lod != 0) {
        return;
    }
    if (object->part_count - 1 < 0) {
        return;
    }

    mem_util_copy(value, &object->joints[0], 12);
    mathutil_mtxA_from_translate((void *)value);

    if (object->body != 0) {
        mathutil_mtxA_rotate_z((8192.0f * -object->body->steer));
    }

    mathutil_mtxA_to_mtx((void *)object->part_mtxs);
}
/* fzgx:end car_calc_part_mtxs_spira */

/* fzgx:begin car_calc_part_mtxs_danc */
void car_calc_part_mtxs_danc(Car *object) {
    u8 value[12];

    if (object == 0) {
        return;
    }
    if (object->lod != 0) {
        return;
    }
    if (object->part_count - 1 < 0) {
        return;
    }

    mem_util_copy(value, &object->joints[0], 12);
    mathutil_mtxA_from_translate((void *)value);

    if (object->body != 0) {
        mathutil_mtxA_rotate_z((8192.0f * -object->body->steer));
    }

    mathutil_mtxA_to_mtx((void *)object->part_mtxs);
}
/* fzgx:end car_calc_part_mtxs_danc */

/* fzgx:begin car_calc_part_mtxs_arobin */
void car_calc_part_mtxs_arobin(Car *object) {
    u8 value[12];

    if (object == 0) {
        return;
    }
    if (object->lod != 0) {
        return;
    }
    if (object->part_count - 1 < 0) {
        return;
    }

    mem_util_copy(value, &object->joints[0], 12);
    mathutil_mtxA_from_translate((void *)value);

    if (object->body != 0) {
        mathutil_mtxA_rotate_z((8192.0f * -object->body->steer));
    }

    mathutil_mtxA_to_mtx((void *)object->part_mtxs);
}
/* fzgx:end car_calc_part_mtxs_arobin */

/* fzgx:begin car_calc_part_mtxs_bfang */
void car_calc_part_mtxs_bfang(Car *object) {
    u8 value[12];

    if (object == 0) {
        return;
    }
    if (object->lod != 0) {
        return;
    }
    if (object->part_count - 1 < 0) {
        return;
    }

    mem_util_copy(value, &object->joints[0], 12);
    mathutil_mtxA_from_translate((void *)value);

    if (object->body != 0) {
        mathutil_mtxA_rotate_z((8192.0f * -object->body->steer));
    }

    mathutil_mtxA_to_mtx((void *)object->part_mtxs);
}
/* fzgx:end car_calc_part_mtxs_bfang */

/* fzgx:begin car_calc_part_mtxs_sphan */
void car_calc_part_mtxs_sphan(Car *object) {
    u8 value[12];

    if (object == 0) {
        return;
    }
    if (object->lod != 0) {
        return;
    }
    if (object->part_count - 1 < 0) {
        return;
    }

    mem_util_copy(value, &object->joints[0], 12);
    mathutil_mtxA_from_translate((void *)value);

    if (object->body != 0) {
        mathutil_mtxA_rotate_z((8192.0f * -object->body->steer));
    }

    mathutil_mtxA_to_mtx((void *)object->part_mtxs);
}
/* fzgx:end car_calc_part_mtxs_sphan */

/* fzgx:begin car_calc_part_mtxs_gpan */
void car_calc_part_mtxs_gpan(Car *object) {
    u8 value[12];

    if (object == 0) {
        return;
    }
    if (object->lod != 0) {
        return;
    }
    if (object->part_count - 1 < 0) {
        return;
    }

    mem_util_copy(value, &object->joints[0], 12);
    mathutil_mtxA_from_translate((void *)value);

    if (object->body != 0) {
        mathutil_mtxA_rotate_z((8192.0f * -object->body->steer));
    }

    mathutil_mtxA_to_mtx((void *)object->part_mtxs);
}
/* fzgx:end car_calc_part_mtxs_gpan */

/* fzgx:begin car_calc_part_mtxs_hspeed */
void car_calc_part_mtxs_hspeed(Car *object) {
    u8 value[12];

    if (object == 0) {
        return;
    }
    if (object->lod != 0) {
        return;
    }
    if (object->part_count - 1 < 0) {
        return;
    }

    mem_util_copy(value, &object->joints[0], 12);
    mathutil_mtxA_from_translate((void *)value);

    if (object->body != 0) {
        mathutil_mtxA_rotate_z((8192.0f * -object->body->steer));
    }

    mathutil_mtxA_to_mtx((void *)object->part_mtxs);
}
/* fzgx:end car_calc_part_mtxs_hspeed */

/* fzgx:begin car_calc_part_mtxs_sang */
void car_calc_part_mtxs_sang(Car *object) {
    s8 value[12];

    if (object == 0) {
        return;
    }
    if (object->lod != 0) {
        return;
    }
    if (object->part_count - 1 < 0) {
        return;
    }

    mem_util_copy(value, &object->joints[0], 12);
    mathutil_mtxA_from_translate((void *)value);

    if (object->body != 0) {
        mathutil_mtxA_rotate_z((8192.0f * -object->body->steer));
    }

    mathutil_mtxA_to_mtx((void *)object->part_mtxs);
}
/* fzgx:end car_calc_part_mtxs_sang */

/* fzgx:begin car_calc_part_mtxs_kmete */
void car_calc_part_mtxs_kmete(Car *object) {
    u8 value[12];

    if (object == 0) {
        return;
    }
    if (object->lod != 0) {
        return;
    }
    if (object->part_count - 1 < 0) {
        return;
    }

    mem_util_copy(value, &object->joints[0], 12);
    mathutil_mtxA_from_translate((void *)value);

    if (object->body != 0) {
        mathutil_mtxA_rotate_z((8192.0f * -object->body->steer));
    }

    mathutil_mtxA_to_mtx((void *)object->part_mtxs);
}
/* fzgx:end car_calc_part_mtxs_kmete */

/* fzgx:begin car_calc_part_mtxs_qmete */
void car_calc_part_mtxs_qmete(Car *object) {
    u8 value[12];

    if (object == 0) {
        return;
    }
    if (object->lod != 0) {
        return;
    }
    if (object->part_count - 1 < 0) {
        return;
    }

    mem_util_copy(value, &object->joints[0], 12);
    mathutil_mtxA_from_translate((void *)value);

    if (object->body != 0) {
        mathutil_mtxA_rotate_z((8192.0f * -object->body->steer));
    }

    mathutil_mtxA_to_mtx((void *)object->part_mtxs);
}
/* fzgx:end car_calc_part_mtxs_qmete */

/* fzgx:begin car_calc_part_mtxs_tnori */
void car_calc_part_mtxs_tnori(Car *object) {
    u8 first_pos[12];
    u8 second_pos[12];

    if (object != 0 && object->lod == 0 && object->part_count - 1 >= 0) {
        mem_util_copy(first_pos, &object->joints[0], 12);
        mathutil_mtxA_from_translate((void *)first_pos);

        if (object->body != 0) {
            mathutil_mtxA_rotate_z((8192.0f * -object->body->steer));
        }

        mathutil_mtxA_to_mtx((void *)object->part_mtxs);
    }

    if (object != 0 && object->lod == 0 && object->part_count - 1 >= 1) {
        mem_util_copy(second_pos, &object->joints[1], 12);
        mathutil_mtxA_from_translate((void *)second_pos);

        if (object->body != 0) {
            mathutil_mtxA_rotate_z((8192.0f * -object->body->steer));
        }

        mathutil_mtxA_to_mtx((void *)(object->part_mtxs + 0x30));
    }
}
/* fzgx:end car_calc_part_mtxs_tnori */

/* fzgx:begin car_calc_part_mtxs_nthun */
void car_calc_part_mtxs_nthun(Car *object) {
    u8 value[12];

    if (object == 0) {
        return;
    }
    if (object->lod != 0) {
        return;
    }
    if (object->part_count - 1 < 0) {
        return;
    }

    mem_util_copy(value, &object->joints[0], 12);
    mathutil_mtxA_from_translate((void *)value);

    if (object->body != 0) {
        mathutil_mtxA_rotate_z((8192.0f * -object->body->steer));
    }

    mathutil_mtxA_to_mtx((void *)object->part_mtxs);
}
/* fzgx:end car_calc_part_mtxs_nthun */

/* fzgx:begin car_calc_part_mtxs_wboar */
void car_calc_part_mtxs_wboar(Car *object) {
    u8 value[12];

    if (object == 0) {
        return;
    }
    if (object->lod != 0) {
        return;
    }
    if (object->part_count - 1 < 0) {
        return;
    }

    mem_util_copy(value, &object->joints[0], 12);
    mathutil_mtxA_from_translate((void *)value);

    if (object->body != 0) {
        mathutil_mtxA_rotate_z((8192.0f * -object->body->steer));
    }

    mathutil_mtxA_to_mtx((void *)object->part_mtxs);
}
/* fzgx:end car_calc_part_mtxs_wboar */

/* fzgx:begin car_calc_part_mtxs_hhawk */
void car_calc_part_mtxs_hhawk(Car *object) {
    u8 value[12];

    if (object == 0) {
        return;
    }
    if (object->lod != 0) {
        return;
    }
    if (object->part_count - 1 < 0) {
        return;
    }

    mem_util_copy(value, &object->joints[0], 12);
    mathutil_mtxA_from_translate((void *)value);

    if (object->body != 0) {
        mathutil_mtxA_rotate_z((8192.0f * -object->body->steer));
    }

    mathutil_mtxA_to_mtx((void *)object->part_mtxs);
}
/* fzgx:end car_calc_part_mtxs_hhawk */

/* fzgx:begin car_calc_part_mtxs_wwasp */
void car_calc_part_mtxs_wwasp(Car *object) {
    u8 value[12];

    if (object == 0) {
        return;
    }
    if (object->lod != 0) {
        return;
    }
    if (object->part_count - 1 < 0) {
        return;
    }

    mem_util_copy(value, &object->joints[0], 12);
    mathutil_mtxA_from_translate((void *)value);

    if (object->body != 0) {
        mathutil_mtxA_rotate_z((8192.0f * -object->body->steer));
    }

    mathutil_mtxA_to_mtx((void *)object->part_mtxs);
}
/* fzgx:end car_calc_part_mtxs_wwasp */

/* fzgx:begin car_calc_part_mtxs_mty */
void car_calc_part_mtxs_mty(Car *object) {
    u8 value[12];

    if (object == 0) {
        return;
    }
    if (object->lod != 0) {
        return;
    }
    if (object->part_count - 1 < 0) {
        return;
    }

    mem_util_copy(value, &object->joints[0], 12);
    mathutil_mtxA_from_translate((void *)value);

    if (object->body != 0) {
        mathutil_mtxA_rotate_z((8192.0f * -object->body->steer));
    }

    mathutil_mtxA_to_mtx((void *)object->part_mtxs);
}
/* fzgx:end car_calc_part_mtxs_mty */

/* fzgx:begin car_calc_part_mtxs_mhurr */
void car_calc_part_mtxs_mhurr(Car *object) {
    u8 value[12];

    if (object == 0) {
        return;
    }
    if (object->lod != 0) {
        return;
    }
    if (object->part_count - 1 < 0) {
        return;
    }

    mem_util_copy(value, &object->joints[0], 12);
    mathutil_mtxA_from_translate((void *)value);

    if (object->body != 0) {
        mathutil_mtxA_rotate_z((8192.0f * -object->body->steer));
    }

    mathutil_mtxA_to_mtx((void *)object->part_mtxs);
}
/* fzgx:end car_calc_part_mtxs_mhurr */

/* fzgx:begin car_calc_part_mtxs_cbear */
void car_calc_part_mtxs_cbear(Car *object) {
    u8 value[12];

    if (object == 0) {
        return;
    }
    if (object->lod != 0) {
        return;
    }
    if (object->part_count - 1 < 0) {
        return;
    }

    mem_util_copy(value, &object->joints[0], 12);
    mathutil_mtxA_from_translate((void *)value);

    if (object->body != 0) {
        mathutil_mtxA_rotate_z((8192.0f * -object->body->steer));
    }

    mathutil_mtxA_to_mtx((void *)object->part_mtxs);
}
/* fzgx:end car_calc_part_mtxs_cbear */

/* fzgx:begin car_calc_part_mtxs_bbull */
void car_calc_part_mtxs_bbull(Car *object) {
    u8 value[12];

    if (object == 0) {
        return;
    }
    if (object->lod != 0) {
        return;
    }
    if (object->part_count - 1 < 0) {
        return;
    }

    mem_util_copy(value, &object->joints[0], 12);
    mathutil_mtxA_from_translate((void *)value);

    if (object->body != 0) {
        mathutil_mtxA_rotate_z((8192.0f * -object->body->steer));
    }

    mathutil_mtxA_to_mtx((void *)object->part_mtxs);
}
/* fzgx:end car_calc_part_mtxs_bbull */

/* fzgx:begin car_calc_part_mtxs_darks */
void car_calc_part_mtxs_darks(Car *object) {
    u8 value[12];

    if (object == 0) {
        return;
    }
    if (object->lod != 0) {
        return;
    }
    if (object->part_count - 1 < 0) {
        return;
    }

    mem_util_copy(value, &object->joints[0], 12);
    mathutil_mtxA_from_translate((void *)value);

    if (object->body != 0) {
        mathutil_mtxA_rotate_z((8192.0f * -object->body->steer));
    }

    mathutil_mtxA_to_mtx((void *)object->part_mtxs);
}
/* fzgx:end car_calc_part_mtxs_darks */

/* fzgx:begin car_calc_part_mtxs_fats */
void car_calc_part_mtxs_fats(Car *object) {
    u8 value[12];

    if (object == 0) {
        return;
    }
    if (object->lod != 0) {
        return;
    }
    if (object->part_count - 1 < 0) {
        return;
    }

    mem_util_copy(value, &object->joints[0], 12);
    mathutil_mtxA_from_translate((void *)value);

    if (object->body != 0) {
        mathutil_mtxA_rotate_z((8192.0f * -object->body->steer));
    }

    mathutil_mtxA_to_mtx((void *)object->part_mtxs);
}
/* fzgx:end car_calc_part_mtxs_fats */

/* fzgx:begin car_calc_part_mtxs_scarp */
void car_calc_part_mtxs_scarp(Car *object) {
    u8 value[12];

    if (object == 0) {
        return;
    }
    if (object->lod != 0) {
        return;
    }
    if (object->part_count - 1 < 0) {
        return;
    }

    mem_util_copy(value, &object->joints[0], 12);
    mathutil_mtxA_from_translate((void *)value);

    if (object->body != 0) {
        mathutil_mtxA_rotate_z((8192.0f * -object->body->steer));
    }

    mathutil_mtxA_to_mtx((void *)object->part_mtxs);
}
/* fzgx:end car_calc_part_mtxs_scarp */

/* fzgx:begin car_calc_part_mtxs_pinks */
void car_calc_part_mtxs_pinks(Car *object) {
    u8 value[12];

    if (object == 0) {
        return;
    }
    if (object->lod != 0) {
        return;
    }
    if (object->part_count - 1 < 0) {
        return;
    }

    mem_util_copy(value, &object->joints[0], 12);
    mathutil_mtxA_from_translate((void *)value);

    if (object->body != 0) {
        mathutil_mtxA_rotate_z((8192.0f * -object->body->steer));
    }

    mathutil_mtxA_to_mtx((void *)object->part_mtxs);
}
/* fzgx:end car_calc_part_mtxs_pinks */

/* fzgx:begin car_calc_part_mtxs_mgull */
void car_calc_part_mtxs_mgull(Car *object) {
    u8 value[12];

    if (object == 0) {
        return;
    }
    if (object->lod != 0) {
        return;
    }
    if (object->part_count - 1 < 0) {
        return;
    }

    mem_util_copy(value, &object->joints[0], 12);
    mathutil_mtxA_from_translate((void *)value);

    if (object->body != 0) {
        mathutil_mtxA_rotate_z((8192.0f * -object->body->steer));
    }

    mathutil_mtxA_to_mtx((void *)object->part_mtxs);
}
/* fzgx:end car_calc_part_mtxs_mgull */

/* fzgx:begin car_calc_part_mtxs_srat */
void car_calc_part_mtxs_srat(Car *object) {
    u8 value[12];

    if (object == 0) {
        return;
    }
    if (object->lod != 0) {
        return;
    }
    if (object->part_count - 1 < 0) {
        return;
    }

    mem_util_copy(value, &object->joints[0], 12);
    mathutil_mtxA_from_translate((void *)value);

    if (object->body != 0) {
        mathutil_mtxA_rotate_z((8192.0f * -object->body->steer));
    }

    mathutil_mtxA_to_mtx((void *)object->part_mtxs);
}
/* fzgx:end car_calc_part_mtxs_srat */

/* fzgx:begin car_calc_part_mtxs_smoon */
void car_calc_part_mtxs_smoon(Car *object) {
    u8 value[12];

    if (object == 0) {
        return;
    }
    if (object->lod != 0) {
        return;
    }
    if (object->part_count - 1 < 0) {
        return;
    }

    mem_util_copy(value, &object->joints[0], 12);
    mathutil_mtxA_from_translate((void *)value);

    if (object->body != 0) {
        mathutil_mtxA_rotate_z((8192.0f * -object->body->steer));
    }

    mathutil_mtxA_to_mtx((void *)object->part_mtxs);
}
/* fzgx:end car_calc_part_mtxs_smoon */

/* fzgx:begin car_calc_part_mtxs_prabbit */
void car_calc_part_mtxs_prabbit(Car *object) {
    u8 value[12];

    if (object == 0) {
        return;
    }
    if (object->lod != 0) {
        return;
    }
    if (object->part_count - 1 < 0) {
        return;
    }

    mem_util_copy(value, &object->joints[0], 12);
    mathutil_mtxA_from_translate((void *)value);

    if (object->body != 0) {
        mathutil_mtxA_rotate_z((8192.0f * -object->body->steer));
    }

    mathutil_mtxA_to_mtx((void *)object->part_mtxs);
}
/* fzgx:end car_calc_part_mtxs_prabbit */

/* fzgx:begin car_calc_part_mtxs_gtaxi */
void car_calc_part_mtxs_gtaxi(Car *object) {
    u8 value[12];

    if (object == 0) {
        return;
    }
    if (object->lod != 0) {
        return;
    }
    if (object->part_count - 1 < 0) {
        return;
    }

    mem_util_copy(value, &object->joints[0], 12);
    mathutil_mtxA_from_translate((void *)value);

    if (object->body != 0) {
        mathutil_mtxA_rotate_z((8192.0f * -object->body->steer));
    }

    mathutil_mtxA_to_mtx((void *)object->part_mtxs);
}
/* fzgx:end car_calc_part_mtxs_gtaxi */

/* fzgx:begin car_calc_part_mtxs_rrock */
void car_calc_part_mtxs_rrock(Car *object) {
    u8 value[12];

    if (object == 0) {
        return;
    }
    if (object->lod != 0) {
        return;
    }
    if (object->part_count - 1 < 0) {
        return;
    }

    mem_util_copy(value, &object->joints[0], 12);
    mathutil_mtxA_from_translate((void *)value);

    if (object->body != 0) {
        mathutil_mtxA_rotate_z((8192.0f * -object->body->steer));
    }

    mathutil_mtxA_to_mtx((void *)object->part_mtxs);
}
/* fzgx:end car_calc_part_mtxs_rrock */

/* fzgx:begin car_calc_part_mtxs_rainp */
/* degrees to binary angle units (65536 / 360) */

#define CLAMP(x, lo, hi) (((x) < (lo)) ? (lo) : (((x) > (hi)) ? (hi) : (x)))

#define DEG_TO_S16(deg) (182.04445f * (s16)(deg))

void car_calc_part_mtxs_rainp(Car *car) {
    s16 a;
    s16 b;
    s16 c;
    f32 angle;
    Vec3 v;

    angle = 0.0f;
    if (car->body != NULL && (car->body->flags & 0x60)) {
        CarBody *d = car->body;
        f32 r;
        f32 scale;

        scale = (d->flags & 0x600000) ? 44.0f : 89.0f;
        r = CLAMP((180.0f / scale) * d->boost_timer, 0.0f, 180.0f);
        angle = mathutil_sin(DEG_TO_S16(r));
    }
    switch (car->lod) {
    case 0:
        a = 1;
        b = 2;
        c = 0;
        break;
    case 1:
    case 2:
    case 3:
        a = 0;
        b = 1;
        c = 2;
        break;
    }
    mem_util_copy((void *)&v, (void *)&car->joints[0], 12);
    mathutil_mtxA_from_translate((void *)&v);
    mathutil_mtxA_rotate_y(DEG_TO_S16(360.0f - 60.0f * angle));
    mathutil_mtxA_to_mtx(car->part_mtxs + a * 0x30);
    mem_util_copy((void *)&v, (void *)&car->joints[1], 12);
    mathutil_mtxA_from_translate((void *)&v);
    mathutil_mtxA_rotate_y(DEG_TO_S16(60.0f * angle));
    mathutil_mtxA_to_mtx(car->part_mtxs + b * 0x30);
    if (car->body != NULL && car->lod == 0 && car->part_count - 1 >= 2) {
        mem_util_copy((void *)&v, (void *)&car->joints[2], 12);
        mathutil_mtxA_from_translate((void *)&v);
        mathutil_mtxA_rotate_z((8192.0f * -car->body->steer));
        mathutil_mtxA_to_mtx(car->part_mtxs + c * 0x30);
    }
}
#undef CLAMP
#undef DEG_TO_S16
/* fzgx:end car_calc_part_mtxs_rainp */

/* fzgx:begin car_copy_time */
/* Original assembly (CodeWarrior asm function): copies three words. a and b are scratch
 * registers that every caller passes as 0 (retail car_update_progress loads r5/r6 = 0 before each call). */
#ifdef __MWERKS__
asm void car_copy_time(register V3 *dst, register V3 *src, register u32 a, register u32 b) {
    nofralloc
    lwz a, 0(src)
    lwz b, 4(src)
    stw a, 0(dst)
    lwz a, 8(src)
    stw b, 4(dst)
    stw a, 8(dst)
    blr
}
#else
void car_copy_time(V3 *dst, V3 *src, u32 a, u32 b) {
    (void)a;
    (void)b;
    dst->a = src->a;
    dst->b = src->b;
    dst->c = src->c;
}
#endif
/* fzgx:end car_copy_time */

/* fzgx:begin car_clear_time */
/* Original assembly (CodeWarrior asm function): clears three words. val is a scratch register
 * that every caller passes as 0; the zero is made with subf, an idiom compiled code in this game
 * never emits (it appears only here; SMB1's asm mathutil zeroes by self-subtraction too). */
#ifdef __MWERKS__
asm void car_clear_time(register u32 *p, register u32 val) {
    nofralloc
    subf val, val, val
    stw val, 0(p)
    stw val, 4(p)
    stw val, 8(p)
    blr
}
#else
void car_clear_time(u32 *p, u32 val) {
    (void)val;
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
}
#endif
/* fzgx:end car_clear_time */

/* fzgx:begin car_calc_mtxA_from_course_pos */
#include "mathutil_lc.h"
#include "mathutil_dot_3.h"
#include "mathutil_mtxA_get_translate_vec.h"
#include "mathutil_mtxA_set_translate_at.h"
#include "mathutil_vec_distance_sq.h"
#include "mathutil_vec_dot_prod.h"
static inline CourseSegment *car_get_sect_table(void) {
    CourseSegment *t;

    t = stcoli_data->segments;
    return t;
}

/* the car is clear of every branch record around sect *cp */

static s32 car_is_out_of_course(CarBody *car, s32 *cp, s32 count) {
    s32 k;
    s32 j;
    CourseSegment *e;
    CourseCheckpoint *s;
    Vec3 closest_point;

    for (k = -1; k <= 1; k++) {
        e = &car_get_sect_table()[(count + (*cp - k)) % count];
        for (j = 0; j < e->checkpoint_count; j++) {
            s = &e->checkpoints[j];
            if (k == -1) {
                if (car->pos.y > s->end.y - 200.0f) {
                    return 0;
                }
                if (mathutil_vec_distance_sq(&car->pos, &s->end) <= 40000.0f) {
                    return 0;
                }
            } else if (k == 1) {
                if (car->pos.y > s->start.y - 200.0f) {
                    return 0;
                }
                if (mathutil_vec_distance_sq(&car->pos, &s->start) <= 40000.0f) {
                    return 0;
                }
            } else {
                if (car->pos.y > s->end.y - 200.0f) {
                    return 0;
                }
                if (car->pos.y > s->start.y - 200.0f) {
                    return 0;
                }
                if (200.0f >= coli_calc_point_lineseg_distance(&car->pos, &s->start, &s->end, &closest_point)) {
                    return 0;
                }
            }
        }
    }
    return 1;
}

/* one 0x50-byte branch record of a sect (course data) */

/* one 0xC-byte sect entry of the course table */

/* one hover corner (0x5C bytes) */

/* exponent all ones (inf or NaN); the negated != keeps a value-context result in its own register (retail r20) */

static inline s32 is_finite(f32 x) {
    return (*(s32 *)&x & 0x7F800000) != 0x7F800000;
}

void car_calc_mtxA_from_course_pos(CarBody *car, f32 *pos_x, f32 *pos_z) {
    CarProgress *p;
    CarColiState *frame;
    CourseCheckpoint *sa;
    CourseCheckpoint *sb;
    CourseCheckpoint *first_checkpoint;
    Vec3 *pv;
    f32 *m;
    s32 bad;
    s32 corner;
    s32 count;
    s32 cp0;
    s32 cp1;
    s32 cp;
    u32 mask;
    u32 k;
    s32 hit;
    u32 j;
    s32 next;
    s32 n;
    CourseCheckpoint **tb; /* the checkpoints member of the first segment, stepped by whole segments */
    s32 i;
    register f32 n1x;
    register f32 n1y;
    register f32 n1z;
    register f32 py;
    register f32 px;
    register f32 pz;
    register f32 n2x;
    register f32 n2y;
    register f32 n2z;
    register f32 dot1;
    register f32 dot2;
    u32 bits;
    s32 branch;
    u8 *q;
    CarCorner *c;
    f32 dist;
    f32 x;
    f32 len;
    f32 da;
    f32 db;
    f32 t;
    Vec3 up;
    Vec3 hit_normal;
    Vec3 nrm;
    Vec3 other_edge;
    Vec3 w;
    Vec3 u;
    f32 frac;
    f32 sect_ratio;
    f32 hit_t;
    s32 a;

    p = car->progress;
    if (stcoli_data == NULL || p == NULL || p->restart_sect < 0) {
        mathutil_mtxA_from_translate_xyz(0.0f, 1.0f, -0.1f);
        return;
    }
    count = stcoli_data->segment_count;
    cp = p->restart_sect;
    frac = p->restart_ratio;
    sa = stcoli_data->segments[cp].checkpoints;
    dist = sa->track_start + (f32)(frac * (sa->track_end - sa->track_start));
    if (p->lap > p->restart_lap || p->line_cross_count > p->restart_line_cross_count) {
        dist = 5.0f;
        cp = coli_find_sect_at_distance(&frac, cp, dist);
    } else {
        p->lap = p->restart_lap;
        p->line_cross_count = p->restart_line_cross_count;
    }

    if (stcoli_data->is_loop != 0) {
        if (5.0f > dist) {
            dist = 5.0f;
            cp = coli_find_sect_at_distance(&frac, cp, dist);
        } else if (5.0f > *stcoli_data->length - dist) {
            dist = *stcoli_data->length - 5.0f;
            cp = coli_find_sect_at_distance(&frac, cp, dist);
        }
    } else if (5.0f > dist || 5.0f > *stcoli_data->length - dist) {
        if (p->restart_pos.z < 0.0f) {
            dist = 5.0f;
            cp = coli_find_sect_at_distance(&frac, cp, dist);
        } else {
            dist = *stcoli_data->length - 5.0f;
            cp = coli_find_sect_at_distance(&frac, cp, dist);
        }
    }

    n = coli_find_sect_at_distance(&sect_ratio, cp, 20.0f + dist);
    if (n != cp && coli_is_sect_range_without_cylinder_change(n, cp, count) == 0) {
        dist -= 20.0f;
        cp = coli_find_sect_at_distance(&frac, cp, dist);
    }
    n = coli_find_sect_at_distance(&sect_ratio, cp, dist - 20.0f);
    if (n != cp && coli_is_sect_range_without_cylinder_change(n, cp, count) == 0) {
        dist = 20.0f + dist;
        cp = coli_find_sect_at_distance(&frac, cp, dist);
    }
    if (stage_get_course_id() == 0x10 || stage_get_course_id() == 0x1C) {
        n = coli_find_sect_at_distance(&sect_ratio, cp, 40.0f + dist);
        if (n != cp && coli_is_sect_range_without_split(n, cp, count) == 0) {
            dist -= 40.0f;
            cp = coli_find_sect_at_distance(&frac, cp, dist);
        }
        n = coli_find_sect_at_distance(&sect_ratio, cp, dist - 20.0f);
        if (n != cp && coli_is_sect_range_without_merge(n, cp, count) == 0) {
            dist = 20.0f + dist;
            cp = coli_find_sect_at_distance(&frac, cp, dist);
        }
    }
    n = coli_find_sect_at_distance(&sect_ratio, cp, 100.0f + dist);
    if (n != cp && coli_is_sect_range_joined(n, cp, count) == 0) {
        for (i = 0; i < count; i++) {
            a = (cp + i + count) % count;
            sa = stcoli_data->segments[a].checkpoints;
            next = (a + 1) % count;
            if (next == 0) {
                break;
            }
            if (sa->joins_next == 0
#if VERSION != VERSION_JPN
                || (next == 0x8C && stage_get_course_id() == 3)
#endif
            ) {
                frac = 0.0f;
                cp = next;
                sa = stcoli_data->segments[cp].checkpoints;
                dist = sa->track_start + (f32)(frac * (sa->track_end - sa->track_start));
                break;
            }
        }
    }
    n = coli_find_sect_at_distance(&sect_ratio, cp, dist - 5.0f);
    if (n != cp && coli_is_sect_range_joined(n, cp, count) == 0) {
        dist = 5.0f + dist;
        cp = coli_find_sect_at_distance(&frac, cp, dist);
    }

    if (stage_get_course_id() == 3 && (cp == 0x3F || cp == 0x3E)) {
        frac = 0.0f;
        cp = 0x40;
        sa = stcoli_data->segments[0x40].checkpoints;
        dist = sa->track_start + (f32)(frac * (sa->track_end - sa->track_start));
    }
    if (stage_get_course_id() == 0x23 && (cp == 0x90 || (cp == 0x91 && frac < 0.1f))) {
        frac = 0.1f;
        cp = 0x91;
        sa = stcoli_data->segments[0x91].checkpoints;
        dist = sa->track_start + (f32)(frac * (sa->track_end - sa->track_start));
    }
    if (stage_get_course_id() == 9) {
        f32 tbl[4][2] = {{16361.0f, 16361.0f}, {16661.0f, 16661.0f}, {16961.0f, 16961.0f}, {17261.0f, 17261.0f}};

        for (j = 0; j < 4; j++) {
            if (tbl[j][0] - 10.0f < dist && 10.0f + tbl[j][1] > dist) {
                cp = coli_find_sect_at_distance(&frac, cp, 10.0f + tbl[j][1]);
                sa = stcoli_data->segments[cp].checkpoints;
                dist = sa->track_start + (f32)(frac * (sa->track_end - sa->track_start));
            }
        }
    }
    if (stage_get_course_id() == 0xD) {
        f32 tbl[7][2] = {{6459.0f, 6496.0f}, {7259.0f, 7296.0f}, {8059.0f, 8096.0f}, {13407.0f, 13425.0f},
                         {13534.0f, 13552.0f}, {13661.0f, 13679.0f}, {14137.0f, 14152.0f}};

        for (k = 0; k < 7; k++) {
            if (tbl[k][0] - 10.0f < dist && 10.0f + tbl[k][1] > dist) {
                cp = coli_find_sect_at_distance(&frac, cp, 10.0f + tbl[k][1]);
                sa = stcoli_data->segments[cp].checkpoints;
                dist = sa->track_start + (f32)(frac * (sa->track_end - sa->track_start));
            }
        }
    }
    if (stage_get_course_id() == 0xF) {
        f32 tbl[2] = {16954.0f, 16970.0f};

        if (tbl[0] - 10.0f < dist && 10.0f + tbl[1] > dist) {
            cp = coli_find_sect_at_distance(&frac, cp, 10.0f + tbl[1]);
        }
    }

    frame = ((CarColiState *)coli_get_state());
    coli_calc_road_frames(frac, cp, 0);
    branch = coli_find_nearest_branch(&p->restart_pos);
    if (stage_get_course_id() == 0x1B && branch == 2) {
        branch = 1;
    }
    mathutil_mtxA_from_mtx(frame->probes[branch]);
    if (pos_x != NULL) {
        av_system_mathutil_data->mtxA[0][3] = *pos_x;
    }
    if (pos_z != NULL) {
        av_system_mathutil_data->mtxA[2][3] = *pos_z;
    }
    for (i = 0; i < frame->branch_record_count; i++) {
        p->restart_sects[i] = cp;
        p->restart_ratios[i] = frac;
    }

    {
        Vec3 v[4];

        mathutil_mtxA_tf_point_xyz(&up, 0.0f, 1000.0f, 0.0f);
        mathutil_mtxA_tf_point_xyz(&v[0], 0.0f, -1000.0f, 0.0f);
        mask = 0x880001;
        if (branch < 4) {
            mask |= 0x80000000 >> branch;
        }
        mathutil_mtxA_push();
        hit = coli_sweep_course(&v[0], &up, &hit_t, &hit_normal, mask, p->restart_sects, frame->branch_record_count, 0, 0, car);
        mathutil_mtxA_peek();
        if (hit == 0) {
            hit = coli_sweep_course(&v[0], &up, &hit_t, &hit_normal, mask & 0x07FFFFFF, p->restart_sects, frame->branch_record_count, 0, 0, car);
        }
        mathutil_mtxA_pop();

        if (hit != 0) {
            mathutil_mtxA_set_3x3(frame->probes[frame->hit_branch]);
            mathutil_mtxA_set_translate_at(&mathutilData->mtxA[0][0], v[0].z, v[0].y, v[0].x);
            p->restart_sect = frame->hit_sect;
            p->restart_ratio = frame->hit_ratio;
            {
                u8 tbl[5][4] = {{2, 1, 0, 3}, {2, 3, 1, 3}, {0, 2, 3, 2}, {3, 1, 0, 1}, {1, 0, 2, 0}};

                bits = 0;
                q = NULL;
                /* pointer, counter and corner in their own locals: retail r22, r25, r26 */
                for (corner = 0, pv = v, c = car->corners; corner < 4; corner++, pv++, c++) {
                    mathutil_mtxA_tf_point_xyz(pv, c->pos.x, c->pos.y - 100.0f, c->pos.z);
                    mathutil_mtxA_tf_point_xyz(&up, c->pos.x, 100.0f + c->pos.y, c->pos.z);
                    mathutil_mtxA_push();
                    if (coli_sweep_course(pv, &up, &hit_t, &hit_normal, 0x880001, p->restart_sects, frame->branch_record_count, 0, 0, car) != 0) {
                        bits |= 1 << corner;
                    }
                    mathutil_mtxA_pop();
                }
                if (bits == 0xF) {
                    q = tbl[0];
                } else if (bits == 0xE) {
                    q = tbl[1];
                } else if (bits == 0xD) {
                    q = tbl[2];
                } else if (bits == 0xB) {
                    q = tbl[3];
                } else if (bits == 7) {
                    q = tbl[4];
                }
                if (q != NULL) {
                    psvec_sub(&v[q[0]], &v[q[1]], &nrm);
                    psvec_sub(&v[q[2]], &v[q[3]], &other_edge);
                    mathutil_vec_cross_prod(&nrm, &other_edge, &nrm);
                    len = mathutil_vec_normalize_len(&nrm);
                    if (is_finite(len)) {
                        u.x = av_system_mathutil_data->mtxA[0][2];
                        u.y = av_system_mathutil_data->mtxA[1][2];
                        u.z = av_system_mathutil_data->mtxA[2][2];
                        mathutil_vec_cross_prod(&nrm, &u, &w);
                        bad = !is_finite(mathutil_vec_normalize_len(&w));
                        mathutil_vec_cross_prod(&w, &nrm, &u);
                        bad |= !is_finite(mathutil_vec_normalize_len(&u));
                        if (!bad) {
                            m = av_system_mathutil_data->mtxA[0];
                            m[0] = w.x;
                            m[1] = nrm.x;
                            m[2] = u.x;
                            m[4] = w.y;
                            m[5] = nrm.y;
                            m[6] = u.y;
                            m[8] = w.z;
                            m[9] = nrm.z;
                            m[10] = u.z;
                        }
                    }
                }
            }
        } else {
            p->restart_sect = cp;
            p->restart_ratio = frac;
        }
    }

    x = 0.0f;
    if (stage_get_course_id() == 10) {
        if (cp == 0x7F || cp == 0x80 || cp == 0x81) {
            x = -35.0f;
            cp0 = 0x7F;
            cp1 = 0x81;
        } else if (cp == 0x85 || cp == 0x86 || cp == 0x87) {
            x = -35.0f;
            cp0 = 0x85;
            cp1 = 0x87;
        } else if (cp == 0x8B || cp == 0x8C || cp == 0x8D) {
            x = -35.0f;
            cp0 = 0x8B;
            cp1 = 0x8D;
        } else if (cp == 0x82 || cp == 0x83 || cp == 0x84) {
            x = 35.0f;
            cp0 = 0x82;
            cp1 = 0x84;
        } else if (cp == 0x88 || cp == 0x89 || cp == 0x8A) {
            x = 35.0f;
            cp0 = 0x88;
            cp1 = 0x8A;
        }
        if (0.0f != x) {
            tb = &stcoli_data->segments->checkpoints;
            first_checkpoint = *(CourseCheckpoint **)((u8 *)tb + cp0 * sizeof(CourseSegment));
            sb = *(CourseCheckpoint **)((u8 *)tb + cp1 * sizeof(CourseSegment));
            mathutil_mtxA_get_translate_vec(&mathutilData->mtxA[0][0], &game_scene_work->scratchVec);
            px = game_scene_work->scratchVec.x;
            py = game_scene_work->scratchVec.y;
            pz = game_scene_work->scratchVec.z;
            n1x = first_checkpoint->start_normal.x;
            n1y = first_checkpoint->start_normal.y;
            n1z = first_checkpoint->start_normal.z;
            n2x = sb->end_normal.x;
            n2y = sb->end_normal.y;
            n2z = sb->end_normal.z;
            /* distances of the point to the two planes */
            MATHUTIL_DOT_3(dot1, px, py, pz, n1x, n1y, n1z);
            MATHUTIL_DOT_3(dot2, px, py, pz, n2x, n2y, n2z);
            da = first_checkpoint->start_distance + dot1;
            db = sb->end_distance + dot2;
            t = da / (da + db);
            if (t < 0.0f) {
                t = 0.0f;
            } else if (t > 1.0f) {
                t = 1.0f;
            }
            x = x - (f64)(x * PPC_FABS((f32)(2.0f * t) - 1.0f));
        }
    }
    mathutil_mtxA_translate_xyz(x, (mode_current == 9 && !(car->flags & 0x400)) ? 0.1f : 1.0f, 0.0f);
}

/* fzgx:end car_calc_mtxA_from_course_pos */

/* fzgx:begin car_calc_mtxA_from_restart_pos */
void car_calc_mtxA_from_restart_pos(void *car) {
    car_calc_mtxA_from_course_pos(car, NULL, NULL);
}
/* fzgx:end car_calc_mtxA_from_restart_pos */

/* fzgx:begin car_update_progress_without_race */
void car_update_progress_without_race(CarBody *car, s32 reset) {
    car_update_progress(car, reset, NULL);
}
/* fzgx:end car_update_progress_without_race */

/* fzgx:begin car_update_progress */
#include "mathutil_lc.h"
/* lap time: frames, sub-frame fraction, minutes/seconds/milliseconds */

/* one 0x50-byte branch record of a sect (course data) */

/* one 0xC-byte sect entry of the course table */

/* exponent all ones (inf or NaN) */

static inline s32 car_has_new_line_crossing(CarProgress *p) {
    s32 changed;

    changed = 1;
    if (p->restart_lap == p->lap && p->restart_line_cross_count == p->line_cross_count) {
        changed = 0;
    }
    return changed;
}

static inline void car_set_vec(Vec3 *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

/* frames -> minutes, seconds, milliseconds */

static inline void car_calc_time_fields(CarTime *t) {
    u32 frames;
    f32 frac;
    u32 min;
    u32 ms;

    frames = t->frames;
    if (frames >= 360000) {
        t->min = 99;
        t->sec = 59;
        t->ms = 999;
    } else {
        frac = t->frac;
        if (frac >= 1.0f) {
            frac -= 1.0f;
            frames++;
        }
        min = frames / 3600;
        if (min >= 100) {
            t->min = 99;
            t->sec = 59;
            t->ms = 999;
        } else {
            frames -= min * 3600;
            t->min = min;
            t->sec = frames / 60;
            frames -= frames / 60 * 60;
            frac = (frames + frac) / 60.0f;
            ms = frac * 1000.0f;
            if (ms > 999) {
                ms = 999;
            }
            t->ms = ms;
        }
    }
}

static inline void car_sum_times(CarTime *dst, CarTime *a, CarTime *b) {
    dst->frames = a->frames + b->frames;
    dst->frac = a->frac + b->frac;
    if (dst->frac >= 1.0f) {
        dst->frac -= 1.0f;
        dst->frames++;
    }
    dst->min = a->min + b->min;
    dst->sec = a->sec + b->sec;
    dst->ms = a->ms + b->ms;
    while (dst->ms >= 1000) {
        dst->ms -= 1000;
        dst->sec++;
    }
    while (dst->sec >= 60) {
        dst->sec -= 60;
        dst->min++;
    }
    if (dst->min >= 100) {
        dst->ms = 999;
        dst->sec = 59;
        dst->min = 99;
    }
}

/* distance (squared) to the point coli_find_sect_on_branch reports; the point is optional there */

static inline f32 car_branch_point_dist_sq(Vec3 *pos, Vec3 *out_pos) {
    if (!out_pos) {
        return 0.0f;
    }
    return mathutil_vec_distance_sq(pos, out_pos);
}

void car_update_progress(CarBody *car, s32 reset, CarRaceClock *race) {
    f32 w;
    CarProgress *p;
    CarProgress *q;
    s32 count;
    s32 keep;
    s8 dir;
    s32 use_followed;
    s32 warp;
    s32 i;
    s32 idx;
    s32 r;
    s32 branch;
    s32 best;
    s32 changed;
    s32 below;
    s32 belowPrev;
    CourseSegment *tbl;
    CourseSegment *e;
    CourseCheckpoint *sb;
    CourseCheckpoint *sa;
    CarColiState *frame;
    f32 *m;
    f32 a;
    f32 b;
    f32 diff;
    f32 bestDist;
    f32 prev;
    f32 cur;
    f32 za;
    f32 zb;
    f32 t;
    f32 fa;
    f32 fb;
    f32 dot;
    f32 da;
    f32 db;
    f32 frac;
    f32 frac2;
    Vec3 pt;
    Vec3 pt2;
    f32 bestDist2;

    p = car->progress;
    dir = 0;
    if (p != NULL && stcoli_data != NULL && (count = stcoli_data->segment_count) != 0) {
    if (p->needs_sect_search != 0) {
        p->prev_pos = car->pos;
    }
    if (reset != 0) {
        keep = 0;
        use_followed = 1;
    } else if (car->flags2 & 8) {
        keep = car->flags & 2;
        use_followed = car->ground_proximity > 0.0f;
    } else {
        keep = 1;
        use_followed = 0;
    }
    warp = 0;
    if (reset == 0 && !(car->flags & 0x10000) && p->lap_times[0].frames < 360000 && race != NULL &&
        race->race_frames != 0) {
        p->lap_times[0].frames++;
    }

    if (*p->sects < 0) {
        p->followed_pos = p->restart_pos;
        p->followed_sects[0] = p->restart_sect;
        p->followed_ratios[0] = p->restart_ratio;
        if (p->followed_sects[0] < 0) {
            p->followed_sects[0] = 0;
        }
        if (p->needs_sect_search != 0) {
            p->followed_pos = car->pos;
            if (stage_get_course_id() == 0x2A) {
                p->followed_sects[0] = ((s32)coli_find_nearest_sect((void *)&p->followed_pos, p->followed_ratios));
            } else {
                p->followed_sects[0] = ((s32)coli_find_sect_near_start((void *)&p->followed_pos, (void *)p->followed_ratios));
            }
        }
        p->needs_sect_search = 0;
        keep = 0;
        use_followed = 1;
        reset = 1;
    } else {
        if (use_followed != 0 && car->ground_sect >= 0) {
            p->nearest_sects[0] = car->ground_sect;
            p->nearest_ratios[0] = car->ground_ratio;
            if (!(car->flags & 0x20000000) && p->followed_sects[0] < p->nearest_sects[0]) {
                sa = stcoli_data->segments[p->followed_sects[0]].checkpoints;
                sb = stcoli_data->segments[p->nearest_sects[0]].checkpoints;
                a = sa->track_start + (f32)(p->followed_ratios[0] * (sa->track_end - sa->track_start));
                b = sb->track_start + (f32)(p->nearest_ratios[0] * (sb->track_end - sb->track_start));
                diff = b - a - mathutil_sqrt(mathutil_vec_distance_sq(&p->followed_pos, &car->pos));
                if (stage_get_course_id() == 3) {
                    if (diff > 1500.0f) {
                        warp = 1;
                    }
                } else if (diff > 1000.0f) {
                    warp = 1;
                }
            }
            p->followed_sects[0] = p->nearest_sects[0];
        }
        p->followed_pos = car->pos;
        p->followed_sects[0] = coli_follow_sect_or_keep(&p->followed_pos, p->followed_ratios, p->followed_sects[0]);
    }

    if (use_followed != 0) {
        p->sects = p->followed_sects;
        p->sect_ratios = p->followed_ratios;
        p->nearest_sects[0] = -1;
    } else {
        if (stage_get_course_id() == 0x1D) {
            p->nearest_sects[0] = coli_follow_sect(&car->pos, p->nearest_ratios, *p->sects);
            if (p->nearest_sects[0] < 0) {
                p->nearest_sects[0] = ((s32)coli_find_nearest_sect((void *)&car->pos, p->nearest_ratios));
            }
        } else {
            p->nearest_sects[0] = ((s32)coli_find_nearest_sect((void *)&car->pos, p->nearest_ratios));
        }
        if (p->nearest_sects[0] >= 0) {
            p->sects = p->nearest_sects;
            p->sect_ratios = p->nearest_ratios;
        } else {
            p->sects = p->followed_sects;
            p->sect_ratios = p->followed_ratios;
            p->nearest_sects[0] = -1;
        }
    }

    p->in_sect[0] = coli_check_in_sect(&car->pos, *p->sects, 0);
    if ((idx = *p->sects) >= 0) {
        bestDist = 0.0f;
        tbl = car_get_sect_table();
        best = 0;
        for (i = 1; i < tbl[idx].checkpoint_count; i++) {
            r = coli_find_sect_on_branch(&car->pos, &frac, *p->sects, i, &pt);
            if (r < 0) {
                p->sects[i] = *p->sects;
                p->sect_ratios[i] = *p->sect_ratios;
            } else {
                p->sects[i] = r;
                p->sect_ratios[i] = frac;
                {
                    f32 d = car_branch_point_dist_sq(&car->pos, &pt);

                    if (best <= 0 || bestDist >= d) {
                        best = i;
                        bestDist = d;
                    }
                }
            }
            p->in_sect[i] = coli_check_in_sect(&car->pos, p->sects[i], i);
        }
        p->sect_branch_count = tbl[idx].checkpoint_count;
    } else {
        p->sect_branch_count = 0;
    }

    if ((idx = p->followed_sects[0]) >= 0) {
        bestDist2 = 0.0f;
        tbl = car_get_sect_table();
        best = 0;
        for (i = 1; i < tbl[idx].checkpoint_count; i++) {
            r = coli_find_sect_on_branch(&car->pos, &frac2, p->followed_sects[0], i, &pt2);
            if (r < 0) {
                p->followed_sects[i] = p->followed_sects[0];
                p->followed_ratios[i] = p->followed_ratios[0];
            } else {
                p->followed_sects[i] = r;
                p->followed_ratios[i] = frac2;
                {
                    f32 d = car_branch_point_dist_sq(&car->pos, &pt2);

                    if (best <= 0 || bestDist2 >= d) {
                        best = i;
                        bestDist2 = d;
                    }
                }
            }
        }
    } else {
        best = 0;
    }

    if ((p->followed_sects[0] < 0 || car_is_out_of_course(car, p->followed_sects, count)) &&
        (p->nearest_sects[0] < 0 || car_is_out_of_course(car, p->nearest_sects, count))) {
        car->flags |= 0x800;
    }

    frame = ((CarColiState *)coli_get_state());
    if (p->nearest_sects[0] < 0 || p->nearest_sects[0] == p->followed_sects[0]) {
        coli_calc_road_frames(p->sect_ratios[best], p->sects[best], (void *)car->curve_cache);
    } else {
        coli_calc_road_frames(p->followed_ratios[0], p->followed_sects[0], (void *)car->curve_cache);
    }
    branch = coli_find_nearest_branch(&car->pos);
    p->branch_record_count = frame->branch_record_count;
    p->branch = branch;
    memcpy(p, frame->probes[branch], 0x80);

    if (!(car->flags & 0x20002)) {
        mathutil_mtxA_push();
        mathutil_mtxA_set_3x3(car->body_mtx);
        m = &mathutilData->mtxA[0][0];
        {
            f32 z;
            f32 y;
            f32 x;

            z = m[10];
            z *= -1.0f;
            y = m[6];
            y *= -1.0f;
            x = m[2];
            x *= -1.0f;
            car_set_vec(&game_scene_work->scratchVec, x, y, z);
        }
        dot = mathutil_vec_dot_prod(&p->road_forward, &game_scene_work->scratchVec);
        if (0.0f > dot) {
            p->reverse_timer++;
        } else {
            p->reverse_timer--;
        }
        mathutil_mtxA_pop();
    } else {
        p->reverse_timer--;
    }
    p->reverse_changed = 0;
    if (p->reverse_timer >= 30) {
        if (p->is_reverse == 0) {
            p->is_reverse = 1;
            p->reverse_changed = 1;
        }
        p->reverse_timer = 30;
    } else if (p->reverse_timer <= 0) {
        if (p->is_reverse != 0) {
            p->is_reverse = 0;
            p->reverse_changed = 1;
        }
        p->reverse_timer = 0;
    }

    if (!(car->flags & 0x08000000)) {
        prev = p->lap_distance;
        p->course_length = *stcoli_data->length;
        if (p->followed_sects[0] < 0) {
            p->lap_distance = 0.0f;
            prev = 0.0f;
        } else {
            if (p->followed_sects[branch] < 0) {
                branch = 0;
            }
            sa = &car_get_sect_table()[p->followed_sects[branch]].checkpoints[branch];
            p->lap_distance = sa->track_start + (f32)(p->followed_ratios[branch] * (sa->track_end - sa->track_start));
        }
        cur = p->lap_distance;
        changed = car_has_new_line_crossing(p);
        if (stcoli_data->is_loop != 0) {
            sa = car_get_sect_table()[0].checkpoints;
            if (changed != 0 || (PPC_FABS(cur) < 50.0 && PPC_FABS(prev) < 50.0)) {
                za = car->pos.z;
                zb = p->prev_pos.z;
                below = za < 0.0f;
                belowPrev = zb < 0.0f;
                if (below && !belowPrev) {
                    if (-1.0f < car->pos.y - sa->start.y || -1.0f < p->prev_pos.y - sa->start.y ||
                        stage_get_course_id() == 0x21 || stage_get_course_id() == 0x29) {
                        dir = 1;
                    }
                } else if (!below && belowPrev) {
                    dir = -1;
                }
            }
            if (dir == 0) {
                e = car_get_sect_table();
                sb = e[count - 1].checkpoints;
                if (changed != 0 || (PPC_FABS(p->course_length - cur) < 50.0 && PPC_FABS(p->course_length - prev) < 50.0)) {
                    da = car->pos.x * sb->end_normal.x;
                    w = p->prev_pos.x;
                    db = w * sb->end_normal.x;
                    da += car->pos.y * sb->end_normal.y;
                    db += p->prev_pos.y * sb->end_normal.y;
                    w = car->pos.z;
                    da += w * sb->end_normal.z;
                    w = p->prev_pos.z;
                    db += w * sb->end_normal.z;
                    w = sb->end_distance;
                    za = w + da;
                    zb = w + db;
                    below = za < 0.0f;
                    belowPrev = zb < 0.0f;
                    if (below && !belowPrev) {
                        if (-1.0f < car->pos.y - sb->end.y || -1.0f < p->prev_pos.y - sb->end.y ||
                            stage_get_course_id() == 0x21 || stage_get_course_id() == 0x29) {
                            dir = 1;
                        }
                    } else if (!below && belowPrev) {
                        dir = -1;
                    }
                }
            }
        } else {
            sa = car_get_sect_table()[0].checkpoints;
            if (changed != 0 || ((cur < 50.0f || p->course_length - cur < 50.0f) &&
                                 (prev < 50.0f || p->course_length - prev < 50.0f))) {
                za = car->pos.z;
                zb = p->prev_pos.z;
                below = za < 0.0f;
                belowPrev = zb < 0.0f;
                if (below && !belowPrev) {
                    if (-1.0f < car->pos.y - sa->start.y || -1.0f < p->prev_pos.y - sa->start.y ||
                        stage_get_course_id() == 0x21) {
                        dir = 1;
                    }
                } else if (!below && belowPrev) {
                    dir = -1;
                }
            }
        }

        if (dir != 0 && !(car->flags & 0x10000) && (car->flags2 & 8) && p->restart_sect >= 0) {
            t = 0.0f;
            if (dir > 0) {
                p->line_cross_count++;
            } else {
                p->line_cross_count--;
            }
            if (p->line_cross_count > 10000) {
                p->line_cross_count = 10000;
            }
            if (p->line_cross_count < -1) {
                p->line_cross_count = -1;
            }
            if (p->lap - p->line_cross_count > 1) {
                p->line_cross_count = p->lap - 1;
            }
            if (p->lap < p->line_cross_count) {
                p->lap = p->line_cross_count;
                if (p->line_cross_count != 0) {
                    fa = PPC_FABS(za);
                    fb = PPC_FABS(zb);
                    t = fb / (fa + fb);
                    if (!is_finite(t)) {
                        t = 0.0f;
                    } else if (t < 0.0f) {
                        t = 0.0f;
                    } else if (t > 1.0f) {
                        t = 1.0f;
                    }
                    if (p->lap_times[0].frames < 360000) {
                        p->lap_times[0].frames--;
                        p->lap_times[0].frac += t;
                    } else {
                        p->lap_times[0].frames = 360000;
                        p->lap_times[0].frac = 0.0f;
                    }
                    if (p->lap_times[0].frac >= 1.0f) {
                        p->lap_times[0].frac -= 1.0f;
                        p->lap_times[0].frames++;
                    }
                    car_calc_time_fields(&p->lap_times[0]);
                }
                car_copy_time((void *)&p->lap_times[8], (void *)&p->lap_times[7], 0, 0);
                car_copy_time((void *)&p->lap_times[7], (void *)&p->lap_times[6], 0, 0);
                car_copy_time((void *)&p->lap_times[6], (void *)&p->lap_times[5], 0, 0);
                car_copy_time((void *)&p->lap_times[5], (void *)&p->lap_times[4], 0, 0);
                car_copy_time((void *)&p->lap_times[4], (void *)&p->lap_times[3], 0, 0);
                car_copy_time((void *)&p->lap_times[3], (void *)&p->lap_times[2], 0, 0);
                car_copy_time((void *)&p->lap_times[2], (void *)&p->lap_times[1], 0, 0);
                car_copy_time((void *)&p->lap_times[1], (void *)&p->lap_times[0], 0, 0);
                if ((p->best_lap_time.frames == 0 && 0.0f == p->best_lap_time.frac) ||
                    p->lap_times[0].frames < p->best_lap_time.frames ||
                    (p->lap_times[0].frames == p->best_lap_time.frames && p->lap_times[0].frac < p->best_lap_time.frac)) {
                    car_copy_time((void *)&p->best_lap_time, (void *)&p->lap_times[0], 0, 0);
                    p->best_lap_index = p->lap > 0 ? p->lap - 1 : 0;
                }
                car_sum_times(&p->total_time, &p->total_time, &p->lap_times[0]);
                car_clear_time((void *)&p->lap_times[0], 0);
                p->lap_times[0].frac = 1.0f - t;
                if (p->lap_times[0].frac >= 1.0f) {
                    p->lap_times[0].frac -= 1.0f;
                    p->lap_times[0].frames++;
                }
                p->gate_mask = -1;
                car->flags |= 0x40000;
            }
        }
        if (p->lap == p->line_cross_count) {
            coli_pass_time_extension_gate(&car->pos, &car->prev_pos, &p->gate_mask);
        }
        car_calc_time_fields(&p->lap_times[0]);
        car_sum_times(&p->race_time, &p->total_time, &p->lap_times[0]);
        if (stcoli_data->is_loop != 0) {
            p->race_distance = p->lap_distance;
        } else {
            p->race_distance = p->lap_distance + (f32)(p->course_length * p->line_cross_count);
        }
    }

    if (warp != 0 && dir >= 0) {
        car_phys_crash((void *)car);
    }
    if (car->flags2 & 8) {
        p->prev_pos = car->pos;
    }
    if (!(car->flags & 0x800) && warp == 0 && keep == 0 && (q = car->progress) != NULL) {
        for (i = 0; i < 4; i++) {
            q->restart_sects[i] = q->sects[i];
            q->restart_ratios[i] = q->sect_ratios[i];
        }
        q->restart_sect = car->ground_sect;
        q->restart_ratio = car->ground_ratio;
        q->restart_pos = car->pos;
        q->restart_lap = q->lap;
        q->restart_line_cross_count = q->line_cross_count;
    }
    if (reset != 0) {
        p->restart_sect = -1;
    }
    }
}

/* fzgx:end car_update_progress */

/* fzgx:begin car_init_ranking_without_race */
#if VERSION == VERSION_JPN
/* Only the Japanese version has this function, and nothing there calls it (named by its address there). */
u8 car_get_player_count(void) {
    return car_player_count;
}
#endif

/* TU A .bss 6DA7A..6DA7D: defined here, after the objects of car_place_on_start_grid_common and before car_init_ranking (retail .bss order) */
static u8 car_best_player_rank = 0;
static u8 car_worst_player_rank = 0;
static u8 car_best_player_index = 0;
static u8 car_worst_player_index = 0;

/* Unknown retail objects: .rodata 3CDC..3CEF, no retail function reads them (after car_update_progress's literals) */
static const GXColor car_pad_3[3] = {{0xC0, 0x00, 0x00, 0xFF}, {0x00, 0x00, 0xC0, 0xFF}, {0x00, 0x00, 0x00, 0x00}};
const f64 car_pad_4 = 640.0;
void car_init_ranking_without_race(void) {
    car_init_ranking( (0));
}
/* fzgx:end car_init_ranking_without_race */

/* fzgx:begin car_init_ranking */
void car_init_ranking(void *race) {
    s32 i;

    for (i = 0; i < 30; i++) {
        car_index_at_rank[i] = i;
        car_rank_of_index[i] = i;
    }
    av_copy_memset_lc( car_course_gaps, 0, 0x6CC);
    av_copy_memset_lc( car_side_gaps, 0, 0x6CC);
    car_best_player_index = 0;
    car_worst_player_index = 0;
    car_best_player_rank = 1;
    car_worst_player_rank = 1;
    if (car_bodies != NULL && car_bodies->progress != NULL) {
        car_best_player_rank = car_bodies->progress->rank;
        car_worst_player_rank = car_bodies->progress->rank;
    }
    car_update_ranking((void *)race);
}
/* fzgx:end car_init_ranking */

/* fzgx:begin car_update_ranking */
#include "mathutil_lc.h"
static f64 sign_of(f32 x) {
    return (x < 0.0f) ? -1.0 : 1.0;
}

/* mathutilData: matrix A in the locked cache (LC_BASE, mathutil_lc.h) */


static inline void car_find_player_rank_range(CarBody *racers) {
    s32 i;
    s8 car_index;
    u8 rank;
    s8 *port;

    port = (s8 *)&car_port_car_indexes;
    for (i = 0; i < 4; port++, i++) {
        car_index = *port;
        if (car_index != -1) {
            rank = racers[car_index].progress->rank;
            if (rank < car_best_player_rank) {
                car_best_player_rank = rank;
                car_best_player_index = car_index;
            }
            if (rank > car_worst_player_rank) {
                car_worst_player_rank = rank;
                car_worst_player_index = *port;
            }
        }
    }
}

void car_update_ranking(struct RaceRanking *race) {
    s8 start[4];
    s8 end[4];
    s16 car_indexes[30];
    s32 group[30];
    f32 keys[30];
    CarBody *bodies;
    CarProgress *p;
    s32 i;
    s32 g;
    s8 best;
    s32 j;
    s8 k;
    f32 ratio;
    CarProgress *q;
    s32 m;

    /* retail tests the course word signed (cmpwi), though globals.h types it u32 */
    if (stcoli_data != NULL && stcoli_data->segment_count != 0) {
        car_surviving_count = 0;
        car_goal_count = 0;
        for (i = 0; i < car_body_count; i++) {
            u32 flags = car_bodies[car_index_at_rank[i]].flags;
            if (flags & 0x20000000) {
                group[i] = 3;
            } else if (flags & 0x10000) {
                group[i] = 0;
                car_surviving_count++;
                car_goal_count++;
            } else if ((race != NULL && (race->flags & 0x8000)) || !(flags & 0x08000000)) {
                group[i] = 1;
                car_surviving_count++;
            } else {
                group[i] = 2;
            }
        }
        if (race != NULL) {
            race->surviving_racer_count = car_surviving_count;
            race->goal_racer_count = car_goal_count;
        }

        k = 0;
        for (g = 0; g < 4; g++) {
            start[g] = k;
            for (i = 0; i < car_body_count; i++) {
                if (group[i] == g) {
                    s8 car_index = car_index_at_rank[i];
                    p = car_bodies[car_index].progress;
                    if (g == 0) {
                        keys[k] = p->total_time.frames + p->total_time.frac;
                    } else {
                        keys[k] = p->race_distance;
                    }
                    car_indexes[k++] = car_index;
                }
            }
            end[g] = k;
        }

        for (g = 0; g < 4; g++) {
            for (i = start[g]; i < end[g]; i++) {
                f32 bestKey = keys[i];
                best = i;
                for (j = i + 1; j < end[g]; j++) {
                    if (g == 0) {
                        if (bestKey > keys[j]) {
                            bestKey = keys[j];
                            best = j;
                        }
                    } else if (bestKey < keys[j]) {
                        best = j;
                        bestKey = keys[j];
                    }
                }
                if (best != i) {
                    s16 car_index = car_indexes[i];
                    f32 key;
                    car_indexes[i] = car_indexes[best];
                    car_indexes[best] = car_index;
                    key = keys[i];
                    keys[i] = keys[best];
                    keys[best] = key;
                }
                car_index_at_rank[i] = car_indexes[i];
            }
        }

        for (i = 0; i < car_body_count; i++) {
            s8 car_index = car_index_at_rank[i];
            bodies = &car_bodies[car_index];
            p = bodies->progress;
            p->rank = i;
            car_rank_of_index[car_index] = i;
            if (race != NULL) {
                race->rank_order[i] = car_index;
                race->records[i] = p;
            }
        }

        car_best_player_rank = 0xFF;
        car_worst_player_rank = 0;
        bodies = car_bodies;
        car_find_player_rank_range(bodies);
        if (car_best_player_rank == 0xFF) {
            car_best_player_index = 0;
            car_worst_player_index = 0;
            car_best_player_rank = 1;
            car_worst_player_rank = 1;
            if (bodies != NULL && bodies->progress != NULL) {
                car_best_player_rank = bodies->progress->rank;
                car_worst_player_rank = bodies->progress->rank;
            }
        }

        for (m = 0; m < car_body_count; m++, bodies++) {
            q = bodies->progress;
            mathutil_mtxA_set_3x3(bodies->body_mtx);
            mathutil_mtxA_set_translate(&bodies->pos);
            mathutil_mtxA_to_mtx(av_system_mathutil_data->scratchMtx);
            mathutil_mtxA_from_mtx(q);
            mathutil_mtxA_rigid_invert();
            if (q->m_search & 0x02200000) {
                ratio = 1.0f;
            } else {
                ratio = q->scale_y / q->scale_x;
                if (ratio < 0.05) {
                    ratio = 0.0f;
                }
            }
            mathutil_mtxA_mult_right(av_system_mathutil_data->scratchMtx);
            q->yaw_on_road = mathutil_mtxA_get_z_axis_yaw();
            if ((q->m_search & 0x02200000) || ratio == 0.0f) {
                q->road_width = q->road_flat_width;
                q->rel_xpos = av_system_mathutil_data->mtxA[0][3];
            } else if (q->m_search & 0x01800000) {
                Vec3 b;
                Vec3 a;
                f32 ang;

                q->road_width = 1.5707963705062866 * (q->hcylin * (q->scale_x + q->scale_y));
                {
                    f32 y = -0.5f * q->scale_y;
                    a.x = 0.0f;
                    a.z = 0.0f;
                    a.y = y;
                }
                psvec_set(&b, mathutilData->mtxA[2][3], mathutilData->mtxA[1][3], mathutilData->mtxA[0][3]);
                {
                    f64 s = sign_of(b.x);
                    ang = s * mathutil_acos(mathutil_vec_cos_between_unchecked(&a, &b));
                    if (q->m_search & 1) {
                        ang = sign_of(ang) * (32768.0 - PPC_FABS(ang));
                    }
                }
                q->rel_xpos = q->road_width * (ang / (65536.0f * q->hcylin));
            } else {
                Vec3 b;
                Vec3 a;
                f32 half;
                f32 dist;
                f32 ang;
                f32 scale;
                f32 width;
                f32 edge;

                scale = 2.1415927410125732f * ratio;
                q->road_width = (1.0f + scale) * (q->road_flat_width - q->capsule_flat_width);
                {
                    f32 y = -0.5f * q->capsule_diameter;
                    a.x = 0.0f;
                    a.z = 0.0f;
                    a.y = y;
                }
                psvec_set(&b, mathutilData->mtxA[2][3], mathutilData->mtxA[1][3], mathutilData->mtxA[0][3]);
                dist = PPC_FABS(b.x);
                half = 0.5f * q->capsule_flat_width;
                if (dist <= half) {
                    width = 2.0f * q->capsule_flat_width;
                    q->road_width = q->road_width + width;
                    if ((b.y >= 0.0f) ^ (q->m_search & 1)) {
                        edge = 0.5f * q->road_width;
                        dist = edge - dist;
                    }
                    if (b.x < 0.0f) {
                        dist = -dist;
                    }
                    q->rel_xpos = dist;
                } else {
                    b.x = (b.x < 0.0f) ? b.x + half : b.x - half;
                    {
                        f64 s = sign_of(b.x);
                        ang = s * mathutil_acos(mathutil_vec_cos_between_unchecked(&a, &b));
                        if (q->m_search & 1) {
                            ang = sign_of(ang) * (32768.0 - PPC_FABS(ang));
                        }
                    }
                    q->rel_xpos = 0.5 * ((ang / 32768.0f) * q->road_width);
                    if (q->rel_xpos < 0.0f) {
                        q->rel_xpos -= half;
                    } else {
                        q->rel_xpos += half;
                    }
                    width = 2.0f * q->capsule_flat_width;
                    q->road_width = q->road_width + width;
                }
            }
        }

        {
            f32 course_length;
            f32 wrap;
            u32 j;
            u32 pair;

            course_length = car_get_progress(0)->course_length;
            wrap = 0.5 * course_length;
            for (i = 0; i < car_body_count; i++) {
                CarProgress *a = car_get_progress(i);
                f32 dist0;
                f32 lat0;
                dist0 = a->lap_distance;
                lat0 = a->rel_xpos;
                pair = i * 29U - (i * (i + 1U)) / 2 - 1;
                j = i + 1;
                pair += j;
                for (; j < car_body_count; j++, pair++) {
                    CarProgress *b = car_get_progress(j);
                    f32 d = b->lap_distance - dist0;
                    if (d > wrap) {
                        d -= course_length;
                    } else if (d < -wrap) {
                        d += course_length;
                    }
                    car_course_gaps[pair] = d;
                    car_side_gaps[pair] = b->rel_xpos - lat0;
                }
            }
        }
    }
}

/* fzgx:end car_update_ranking */

/* fzgx:begin car_get_best_player_rank */
u8 car_get_best_player_rank(void) {
    return car_best_player_rank;
}
/* fzgx:end car_get_best_player_rank */

/* fzgx:begin car_get_worst_player_rank */
// car_get_worst_player_rank: Load byte from BSS and return

u8 car_get_worst_player_rank(void) {
    return car_worst_player_rank;
}
/* fzgx:end car_get_worst_player_rank */

/* fzgx:begin car_get_best_player_race_distance */
f32 car_get_best_player_race_distance(void) {
    if (car_best_player_index >= car_body_count) {
        return 0.0f;
    }
    return car_bodies[car_best_player_index].progress->race_distance;
}
/* fzgx:end car_get_best_player_race_distance */

/* fzgx:begin car_get_worst_player_race_distance */
f32 car_get_worst_player_race_distance(void) {
    if (car_worst_player_index >= car_body_count) {
        return 0.0f;
    }
    return car_bodies[car_worst_player_index].progress->race_distance;
}
/* fzgx:end car_get_worst_player_race_distance */

/* fzgx:begin car_get_road_forward_x */
// Returns x of the forward direction of the road.

f32 car_get_road_forward_x(u32 index) {
    CarBody *base;
    CarBody *addr;

    base = car_bodies;
    if (base != 0) {
        addr = &base[index];
    } else {
        addr = 0;
    }

    return addr->progress->road_forward.x;
}
/* fzgx:end car_get_road_forward_x */

/* fzgx:begin car_get_road_forward_y */
f32 car_get_road_forward_y(u32 index) {
    CarBody *base;
    CarBody *addr;

    base = car_bodies;
    if (base != 0) {
        addr = &base[index];
    } else {
        addr = 0;
    }

    return addr->progress->road_forward.y;
}
/* fzgx:end car_get_road_forward_y */

/* fzgx:begin car_get_road_forward_z */
f32 car_get_road_forward_z(u32 index) {
    CarBody *base;
    CarBody *addr;

    base = car_bodies;
    if (base != 0) {
        addr = &base[index];
    } else {
        addr = 0;
    }

    return addr->progress->road_forward.z;
}
/* fzgx:end car_get_road_forward_z */

/* fzgx:begin car_get_road_up_x */
// Return the indexed car's float field, or zero-base fallback when the car table is absent.

f32 car_get_road_up_x(u32 index) {
    CarBody *base;
    CarBody *addr;

    base = car_bodies;
    if (base != 0) {
        addr = &base[index];
    } else {
        addr = 0;
    }

    return addr->progress->road_up.x;
}
/* fzgx:end car_get_road_up_x */

/* fzgx:begin car_get_road_up_y */
f32 car_get_road_up_y(u32 index) {
    CarBody *base;
    CarBody *addr;

    base = car_bodies;
    if (base != 0) {
        addr = &base[index];
    } else {
        addr = 0;
    }

    return addr->progress->road_up.y;
}
/* fzgx:end car_get_road_up_y */

/* fzgx:begin car_get_road_up_z */
f32 car_get_road_up_z(u32 index) {
    CarBody *base;
    CarBody *addr;

    base = car_bodies;
    if (base != 0) {
        addr = &base[index];
    } else {
        addr = 0;
    }

    return addr->progress->road_up.z;
}
/* fzgx:end car_get_road_up_z */

/* fzgx:begin car_get_road_flat_width */
// Return the indexed car's float value.

f32 car_get_road_flat_width(u32 index) {
    CarBody *base;
    CarBody *addr;

    base = car_bodies;
    if (base != 0) {
        addr = &base[index];
    } else {
        addr = 0;
    }

    return addr->progress->road_flat_width;
}
/* fzgx:end car_get_road_flat_width */

/* fzgx:begin car_get_lap */
u32 car_get_lap(u32 index) {
    CarBody *base;
    CarBody *addr;

    base = car_bodies;
    if (base != 0) {
        addr = &base[index];
    } else {
        addr = 0;
    }

    return addr->progress->lap;
}
/* fzgx:end car_get_lap */

/* fzgx:begin car_get_branch_record_count */
u32 car_get_branch_record_count(u32 index) {
    CarBody *base;
    CarBody *addr;

    base = car_bodies;
    if (base != 0) {
        addr = &base[index];
    } else {
        addr = 0;
    }

    return addr->progress->branch_record_count;
}
/* fzgx:end car_get_branch_record_count */

/* fzgx:begin car_get_branch */
u32 car_get_branch(u32 index) {
    CarBody *base;
    CarBody *addr;

    base = car_bodies;
    if (base != 0) {
        addr = &base[index];
    } else {
        addr = 0;
    }

    return addr->progress->branch;
}
/* fzgx:end car_get_branch */

/* fzgx:begin car_get_sect */
// Return the value stored in the indexed car's nested state object.

u32 car_get_sect(u32 index) {
    CarBody *base;
    CarBody *addr;

    base = car_bodies;
    if (base != 0) {
        addr = &base[index];
    } else {
        addr = 0;
    }

    return *addr->progress->sects;
}
/* fzgx:end car_get_sect */

/* fzgx:begin car_get_sect_ratio */
f32 car_get_sect_ratio(u32 index) {
    CarBody *base;
    CarBody *car;

    base = car_bodies;
    if (base != 0) {
        car = &base[index];
    } else {
        car = 0;
    }

    return *car->progress->sect_ratios;
}
/* fzgx:end car_get_sect_ratio */

/* fzgx:begin car_get_followed_sect */
u32 car_get_followed_sect(u32 index) {
    CarBody *base;
    CarBody *car;

    // Return the requested car's value from its state block.
    base = car_bodies;
    if (base != 0) {
        car = &base[index];
    } else {
        car = 0;
    }

    return car->progress->followed_sects[0];
}
/* fzgx:end car_get_followed_sect */

/* fzgx:begin car_get_nearest_sect */
// Returns the selected car's value at offset 0xd8.

u32 car_get_nearest_sect(u32 index) {
    CarBody *base;
    CarBody *addr;

    base = car_bodies;
    if (base != 0) {
        addr = &base[index];
    } else {
        addr = 0;
    }

    return addr->progress->nearest_sects[0];
}
/* fzgx:end car_get_nearest_sect */

/* fzgx:begin car_get_race_distance */
// Return the selected car's float field, or the null object's field when unavailable.

f32 car_get_race_distance(u32 index) {
    CarBody *base;
    CarBody *addr;

    base = car_bodies;
    if (base != 0) {
        addr = &base[index];
    } else {
        addr = 0;
    }

    return addr->progress->race_distance;
}
/* fzgx:end car_get_race_distance */

/* fzgx:begin car_get_course_length */
f32 car_get_course_length(u32 index) {
    CarBody *base;
    CarBody *addr;

    base = car_bodies;
    if (base != 0) {
        addr = &base[index];
    } else {
        addr = 0;
    }

    return addr->progress->course_length;
}
/* fzgx:end car_get_course_length */

/* fzgx:begin car_get_lap_distance */
f32 car_get_lap_distance(u32 index) {
    CarBody *base;
    CarBody *addr;

    base = car_bodies;
    if (base != 0) {
        addr = &base[index];
    } else {
        addr = 0;
    }

    return addr->progress->lap_distance;
}
/* fzgx:end car_get_lap_distance */

/* fzgx:begin car_get_progress_rank */
// Returns the rank from the progress record of a car.

u8 car_get_progress_rank(u32 index) {
    CarBody *base;
    CarBody *addr;

    base = car_bodies;
    if (base != 0) {
        addr = &base[index];
    } else {
        addr = 0;
    }

    return addr->progress->rank;
}
/* fzgx:end car_get_progress_rank */

/* fzgx:begin car_get_unread_progress_byte */
u8 car_get_unread_progress_byte(u32 index) {
    CarBody *base;
    CarBody *addr;

    base = car_bodies;
    if (base != 0) {
        addr = &base[index];
    } else {
        addr = 0;
    }

    return addr->progress->uncalled_getter_byte;
}
/* fzgx:end car_get_unread_progress_byte */

/* fzgx:begin car_get_yaw_on_road */
u16 car_get_yaw_on_road(u32 index) {
    CarBody *base;
    CarBody *addr;

    base = car_bodies;
    if (base != 0) {
        addr = &base[index];
    } else {
        addr = 0;
    }

    return addr->progress->yaw_on_road;
}
/* fzgx:end car_get_yaw_on_road */

/* fzgx:begin car_get_rel_xpos */
f32 car_get_rel_xpos(u32 index) {
    CarBody *base;
    CarBody *addr;

    base = car_bodies;
    if (base != 0) {
        addr = &base[index];
    } else {
        addr = 0;
    }

    return addr->progress->rel_xpos;
}
/* fzgx:end car_get_rel_xpos */

/* fzgx:begin car_get_time_extension_gate_count */
u32 car_get_time_extension_gate_count(u32 index) {
    CarBody *base;
    CarProgress *p;

    base = car_bodies;
    if (base != 0) {
        p = base[index].progress;
    } else {
        p = 0;
    }
    return (p->lap << 2) + PPC_CNTLZW(p->gate_mask);
}
/* fzgx:end car_get_time_extension_gate_count */

/* fzgx:begin car_get_pitch_input */
f32 car_get_pitch_input(u32 index) {
    return car_bodies[index].pitch;
}
/* fzgx:end car_get_pitch_input */

/* fzgx:begin car_get_slide_input */
f32 car_get_slide_input(u32 index) {
    return car_bodies[index].slide;
}
/* fzgx:end car_get_slide_input */

/* fzgx:begin car_get_steer_input */
f32 car_get_steer_input(u32 index) {
    return car_bodies[index].steer;
}
/* fzgx:end car_get_steer_input */

/* fzgx:begin car_get_accel_input */
f32 car_get_accel_input(s32 index) {
    return car_bodies[index].accel;
}
/* fzgx:end car_get_accel_input */

/* fzgx:begin car_get_brake_input */
f32 car_get_brake_input(s32 index) {
    return car_bodies[index].brake;
}
/* fzgx:end car_get_brake_input */

/* fzgx:begin car_get_cpu_flags */
s32 car_get_cpu_flags(s32 index) {
    CarCpuDriverFlagsView *ref = car_bodies[index].cpu_driver;
    if (ref != NULL) {
        return ref->cpu_flags;
    }
    return -1;
}
/* fzgx:end car_get_cpu_flags */

/* fzgx:begin car_get_cpu_mode */
s32 car_get_cpu_mode(s32 index) {
    u8 *data;

    data = car_bodies[index].cpu_driver;
    if (data != 0) {
        return data[0x32];
    }
    return -1;
}
/* fzgx:end car_get_cpu_mode */

/* fzgx:begin car_get_first_body */
// Return the shared car-state object.

CarBody *car_get_first_body(void) {
    return car_bodies;
}
/* fzgx:end car_get_first_body */

/* fzgx:begin car_get_kind_ptr */
// Returns the address of the object's field at offset 0x6.

void *car_get_kind_ptr(void) {
    return &car_bodies->kind;
}
/* fzgx:end car_get_kind_ptr */

/* fzgx:begin car_get_pos_ptr */
// Return the address of the object's field at offset 0x7c.

void *car_get_pos_ptr(void) {
    return &car_bodies->pos;
}
/* fzgx:end car_get_pos_ptr */

/* fzgx:begin car_get_pos_y_ptr */
// Return the address of the vehicle's field at offset 0x80.

f32 *car_get_pos_y_ptr(void) {
    return &car_bodies->pos.y;
}
/* fzgx:end car_get_pos_y_ptr */

/* fzgx:begin car_get_pos_z_ptr */
f32 *car_get_pos_z_ptr(void) {
    return &car_bodies->pos.z;
}
/* fzgx:end car_get_pos_z_ptr */

/* fzgx:begin car_get_count_ptr */
s8 *car_get_count_ptr(void) {
    return &car_body_count;
}
/* fzgx:end car_get_count_ptr */

/* fzgx:begin car_get_unread_data_bytes_ptr */
u32 *car_get_unread_data_bytes_ptr(void) {
    return (void *)&car_unread_4_bytes;
}
/* fzgx:end car_get_unread_data_bytes_ptr */

/* fzgx:begin car_get_data_kind_ptr */
void *car_get_data_kind_ptr(void) {
    return &car_records->kind;
}
/* fzgx:end car_get_data_kind_ptr */

/* fzgx:begin car_get_tex_size_ptr */
// Returns the address of tex_size of the first car.

void *car_get_tex_size_ptr(void) {
    return &car_records->tex_size;
}
/* fzgx:end car_get_tex_size_ptr */

/* fzgx:begin car_get_tex_percent_ptr */
// Return the car object address adjusted to this function's field.

void *car_get_tex_percent_ptr(void) {
    return &car_records->tex_percent;
}
/* fzgx:end car_get_tex_percent_ptr */

/* fzgx:begin car_get_vtx_num_ptr */
void *car_get_vtx_num_ptr(void) {
    return &car_records->vtx_num;
}
/* fzgx:end car_get_vtx_num_ptr */

/* fzgx:begin car_get_vtx_percent_ptr */
void *car_get_vtx_percent_ptr(void) {
    return &car_records->vtx_percent;
}
/* fzgx:end car_get_vtx_percent_ptr */

/* fzgx:begin car_get_side_gap */
f32 car_get_side_gap(u32 a, s32 b) {
    f32 value;
    u32 total;
    u32 half;
    u32 span;
    u32 index;
    int swapped = 0;
    if (a == b) {
        return 0.0f;
    }
    if (a > b) {
        u32 swap_index = a;
        a = b;
        b = swap_index;
        swapped = 1;
    }
    total = a * 30;
    half = (a * (a + 1)) >> 1;
    span = b - a;
    index = (total - half) + (span - 1);
    value = car_side_gaps[index];
    if (!swapped) {
        return value;
    }
    if (0.0 == value) {
        return value;
    }
    value *= -1.0;
    return value;
}
/* fzgx:end car_get_side_gap */

/* fzgx:begin car_get_course_gap */
f32 car_get_course_gap(u32 a, s32 b) {
    f32 value;
    u32 total;
    u32 half;
    u32 span;
    u32 index;
    int swapped = 0;
    if (a == b) {
        return 0.0f;
    }
    if (a > b) {
        u32 swap_index = a;
        a = b;
        b = swap_index;
        swapped = 1;
    }
    total = a * 30;
    half = (a * (a + 1)) >> 1;
    span = b - a;
    index = (total - half) + (span - 1);
    value = car_course_gaps[index];
    if (!swapped) {
        return value;
    }
    if (0.0 == value) {
        return value;
    }
    value *= -1.0;
    return value;
}
/* fzgx:end car_get_course_gap */

/* fzgx:begin car_print_tex_list */
void car_print_tex_list(EntryTable *table) {
    u32 offset;
    s8 index;

    offset = 0;
    index = 0;
    while (index < table->count) {
        CarTexEntry *entry = (CarTexEntry *)(table->data + offset);
        debug_text_printf("%2d:%3uX%3u %u\n", index, entry->width,
                   entry->height, entry->data_offset);
        offset += 0x10;
        index++;
    }
}
/* fzgx:end car_print_tex_list */

/* fzgx:begin car_draw_model_tex_info */
void car_draw_model_tex_info(CarDbgObj *obj, s8 tex_index, s16 x, s16 y, u32 value, f32 scale) {
    CarDbgEntry *entries;
    CarDbgEntry *e;
    s8 i;
    f32 cx;
    f32 cy;
    f32 t;
    CarDbgRect rect;
    u32 image_ptr;
    u16 width;
    u16 height;
    u32 tex_format;
    u32 wrap_s;
    u32 wrap_t;
    u8 has_mipmap;

    entries = obj->entries;
    cx = (x - 320.0f) / 320.0f;
    cy = (y - 240.0f) / 240.0f;

    rect.flag = (pad_any_buttons.held.buttons >> 11) & 1;
    mem_util_set((void *)&rect, 0, sizeof(rect));
    mem_util_copy(&rect.value, &value, 4);
    tex_index = (tex_index < obj->count - 1) ? tex_index : obj->count - 1;
    debug_text_set_pos(x, y);
    if (obj != NULL && entries != NULL) {
        debug_text_printf("%2d/%2d\n", tex_index + 1, obj->count);
    }
    e = entries;
    for (i = 0; i < obj->count; e++, i++) {
        if (i != tex_index) {
            continue;
        }
        if (e != NULL) {
            debug_text_printf("texno[%2d]\n", e->id);
        }
        if (e == NULL || e->data == NULL) {
            debug_text_printf("NULL\n");
        } else if (e->flags & 0x200000) {
            debug_text_printf("CmnTex\n");
        } else {
            GXGetTexObjAll(e->data, &image_ptr, &width, &height, &tex_format, &wrap_s, &wrap_t, &has_mipmap);
            rect.x0 = cx;
            rect.y0 = cy;
            t = scale * ((f32)width / height);
            rect.x1 = cx + ((t < scale) ? t : scale);
            t = scale * ((f32)height / width);
            rect.y1 = cy + ((t < scale) ? t : scale);
            rect.z = -1.0f;
            debug_text_printf("%3dX%3d\n", width, height);
            render_draw_texture_preview(e->data, &rect);
        }
    }
}
/* fzgx:end car_draw_model_tex_info */

/* fzgx:begin render_view_init */
void render_view_init(RenderView *view, u16 width, u16 height) {
    u16 h = height;
    u32 w = width;

    view->left = 0.0f;
    view->top = 0.0f;
    view->width = w;
    view->height = h;
    view->near_z = 0.0f;
    view->far_z = 1.0f;
    view->scissor_left = 0.0f;
    view->scissor_top = 0.0f;
    view->scissor_width = w;
    view->scissor_height = h;
    view->copy_left = 0;
    view->copy_top = 0;
    view->copy_width = width;
    view->copy_height = height;
    if (sel_half_size_views[0] != 0) {
        view->format = 5;
    } else {
        view->format = 6;
    }
    view->clear = 1;
    if (sel_half_size_views[0] != 0) {
        view->mipmap = 1;
    } else {
        view->mipmap = 0;
    }
    w = view->mipmap;
    if ((w) != 0) {
        view->texture_width = view->copy_width >> 1;
        view->texture_height = view->copy_height >> 1;
    } else {
        view->texture_width = view->copy_width;
        view->texture_height = view->copy_height;
    }
    view->z_compare = 1;
    view->z_function = 7;
    view->z_update = 0;
    view->fov_y = 55.0f;
    view->aspect = (0.9333333373069763f * width) / height;
    view->near_plane = 0.10000000149011612f;
    view->far_plane = 90000.0f;
    view->draw_ordered = 1;
    mem_util_set((void *)view->fill_color, 0, 4);
    view->fill = 1;
}
/* fzgx:end render_view_init */

/* fzgx:begin render_view_alloc_image */
void render_view_alloc_image(RenderView *view) {
    if (view->copy_width == 0 && view->copy_height == 0) {
        view->image = NULL;
    } else {
        if (view->copy_width % 2 != 0 || view->copy_height % 2 != 0) {
            view->copy_width = 0x280;
            view->copy_height = 0x1e0;
        }
        view->image = alloc_zeroed_from_heap(
            __OSCurrHeap,
            (u32)(GXGetTexBufferSize(view->copy_width, view->copy_height, view->format, 0, 0)),
            (const char *)&car_str_file,
            (u32)VERSION_SELECT(0x1bfc, 0x1bfc, 0x1bf8));
    }
}
/* fzgx:end render_view_alloc_image */

/* fzgx:begin render_view_free_image */
void render_view_free_image(RenderView *view) {
    av_frame_wait_draw_done();
    av_frame_show_buffer();
    if (view->image != NULL) {
        alloc_free_to_heap(__OSCurrHeap, view->image, (const char *)(car_str_file), VERSION_SELECT(0x1c04, 0x1c04, 0x1c00));
        view->image = NULL;
    }
}
/* fzgx:end render_view_free_image */

/* fzgx:begin render_view_draw_to_image */
/* Unknown retail objects: .data 20950..20993, debug format strings no retail function reads (after car_draw_model_tex_info's literals) */
static char car_str_fmt_usage_line[24] = "%2d %7s %0x (%2.1f%)\n";
static char car_str_dashes[24] = "----------------------\n";
static char car_str_fmt_usage_total[20] = "Total %0x (%2.1f%)";

void render_view_draw_to_image(RenderView *view, RenderViewCallback callback, void *context) {
    render_view_draw_common(view, callback, context, 1);
}
/* fzgx:end render_view_draw_to_image */

/* fzgx:begin render_view_draw */
void render_view_draw(RenderView *view, RenderViewCallback callback, void *context) {
    render_view_draw_common(view, callback, context, 0);
}
/* fzgx:end render_view_draw */

/* fzgx:begin render_view_draw_common */
/* rodata tables shared by the functions of this unit and the next ones */
const u32 car_kind_flags[41] = {0x60000000, 0x60000000, 0xC0000000, 0x60000000, 0xC0000000, 0xC0000000, 0xC0000000, 0x60000000, 0x60000000, 0x60000000, 0x60000000, 0x60000000, 0x60000000, 0x60000000, 0x60000000, 0x60000000, 0x60000000, 0x60000000, 0x60000000, 0x60000000, 0x60000000, 0x60000000, 0x60000000, 0x60000000, 0x60000000, 0x60000000, 0x60000000, 0x60000000, 0x60000000, 0x60000000, 0x00000000, 0x10000000, 0x10000000, 0x10000000, 0x10000000, 0x10000000, 0x10000000, 0x10000000, 0x10000000, 0x10000000, 0x10000000};  /* fzgx-allow: A1 bit masks, not addresses */
static const u16 car_costs[42] = {0x000A, 0x0008, 0x0063, 0x0007, 0x0063, 0x0063, 0x0063, 0x0008, 0x0007, 0x000C, 0x0008, 0x000A, 0x0008, 0x0008, 0x0008, 0x000A, 0x0007, 0x000A, 0x0007, 0x000C, 0x000C, 0x000C, 0x000A, 0x0007, 0x000A, 0x0008, 0x000A, 0x000A, 0x0007, 0x000A, 0x0014, 0x0014, 0x0014, 0x0014, 0x0014, 0x0014, 0x0014, 0x0014, 0x0014, 0x0014, 0x0014, 0x0000};
s32 render_view_draw_common(RenderView *view, RenderViewCallback callback, void *context, s32 enable) {
    f32 saved_viewport[6];
    u32 scissor_left;
    u32 scissor_top;
    u32 scissor_width;
    u32 scissor_height;
    u8 saved_projection[0x1c];
    u8 saved_mtx_b[52];
    u8 projection_mtx[64];
    s32 result;

    mathutil_mtx_copy(av_system_mathutil_data->mtxB, saved_mtx_b);
    GXGetViewportv( saved_viewport);
    GXGetScissor( &scissor_left, &scissor_top, &scissor_width, &scissor_height);
    GXGetProjectionv( (f32*)(saved_projection));
    frustum_save();
    C_MTXPerspective( (f32 *)(projection_mtx), view->fov_y, view->aspect, view->near_plane, view->far_plane);
    gx_cache_set_projection(projection_mtx, 0);
    GXSetViewport(view->left, view->top, view->width, view->height, view->near_z, view->far_z);
    gx_cache_set_scissor((u32)view->scissor_left, (u32)view->scissor_top,
                (u32)view->scissor_width, (u32)view->scissor_height);
    mathutil_mtxA_from_identity();
    gx_cache_set_z_mode(view->z_compare, view->z_function, view->z_update);
    if (view->fill != 0)
        render_fill_view(&view->fill_color);
    result = callback(context);
    if (view->draw_ordered != 0)
        DrawOrdSys();
    if (enable != 0) {
        gx_cache_set_tex_copy_src(view->copy_left, view->copy_top, view->copy_width, view->copy_height);
        gx_cache_set_tex_copy_dst(view->texture_width, view->texture_height, view->format, view->mipmap);
        GXCopyTex(view->image, view->clear);
        GXInvalidateTexAll();
    }
    gx_cache_set_z_mode(1, 3, 0);
    frustum_restore();
    mathutil_mtx_copy(saved_mtx_b, av_system_mathutil_data->mtxB);
    GXSetViewport(saved_viewport[0], saved_viewport[1], saved_viewport[2], saved_viewport[3],
                saved_viewport[4], saved_viewport[5]);
    gx_cache_set_scissor(scissor_left, scissor_top, scissor_width, scissor_height);
    gxutil_set_projectionv(saved_projection);
    return result;
}
/* fzgx:end render_view_draw_common */

/* fzgx:begin render_view_draw_as_sprite */
u32 render_view_draw_as_sprite(RenderView *view, const FontDrawPacket *packet, RenderViewCallback callback, void *arg) {
    u32 scissor_height;
    u32 scissor_width;
    u32 scissor_top;
    u32 scissor_left;
    u8 saved_projection[0x1c];
    f32 saved_viewport[6];
    u8 projection_mtx[0x40];
    u8 saved_mtx_b[0x30];
    u32 result;

    mathutil_mtx_copy(av_system_mathutil_data->mtxB, saved_mtx_b);
    GXGetViewportv(saved_viewport);
    GXGetScissor( &scissor_left, &scissor_top, &scissor_width, &scissor_height);
    GXGetProjectionv((f32 *)saved_projection);
    frustum_save();
    C_MTXPerspective( (f32 *)(projection_mtx), view->fov_y, view->aspect, view->near_plane, view->far_plane);
    gx_cache_set_projection(projection_mtx, 0);
    GXSetViewport(view->left, view->top, view->width, view->height, view->near_z, view->far_z);
    gx_cache_set_scissor((u32)view->scissor_left, (u32)view->scissor_top,
                (u32)view->scissor_width, (u32)view->scissor_height);
    mathutil_mtxA_from_identity();
    gx_cache_set_z_mode(view->z_compare, view->z_function, view->z_update);
    if (view->fill != 0) {
        render_fill_view(&view->fill_color);
    }
    result = callback(arg);
    if (view->draw_ordered != 0) {
        DrawOrdSys();
    }
    gx_cache_set_tex_copy_src(view->copy_left, view->copy_top, view->copy_width, view->copy_height);
    gx_cache_set_tex_copy_dst(view->texture_width, view->texture_height, view->format, view->mipmap);
    GXCopyTex(view->image, view->clear);
    GXInvalidateTexAll();
    gx_cache_set_z_mode(1, 3, 0);
    frustum_restore();
    mathutil_mtx_copy(saved_mtx_b, av_system_mathutil_data->mtxB);
    GXSetViewport(saved_viewport[0], saved_viewport[1], saved_viewport[2], saved_viewport[3], saved_viewport[4], saved_viewport[5]);
    gx_cache_set_scissor(scissor_left, scissor_top, scissor_width, scissor_height);
    gxutil_set_projectionv(saved_projection);
    sprite_add_pixels(packet, view->format, view->texture_width, view->texture_height, view->image);
    return result;
}
/* fzgx:end render_view_draw_as_sprite */

/* fzgx:begin car_get_kind_flags */
u32 car_get_kind_flags(s16 index) {
    Table table;

    table = *(Table *)car_kind_flags;
    return table.data[index];
}
/* fzgx:end car_get_kind_flags */

/* fzgx:begin car_get_cost */
s16 car_get_cost(s16 index) {
    CarCostTable table = *(CarCostTable *)car_costs;
    return table.values[index];
}
/* fzgx:end car_get_cost */

/* fzgx:begin car_is_owned */
// Returns whether the player owns this car or everybody has it from the start.

u32 car_is_owned(s16 car_type) {
    FnTable table;
    u32 valid;

    valid = 1;
    if (!game_progress_is_car_owned(car_type)) {
        table = *(const FnTable *)car_kind_flags;
        if ((table.entries[car_type] & ~0x7fffffff) == 0) {
            valid = 0;
        }
    }
    return valid != 0;
}
/* fzgx:end car_is_owned */

/* fzgx:begin car_is_available_as_rival */
u32 car_is_available_as_rival(s16 index) {
    Table164 table;
    s32 result;

    result = 1;
    if (game_progress_is_car_owned(index) == 0) {
        table = *(const Table164 *)car_kind_flags;
        if ((table.w[index] & 0x40000000) == 0) {
            result = 0;
        }
    }
    return result != 0;
}
/* fzgx:end car_is_available_as_rival */

/* fzgx:begin car_count_available_as_rival */
s16 car_count_available_as_rival(void) {
    int enabled;
    u32 *value;
    s16 index;
    s16 count;
    CarKindFlagTable data;

    count = 0;
    index = 0;
    value = data.values;
    while (index < 41) {
        enabled = 1;
        if (game_progress_is_car_owned(index) == 0) {
            data = *(CarKindFlagTable *)car_kind_flags;
            if ((*value & 0x40000000) == 0) {
                enabled = 0;
            }
        }
        if (enabled != 0) {
            count = (count + 1);
        }
        value++;
        index++;
    }
    return count;
}
/* fzgx:end car_count_available_as_rival */

/* fzgx:begin car_set_cpu_control */
void car_set_cpu_control(CarBody *car) {
    u32 value;
    uintptr_t obj;

    // Allocates the state of the CPU driver; without memory the car stays under player control.
    value = car->flags;
    car->flags = value | 0x04000000;
    obj = ((intptr_t)alloc_from_heap(__OSCurrHeap, (s32)0x88, (const char *)car_str_file, (s32)VERSION_SELECT(0x1CB0, 0x1CB0, 0x1CAC)));
    car->cpu_driver = (void *)obj;
    obj = (uintptr_t)car->cpu_driver;
    if (obj == 0) {
        value = car->flags;
        car->flags = value & 0xFBFFFFFF;
    } else {
        ((CarUnk484 *)obj)->heap = __OSCurrHeap;
        car->cpu_takeover = 1;
        enemy_ctrl_reset_ai_wrapper((void *)car);
        event_set_create_mask(1);
        obj = (u32)event_set(car_str_enemy_control_main, EnemyControlMain, car, 3);
        car_port_ai_events[(s8)car->port] = (s32)obj;
        event_clear_create_mask();
        car_port_cpu_car_indexes[(s8)car->port] = car->index;
        car->port = -1;
    }
}
/* fzgx:end car_set_cpu_control */

/* fzgx:begin car_set_all_cpu_control */
void car_set_all_cpu_control(void) {
    u32 i;
    CarBody *car;

    car = car_bodies;
    for (i = 0; i < car_body_count; i++, car++) {
        if (car->flags & 0x04000000) {
            continue;
        }
        car->flags |= 0x04000000;
        car->cpu_driver = alloc_from_heap(__OSCurrHeap, 0x88, (const char *)car_str_file, VERSION_SELECT(0x1cb0, 0x1cb0, 0x1cac));
        if (car->cpu_driver == 0) {
            car->flags &= ~0x04000000;
            continue;
        }
        ((CarUnk484 *)car->cpu_driver)->heap = __OSCurrHeap;
        car->cpu_takeover = 1;
        enemy_ctrl_reset_ai_wrapper(car);
        event_set_create_mask(1);
        car_port_ai_events[car->port] = (u32)event_set(car_str_enemy_control_main, EnemyControlMain, car, 3);
        event_clear_create_mask();
        car_port_cpu_car_indexes[car->port] = car->index;
        car->port = -1;
    }
}
/* fzgx:end car_set_all_cpu_control */

/* fzgx:begin car_restore_all_player_control */
void car_restore_all_player_control(void) {
    u8 *pending;
    s32 *handles;
    u32 i;
    CarBody *object;
    u32 flags;
    OSHeapHandle heap;

    pending = car_port_cpu_car_indexes;
    handles = (s32 *)car_port_ai_events;
    for (i = 0; i < 4; i++, pending++, handles++) {
        if (*pending != 0xff) {
            object = &car_bodies[*pending];
            flags = object->flags;
            flags &= 0xfbffffff;
            object->flags = flags;
            object->port = i;
            if (object->cpu_driver != 0) {
                heap = OSSetCurrentHeap(((CarUnk484 *)object->cpu_driver)->heap);
                alloc_free_to_heap(__OSCurrHeap, object->cpu_driver, (const char *)car_str_file, VERSION_SELECT(0x1ced, 0x1ced, 0x1ce9));
                object->cpu_driver = 0;
                OSSetCurrentHeap(heap);
            }
            if (*handles != -1) {
                event_remove(*handles);
            }
            *pending = 0xff;
        }
    }
}
/* fzgx:end car_restore_all_player_control */

/* fzgx:begin car_is_debug_enabled */
s32 car_is_debug_enabled(void) {
    return car_debug_enabled;
}
/* fzgx:end car_is_debug_enabled */

/* fzgx:begin car_set_debug_enabled */
void car_set_debug_enabled(u8 value) {
    car_debug_enabled = value;
}
/* fzgx:end car_set_debug_enabled */

/* fzgx:begin car_measure_lod_draw_times */
void car_measure_lod_draw_times(void) {
    s16 *row;
    RaceState setup;
    s32 i;
    Car *car;
    s32 lod;
    s8 got;
    s8 count;
    s16 level;

    game_get_race_state(&setup);
    mem_util_set(car_lod_draw_times, 0, sizeof(car_lod_draw_times));
    car_fade_disabled = 1;
    row = (s16 *)car_lod_draw_times[0];
    for (i = 0; i < setup.racer_count; i++) {
        for (lod = 0; lod < 5; lod++) {
            car = car_get_data(i);
            mathutil_mtxA_from_mtxB();
            mathutil_mtxA_invert();
            mathutil_mtxA_translate_xyz(0.0f, 0.0f, -10.0f);
            mathutil_mtxA_to_mtx(car->body->mtx);
            got = car_find_loaded_lod(car, 1, lod, &count);
            if (got == -1) {
                break;
            }
            /* REVIEW NOTE: inferred. Retail keeps the helper's s8 result (r26) and its widened copy (r22) across the
             * three timing calls, and widens the result again for the loop counter after them. So the level that is
             * stored and used as the row index is one variable, and the counter is set from the result afterwards.
             * The level is s16 like Car.lod and like `state` in SetAllCarLOD, which indexes the same table; with an
             * s32 level MWCC takes the counter from it and the result dies before the calls (62 lines). */
            level = got;
            car->lod = level;
            timer_slot_start(0);
            CarDisp((void *)car);
            row[level] = timer_slot_elapsed_us(0);
            lod = got;
        }
        row += 5;
    }
    car_fade_disabled = 0;
}
/* fzgx:end car_measure_lod_draw_times */

/* fzgx:begin SetAllCarLOD */
void SetAllCarLOD(void) {
s32 i;
u32 limit;
Car *car;
s16 course_or_lod;
RaceState info;
u32 total;
game_get_race_state( &info);
total = 0;
switch (camera_get_view_count()) {
case 1:
course_or_lod = stage_get_course_id();
if (course_or_lod == 40) {
limit = 2100;
} else if (course_or_lod == 25) {
limit = 1300;
} else {
limit = 1600;
}
break;
case 2:
limit = 1600;
break;
case 3:
limit = 600;
break;
case 4:
default:
limit = 600;
break;
}
if ((info.flags & 0x4000) && (game_get_submode() == 40 || game_get_countdown_timer() > 0)) {
car_skip_draw_screen_size = 8.0f;
} else {
car_skip_draw_screen_size = 5.0f;
}
for (i = 0; i < info.racer_count; i++) {
car = car_get_data(i);
car->lod = car_select_lod((void *)car);
course_or_lod = car->lod;
if (course_or_lod != 5 && car_bodies[i].wreck_frames >= 0xf0) {
car->lod = 3;
total += 50;
} else if (course_or_lod != 5) {
total += car_lod_draw_times[i][course_or_lod];
}
}
if (total > limit || car_has_emb_projection) {
for (i = 0; i < info.racer_count; i++) {
car = car_get_data(i);
if (car_can_skip_draw[i]) {
total -= car_lod_draw_times[i][car->lod];
car->lod = 5;
}
}
if (total > limit) {
for (i = 0; i < info.racer_count; i++) {
car = car_get_data(i);
if (car->lod > 0 && car->lod < 3) {
car_coarsen_lod((void *)car, (void *)&total, i);
}
}
if (total > limit) {
for (i = 0; i < info.racer_count; i++) {
car = car_get_data(i);
if (car->lod == 0) {
car_coarsen_lod((void *)car, (void *)&total, i);
}
}
}
}
}
}
/* fzgx:end SetAllCarLOD */

/* fzgx:begin car_coarsen_lod */
void car_coarsen_lod(Car *car, s32 *value, s32 row) {
    s8 cur = car->lod;
    s32 slot;
    s8 count;

    car->lod = car_find_loaded_lod(car, 1, cur + 1, &count);

    slot = car->lod;
    if (slot == -1) {
        car->lod = 5;
        *value -= car_lod_draw_times[row][cur];
    } else {
        *value = *value - car_lod_draw_times[row][cur] + car_lod_draw_times[row][slot];
    }
}
/* fzgx:end car_coarsen_lod */

/* fzgx:begin car_load_story_model */
void car_load_story_model(void) {
    if (car_story_models.texture == NULL) {
        car_story_models.texture = archive_load_tpl((u8 *)"init/storymdl.tpl");
        car_story_models.list = (CarList *)archive_load_gma("init/storymdl.gma", car_story_models.texture);
    }
}
/* fzgx:end car_load_story_model */

/* fzgx:begin car_free_story_model */
// Frees the texture list and the model of the story car.

void car_free_story_model(void) {
    if (car_story_models.texture != NULL) {
        av_load_free_texture_list(car_story_models.texture);
        av_load_free_model_archive(car_story_models.list);
        car_story_models.texture = NULL;
        car_story_models.list = 0;
    }
}
/* fzgx:end car_free_story_model */

/* fzgx:begin car_draw_story_model */
void car_draw_story_model(void *mtx) {
    Vec3 v = {0.0f, 1.5f, 1.0f};
    f32 s;

    if (car_story_models.texture != NULL) {
        mathutil_mtxA_from_mtxB_mult_right(mtx);
        s = 0.5215686559677124f;
        psvec_scale(&v.x, s, &v.x);
        mathutil_mtxA_translate(&v);
        mathutil_mtxA_push();
        {
            s16 i;
            for (i = 0; i < car_story_models.list->count; i++) {
                mathutil_mtxA_peek();
                if (i) {
                    u32 *q = &game_frame_count;
                    mathutil_mtxA_rotate_y((182.04444885253906f * (*q % 360)));
                }
                gxutil_load_pos_nrm_mtxA();
                objput_draw_model(car_story_models.list->items[i].ptr);
            }
        }
        mathutil_mtx_stack_drop();
    }
}
/* fzgx:end car_draw_story_model */

/* fzgx:begin car_override_color_callback */
void car_override_color_callback(CarColorCallbackObj *obj) {
    u32 value;
    s8 color[4];

    if (car_override_color_car != 0) {
        value = car_override_color_car->override_color;
        if (value != 0xffffffff) {
            if (obj->state->code == (u8)value) {
                u32 red = value >> 24;
                u32 green = (value >> 16) & 0xff;
                u32 blue = (value >> 8) & 0xff;

                color[0] = red;
                color[1] = green;
                color[2] = blue;
                ((u8 *)color)[3] = 0xff;
                mem_util_copy((u8 *)obj->state + 8, color, 4);
                mem_util_copy((u8 *)obj->state + 4, color, 4);
            }
        }
    }
}
/* fzgx:end car_override_color_callback */

/* fzgx:begin car_set_override_color */
void car_set_override_color(Car *obj, u32 value) {
    obj->override_color = value;
}
#undef CLAMP
/* fzgx:end car_set_override_color */

/* fzgx:begin car_begin_color_override */
void car_begin_color_override(uintptr_t value) {
    car_override_color_car = (Car *)value;
    av_material_set_callback((void (*)(void))car_override_color_callback);
}
/* fzgx:end car_begin_color_override */

/* fzgx:begin car_end_color_override */
void car_end_color_override(void) {
    av_material_set_callback(0);
}
/* fzgx:end car_end_color_override */
