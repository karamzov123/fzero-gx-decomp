/* Built with -fp_contract off (TU-wide build setting, MWCC's default; SMB1's game code from the same engine builds this way).
 * Retail fuses only the sums of squares, dot products and cross products of the math library's inline-asm kernels. */
#include "dolphin/gx/GXStruct.h"
#include "game/machine_parameters.h"
#include "version.h"
#include "dolphin/gx/GXFunc.h"
#include "dol/gxutil.h"
#include "dol/mathutil.h"
#include "dol/mem_util.h"
#include "dolphin/os/OSError.h"
#include "types.h"
#include "game/main_rel/car_types.h"
#include "ppc_intrinsics.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/background_curve.h"
#include "dolphin/types.h"
#include "dolphin/hw_regs.h"
#include "game/flag_bit.h"
#include "psvec.h"
#include "psvec_sub_vec3.h"
#include "mathutil.h"
#include "mathutil_vec_cross_prod.h"
#include "mathutil_mtxA_get_translate_vec.h"
#include "mathutil_mtxA_translate_col.h"
#include "mathutil_dot_3.h"
#include "mathutil_mtxA_translate_y.h"
#include "mathutil_vec_dot_prod.h"
#include "psvec_set_xyz.h"
#include "mathutil_vec_distance_sq.h"
#include "mathutil_mtxA_set_translate.h"
#include "fpscr_floorf.h"
#include "rel/main_rel/camera.h"
#include "rel/main_rel/car_test.h"

/* stcoli_unload */
typedef struct Node {
    u32 flags;
    u8 pad_4[0x8];
    s32 count;
    struct Node *children;
    u8 pad_14[0x50 - 0x14];
} Node;

typedef struct StcoliNode StcoliNode;

struct StcoliNode {
    u32 flags;
    u8 pad[8];
    s32 count;
    StcoliNode *items;
    u8 rest[0x3c];
};

typedef struct StcoliVec {
    u32 x;
    u32 y;
    u32 z;
} StcoliVec;


/* stcoli_unload */
typedef struct {
    s32 scale_x_key_count, scale_y_key_count, scale_z_key_count, rot_x_key_count, rot_y_key_count, rot_z_key_count, pos_x_key_count, pos_y_key_count, pos_z_key_count; /* key counts of the curves at scale_x_keys to pos_z_keys */
    BackgroundCurveKey *scale_x_keys, *scale_y_keys, *scale_z_keys, *rot_x_keys, *rot_y_keys, *rot_z_keys, *pos_x_keys, *pos_y_keys, *pos_z_keys;
} Cfg;

typedef struct {
    u8 pad_0[0x4];
    Cfg *curves;
    u8 pad_8[0xc];
    f32 fx;
    f32 fy;
    f32 fz;
    f32 rxv;
    f32 ryv;
    f32 rzv;
    f32 pos_x;
    f32 pos_y;
    f32 pos_z;
} Entity;

/* stcoli_unload */
typedef struct {
    s32 scale_x_key_count;
    s32 scale_y_key_count;
    s32 scale_z_key_count;
    s32 rot_x_key_count;
    s32 rot_y_key_count;
    s32 rot_z_key_count;
    s32 pos_x_key_count;
    s32 pos_y_key_count;
    s32 pos_z_key_count;
    BackgroundCurveKey *scale_x_keys;
    BackgroundCurveKey *scale_y_keys;
    BackgroundCurveKey *scale_z_keys;
    BackgroundCurveKey *rot_x_keys;
    BackgroundCurveKey *rot_y_keys;
    BackgroundCurveKey *rot_z_keys;
    BackgroundCurveKey *pos_x_keys;
    BackgroundCurveKey *pos_y_keys;
    BackgroundCurveKey *pos_z_keys;
} NodeCurves;

typedef struct {
    u32 flags;
    NodeCurves *curves;
    u32 unused_before_child_count;
    u32 child_count;
    u32 children;
    u32 scale_x;
    f32 scale_y;
} Src;

typedef struct {
    u32 flags;
    NodeCurves *cfg;
    u32 unused_before_child_count;
    s32 child_count;
    Src *children;
    u32 scale_x;
    f32 scale_y;
    f32 scale_z;
    f32 rot_x;
    f32 rot_y;
    f32 rot_z;
    f32 pos_x;
} Motion;

/* stcoli_unload */
typedef struct {
    f32 d;
    Vec3 n;
    Vec3 verts[1];
} ColiSweepPoly;

typedef struct {
    u8 pad_0[0x4];
    Vec3 normal;
    Vec3 verts[1];
} ColiTouchPoly;

/* coli_sweep_road */
struct ColiSweepNode {
    u32 flags;
    u8 pad_4[0x8];
    s32 count;
    struct ColiSweepNode *entries;
    u8 pad_14[0x38];
    s32 branch;
};

struct ColiSweepScale { u32 x, y, z; };

struct ColiTestNode {
    u32 flags;
    u8 pad_4[0x8];
    s32 count;
    struct ColiTestNode *entries;
    u8 pad_14[0x38];
    s32 branch;
};

struct ColiNodeScale {
    u32 x;
    u32 y;
    u32 z;
};


struct RoadWallNode {
    u32 flags;
    u8 pad_4[0x38];
    f32 right_height;
    f32 left_height;
};


/* coli_test_flat_road */
typedef struct {
    u8 pad_0[0x30];
    f32 width;
} SegSub;

typedef struct {
    u32 flags;
    u8 pad_4[0x4];
    SegSub *wall_frame;
    u8 pad_C[0x30];
    f32 right_height;
    f32 left_height;
} Seg;

typedef struct {
    u8 pad_0[0x40];
    f32 left_height;
} RoadsideSlopeNode;


/* coli_test_surface_strip */
typedef struct {
u32 flags;
u8 *curves;
} StcoliEntity;

typedef struct {
    u8 pad_0[0x1C];
    s32 pos_y_key_count;
    u8 pad_20[0x20];
    BackgroundCurveKey *pos_y_keys;
} SegChild;

typedef struct {
    u32 flags;
    SegChild *curves;
    u8 pad_8[0x28];
    f32 pos_y;
    u8 pad_34[0x8];
    f32 right_height;
    f32 left_height;
} ModulatedRoadNode;

typedef struct {
    u8 pad_0[0x1C];
    s32 pos_y_key_count;
    u8 pad_20[0x20];
    BackgroundCurveKey *pos_y_keys;
} TiltedWallCurves;

typedef struct {
    u32 flags;
    TiltedWallCurves *curves;
    u8 pad_8[0x28];
    f32 pos_y;
} TiltedWallNode;

/* coli_test_cylinder_road */
typedef struct {
    u32 flags;
} Segment;

/* coli_test_open_cylinder_road */
typedef struct {
    u8 pad_0[0x4];
    s32 scale_y_key_count;
    u8 pad_8[0x20];
    BackgroundCurveKey *scale_y_keys;
} SegCfg;

typedef struct {
    u8 pad_0[0x4];
    SegCfg *curves;
    u8 pad_8[0x10];
    f32 scale_y;
} SegSrc;

typedef struct {
    u32 flags;
    u8 pad_4[0x8];
    s32 count;
    SegSrc *children;
} OpenCylinderNode;


/* coli_calc_point_lineseg_distance */
struct LinesegPoint { u8 pad_0[8]; f32 z; };

struct LinesegStart { u32 x; u32 y; u32 z; };

struct LinesegEnd { u8 pad_0[8]; f32 z; };

struct LinesegClosest { u32 x; u32 y; u32 z; };

/* coli_calc_lineseg_lineseg_distance_sq */
typedef struct RoadWidthFrame {
    unsigned char pad00[0x30];
    f32 scale_x;
    f32 scale_y;
    unsigned char pad38[4];
    f32 capsule_flat_width;
    unsigned char pad40[0x28];
    f32 road_flat_width;
    f32 hcylin;
    unsigned char pad70[0xc];
    u32 m_search;
} RoadWidthFrame;

typedef struct {
    u8 pad_0[0x3C];
    f32 capsule_flat_width;
    f32 capsule_diameter;
    u8 pad_44[0x24];
    f32 road_flat_width;
    f32 hcylin;
    Vec3 pos;
    u32 m_search;
} RoadMtxFrame;


struct RoadPointFrame {
    u8 pad_0[0x30];
    f32 scale_x;
    f32 scale_y;
    u8 pad_38[4];
    f32 capsule_flat_width;
    u8 pad_40[0x28];
    f32 road_flat_width;
    f32 hcylin;
    u8 pad_70[0xC];
    u32 m_search;
};

/* coli_draw_no_road */
typedef struct RoadDrawFrame {
    u32 flags;
    unsigned char pad04[0x38];
    f32 right_height;
    f32 left_height;
} RoadDrawFrame;

typedef struct {
    u8 pad_0[0x4];
    s32 scale_y_key_count;
    u8 pad_8[0x20];
    BackgroundCurveKey *scale_y_keys;
} StcoliCurveSrc;

typedef struct {
    u8 pad_0[0x4];
    StcoliCurveSrc *curves;
    u8 pad_8[0x10];
    f32 scale_y;
} StcoliChildNode;

typedef struct {
    u8 pad_0[0xc];
    s32 count;
    StcoliChildNode *children;
} StcoliDrawEntity;

typedef struct {
    u8 pad_0[0x4];
    s32 scale_y_key_count;
    u8 pad_8[0x10];
    s32 pos_x_key_count;
    u8 pad_1C[0xC];
    BackgroundCurveKey *scale_y_keys;
    u8 pad_2C[0x10];
    BackgroundCurveKey *pos_x_keys;
} CapsuleDrawCurves;

typedef struct {
    u8 pad_0[0x4];
    CapsuleDrawCurves *curves;
    u8 pad_8[0x10];
    f32 scale_y;
    u8 pad_1C[0x10];
    f32 pos_x;
} CapsuleDrawNode;

extern s16 stage_get_course_id(void);
extern u32 background_get_view_count_mask(void);
extern void mathutil_mtxA_rigid_inv_tf_vec(void *, Vec3 *);
extern CourseCellState *stcoli_cell_states;
extern f32 main_float_max;
extern f32 mathutil_rsqrt(f32);
#ifdef __MWERKS__
extern f32 mathutil_sin(s16);
#else
extern f32 mathutil_sin(s32);
#endif
extern void mathutil_sin_cos_split(s32, f32 *, f32 *);
extern s32 mathutil_atan2(f32, f32);
extern s16 mathutil_atan(f32);
extern void mathutil_vec_lerp(void *, const void *, void *, f32);
extern void mathutil_vec_set_len(void *, void *, f32);
extern void mathutil_mtxA_invert(void);
extern void mathutil_mtxA_rigid_invert(void);
extern void mathutil_mtxA_tf_point_xyz(Vec3 *, f32, f32, f32);
/* One collision contact (hit or candidate) of the collision work area, 0x48 bytes. */


/* One probe record of the collision work area, 0x80 bytes. */


/* One box volume of the collision work area, 0x40 bytes. */


/* The collision state block of the work area (0x1B0 bytes in); coli_get_state returns its address. */


/* The collision work area that game_scene_work points to. */


#include "game/scene_work.h"
#include "mathutil_data.h"
extern void mathutil_mtxA_rotate_x(s32 angle);
extern void mathutil_mtxA_rotate_y(s32 angle);
#ifdef __MWERKS__
extern void mathutil_mtxA_rotate_z(s16);
#else
extern void mathutil_mtxA_rotate_z(s32);
#endif
/* rotation by (sin, cos): entry 0xC bytes into mathutil_mtxA_rotate_z */
extern void mathutil_mtxA_rotate_z_s_c(f32, f32);

void stcoli_load(s32 course, s32 load_skeletons);
void stcoli_preload(s32 stage, int async);
void *stcoli_get_cpu_zones(void);
void stcoli_patch_sect_joins(s32 index);
ColiState *coli_get_state(void);
s32 coli_sweep_sphere_poly(Vec3 *pos, void *start, Vec3 *dir, f32 *outT, ColiSweepPoly *poly, s32 count, u32 flags, f32 radius);
s32 coli_path_touches_poly(Vec3 *pos, Vec3 *start, ColiTouchPoly *poly, s32 n, f32 radius);
s32 coli_sweep_course(Vec3 *end, Vec3 *start, f32 *outT, Vec3 *outNrm, u32 flags, s32 *sects, s32 branch_record_count, TrackQuery *ctx, CurveCache *curve_cache, CarBody *racer);
s32 coli_touch_surfaces(Vec3 *end_pos, Vec3 *start_pos, s32 mask, s32 sect);
s32 coli_walk_to_sect(Vec3 *pos, f32 *ratio, s32 idx, s32 *branch, s32 strict);
f32 coli_get_sect_ratio(Vec3 *pos, s32 idx, s32 branch);
u32 coli_sweep_road(Vec3 *end, Vec3 *start, u32 flags, s32 *sects, u32 branch_record_count, TrackQuery *ctx, CurveCache *curve_cache);
void coli_calc_road_frames(s32 index, f32 t, void *curve_cache);
s32 coli_find_nearest_branch(Vec3 *pos);
int coli_is_sect_range_joined_within(int a, int b, int count, f32 threshold);
int coli_is_sect_range_joined(int current, int next, int limit);
void coli_collect_node_flags(Node *node, u32 *acc);
int coli_is_sect_range_without_cylinder_change(int a, int b, int c);
int coli_is_branch_count_monotonic(int first, int second, int count, int no_rise);
int coli_is_sect_range_without_split(int a, int b, int c);
int coli_is_sect_range_without_merge(int a, int b, int c);
void coli_apply_node_curves(Entity *node, f32 *node_scale, CurveCache *curve_cache, f32 t);
void coli_enter_node(u32 flags, Motion *a, Vec3 *b, void *c, f32 d);
void coli_test_child_nodes(void * end, void * start, u32 flags, struct ColiTestNode *node, struct ColiNodeScale *node_scale, int branch, void * ctx, void * curve_cache, f32 time, s32 sect);
void coli_calc_child_frames(StcoliNode *node, StcoliVec *vec, void *curve_cache, f32 value);
void coli_test_no_road(Vec3 *end, Vec3 *start, u32 flags, void *node, Vec3 *node_scale, void *ctx, void *curve_cache, s32 sect, f32 time);
void coli_calc_node_frames(StcoliNode *root, StcoliVec *vec, void *curve_cache, f32 value);
int coli_test_road_wall(Vec3 *end, Vec3 *start, Vec3 *end_local, Vec3 *start_local, struct RoadWallNode *wall, f32 *scale_x, TrackQuery *ctx, int sect, u32 *arg9_input, int arg10_input, f32 side);
void coli_test_flat_road(Vec3 *end, Vec3 *start, u32 search_flags, Seg *seg, Vec3 *scale, TrackQuery *ctx, void *curve_cache, s32 id, f32 time);
void coli_test_roadside_slope(Vec3 *end, Vec3 *start, RoadsideSlopeNode *node, f32 *scale_x, f32 local_x);
void coli_test_surface_strip(u32 end, void *pos, u32 flags, StcoliEntity *entity, f32 *out, u32 ctx, void *work, s32 index, f32 value);
void coli_test_modulated_road(Vec3 *end, Vec3 *start, u32 search_flags, ModulatedRoadNode *seg, Vec3 *scale, TrackQuery *ctx, void *curve_cache, s32 id, f32 time);
void coli_test_modulated_road_tilted_walls(Vec3 *a, Vec3 *b, u32 flags, TiltedWallNode *wall, f32 *scale, TrackQuery *ctx, void *curve_cache, int id, f32 time);
void coli_test_cylinder_road(Vec3 *end, Vec3 *start, u32 flags, Segment *node, Vec3 *node_scale, TrackQuery *ctx, void *curve_cache, s32 sect, f32 time);
void coli_test_open_cylinder_road(Vec3 *end, Vec3 *start, u32 flags, OpenCylinderNode *node, Vec3 *node_scale, TrackQuery *ctx, void *curve_cache, s32 sect, f32 time);
void coli_test_capsule_road(Vec3 *end, Vec3 *start, u32 flags, Segment *seg, Vec3 *scale, TrackQuery *ctx, void *curve_cache, int id, f32 time);
u32 coli_get_trigger_area_flags(void *pos, u32 mask);
u32 coli_get_draw_area_flags(void *pos, u32 mask);
f32 coli_calc_point_lineseg_distance(struct LinesegPoint *point, struct LinesegStart *start, struct LinesegEnd *end, struct LinesegClosest *closest);
f32 coli_calc_lineseg_lineseg_distance_sq(Vec3 *p1, Vec3 *p2, Vec3 *p3, Vec3 *p4, Vec3 *outA, Vec3 *outB);
f32 coli_get_road_width(RoadWidthFrame *self, f32 *out_ratio);
void coli_calc_mtxA_on_road(RoadMtxFrame *obj, s32 point_only, Vec3 *out, f32 pos, f32 width, f32 height_ratio);
void coli_get_road_point(struct RoadPointFrame *obj, f32 x, void *out);
int coli_find_sect_near_start(void *pos, f32 *out);
s32 coli_find_nearest_sect(Vec3 *pos, f32 *out_ratio);
s32 coli_find_sect_on_branch(Vec3 *pos, f32 *out_ratio, s32 index, s32 branch, Vec3 *out_pos);
s32 coli_find_sect_at_distance(f32 *out, s32 start, f32 x);
s32 coli_follow_sect_or_keep(void *point, f32 *ratio, s32 index);
s32 coli_follow_sect(Vec3 *pos, f32 *ratio, intptr_t index);
s32 coli_check_in_sect(Vec3 *pos, s32 idx, s32 branch);
void coli_draw_no_road(void *self, void *frame, f32 t);
void coli_draw_road_line(uintptr_t road_scale, f32 left, f32 right);
void coli_draw_flat_road(RoadDrawFrame *self, void *frame, f32 t);
void coli_draw_surface_strip(void *self, void *frame, f32 t);
void coli_draw_modulated_road(RoadDrawFrame *self, void *frame);
void coli_draw_cylinder_road(void *entity, Vec3 *scale, f32 t);
void coli_draw_open_cylinder_road(StcoliDrawEntity *entity, f32 *scale, f32 time);
void coli_draw_capsule_road(CapsuleDrawNode *obj, Vec3 *scale, f32 t);
s32 coli_pass_time_extension_gate(Vec3 *start, Vec3 *end, u32 *mask);
void car_phys_init(CarBody *obj, MachineParameterRecord *desc);
void car_phys_sim_accel(MachineParameterRecord *ctrl, f32 *engine_speed, f32 *speed);
void car_phys_apply_balance(MachineParameterRecord *p, f32 balance);
void car_phys_set_params(CarBody *self, MachineParameterRecord *source);
void car_phys_reset(CarBody *self, int keep);
void car_phys_reset_at_speed(CarBody *self, f32 value);
void car_phys_clear_curve_cache(void *self);
void car_phys_reset_progress(CarProgress *self, int value);
void car_phys_update(CarBody *b);
s32 car_phys_collide_cars(CarBody *car_a, CarBody *car_b);
int car_phys_check_restart(CarBody *self, int force);
void car_phys_end_frame(CarBody *car);
int car_phys_take_damage(CarBody *self, f32 value);
void car_phys_crash(CarBody *self);
void car_phys_finish_race(CarBody *self);
s32 car_phys_sweep_spheres(Vec3 *a, Vec3 *b, Vec3 *c, Vec3 *d, f32 *out, s32 *flag, f32 p, f32 q);
void car_phys_apply_drive(CarBody *p, void *vel, f32 rate);
void car_phys_update_drift_flags(CarBody *self);
s32 car_phys_calc_course_push(CarBody *m);
void car_phys_collide_course(CarBody *obj);
f32 car_phys_calc_drive_force(uintptr_t car, f32 forward, f32 side, f32 slip);
f32 car_phys_apply_corner_grip(CarBody *car, CarCorner *corner, f32 yaw_momentum);
void car_phys_move_ground_point(CarBody *obj);
s32 car_phys_probe_ground(CarBody *car);
void car_phys_hit_mine(CarBody *r);
void car_phys_check_surfaces(CarBody *self);
void car_phys_update_attacks(CarBody *self);
void car_phys_begin_frame(CarBody *p, u32 *out, void *normal);
void car_phys_apply_torque(CarBody *self, Vec3 *vec, void *force);
void car_phys_apply_gravity_and_align(CarBody *p);
void car_phys_apply_drag(CarBody *p);
void car_phys_update_air_pitch(CarBody *p);
void car_phys_calc_draw_mtx(CarBody *m);
void car_phys_limit_angular_momentum(CarBody *obj);
void car_phys_align_to_ground(CarBody *self);
void car_phys_reward_destroy(CarBody *self);
void car_phys_reward_boost(CarBody *self);
f32 car_phys_get_hit_power(CarBody *self, int other_is_boosting);
s32 car_phys_sweep_course(void *self, Vec3 *end, Vec3 *start, void *a, u32 b, f32 *outF);
int car_phys_sweep_center(CarBody *self, void *start, TrackQuery *query, u32 mask, Vec3 *out0, Vec3 *out1);
int car_phys_sweep_point(CarBody *car, u8 *point, TrackQuery *query, u32 flags, Vec3 *corrections, u32 **links, u32 *masks, u32 mask_bit);
void car_phys_update_hover_corner(CarBody *body, CarCorner *wheel);
s32 car_phys_update_hover(CarBody *racer, Vec3 *normal);
f32 car_phys_get_road_heading_cos(void *car);
void car_phys_apply_start_shake(CarBody *self);
void car_phys_throw_wreck(CarBody *obj);
void car_phys_update_wreck(CarBody *p);
void car_phys_update_car_ahead_dir(CarBody *self, CarBody *other, f32 threshold);
s32 car_phys_update_restart(CarBody *m);
void car_phys_clear_course_state(CarBody *car);

/* ---- coli.c file-scope data */
typedef void (*ColiTestFn)(void *, void *, u32, void *, void *, void *, void *, s32, f32);
typedef void (*ColiDrawFn)(void *, void *, f32);

ColiTestFn coli_test_funcs[33] = {
    (ColiTestFn)coli_test_no_road, (ColiTestFn)coli_test_no_road, (ColiTestFn)coli_test_no_road, (ColiTestFn)coli_test_no_road,
    (ColiTestFn)coli_test_no_road, (ColiTestFn)coli_test_no_road, (ColiTestFn)coli_test_flat_road, (ColiTestFn)coli_test_cylinder_road,
    (ColiTestFn)coli_test_open_cylinder_road, (ColiTestFn)coli_test_capsule_road, (ColiTestFn)coli_test_modulated_road, (ColiTestFn)coli_test_surface_strip,
    (ColiTestFn)coli_test_surface_strip, (ColiTestFn)coli_test_surface_strip, (ColiTestFn)coli_test_surface_strip, (ColiTestFn)coli_test_no_road,
    (ColiTestFn)coli_test_no_road, (ColiTestFn)coli_test_no_road, (ColiTestFn)coli_test_no_road, (ColiTestFn)coli_test_no_road,
    (ColiTestFn)coli_test_no_road, (ColiTestFn)coli_test_no_road, (ColiTestFn)coli_test_no_road, (ColiTestFn)coli_test_no_road,
    (ColiTestFn)coli_test_no_road, (ColiTestFn)coli_test_no_road, (ColiTestFn)coli_test_no_road, (ColiTestFn)coli_test_no_road,
    (ColiTestFn)coli_test_no_road, (ColiTestFn)coli_test_no_road, (ColiTestFn)coli_test_no_road, (ColiTestFn)coli_test_no_road,
    (ColiTestFn)coli_test_no_road,
};

/* Unknown retail object: draw handler table, no retail function reads it. */
ColiDrawFn coli_draw_funcs[33] = {
    (ColiDrawFn)coli_draw_no_road, (ColiDrawFn)coli_draw_no_road, (ColiDrawFn)coli_draw_no_road, (ColiDrawFn)coli_draw_no_road,
    (ColiDrawFn)coli_draw_no_road, (ColiDrawFn)coli_draw_no_road, (ColiDrawFn)coli_draw_flat_road, (ColiDrawFn)coli_draw_cylinder_road,
    (ColiDrawFn)coli_draw_open_cylinder_road, (ColiDrawFn)coli_draw_capsule_road, (ColiDrawFn)coli_draw_modulated_road, (ColiDrawFn)coli_draw_surface_strip,
    (ColiDrawFn)coli_draw_surface_strip, (ColiDrawFn)coli_draw_surface_strip, (ColiDrawFn)coli_draw_surface_strip, (ColiDrawFn)coli_draw_no_road,
    (ColiDrawFn)coli_draw_no_road, (ColiDrawFn)coli_draw_no_road, (ColiDrawFn)coli_draw_no_road, (ColiDrawFn)coli_draw_no_road,
    (ColiDrawFn)coli_draw_no_road, (ColiDrawFn)coli_draw_no_road, (ColiDrawFn)coli_draw_no_road, (ColiDrawFn)coli_draw_no_road,
    (ColiDrawFn)coli_draw_no_road, (ColiDrawFn)coli_draw_no_road, (ColiDrawFn)coli_draw_no_road, (ColiDrawFn)coli_draw_no_road,
    (ColiDrawFn)coli_draw_no_road, (ColiDrawFn)coli_draw_no_road, (ColiDrawFn)coli_draw_no_road, (ColiDrawFn)coli_draw_no_road,
    (ColiDrawFn)coli_draw_no_road,
};

static inline f32 coli_dot(register f32 ax, register f32 ay, register f32 az, register f32 bx, register f32 by, register f32 bz)
{
    register f32 dot;

    MATHUTIL_DOT_3(dot, ax, ay, az, bx, by, bz);
    return dot;
}

static inline f32 coli_vec_dot(const Vec3 *a, const Vec3 *b)
{
    f32 ax = a->x, ay = a->y, az = a->z;
    f32 bx = b->x, by = b->y, bz = b->z;

    return coli_dot(ax, ay, az, bx, by, bz);
}

static inline f32 coli_vec_sq_len(const Vec3 *v)
{
    f32 x = v->x;
    f32 y = v->y;
    f32 z = v->z;

    return mathutil_sum_of_sq_3(x, y, z);
}

static inline f32 coli_vec_len(const Vec3 *v)
{
    return mathutil_sqrt(coli_vec_sq_len(v));
}

static inline f32 coli_vec_distance(Vec3 *a, Vec3 *b)
{
    return mathutil_sqrt(mathutil_vec_distance_sq(a, b));
}

/* fzgx:begin coli_get_state */
ColiState *coli_get_state(void) {
    return &game_scene_work->coli;
}
/* fzgx:end coli_get_state */

/* fzgx:begin coli_sweep_sphere_poly */
/* Grid cell of the point (x, z), -1 outside the grid. */
static s32 cell_index(CourseCell *cell, f32 x, f32 z) {
    s32 ix;
    s32 iz;
    s32 idx;

    ix = fpscr_floorf((x - cell->grid_x) / cell->grid_width);
    iz = fpscr_floorf((z - cell->grid_z) / cell->grid_depth);
    if (ix < 0 || ix >= cell->columns) {
        idx = -1;
    } else if (iz < 0 || iz >= cell->rows) {
        idx = -1;
    } else {
        idx = ix + iz * cell->columns;
    }
    return idx;
}

/* Plane d, normal, then `count` vertices followed by `count` edge normals. */

static inline s32 FZGX_NONFINITE(f32 f) {
    return (*(u32 *)&f & 0x7F800000) == 0x7F800000;
}


s32 coli_sweep_sphere_poly(Vec3 *pos, void *start, Vec3 *dir, f32 *outT,
               ColiSweepPoly *poly, s32 count, u32 flags, f32 radius) {
    Vec3 *edges[5];
    Vec3 hit;
    Vec3 closest_on_path;
    Vec3 closest_on_edge;
    Vec3 **e;
    s32 i;
    Vec3 *v;
    Vec3 **initE;
    Vec3 *n;
    Vec3 *d;
    f32 tIn;
    f32 tOut;
    f32 denom;
    f32 dist;
    s32 j;
    Vec3 *verts;

    denom = coli_vec_dot(&poly->n, dir);
    if (denom > 0.0f && !(flags & 0x400000)) {
        return 0;
    }
    n = &poly->n;
    dist = coli_vec_dot(n, pos);
    dist += poly->d;
    tIn = dist / denom;
    if (1.0f < tIn || FZGX_NONFINITE(tIn)) {
        return 0;
    }
    tOut = (dist - radius) / denom;
    if (tOut < 0.0f || FZGX_NONFINITE(tOut)) {
        return 0;
    }
    if (tIn < 0.0f) {
        tIn = 0.0f;
    }
    psvec_scale_add(pos, dir, -tIn, &hit);

    v = poly->verts;
    initE = &edges[1];
    for (j = count; j > 1; j--) {
        *initE++ = v++;
    }

    verts = poly->verts;
    e = edges;
    e[count] = verts;
    n = verts + count;
    v = verts;
    for (i = 0; i < count;) {
        psvec_sub_vec3(&hit, v, &game_scene_work->scratchVec);
        d = &game_scene_work->scratchVec;
        if (mathutil_vec_dot_prod(d, n) < 0.0f) {
            if (coli_calc_lineseg_lineseg_distance_sq((void *)pos, (void *)start, (void *)v, (void *)e[1], (void *)&closest_on_path, (void *)&closest_on_edge) > radius * radius) {
                return 0;
            }
        }
        e++;
        i++;
        v++;
        n++;
    }

    if (tOut > 1.0f) {
        tOut = 1.0f;
    }
    psvec_scale_add(pos, dir, -tOut, pos);
    *outT = 1.0f - tOut;
    return 1;
}
/* fzgx:end coli_sweep_sphere_poly */

/* fzgx:begin coli_path_touches_poly */
s32 coli_path_touches_poly(Vec3 *pos, Vec3 *start, ColiTouchPoly *poly, s32 n, f32 radius)
{
    Vec3 local[4];
    Vec3 edge;
    Vec3 side;
    Vec3 origin;
    Vec3 point;
    Vec3 closest_on_path;
    Vec3 closest_on_edge;
    s32 count;
    Vec3 *nrm;
    s32 j;
    s32 i;
    Vec3 *verts;
    s32 found;
    f32 *mtx;
    s32 next;
    f32 hi;
    f32 lo;
    f32 y;
    f32 zero;
    f32 rr;

    if (n > 4) {
        return 0;
    }

    psvec_sub_vec3(&poly->verts[1], &poly->verts[0], &edge);
    mathutil_vec_cross_prod(&edge, &poly->normal, &side);
    mathutil_vec_cross_prod(&poly->normal, &side, &edge);
    mathutil_vec_normalize_len(&edge);
    mathutil_vec_normalize_len(&side);

    mtx = av_system_mathutil_data->mtxA[0];
    mtx[0] = edge.x;
    mtx[1] = poly->normal.x;
    mtx[2] = side.x;
    mtx[3] = pos->x;
    mtx[4] = edge.y;
    mtx[5] = poly->normal.y;
    mtx[6] = side.y;
    mtx[7] = pos->y;
    mtx[8] = edge.z;
    mtx[9] = poly->normal.z;
    mtx[10] = side.z;
    mtx[11] = pos->z;
    mathutil_mtxA_rigid_invert();

    lo = -5.0f;
    hi = 10.0f;
    verts = poly->verts;
    found = 0;
    for (i = 0; i < n; i++, verts++) {
        mathutil_mtxA_tf_point((void *)verts, (void *)&local[i]);
        y = -local[i].y;
        if (lo <= y && y <= hi) {
            found = 1;
        }
    }
    if (found == 0) {
        return 0;
    }

    verts = poly->verts;
    nrm = &verts[n];
    zero = 0.0f;
    count = 0;
    for (i = 0; i < n; i++, verts++, nrm++) {
        Vec3 *delta;
        f32 d;
        psvec_sub_vec3(pos, verts, &game_scene_work->scratchVec);
        delta = &game_scene_work->scratchVec;
        d = mathutil_vec_dot_prod(delta, nrm);
        if (d < zero) {
            break;
        }
        count++;
    }
    if (count == n) {
        return 1;
    }

    zero = 0.0f;
    origin.x = zero;
    origin.y = zero;
    origin.z = zero;
    mathutil_mtxA_tf_point((void *)start, (void *)&point);
    zero = 0.0f;
    rr = radius * radius;
    point.y = zero;
    local[0].y = zero;
    for (j = 0; j < n; j++) {
        next = (j == n - 1) ? 0 : j + 1;
        local[next].y = zero;
        if (coli_calc_lineseg_lineseg_distance_sq((void *)&origin, (void *)&point, (void *)&local[j], (void *)&local[next], (void *)&closest_on_path, (void *)&closest_on_edge) < rr) {
            return 1;
        }
    }
    return 0;
}

#undef GAME_MAIN_REL_CAR_TEST_TYPES_H
/* fzgx:end coli_path_touches_poly */

/* fzgx:begin coli_sweep_course */
/* Move a segment's end, direction and start into a moving collision object's space. Any of them may be NULL: retail keeps
 * the branch over the direction call and the start block where a caller passes none. */
static inline void coli_world_to_object(s32 cell, Vec3 *end, Vec3 *dir, Vec3 *start) {
    if (cell > 0) {
        CourseCellState *cm = &stcoli_cell_states[cell];
        mathutil_mtxA_from_mtx(cm->matrix);
        if (end) {
            mathutil_mtxA_rigid_inv_tf_point(end, end);
        }
        if (dir) {
            mathutil_mtxA_rigid_inv_tf_vec(dir, dir);
        }
        if (start) {
            mathutil_mtxA_from_mtx(cm->previous_matrix);
            mathutil_mtxA_rigid_inv_tf_point(start, start);
        }
    }
}

/* The inverse of coli_world_to_object. */
static inline void coli_object_to_world(s32 cell, Vec3 *end, Vec3 *dir, Vec3 *start) {
    if (cell > 0) {
        CourseCellState *cm = &stcoli_cell_states[cell];
        mathutil_mtxA_from_mtx(cm->matrix);
        if (end) {
            mathutil_mtxA_tf_point(end, end);
        }
        if (dir) {
            mathutil_mtxA_tf_vec(dir, dir);
        }
        if (start) {
            mathutil_mtxA_from_mtx(cm->previous_matrix);
            mathutil_mtxA_tf_point(start, start);
        }
    }
}

static inline void hit_reset(ColiContact *h) {
    h->flags = 0;
    h->t = -1.0f;
}

static inline s32 is_nonfinite(f32 f) {
    return (*(u32 *)&f & 0x7F800000) == 0x7F800000;
}

static inline s32 ray_poly(Vec3 *pos, Vec3 *dir, ColiSweepPoly *poly, s32 count, f32 *outT) {
    Vec3 hit;
    f32 dist;
    f32 denom;
    f32 px, py, pz;
    f32 nx, ny, nz;
    f32 dx, dy, dz;
    f32 t;
    Vec3 *v;
    Vec3 *n;
    s32 i;

    nx = poly->n.x;
    ny = poly->n.y;
    nz = poly->n.z;
    dx = dir->x;
    dy = dir->y;
    dz = dir->z;
    denom = coli_dot(nx, ny, nz, dx, dy, dz);
    if (denom > 0.0f) {
        return 0;
    }
    px = pos->x;
    py = pos->y;
    pz = pos->z;
    dist = coli_dot(nx, ny, nz, px, py, pz);
    t = (poly->d + dist) / denom;
    if (t < 0.0f || 1.0f < t || is_nonfinite(t)) {
        return 0;
    }
    psvec_scale_add(pos, dir, -t, &hit);
    v = poly->verts;
    n = v + count;
    for (i = 0; i < count; i++, v++, n++) {
        psvec_sub_vec3(&hit, v, &game_scene_work->scratchVec);
        if (mathutil_vec_dot_prod(&game_scene_work->scratchVec, n) < 0.0f) {
            return 0;
        }
    }
    *pos = hit;
    *outT = 1.0f - t;
    return 1;
}

s32 coli_sweep_course(Vec3 *end, Vec3 *start, f32 *outT, Vec3 *outNrm, u32 flags, s32 *sects, s32 branch_record_count, TrackQuery *ctx, CurveCache *curve_cache, CarBody *racer) {
    Vec3 a;
    Vec3 b;
    Vec3 end_copy;
    Vec3 save;
    Vec3 d;
    Vec3 save2;
    Vec3 ab_delta;
    f32 t;
    f32 quad_t;
    f32 triangle_t;
    u32 vis;
    ColiContact *w;
    s32 idx;
    CourseCell *cell;
    s32 i;
    s32 k;
    s32 best;
    Vec3 *hitPos;
    Vec3 *hitNrm;
    s32 bit;
    s32 type;
    s16 ***lists;
    s16 *p;
    void *poly;
    s32 slot;
    CourseObject *obj;
    CourseObjectMotion *xf;
    CourseMesh *model;
    s32 scaled;
    s32 j;
    u8 *pp;
    f32 m;
    f32 radius;
    f32 scale;
    ColiContact *h;

    w = &game_scene_work->coli.hits[4];
    hitPos = &w->point;
    hitNrm = &w->normal;
    best = -1;
    vis = background_get_view_count_mask();
    game_scene_work->coli.node_flags = 0;
    game_scene_work->coli.branch_record_count = 0;
    game_scene_work->coli.num_volumes = 0;
    game_scene_work->coli.surface_flags = 0;
    game_scene_work->coli.probes[0].m_search = 0;
    game_scene_work->coli.num_contacts = 0;
    hit_reset(&game_scene_work->coli.hits[0]);
    hit_reset(&game_scene_work->coli.hits[1]);
    hit_reset(&game_scene_work->coli.hits[2]);
    hit_reset(&game_scene_work->coli.hits[3]);
    hit_reset(&game_scene_work->coli.hits[4]);
    if (racer) {
        game_scene_work->coli.radius = racer->bound_radius;
        game_scene_work->coli.half_width = racer->half_width;
    } else {
        game_scene_work->coli.radius = 2.0f;
        game_scene_work->coli.half_width = 0.0f;
        game_scene_work->coli.ctx = 0;
    }
    w->t = 10.0f;
    end_copy = *end;
    cell = stcoli_data->cells;
    if (flags & 5) {
        coli_sweep_road(end, start, flags, sects, branch_record_count, ctx, curve_cache);
    }
    if ((flags & 0x4000000) && stage_get_course_id() == 15) {
        flags &= ~4;
    }
    if (flags & 0x705) {
        for (i = 0; i < stcoli_data->cell_count; i++, cell++) {
            a = end_copy;
            b = *start;
            if (i != 0) {
                coli_world_to_object(i, &a, NULL, &b);
            }
            idx = cell_index(cell, b.x, b.z);
            if (idx >= 0) {
                for (k = 0; k < 2; k++) {
                    if (k == 0) {
                        lists = cell->quad_grids;
                        type = 4;
                    } else {
                        type = 3;
                        lists = cell->triangle_grids;
                    }
                    if (lists && best < 0) {
                        save = a;
                        psvec_sub_vec3(&a, &b, &d);
                        for (bit = 0; bit < 11; bit++) {
                            if (flags & (1 << bit)) {
                                slot = bit;
                                if (bit == 10) {
                                    if (vis == 2) {
                                        slot = bit + 1;
                                    } else if (vis == 4) {
                                        slot = bit + 2;
                                    } else if (vis == 8) {
                                        slot = bit + 3;
                                    }
                                }
                                p = lists[slot][idx];
                                if (p) {
                                    for (; *p >= 0; p++) {
                                        if (type == 4) {
                                            poly = (u8 *)cell->quads + *p * 0x70;
                                        } else {
                                            poly = (u8 *)cell->triangles + *p * 0x58;
                                        }
                                        if ((1 << bit) & 0x700) {
                                            if (!coli_sweep_sphere_poly((void *)&a, (void *)&b, (void *)&d, (void *)&t, (void *)poly, type, flags, game_scene_work->coli.radius)) {
                                                continue;
                                            }
                                        } else if (!ray_poly(&a, &d, poly, type, &t)) {
                                            continue;
                                        }
                                        {
                                            if (t <= w->t) {
                                            *hitPos = a;
                                            if (type == 4) {
                                                *hitNrm = ((ColiSweepPoly *)poly)->n;
                                            } else {
                                                *hitNrm = ((ColiSweepPoly *)poly)->n;
                                            }
                                            w->t = t;
                                            best = i;
                                            w->flags = 1 << bit;
                                            a = save;
                                            }
                                        }
                                    }
                                    if (best >= 0) {
                                        break;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    if ((flags & 0x3800) && (stage_get_course_id() != 10 || (*sects > 0x7E && *sects < 0x8F))) {
        i = stcoli_data->first_solid_object;
        obj = stcoli_data->objects + i;
        for (; i < stcoli_data->object_count; i++, obj++) {
            model = obj->models->mesh;
            if (!model) {
                break;
            }
            if (!(obj->flags & vis)) {
                continue;
            }
            if (!(model->flags & flags & 0x3800)) {
                continue;
            }
            xf = obj->motion;
            scaled = 1.0f != obj->scale.x || 1.0f != obj->scale.y || 1.0f != obj->scale.z;
            if (obj->matrix) {
                mathutil_mtxA_from_mtx(obj->matrix);
            } else {
                mathutil_mtxA_from_translate(&obj->pos);
                if (obj->rot_z != 0) {
                    mathutil_mtxA_rotate_z(obj->rot_z);
                }
                if (obj->rot_y != 0) {
                    mathutil_mtxA_rotate_y(obj->rot_y);
                }
                if (obj->rot_x != 0) {
                    mathutil_mtxA_rotate_x(obj->rot_x);
                }
                if (scaled) {
                    mathutil_mtxA_scale(&obj->scale);
                }
            }
            mathutil_mtxA_tf_point(&model->center, &a);
            if (scaled) {
                m = obj->scale.x > obj->scale.y ? obj->scale.x : obj->scale.y;
                m = obj->scale.z > m ? obj->scale.z : m;
                if (mathutil_vec_distance_sq(&a, &end_copy) > (model->radius * m) * (model->radius * m)) {
                    continue;
                }
                m = obj->scale.x < obj->scale.y ? obj->scale.x : obj->scale.y;
                m = obj->scale.z < m ? obj->scale.z : m;
                radius = game_scene_work->coli.radius / m;
                mathutil_mtxA_push();
                mathutil_mtxA_invert();
                mathutil_mtxA_tf_point(&end_copy, &a);
                mathutil_mtxA_pop();
            } else {
                Vec3 *pp0 = &end_copy;
                Vec3 *pa = &a;
                if (mathutil_vec_distance_sq(&a, &end_copy) > model->radius * model->radius) {
                    continue;
                }
                radius = game_scene_work->coli.radius;
                mathutil_mtxA_rigid_inv_tf_point(pp0, pa);
            }
            mathutil_mtxA_push();
            scaled = 1.0f != xf->scale.x || 1.0f != xf->scale.y || 1.0f != xf->scale.z;
            if (obj->matrix) {
                mathutil_mtxA_from_mtx(obj->matrix);
            } else {
                mathutil_mtxA_from_translate(&xf->pos);
                if (xf->rot_z != 0) {
                    mathutil_mtxA_rotate_z(xf->rot_z);
                }
                if (xf->rot_y != 0) {
                    mathutil_mtxA_rotate_y(xf->rot_y);
                }
                if (xf->rot_x != 0) {
                    mathutil_mtxA_rotate_x(xf->rot_x);
                }
                if (scaled) {
                    mathutil_mtxA_scale(&xf->scale);
                }
            }
            if (scaled) {
                mathutil_mtxA_invert();
                mathutil_mtxA_tf_point(start, &b);
            } else {
                mathutil_mtxA_rigid_inv_tf_point(start, &b);
            }
            mathutil_mtxA_pop();
            psvec_sub_vec3(&a, &b, &ab_delta);
            save2 = a;
            pp = model->quads;
            for (j = 0; j < model->quad_count; j++, pp += 0x70) {
                if (coli_sweep_sphere_poly((void *)&a, (void *)&b, (void *)&ab_delta, (void *)&quad_t, (void *)pp, 4, flags, radius) && quad_t <= w->t) {
                    mathutil_mtxA_tf_point(&a, hitPos);
                    mathutil_mtxA_tf_vec(pp + 4, hitNrm);
                    best = 0;
                    w->t = quad_t;
                    w->flags = model->flags & 0x3800;
                    a = save2;
                }
            }
            pp = model->triangles;
            for (j = 0; j < model->triangle_count; j++, pp += 0x58) {
                if (coli_sweep_sphere_poly((void *)&a, (void *)&b, (void *)&ab_delta, (void *)&triangle_t, (void *)pp, 3, flags, radius) && triangle_t <= w->t) {
                    mathutil_mtxA_tf_point(&a, hitPos);
                    mathutil_mtxA_tf_vec(pp + 4, hitNrm);
                    best = 0;
                    w->t = triangle_t;
                    w->flags = model->flags & 0x3800;
                    a = save2;
                }
            }
        }
    }
    if (best > 0) {
        coli_object_to_world(best, hitPos, hitNrm, NULL);
    }
    if (w->flags) {
        psvec_sub_vec3(&end_copy, hitPos, &game_scene_work->scratchVec);
        scale = mathutil_vec_cos_between_unchecked(&game_scene_work->scratchVec, hitNrm);
        if (!is_nonfinite(scale)) {
            psvec_scale(&game_scene_work->scratchVec, scale, &game_scene_work->scratchVec);
        }
        if (w->flags & 0x3804) {
            scale = coli_vec_len(&game_scene_work->scratchVec) + 0.5f;
        } else {
            scale = coli_vec_len(&game_scene_work->scratchVec);
        }
        psvec_scale(hitNrm, scale, &game_scene_work->coli.hits[4].correction);
    }
    if (game_scene_work->coli.hits[3].flags || game_scene_work->coli.hits[4].flags || game_scene_work->coli.hits[0].flags) {
        SceneWork *scene = game_scene_work;
        if (!scene->coli.hits[3].flags) {
            h = &scene->coli.hits[4];
        } else if (!scene->coli.hits[4].flags) {
            h = &scene->coli.hits[3];
        } else if (scene->coli.hits[3].t < scene->coli.hits[4].t) {
            h = &scene->coli.hits[3];
            scene->coli.hits[4].flags = 0;
        } else {
            h = &scene->coli.hits[4];
        }
        *end = h->point;
        *outNrm = h->normal;
        *outT = h->t;
        return 1;
    }
    return 0;
}
/* fzgx:end coli_sweep_course */

/* fzgx:begin coli_touch_surfaces */

s32 coli_touch_surfaces(Vec3 *end_pos, Vec3 *start_pos, s32 mask, s32 sect) {
    Vec3 a;
    Vec3 b;
    Vec3 pos;
    Vec3 save;
    Vec3 save2;
    Vec3 delta;
    s32 idx;
    s32 i;
    CourseCell *cell;
    s32 result;
    s32 k;
    s32 bit;
    s32 type;
    s16 ***lists;
    s16 *p;
    void *poly;
    u32 vis;
    CourseObject *obj;
    CourseMesh *model;
    CourseObjectMotion *xf;
    s32 scaled;
    f32 m;
    Vec3 *dst;
    Vec3 *src;
    s32 j;
    u8 *pp;
    s32 start;

    result = 0;
    /* Retail keeps this bounds check although its result is unused. */
    if (stcoli_data->segment_count != 0 && sect >= 0 && sect < stcoli_data->segment_count) {
        start = sect;
    }
    pos = *end_pos;
    /* REVIEW NOTE: inferred (owner accepted 2026-12-14): an initial value of the scale that is never read; m is set
     * again in the object loop before each use.
     * Inferred from: retail's entry block was scheduled with the load of a float constant in it that register
     * colouring deleted afterwards. The load took a place in the first schedule, so the stcoli_data reload lands
     * after the pos stores (retail stores pos.x from r4 before reusing r4 for the reload; without the load ours
     * takes r5, 10 rows). No pragma is needed for the unread value to be compiled: cell_index inlines the floor
     * kernel, and MWCC does no source-level optimization at all in a function that contains an mtfsf or mtfsb
     * instruction, so every unread assignment of this function reaches the back end (the unused bounds check above
     * is the same case).
     * Measured: only the load of a float constant does this (0.0f does not, nor does any integer or pointer local
     * set to 0), placed between the bounds check and the cell loop (before the bounds check: 239 rows). 1.0f and
     * 2.5f both fit the bytes; m is the only float scalar of the function and 1.0f the usual neutral scale, so
     * 1.0f is written here. See docs/MWCC_IDIOMS.md, "No source-level optimization in a function that contains
     * mtfsf". */
    m = 1.0f;
    cell = stcoli_data->cells;
    for (i = 0; i < stcoli_data->cell_count; i++, cell++) {
        a = pos;
        b = *start_pos;
        if (i != 0) {
            coli_world_to_object(i, &a, NULL, &b);
        }
        idx = cell_index(cell, b.x, b.z);
        if (idx >= 0) {
            for (k = 0; k < 2; k++) {
                if (k == 0) {
                    lists = cell->quad_grids;
                    type = 4;
                } else {
                    type = 3;
                    lists = cell->triangle_grids;
                }
                if (lists) {
                    save = a;
                    for (bit = 0; bit < 11; bit++) {
                        if (mask & (1 << bit)) {
                            p = lists[bit][idx];
                            if (p) {
                                for (; *p >= 0; p++) {
                                    if (type == 4) {
                                        poly = (u8 *)cell->quads + *p * 0x70;
                                    } else {
                                        poly = (u8 *)cell->triangles + *p * 0x58;
                                    }
                                    if (coli_path_touches_poly((void *)&a, (void *)&b, (void *)poly, type, 2.5f)) {
                                        result |= 1 << bit;
                                        a = save;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    if (mask & 0x4080) {
        vis = background_get_view_count_mask();
        i = stcoli_data->first_trigger_object;
        obj = stcoli_data->objects + i;
        for (; i < stcoli_data->object_count; i++, obj++) {
            model = obj->models->mesh;
            if (!model) {
                break;
            }
            if (!(model->flags & 0x4000)) {
                break;
            }
            if (!(obj->flags & vis)) {
                continue;
            }
            if (!(obj->anim_flags & current_background.difficulty_mask)) {
                continue;
            }
            if (obj->flags & 0x40000000) {
                if (!(mask & 0x80)) {
                    continue;
                }
            } else if (!(mask & 0x4000)) {
                continue;
            }
            xf = obj->motion;
            scaled = 1.0f != obj->scale.x || 1.0f != obj->scale.y || 1.0f != obj->scale.z;
            if (obj->matrix) {
                mathutil_mtxA_from_mtx(obj->matrix);
            } else {
                mathutil_mtxA_from_translate(&obj->pos);
                if (obj->rot_z != 0) {
                    mathutil_mtxA_rotate_z(obj->rot_z);
                }
                if (obj->rot_y != 0) {
                    mathutil_mtxA_rotate_y(obj->rot_y);
                }
                if (obj->rot_x != 0) {
                    mathutil_mtxA_rotate_x(obj->rot_x);
                }
                if (scaled) {
                    mathutil_mtxA_scale(&obj->scale);
                }
            }
            mathutil_mtxA_tf_point(&model->center, &a);
            if (scaled) {
                m = obj->scale.x > obj->scale.y ? obj->scale.x : obj->scale.y;
                m = obj->scale.z > m ? obj->scale.z : m;
                if (mathutil_vec_distance_sq(&a, &pos) > (model->radius * m) * (model->radius * m)) {
                    continue;
                }
                mathutil_mtxA_push();
                mathutil_mtxA_invert();
                mathutil_mtxA_tf_point(&pos, &a);
                mathutil_mtxA_pop();
            } else {
                src = &pos;
                dst = &a;
                if (mathutil_vec_distance_sq(dst, src) > (model->radius) * model->radius) {
                    continue;
                }
                mathutil_mtxA_rigid_inv_tf_point(src, dst);
            }
            mathutil_mtxA_push();
            scaled = 1.0f != xf->scale.x || 1.0f != xf->scale.y || 1.0f != xf->scale.z;
            if (obj->matrix) {
                mathutil_mtxA_from_mtx(obj->matrix);
            } else {
                mathutil_mtxA_from_translate(&xf->pos);
                if (xf->rot_z != 0) {
                    mathutil_mtxA_rotate_z(xf->rot_z);
                }
                if (xf->rot_y != 0) {
                    mathutil_mtxA_rotate_y(xf->rot_y);
                }
                if (xf->rot_x != 0) {
                    mathutil_mtxA_rotate_x(xf->rot_x);
                }
                if (scaled) {
                    mathutil_mtxA_scale(&xf->scale);
                }
            }
            if (scaled) {
                mathutil_mtxA_invert();
                mathutil_mtxA_tf_point(start_pos, &b);
            } else {
                mathutil_mtxA_rigid_inv_tf_point(start_pos, &b);
            }
            mathutil_mtxA_pop();
            save2 = a;
            psvec_sub_vec3(&a, &b, &delta);
            pp = model->quads;
            for (j = 0; j < model->quad_count; j++, pp += 0x70) {
                if (coli_path_touches_poly((void *)&a, (void *)&b, (void *)pp, 4, 2.5f)) {
                    if (obj->flags & 0x40000000) {
                        result |= 0x80;
                    } else {
                        result |= 0x4000;
                        *end_pos = obj->pos;
                        obj->flags |= 0x20000000;
                    }
                    a = save2;
                }
            }
            pp = model->triangles;
            for (j = 0; j < model->triangle_count; j++, pp += 0x58) {
                if (coli_path_touches_poly((void *)&a, (void *)&b, (void *)pp, 3, 2.5f)) {
                    if (obj->flags & 0x40000000) {
                        result |= 0x80;
                    } else {
                        result |= 0x4000;
                        *end_pos = obj->pos;
                        obj->flags |= 0x20000000;
                    }
                    a = save2;
                }
            }
        }
    }
    return result;
}
/* fzgx:end coli_touch_surfaces */

/* fzgx:begin coli_walk_to_sect */
#define GAME_VEC3_H


s32 coli_walk_to_sect(Vec3 *pos, f32 *ratio, s32 idx, s32 *branch, s32 strict) {
    f32 thr;
    f32 neg;
    f32 a;
    f32 b;
    register f32 z;
    register f32 bz;
    register f32 az;
    register f32 ay;
    register f32 y;
    register f32 by;
    register f32 ax;
    register f32 x;
    register f32 bx;
    register f32 sb;
    register f32 sa;
    s32 result;
    s32 is_loop;
    s32 i;
    s32 count;
    s32 cur;
    s32 n;
    s32 first;
    CourseSegment *segs;
    CourseCheckpoint *p;
    s32 j;
    s32 k;
    s32 back;
    s32 fwd;

    if (stage_get_course_id() == 25) {
        thr = 1.7f;
    } else {
        thr = 0.001f;
    }
    *ratio = 0.0f;
    count = stcoli_data->segment_count;
    segs = stcoli_data->segments;
    if (idx < 0 || count <= idx) {
        idx = 0;
    }
    result = -1;
    cur = *branch;
    is_loop = stcoli_data->is_loop;
    if (cur == 0) {
        cur = 1;
    }
    n = 10;
    if (count < 10) {
        n = count;
    }
    neg = -thr;
    first = segs[idx].checkpoint_count;
    for (i = 0; i < n; i++) {
        j = (idx + count) % count;
        if (strict != 0 && first != segs[j].checkpoint_count) {
            break;
        }
        if (cur != 0 && segs[j].checkpoint_count <= cur) {
            k = segs[j].checkpoint_count - 1;
        } else {
            k = cur;
        }
        p = &segs[j].checkpoints[k];
        x = pos->x;
        y = pos->y;
        z = pos->z;
        ax = p->start_normal.x;
        ay = p->start_normal.y;
        az = p->start_normal.z;
        bx = p->end_normal.x;
        by = p->end_normal.y;
        bz = p->end_normal.z;
        MATHUTIL_DOT_3(sa, x, y, z, ax, ay, az);
        MATHUTIL_DOT_3(sb, x, y, z, bx, by, bz);
        a = p->start_distance + sa;
        b = p->end_distance + sb;
        if (j == 0) {
            fwd = neg <= b;
            back = z < 0.0f;
            if (is_loop != 0) {
                back = 1;
            }
        } else if (j == count - 1) {
            fwd = z >= 0.0f;
            back = neg <= a;
            if (is_loop != 0 && stage_get_course_id() != 41) {
                fwd = 1;
            }
        } else {
            fwd = neg <= b;
            back = neg <= a;
        }
        if (fwd == 0) {
            if (strict != 0 && p->joins_next == 0) {
                break;
            }
            idx++;
        } else if (back == 0) {
            if (strict != 0 && p->joins_previous == 0) {
                break;
            }
            idx--;
        } else {
            *branch = k;
            result = j;
            *ratio = a / (a + b);
            break;
        }
    }
    return result;
}

#undef GAME_VEC3_H
/* fzgx:end coli_walk_to_sect */

/* fzgx:begin coli_get_sect_ratio */
/* Where the point lies between the sect's two boundary planes, 0 to 1. The first and last sects test the
 * sign of z in place of one plane; each case loads its own components (_s first, _e last, _m middle). */

f32 coli_get_sect_ratio(Vec3 *pos, s32 idx, s32 branch) {
    f32 thresh;
    s32 count;
    CourseCheckpoint *p;
    CourseSegment *seg;
    register f32 n2z_s;
    register f32 n2y_s;
    register f32 z_s;
    register f32 y_s;
    register f32 x_s;
    register f32 dot2_s;
    register f32 n2x_s;
    register f32 n1z_s;
    register f32 n1y_s;
    register f32 dot1_s;
    register f32 n1x_s;
    register f32 n1z_e;
    register f32 n1y_e;
    register f32 z_e;
    register f32 y_e;
    register f32 x_e;
    register f32 dot1_e;
    register f32 n1x_e;
    register f32 n2z_e;
    register f32 n2y_e;
    register f32 dot2_e;
    register f32 n2x_e;
    register f32 n2z_m;
    register f32 n2y_m;
    register f32 z_m;
    register f32 y_m;
    register f32 x_m;
    register f32 dot2_m;
    register f32 n2x_m;
    f32 negThresh;
    register f32 n1z_m;
    register f32 n1y_m;
    register f32 dot1_m;
    register f32 n1x_m;
    f32 a;
    f32 b;

    if (stage_get_course_id() == 25) {
        thresh = 1.7f;
    } else {
        thresh = 0.001f;
    }
    count = stcoli_data->segment_count;
    if (idx < 0 || count <= idx) {
        idx = 0;
    }
    seg = stcoli_data->segments;
    p = seg[idx].checkpoints + branch;

    if (idx == 0) {
        if (!(pos->z < 0.0f)) {
            return 0.0f;
        }
        x_s = pos->x;
        y_s = pos->y;
        z_s = pos->z;
        n2x_s = p->end_normal.x;
        n2y_s = p->end_normal.y;
        n2z_s = p->end_normal.z;
        MATHUTIL_DOT_3(dot2_s, x_s, y_s, z_s, n2x_s, n2y_s, n2z_s);
        b = p->end_distance + dot2_s;
        if (!(-thresh <= b)) {
            return 1.0f;
        }
        n1x_s = p->start_normal.x;
        n1y_s = p->start_normal.y;
        n1z_s = p->start_normal.z;
        MATHUTIL_DOT_3(dot1_s, x_s, y_s, z_s, n1x_s, n1y_s, n1z_s);
        a = p->start_distance + dot1_s;
    } else if (idx == count - 1) {
        if (!(pos->z >= 0.0f)) {
            return 1.0f;
        }
        x_e = pos->x;
        y_e = pos->y;
        z_e = pos->z;
        n1x_e = p->start_normal.x;
        n1y_e = p->start_normal.y;
        n1z_e = p->start_normal.z;
        MATHUTIL_DOT_3(dot1_e, x_e, y_e, z_e, n1x_e, n1y_e, n1z_e);
        a = p->start_distance + dot1_e;
        if (!(-thresh <= a)) {
            return 0.0f;
        }
        n2x_e = p->end_normal.x;
        n2y_e = p->end_normal.y;
        n2z_e = p->end_normal.z;
        MATHUTIL_DOT_3(dot2_e, x_e, y_e, z_e, n2x_e, n2y_e, n2z_e);
        b = p->end_distance + dot2_e;
    } else {
        x_m = pos->x;
        y_m = pos->y;
        z_m = pos->z;
        negThresh = -thresh;
        n2x_m = p->end_normal.x;
        n2y_m = p->end_normal.y;
        n2z_m = p->end_normal.z;
        MATHUTIL_DOT_3(dot2_m, x_m, y_m, z_m, n2x_m, n2y_m, n2z_m);
        b = p->end_distance + dot2_m;
        if (!(negThresh <= b)) {
            return 1.0f;
        }
        n1x_m = p->start_normal.x;
        n1y_m = p->start_normal.y;
        n1z_m = p->start_normal.z;
        MATHUTIL_DOT_3(dot1_m, x_m, y_m, z_m, n1x_m, n1y_m, n1z_m);
        a = p->start_distance + dot1_m;
        if (!(negThresh <= a)) {
            return 0.0f;
        }
    }
    return a / (a + b);
}

/* fzgx:end coli_get_sect_ratio */

/* fzgx:begin coli_sweep_road */

/* FILE-SCOPE */
/* MWCC intrinsic __rlwnm: no C form emits retail's rlwnm (measured; owner 2026-12-04). A macro like
 * coli_b.c's BIT: a constant bit folds in the front end, as coli_sweep_road's coli_bit(v1, 0) needs; as an
 * inline function the folded amount is created after inlining and takes r0 (7 words). */
#define coli_bit(flags, bit) PPC_RLWNM((flags), ((bit) + 1) & 31, 31, 31)

static inline void coli_dispatch(void *end, void *start, u32 flags, struct ColiSweepNode *obj, struct ColiSweepScale *vector, TrackQuery *ctx, void *curve_cache, s32 index, f32 t) {
    ((f32 *)vector)[0] = 1.0f;
    ((f32 *)vector)[1] = 1.0f;
    ((f32 *)vector)[2] = 1.0f;
    coli_test_funcs[PPC_CNTLZW(obj->flags & 0x3FE0000)](end, start, flags, obj, vector, ctx, curve_cache, index, t);
}

static inline s32 coli_selective(u32 flags) {
    s32 enabled = 0;
    if (flags & 0x1800000) {
        if (flags & 0xF8000000) enabled = 1;
    }
    return enabled;
}

static inline void coli_skip(TrackQuery *ctx) {
    f32 width = 1.0f;
    ctx->cur->segments[ctx->cur->count] = 0;
    ctx->cur->widths[ctx->cur->count] = width;
    ctx->cur->masks[ctx->cur->count] = 0;
    ctx->cur->ids[ctx->cur->count] = -1;
    if (ctx->cur->count < 3) ctx->cur->count++;
}

u32 coli_sweep_road(Vec3 *end, Vec3 *start, u32 flags, s32 *sects, u32 branch_record_count, TrackQuery *ctx, CurveCache *curve_cache) {
    s32 use_branch_bits;
    s32 i;
    s32 last;
    s32 first;
    s32 missed = 0;
    s32 index;
    void *point;
    struct ColiSweepNode *obj;
    s32 *list = sects;
    f32 ratio;
    f32 t;
    s32 item;
    f32 tmpRatio;
    s32 tmpItem;
    f32 vector[3];
    struct ColiSweepScale mid;
    s32 branch;
    CourseSegment *entry;
    CourseCheckpoint *range;
    ColiContact *best;
    ColiContact *rec;
    s32 result;
    if (ctx != 0) {
        ctx->cur->count = 0;
        ctx->cur->flags = 0;
        ctx->cur->any = 0;
    }
    if (curve_cache != 0) curve_cache->count = 0;
    use_branch_bits = coli_selective(flags);
    if (use_branch_bits != 0) {
        u32 bit = coli_bit(flags, 0) != 0;
        flags |= 0x80000000U >> bit;
    }
    if ((s32)branch_record_count > 1) {
        last = branch_record_count - 1;
        first = 1;
        game_scene_work->coli.branch_count = last;
    } else {
        first = 0;
        last = 0;
        game_scene_work->coli.branch_count = 1;
    }
    for (i = first; i <= last; i++) {
        item = i;
        index = list[i];
        if (use_branch_bits && !coli_bit(flags, i)) index = -1;
        if (index < 0) {
            if (ctx) coli_skip(ctx);
            missed++;
            continue;
        }
        if (flags & 0x80000) {
            mathutil_vec_lerp(end, (const void *)start, &mid, 0.5f);
            point = &mid;
        } else if (flags & 0x40000) {
            point = (void *)start;
        } else {
            point = end;
        }
        if (flags & 0x20000) {
            tmpItem = item;
            result = ((int)coli_walk_to_sect((void *)point, (void *)&tmpRatio, index, (void *)&tmpItem, 1));
            if (result < 0) {
                ratio = coli_get_sect_ratio((void *)point, index, item);
            } else {
                index = result;
                ratio = tmpRatio;
                item = tmpItem;
            }
        } else {
            index = ((int)coli_walk_to_sect((void *)point, (void *)&ratio, index, (void *)&item, 0));
        }
        if (index < 0) {
            if (ctx) coli_skip(ctx);
            missed++;
            continue;
        }
        branch = item;
        entry = &stcoli_data->segments[index];
        range = entry->checkpoints;
        obj = (struct ColiSweepNode *)entry->track;
        t = range->curve_start + (ratio * (range->curve_end - range->curve_start));
        if (branch != 0 && obj->branch != 0 && obj->branch != branch) continue;
        if (obj->flags & 2) continue;
        game_scene_work->coli.branch = branch;
        game_scene_work->coli.sect = index;
        game_scene_work->coli.ratio = ratio;
        result = 0;
        if (range[item].joins_previous && range[item].joins_next) result = 1;
        game_scene_work->coli.match_any_branch = result;
        if (ctx && game_scene_work->coli.branch_count == ctx->prev->count) {
            if (stage_get_course_id() == 0x18) {
                if ((index >= 2 && index <= 0x1c) ||
                    (index >= 0x1f && index <= 0x33) ||
                    (index >= 0x3a && index <= 0xa3) ||
                    (index >= 0xa7 && index <= 0xb7)) {
                    game_scene_work->coli.match_any_branch = 0;
                }
            } else if (stage_get_course_id() != 8) {
                game_scene_work->coli.match_any_branch = 0;
            }
        }
        mathutil_mtxA_from_identity();
        {
            struct ColiSweepScale * output;
            output = (struct ColiSweepScale *)vector;
            coli_dispatch(end, start, flags, obj, output, ctx, curve_cache, index, t);
        }
        coli_test_child_nodes(end, (void *)start, flags, (void *)obj, (void *)((struct ColiSweepScale *)vector), item, ctx, curve_cache, t, index);
        game_scene_work->coli.branch_record_count++;
    }
    game_scene_work->coli.branch_record_count += missed;
    if (ctx) {
        if (ctx->cur->any) {
            for (i = 0; i < ctx->cur->count; i++) {
                if (ctx->cur->masks[i] & 0x2200000) ctx->cur->masks[i] |= 0x20000000;
            }
        }
        for (i = 0; i < ctx->cur->count; i++) {
            if (ctx->cur->masks[i] & 0xF0000000) ctx->cur->flags |= ctx->cur->masks[i];
        }
        if (use_branch_bits && (ctx->cur->flags & 0xF0000000) != 0xF0000000) {
            return coli_sweep_road(end, start, flags & 0x7FFFFFF, sects, branch_record_count, ctx, curve_cache);
        }
    }
    best = 0;
    rec = game_scene_work->coli.contacts;
    for (i = 0; i < game_scene_work->coli.num_contacts; i++, rec++) {
        if (rec->flags && (!best || rec->t < best->t)) best = rec;
    }
    if (best) {
        game_scene_work->coli.hits[2] = *best;
        if (ctx) {
            rec = game_scene_work->coli.contacts;
            for (i = 0; i < game_scene_work->coli.num_contacts; i++, rec++) {
                if (rec->flags && rec != best) {
                    ctx->cur->masks[game_scene_work->coli.contact_ids[i]] &= 0xFFFFFFF;
                }
            }
        }
    }
    result = 0;
    if ((flags & 5) == 5) {
        if (game_scene_work->coli.hits[1].flags || game_scene_work->coli.hits[2].flags) {
            rec = &game_scene_work->coli.hits[1];
            i = 0;
            if (!rec->flags) {
                i = 1;
                rec++;
                if (!rec->flags) {
                    i = 2;
                    rec++;
                }
            }
            best = rec;
            for (; i < 2; i++, rec++) {
                if (rec->flags && rec->t < best->t) best = rec;
            }
            game_scene_work->coli.hits[3] = *best;
            result = 1;
        }
    } else if ((flags & 1) && game_scene_work->coli.hits[1].flags) {
        game_scene_work->coli.hits[3] = game_scene_work->coli.hits[1];
        result = 1;
    } else if ((flags & 4) && game_scene_work->coli.hits[2].flags) {
        game_scene_work->coli.hits[3] = game_scene_work->coli.hits[2];
        result = 1;
    }
    return result;
}
#undef GAME_MAIN_REL_STCOLI_TYPES_H
#undef GAME_VEC3_H
/* fzgx:end coli_sweep_road */

/* fzgx:begin coli_calc_road_frames */
/* one 12-byte entry of the table at stcoli_data->segments */

/* one of the five 0x48-byte result slots */

/* local view of the collision work area at [game_scene_work]; the track query's area starts at +0x1B0 */

void coli_calc_road_frames(s32 index, f32 ratio, void *curve_cache) {
    CourseSegment *table;
    CourseCheckpoint *rec;
    void *node;
    f32 pos;
    f32 *p;
    Vec3 scale;
    s32 i;

    table = stcoli_data->segments;
    rec = table[index].checkpoints;
    node = table[index].track;
    pos = rec->curve_start + (ratio * (rec->curve_end - rec->curve_start));
    game_scene_work->coli.node_flags = 0;
    game_scene_work->coli.branch_record_count = 0;
    game_scene_work->coli.num_volumes = 0;
    game_scene_work->coli.surface_flags = 0;
    game_scene_work->coli.probes[0].m_search = 0;
    game_scene_work->coli.num_contacts = 0;
    for (i = 0; i < 5; i++) {
        ColiContact *r = &game_scene_work->coli.hits[i];
        r->flags = 0;
        r->t = -1.0f;
    }
    game_scene_work->coli.radius = 2.0f;
    game_scene_work->coli.half_width = 0.0f;
    mathutil_mtxA_from_identity();
    /* filled through a pointer: retail computes &scale before the call's other arguments */
    p = &scale.x;
    for (i = 0; i < 3; i++) {
        p[i] = 1.0f;
    }
    game_scene_work->coli.branch = 1;
    coli_calc_node_frames((void *)node, (void *)&scale, (void *)curve_cache, pos);
    game_scene_work->coli.branch_record_count++;
    game_scene_work->coli.branch_count = game_scene_work->coli.branch_record_count > 1 ? game_scene_work->coli.branch_record_count - 1 : game_scene_work->coli.branch_record_count;
}
/* fzgx:end coli_calc_road_frames */

/* fzgx:begin coli_find_nearest_branch */
s32 coli_find_nearest_branch(Vec3 *pos)
{
    ColiState *obj = &game_scene_work->coli;
    s32 best;
    f32 bd, d;
    s32 i;

    if (obj->branch_record_count <= 1) {
        best = 0;
    } else {
        bd = mathutil_vec_distance_sq(pos, &obj->probes[1].pos);
        best = 1;
        for (i = 2; i < obj->branch_record_count; i++) {
            d = mathutil_vec_distance_sq(pos, &obj->probes[i].pos);
            if (bd > d) {
                best = i;
                bd = d;
            }
        }
    }
    return best;
}
/* fzgx:end coli_find_nearest_branch */

/* fzgx:begin coli_is_sect_range_joined_within */
int coli_is_sect_range_joined_within(int a, int b, int count, f32 threshold) {
    int end;
    int span;
    int j;
    int found;
    int result;
    CourseSegment *first;
    CourseSegment *last;
    f32 delta;

    if (a == b) {
        return 1;
    }
    if (a > b) {
        int swap_index = a;
        a = b;
        b = swap_index;
    }

    span = b - a;
    {
        int diff = count - span;
        if (diff < span) {
            int swap_index = a;
            a = b;
            b = swap_index;
            span = diff;
        }
    }

    first = &stcoli_data->segments[a];
    last = &stcoli_data->segments[b];
    if (threshold > 0.0f) {
        delta = last->checkpoints->track_start - first->checkpoints->track_end;
        if (delta < 0.0f) {
            delta += *stcoli_data->length;
        }
        if (delta > threshold) {
            return 0;
        }
    }

    b = a + 1;
    end = count - 1;
    found = 0;
    for (j = 0; j < span; j++) {
        if (b > end) {
            b = 0;
        }
        if (!stcoli_data->segments[a].checkpoints->joins_next) {
            break;
        }
        a = b;
        found++;
        b++;
    }

    result = 0;
    if (span == 0 || found >= span) {
        result = 1;
    }
    return result;
}
/* fzgx:end coli_is_sect_range_joined_within */

/* fzgx:begin coli_is_sect_range_joined */
#if VERSION == VERSION_JPN
/* GFZJ01 has no 0x8b special case here: this slot is a thin wrapper over coli_is_sect_range_joined_within. */
int coli_is_sect_range_joined(int current, int next, int limit) {
    return coli_is_sect_range_joined_within(current, next, limit, 0.0f);
}
#else
int coli_is_sect_range_joined(int current, int next, int limit) {
    int end;
    int count;
    int span;
    int result;

    if (current == next) {
        return 1;
    }

    if (current > next) {
        int swap_index = current;
        current = next;
        next = swap_index;
    }

    span = next - current;
    {
        int diff = limit - span;
        if (diff < span) {
            current = next;
            span = diff;
        }
    }

    next = current + 1;
    count = 0;
    end = limit - 1;

    while (count < span) {
        if (next > end) {
            next = 0;
        }

        if (!stcoli_data->segments[current].checkpoints->joins_next) {
            break;
        }
        if (current == 0x8b && stage_get_course_id() == 3) {
            break;
        }
        current = next;
        count++;
        next++;
    }

    result = 0;
    if (span == 0 || count >= span) {
        result = 1;
    }
    return result;
}
#endif
/* fzgx:end coli_is_sect_range_joined */

/* fzgx:begin coli_collect_node_flags */
void coli_collect_node_flags(Node *node, u32 *acc) {
    Node *root;
    s32 child_idx;
    Node *child;
    Node *grandchild;
    s32 grandchild_idx;
    Node *great_grandchild;
    s32 great_grandchild_idx;
    Node *fourth_level;
    s32 fourth_level_idx;
    Node *fifth_level;
    s32 fifth_level_idx;
    Node *sixth_level;
    s32 sixth_level_idx;
    Node *seventh_level;
    s32 seventh_level_idx;
    Node *eighth_level;
    s32 eighth_level_idx;
    Node *ninth_level;
    s32 ninth_level_idx;

    root = node;
    *acc |= root->flags;
    if (root->count > 0) {
        child_idx = 0;
        child = root->children;
        while (child_idx < root->count) {
            *acc |= child->flags;
            if (child->count > 0) {
                grandchild = child->children;
                grandchild_idx = 0;
                while (grandchild_idx < child->count) {
                    *acc |= grandchild->flags;
                    if (grandchild->count > 0) {
                        great_grandchild = grandchild->children;
                        great_grandchild_idx = 0;
                        while (great_grandchild_idx < grandchild->count) {
                            *acc |= great_grandchild->flags;
                            if (great_grandchild->count > 0) {
                                fourth_level = great_grandchild->children;
                                fourth_level_idx = 0;
                                while (fourth_level_idx < great_grandchild->count) {
                                    *acc |= fourth_level->flags;
                                    if (fourth_level->count > 0) {
                                        fifth_level = fourth_level->children;
                                        fifth_level_idx = 0;
                                        while (fifth_level_idx < fourth_level->count) {
                                            *acc |= fifth_level->flags;
                                            if (fifth_level->count > 0) {
                                                sixth_level = fifth_level->children;
                                                sixth_level_idx = 0;
                                                while (sixth_level_idx < fifth_level->count) {
                                                    *acc |= sixth_level->flags;
                                                    if (sixth_level->count > 0) {
                                                        seventh_level = sixth_level->children;
                                                        seventh_level_idx = 0;
                                                        while (seventh_level_idx < sixth_level->count) {
                                                            *acc |= seventh_level->flags;
                                                            if (seventh_level->count > 0) {
                                                                eighth_level = seventh_level->children;
                                                                eighth_level_idx = 0;
                                                                while (eighth_level_idx < seventh_level->count) {
                                                                    *acc |= eighth_level->flags;
                                                                    if (eighth_level->count > 0) {
                                                                        ninth_level = eighth_level->children;
                                                                        ninth_level_idx = 0;
                                                                        while (ninth_level_idx < eighth_level->count) {
                                                                            coli_collect_node_flags(ninth_level, acc);
                                                                            ninth_level_idx++;
                                                                            ninth_level++;
                                                                        }
                                                                    }
                                                                    eighth_level_idx++;
                                                                    eighth_level++;
                                                                }
                                                            }
                                                            seventh_level_idx++;
                                                            seventh_level++;
                                                        }
                                                    }
                                                    sixth_level_idx++;
                                                    sixth_level++;
                                                }
                                            }
                                            fifth_level_idx++;
                                            fifth_level++;
                                        }
                                    }
                                    fourth_level_idx++;
                                    fourth_level++;
                                }
                            }
                            great_grandchild_idx++;
                            great_grandchild++;
                        }
                    }
                    grandchild_idx++;
                    grandchild++;
                }
            }
            child_idx++;
            child++;
        }
    }
}
/* fzgx:end coli_collect_node_flags */

/* fzgx:begin coli_is_sect_range_without_cylinder_change */
int coli_is_sect_range_without_cylinder_change(int a, int b, int c) {
    int count;
    int i;
    int end;
    CourseSegment *last;
    CourseSegment *entry;
    u32 fa;
    u32 fb;
    int result;

    if (a == b) {
        return 1;
    }
    if (a > b) {
        int swap_index = a;
        a = b;
        b = swap_index;
    }
    count = b - a;
    i = c - count;
    if (i < count) {
        a = b;
        count = i;
    }
    b = a + 1;
    end = c;
    end = end - 1;
    last = stcoli_data->segments + a;
    i = 0;
    while (i < count) {
        if (b > end) {
            b = 0;
        }
        entry = stcoli_data->segments + b;
        fb = 0;
        fa = 0;
        coli_collect_node_flags( (Node *)(last->track), &fa);
        coli_collect_node_flags( (Node *)(entry->track), &fb);
        if ((fa & 0x01000000) != 0 && (fb & 0x00800000) != 0) {
            break;
        }
        if ((fb & 0x01000000) != 0 && (fa & 0x00800000) != 0) {
            break;
        }
        last = entry;
        i++;
        b++;
    }
    result = 0;
    if (count == 0 || i >= count) {
        result = 1;
    }
    return result;
}
/* fzgx:end coli_is_sect_range_without_cylinder_change */

/* fzgx:begin coli_is_branch_count_monotonic */
int coli_is_branch_count_monotonic(int first, int second, int count, int no_rise) {
    int steps;
    int span;
    int limit;
    int j;
    int swap_index;
    CourseSegment *current_entry;
    CourseSegment *candidate;
    int result;

    if (first == second) {
        return 1;
    }

    if (first > second) {
        swap_index = first;
        first = second;
        second = swap_index;
    }

    span = second - first;
    limit = count - span;
    if (limit < span) {
        first = second;
        span = limit;
    }

    current_entry = &stcoli_data->segments[first];
    steps = 0;
    second = first + 1;
    limit = count;
    limit -= 1;
    j = span;

    while (j > 0) {
        if (second > limit) {
            second = 0;
        }

        candidate = &stcoli_data->segments[second];
        if (no_rise) {
            if (current_entry->checkpoint_count < candidate->checkpoint_count) {
                break;
            }
        } else if (current_entry->checkpoint_count > candidate->checkpoint_count) {
            break;
        }

        current_entry = candidate;
        steps++;
        second++;
        j--;
    }

    result = 0;
    if (span == 0 || steps >= span) {
        result = 1;
    }
    return result;
}
/* fzgx:end coli_is_branch_count_monotonic */

/* fzgx:begin coli_is_sect_range_without_split */
// coli_is_sect_range_without_split: main_rel .text:0x000181CC size 0x24

// Wrapper function that passes first three arguments through and sets fourth to 1

int coli_is_sect_range_without_split(int a, int b, int c) {
    return coli_is_branch_count_monotonic(a, b, c, 1);
}
/* fzgx:end coli_is_sect_range_without_split */

/* fzgx:begin coli_is_sect_range_without_merge */
int coli_is_sect_range_without_merge(int a, int b, int c) {
    return coli_is_branch_count_monotonic(a, b, c, 0);
}
/* fzgx:end coli_is_sect_range_without_merge */

/* fzgx:begin coli_apply_node_curves */
void coli_apply_node_curves(Entity *node, f32 *node_scale, CurveCache *curve_cache, f32 t) {
    Cfg *curves = node->curves;
    s32 *slot;
    f32 a;
    f32 b;
    f32 c;
    f32 r;

    if (curve_cache != 0) {
        slot = curve_cache->cursors[curve_cache->count];
        if (curve_cache->nodes[curve_cache->count] != node) {
            mem_util_set(curve_cache->cursors[curve_cache->count], 0, sizeof(curve_cache->cursors[0]));
        }
        if (curves->pos_x_keys != NULL) {
            a = bg_curve_eval_cursor(curves->pos_x_key_count, curves->pos_x_keys, slot, t);
        } else {
            a = node->pos_x;
        }
        if (curves->pos_y_keys != NULL) {
            b = bg_curve_eval_cursor(curves->pos_y_key_count, curves->pos_y_keys, slot + 1, t);
        } else {
            b = node->pos_y;
        }
        if (curves->pos_z_keys != NULL) {
            c = bg_curve_eval_cursor(curves->pos_z_key_count, curves->pos_z_keys, slot + 2, t);
        } else {
            c = node->pos_z;
        }
        if (0.0f != a || 0.0f != b || 0.0f != c) {
            mathutil_mtxA_translate_xyz(node_scale[0] * a, node_scale[1] * b, node_scale[2] * c);
        }
        if (curves->rot_x_keys != NULL) {
            a = bg_curve_eval_cursor(curves->rot_x_key_count, curves->rot_x_keys, slot + 3, t);
        } else {
            a = node->rxv;
        }
        if (curves->rot_y_keys != NULL) {
            b = bg_curve_eval_cursor(curves->rot_y_key_count, curves->rot_y_keys, slot + 4, t);
        } else {
            b = node->ryv;
        }
        if (curves->rot_z_keys != NULL) {
            c = bg_curve_eval_cursor(curves->rot_z_key_count, curves->rot_z_keys, slot + 5, t);
        } else {
            c = node->rzv;
        }
        if (0.0f != c) {
            if (((s32)(182.04445f * c) & 0xFFFF) != 0) {
                mathutil_mtxA_rotate_z((s16)(u16)(s32)(182.04445f * c));
            }
        }
        if (0.0f != b) {
            if (((s32)(182.04445f * b) & 0xFFFF) != 0) {
                mathutil_mtxA_rotate_y((s16)(u16)(s32)(182.04445f * b));
            }
        }
        if (0.0f != a) {
            if (((s32)(182.04445f * a) & 0xFFFF) != 0) {
                mathutil_mtxA_rotate_x((s16)(u16)(s32)(182.04445f * a));
            }
        }
        if (curves->scale_x_keys != NULL) {
            r = bg_curve_eval_cursor(curves->scale_x_key_count, curves->scale_x_keys, slot + 6, t);
        } else {
            r = node->fx;
        }
        node_scale[0] = node_scale[0] * r;
        if (curves->scale_y_keys != NULL) {
            r = bg_curve_eval_cursor(curves->scale_y_key_count, curves->scale_y_keys, slot + 7, t);
        } else {
            r = node->fy;
        }
        node_scale[1] = node_scale[1] * r;
        if (curves->scale_z_keys != NULL) {
            r = bg_curve_eval_cursor(curves->scale_z_key_count, curves->scale_z_keys, slot + 8, t);
        } else {
            r = node->fz;
        }
        node_scale[2] = node_scale[2] * r;
    } else {
        if (curves->pos_x_keys != NULL) {
            a = bg_curve_eval(t, curves->pos_x_key_count, curves->pos_x_keys);
        } else {
            a = node->pos_x;
        }
        if (curves->pos_y_keys != NULL) {
            b = bg_curve_eval(t, curves->pos_y_key_count, curves->pos_y_keys);
        } else {
            b = node->pos_y;
        }
        if (curves->pos_z_keys != NULL) {
            c = bg_curve_eval(t, curves->pos_z_key_count, curves->pos_z_keys);
        } else {
            c = node->pos_z;
        }
        if (0.0f != a || 0.0f != b || 0.0f != c) {
            mathutil_mtxA_translate_xyz(node_scale[0] * a, node_scale[1] * b, node_scale[2] * c);
        }
        if (curves->rot_x_keys != NULL) {
            b = bg_curve_eval(t, curves->rot_x_key_count, curves->rot_x_keys);
        } else {
            b = node->rxv;
        }
        if (curves->rot_y_keys != NULL) {
            a = bg_curve_eval(t, curves->rot_y_key_count, curves->rot_y_keys);
        } else {
            a = node->ryv;
        }
        if (curves->rot_z_keys != NULL) {
            c = bg_curve_eval(t, curves->rot_z_key_count, curves->rot_z_keys);
        } else {
            c = node->rzv;
        }
        if (0.0f != c) {
            if (((s32)(182.04445f * c) & 0xFFFF) != 0) {
                mathutil_mtxA_rotate_z((s16)(u16)(s32)(182.04445f * c));
            }
        }
        if (0.0f != a) {
            if (((s32)(182.04445f * a) & 0xFFFF) != 0) {
                mathutil_mtxA_rotate_y((s16)(u16)(s32)(182.04445f * a));
            }
        }
        if (0.0f != b) {
            if (((s32)(182.04445f * b) & 0xFFFF) != 0) {
                mathutil_mtxA_rotate_x((s16)(u16)(s32)(182.04445f * b));
            }
        }
        if (curves->scale_x_keys != NULL) {
            r = bg_curve_eval(t, curves->scale_x_key_count, curves->scale_x_keys);
        } else {
            r = node->fx;
        }
        node_scale[0] = node_scale[0] * r;
        if (curves->scale_y_keys != NULL) {
            r = bg_curve_eval(t, curves->scale_y_key_count, curves->scale_y_keys);
        } else {
            r = node->fy;
        }
        node_scale[1] = node_scale[1] * r;
        if (curves->scale_z_keys != NULL) {
            r = bg_curve_eval(t, curves->scale_z_key_count, curves->scale_z_keys);
        } else {
            r = node->fz;
        }
        node_scale[2] = node_scale[2] * r;
    }
    if (curve_cache != 0) {
        curve_cache->nodes[curve_cache->count] = node;
        if ((s32)curve_cache->count < 9) {
            curve_cache->count = curve_cache->count + 1;
        }
    }
}
/* fzgx:end coli_apply_node_curves */

/* fzgx:begin coli_enter_node */
#include "mathutil_lc.h"
void coli_enter_node(u32 flags, Motion *a, Vec3 *b, void *c, f32 d)
{
    ColiProbe *p;
    u32 mask;
    NodeCurves *cf;
    f64 magnitude;
    f32 scx;
    f32 height_scale;
    f32 ax;
    f32 ay;
    f32 sm;
    f32 px;

    p = (flags & 0x800000) ? &game_scene_work->coli.probes[game_scene_work->coli.branch_record_count] : NULL;
    mask = a->flags & 0x07E00C01;
    game_scene_work->coli.node_flags |= mask;
    if ((a->flags & 0x4000000) != 0) {
        SceneWork *m = game_scene_work;
        if (m->coli.branch == 1 || (m->coli.branch > 1 && m->coli.branch_record_count == 0)) {
            if (m->coli.branch_record_count < 3) {
                m->coli.branch_record_count = m->coli.branch_record_count + 1;
                if (p != 0) {
                    p[1].m_search = 0;
                    p++;
                }
            }
        }
    }
    if ((a->flags & 0x600000) == 0) {
        coli_apply_node_curves((void *)a, (void *)b, (void *)c, d);
        if (p != 0) {
            mathutil_mtxA_to_mtx((void *)p);
            p->scale = *b;
            /* Locked cache: the current matrix at LC_BASE is not a data symbol. */
            mathutil_mtxA_get_translate_vec(&mathutilData->mtxA[0][0], &p->pos);
            p->forward.x = -av_system_mathutil_data->mtxA[0][2];
            p->forward.y = -av_system_mathutil_data->mtxA[1][2];
            p->forward.z = -av_system_mathutil_data->mtxA[2][2];
            p->up.x = av_system_mathutil_data->mtxA[0][1];
            p->up.y = av_system_mathutil_data->mtxA[1][1];
            p->up.z = av_system_mathutil_data->mtxA[2][1];
        }
    }
    if ((a->flags & 0x400000) != 0) {
        cf = a->cfg;
        scx = (cf->pos_x_keys != NULL) ? bg_curve_eval(d, cf->pos_x_key_count, cf->pos_x_keys) : a->pos_x;
        scx = 2.0f * scx;
        height_scale = (cf->scale_y_keys != NULL) ? bg_curve_eval(d, cf->scale_y_key_count, cf->scale_y_keys) : a->scale_y;
{
    f32 bx;
        bx = b->x;
        sm = scx + height_scale;
        scx = scx * bx;
        magnitude = PPC_FABS(scx);
        ax = magnitude;
        magnitude = PPC_FABS(height_scale * b->y);
        ay = magnitude;
        px = bx * sm;
}
        game_scene_work->coli.capsule_flat_width = ax;
        game_scene_work->coli.capsule_diameter = ay;
        if (p != 0) {
            p->capsule_flat_width = ax;
            p->capsule_diameter = ay;
        }
    }
    if (p != 0) {
        p->m_search |= mask;
        if ((a->flags & 0x800000) != 0 && a->child_count == 1) {
            NodeCurves *child_curves = ((Src *)a->children)->curves;
            p->road_flat_width = b->x;
            p->hcylin = (child_curves->scale_y_keys != NULL) ? bg_curve_eval(d, child_curves->scale_y_key_count, child_curves->scale_y_keys) : ((Src *)a->children)->scale_y;
        } else if ((a->flags & 0x200000) == 0) {
            p->road_flat_width = (a->flags & 0x400000) ? px : b->x;
            p->hcylin = 1.0f;
        }
        if ((a->flags & 0x400000) != 0) {
            psvec_scale_add(&p->pos.x, &p->up.x, -0.5f * p->capsule_diameter, &p->floor_pos.x);
        } else if ((a->flags & 0x1800000) != 0) {
            psvec_scale_add(&p->pos.x, &p->up.x, -0.5f * b->y, &p->floor_pos.x);
        } else {
            p->floor_pos = p->pos;
        }
    }
}

/* fzgx:end coli_enter_node */

/* fzgx:begin coli_test_child_nodes */
void coli_test_child_nodes(void * end, void * start, u32 flags, struct ColiTestNode *node, struct ColiNodeScale *node_scale, int branch, void * ctx, void * curve_cache, f32 time, s32 sect) {
    struct ColiNodeScale saved;
    int i;
    struct ColiTestNode *entry;

    if (node->count > 0) {
        mathutil_mtxA_push();
        entry = node->entries;
        i = 0;
        while (i < node->count) {
            if (branch == 0 || entry->branch == 0 || entry->branch == branch) {
                if ((entry->flags & 0x2) == 0) {
                    saved = *node_scale;
                    mathutil_mtxA_peek();
                    coli_test_funcs[PPC_CNTLZW(entry->flags & 0x3FE0000)](end, start, flags, entry, node_scale, ctx, curve_cache, sect, time);
                    coli_test_child_nodes(end, start, flags, entry, node_scale, branch, ctx, curve_cache, time, sect);
                    *node_scale = saved;
                }
            }
            i++;
            entry++;
        }
        mathutil_mtxA_pop();
    }
}
/* fzgx:end coli_test_child_nodes */

/* fzgx:begin coli_calc_child_frames */
void coli_calc_child_frames(StcoliNode *node, StcoliVec *vec, void *curve_cache, f32 value) {
    StcoliVec saved;
    s32 i;
    StcoliNode *child;

    if (node->count > 0) {
        mathutil_mtxA_push();
        child = node->items;
        i = 0;
        while (i < node->count) {
            if ((child->flags & 0x1e0002) == 0) {
                saved = *vec;
                mathutil_mtxA_peek();
                coli_calc_node_frames(child, vec, curve_cache, value);
                *vec = saved;
            }
            i++;
            child++;
        }
        mathutil_mtxA_pop();
    }
}
/* fzgx:end coli_calc_child_frames */

/* fzgx:begin coli_test_no_road */
void coli_test_no_road(Vec3 *end, Vec3 *start, u32 flags, void *node, Vec3 *node_scale, void *ctx, void *curve_cache, s32 sect, f32 time) {
    coli_enter_node(flags, node, node_scale, curve_cache, time);
}
/* fzgx:end coli_test_no_road */

/* fzgx:begin coli_calc_node_frames */
void coli_calc_node_frames(StcoliNode *node, StcoliVec *vec, void *curve_cache, f32 value) {
    coli_enter_node(0x800000, (void *)node, (void *)vec, NULL, value);
    coli_calc_child_frames(node, vec, curve_cache, value);
}
/* fzgx:end coli_calc_node_frames */

/* fzgx:begin coli_test_road_wall */

#define fabsf(x) PPC_FABSF(x)

static inline int coli_road_wall_allowed(TrackQuery *ctx,
    struct RoadWallNode *wall, int id, int side)
{
    s32 index;
    s32 count;
    u32 needed;
    u32 flags;
    u32 mask;
    s32 other;
    s32 branch;
    if (ctx == 0) return 0;
    index = ctx->cur->count;
    count = ctx->prev->count;
    flags = ctx->prev->masks[index];
    if (count <= index) return 0;
    if (!coli_bit(flags, side)) return 0;
    mask = 0x03E00000;
    if (game_scene_work->coli.branch_count == count) mask |= 0xC00;
    needed = wall->flags & mask;
    other = ctx->prev->ids[index];
    if (needed == (needed & flags)) {
        if (ctx->prev->segments[index] == wall || coli_is_sect_range_joined_within(other, id, stcoli_data->segment_count, 200.0f)) {
            if (stage_get_course_id() == 0x10) {
                if (id >= 0x5F && id <= 0x79 && !(other >= 0x5F && other <= 0x79)) {
                    branch = game_scene_work->coli.branch;
                    if ((branch == 1 && side == 0) || (branch == 2 && side == 1)) return 0;
                }
                return 1;
            } else if (stage_get_course_id() == 0x1C) {
                if (id >= 0x74 && id <= 0x90) {
                    if (other < 0x74) {
                        branch = game_scene_work->coli.branch;
                        if ((branch == 1 && side == 1) || (branch == 2 && side == 0)) return 0;
                    }
                    if (other > 0x90) {
                        branch = game_scene_work->coli.branch;
                        if ((branch == 1 && side == 0) || (branch == 2 && side == 1)) return 0;
                    }
                    return 1;
                } else if (id >= 0xA8 && id <= 0xC6) {
                    if (other < 0xA8) {
                        branch = game_scene_work->coli.branch;
                        if ((branch == 1 && side == 0) || (branch == 2 && side == 1)) return 0;
                    }
                    if (other > 0xC6) {
                        branch = game_scene_work->coli.branch;
                        if ((branch == 1 && side == 1) || (branch == 2 && side == 0)) return 0;
                    }
                    return 1;
                }
                return 1;
            }
            return 1;
        }
    }
    return 0;
}

static inline void coli_road_wall_axis_x(Vec3 *out, f32 scale)
{
    f32 x, y, z;
    x = mathutilData->mtxA[0][0];
    y = mathutilData->mtxA[1][0];
    z = mathutilData->mtxA[2][0];
    x *= scale;
    y *= scale;
    z *= scale;
    out->x = x;
    out->y = y;
    out->z = z;
}

int coli_test_road_wall(Vec3 *end, Vec3 *start, Vec3 *end_local, Vec3 *start_local,
    struct RoadWallNode *wall, f32 *scale_x, TrackQuery *ctx,
    int sect, u32 *arg9_input, int arg10_input, f32 side)
{
    f32 half_side;
    f32 wall_x;
    int hit;
    u32 wall_index;
    u32 contact_flag;
    int check_height = arg10_input;
    u32 *side_mask = arg9_input;
    int end_beyond;
    f32 t;
    f32 limit;
    Vec3 position;
    Vec3 normal;
    union { f32 f; u32 u; } bits;
    s32 i;
    f32 half;
    f32 height;
    f32 width;
    ColiContact *contact;
    s32 *index_ptr;
    f32 depth;
    f32 scale;
    half_side = (0.5f * side);
    wall_x = 0.5f;
    if (side > 0.0f) {
        wall_x = -0.5f;
        wall_index = 0;
        contact_flag = 1024;
        limit = wall->left_height;
        end_beyond = wall_x >= end_local->x;
        hit = end_beyond && start_local->x >= wall_x;
    } else {
        wall_index = 1;
        contact_flag = 2048;
        limit = wall->right_height;
        end_beyond = wall_x <= end_local->x;
        hit = end_beyond && start_local->x <= wall_x;
    }
    if (hit) {
        t = (start_local->x + half_side) / (start_local->x - end_local->x);
        bits.f = t;
        if ((bits.u & 0x7F800000) != 0x7F800000 &&
            (!check_height || fabsf(start_local->y + (t * (end_local->y - start_local->y))) <= limit)) {
            hit = 1;
        } else {
            hit = 0;
        }
        *side_mask |= 0x80000000U >> wall_index;
    }
    if (!hit && end_beyond && coli_road_wall_allowed(ctx, wall, sect, wall_index)) {
        if (!check_height || fabsf(end_local->y) <= limit || fabsf(start_local->y) <= limit) {
            *side_mask |= 0x80000000U >> wall_index;
            t = 0.0f;
            hit = 1;
        }
    }
    if (hit) {
        mathutil_mtxA_tf_point_xyz(&position, *scale_x * (0.5f * -side),
            0.0f, 0.0f);
        if (game_scene_work->coli.num_volumes > 0) {
            mathutil_mtxA_push();
            half = 0.5f;
            for (i = 0; i < game_scene_work->coli.num_volumes; i++) {
                mathutil_mtxA_from_mtx((void *)&game_scene_work->coli.volumes[i].mtx);
                width = half * game_scene_work->coli.volumes[i].scale.x;
                height = game_scene_work->coli.volumes[i].height;
                mathutil_mtxA_tf_point((void *)((Vec3 *)&position), (void *)((Vec3 *)&game_scene_work->scratchVec));
                if (fabsf(game_scene_work->scratchVec.x) <= width - 0.1f &&
                    fabsf(game_scene_work->scratchVec.y) <= height) {
                    if (ctx != 0) ctx->cur->any = 1;
                    *side_mask &= ~(0x80000000U >> wall_index);
                    hit = 0;
                    break;
                }
            }
            mathutil_mtxA_pop();
        }
        if (hit) {
            coli_road_wall_axis_x(&normal, side);
            if (ctx != 0) {
                if (mathutil_vec_dot_prod(&ctx->prev->center_push, &normal) < 0.0f) {
                    *side_mask &= ~(0x80000000U >> wall_index);
                    hit = 0;
                }
            }
        }
        if (hit) {
            f32 zero;
            contact = &game_scene_work->coli.contacts[game_scene_work->coli.num_contacts];
            contact->flags = 0;
            contact->t = -1.0f;
            zero = 0.0f;
            index_ptr = &game_scene_work->coli.contact_ids[game_scene_work->coli.num_contacts++];
            contact->position = position;
            psvec_sub_scale_add(end, start, t, &position, &contact->point);
            contact->normal = normal;
            depth = (*scale_x * (side * (half_side + end_local->x))) - 0.5f;
            if (depth < zero) {
                scale = side * -depth;
                coli_road_wall_axis_x(&contact->correction, scale);
            } else {
                contact->correction.x = zero;
                contact->correction.y = zero;
                contact->correction.z = zero;
            }
            contact->t = t;
            contact->flags = contact_flag;
            contact->branch = game_scene_work->coli.branch;
            contact->sect = game_scene_work->coli.sect;
            contact->ratio = game_scene_work->coli.ratio;
            contact->link = ctx != 0 ? &ctx->cur->masks[ctx->cur->count] : 0;
            *index_ptr = ctx != 0 ? ctx->cur->count : 0;
        }
    }
    return hit;
}
#undef GAME_VEC3_H
#undef GAME_MAIN_REL_CAR_TEST_TYPES_H
#undef fabsf
/* fzgx:end coli_test_road_wall */

/* fzgx:begin coli_test_flat_road */
#define GAME_VEC3_H

#define LC ((f32 *)LC_BASE)

static inline int coli_flat_road_is_finite(f32 x)
{
    union { f32 f; u32 u; } bits;
    bits.f = x;
    return (bits.u & 0x7F800000) != 0x7F800000;
}

static inline int coli_flat_road_match(TrackQuery *ctx, Seg *seg, s32 id)
{
    s32 index;
    s32 count;
    u32 flags;
    u32 needed;
    if (ctx == NULL) return 0;
    index = ctx->cur->count;
    count = ctx->prev->count;
    flags = ctx->prev->masks[index];
    if (count <= index || !coli_bit(flags, 2)) {
        if (game_scene_work->coli.match_any_branch == 0) return 0;
        for (index = 0; index < count; index++) {
            flags = ctx->prev->masks[index];
            if (coli_bit(flags, 2)) break;
        }
        if (index >= count) return 0;
    }
    if (flags & 0x02A00000) flags |= 0x02A00000;
    needed = seg->flags & 0x03E00000;
    if (needed == (needed & flags)) {
        if (ctx->prev->segments[index] == seg ||
            coli_is_sect_range_joined_within(ctx->prev->ids[index], id, stcoli_data->segment_count, 200.0f)) {
            return 1;
        }
    }
    return 0;
}

static inline int coli_flat_road_allowed(TrackQuery *ctx, Seg *seg, s32 id)
{
    s32 index;
    s32 count;
    u32 needed;
    u32 flags;
    u32 mask;
    s32 other;
    if (ctx == NULL) return 0;
    index = ctx->cur->count;
    count = ctx->prev->count;
    flags = ctx->prev->masks[index];
    if (count <= index) return 0;
    if (!coli_bit(flags, 29)) return 0;
    mask = 0x03E00000;
    if (game_scene_work->coli.branch_count == count) mask |= 0xC00;
    needed = seg->flags & mask;
    other = ctx->prev->ids[index];
    if (needed == (needed & flags)) {
        if (ctx->prev->segments[index] == seg || coli_is_sect_range_joined_within(other, id, stcoli_data->segment_count, 200.0f)) {
            if (stage_get_course_id() == 0x10) return 1;
            if (stage_get_course_id() == 0x1C) {
                if (id >= 0x74 && id <= 0x90) return 1;
                if (id >= 0xA8 && id <= 0xC6) return 1;
                return 1;
            }
            return 1;
        }
    }
    return 0;
}

static inline void coli_flat_road_axis_y(Vec3 *out, f32 scale)
{
    f32 x, y, z;
    x = LC[1];
    y = LC[5];
    z = LC[9];
    x *= scale;
    y *= scale;
    z *= scale;
    out->x = x;
    out->y = y;
    out->z = z;
}

void coli_test_flat_road(Vec3 *end, Vec3 *start, u32 search_flags, Seg *seg, Vec3 *scale, TrackQuery *ctx, void *curve_cache, s32 id, f32 time)
{
    int has_ctx;
    u32 hit;
    u32 seen;
    Vec3 local_end;
    Vec3 local_start;
    Vec3 delta;
    Vec3 pt;
    Vec3 left_saved_end;
    Vec3 left_saved_start;
    Vec3 right_saved_end;
    Vec3 right_saved_start;
    Vec3 v;
    Vec3 delta2;
    u32 side_mask;
    ColiVolume *vol;
    ColiContact *up;
    ColiContact *down;
    s32 i;
    f32 half;
    f32 w;
    f32 t;
    f32 d;
    f32 sx;
    f32 sxb;
    f32 plane_t;
    f32 y;
    int sub;
    int sub2;
    s32 right;
    s32 left;
    int below;
    int in;
    int ok;
    ColiContact *c;

    side_mask = ~0x1FFFFFFFU;
    w = 0.5f;
    hit = 0;
    seen = 0;
    coli_enter_node(search_flags, (void *)seg, (void *)scale, (void *)curve_cache, time);
    has_ctx = 0;
    if (ctx != NULL && stage_get_course_id() != 8) has_ctx = 1;
    mathutil_mtxA_push();
    mathutil_mtxA_rigid_invert();
    vol = &game_scene_work->coli.volumes[game_scene_work->coli.num_volumes];
    vol->height = seg->left_height > seg->right_height ? seg->left_height : seg->right_height;
    vol->scale = *scale;
    mathutil_mtxA_to_mtx(vol);
    mathutil_mtxA_tf_point((void *)end, (void *)&local_end);
    if (game_scene_work->coli.num_contacts > 0) {
        half = 0.5f * scale->x;
        c = game_scene_work->coli.contacts;
        for (i = 0; i < game_scene_work->coli.num_contacts; i++, c++) {
            if (c->flags != 0) {
                mathutil_mtxA_tf_point((void *)&c->position, (void *)&game_scene_work->scratchVec);
                if (PPC_FABSF(game_scene_work->scratchVec.x) <= half - 0.1f) {
                    y = PPC_FABSF(game_scene_work->scratchVec.y);
                    if (y <= seg->left_height || y <= seg->right_height) {
                        if (ctx != NULL) {
                            ctx->cur->masks[game_scene_work->coli.contact_ids[i]] &= 0x3FFF3FFF;
                            if (c->flags & 0xC00) ctx->cur->any = 1;
                        }
                        c->flags = 0;
                    }
                }
            }
        }
    }
    local_end.x /= scale->x;
    mathutil_mtxA_tf_point((void *)start, (void *)&local_start);
    local_start.x /= scale->x;
    mathutil_mtxA_pop();
    left = search_flags & 4;
    right = left;
    up = &game_scene_work->coli.hits[1];
    down = &game_scene_work->coli.hits[0];
    if (ctx != NULL) {
        u32 flags = ctx->prev->wall_side_flags;
        if (flags & 0x8000) left = 0;
        if (flags & 0x4000) right = 0;
    }
    if (!(seg->flags & 0x400) && !(seg->flags & 0x800)) {
        w = 0.5f + game_scene_work->coli.half_width / scale->x;
        if ((-w > local_start.x && -w > local_end.x) || (w < local_start.x && w < local_end.x)) side_mask = 0;
        if (game_scene_work->coli.branch_count > 1 && local_end.y > 5.0f && local_start.y > 5.0f) side_mask &= ~0x20000000;
    }
    if (stage_get_course_id() == 3 && game_scene_work->coli.sect >= 0x7C && game_scene_work->coli.sect <= 0x8B &&
        local_end.y > 50.0f && local_start.y > 50.0f) {
        side_mask &= ~0x20000000;
    }
    if (local_end.x > 0.0f) right = 0;
    /* retail reloads local_end.x here */
    if (!(*(f32 *)&local_end > 0.0f)) left = 0;
    below = 0.0f >= local_end.y;
    if (below) side_mask &= ~0x20000000;
    in = coli_flat_road_match(ctx, seg, id);
    if (!((-w > local_start.x && -w > local_end.x) || (w < local_start.x && w < local_end.x))) {
        t = local_start.y / (local_start.y - local_end.y);
        if (local_start.y >= 0.0f && below && coli_flat_road_is_finite(t)) {
            seen |= 0x20000000;
            if (up->flags == 0 || t < up->t) hit = 0x20000000;
        } else if (local_start.y >= local_end.y) {
            if (t <= 1.0f && 0.0f <= t && coli_flat_road_is_finite(t)) {
                seen |= 0x20000000;
                if (up->flags == 0 || t < up->t) hit = 0x20000000;
            }
        } else if (has_ctx && !in) {
            if (t <= 1.0f && 0.0f <= t && coli_flat_road_is_finite(t)) {
                seen |= 0x02000000;
                if (down->flags == 0 || t < down->t) hit = 0x02000000;
            }
        }
    }
    if (in && below && !FLAG_BIT(hit, 29)) {
        seen |= 0x20000000;
        if (up->flags == 0) {
            hit = 0x20000000;
            t = 0.0f;
        }
    }
    if (has_ctx && hit == 0) {
        ok = in;
        if (!ok) ok = !(0.0f >= local_start.y);
        if (!ok || coli_flat_road_allowed(ctx, seg, id)) {
            if (!below) {
                seen |= 0x02000000;
                if (down->flags == 0) {
                    hit = 0x02000000;
                    t = 0.0f;
                }
            }
        }
    }
    if (hit != 0) {
        if (FLAG_BIT(hit, 25)) {
            c = down;
        } else {
            c = up;
        }
        psvec_sub_scale_add(&local_end, &local_start, t, &delta, &pt);
        if (PPC_FABSF(pt.x) <= w ||
            (!FLAG_BIT(hit, 25) && (search_flags & 0x02000000) && in &&
             ((pt.x > 0.0f && (seg->flags & 0x800) &&
               coli_bit(ctx->prev->masks[ctx->cur->count], 1)) ||
              (pt.x <= 0.0f && (seg->flags & 0x400) &&
               coli_bit(ctx->prev->masks[ctx->cur->count], 0))))) {
            psvec_sub_scale_add(end, start, t, &delta, &c->point);
            if (FLAG_BIT(hit, 25)) {
                c->normal.x = -av_system_mathutil_data->mtxA[0][1];
                c->normal.y = -av_system_mathutil_data->mtxA[1][1];
                c->normal.z = -av_system_mathutil_data->mtxA[2][1];
                d = -local_end.y;
                if (d < 0.0f) {
                    coli_flat_road_axis_y(&c->correction, d);
                } else {
                    c->correction.x = 0.0f;
                    c->correction.y = 0.0f;
                    c->correction.z = 0.0f;
                }
            } else {
                c->normal.x = av_system_mathutil_data->mtxA[0][1];
                c->normal.y = av_system_mathutil_data->mtxA[1][1];
                c->normal.z = av_system_mathutil_data->mtxA[2][1];
                d = -local_end.y;
                if (d > 0.0f) {
                    coli_flat_road_axis_y(&c->correction, d);
                } else {
                    c->correction.x = 0.0f;
                    c->correction.y = 0.0f;
                    c->correction.z = 0.0f;
                }
            }
            c->t = t;
            c->flags = 0x02000000;
            c->branch = game_scene_work->coli.branch;
            c->sect = game_scene_work->coli.sect;
            c->ratio = game_scene_work->coli.ratio;
            c->link = ctx != NULL ? &ctx->cur->masks[ctx->cur->count] : NULL;
        } else {
            hit = 0;
            seen = 0;
        }
        if (FLAG_BIT(hit, 25)) {
            hit = 0;
            side_mask = 0;
        }
    }
    if (seg->flags & 0x400) {
        sub = seg->flags & 0x1000;
        if (sub) {
            left_saved_end = local_end;
            left_saved_start = local_start;
            sx = scale->x;
            mathutil_mtxA_push();
            mathutil_mtxA_from_mtx(seg->wall_frame);
            mathutil_mtxA_push();
            mathutil_mtxA_rigid_invert();
            scale->x = seg->wall_frame->width;
            mathutil_mtxA_tf_point((void *)end, (void *)&local_end);
            local_end.x /= scale->x;
            mathutil_mtxA_tf_point((void *)start, (void *)&local_start);
            local_start.x /= scale->x;
            mathutil_mtxA_pop();
        }
        if (-w >= local_end.x) side_mask &= 0x7FFFFFFF;
        if (right) {
            if (coli_test_road_wall((void *)end, (void *)start, (void *)&local_end, (void *)&local_start, (void *)seg, (void *)&scale->x, (void *)ctx, id, (void *)&side_mask, !FLAG_BIT(hit, 29), 1.0f)) {
                hit |= 0x80000000;
            }
        }
        if (sub) {
            mathutil_mtxA_pop();
            local_end = left_saved_end;
            local_start = left_saved_start;
            scale->x = sx;
        }
    }
    if (seg->flags & 0x800) {
        sub2 = seg->flags & 0x2000;
        if (sub2) {
            right_saved_end = local_end;
            right_saved_start = local_start;
            sxb = scale->x;
            mathutil_mtxA_push();
            mathutil_mtxA_from_mtx(seg->wall_frame);
            mathutil_mtxA_push();
            mathutil_mtxA_rigid_invert();
            scale->x = seg->wall_frame->width;
            mathutil_mtxA_tf_point((void *)end, (void *)&local_end);
            local_end.x /= scale->x;
            mathutil_mtxA_tf_point((void *)start, (void *)&local_start);
            local_start.x /= scale->x;
            mathutil_mtxA_pop();
        }
        if (w <= local_end.x) side_mask &= ~0x40000000;
        if (left) {
            if (coli_test_road_wall((void *)end, (void *)start, (void *)&local_end, (void *)&local_start, (void *)seg, (void *)&scale->x, (void *)ctx, id, (void *)&side_mask, !FLAG_BIT(hit, 29), -1.0f)) {
                hit |= 0x40000000;
            }
        }
        if (sub2) {
            mathutil_mtxA_pop();
            local_end = right_saved_end;
            local_start = right_saved_start;
            scale->x = sxb;
        }
    }
    if ((search_flags & 0x01000000) && stage_get_course_id() == 0x26 && hit == 0) {
        if (!FLAG_BIT(side_mask, 29) && local_end.x > 0.0f) coli_test_roadside_slope((void *)end, (void *)start, (void *)seg, (void *)scale, local_end.x);
        if (!FLAG_BIT(side_mask, 31) && local_end.x <= 0.0f) coli_test_roadside_slope((void *)end, (void *)start, (void *)seg, (void *)scale, local_end.x);
    }
    if (((side_mask | hit) & ~0x1FFFFFFFU) == ~0x1FFFFFFFU && (search_flags & 0x01000004) == 0x01000004 &&
        game_scene_work->coli.sect == 0x6B && stage_get_course_id() == 1) {
        v = stcoli_data->segments[107].checkpoints->start;
        v.x -= 0.5f;
        if (end->x >= v.x) {
            plane_t = (start->x - v.x) / (start->x - end->x);
            if (!coli_flat_road_is_finite(plane_t)) plane_t = 0.0f;
            if (PPC_FABSF(start->y + (plane_t * (end->y - start->y)) - v.y) <= seg->left_height) {
                c = &game_scene_work->coli.contacts[game_scene_work->coli.num_contacts];
                c->flags = 0;
                c->t = -1.0f;
                game_scene_work->coli.num_contacts++;
                c->position = v;
                psvec_sub_scale_add(end, start, plane_t, &delta2, &c->point);
                vec_set_xyz(&c->normal, -1.0f, 0.0f, 0.0f);
                d = end->x - v.x;
                if (d > 0.0f) {
                    vec_set_xyz(&c->correction, -d - 0.5f, 0.0f, 0.0f);
                } else {
                    vec_set_xyz(&c->correction, 0.0f, 0.0f, 0.0f);
                }
                c->t = plane_t;
                c->flags = 0x400;
                c->branch = game_scene_work->coli.branch;
                c->sect = game_scene_work->coli.sect;
                c->ratio = game_scene_work->coli.ratio;
                c->link = ctx != NULL ? &ctx->cur->masks[ctx->cur->count] : NULL;
            }
        }
    }
    if (game_scene_work->coli.num_volumes < 3) game_scene_work->coli.num_volumes++;
    if (ctx != NULL) {
        u32 hit2 = hit & ~0x02000000;
        u32 seen2 = seen & ~0x02000000;
        ctx->cur->segments[ctx->cur->count] = seg;
        ctx->cur->widths[ctx->cur->count] = scale->x;
        ctx->cur->masks[ctx->cur->count] = seg->flags | (FLAG_BIT(hit, 25) ? 4 : 0);
        if (side_mask != 0 || hit2 != 0 || seen2 != 0) {
            ctx->cur->masks[ctx->cur->count] |= seen2 | (side_mask | hit2) | 0x10000000;
        }
        if (FLAG_BIT(hit2, 31)) {
            ctx->cur->masks[ctx->cur->count] &= ~0xC000;
            ctx->cur->masks[ctx->cur->count] |= 0x8000;
        } else if (FLAG_BIT(hit2, 30)) {
            ctx->cur->masks[ctx->cur->count] &= ~0xC000;
            ctx->cur->masks[ctx->cur->count] |= 0x4000;
        }
        ctx->cur->ids[ctx->cur->count] = id;
        if (ctx->cur->count < 3) ctx->cur->count++;
    }
}

#undef GAME_VEC3_H
#undef LC
/* fzgx:end coli_test_flat_road */

/* fzgx:begin coli_test_roadside_slope */
#define GAME_VEC3_H

#define LC ((f32 *)LC_BASE)

static inline int coli_roadside_slope_is_finite(f32 x)
{
    union { f32 f; u32 u; } bits;
    bits.f = x;
    return (bits.u & 0x7F800000) != 0x7F800000;
}

static inline void coli_roadside_slope_axis_y(Vec3 *out, f32 scale)
{
    f32 x, y, z;
    x = LC[1];
    y = LC[5];
    z = LC[9];
    x *= scale;
    y *= scale;
    z *= scale;
    out->x = x;
    out->y = y;
    out->z = z;
}


void coli_test_roadside_slope(Vec3 *end, Vec3 *start, RoadsideSlopeNode *node, f32 *scale_x, f32 local_x)
{
    ColiContact *c = &game_scene_work->coli.hits[4];
    s32 is_right = local_x > 0.0f;
    f32 height = end->y - av_system_mathutil_data->mtxA[1][3];
    Vec3 a;
    Vec3 b;
    Vec3 d;
    Vec3 out;
    f32 t;
    f32 y;
    u32 flags;

    mathutil_mtxA_push();
    if (is_right) {
        mathutil_mtxA_translate_x(0.5f * *scale_x);
        mathutil_mtxA_rotate_z(-0x31C7);
    } else {
        mathutil_mtxA_translate_xyz(-0.5f * *scale_x, node->left_height, 0.0f);
        mathutil_mtxA_rotate_z(-0xCCC);
    }
    mathutil_mtxA_push();
    mathutil_mtxA_rigid_invert();
    mathutil_mtxA_tf_point((void *)end, (void *)&a);
    mathutil_mtxA_tf_point((void *)start, (void *)&b);
    mathutil_mtxA_pop();
    if (height < -5.0f) {
        c->point = *start;
        c->normal.x = av_system_mathutil_data->mtxA[0][1];
        c->normal.y = av_system_mathutil_data->mtxA[1][1];
        c->normal.z = av_system_mathutil_data->mtxA[2][1];
        vec_set_xyz(&c->correction, 0.0f, 0.0f, 0.0f);
        c->t = 0.0f;
        c->flags |= 0x100;
        c->branch = game_scene_work->coli.branch;
        c->sect = game_scene_work->coli.sect;
        c->ratio = game_scene_work->coli.ratio;
        c->link = NULL;
    }
    if (0.0f >= a.y) {
        t = b.y / (b.y - a.y);
        if (!coli_roadside_slope_is_finite(t)) {
            t = 0.0f;
        }
        psvec_sub_vec3(&a, &b, &d);
        psvec_scale_add(&b, &d, t, &out);
        psvec_sub_vec3(end, start, &d);
        psvec_scale_add(start, &d, t, &c->point);
        c->normal.x = av_system_mathutil_data->mtxA[0][1];
        c->normal.y = av_system_mathutil_data->mtxA[1][1];
        c->normal.z = av_system_mathutil_data->mtxA[2][1];
        y = -a.y;
        if (y > 0.0f) {
            coli_roadside_slope_axis_y(&c->correction, y);
        } else {
            c->correction.x = 0.0f;
            c->correction.y = 0.0f;
            c->correction.z = 0.0f;
        }
        c->t = t;
        if (is_right) {
            if (height < -50.0f) {
                flags = 0x200;
            } else {
                flags = 0x800;
            }
        } else {
            flags = 0x400;
        }
        c->flags = flags;
        c->branch = game_scene_work->coli.branch;
        c->sect = game_scene_work->coli.sect;
        c->ratio = game_scene_work->coli.ratio;
        c->link = NULL;
    }
    mathutil_mtxA_pop();
}


#undef GAME_VEC3_H
#undef LC
/* fzgx:end coli_test_roadside_slope */

/* fzgx:begin coli_test_surface_strip */
typedef struct SurfaceCurveKey {
    u8 type[0x4];
    f32 time;
    u8 value_and_tangents[0xC];
} SurfaceCurveKey;

void coli_test_surface_strip(u32 end, void *pos, u32 flags, StcoliEntity *entity, f32 *out, u32 ctx, void *work, s32 index, f32 value) {
u32 shapes[9] = {0x24, 0x28, 0x2C, 0x30, 0x34, 0x38, 0x3C, 0x40, 0x44};
u32 counts[9] = {0x00, 0x04, 0x08, 0x0C, 0x10, 0x14, 0x18, 0x1C, 0x20};
Vec3 local;
u8 *cfg;
s32 i;
SurfaceCurveKey *shape;
f32 minV;
f32 maxV;
f32 t;
f32 width;
u32 n;
s32 empty;
if ((flags & 0x200000) != 0) {
empty = 1;
minV = main_float_max;
maxV = 0.0f;
cfg = entity->curves;
for (i = 0; i < 9; i++) {
shape = *(SurfaceCurveKey **)(cfg + shapes[i]);
if (shape != ((void *)0) ) {
t = shape->time;
n = *(u32 *)(cfg + counts[i]);
if (minV > t) {
minV = t;
}
t = shape[n - 1].time;
if (maxV < t) {
maxV = t;
}
empty = 0;
}
}
if (empty || (minV < value && value < maxV)) {
coli_apply_node_curves((void *)entity, (void *)out, (void *)work, value);
t = *out;
if (t < 0.0f) {
t = -t;
}
width = 2.5f + (0.5f * t);
mathutil_mtxA_rigid_inv_tf_point(pos, (void *)&local);
if (-5.0f < local.y && local.y < 10.0f) {
if (-width < local.x && local.x < width) {
game_scene_work->coli.surface_flags |= entity->flags & 0x1E0000;
}
}
}
}
}
/* fzgx:end coli_test_surface_strip */

/* fzgx:begin coli_test_modulated_road */
#define GAME_VEC3_H

#define LC ((f32 *)LC_BASE)

static inline int coli_modulated_road_is_finite(f32 x)
{
    union { f32 f; u32 u; } bits;
    bits.f = x;
    return (bits.u & 0x7F800000) != 0x7F800000;
}

static inline int coli_modulated_road_match(TrackQuery *ctx, ModulatedRoadNode *seg, s32 id)
{
    s32 index;
    s32 count;
    u32 flags;
    u32 needed;
    if (ctx == NULL) return 0;
    index = ctx->cur->count;
    count = ctx->prev->count;
    flags = ctx->prev->masks[index];
    if (count <= index || !coli_bit(flags, 2)) {
        if (game_scene_work->coli.match_any_branch == 0) return 0;
        for (index = 0; index < count; index++) {
            flags = ctx->prev->masks[index];
            if (coli_bit(flags, 2)) break;
        }
        if (index >= count) return 0;
    }
    if (flags & 0x02A00000) flags |= 0x02A00000;
    needed = seg->flags & 0x03E00000;
    if (needed == (needed & flags)) {
        if (ctx->prev->segments[index] == seg ||
            coli_is_sect_range_joined_within(ctx->prev->ids[index], id, stcoli_data->segment_count, 200.0f)) {
            return 1;
        }
    }
    return 0;
}

static inline int coli_modulated_road_allowed(TrackQuery *ctx, ModulatedRoadNode *seg, s32 id)
{
    s32 index;
    s32 count;
    u32 needed;
    u32 flags;
    u32 mask;
    s32 other;
    if (ctx == NULL) return 0;
    index = ctx->cur->count;
    count = ctx->prev->count;
    flags = ctx->prev->masks[index];
    if (count <= index) return 0;
    if (!coli_bit(flags, 29)) return 0;
    mask = 0x03E00000;
    if (game_scene_work->coli.branch_count == count) mask |= 0xC00;
    needed = seg->flags & mask;
    other = ctx->prev->ids[index];
    if (needed == (needed & flags)) {
        if (ctx->prev->segments[index] == seg || coli_is_sect_range_joined_within(other, id, stcoli_data->segment_count, 200.0f)) {
            if (stage_get_course_id() == 0x10) return 1;
            if (stage_get_course_id() == 0x1C) {
                if (id >= 0x74 && id <= 0x90) return 1;
                if (id >= 0xA8 && id <= 0xC6) return 1;
                return 1;
            }
            return 1;
        }
    }
    return 0;
}

static inline void coli_modulated_road_axis_y(Vec3 *out, f32 scale)
{
    f32 x, y, z;
    x = LC[1];
    y = LC[5];
    z = LC[9];
    x *= scale;
    y *= scale;
    z *= scale;
    out->x = x;
    out->y = y;
    out->z = z;
}


void coli_test_modulated_road(Vec3 *end, Vec3 *start, u32 search_flags, ModulatedRoadNode *seg, Vec3 *scale, TrackQuery *ctx, void *curve_cache, s32 id, f32 time)
{
    u32 hit;
    u32 seen;
    Vec3 local_end;
    Vec3 local_start;
    Vec3 delta;
    Vec3 pt;
    u32 side_mask;
    ColiVolume *vol;
    ColiContact *up;
    ColiContact *down;
    f32 lift2;
    s32 i;
    f32 half;
    f32 h;
    f32 first;
    f32 span;
    f32 place;
    f32 t;
    f32 d;
    f32 zero;
    f32 lift;
    f32 saved_end_y;
    f32 saved_start_y;
    f32 y;
    s32 left;
    s32 right;
    int below;
    int in;
    int has_ctx;
    int ok;

    if (stage_get_course_id() == 36 || stage_get_course_id() == 37) {
        coli_test_modulated_road_tilted_walls((void *)end, (void *)start, search_flags, (void *)seg, (void *)scale, (void *)ctx, (void *)curve_cache, id, time);
        return;
    }
    side_mask = ~0x1FFFFFFFU;
    hit = 0;
    seen = 0;
    coli_enter_node(search_flags, (void *)seg, (void *)scale, (void *)curve_cache, time);
    has_ctx = ctx != NULL;
    mathutil_mtxA_push();
    mathutil_mtxA_rigid_invert();
    vol = &game_scene_work->coli.volumes[game_scene_work->coli.num_volumes];
    vol->height = seg->left_height > seg->right_height ? seg->left_height : seg->right_height;
    vol->scale = *scale;
    mathutil_mtxA_to_mtx(vol);
    mathutil_mtxA_tf_point((void *)end, (void *)&local_end);
    if (game_scene_work->coli.num_contacts > 0) {
        ColiContact *c;

        half = 0.5f * scale->x;
        c = game_scene_work->coli.contacts;
        for (i = 0; i < game_scene_work->coli.num_contacts; i++, c++) {
            if (c->flags != 0) {
                mathutil_mtxA_tf_point((void *)&c->position, (void *)&game_scene_work->scratchVec);
                if (PPC_FABSF(game_scene_work->scratchVec.x) <= half - 0.1f) {
                    y = PPC_FABSF(game_scene_work->scratchVec.y);
                    if (y <= seg->left_height || y <= seg->right_height) {
                        if (ctx != NULL) {
                            ctx->cur->masks[game_scene_work->coli.contact_ids[i]] &= 0x3FFF3FFF;
                            if (c->flags & 0xC00) ctx->cur->any = 1;
                        }
                        c->flags = 0;
                    }
                }
            }
        }
    }
    local_end.x /= scale->x;
    mathutil_mtxA_tf_point((void *)start, (void *)&local_start);
    local_start.x /= scale->x;
    mathutil_mtxA_pop();
    {
        SegChild *child = seg->curves;
        BackgroundCurveKey *keys = child->pos_y_keys;
        if (keys != NULL) {
            first = keys[0].time;
            span = keys[child->pos_y_key_count - 1].time - first;
            if (search_flags & 0x80000) {
                place = 0.5f * (local_start.x + local_end.x);
            } else if (search_flags & 0x40000) {
                place = local_start.x;
            } else {
                place = local_end.x;
            }
            h = bg_curve_eval(first + ((0.5f + place) * span), child->pos_y_key_count, keys);
        } else {
            h = seg->pos_y;
        }
    }
    h *= scale->y;
    right = search_flags & 4;
    left = right;
    up = &game_scene_work->coli.hits[1];
    down = &game_scene_work->coli.hits[0];
    if (ctx != NULL) {
        u32 flags = ctx->prev->wall_side_flags;
        if (flags & 0x8000) right = 0;
        if (flags & 0x4000) left = 0;
    }
    if (local_end.x > 0.0f) left = 0;
    /* retail reloads local_end.x here */
    if (!(*(f32 *)&local_end > 0.0f)) right = 0;
    below = h >= local_end.y;
    if (below) side_mask &= ~0x20000000;
    in = coli_modulated_road_match(ctx, seg, id);
    if (!((-0.5f > local_start.x && -0.5f > local_end.x) || (0.5f < local_start.x && 0.5f < local_end.x))) {
        t = (local_start.y - h) / (local_start.y - local_end.y);
        if (local_start.y >= h && below && coli_modulated_road_is_finite(t)) {
            seen |= 0x20000000;
            if (up->flags == 0 || t < up->t) hit = 0x20000000;
        } else if (local_start.y >= local_end.y) {
            if (t <= 1.0f && 0.0f <= t && coli_modulated_road_is_finite(t)) {
                seen |= 0x20000000;
                if (up->flags == 0 || t < up->t) hit = 0x20000000;
            }
        } else if (has_ctx && !in) {
            if (t <= 1.0f && 0.0f <= t && coli_modulated_road_is_finite(t)) {
                seen |= 0x02000000;
                if (down->flags == 0 || t < down->t) hit = 0x02000000;
            }
        }
    }
    if (in && below && !FLAG_BIT(hit, 29)) {
        seen |= 0x20000000;
        if (up->flags == 0) {
            hit = 0x20000000;
            t = 0.0f;
        }
    }
    if (has_ctx && hit == 0) {
        ok = in;
        if (!ok) ok = !(h >= local_start.y);
        if (!ok || coli_modulated_road_allowed(ctx, seg, id)) {
            if (!below) {
                seen |= 0x02000000;
                if (down->flags == 0) {
                    hit = 0x02000000;
                    t = 0.0f;
                }
            }
        }
    }
    if (hit != 0) {
        ColiContact *c;

        if (FLAG_BIT(hit, 25)) {
            c = down;
        } else {
            c = up;
        }
        psvec_sub_scale_add(&local_end, &local_start, t, &delta, &pt);
        if (PPC_FABS(pt.x) <= 0.5 ||
            (!FLAG_BIT(hit, 25) && (search_flags & 0x02000000) && in &&
             ((pt.x > 0.0f && (seg->flags & 0x800) &&
               coli_bit(ctx->prev->masks[ctx->cur->count], 1)) ||
              (pt.x <= 0.0f && (seg->flags & 0x400) &&
               coli_bit(ctx->prev->masks[ctx->cur->count], 0))))) {
            psvec_sub_scale_add(end, start, t, &delta, &c->point);
            if (FLAG_BIT(hit, 25)) {
                zero = 0.0f;
                c->normal.x = -av_system_mathutil_data->mtxA[0][1];
                c->normal.y = -av_system_mathutil_data->mtxA[1][1];
                c->normal.z = -av_system_mathutil_data->mtxA[2][1];
                d = -(local_end.y - h);
                if (d < zero) {
                    coli_modulated_road_axis_y(&c->correction, d);
                } else {
                    c->correction.x = zero;
                    c->correction.y = zero;
                    c->correction.z = zero;
                }
            } else {
                zero = 0.0f;
                c->normal.x = av_system_mathutil_data->mtxA[0][1];
                c->normal.y = av_system_mathutil_data->mtxA[1][1];
                c->normal.z = av_system_mathutil_data->mtxA[2][1];
                d = -(local_end.y - h);
                if (d > zero) {
                    coli_modulated_road_axis_y(&c->correction, d);
                } else {
                    c->correction.x = zero;
                    c->correction.y = zero;
                    c->correction.z = zero;
                }
            }
            c->t = t;
            c->flags = 0x200000;
            c->branch = game_scene_work->coli.branch;
            c->sect = game_scene_work->coli.sect;
            c->ratio = game_scene_work->coli.ratio;
            c->link = ctx != NULL ? &ctx->cur->masks[ctx->cur->count] : NULL;
        } else {
            hit = 0;
            seen = 0;
        }
        if (FLAG_BIT(hit, 25)) {
            hit = 0;
            side_mask = 0;
        }
    }
    if (seg->flags & 0x400) {
        SegChild *child = seg->curves;
        mathutil_mtxA_push();
        saved_end_y = local_end.y;
        saved_start_y = local_start.y;
        lift = child->pos_y_keys != NULL ? child->pos_y_keys->value : seg->pos_y;
        lift *= scale->y;
        mathutil_mtxA_translate_y(lift);
        local_end.y -= lift;
        local_start.y -= lift;
        if (-0.5f >= local_end.x) side_mask &= 0x7FFFFFFF;
        if (left) {
            if (coli_test_road_wall((void *)end, (void *)start, (void *)&local_end, (void *)&local_start, (void *)seg, (void *)&scale->x, (void *)ctx, id, (void *)&side_mask, !FLAG_BIT(hit, 29), 1.0f)) {
                hit |= 0x80000000;
            }
        }
        mathutil_mtxA_pop();
        local_end.y = saved_end_y;
        local_start.y = saved_start_y;
    }
    if (seg->flags & 0x800) {
        SegChild *child = seg->curves;
        lift2 = child->pos_y_keys != NULL ? child->pos_y_keys[child->pos_y_key_count - 1].value : seg->pos_y;
        lift2 *= scale->y;
        mathutil_mtxA_translate_y(lift2);
        local_end.y -= lift2;
        local_start.y -= lift2;
        if (0.5f <= local_end.x) side_mask &= ~0x40000000;
        if (right) {
            if (coli_test_road_wall((void *)end, (void *)start, (void *)&local_end, (void *)&local_start, (void *)seg, (void *)&scale->x, (void *)ctx, id, (void *)&side_mask, !FLAG_BIT(hit, 29), -1.0f)) {
                hit |= 0x40000000;
            }
        }
    }
    if (game_scene_work->coli.num_volumes < 3) game_scene_work->coli.num_volumes++;
    if (ctx != NULL) {
        u32 hit2 = hit & ~0x02000000;
        u32 seen2 = seen & ~0x02000000;
        ctx->cur->segments[ctx->cur->count] = seg;
        ctx->cur->widths[ctx->cur->count] = scale->x;
        ctx->cur->masks[ctx->cur->count] = seg->flags | (FLAG_BIT(hit, 25) ? 4 : 0);
        if (side_mask != 0 || hit2 != 0 || seen2 != 0) {
            ctx->cur->masks[ctx->cur->count] |= seen2 | (side_mask | hit2) | 0x10000000;
        }
        if (FLAG_BIT(hit2, 31)) {
            ctx->cur->masks[ctx->cur->count] &= ~0xC000;
            ctx->cur->masks[ctx->cur->count] |= 0x8000;
        } else if (FLAG_BIT(hit2, 30)) {
            ctx->cur->masks[ctx->cur->count] &= ~0xC000;
            ctx->cur->masks[ctx->cur->count] |= 0x4000;
        }
        ctx->cur->ids[ctx->cur->count] = id;
        if (ctx->cur->count < 3) ctx->cur->count++;
    }
}

#undef GAME_VEC3_H
#undef LC
/* fzgx:end coli_test_modulated_road */

/* fzgx:begin coli_test_modulated_road_tilted_walls */
/* the current matrix (mtxA) lives in the locked cache */

#define MTXA ((f32(*)[4])LC_BASE)

/* retail evaluates the float argument first; the definition passes it through unnamed */

static inline int coli_tilted_walls_is_finite(f32 x)
{
    return (*(u32 *)&x & 0x7F800000) != 0x7F800000;
}

/* both points in the current frame, x divided by scale[0] */

static inline void coli_tilted_walls_to_local(Vec3 *a, Vec3 *b, Vec3 *pa,
    Vec3 *pb, f32 *scale)
{
    mathutil_mtxA_push();
    mathutil_mtxA_rigid_invert();
    mathutil_mtxA_tf_point((void *)a, (void *)pa);
    pa->x = pa->x / scale[0];
    mathutil_mtxA_tf_point((void *)b, (void *)pb);
    pb->x = pb->x / scale[0];
    mathutil_mtxA_pop();
}

static inline s16 coli_tilted_walls_slope_angle(TiltedWallCurves *cfg, f32 at, f32 *scale, f32 span)
{
    if (cfg->pos_y_keys != NULL) {
        f32 k = bg_curve_eval_slope(at, cfg->pos_y_key_count, cfg->pos_y_keys);
        return mathutil_atan(k * (scale[1] * span / scale[0]));
    }
    return 0;
}

static inline int coli_tilted_walls_match(TrackQuery *ctx, TiltedWallNode *wall, int id)
{
    s32 index;
    s32 count;
    u32 flags;
    u32 needed;

    if (ctx == NULL) {
        return 0;
    }
    index = ctx->cur->count;
    count = ctx->prev->count;
    flags = ctx->prev->masks[index];
    if (count <= index || !coli_bit(flags, 2)) {
        if (game_scene_work->coli.match_any_branch == 0) {
            return 0;
        }
        for (index = 0; index < count; index++) {
            flags = ctx->prev->masks[index];
            if (coli_bit(flags, 2)) {
                break;
            }
        }
        if (index >= count) {
            return 0;
        }
    }
    if (flags & 0x02A00000) {
        flags |= 0x02A00000;
    }
    needed = wall->flags & 0x03E00000;
    if (needed == (needed & flags)) {
        if (ctx->prev->segments[index] == wall ||
            coli_is_sect_range_joined_within(ctx->prev->ids[index], id, stcoli_data->segment_count, 200.0f)) {
            return 1;
        }
    }
    return 0;
}

static inline int coli_tilted_walls_allowed(TrackQuery *ctx, TiltedWallNode *wall, int id)
{
    s32 index;
    s32 count;
    u32 flags;
    u32 mask;
    u32 needed;
    s32 other;

    if (ctx == NULL) {
        return 0;
    }
    index = ctx->cur->count;
    count = ctx->prev->count;
    flags = ctx->prev->masks[index];
    if (count <= index) {
        return 0;
    }
    if (!coli_bit(flags, 29)) {
        return 0;
    }
    mask = 0x03E00000;
    if (game_scene_work->coli.branch_count == count) {
        mask |= 0xC00;
    }
    needed = wall->flags & mask;
    other = ctx->prev->ids[index];
    if (needed == (needed & flags) &&
        (ctx->prev->segments[index] == wall || coli_is_sect_range_joined_within(other, id, stcoli_data->segment_count, 200.0f))) {
        if (stage_get_course_id() == 0x10) {
            return 1;
        }
        if (stage_get_course_id() == 0x1C) {
            if (id >= 0x74 && id <= 0x90) {
                return 1;
            }
            if (id >= 0xA8 && id <= 0xC6) {
                return 1;
            }
            return 1;
        }
        return 1;
    }
    return 0;
}

static inline void coli_tilted_walls_axis_y(Vec3 *out, f32 depth)
{
    f32 x, y, z;
    x = MTXA[0][1];
    y = MTXA[1][1];
    z = MTXA[2][1];
    x *= depth;
    y *= depth;
    z *= depth;
    out->x = x;
    out->y = y;
    out->z = z;
}

static inline f32 coli_tilted_walls_first_pos_y(TiltedWallNode *wall)
{
    if (wall->curves->pos_y_keys != NULL) {
        return wall->curves->pos_y_keys[0].value;
    }
    return wall->pos_y;
}

static inline f32 coli_tilted_walls_last_pos_y(TiltedWallNode *wall)
{
    TiltedWallCurves *cfg = wall->curves;

    if (cfg->pos_y_keys != NULL) {
        return cfg->pos_y_keys[cfg->pos_y_key_count - 1].value;
    }
    return wall->pos_y;
}

void coli_test_modulated_road_tilted_walls(Vec3 *a, Vec3 *b, u32 flags, TiltedWallNode *wall, f32 *scale,
    TrackQuery *ctx, void *curve_cache, int id, f32 time)
{
    int ok;
    s32 use_own;
    u32 hit;
    u32 seen;
    ColiContact *contact1;
    ColiContact *contact0;
    s32 left;
    s32 right;
    s32 below;
    SceneWork *mgr;
    TiltedWallCurves *cfg;
    BackgroundCurveKey *keys;
    ColiContact *contact;
    Vec3 pa;
    Vec3 pb;
    Vec3 d;
    Vec3 p;
    s32 has_ctx;
    s32 inside;
    s32 side;
    s32 done_left;
    s32 done_right;
    u32 mask;
    s16 angle_left;
    s16 angle_right;
    f32 h;
    f32 at;
    f32 span;
    f32 start;
    f32 end;
    f32 t;
    f32 depth;
    u32 hit_rest;
    u32 seen_rest;

    use_own = 0;
    if (game_scene_work->coli.ctx != NULL && (flags & 0x01800000) == 0) {
        use_own = 1;
    }
    mask = ~0x1FFFFFFFU;
    hit = 0;
    seen = 0;
    coli_enter_node(flags, (void *)wall, (void *)scale, (void *)curve_cache, time);
    has_ctx = ctx != NULL;
    if (wall->curves->pos_y_keys != NULL) {
        keys = wall->curves->pos_y_keys;
        start = keys[0].time;
        end = keys[wall->curves->pos_y_key_count - 1].time;
        span = end - start;
    }
    done_right = 0;
    mgr = game_scene_work;
    done_left = 0;
    angle_left = 0;
    contact1 = &mgr->coli.hits[1];
    angle_right = 0;
    contact0 = &mgr->coli.hits[0];
    coli_tilted_walls_to_local(a, b, &pa, &pb, scale);

    left = (flags & 4) && (wall->flags & 0x400);
    right = (flags & 4) && (wall->flags & 0x800);
    side = pa.x > 0.0f;
    if (side) {
        left = 0;
    }
    if (!side) {
        right = 0;
    }

    cfg = wall->curves;
    keys = cfg->pos_y_keys;
    if (keys != NULL) {
        if (flags & 0x80000) {
            at = 0.5f * (pb.x + pa.x);
        } else if (flags & 0x40000) {
            at = pb.x;
        } else {
            at = pa.x;
        }
        at = start + ((0.5f + at) * span);
        if (end < at) {
            h = keys[cfg->pos_y_key_count - 1].value + (keys[cfg->pos_y_key_count - 1].tanIn * (at - end));
        } else {
            h = bg_curve_eval(at, cfg->pos_y_key_count, keys);
        }
    } else {
        h = wall->pos_y;
    }
    h *= scale[1];
    below = h >= pa.y;
    if (below) {
        mask &= ~0x20000000;
    }

    ok = coli_tilted_walls_match(use_own ? game_scene_work->coli.ctx : ctx, wall, id);

    if (!((-0.5f > pb.x && -0.5f > pa.x) || (0.5f < pb.x && 0.5f < pa.x))) {
        t = (pb.y - h) / (pb.y - pa.y);
        if (pb.y >= h && below && coli_tilted_walls_is_finite(t)) {
            seen |= 0x20000000;
            if (contact1->flags == 0 || t < contact1->t) {
                hit = 0x20000000;
            }
        } else if (pb.y >= pa.y) {
            if (t <= 1.0f && 0.0f <= t && coli_tilted_walls_is_finite(t)) {
                seen |= 0x20000000;
                if (contact1->flags == 0 || t < contact1->t) {
                    hit = 0x20000000;
                }
            }
        } else if (has_ctx && !ok && t <= 1.0f && 0.0f <= t && coli_tilted_walls_is_finite(t)) {
            seen |= 0x02000000;
            if (contact0->flags == 0 || t < contact0->t) {
                hit = 0x02000000;
            }
        }
    }

    if (ok && below && !FLAG_BIT(hit, 29)) {
        seen |= 0x20000000;
        if (contact1->flags == 0) {
            hit = 0x20000000;
            t = 0.0f;
        }
    }
    if (has_ctx && hit == 0) {
        s32 blocked = ok;
        if (!blocked) {
            blocked = !(h >= pb.y);
        }
        if (!blocked || coli_tilted_walls_allowed(ctx, wall, id)) {
            if (!below) {
                seen |= 0x02000000;
                if (contact0->flags == 0) {
                    hit = 0x02000000;
                    t = 0.0f;
                }
            }
        }
    }

    if (hit != 0) {
        if (FLAG_BIT(hit, 25)) {
            contact = contact0;
        } else {
            contact = contact1;
        }
        psvec_sub_scale_add(&pa, &pb, t, &d, &p);
        inside = PPC_FABS(p.x) <= 0.5;
        if (inside ||
            (ok &&
             ((!use_own && !FLAG_BIT(hit, 25) && (flags & 0x02000000) &&
               ((p.x > 0.0f && right && coli_bit(ctx->prev->masks[ctx->cur->count], 1)) ||
                (p.x <= 0.0f && left && coli_bit(ctx->prev->masks[ctx->cur->count], 0)))) ||
              (use_own &&
               ((p.x > 0.0f && right && coli_bit(game_scene_work->coli.ctx->cur->masks[0], 1)) ||
                (p.x <= 0.0f && left && coli_bit(game_scene_work->coli.ctx->cur->masks[0], 0))))))) {
            psvec_sub_scale_add(a, b, t, &d, &contact->point);
            if (!inside) {
                mathutil_mtxA_push();
                if (p.x > 0.0f) {
                    done_right = 1;
                    angle_right = coli_tilted_walls_slope_angle(wall->curves, main_float_max, scale, span);
                    if (angle_right != 0) {
                        mathutil_mtxA_rotate_z(angle_right);
                    }
                } else {
                    done_left = 1;
                    angle_left = coli_tilted_walls_slope_angle(wall->curves, 0.0f, scale, span);
                    if (angle_left != 0) {
                        mathutil_mtxA_rotate_z(angle_left);
                    }
                }
            }
            if (FLAG_BIT(hit, 25)) {
                contact->normal.x = -av_system_mathutil_data->mtxA[0][1];
                contact->normal.y = -av_system_mathutil_data->mtxA[1][1];
                contact->normal.z = -av_system_mathutil_data->mtxA[2][1];
                depth = -(pa.y - h);
                if (depth < 0.0f) {
                    coli_tilted_walls_axis_y(&contact->correction, depth);
                } else {
                    contact->correction.x = 0.0f;
                    contact->correction.y = 0.0f;
                    contact->correction.z = 0.0f;
                }
            } else {
                contact->normal.x = av_system_mathutil_data->mtxA[0][1];
                contact->normal.y = av_system_mathutil_data->mtxA[1][1];
                contact->normal.z = av_system_mathutil_data->mtxA[2][1];
                depth = -(pa.y - h);
                if (depth > 0.0f) {
                    coli_tilted_walls_axis_y(&contact->correction, depth);
                } else {
                    contact->correction.x = 0.0f;
                    contact->correction.y = 0.0f;
                    contact->correction.z = 0.0f;
                }
            }
            if (!inside) {
                mathutil_mtxA_pop();
            }
            contact->t = t;
            contact->flags = 0x200000;
            contact->branch = game_scene_work->coli.branch;
            contact->sect = game_scene_work->coli.sect;
            contact->ratio = game_scene_work->coli.ratio;
            contact->link = ctx != NULL ? &ctx->cur->masks[ctx->cur->count] : NULL;
            if (use_own) {
                right = 0;
                left = 0;
            }
        } else {
            hit = 0;
            seen = 0;
        }
        if (FLAG_BIT(hit, 25)) {
            hit = 0;
            mask = 0;
        }
    }

    if (left) {
        f32 dy;
        f32 dx0;
        f32 dx1;

        t = coli_tilted_walls_first_pos_y(wall);
        if (!done_left) {
            angle_left = coli_tilted_walls_slope_angle(wall->curves, 0.0f, scale, span);
        }
        mathutil_mtxA_push();
        dy = t * scale[1];
        mathutil_mtxA_translate_y(dy);
        dx0 = -0.5f * scale[0];
        mathutil_mtxA_translate_x(dx0);
        if (angle_left != 0) {
            mathutil_mtxA_rotate_z(angle_left);
        }
        dx1 = 0.5f * scale[0];
        mathutil_mtxA_translate_x(dx1);
        coli_tilted_walls_to_local(a, b, &pa, &pb, scale);
        if (-0.5f >= pa.x) {
            mask &= ~0x80000000;
        }
        if (coli_test_road_wall((void *)a, (void *)b, (void *)&pa, (void *)&pb, (void *)wall, (void *)scale, (void *)ctx, id, (void *)&mask, !FLAG_BIT(hit, 29), 1.0f)) {
            hit |= 0x80000000;
        }
        mathutil_mtxA_pop();
    }

    if (right) {
        f32 dy;
        f32 dx0;
        f32 dx1;

        t = coli_tilted_walls_last_pos_y(wall);
        if (!done_right) {
            angle_right = coli_tilted_walls_slope_angle(wall->curves, main_float_max, scale, span);
        }
        mathutil_mtxA_push();
        dy = t * scale[1];
        mathutil_mtxA_translate_y(dy);
        dx0 = 0.5f * scale[0];
        mathutil_mtxA_translate_x(dx0);
        if (angle_right != 0) {
            mathutil_mtxA_rotate_z(angle_right);
        }
        dx1 = -0.5f * scale[0];
        mathutil_mtxA_translate_x(dx1);
        coli_tilted_walls_to_local(a, b, &pa, &pb, scale);
        if (0.5f <= pa.x) {
            mask &= ~0x40000000;
        }
        if (coli_test_road_wall((void *)a, (void *)b, (void *)&pa, (void *)&pb, (void *)wall, (void *)scale, (void *)ctx, id, (void *)&mask, !FLAG_BIT(hit, 29), -1.0f)) {
            hit |= 0x40000000;
        }
        mathutil_mtxA_pop();
    }

    if (ctx != NULL) {
        hit_rest = hit & ~0x02000000;
        seen_rest = seen & ~0x02000000;
        ctx->cur->segments[ctx->cur->count] = wall;
        ctx->cur->widths[ctx->cur->count] = scale[0];
        ctx->cur->masks[ctx->cur->count] = wall->flags | (FLAG_BIT(hit, 25) ? 4 : 0);
        if (mask != 0 || hit_rest != 0 || seen_rest != 0) {
            ctx->cur->masks[ctx->cur->count] |= seen_rest | (mask | hit_rest) | 0x10000000;
        }
        ctx->cur->ids[ctx->cur->count] = id;
        if (ctx->cur->count < 3) {
            ctx->cur->count++;
        }
    }
}

#undef MTXA
/* fzgx:end coli_test_modulated_road_tilted_walls */

/* fzgx:begin coli_test_cylinder_road */
static inline f32 dot2(Vec3 *a, Vec3 *b)
{
    return (a->x * b->x) + (a->y * b->y);
}

static inline int finite(f32 x)
{
    return ((*(u32 *)&x & 0x7F800000) - 0x7F800000) != 0;
}

static inline int allowed(TrackQuery *ctx, Segment *seg, s32 id, int side)
{
    s32 index;
    s32 count;
    u32 needed;
    u32 flags;
    u32 mask;
    s32 other;
    s32 branch;
    if (ctx == 0) return 0;
    index = ctx->cur->count;
    count = ctx->prev->count;
    flags = ctx->prev->masks[index];
    if (count <= index) return 0;
    if (!coli_bit(flags, side)) return 0;
    mask = 0x03E00000;
    if (game_scene_work->coli.branch_count == count) mask |= 0xC00;
    needed = seg->flags & mask;
    other = ctx->prev->ids[index];
    if (needed == (needed & flags) &&
        (ctx->prev->segments[index] == seg || coli_is_sect_range_joined_within(other, id, stcoli_data->segment_count, 200.0f))) {
        if (stage_get_course_id() == 0x10) {
            if (id >= 0x5F && id <= 0x79 && !(other >= 0x5F && other <= 0x79)) {
                branch = game_scene_work->coli.branch;
                if ((branch == 1 && side == 0) || (branch == 2 && side == 1)) return 0;
            }
            return 1;
        } else if (stage_get_course_id() == 0x1C) {
            if (id >= 0x74 && id <= 0x90) {
                if (other < 0x74) {
                    branch = game_scene_work->coli.branch;
                    if ((branch == 1 && side == 1) || (branch == 2 && side == 0)) return 0;
                }
                if (other > 0x90) {
                    branch = game_scene_work->coli.branch;
                    if ((branch == 1 && side == 0) || (branch == 2 && side == 1)) return 0;
                }
                return 1;
            } else if (id >= 0xA8 && id <= 0xC6) {
                if (other < 0xA8) {
                    branch = game_scene_work->coli.branch;
                    if ((branch == 1 && side == 0) || (branch == 2 && side == 1)) return 0;
                }
                if (other > 0xC6) {
                    branch = game_scene_work->coli.branch;
                    if ((branch == 1 && side == 1) || (branch == 2 && side == 0)) return 0;
                }
                return 1;
            }
            return 1;
        }
        return 1;
    }
    return 0;
}

void coli_test_cylinder_road(Vec3 *end, Vec3 *start, u32 flags, Segment *node, Vec3 *node_scale, TrackQuery *ctx, void *curve_cache,
    s32 sect, f32 time)
{
    Vec3 end_local;
    s32 test2;
    Vec3 start_local;
    Vec3 end_unscaled;
    Vec3 d;
    Vec3 p;
    u32 found;
    Vec3 scratch_vec;
    u32 crossed;
    s32 radial;
    s32 bit0;
    ColiContact *second;
    s32 circle;
    ColiContact *contact;
    s32 behind;
    s32 ok[2];
    s32 out;
    s16 angle;
    s16 course;
    u32 bit21;
    SceneWork *m;
    u32 mask;
    f32 sign;
    f32 t;
    f32 a;
    f32 b;
    f32 c;
    f32 root;
    f32 len2;
    f32 depth;
    f32 dist;

    mask = 0x20000000;
    found = 0;
    crossed = 0;
    coli_enter_node(flags, (void *)node, (void *)node_scale, (void *)curve_cache, time);
    bit0 = node->flags & 1;
    test2 = 0;
    if (ctx != 0 && bit0 == 0) test2 = 1;
    bit21 = flags & 0x200000;
    circle = 0;
    if (bit21 != 0 && PPC_FABS(node_scale->y / node_scale->x - 1.0f) < 0.01f) circle = 1;
    radial = circle;
    mathutil_mtxA_push();
    mathutil_mtxA_rigid_invert();
    mathutil_mtxA_tf_point(start, &start_local);
    if (circle) {
        if (bit0) {
            end_local.x = 0.0f;
            end_local.y = 0.0f;
            end_local.z = 0.0f;
        } else {
            len2 = (start_local.x * start_local.x) + (start_local.y * start_local.y);
            if (len2 < 1.0f) {
                radial = 0;
            } else {
                f32 r = mathutil_rsqrt(len2);
                end_local.x = start_local.x + (2000.0f * (start_local.x * r));
                end_local.y = start_local.y + (2000.0f * (start_local.y * r));
                end_local.z = 0.0f;
            }
        }
    }
    start_local.x /= node_scale->x;
    start_local.y /= node_scale->y;
    if (!radial) mathutil_mtxA_tf_point(end, &end_local);
    end_unscaled = end_local;
    end_local.x /= node_scale->x;
    end_local.y /= node_scale->y;
    mathutil_mtxA_pop();
    second = &game_scene_work->coli.hits[1];
    contact = &game_scene_work->coli.hits[0];
    sign = bit0 ? 1.0f : -1.0f;
    psvec_sub_vec3(&end_local, &start_local, &d);
    behind = !(sign * ((end_local.x * end_local.x) + (end_local.y * end_local.y) - 0.25f) >= 0.0f);
    if (behind) FLAG_CLEAR(mask, 29);
    ok[0] = allowed(ctx, node, sect, 2);
    a = dot2(&d, &d);
    b = dot2(&d, &start_local);
    c = dot2(&start_local, &start_local) - 0.25f;
    if ((b * b) - (a * c) >= 0.0f) {
        root = mathutil_sqrt((b * b) - (a * c));
        if (finite(root)) {
            root = sign * root;
            t = -(b + root) / a;
            if (0.0f <= t && t <= 1.0f && finite(t)) {
                crossed |= 0x20000000;
                if (second->flags == 0 || t < second->t) found = 0x20000000;
            }
            if (test2 && !ok[0] && !FLAG_BIT(found, 29)) {
                t = -(b - root) / a;
                if (0.0f <= t && t <= 1.0f && finite(t)) {
                    crossed |= 0x02000000;
                    if (contact->flags == 0 || t < contact->t) found = 0x02000000;
                }
            }
        }
    }
    if (ok[0] && behind && !FLAG_BIT(found, 29) && (flags & 0x02000000)) {
        crossed |= 0x20000000;
        if (second->flags == 0) {
            found = 0x20000000;
            t = 0.0f;
        }
    }
    out = ok[0];
    if (!out) out = sign * ((start_local.x * start_local.x) + (start_local.y * start_local.y) - 0.25f) >= 0.0f;
    if (test2 && found == 0 && (!out || (ok[1] = allowed(ctx, node, sect, 29))) && !behind && (flags & 0x02000000)) {
        crossed |= 0x02000000;
        if (contact->flags == 0) {
            found = 0x02000000;
            t = 0.0f;
        }
    }
    if (FLAG_BIT(found, 29) && !bit0 && (flags & 0x04000000) && !out) found &= ~0x20000000;
    if (found != 0) {
        psvec_scale_add(&start_local, &d, t, &p);
        if (FLAG_BIT(found, 25)) {
            sign = -sign;
            bit0 = !bit0;
            mask = 0;
            found = 0;
        } else {
            contact = second;
        }
        if (radial) {
            mathutil_mtxA_tf_point(&end_unscaled, &game_scene_work->scratchVec);
            psvec_sub_scale_add(&game_scene_work->scratchVec, start, t, &scratch_vec, &contact->point);
        } else {
            psvec_sub_scale_add(end, start, t, &scratch_vec, &contact->point);
        }
        contact->normal.x = scratch_vec.x = sign * p.x;
        contact->normal.y = scratch_vec.y = sign * p.y;
        contact->normal.z = scratch_vec.z = 0.0f;
        mathutil_mtxA_tf_vec(&contact->normal, &contact->normal);
        mathutil_vec_normalize_len(&contact->normal);
        depth = sign * (0.5f - mathutil_sqrt((end_local.x * end_local.x) + (end_local.y * end_local.y)));
        if (depth > 0.0f) {
            mathutil_vec_set_len(&scratch_vec, &scratch_vec, depth);
            scratch_vec.x *= node_scale->x;
            scratch_vec.y *= node_scale->y;
            mathutil_mtxA_tf_vec(&scratch_vec, &contact->correction);
        } else {
            contact->correction.x = 0.0f;
            contact->correction.y = 0.0f;
            contact->correction.z = 0.0f;
        }
        if (radial) {
            dist = coli_vec_distance(start, &contact->point);
            t = dist / coli_vec_distance(start, end);
            if (!finite(t)) t = 0.0f;
        }
        contact->t = t;
        contact->flags = bit0 ? 0x01000001 : 0x01000000;
        contact->branch = game_scene_work->coli.branch;
        contact->sect = game_scene_work->coli.sect;
        contact->ratio = game_scene_work->coli.ratio;
        contact->link = ctx != 0 ? &ctx->cur->masks[ctx->cur->count] : 0;
    }
    if (found != 0 && bit21 != 0) {
        course = stage_get_course_id();
        if (course == 0x21) {
            if ((game_scene_work->coli.sect >= 20 && game_scene_work->coli.sect <= 21) || (game_scene_work->coli.sect == 19 && 0.8f <= game_scene_work->coli.ratio) || (game_scene_work->coli.sect == 22 && 0.32f >= game_scene_work->coli.ratio)) {
                angle = mathutil_atan2(start_local.y, start_local.x);
                if (angle >= 0x1800 && angle <= 0x6800) game_scene_work->coli.surface_flags = 0x100000;
            } else {
                m = game_scene_work;
                if (game_scene_work->coli.branch == 2 && ((game_scene_work->coli.sect >= 38 && m->coli.sect <= 39) || (game_scene_work->coli.sect == 40 && 0.877f >= game_scene_work->coli.ratio))) {
                angle = mathutil_atan2(start_local.y, start_local.x);
                if (angle >= 0x1800 && angle <= 0x6800) game_scene_work->coli.surface_flags = 0x100000;
                }
            }
        } else if (course == 0x23) {
            if (game_scene_work->coli.sect >= 91 && game_scene_work->coli.sect <= 102) {
                u16 uangle = mathutil_atan2(start_local.y, start_local.x);
                if (uangle >= 0x6000 && uangle <= 0xA000) game_scene_work->coli.surface_flags = 0x100000;
            }
        }
    }
    if (ctx != 0) {
        u32 rest = crossed & ~0x02000000;
        ctx->cur->segments[ctx->cur->count] = node;
        ctx->cur->widths[ctx->cur->count] = node_scale->x;
        ctx->cur->masks[ctx->cur->count] = node->flags | (FLAG_BIT(crossed, 25) ? 4 : 0);
        if (mask != 0 || found != 0 || rest != 0) {
            ctx->cur->masks[ctx->cur->count] |= 0xF0000000;
        }
        ctx->cur->ids[ctx->cur->count] = sect;
        if (ctx->cur->count < 3) ctx->cur->count++;
    }
}
/* fzgx:end coli_test_cylinder_road */

/* fzgx:begin coli_test_open_cylinder_road */
static inline f32 coli_open_cylinder_dot_xy(Vec3 *a, Vec3 *b)
{
    return (a->x * b->x) + (a->y * b->y);
}

static inline int coli_open_cylinder_is_finite(f32 x)
{
    return ((*(u32 *)&x & 0x7F800000) - 0x7F800000) != 0;
}

static inline f32 coli_open_cylinder_scale_y(OpenCylinderNode *seg, f32 t)
{
    SegSrc *src = seg->children;
    return src->curves->scale_y_keys != NULL ? bg_curve_eval(t, src->curves->scale_y_key_count, src->curves->scale_y_keys) : src->scale_y;
}

static inline int coli_open_cylinder_allowed(TrackQuery *ctx, OpenCylinderNode *seg, s32 id, int side)
{
    s32 index;
    s32 count;
    u32 needed;
    u32 flags;
    u32 mask;
    s32 other;
    s32 branch;
    if (ctx == 0) return 0;
    index = ctx->cur->count;
    count = ctx->prev->count;
    flags = ctx->prev->masks[index];
    if (count <= index) return 0;
    if (!coli_bit(flags, side)) return 0;
    mask = 0x03E00000;
    if (game_scene_work->coli.branch_count == count) mask |= 0xC00;
    needed = seg->flags & mask;
    other = ctx->prev->ids[index];
    if (needed == (needed & flags) &&
        (ctx->prev->segments[index] == seg || coli_is_sect_range_joined_within(other, id, stcoli_data->segment_count, 200.0f))) {
        if (stage_get_course_id() == 0x10) {
            if (id >= 0x5F && id <= 0x79 && !(other >= 0x5F && other <= 0x79)) {
                branch = game_scene_work->coli.branch;
                if ((branch == 1 && side == 0) || (branch == 2 && side == 1)) return 0;
            }
            return 1;
        } else if (stage_get_course_id() == 0x1C) {
            if (id >= 0x74 && id <= 0x90) {
                if (other < 0x74) {
                    branch = game_scene_work->coli.branch;
                    if ((branch == 1 && side == 1) || (branch == 2 && side == 0)) return 0;
                }
                if (other > 0x90) {
                    branch = game_scene_work->coli.branch;
                    if ((branch == 1 && side == 0) || (branch == 2 && side == 1)) return 0;
                }
                return 1;
            } else if (id >= 0xA8 && id <= 0xC6) {
                if (other < 0xA8) {
                    branch = game_scene_work->coli.branch;
                    if ((branch == 1 && side == 0) || (branch == 2 && side == 1)) return 0;
                }
                if (other > 0xC6) {
                    branch = game_scene_work->coli.branch;
                    if ((branch == 1 && side == 1) || (branch == 2 && side == 0)) return 0;
                }
                return 1;
            }
            return 1;
        }
        return 1;
    }
    return 0;
}

void coli_test_open_cylinder_road(Vec3 *end, Vec3 *start, u32 flags, OpenCylinderNode *node, Vec3 *node_scale, TrackQuery *ctx, void *curve_cache,
    s32 sect, f32 time)
{
    Vec3 end_local;
    Vec3 start_local;
    Vec3 end_unscaled;
    Vec3 start_unscaled;
    Vec3 d;
    Vec3 p;
    Vec3 q;
    Vec3 scratch_vec;
    f32 sn;
    f32 cs;
    s32 test_back;
    ColiContact *target;
    s32 hit;
    s32 hit_inner;
    s32 radial;
    s32 edge;
    s32 outside;
    s32 flat;
    ColiContact *second;
    s32 circle;
    ColiContact *contact;
    s32 behind;
    s32 ok[2];
    f32 ratio;
    f32 sign;
    f32 radius;
    f32 half;
    f32 a;
    f32 b;
    f32 t;
    f32 c;
    f32 root;
    f32 len2;
    f32 depth;
    f32 dist;
    f32 y;
    f32 nx;
    f32 ny;

    radius = 0.5f;
    edge = 1;
    hit = 0;
    hit_inner = 0;
    if (node->count == 1) {
        half = coli_open_cylinder_scale_y(node, time);
        if (half < 0.0f) {
            half = 0.0f;
        } else if (half > 1.0f) {
            half = 1.0f;
        }
        mathutil_sin_cos_split((32768.0f * half), &sn, &cs);
        half = 0.5f * cs;
    }
    coli_enter_node(flags, (void *)node, (void *)node_scale, (void *)curve_cache, time);
    outside = node->flags & 1;
    test_back = 0;
    if (ctx != 0 && outside == 0) test_back = 1;
    ratio = node_scale->y / node_scale->x;
    flat = ratio < 0.1f;
    circle = 0;
    if ((flags & 0x200000) && PPC_FABS(ratio - 1.0f) < 0.01f) circle = 1;
    radial = circle;
    mathutil_mtxA_push();
    mathutil_mtxA_rigid_invert();
    mathutil_mtxA_tf_point(start, &start_local);
    if (circle) {
        if (outside) {
            end_local.x = 0.0f;
            end_local.y = 0.0f;
            end_local.z = 0.0f;
        } else {
            len2 = (start_local.x * start_local.x) + (start_local.y * start_local.y);
            if (len2 < 1.0f) {
                radial = 0;
            } else {
                f32 r = mathutil_rsqrt(len2);
                end_local.x = start_local.x + (2000.0f * (start_local.x * r));
                end_local.y = start_local.y + (2000.0f * (start_local.y * r));
                end_local.z = 0.0f;
            }
        }
    }
    start_unscaled = start_local;
    start_local.x /= node_scale->x;
    start_local.y /= node_scale->y;
    if (!radial) mathutil_mtxA_tf_point(end, &end_local);
    end_unscaled = end_local;
    end_local.x /= node_scale->x;
    end_local.y /= node_scale->y;
    mathutil_mtxA_pop();
    second = &game_scene_work->coli.hits[1];
    contact = &game_scene_work->coli.hits[0];
    sign = outside ? 1.0f : -1.0f;
    psvec_sub_vec3(&end_local, &start_local, &d);
    behind = !(sign * (coli_open_cylinder_dot_xy(&end_local, &end_local) - 0.25f) >= 0.0f);
    if (behind) edge = 0;
    ok[0] = coli_open_cylinder_allowed(ctx, node, sect, 2);
    if (flat) {
        radius = 0.5f + (10.0f * (game_scene_work->coli.half_width / node_scale->x)) * (0.1f - node_scale->y / node_scale->x);
        if (flags & 0x80000) {
            mathutil_vec_lerp(&end_unscaled, &start_unscaled, &q, 0.5f);
        } else if (flags & 0x40000) {
            q = start_unscaled;
        } else {
            q = end_unscaled;
        }
        y = PPC_FABS(q.x) / (0.5f * node_scale->x);
        if (y > 1.0f) y = 1.0f;
        y = sign * (0.5f * node_scale->y) * mathutil_sqrt(1.0f - (y * y));
        if (y >= end_unscaled.y) edge = 0;
        if (PPC_FABS(q.x) <= radius * node_scale->x) {
            t = (start_unscaled.y - y) / (start_unscaled.y - end_unscaled.y);
            if (start_unscaled.y >= end_unscaled.y) {
                if (0.0f <= t && t <= 1.0f && coli_open_cylinder_is_finite(t)) {
                    hit = 1;
                } else if (end_unscaled.y <= y && y <= start_unscaled.y) {
                    t = 0.0f;
                    hit = 1;
                }
            } else if (test_back && !ok[0]) {
                if (0.0f <= t && t <= 1.0f && coli_open_cylinder_is_finite(t)) {
                    hit_inner = 1;
                } else if (end_unscaled.y >= y && y >= start_unscaled.y) {
                    t = 0.0f;
                    hit_inner = 1;
                }
            }
        }
    } else {
        a = (d.x * d.x) + (d.y * d.y);
        b = (d.x * start_local.x) + (d.y * start_local.y);
        c = coli_open_cylinder_dot_xy(&start_local, &start_local) - 0.25f;
        if ((b * b) - (a * c) >= 0.0f) {
            root = mathutil_sqrt((b * b) - (a * c));
            if (coli_open_cylinder_is_finite(root)) {
                root = sign * root;
                t = -(b + root) / a;
                if (0.0f <= t && t <= 1.0f && (second->flags == 0 || t < second->t) && coli_open_cylinder_is_finite(t)) hit = 1;
                if (test_back && !hit && !ok[0]) {
                    t = -(b - root) / a;
                    if (0.0f <= t && t <= 1.0f && (contact->flags == 0 || t < contact->t) && coli_open_cylinder_is_finite(t)) {
                        hit_inner = 1;
                    }
                }
            }
        }
        if (ok[0] && behind && second->flags == 0 && !hit && (flags & 0x02000000)) {
            t = 0.0f;
            hit = 1;
            hit_inner = 0;
        }
        if (!ok[0]) ok[0] = sign * (coli_open_cylinder_dot_xy(&start_local, &start_local) - 0.25f) >= 0.0f;
        if (test_back && !hit && (!ok[0] || (ok[1] = coli_open_cylinder_allowed(ctx, node, sect, 29))) && !behind && contact->flags == 0 &&
            !hit_inner && (flags & 0x02000000)) {
            hit_inner = 1;
            t = 0.0f;
        }
    }
    if (hit_inner) hit = 1;
    psvec_scale_add(&start_local, &d, t, &p);
    if (!flat && hit) {
        if (outside) {
            if (p.y < half) {
                hit = 0;
                hit_inner = 0;
            } else if ((flags & 0x04000000) && start_local.y < half) {
                hit = 0;
                hit_inner = 0;
            }
        } else {
            f32 limit = -half;
            if (p.y > limit) {
                hit = 0;
                hit_inner = 0;
            } else if (flags & 0x04000000) {
                if (start_local.y > limit) {
                    hit = 0;
                    hit_inner = 0;
                } else if (!ok[0]) {
                    hit = 0;
                    hit_inner = 0;
                }
            }
        }
    }
    if (flat && -radius <= end_local.x && end_local.x <= radius && !outside && end_local.y > -half) edge = 1;
    if (hit) {
        if (hit_inner) {
            sign = -sign;
            target = contact;
            outside = !outside;
            hit = 0;
            edge = 0;
        } else {
            target = second;
        }
        if (radial) {
            mathutil_mtxA_tf_point(&end_unscaled, &game_scene_work->scratchVec);
            psvec_sub_scale_add(&game_scene_work->scratchVec, start, t, &scratch_vec, &target->point);
        } else {
            psvec_sub_scale_add(end, start, t, &scratch_vec, &target->point);
        }
        if (flat) {
            nx = 0.0f;
            ny = outside ? 1.0f : -1.0f;
        } else {
            nx = p.x / node_scale->x;
            ny = p.y / node_scale->y;
            if (!coli_open_cylinder_is_finite(ny)) {
                nx = 0.0f;
                ny = outside ? 1.0f : -1.0f;
            }
        }
        target->normal.x = scratch_vec.x = sign * nx;
        target->normal.y = scratch_vec.y = sign * ny;
        target->normal.z = scratch_vec.z = 0.0f;
        mathutil_mtxA_tf_vec(&target->normal, &target->normal);
        mathutil_vec_normalize_len(&target->normal);
        if (flat) {
            depth = y - end_unscaled.y;
        } else {
            depth = sign * (radius - mathutil_sqrt(coli_open_cylinder_dot_xy(&end_local, &end_local)));
        }
        if (depth > 0.0f) {
            mathutil_vec_set_len(&scratch_vec, &scratch_vec, depth);
            if (flat) {
                scratch_vec.x *= node_scale->x;
            } else {
                scratch_vec.x *= node_scale->x;
                scratch_vec.y *= node_scale->y;
            }
            mathutil_mtxA_tf_vec(&scratch_vec, &target->correction);
        } else {
            target->correction.x = 0.0f;
            target->correction.y = 0.0f;
            target->correction.z = 0.0f;
        }
        if (radial) {
            dist = coli_vec_distance(start, &target->point);
            t = dist / coli_vec_distance(start, end);
            if (!coli_open_cylinder_is_finite(t)) t = 0.0f;
        }
        target->t = t;
        target->flags = outside ? 0x00800001 : 0x00800000;
        target->branch = game_scene_work->coli.branch;
        target->sect = game_scene_work->coli.sect;
        target->ratio = game_scene_work->coli.ratio;
        target->link = ctx != 0 ? &ctx->cur->masks[ctx->cur->count] : 0;
    }
    if (ctx != 0) {
        ctx->cur->segments[ctx->cur->count] = node;
        ctx->cur->widths[ctx->cur->count] = node_scale->x;
        if (edge || hit) {
            ctx->cur->masks[ctx->cur->count] = node->flags | 0xF0000000;
        } else {
            ctx->cur->masks[ctx->cur->count] = node->flags;
        }
        if (hit_inner) ctx->cur->masks[ctx->cur->count] |= 4;
        ctx->cur->ids[ctx->cur->count] = sect;
        if (ctx->cur->count < 3) ctx->cur->count++;
    }
}
/* fzgx:end coli_test_open_cylinder_road */

/* fzgx:begin coli_test_capsule_road */
/* degrees to the s16 angle unit (the float converts at the call) */
#define COLI_DEG_TO_S16(deg) ((deg) * 65536.0f / 360.0f)

#define GAME_VEC3_H

#define LC ((f32 *)LC_BASE)

static inline int coli_capsule_road_is_finite(f32 x)
{
    union { f32 f; u32 u; } bits;
    bits.f = x;
    return (bits.u & 0x7F800000) != 0x7F800000;
}

static inline void coli_capsule_road_axis_y(Vec3 *out, f32 scale)
{
    f32 x, y, z;
    x = LC[1];
    y = LC[5];
    z = LC[9];
    x *= scale;
    y *= scale;
    z *= scale;
    out->x = x;
    out->y = y;
    out->z = z;
}

static inline int coli_capsule_road_allowed(TrackQuery *ctx, Segment *seg, int id, int side)
{
    s32 index;
    s32 count;
    u32 needed;
    u32 flags;
    u32 mask;
    s32 other;
    s32 branch;
    if (ctx == NULL) return 0;
    index = ctx->cur->count;
    count = ctx->prev->count;
    flags = ctx->prev->masks[index];
    if (count <= index) return 0;
    if (!coli_bit(flags, side)) return 0;
    mask = 0x03E00000;
    if (game_scene_work->coli.branch_count == count) mask |= 0xC00;
    other = ctx->prev->ids[index];
    needed = seg->flags & mask;
    if (needed == (needed & flags)) {
        if (ctx->prev->segments[index] == seg || coli_is_sect_range_joined_within(other, id, stcoli_data->segment_count, 200.0f)) {
            if (stage_get_course_id() == 0x10) {
                if (id >= 0x5F && id <= 0x79 && !(other >= 0x5F && other <= 0x79)) {
                    branch = game_scene_work->coli.branch;
                    if ((branch == 1 && side == 0) || (branch == 2 && side == 1)) return 0;
                }
                return 1;
            } else if (stage_get_course_id() == 0x1C) {
                if (id >= 0x74 && id <= 0x90) {
                    if (other < 0x74) {
                        branch = game_scene_work->coli.branch;
                        if ((branch == 1 && side == 1) || (branch == 2 && side == 0)) return 0;
                    }
                    if (other > 0x90) {
                        branch = game_scene_work->coli.branch;
                        if ((branch == 1 && side == 0) || (branch == 2 && side == 1)) return 0;
                    }
                    return 1;
                } else if (id >= 0xA8 && id <= 0xC6) {
                    if (other < 0xA8) {
                        branch = game_scene_work->coli.branch;
                        if ((branch == 1 && side == 0) || (branch == 2 && side == 1)) return 0;
                    }
                    if (other > 0xC6) {
                        branch = game_scene_work->coli.branch;
                        if ((branch == 1 && side == 1) || (branch == 2 && side == 0)) return 0;
                    }
                    return 1;
                }
                return 1;
            }
            return 1;
        }
    }
    return 0;
}

static inline void coli_set_capsule_surface_flags(SceneWork *g)
{
    s32 n = g->coli.sect;
    if ((n >= 0x1E && n <= 0x45) ||
        (n == 0x5C && 0.5f <= g->coli.ratio) ||
        (n >= 0x5D && g->coli.sect <= 0x60) ||
        (n == 0x61 && 0.5f >= g->coli.ratio) ||
        (n >= 0x78 && g->coli.sect <= 0x8B)) {
        g->coli.surface_flags = 0x80000;
    }
}

void coli_test_capsule_road(Vec3 *end, Vec3 *start, u32 flags, Segment *seg, Vec3 *scale, TrackQuery *ctx, void *curve_cache, int id, f32 time)
{
    Vec3 a;
    Vec3 b;
    Vec3 q;
    Vec3 d;
    Vec3 e;
    Vec3 dd;
    f32 up;
    u32 near;
    s32 side;
    s32 side2;
    u32 outer;
    u32 edge;
    u32 hits;
    u32 kind;
    s32 behind;
    f32 down;
    ColiContact *c;
    f32 diameter;
    f32 flat_width;
    s32 allowed;
    f32 sgn;
    f32 quarter;
    f32 zero;
    f32 ra;
    f32 rb;
    f32 t;
    f32 db;
    f32 disc;
    f32 s;
    f32 cross_t;
    s32 inside2;
    s32 found2;
    f32 da;
    f32 depth;
    f32 off;
    Vec3 p;
    s32 found;
    s32 any;

    if (seg->flags & 1) {
        kind = 0x400001;
        sgn = 1.0f;
    } else {
        kind = 0x400000;
        sgn = -1.0f;
    }
    outer = 0xF0000000;
    edge = 0xF0000000;
    hits = 0;
    coli_enter_node(flags, (void *)seg, (void *)scale, (void *)curve_cache, time);
    quarter = 0.25f;
    near = flags & 0x02000000;
    zero = 0.0f;
    flat_width = game_scene_work->coli.capsule_flat_width;
    diameter = game_scene_work->coli.capsule_diameter;
    for (side = 0; side <= 1; side++) {
        c = &game_scene_work->coli.hits[1];
        found = 0;
        mathutil_mtxA_push();
        off = flat_width * (side == 0 ? 0.5f : -0.5f);
        mathutil_mtxA_translate_x(off);
        mathutil_mtxA_rigid_inv_tf_point((void *)end, (void *)&a);
        a.x /= diameter;
        a.y /= diameter;
        mathutil_mtxA_rigid_inv_tf_point((void *)start, (void *)&b);
        b.x /= diameter;
        b.y /= diameter;
        psvec_sub_vec3(&a, &b, &d);
        ra = (a.x * a.x) + (a.y * a.y) - quarter;
        rb = (b.x * b.x) + (b.y * b.y) - quarter;
        behind = sgn * ra <= zero;
        if (behind) outer &= ~(0x80000000 >> side);
        if (ra > zero && rb > zero) edge &= ~(0x80000000 >> side);
        allowed = coli_capsule_road_allowed(ctx, seg, id, side);
        da = (d.x * d.x) + (d.y * d.y);
        db = (d.x * b.x) + (d.y * b.y);
        disc = (db * db) - (da * rb);
        if (disc >= zero) {
            s = mathutil_sqrt(disc);
            if (coli_capsule_road_is_finite(s)) {
                t = -(db + (sgn * s)) / da;
                if (zero <= t && t <= 1.0f) {
                    if (c->flags == 0 || t < c->t) {
                        if (coli_capsule_road_is_finite(t)) found = 1;
                    }
                }
            }
        }
        if (allowed && !found && behind && c->flags == 0 && near) {
            found = 1;
            t = zero;
        }
        if (found) {
            f32 x = b.x + (t * d.x);
            if (side == 0) {
                if (x < zero) found = 0;
            } else {
                if (x > zero) found = 0;
            }
        }
        if (found) {
            psvec_scale_add(&b, &d, t, &q);
            psvec_sub_vec3(end, start, &e);
            psvec_scale_add(start, &e, t, &c->point);
            c->normal.x = e.x = sgn * q.x;
            c->normal.y = e.y = sgn * q.y;
            c->normal.z = e.z = zero;
            mathutil_mtxA_tf_vec((void *)&c->normal, (void *)&c->normal);
            mathutil_vec_normalize_len((void *)&c->normal);
            depth = sgn * (0.5f - mathutil_sqrt((a.x * a.x) + (a.y * a.y)));
            if (depth > zero) {
                mathutil_vec_set_len(&e, &e, depth);
                e.x *= diameter;
                e.y *= diameter;
                mathutil_mtxA_tf_vec((void *)&e, (void *)&c->correction);
            } else {
                c->correction.x = zero;
                c->correction.y = zero;
                c->correction.z = zero;
            }
            c->t = t;
            c->flags = kind;
            c->branch = game_scene_work->coli.branch;
            c->sect = game_scene_work->coli.sect;
            c->ratio = game_scene_work->coli.ratio;
            c->link = ctx != NULL ? &ctx->cur->masks[ctx->cur->count] : NULL;
            hits |= 0x80000000 >> side;
        }
        mathutil_mtxA_pop();
    }
    up = 0.5f * diameter;
    zero = 0.0f;
    down = -0.5f * diameter;
    for (side2 = 2; side2 <= 3; side2++) {
        c = &game_scene_work->coli.hits[1];
        found2 = 0;
        mathutil_mtxA_push();
        if (side2 == 3) mathutil_mtxA_rotate_z(COLI_DEG_TO_S16(180.0f));
        if (seg->flags & 1) {
            mathutil_mtxA_translate_y(up);
        } else {
            mathutil_mtxA_translate_y(down);
        }
        mathutil_mtxA_rigid_inv_tf_point((void *)end, (void *)&a);
        a.x /= flat_width;
        mathutil_mtxA_rigid_inv_tf_point((void *)start, (void *)&b);
        b.x /= flat_width;
        inside2 = zero >= a.y;
        if (inside2) outer &= ~(0x80000000 >> side2);
        if ((zero < sgn * a.y && zero < sgn * b.y) || (-0.5f > a.x && -0.5f > b.x) || (0.5f < a.x && 0.5f < b.x)) {
            edge &= ~(0x80000000 >> side2);
        }
        allowed = coli_capsule_road_allowed(ctx, seg, id, side2);
        if (inside2 && b.y >= zero) {
            if (!((-0.5f > b.x && -0.5f > a.x) || (0.5f < b.x && 0.5f < a.x))) {
                cross_t = b.y / (b.y - a.y);
                if (c->flags == 0 || cross_t < c->t) {
                    if (coli_capsule_road_is_finite(cross_t)) found2 = 1;
                }
            }
        }
        if (!found2 && inside2 && c->flags == 0 && allowed && near) {
            found2 = 1;
            cross_t = zero;
        }
        if (found2) {
            psvec_sub_scale_add(&a, &b, cross_t, &dd, &p);
            if ((allowed && !(seg->flags & 1)) || (-0.5f <= p.x && p.x <= 0.5f)) {
                f32 depth2;

                psvec_sub_scale_add(end, start, cross_t, &dd, &c->point);
                c->normal.x = av_system_mathutil_data->mtxA[0][1];
                c->normal.y = av_system_mathutil_data->mtxA[1][1];
                c->normal.z = av_system_mathutil_data->mtxA[2][1];
                depth2 = -a.y;
                if (depth2 > zero) {
                    coli_capsule_road_axis_y(&c->correction, depth2);
                } else {
                    c->correction.x = zero;
                    c->correction.y = zero;
                    c->correction.z = zero;
                }
                c->t = cross_t;
                c->flags = kind;
                c->branch = game_scene_work->coli.branch;
                c->sect = game_scene_work->coli.sect;
                c->ratio = game_scene_work->coli.ratio;
                c->link = ctx != NULL ? &ctx->cur->masks[ctx->cur->count] : NULL;
                hits |= 0x80000000 >> side2;
            }
        }
        mathutil_mtxA_pop();
    }
    if (hits != 0 && (flags & 0x200000) && stage_get_course_id() == 0x20) {
        coli_set_capsule_surface_flags(game_scene_work);
    }
    if (!(seg->flags & 1)) {
        any = 0;
        if (FLAG_BIT(edge, 31) || FLAG_BIT(edge, 30) || (FLAG_BIT(edge, 29) && FLAG_BIT(edge, 28))) any = 1;
        if (any || hits != 0) {
            outer = 0xF0000000;
        } else {
            outer = 0;
        }
    }
    if (ctx != NULL) {
        ctx->cur->segments[ctx->cur->count] = seg;
        ctx->cur->widths[ctx->cur->count] = scale->x;
        if ((outer | hits) != 0) {
            ctx->cur->masks[ctx->cur->count] = seg->flags | (outer | hits);
        } else {
            ctx->cur->masks[ctx->cur->count] = seg->flags;
        }
        ctx->cur->ids[ctx->cur->count] = id;
        if (ctx->cur->count < 3) ctx->cur->count++;
    }
}

#undef GAME_VEC3_H
#undef LC
/* fzgx:end coli_test_capsule_road */

/* fzgx:begin coli_get_trigger_area_flags */
/* 0x24-byte trigger area entry */

static inline u32 coli_calc_area_flags(void *pos, u32 mask, CourseVolume *vol, s32 count) {
    s32 i;
    u32 result;
    Vec3 local;

    result = 0;
    for (i = 0; i < count; i++, vol++) {
        if (vol->flags & mask) {
            mathutil_mtxA_from_translate(vol);
            if (vol->rot_z) {
                mathutil_mtxA_rotate_z(vol->rot_z);
            }
            if (vol->rot_y) {
                mathutil_mtxA_rotate_y(vol->rot_y);
            }
            if (vol->rot_x) {
                mathutil_mtxA_rotate_x(vol->rot_x);
            }
            mathutil_mtxA_rigid_inv_tf_point(pos, &local);
            if (PPC_FABS(local.x) <= 5.0f * vol->size.x
             && PPC_FABS(local.y) <= 5.0f * vol->size.y
             && PPC_FABS(local.z) <= 5.0f * vol->size.z) {
                result |= vol->flags;
            }
        }
    }
    return result;
}

u32 coli_get_trigger_area_flags(void *pos, u32 mask) {
    return coli_calc_area_flags(pos, mask, stcoli_data->trigger_volumes, stcoli_data->trigger_volume_count);
}
/* fzgx:end coli_get_trigger_area_flags */

/* fzgx:begin coli_get_draw_area_flags */
/* 0x24-byte draw area entry */

u32 coli_get_draw_area_flags(void *pos, u32 mask) {
    return coli_calc_area_flags(pos, mask, stcoli_data->effect_volumes, stcoli_data->effect_volume_count);
}
/* fzgx:end coli_get_draw_area_flags */

/* fzgx:begin coli_calc_point_lineseg_distance */
static inline BOOL coli_point_lineseg_is_finite(f32 v) {
 return (*(u32 *)&v & 0x7f800000) != 0x7f800000;
}

f32 coli_calc_point_lineseg_distance(struct LinesegPoint *point, struct LinesegStart *start, struct LinesegEnd *end, struct LinesegClosest *closest) {
 f32 t;
 Vec3 d, a, b;
 f32 l, m;
 psvec_sub(end,start,&d);
 psvec_sub(start,point,&a);
 t = -coli_vec_dot(&d, &a) / coli_vec_sq_len(&d);
 if (!coli_point_lineseg_is_finite(t)) {
  *closest = *(struct LinesegClosest *)start;
  return coli_vec_len(&a);
 }
 if (0.0f <= t && t <= 1.0f) {
  psvec_scale(&d,t,&game_scene_work->scratchVec);
  psvec_add(&a,&game_scene_work->scratchVec,&a);
  psvec_add(start,&game_scene_work->scratchVec,closest);
  return coli_vec_len(&a);
 }
 psvec_sub(end,point,&b);
 l=coli_vec_sq_len(&a);
 m=coli_vec_sq_len(&b);
 if (l<m) {
  *closest=*(struct LinesegClosest *)start;
  return mathutil_sqrt(l);
 }
 *closest=*(struct LinesegClosest *)end;
 return mathutil_sqrt(m);
}
/* fzgx:end coli_calc_point_lineseg_distance */

/* fzgx:begin coli_calc_lineseg_lineseg_distance_sq */
/* Treat an infinite/NaN result as zero (exponent field all ones). */

static inline BOOL coli_lineseg_lineseg_is_finite(f32 v) {
    return (*(u32 *)&v & 0x7F800000) != 0x7F800000;
}

#define COLI_LINESEG_LINESEG_IS_FINITE(v) coli_lineseg_lineseg_is_finite(v)

/* Closest points between segments p1-p2 and p3-p4; returns their squared distance. */

f32 coli_calc_lineseg_lineseg_distance_sq(Vec3 *p1, Vec3 *p2, Vec3 *p3, Vec3 *p4,
               Vec3 *outA, Vec3 *outB) {
    f32 p3x, p3y;
    f32 s;
    Vec3 diff;
    f32 t;
    f32 p3z, p1y;
    f32 d2y, d2z;
    f32 d1y, d1x, rx, d1z, rz;
    f32 d2x;
    f32 a, e, c, b, f;
    f32 ry;
    f32 p1z, p1x;

    p3x = p3->x;
    p1x = p1->x;
    rx = p1x - p3x;
    d2x = p4->x - p3x;
    d1x = p2->x - p1x;
    p3y = p3->y;
    p1y = p1->y;
    d2y = p4->y - p3y;
    d1y = p2->y - p1y;
    ry = p1y - p3y;
    p3z = p3->z;
    p1z = p1->z;
    d2z = p4->z - p3z;
    rz = p1z - p3z;
    d1z = p2->z - p1z;

    e = (rx * d2x) + (ry * d2y) + (rz * d2z);
    b = (d2x * d1x) + (d2y * d1y) + (d2z * d1z);
    c = (d2x * d2x) + (d2y * d2y) + (d2z * d2z);
    f = (rx * d1x) + (ry * d1y) + (rz * d1z);
    a = (d1x * d1x) + (d1y * d1y) + (d1z * d1z);

    s = ((e * b) - (f * c)) / ((a * c) - (b * b));
    if (!COLI_LINESEG_LINESEG_IS_FINITE(s)) {
        s = 0.0f;
    }
    t = (e + (s * b)) / c;
    if (!COLI_LINESEG_LINESEG_IS_FINITE(t)) {
        t = 0.0f;
    }

    psvec_sub_vec3(p2, p1, outA);
    if (s < 0.0f) {
        s = 0.0f;
    } else if (s > 1.0f) {
        s = 1.0f;
    }
    psvec_scale(outA, s, outA);
    psvec_add(p1, outA, outA);

    psvec_sub_vec3(p4, p3, outB);
    if (t < 0.0f) {
        t = 0.0f;
    } else if (t > 1.0f) {
        t = 1.0f;
    }
    psvec_scale(outB, t, outB);
    psvec_add(p3, outB, outB);

    psvec_sub_vec3(outB, outA, &diff);
    return coli_vec_sq_len(&diff);
}
/* fzgx:end coli_calc_lineseg_lineseg_distance_sq */

/* fzgx:begin coli_get_road_width */
f32 coli_get_road_width(RoadWidthFrame *self, f32 *out_ratio) {
    u32 flags = self->m_search;
    f32 ratio;
    f32 width;

    if ((flags & 0x01c00000) != 0) {
        ratio = self->scale_y / self->scale_x;
        if (ratio < 0.05) {
            ratio = 0.0f;
        }
    } else if ((flags & 0x02200000) != 0) {
        ratio = 1.0f;
    } else {
        OSReport("ERROR in coli.c (0) m_search: %08x\n", flags);
        OSPanic("coli.c", VERSION_SELECT(0x1650, 0x1650, 0x1611),
                    "???");
    }

    if ((self->m_search & 0x02200000) != 0 ||
        0.0f == ratio) {
        width = self->road_flat_width;
    } else if ((self->m_search & 0x01800000) != 0) {
        f32 t;

        t = 2.1415927f * ratio;
        width = (1.0f + t) * (self->hcylin * self->road_flat_width);
    } else if ((self->m_search & 0x00400000) != 0) {
        f32 t;
        f64 prod;

        t = 2.1415927f * ratio;
        prod = 2.0 * self->capsule_flat_width;
        width = prod + (1.0f + t) * (self->road_flat_width - self->capsule_flat_width);
    } else {
        OSReport("ERROR in coli.c (1) m_search: %08x\n", self->m_search);
        OSPanic("coli.c", VERSION_SELECT(0x1661, 0x1661, 0x1622),
                    "???\n");
    }

    if (out_ratio != 0) {
        *out_ratio = ratio;
    }
    return width;
}
#undef COLI_LINESEG_LINESEG_IS_FINITE
/* fzgx:end coli_get_road_width */

/* fzgx:begin coli_calc_mtxA_on_road */

/* The current matrix (mtxA) lives in the locked cache. */

#define MTXA ((f32(*)[4])LC_BASE)


void coli_calc_mtxA_on_road(RoadMtxFrame *obj, s32 point_only, Vec3 *out, f32 pos, f32 width, f32 height_ratio) {
    f32 distance;
    f32 (*mtx)[4];
    u32 flags;
    f32 half;
    f32 sign;

    if (0.0 == height_ratio) {
        mathutil_mtxA_set_3x3(obj);
        mathutil_mtxA_set_translate(&obj->pos);
    } else {
        mathutil_mtxA_from_mtx(obj);
    }
    flags = obj->m_search;
    if (flags & 1) {
        height_ratio = -height_ratio;
    }
    if ((flags & 0x2200000) || 0.0f == height_ratio) {
        distance = pos * width;
        mathutil_mtxA_translate_x(distance);
    } else if (flags & 0x1800000) {
        mathutil_mtxA_scale_xyz(1.0f, height_ratio, 1.0f);
        mathutil_mtxA_rotate_z(32768.0 * (2.0 * pos * obj->hcylin));
        mathutil_mtxA_translate_y(0.5 * -obj->road_flat_width);
        if (point_only == 0 && (obj->m_search & 1)) {
            mathutil_mtxA_rotate_z_s_c(0.0f, -1.0f);
        }
    } else if (flags & 0x400000) {
        half = 0.5 * (obj->capsule_flat_width / width);
        sign = (pos > 0.0f) ? 1.0 : -1.0;
        if (1.0 != height_ratio) {
            mathutil_mtxA_scale_xyz(1.0f, height_ratio, 1.0f);
        }
        if (PPC_FABS(pos) < half) {
            mathutil_mtxA_translate_xyz(pos * width, 0.5 * -obj->capsule_diameter, 0.0f);
        } else {
            f64 poolHalf = 0.5;
            if (PPC_FABS(pos) > poolHalf - half) {
                mathutil_mtxA_translate_xyz(width * ((f64)(poolHalf * sign) - pos), poolHalf * obj->capsule_diameter, 0.0f);
                if (point_only == 0) {
                    mathutil_mtxA_rotate_z_s_c(0.0f, -1.0f);
                }
            } else {
                pos = (pos - (sign * half)) / (poolHalf - (f64)(2.0 * half));
                mathutil_mtxA_translate_x(poolHalf * (sign * obj->capsule_flat_width));
                mathutil_mtxA_rotate_z(32768.0f * pos);
                mathutil_mtxA_translate_y(0.5 * -obj->capsule_diameter);
            }
        }
        if (point_only == 0 && (obj->m_search & 1)) {
            mathutil_mtxA_rotate_z_s_c(0.0f, -1.0f);
        }
    } else {
        OSReport("ERROR in coli.c (2) m_search: %08x\n", flags);
        OSPanic("coli.c", VERSION_SELECT(0x16A5, 0x16A5, 0x1666), "???\n");
    }
    if (point_only) {
        mtx = MTXA;
        psvec_set(out, ((2)[mtx])[3], ((1)[mtx])[3], ((0)[mtx])[3]);
    }
}


#undef GAME_VEC3_H
#undef MTXA
/* fzgx:end coli_calc_mtxA_on_road */

/* fzgx:begin coli_get_road_point */
void coli_get_road_point(struct RoadPointFrame *obj, f32 x, void *out) {
    f32 ratio;
    f32 scale;

    scale = coli_get_road_width((void *)obj, &ratio);
    coli_calc_mtxA_on_road((void *)obj, 1, (void *)out, x, scale, ratio);
}
/* fzgx:end coli_get_road_point */

/* fzgx:begin coli_find_sect_near_start */
int coli_find_sect_near_start(void *pos, f32 *out) {
    f32 value;
    int result;
    int index;
    CourseFile *object;

    value = 0.0f;
    result = 0;
    object = stcoli_data;
    if (object != 0) {
        if (object->is_loop != 0) {
            index = 0;
        } else {
            index = object->segment_count - 1;
        }
        do {
            result = ((int)coli_find_sect_on_branch((void *)pos, (void *)&value, index--, 0, (void *)0));
        } while (result < 0 && index >= 0);
        if (result < 0) {
            result = 0;
            value = 0.0f;
        }
    }
    *out = value;
    return result;
}
/* fzgx:end coli_find_sect_near_start */

/* fzgx:begin coli_find_nearest_sect */
s32 coli_find_nearest_sect(Vec3 *pos, f32 *out_ratio) {
    Vec3 closest;
    Vec3 f;
    Vec3 e;
    Vec3 d;
    s32 is_loop;
    s32 count;
    s32 best;
    s16 *list;
    s32 n;
    s32 excl;
    s32 weighted;
    s32 id;
    s32 i;
    s32 end;
    s32 start;
    CourseCheckpoint *rec;
    s32 inside_start;
    s32 inside_end;
    CourseSegment *seg;
    s32 cnt;
    s32 ix;
    s32 iz;
    s16 course;
    f32 thr;
    f32 best_dist;
    f32 start_dist;
    f32 end_dist;
    f32 dist;
    f32 t;
    f32 ee;
    f32 ff;
    f32 dd;
    f32 de;
    f32 wt;

    thr = (stage_get_course_id() == 25) ? 1.7f : 0.001f;
    *out_ratio = 0.0f;
    if (!stcoli_data) {
        return -1;
    }
    count = stcoli_data->segment_count;
    if (count == 0) {
        return -1;
    }
    best_dist = 0.0f;
    is_loop = stcoli_data->is_loop;
    best = -1;
    if (stcoli_data->segment_grid) {
        ix = fpscr_floorf((pos->x - stcoli_data->grid_x) / stcoli_data->grid_width);
        iz = fpscr_floorf((pos->z - stcoli_data->grid_z) / stcoli_data->grid_depth);
        if (ix < 0) {
            ix = 0;
        } else if (ix > stcoli_data->grid_columns - 1) {
            ix = stcoli_data->grid_columns - 1;
        }
        if (iz < 0) {
            iz = 0;
        } else if (iz > stcoli_data->grid_rows - 1) {
            iz = stcoli_data->grid_rows - 1;
        }
        list = stcoli_data->segment_grid[ix + iz * stcoli_data->grid_columns];
        if (!list) {
            return -1;
        }
    }
    course = stage_get_course_id();
    excl = course == 29;
    weighted = course != 8;
    n = 0;
    for (;;) {
        if (stcoli_data->segment_grid) {
            id = list[n];
            if (id < 0) {
                break;
            }
        } else {
            id = n;
            if (n >= count) {
                break;
            }
        }
        n++;
        if (excl && ((id >= 0x6B && id <= 0xDE) || (id >= 0xF2 && id <= 0x131) ||
                     (id >= 0x13 && id <= 0x24) || id == 0x25 || id == 0xF1)) {
            continue;
        }
        seg = &stcoli_data->segments[id];
        cnt = seg->checkpoint_count;
        if (cnt > 1) {
            end = cnt - 1;
            start = 1;
        } else {
            start = 0;
            end = 0;
        }
        rec = seg->checkpoints;
        for (i = start; i <= end; i++, rec++) {
            register f32 n1z, n1y, n1x;
            register f32 z, y, x;
            register f32 n2z, n2y, n2x;
            register f32 start_dot, end_dot;

            x = pos->x;
            y = pos->y;
            z = pos->z;
            n1x = rec->start_normal.x;
            n1y = rec->start_normal.y;
            n1z = rec->start_normal.z;
            n2x = rec->end_normal.x;
            n2y = rec->end_normal.y;
            n2z = rec->end_normal.z;
            MATHUTIL_DOT_3(start_dot, x, y, z, n1x, n1y, n1z);
            MATHUTIL_DOT_3(end_dot, x, y, z, n2x, n2y, n2z);
            start_dist = rec->start_distance + start_dot;
            end_dist = rec->end_distance + end_dot;
            if (id == 0) {
                inside_end = -thr <= end_dist;
                inside_start = z < 0.0f;
                if (is_loop) {
                    inside_start = 1;
                }
            } else if (id == count - 1) {
                inside_end = z >= 0.0f;
                inside_start = -thr <= start_dist;
                if (is_loop && stage_get_course_id() != 41) {
                    inside_end = 1;
                }
            } else {
                inside_end = -thr <= end_dist;
                inside_start = -thr <= start_dist;
            }
            if (inside_start && inside_end) {
                psvec_sub_vec3(&rec->end, &rec->start, &d);
                psvec_sub_vec3(&rec->start, pos, &e);
                de = coli_vec_dot(&d, &e);
                dd = coli_vec_sq_len(&d);
                t = -de / dd;
                if ((*(u32 *)&t & 0x7F800000) == 0x7F800000) {
                    closest = rec->start;
                    dist = coli_vec_len(&e);
                } else if (0.0f <= t && t <= 1.0f) {
                    f32 s = t;
                    psvec_scale(&d, s, &game_scene_work->scratchVec);
                    psvec_add(&e, &game_scene_work->scratchVec, &e);
                    psvec_add(&rec->start, &game_scene_work->scratchVec, &closest);
                    dist = coli_vec_len(&e);
                } else {
                    psvec_sub_vec3(&rec->end, pos, &f);
                    ee = coli_vec_sq_len(&e);
                    ff = coli_vec_sq_len(&f);
                    if (ee < ff) {
                        closest = rec->start;
                        dist = mathutil_sqrt(ee);
                    } else {
                        closest = rec->end;
                        dist = mathutil_sqrt(ff);
                    }
                }
                if (weighted) {
                    wt = 0.5f * rec->width;
                    dist -= wt;
                }
                if (best < 0 || dist < best_dist) {
                    best = id;
                    best_dist = dist;
                    *out_ratio = start_dist / (start_dist + end_dist);
                }
            }
        }
    }
    return best;
}
/* fzgx:end coli_find_nearest_sect */

/* fzgx:begin coli_find_sect_on_branch */
/* one 0x50-byte record of a sect, picked by the branch argument */

/* the course header's sect table (header +0xC, header +0x8 entries) */

static inline s32 is_odd(s32 k) {
    if (k & 1) {
        return 1;
    }
    return 0;
}

/* Search the sects outward from `index`, alternating forward (side 0) and backward (side 1), or only forward
 * when the header's unk_7D is set. */
s32 coli_find_sect_on_branch(Vec3 *pos, f32 *out_ratio, s32 index, s32 branch, Vec3 *out_pos) {
    s32 is_loop;
    s32 k;
    s32 count;
    u32 ref;
    s32 refid;
    CourseSegment *segs;
    s32 result;
    s32 side;
    CourseCheckpoint *rec;
    s32 cur;
    s32 inside_start;
    s32 inside_end;
    s32 step[2];
    s32 skip[2];
    s32 prev0[2];
    s32 prev1[2];
    f32 thr;
    register f32 n1z;
    register f32 n1y;
    register f32 n1x;
    register f32 z;
    register f32 y;
    register f32 x;
    register f32 n2z;
    register f32 n2y;
    register f32 n2x;
    f32 start_dist;
    f32 end_dist;
    register f32 dot1;
    register f32 dot0;

    thr = (stage_get_course_id() == 25) ? 1.7f : 0.001f;
    *out_ratio = 0.0f;
    if (out_pos != NULL) {
        *out_pos = *pos;
    }
    if (stcoli_data == NULL) {
        return -1;
    }
    count = stcoli_data->segment_count;
    segs = stcoli_data->segments;
    if (count == 0) {
        return -1;
    }
    if (index < 0 || count <= index) {
        return -1;
    }
    step[0] = 0;
    step[1] = -1;
    skip[0] = skip[1] = 0;
    result = -1;
    prev1[0] = prev1[1] = 1;
    prev0[0] = prev0[1] = 1;
    is_loop = stcoli_data->is_loop;
    ref = segs[index].track->flags;
    refid = segs[index].checkpoint_count;
    for (k = 0; k < count; k++) {
        side = is_loop ? 0 : is_odd(k);
        cur = (index + step[side] + count) % count;
        if (branch != 0 && (ref != segs[cur].track->flags || refid != segs[cur].checkpoint_count)) {
            skip[side] = 1;
        }
        if (side) {
            step[side]--;
        } else {
            step[side]++;
        }
        if (skip[side] != 0) {
            continue;
        }
        rec = &segs[cur].checkpoints[branch];
        x = pos->x;
        y = pos->y;
        z = pos->z;
        n1x = rec->start_normal.x;
        n1y = rec->start_normal.y;
        n1z = rec->start_normal.z;
        n2x = rec->end_normal.x;
        n2y = rec->end_normal.y;
        n2z = rec->end_normal.z;
        MATHUTIL_DOT_3(dot0, x, y, z, n1x, n1y, n1z);
        MATHUTIL_DOT_3(dot1, x, y, z, n2x, n2y, n2z);
        start_dist = rec->start_distance + dot0;
        end_dist = rec->end_distance + dot1;
        if (cur == 0) {
            inside_end = -thr <= end_dist;
            inside_start = z < 0.0f;
            if (is_loop) {
                inside_start = 1;
            }
        } else if (cur == count - 1) {
            inside_end = z >= 0.0f;
            inside_start = -thr <= start_dist;
            if (is_loop && stage_get_course_id() != 41) {
                inside_end = 1;
            }
        } else {
            inside_end = -thr <= end_dist;
            inside_start = -thr <= start_dist;
        }
        if (inside_start && inside_end) {
            result = cur;
            *out_ratio = start_dist / (start_dist + end_dist);
            if (out_pos != NULL) {
                psvec_sub_vec3(&rec->end, &rec->start, &game_scene_work->scratchVec);
                psvec_scale_add(&rec->start, &game_scene_work->scratchVec, *out_ratio, out_pos);
            }
            break;
        }
        if ((side == 0 && prev1[side] == 0 && !inside_start) || (side != 0 && prev0[side] == 0 && !inside_end)) {
            result = -1;
            break;
        }
        prev0[side] = inside_start;
        prev1[side] = inside_end;
    }
    return result;
}

/* fzgx:end coli_find_sect_on_branch */

/* fzgx:begin coli_find_sect_at_distance */
s32 coli_find_sect_at_distance(f32 *out, s32 start, f32 x) {
    CourseFile *tbl;
    s32 v;
    s32 offset;
    s32 *p;
    s32 i;
    s32 sum;
    s32 idx;
    s32 loc[2];
    f32 t;
    f32 period;
    s32 n;
    s32 found;
    *out = 0.0f;
    if (stcoli_data == 0) {
        return 0;
    }
    n = stcoli_data->segment_count;
    if (n == 0) {
        return 0;
    }
    if (start < 0 || n <= start) {
        start = 0;
    }
    found = 0;
    loc[0] = 0;
    loc[1] = -1;
    t = x;
    if ((((*(u32 *)&t) & 0x7F800000) - 0x7F800000) == 0) {
        return 0;
    }
    while (x < 0.0f) {
        period = *stcoli_data->length;
        x += period;
    }
    while (x >= *stcoli_data->length) {
        x -= *stcoli_data->length;
    }
    /* Reload the shared table pointer after normalizing the position. */
    tbl = *(CourseFile **)&stcoli_data;
    p = loc;
    for (i = 0; i < n; i++) {
        CourseCheckpoint *s;
        f32 lo;
        f32 hi;
        offset = (i & 1) * 4;
        v = *(s32 *)((u8 *)p + offset);
        sum = v;
        sum += n;
        idx = (start + sum) % n;
        if (i & 1) {
            *(s32 *)((u8 *)p + offset) = v - 1;
        } else {
            *(s32 *)((u8 *)p + offset) = v + 1;
        }
        s = tbl->segments[idx].checkpoints;
        lo = s->track_start;
        hi = s->track_end;
        if (lo <= x && x <= hi) {
            *out = (x - lo) / (hi - lo);
            found = idx;
            break;
        }
    }
    return found;
}
/* fzgx:end coli_find_sect_at_distance */

/* fzgx:begin coli_follow_sect_or_keep */
s32 coli_follow_sect_or_keep(void *point, f32 *ratio, s32 index) {
    int local;

    int status;

    local = 0;
    status = ((int)coli_walk_to_sect((void *)point, (void *)ratio, index, (void *)&local, 0));
    if (status < 0) {
        local = 0;
        *ratio = coli_get_sect_ratio((void *)point, index, 0);
        return index;
    }
    return status;
}
/* fzgx:end coli_follow_sect_or_keep */

/* fzgx:begin coli_follow_sect */
s32 coli_follow_sect(Vec3 *pos, f32 *ratio, intptr_t index) {
    s32 local;

    local = 0;
    return coli_walk_to_sect(pos, ratio, (s32)index, &local, 0);
}
/* fzgx:end coli_follow_sect */

/* fzgx:begin coli_check_in_sect */
/* a 0x50-byte record of a sect: two boundary planes (distance unk_8 with normal unk_C,
 * distance unk_24 with normal unk_28), as coli_get_sect_ratio reads them */

/* a 12-byte entry of the course header's sects table */

s32 coli_check_in_sect(Vec3 *pos, s32 idx, s32 branch) {
    CourseCheckpoint *p;
    CourseSegment *seg;
    s32 count;
    s32 ok_a;
    s32 ok_b;
    s32 is_loop;
    f32 thresh;
    register f32 n1z;
    register f32 n1y;
    register f32 n1x;
    register f32 z;
    register f32 y;
    register f32 x;
    register f32 n2z;
    register f32 n2y;
    register f32 n2x;
    f32 a;
    f32 b;
    register f32 dot_b;
    register f32 dot_a;

    if (stage_get_course_id() == 25) {
        thresh = 1.7f;
    } else {
        thresh = 0.001f;
    }
    if (stcoli_data == NULL) {
        return -1;
    }
    count = stcoli_data->segment_count;
    if (count == 0) {
        return -1;
    }
    if (idx < 0 || count <= idx) {
        idx = 0;
    }
    seg = stcoli_data->segments;
    p = seg[idx].checkpoints + branch;
    is_loop = stcoli_data->is_loop;
    x = pos->x;
    y = pos->y;
    z = pos->z;
    n1x = p->start_normal.x;
    n1y = p->start_normal.y;
    n1z = p->start_normal.z;
    n2x = p->end_normal.x;
    n2y = p->end_normal.y;
    n2z = p->end_normal.z;
    MATHUTIL_DOT_3(dot_a, x, y, z, n1x, n1y, n1z);
    MATHUTIL_DOT_3(dot_b, x, y, z, n2x, n2y, n2z);
    a = p->start_distance + dot_a;
    b = p->end_distance + dot_b;
    if (idx == 0) {
        ok_b = -thresh <= b;
        ok_a = pos->z < 0.0f;
        if (is_loop) {
            ok_a = 1;
        }
    } else if (idx == count - 1) {
        ok_b = pos->z >= 0.0f;
        ok_a = -thresh <= a;
        if (is_loop && stage_get_course_id() != 41) {
            ok_b = 1;
        }
    } else {
        ok_b = -thresh <= b;
        ok_a = -thresh <= a;
    }
    if (!ok_a || !ok_b) {
        if (stage_get_course_id() == 7 && idx >= 32 && idx <= 43) {
            if (p->start.z - 0.3f <= pos->z && pos->z <= p->end.z + thresh) {
                return idx;
            }
        }
        return -1;
    }
    return idx;
}

/* fzgx:end coli_check_in_sect */

/* fzgx:begin coli_draw_no_road */
void coli_draw_no_road(void *self, void *frame, f32 t) {
    coli_apply_node_curves((void *)self, (void *)frame, (void *)0, t);
}
/* fzgx:end coli_draw_no_road */

/* fzgx:begin coli_draw_road_line */
#define GX_FIFO (*(volatile f32 *)GX_FIFO_BASE)  /* fzgx-allow: A2,S2 GX write-gather FIFO (hw_regs.h) */

static inline void gx_pos3(f32 x, f32 y, f32 z) {
    GX_FIFO = x;
    GX_FIFO = y;
    GX_FIFO = z;
}

void coli_draw_road_line(uintptr_t road_scale, f32 left, f32 right) {
    f32 *width = (f32 *)road_scale;
    int hasLeft;
    int hasRight;
    Vec3 f;
    Vec3 e;
    Vec3 d;
    Vec3 c;
    Vec3 b;
    Vec3 a;

    hasLeft = 0.0f != left;
    hasRight = 0.0f != right;
    vec_set_xyz(&a, -0.5f, 0.0f, 0.0f);
    a.x *= *width;
    mathutil_mtxA_tf_point(&a, &a);
    vec_set_xyz(&b, 0.5f, 0.0f, 0.0f);
    b.x *= *width;
    mathutil_mtxA_tf_point(&b, &b);
    if (hasLeft) {
        vec_set_xyz(&c, -0.5f, 0.0f, 0.0f);
        c.x *= *width;
        mathutil_mtxA_tf_point(&c, &c);
        vec_set_xyz(&d, -0.5f, left, 0.0f);
        d.x *= *width;
        mathutil_mtxA_tf_point(&d, &d);
    }
    if (hasRight) {
        vec_set_xyz(&e, 0.5f, 0.0f, 0.0f);
        e.x *= *width;
        mathutil_mtxA_tf_point(&e, &e);
        vec_set_xyz(&f, 0.5f, right, 0.0f);
        f.x *= *width;
        mathutil_mtxA_tf_point(&f, &f);
    }
    mathutil_mtxA_push();
    mathutil_mtxA_from_mtxB();
    gxutil_load_pos_nrm_mtxA();
    GXBegin(0xb0, 0, 2);
    GX_FIFO = a.x;
    GX_FIFO = a.y;
    GX_FIFO = a.z;
    GX_FIFO = b.x;
    GX_FIFO = b.y;
    GX_FIFO = b.z;
    if (hasLeft) {
        GXBegin(0xb0, 0, 2);
        gx_pos3(c.x, c.y, c.z);
        gx_pos3(d.x, d.y, d.z);
    }
    if (hasRight) {
        GXBegin(0xb0, 0, 2);
        gx_pos3(e.x, e.y, e.z);
        gx_pos3(f.x, f.y, f.z);
    }
    mathutil_mtxA_pop();
}
#undef GX_FIFO
/* fzgx:end coli_draw_road_line */

/* fzgx:begin coli_draw_flat_road */
void coli_draw_flat_road(RoadDrawFrame *self, void *frame, f32 t) {
    f32 right_height;
    f32 left_height;

    coli_apply_node_curves((void *)self, (void *)frame, (void *)0, t);
    if ((self->flags & 0x800) != 0) {
        right_height = self->right_height;
    } else {
        right_height = 0.0f;
    }
    if ((self->flags & 0x400) != 0) {
        left_height = self->left_height;
    } else {
        left_height = 0.0f;
    }
    coli_draw_road_line( (uintptr_t)(frame), left_height, right_height);
}
/* fzgx:end coli_draw_flat_road */

/* fzgx:begin coli_draw_surface_strip */
void coli_draw_surface_strip(void *self, void *frame, f32 t) {
    coli_apply_node_curves((void *)self, (void *)frame, (void *)0, t);
    coli_draw_road_line( (uintptr_t)(frame), 1.0f, 1.0f);
}
/* fzgx:end coli_draw_surface_strip */

/* fzgx:begin coli_draw_modulated_road */
void coli_draw_modulated_road(RoadDrawFrame *self, void *frame) {
    f32 right_height;
    f32 left_height;

    if ((self->flags & 0x800) != 0) {
        right_height = self->right_height;
    } else {
        right_height = 0.0f;
    }
    if ((self->flags & 0x400) != 0) {
        left_height = self->left_height;
    } else {
        left_height = 0.0f;
    }
    coli_draw_road_line( (uintptr_t)(frame), left_height, right_height);
}
/* fzgx:end coli_draw_modulated_road */

/* fzgx:begin coli_draw_cylinder_road */
/* 0.0f */

/* 0.5f */

#include "dolphin/GXVert.h"

void coli_draw_cylinder_road(void *entity, Vec3 *scale, f32 t) {
    Vec3 points[16];
    Vec3 *point;
    s32 i;
    s32 angle;

    coli_apply_node_curves((void *)entity, (void *)scale, (void *)NULL, t);
    point = points;
    for (i = 0, angle = 0; i < 16; i++, angle += 0x1000) {
        vec_set_xyz(point, 0.5f * mathutil_sin(angle), 0.5f * mathutil_sin(angle + 0x4000), 0.0f);
        point->x *= scale->x;
        point->y *= scale->y;
        mathutil_mtxA_tf_point( (Vec3 *)(point), (Vec3 *)(point));
        point++;
    }
    mathutil_mtxA_push();
    mathutil_mtxA_from_mtxB();
    gxutil_load_pos_nrm_mtxA();
    point = points;
    GXBegin(0xB0, 0, 17);
    for (i = 0; i < 16; i++) {
        GXPosition3f32(point->x, point->y, point->z);
        point++;
    }
    GXPosition3f32(points[0].x, points[0].y, points[0].z);
    mathutil_mtxA_pop();
}
/* fzgx:end coli_draw_cylinder_road */

/* fzgx:begin coli_draw_open_cylinder_road */

#include "dolphin/GXVert.h"

void coli_draw_open_cylinder_road(StcoliDrawEntity *entity, f32 *scale, f32 time) {
    Vec3 v;
    Vec3 pts[16];
    Vec3 *p;
    s32 i;
    s32 angle;
    f32 t;
    StcoliChildNode *child;
    StcoliCurveSrc *src;

    coli_apply_node_curves((void *)entity, (void *)scale, (void *)NULL, time);
    p = pts;
    for (i = 0, angle = 0; i < 16; i++, angle += 0x1000) {
        vec_set_xyz(p, 0.5f * mathutil_sin(angle), 0.5f * mathutil_sin(angle + 0x4000), 0.0f);
        p->x *= scale[0];
        p->y *= scale[1];
        mathutil_mtxA_tf_point((void *)p, (void *)p);
        p++;
    }
    mathutil_mtxA_push();
    mathutil_mtxA_from_mtxB();
    gxutil_load_pos_nrm_mtxA();
    p = pts;
    GXBegin(0xb0, 0, 17);
    for (i = 0; i < 16; i++) {
        GXPosition3f32(p->x, p->y, p->z);
        p++;
    }
    GXPosition3f32(pts[0].x, pts[0].y, pts[0].z);
    mathutil_mtxA_pop();

    if (entity->count == 1) {
        child = entity->children;
        src = child->curves;
        if (src->scale_y_keys != NULL) {
            t = bg_curve_eval(time, src->scale_y_key_count, src->scale_y_keys);
        } else {
            t = child->scale_y;
        }
        t = -0.5f + t;
        vec_set_xyz(&v, 0.5f, t, 0.0f);
        v.x *= scale[0];
        v.y *= scale[1];
        p = pts;
        mathutil_mtxA_tf_point((void *)&v, p);
        p++;
        v.x = -v.x;
        mathutil_mtxA_tf_point((void *)&v, p);
        mathutil_mtxA_push();
        mathutil_mtxA_from_mtxB();
        gxutil_load_pos_nrm_mtxA();
        GXBegin(0xb0, 0, 2);
        GXPosition3f32(pts[0].x, pts[0].y, pts[0].z);
        GXPosition3f32(pts[1].x, pts[1].y, pts[1].z);
        mathutil_mtxA_pop();
    }
}

#undef GAME_MAIN_REL_CAR_TEST_TYPES_H
/* fzgx:end coli_draw_open_cylinder_road */

/* fzgx:begin coli_draw_capsule_road */

#include "dolphin/GXVert.h"

void coli_draw_capsule_road(CapsuleDrawNode *obj, Vec3 *scale, f32 t) {
    Vec3 *q;
    Vec3 *b;
    Vec3 *p;
    f32 width;
    f32 diameter;
    f32 value;
    s32 i;
    s32 j;
    CapsuleDrawCurves *anim;
    s32 angle;
    Vec3 buf[18];

    anim = obj->curves;
    if (anim->pos_x_keys != NULL) {
        value = bg_curve_eval(t, anim->pos_x_key_count, anim->pos_x_keys);
    } else {
        value = obj->pos_x;
    }
    width = PPC_FABS(value * (2.0f * scale->x));
    if (anim->scale_y_keys != NULL) {
        value = bg_curve_eval(t, anim->scale_y_key_count, anim->scale_y_keys);
    } else {
        value = obj->scale_y;
    }
    diameter = PPC_FABS(value * scale->y);

    b = buf;
    for (i = 0; i < 2; i++) {
        mathutil_mtxA_push();
        mathutil_mtxA_translate_x(width * ((i == 0) ? 0.5f : -0.5f));
        angle = (i == 0) ? 0 : 0x8000;
        q = b;
        for (j = 0; j <= 8; j++) {
            vec_set_xyz(q, 0.5f * mathutil_sin(angle), 0.5f * mathutil_sin(angle + 0x4000), 0.0f);
            q->x *= diameter;
            q->y *= diameter;
            mathutil_mtxA_tf_point((void *)q, (void *)q);
            angle += 0x1000;
            q++;
            b++;
        }
        mathutil_mtxA_pop();
    }

    mathutil_mtxA_push();
    mathutil_mtxA_from_mtxB();
    gxutil_load_pos_nrm_mtxA();
    p = buf;
    GXBegin(0xB0, 0, 19);
    for (i = 0; i < 18; i++) {
        GXPosition3f32(p->x, p->y, p->z);
        p++;
    }
    GXPosition3f32(buf[0].x, buf[0].y, buf[0].z);
    mathutil_mtxA_pop();
}
#undef GAME_MAIN_REL_CAR_TEST_TYPES_H
/* fzgx:end coli_draw_capsule_road */

/* fzgx:begin coli_pass_time_extension_gate */
#define GAME_MAIN_REL_STCOLI_TYPES_H

#define GAME_VEC3_H

s32 coli_pass_time_extension_gate(Vec3 *end, Vec3 *start, u32 *mask) {
    s32 result;
    s32 i;
    s32 first;
    CourseGate *gate;
    Vec3 local_end;
    Vec3 local_start;
    Vec3 delta;
    Vec3 hit;
    f32 sx;
    f32 sy;
    f32 t;
    s32 below1;

    result = -1;
    if (stage_get_course_id() == -1) {
        return -1;
    }
    if (stcoli_data == NULL) {
        return -1;
    }
    first = PPC_CNTLZW(*mask);
    mathutil_mtxA_push();
    for (i = first, gate = &stcoli_data->gates[first]; i < stcoli_data->gate_count; i++, gate++) {
        if (!coli_bit(*mask, i)) {
            continue;
        }
        mathutil_mtxA_from_translate(gate);
        if (gate->rot_z) {
            mathutil_mtxA_rotate_z(gate->rot_z);
        }
        if (gate->rot_y) {
            mathutil_mtxA_rotate_y(gate->rot_y);
        }
        if (gate->rot_x) {
            mathutil_mtxA_rotate_x(gate->rot_x);
        }
        mathutil_mtxA_rigid_invert();
        mathutil_mtxA_tf_point(end, &local_end);
        mathutil_mtxA_tf_point(start, &local_start);
        below1 = local_start.z < 0.0f;
        if (!(local_end.z < 0.0f) || below1) {
            continue;
        }
        sx = 0.5f * (10.0f * gate->width);
        sy = 0.5f * (10.0f * gate->height);
        local_end.x /= sx;
        local_end.y /= sy;
        local_start.x /= sx;
        local_start.y /= sy;
        psvec_sub_vec3(&local_end, &local_start, &delta);
        t = -(local_end.z / delta.z);
        psvec_scale_add(&local_end, &delta, t, &hit);
        if (gate->round) {
            f32 xx = hit.x * hit.x;
            f32 yy = hit.y * hit.y;
            if (xx + yy <= 1.0f) {
                result = i;
                break;
            }
        } else if ((-1.0f) <= hit.x && hit.x <= 1.0f && (-1.0f) <= hit.y && hit.y <= 1.0f) {
            result = i;
            break;
        }
    }
    mathutil_mtxA_pop();
    if (result >= 0) {
        *mask &= 0xFFFFFFFFu >> (result + 1);
    }
    return result;
}
#undef GAME_MAIN_REL_STCOLI_TYPES_H
#undef GAME_VEC3_H

/* Unknown retail object: three colour tables and an offset vector after the last literal of coli.c
 * (.rodata 7C4..83F). No retail code reads them; the debug drawing that used them is not linked. */

static const GXColor coli_debug_colors_a[11] = {
    {0xC0, 0xC0, 0xC0, 0xFF}, {0x40, 0x40, 0xFF, 0xFF}, {0x40, 0xFF, 0x40, 0xFF}, {0xFF, 0x40, 0x40, 0xFF},
    {0x40, 0xFF, 0xFF, 0xFF}, {0xFF, 0xFF, 0x40, 0xFF}, {0xFF, 0x40, 0xFF, 0xFF}, {0x40, 0x40, 0x40, 0xFF},
    {0xFF, 0xFF, 0xFF, 0xFF}, {0xFF, 0xC0, 0xC0, 0xFF}, {0xC0, 0xFF, 0xC0, 0xFF},
};
static const GXColor coli_debug_colors_b[11] = {
    {0xFF, 0xFF, 0xFF, 0xFF}, {0x60, 0x60, 0xFF, 0xFF}, {0x60, 0xFF, 0x60, 0xFF}, {0xFF, 0x60, 0x60, 0xFF},
    {0x60, 0xFF, 0xFF, 0xFF}, {0xFF, 0xFF, 0x60, 0xFF}, {0xFF, 0x60, 0xFF, 0xFF}, {0x60, 0x60, 0x60, 0xFF},
    {0xFF, 0xFF, 0xFF, 0xFF}, {0xFF, 0xC0, 0xC0, 0xFF}, {0xC0, 0xFF, 0xC0, 0xFF},
};
static const Vec3 coli_debug_offset = {0.0f, 0.0f, -10.0f};
static const GXColor coli_debug_colors_c[6] = {
    {0x80, 0x80, 0x80, 0xFF}, {0x80, 0x80, 0x80, 0xFF}, {0x40, 0x80, 0x40, 0xFF},
    {0x60, 0x80, 0x60, 0xFF}, {0xFF, 0xFF, 0xFF, 0xFF}, {0xFF, 0xFF, 0x00, 0xFF},
};

/* Unknown retail object: .data 56D0, the words -1 and 0, no retail reader */
s32 coli_unread_minus_one_pair[2] = {-1, 0};
/* fzgx:end coli_pass_time_extension_gate */
