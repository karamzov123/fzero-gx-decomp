/* Built with -fp_contract off (TU-wide build setting, MWCC's default; SMB1's game code from the same engine builds this way).
 * Retail fuses only the sums of squares and dot products of the math library's inline-asm kernels. */
#include "dolphin/gx/GXStruct.h"
#include "game/effect.h"
#include "types.h"
#include "game/scene_models.h"
#include "rel/main_rel/objput_api.h"
#include "rel/main_rel/frustum.h"
#include "rel/main_rel/camera_view.h"
#include "dolphin/gx/GXFunc.h"
#include "dol/gxutil.h"
#include "dol/mathutil.h"
#include "dol/mem_util.h"
#include "msl/string.h"
#include "rel/main_rel/heap.h"
#include "version.h"
#include "ppc_intrinsics.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/background_curve.h"
#include "dolphin/types.h"
#include "dolphin/hw_regs.h"
#include "dolphin/os/OSCache.h"
#include "dolphin/os/OSFastCast.h"
#include "game/vec3.h"
#include "game/main_rel/sprites.h"
#include "dol/av_model.h"
#include "mathutil.h"
#include "mathutil_mtxA_set_translate.h"
#include "mathutil_sum_of_sq_2.h"
#include "mathutil_vec_cross_prod.h"
#include "mathutil_vec_distance_sq.h"
#include "mathutil_vec_dot_prod.h"
#include "psvec.h"
#include "lc_mtx.h"
#include "rel/main_rel/camera.h"
#include "rel/main_rel/car_test.h"

#define EFFECT_MODEL(index) ((void *)effect_models->entries[index].model)

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} GravityDir;

/* _prologue */

/* _prologue */

/* _prologue */
typedef struct {
    u8 node[8];
    EffectObject *data;
} EmergencyDrawNode;

/* _prologue */
typedef struct {
    u8 pad_0[0x10];
    u32 timer;
    u8 pad_14[0x20];
    void *model;
    void *tex;
    u8 pad_3c[0x18];
    s16 rot_x;
    u8 pad_56[0x4];
    u16 rot_vel_x;
    u8 pad_5c[0x58];
    f32 intensity;
} HboardPlaneEffect;

/* _prologue */
typedef struct {
    u8 pad_00[0x8];
    void *owner;
} BreakBallDrawNode;

/* _prologue */
typedef struct {
    u8 pad20[0x20];
    void *image;
} HboardExitTex;

/* _prologue */
typedef struct {
    u8 pad38[0x38];
    HboardExitTex *tex;
} HboardExitEffect;

/* effect_init */


/* Effect */

/* effect_exit */

/* EffectDispBefore */

/* EffectDispBefore */


/* effect_spawn */

/* effect_spawn_for_car */

/* effect_free_type */

/* effect_update_drift_ptcl */

/* effect_draw_drift_ptcl */
/* effect_draw_drift_ptcl */

/* effect_init_carstab_srip01 */

/* effect_update_carstab_srip01 */

/* effect_draw_carstab_srip01 */

/* effect_draw_carstab_srip01 */
typedef struct {
    f32 m[12];
} Mtx;

/* effect_draw_carstab_srip01 */
typedef struct {
    u8 pad_0[0x8];
    Vec3 center;
    f32 radius;
} NodeObj;

/* effect_draw_carstab_srip01 */

/* effect_init_car_thunder01 */

/* effect_update_car_thunder01 */

/* effect_draw_car_thunder01 */




/* effect_draw_car_thunder01 */
typedef struct {
    Vec3 pos;
    GXColor color;
} ThunderVertex;

/* effect_draw_car_thunder01 */
/* effect_draw_car_thunder01 */





/* effect_draw_car_thunder01 */

/* effect_draw_car_thunder01 */
typedef struct {
    u8 pad_0[0x3ba];
    s16 lod;
} EffectCarLod;

/* effect_draw_car_thunder01 */
typedef struct {
    u8 pad_0[0x475];
    u8 camera_slot;
} EffectCarBody;

/* effect_init_rocket_start_e3scn */

/* effect_update_rocket_start_e3scn */

/* effect_update_rocket_start_e3scn */

/* effect_update_rocket_start_e3scn */

/* effect_init_rstart_e3scn_ptcl */








/* effect_update_rstart_e3scn_ptcl */

/* effect_update_rstart_e3scn_ptcl */

/* effect_draw_rstart_e3scn_ptcl */

/* effect_draw_rstart_e3scn_ptcl */

/* effect_init_rstart_e3scn_ptclfrag */

/* effect_update_rstart_e3scn_ptclfrag */

/* effect_draw_rstart_e3scn_ptclfrag */

/* effect_init_rstart_e3scn_ring */

/* effect_init_rstart_e3scn_ring */

/* effect_update_rstart_e3scn_ring */

/* effect_draw_rstart_e3scn_ring */

/* effect_draw_rstart_e3scn_ring */
typedef struct {
    u8 pad_0[0x14];
    f32 radius;
} RingDrawModel;

/* effect_draw_rstart_e3scn_ring */
typedef struct {
    u8 pad_8[8];
    Vec3 vec;
} RingCullModel;

/* effect_draw_rstart_e3scn_ring */

/* effect_init_car_front_thunder */

/* effect_update_car_front_thunder */

/* effect_draw_car_front_thunder */

/* effect_draw_car_front_thunder */

/* effect_draw_car_front_thunder */

/* effect_draw_car_front_thunder */
typedef struct {
    Vec3 pos;
    GXColor color;
} FrontThunderPoint;

/* effect_draw_car_front_thunder */
typedef struct {
    f32 y, z;
} FrontThunderOffset;

/* effect_init_car_front_thunder_out */


/* effect_update_car_front_thunder_out */

/* effect_draw_car_front_thunder_out */
typedef struct {
    u32 x;
    u32 y;
    u32 z;
} Triple;

/* effect_draw_car_front_thunder_out */

/* effect_draw_car_front_thunder_out */
typedef struct { Vec3 pos; s32 color; } FrontThunderOutVertex;

/* effect_init_car_belt */

/* effect_init_car_belt */

/* effect_update_car_belt */

/* effect_draw_car_belt */

/* effect_draw_car_belt */
/* effect_init_car_smoke */

/* effect_update_car_smoke */

/* effect_draw_car_smoke */

/* effect_draw_car_smoke */

/* effect_draw_car_smoke */

/* effect_init_car_repair */

/* effect_update_car_repair */

/* effect_draw_car_repair */

/* effect_draw_car_repair */
struct EffectTmpMtx {
	u8 data[0x30];
};

/* effect_draw_car_repair */
/* effect_draw_car_repair */
/* effect_init_car_spark */

/* effect_update_car_spark */

/* effect_update_car_spark */

/* effect_draw_car_spark */
typedef struct {
    u8 data[0x10];
} CamEntry;

/* effect_draw_car_spark */

/* effect_draw_car_spark */
typedef struct {
    Vec3 pos;
    u8 color[4];
} SparkLineVertex;

/* effect_draw_car_spark */
/* effect_init_car_thunder02 */


/* effect_draw_car_thunder02 */

/* effect_draw_car_thunder02 */
typedef struct FnLocal {
    u8 data[0x10];
} FnLocal;

/* effect_draw_car_thunder02 */
typedef struct FnNode {
    u8 pad4[4];
    void (*callback)(void);
    EffectObject *object;
} FnNode;

/* effect_draw_car_thunder02_node */


/* effect_draw_car_thunder02_node */
struct Thunder02DrawNode { u8 pad_0[8]; void *owner; };

/* effect_draw_car_thunder02_node */
typedef struct {
    u8 pad_00[0x10];
    u32 timer;
    u8 pad_14[0x4];
    s16 car_index;
    u8 pad_1A[0x2];
    Vec3 color;
    f32 scale;
    u8 pad_2C[0x10];
    Vec3 pos;
    u8 pad_48[0xC];
    s16 rot_x;
    s16 rot_y;
    u8 pad_58[0x18];
    Vec3 dir;
    u8 pad_7C[0xC];
    Vec3 end;
    Vec3 ctrl_pos;
    u8 pad_A0[0xC];
    s16 max_line_width;
    u8 pad_AE[0x4];
    u16 is_ufo;
    f32 intensity;
} Thunder02Effect;

/* effect_draw_car_thunder02_node */

/* effect_draw_car_thunder02_node */
typedef struct { Vec3 pos; GXColor color; } Thunder02Vertex;

/* effect_init_car_thunder03 */


/* effect_update_car_thunder03 */

/* effect_update_car_thunder03 */
typedef struct {
    u8 pad_000[0x475];
    u8 camera_slot;
} Thunder03CarBody;

/* effect_draw_car_thunder03 */

/* effect_draw_car_thunder03 */



/* effect_draw_car_thunder03 */
typedef struct {
    u8 pad_0[0x8];
    Vec3 pos;
    u8 pad_14[0x10];
    void *tex;
} ThunderModel;

/* effect_draw_car_emergency */

/* effect_draw_car_emergency */
typedef struct {
    u8 next[4];
    void (*callback)(void);
    EffectObject *owner;
} FZeroEvent;

/* effect_init_bg_thunder01 */

/* effect_exit_bg_thunder01 */

/* effect_update_bg_thunder01 */

/* effect_draw_bg_thunder01 */

/* effect_draw_bg_thunder01 */



/* effect_init_car_leaf */

/* effect_update_car_leaf */

/* effect_update_car_leaf */

/* effect_draw_car_leaf */

/* effect_init_car_hitmark */

/* effect_update_car_hitmark */

/* effect_update_car_hitmark */

/* effect_draw_car_hitmark */

/* effect_draw_car_hitmark */
typedef struct {
    u8 pad[0x3c];
    GXColor color;
} HitmarkQuad;

/* effect_draw_car_hitmark */
typedef struct {
    u8 pad_00[0x1C];
    f32 r;          /* 0x1C */
    f32 g;          /* 0x20 */
    f32 b;          /* 0x24 */
    f32 size;       /* 0x28 */
    u8 pad_2C[0x8];
    void *obj;      /* 0x34 */
    u8 pad_38[0x4];
    f32 x;          /* 0x3C */
    f32 y;          /* 0x40 */
    f32 z;          /* 0x44 */
    u8 pad_48[0x6C];
    f32 intensity;  /* 0xB4 */
} HitmarkEffect;








/* effect_update_car_hitmark2 */

/* effect_draw_car_hitmark2 */

/* effect_draw_car_hitmark2 */



/* effect_draw_car_hitmark2 */
typedef struct HitmarkMtx {
    f32 m[12];
} HitmarkMtx;

/* effect_init_car_turbo_end */

/* effect_update_car_turbo_end */

/* effect_update_car_turbo_end */

/* effect_draw_car_turbo_end */

/* effect_exit_car_turbo_end */

/* effect_init_car_jump_ptcl */

/* effect_update_car_jump_ptcl */

/* effect_draw_car_jump_ptcl */

/* effect_draw_car_jump_ptcl */
typedef struct JumpPtclQuad {
f32 half_size;
f32 cull_radius;
f32 mtx[3][4];
f32 flags;
u8 r, g, b, a;
} JumpPtclQuad;

/* effect_init_hboard_plane_impl */
typedef struct {
    u8 pad_0[0x20];
    void *image;
} EffectChild;



/* effect_update_hboard_plane_impl */
typedef struct HboardPlaneEffectView {
    u8 state;
    u8 pad1[0xF];
    s32 timer;
    u8 pad14[4];
    s16 car_index;
    u8 pad1a[0x0E];
    f32 scale;
    f32 scale_speed;
    u8 pad30[0x0C];
    f32 pos[3];
    f32 vel_x;
    f32 vel_y;
    f32 vel_z;
    s16 rot_x;
    u8 pad56[4];
    s16 rot_vel_x;
    u8 pad5c[0x38];
    f32 local_pos[3];
    u8 pada0[0x14];
    f32 intensity;
} HboardPlaneEffectView;




/* effect_draw_hboard_plane_distort_tex */
typedef struct HboardTexObjData {
    u32 dummy[8];
} HboardTexObj;

/* effect_setup_hboard_plane_tev */
typedef struct { u32 dummy[8]; } HboardScreenTexObj;

/* effect_init_car_water */

/* effect_update_car_water */

/* effect_draw_car_water */

/* effect_draw_car_water */

/* effect_draw_car_water */


/* effect_init_car_water_smoke */

/* effect_draw_car_water_smoke */


/* effect_init_car_spin_atk */

/* effect_init_car_spin_atk */

/* effect_reset_car_spin_atk_trail */

/* effect_reset_car_spin_atk_trail */
typedef struct SpinAtkEffect {
    u8 state_to_timer[0x14];
    u32 segment_count;
    u8 car_index_to_model[0x20];
    Vec3 *trail;
    Vec3 pos;
    u8 vel_to_rot_y[0x10];
    u16 trail_head3;
    u8 rot_vel[0x06];
    Vec3 prev_pos;
    u8 dir_to_per_type_vec_b[0x40];
    u16 trail_head0;
    u16 trail_head1;
    u16 trail_head2;
} SpinAtkEffect;

/* effect_update_car_spin_atk */

/* effect_update_car_spin_atk */

/* effect_draw_car_spin_atk */
struct LocalData {
    u8 data[0x10];
};

/* effect_draw_car_spin_atk */
struct SpinAtkDrawNode {
    u8 data[4];
    void (*callback)(void);
    void *owner;
};

/* effect_draw_car_spin_atk */

/* effect_draw_car_spin_atk_node */


/* effect_draw_car_spin_atk_node */
struct SpinAtkTrailRow { Vec3 a[8]; };

/* effect_draw_car_spin_atk_node */
struct SpinAtkNodeArg { u8 pad_0[8]; void *owner; };

/* effect_draw_car_spin_atk_node */


/* effect_draw_car_spin_atk_node */





/* effect_init_car_break_smoke */

/* effect_draw_car_break_smoke */

/* effect_draw_car_break_smoke */
typedef struct EffectNode {
    char pad0[4];
    void (*callback)(void);
    void *owner;
} EffectNode;

/* effect_draw_smoke_node */

/* effect_draw_smoke_node */
typedef struct { u8 pad[0x14]; f32 radius; } SmokeModelView;

/* effect_draw_smoke_node */
typedef struct {
 u8 pad0[0x10]; s32 timer;
 u8 pad14[8]; f32 r,g,b,size;
 u8 pad2c[8]; SmokeModelView *model;
 u8 pad38[4]; Vec3 pos;
 u8 pad48[0x66]; s16 angle;
} SmokeEffectView;

/* effect_draw_smoke_node */
typedef struct { u8 pad[8]; SmokeEffectView *obj; } ArgObj;

/* effect_update_car_break_start_ptcl */

/* effect_update_car_break_start_ptcl */

/* effect_update_car_break_ptcl */

/* effect_update_car_break_ptcl */
typedef struct {
    u8 pad_0[0x14];
    f32 radius;
} BreakPtclModel;

/* effect_update_car_break_ptcl */

/* effect_init_car_break_ball */


/* effect_update_car_break_ball */

/* effect_update_car_break_ball */
typedef struct { f32 values[12]; } ClosureEffectMatrix;

/* effect_draw_car_break_ball */
typedef struct {
    u32 pad_00;
    void (*callback)(void);
    void *owner;
} Event;

/* effect_draw_car_break_ball */

/* effect_draw_car_break_ball_node */


/* effect_init_car_break_ball_bomb */

/* effect_update_car_break_ball_bomb */

/* effect_draw_car_break_ball_bomb */
typedef struct {
    u32 next;
    void (*callback)(void);
    void *owner;
} EffectEvent;

/* effect_draw_car_break_ball_bomb */

/* effect_draw_car_break_ball_bomb_node */

/* effect_draw_car_break_ball_bomb_node */

/* effect_draw_car_break_ball_bomb_node */
typedef struct {
    u8 pad_0[0x8];
    EffectObject *owner;
} BreakBombDrawNode;


/* effect_draw_car_break_ball_bomb_node */
typedef struct {
    u8 pad_0[0x8];
    Vec3 pos;
    u8 pad_14[0x10];
    void *tex;
} BreakBombModel;

/* effect_init_car_bomb_fire */

/* effect_update_car_bomb_fire */

/* effect_draw_car_bomb_fire */

/* effect_draw_car_bomb_fire */
struct BombFireMtx {
	u8 data[0x30];
};

/* effect_draw_car_bomb_fire */
/* effect_draw_car_bomb_fire */
/* effect_init_car_ufo */

/* effect_update_car_ufo */
typedef struct EffectCarRestartView {
    u8 pad_0[0x214];
    u16 restart_timer;
} EffectCarRestartView;

/* effect_update_car_ufo */

/* effect_draw_car_ufo */

/* effect_init_car_bomb_ctrl */

/* effect_update_car_bomb_ctrl */
struct BombGroundNormal {
    u32 x;
    u32 y;
    u32 z;
};

/* effect_update_car_bomb_ctrl */
typedef struct {
    u32 x;
    u32 y;
    u32 z;
} BombPrevPos;

/* effect_update_car_bomb_ctrl */

/* effect_update_car_bomb_ctrl */
typedef struct { f32 x, y, z, pad; } EffectPaddedVec;

/* effect_update_car_bomb_ctrl */
typedef struct { EffectPaddedVec a, b, c; } EffectPaddedVecTriple;

/* effect_update_car_bomb_ctrl */

/* effect_draw_car_bomb_ctrl */

/* effect_draw_car_bomb_ctrl */
typedef struct {
	u8 pad_0[0x30];
} VecObj;



/* effect_draw_car_bomb_ctrl */

/* effect_init_car_dirt */

/* effect_update_car_dirt */

/* effect_update_car_dirt */
typedef struct {
    f32 x, y, z;
    u8  pad[40];
} Vec3fBig;

/* effect_update_car_dirt */

/* effect_draw_car_dirt */

/* effect_init_car_bomb_missile */

/* effect_update_car_bomb_missile */


/* effect_draw_car_bomb_missile */


/* effect_draw_car_bomb_missile */

/* effect_update_car_bomb_missile_smoke */

/* effect_draw_car_bomb_missile_smoke */

/* effect_draw_car_bomb_missile_smoke */
typedef struct SmokeDrawNode {
    u8 pad0[4];
    void (*callback)(void);
    EffectObject *owner;
} SmokeDrawNode;

extern u32 GXGetTexBufferSize(u16 width, u16 height, u32 format, u8 mipmap, u8 max_lod);
extern void GXInitTexObj(void *obj, void* image_ptr, u16 width, u16 height, u32 format, u32 wrap_s, u32 wrap_t, u8 mipmap);
extern u32 camera_get_current_view_flags(void);
extern s16 camera_get_view_preset_id(u32);
struct TrackQuery;
struct CurveCache;
struct CarBody;
extern s32 coli_sweep_course(Vec3 *end, Vec3 *start, f32 *outT, Vec3 *normal, u32 mask, s32 *sects, s32 branch_record_count, struct TrackQuery *ctx, struct CurveCache *curve_cache, struct CarBody *racer);
extern void timer_slot_start(u32);
extern u32 timer_slot_elapsed_us(s32 slot);
extern s16 game_get_submode(void);
extern s32 game_is_paused2(void);
extern s32 game_are_effects_disabled(void);
extern u32 game_are_car_effects_disabled(void);
extern void alloc_free_delayed(int heap, void *allocation, u32 size, const char *file, int line);
extern void *ord_tbl_get_entry_for_pos(void *);
extern void ord_tbl_insert_node(void *, void *);
extern void *ord_tbl_alloc_node(u32 size);
extern void objput_draw_model(void *);
extern void objput_draw_model_culled(void *object);
extern void objput_draw_model_culled_mtxA(void *object);
extern void objput_queue_model(void *);
extern void objput_set_cull_radius_scale(f32);
extern void objput_set_alpha(f32);
extern void objput_set_z_mode(u8 compareEnable, u8 compareFunc, u8 updateEnable);
extern u32 objput_load_or_clear_tex_mtxs(s32);
extern void objput_set_tex_mtx(s32, void *);
extern void objput_set_mul_color(f32, f32, f32, f32);
extern void avline_set_line_width(u8);
extern void avline_set_blend(u32, u32, u32, u32);
extern void avline_draw_seg_vtx(void *, void *);
extern void avline_draw_strip_vtx(u16, void *);
extern void avline_init_pool(void);
extern void avline_free_pool(void);
extern void avline_reset_pool(void);
extern s32 avline_add_buffered(u16, u16, void *);
extern s32 camera_is_sphere_visible(void *, f32);
extern void effect_car_init(void *effect);
extern void effect_car_exit(void *effect);
extern void effect_car_update(void *effect);
extern void effect_car_draw(void *effect);
extern void effect_car_colip_init(void *effect);
extern void effect_car_colip_update(void *effect);
extern s32 camera_is_view_driving(u8);
extern s32 camera_is_car_viewed(u8);
extern void *car_get_body(int);
extern u32 car_get_ground_normal(u32, struct BombGroundNormal *);
extern void car_get_pos(int, void *);
extern void car_get_body_mtx(int, void *);
extern void car_get_model_mtx(int, void *);
extern u32 car_get_flags(int);
extern u32 car_get_surface_flags(int);
extern f32 car_get_speed(int);
extern void car_get_prev_pos(int, void *);
extern s8 car_get_camera_slot(int);
extern void car_get_effect_pos(u32, Vec3 *);
extern void *car_get_data(s8);
extern u32 car_get_sect(u32 index);
extern void *background_find_model(const char *, s32);
extern void bg_draw_sprite(BgSprite *sprite);
extern void ptclput_init(void);
extern void ptclput_free(void);
extern void ptclput_reset(void);
extern f32 get_perspective_tan(void);
extern void debug_text_puts(const char *);
extern void GXCopyTex(void* dest, u8 clear);
extern void mathutil_mtxA_rigid_inv_tf_origin(void *);
extern void mathutil_mtxA_rigid_inv_tf_vec(Vec3 *, Vec3 *);
extern void mathutil_calc_look_at_pitch_yaw(void *, void *, s16 *, s16 *);
extern void mathutil_vec_to_pitch_yaw(void *, s16 *, s16 *);
extern void mathutil_mtxA_to_yaw_pitch_roll(s16 *, s16 *, s16 *);
extern void mathutil_mtx_slerp_rotation(f32, Vec3 *, Vec3 *, void *);
extern void mathutil_mtx_nlerp_rotation(f32 t, void *unused_second_arg, void *to_rows, void *out);
extern void gx_cache_set_ind_tex_order(s32, s32, s32);
extern void gx_cache_set_ind_tex_mtx(int, void *, s8);
extern void gx_cache_set_tev_indirect(s32, s32, s32, s32, s32, s32, s32, u8, u8, s32);
extern void gx_cache_set_tex_copy_src(u16, u16, u16, u16);
extern void gx_cache_set_tex_copy_dst(u16, u16, s32, u8);
extern f32 mathutil_sin(s32);
extern void mathutil_sin_cos(s16,void *);
#ifdef __MWERKS__
extern s16 mathutil_atan2(f32, f32);
#else
extern s32 mathutil_atan2(f32, f32);
#endif
extern void mathutil_vec_lerp(void *, void *, void *, f32);
extern void mathutil_vec_set_len(void *, void *, f32);
extern void mathutil_mtxA_set_3x3_identity(void);
extern void mathutil_mtxA_from_scale_uniform(f32);
extern void mathutil_mtxA_from_rotate_y(s16);
extern void mathutil_mtxA_set_3x3_rotate_y(s32);
extern void mathutil_mtxA_normalize_axes(void);
extern void mathutil_mtxA_rigid_invert(void);
extern void mathutil_mtxA_mult_left(void *);
#include "dol/boot_picture.h"
extern u32 game_rand_seed;
#include "game/game_main.h"
#include "game/scene_work.h"
#include "mathutil_data.h"
extern void mathutil_mtxA_rotate_x(s32 value);
#ifdef __MWERKS__
extern void mathutil_mtxA_rotate_y(s16 value);
#else
extern void mathutil_mtxA_rotate_y(s32 value);
#endif
extern void mathutil_mtxA_rotate_z(s32 value);
extern void gxutil_load_pos_nrm_mtx(void *matrix, s32 id);

void effect_init(void);
void Effect(void);
void effect_exit(void);
void EffectDisp(void);
void EffectDispBefore(void);
void EffectDispAfter(void);
s16 effect_spawn_for_car(const void *source);
s16 effect_spawn_for_car_pool2(EffectObject *source);
void effect_free_type(s32 type);
void effect_reset(void);
void effect_init_car_effect(void *effect);
void effect_update_car_effect(void *effect);
void effect_draw_car_effect(void *effect);
void effect_exit_car_effect(void *effect);
void effect_init_car_colip(void *effect);
void effect_update_car_colip(void *effect);
void effect_draw_car_colip(void);
void effect_exit_car_colip(void);
void effect_init_dummy(void);
void effect_update_dummy(void);
void effect_draw_dummy(void);
void effect_exit_dummy(void);
void effect_init_coli_particle(void);
void effect_update_coli_particle(void);
void effect_draw_coli_particle(void);
void effect_exit_coli_particle(void);
void effect_init_drift_ptcl(void *obj);
void effect_update_drift_ptcl(EffectObject *self);
void effect_draw_drift_ptcl(EffectObject *effect);
void effect_exit_drift_ptcl(void);
void effect_init_carstab_srip01(EffectObject *effect);
void effect_update_carstab_srip01(EffectObject *effect);
void effect_draw_carstab_srip01(EffectObject *effect);
void effect_exit_carstab_srip01(void);
void effect_init_car_thunder01(EffectObject *effect);
void effect_update_car_thunder01(EffectObject *effect);
void effect_draw_car_thunder01(EffectObject *effect);
void effect_exit_car_thunder01(void);
void effect_init_rocket_start_e3scn(EffectObject *data);
void effect_update_rocket_start_e3scn(EffectObject *effect);
void effect_draw_rocket_start_e3scn(void);
void effect_exit_rocket_start_e3scn(void);
void effect_init_rstart_e3scn_ptcl(EffectObject *out);
void effect_update_rstart_e3scn_ptcl(EffectObject *effect);
void effect_draw_rstart_e3scn_ptcl(EffectObject *effect);
void effect_exit_rstart_e3scn_ptcl(void);
void effect_init_rstart_e3scn_ptclfrag(EffectObject *out);
void effect_update_rstart_e3scn_ptclfrag(EffectObject *p);
void effect_draw_rstart_e3scn_ptclfrag(EffectObject *effect);
void effect_exit_rstart_e3scn_ptclfrag(void);
void effect_init_rstart_e3scn_ring(EffectObject *effect);
void effect_update_rstart_e3scn_ring(EffectObject *effect);
void effect_draw_rstart_e3scn_ring(EffectObject *p);
void effect_exit_rstart_e3scn_ring(void);
void effect_init_car_front_thunder(EffectObject *obj);
void effect_update_car_front_thunder(EffectObject *effect);
void effect_draw_car_front_thunder(EffectObject *e);
void effect_exit_car_front_thunder(void);
void effect_init_car_front_thunder_out(EffectObject *effect);
void effect_update_car_front_thunder_out(EffectObject *effect);
void effect_draw_car_front_thunder_out(EffectObject *effect);
void effect_exit_car_front_thunder_out(void);
void effect_init_car_belt(EffectObject *self);
void effect_update_car_belt(EffectObject *self);
void effect_draw_car_belt(EffectObject *effect);
void effect_exit_car_belt(void);
void effect_init_car_smoke(EffectObject *obj);
void effect_update_car_smoke(EffectObject *p);
void effect_draw_car_smoke(EffectObject *self);
void effect_exit_car_smoke(void);
void effect_init_car_repair(EffectObject *self);
void effect_exit_car_repair(void);
void effect_update_car_repair(EffectObject *effect);
void effect_draw_car_repair(EffectObject *self);
void effect_init_car_spark(EffectObject *self);
void effect_exit_car_spark(void);
void effect_update_car_spark(EffectObject *obj);
void effect_draw_car_spark(EffectObject *effect);
void effect_init_car_thunder02(EffectObject *effect);
void effect_update_car_thunder02(EffectObject *effect);
void effect_draw_car_thunder02(EffectObject *object);
void effect_draw_car_thunder02_node(struct Thunder02DrawNode *node, u32 unused_second_arg, u32 unused_third_arg);
void effect_exit_car_thunder02(void);
void effect_init_car_thunder03(EffectObject *effect);
void effect_update_car_thunder03(EffectObject *effect);
void effect_draw_car_thunder03(EffectObject *effect);
void effect_exit_car_thunder03(void);
void effect_init_car_emergency(void);
void effect_update_car_emergency(void);
void effect_draw_car_emergency(EffectObject *object);
void effect_draw_car_emergency_node(EmergencyDrawNode *object);
void effect_exit_car_emergency(void);
void effect_init_bg_thunder01(EffectObject *p);
void effect_exit_bg_thunder01(EffectObject *object);
void effect_update_bg_thunder01(EffectObject *effect);
void effect_draw_bg_thunder01(EffectObject *effect);
void effect_init_car_leaf(EffectObject *effect);
void effect_update_car_leaf(EffectObject *obj);
void effect_draw_car_leaf(EffectObject *obj, u32 lab_unused0, u32 lab_unused1, u32 lab_unused2);
void effect_exit_car_leaf(void);
void effect_init_car_hitmark(EffectObject *effect);
void effect_exit_car_hitmark(void);
void effect_update_car_hitmark(EffectObject *this);
void effect_draw_car_hitmark(HitmarkEffect *effect);
void effect_init_car_hitmark2(void);
void effect_exit_car_hitmark2(void);
void effect_update_car_hitmark2(EffectObject *obj);
void effect_draw_car_hitmark2(EffectObject *self);
void effect_init_car_turbo_end(EffectObject *p, u32 unused1, u32 unused2, u32 unused3);
void effect_update_car_turbo_end(EffectObject *p);
void effect_draw_car_turbo_end(EffectObject *object);
void effect_exit_car_turbo_end(EffectObject *object);
void effect_init_car_jump_ptcl(EffectObject *object);
void effect_update_car_jump_ptcl(EffectObject *p);
void effect_draw_car_jump_ptcl(EffectObject *obj);
void effect_exit_car_jump_ptcl(void);
void effect_init_hboard_plane(void *effect);
void effect_update_hboard_plane(void *effect);
void effect_draw_hboard_plane(void *effect);
void effect_exit_hboard_plane(void *effect);
void effect_draw_hboard_plane_impl(void *effect);
void effect_draw_hboard_plane_distort_tex(void *effect);
void effect_draw_hboard_plane_distort_ring(void *effect);
void effect_setup_hboard_plane_tev(void *distort_tex);
void effect_init_car_water(EffectObject *obj);
void effect_update_car_water(EffectObject *p);
void effect_draw_car_water(EffectObject *e);
void effect_exit_car_water(void);
void effect_init_car_water_smoke(EffectObject *obj);
void effect_update_car_water_smoke(EffectObject *p);
void effect_draw_car_water_smoke(EffectObject *obj);
void effect_exit_car_water_smoke(void);
void effect_init_car_spin_atk(EffectObject *obj);
void effect_exit_car_spin_atk(void);
void effect_reset_car_spin_atk_trail(SpinAtkEffect *effect);
void effect_update_car_spin_atk(EffectObject *e);
void effect_draw_car_spin_atk(EffectObject *object);
void effect_draw_car_spin_atk_node(struct SpinAtkNodeArg *node);
void effect_init_car_break_smoke(EffectObject *object);
void effect_update_car_break_smoke(u8 *effect);
void effect_draw_car_break_smoke(EffectObject *self);
void effect_draw_smoke_node(ArgObj *draw_node);
void effect_exit_car_break_smoke(void);
void effect_init_car_break_start_ptcl(void);
void effect_exit_car_break_start_ptcl(void);
void effect_update_car_break_start_ptcl(EffectObject *effect);
void effect_draw_car_break_start_ptcl(EffectObject *self);
void effect_init_car_break_ptcl(void);
void effect_exit_car_break_ptcl(void);
void effect_update_car_break_ptcl(EffectObject *effect);
void effect_draw_car_break_ptcl(EffectObject *);
void effect_init_car_break_ball(EffectObject *obj);
void effect_update_car_break_ball(void *effect);
void effect_draw_car_break_ball(EffectObject *object);
void effect_draw_car_break_ball_node(BreakBallDrawNode *node);
void effect_exit_car_break_ball(void);
void effect_init_car_break_ball_bomb(EffectObject *object);
void effect_update_car_break_ball_bomb(EffectObject *p);
void effect_draw_car_break_ball_bomb(EffectObject *object);
void effect_draw_car_break_ball_bomb_node(BreakBombDrawNode *event);
void effect_exit_car_break_ball_bomb(void);
void effect_init_car_bomb_fire(EffectObject *obj);
void effect_exit_car_bomb_fire(void);
void effect_update_car_bomb_fire(EffectObject *p);
void effect_draw_car_bomb_fire(EffectObject *self);
void effect_init_car_ufo(EffectObject *effect);
void effect_exit_car_ufo(void);
void effect_update_car_ufo(EffectObject *eff);
void effect_draw_car_ufo(EffectObject *this);
void effect_init_car_bomb_ctrl(EffectObject *effect);
void effect_exit_car_bomb_ctrl(void);
void effect_update_car_bomb_ctrl(EffectObject *ctrl);
void effect_draw_car_bomb_ctrl(EffectObject *effect);
void effect_init_car_dirt(EffectObject *effect);
void effect_exit_car_dirt(void);
void effect_update_car_dirt(EffectObject *p);
void effect_draw_car_dirt(EffectObject *obj);
void effect_init_car_bomb_missile(EffectObject *object);
void effect_exit_car_bomb_missile(void);
void effect_update_car_bomb_missile(void *effect);
void effect_draw_car_bomb_missile(EffectObject *effect);
void effect_init_car_bomb_missile_smoke(u8 *object);
void effect_update_car_bomb_missile_smoke(EffectObject *obj);
void effect_draw_car_bomb_missile_smoke(EffectObject *effect);
void effect_exit_car_bomb_missile_smoke(void);

/* effect.c .data, retail order (1C698..1D628 before the first function) */
u32 effect_unused_index_table[372] = {
    0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28,
    29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54,
    55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80,
    81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 92, 93, 94, 95, 96, 97, 98, 99, 100, 101, 102, 103, 104, 105,
    106, 107, 108, 109, 110, 111, 112, 113, 114, 115, 116, 117, 118, 119, 120, 121, 122, 123, 124, 125, 126,
    127, 128, 129, 130, 131, 132, 133, 134, 135, 136, 137, 138, 139, 140, 141, 142, 143, 144, 145, 146, 147,
    148, 149, 150, 151, 152, 153, 154, 155, 156, 157, 158, 159, 160, 161, 162, 163, 164, 165, 166, 167, 168,
    169, 170, 171, 172, 173, 174, 175, 176, 177, 178, 179, 180, 181, 182, 183, 184, 185, 186, 187, 188, 189,
    190, 191, 192, 193, 194, 195, 196, 197, 198, 199, 200, 201, 202, 203, 204, 205, 206, 207, 208, 209, 210,
    211, 212, 213, 214, 215, 216, 217, 218, 219, 220, 221, 222, 223, 224, 225, 226, 227, 228, 229, 230, 231,
    232, 233, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 0, 23, 26,
    27, 28, 29, 30, 31, 32, 33, 34, 24, 25, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50,
    51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76,
    77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 92, 93, 94, 95, 96, 97, 98, 99, 100, 101,
    102, 103, 104, 105, 106, 107, 108, 109, 110, 111, 112, 113, 114, 115, 116, 117, 118, 119, 120, 121, 122,
    123, 124, 125, 126, 127, 128, 129, 130, 131, 132, 133, 134, 135, 136
};
GravityDir effect_gravity_dir = {0.0f, -1.0f, 0.0f};
GravityDir *effect_gravity_dir_ptr = &effect_gravity_dir;
char *effect_type_names[68] = {
    "ET_COLI_PARTICLE", "ET_CAR_EFFECT", "ET_DRIFT_PTCL", "ET_CARSTAB_SRIP01", "ET_CAR_COLIP",
    "ET_CAR_THUNDER01", "ET_ROCKET_START_E3SCN", "ET_RSTART_E3SCN_PTCL", "ET_RSTART_E3SCN_PTCLFRAG",
    "ET_RSTART_E3SCN_RING", "ET_CAR_FRONT_THUNDER", "ET_CAR_FRONT_THUNDER_OUT", "ET_CAR_BELT",
    "ET_CAR_SMOKE", "ET_CAR_REPAIR", "ET_CAR_SPARK", "ET_CAR_THUNDER02", "ET_CAR_THUNDER03",
    "ET_CAR_EMERGENCY", "ET_BG_THUNDER01", "ET_CAR_LEAF", "ET_CAR_HITMARK", "ET_CAR_HITMARK2",
    "ET_CAR_TURBO_END", "ET_CAR_JUMP_PTCL", "ET_HBOARD_PLANE", "ET_CAR_WATER", "ET_CAR_WATER_SMOKE",
    "ET_CAR_SPIN_ATK", "ET_CAR_BREAK_SMOKE", "ET_CAR_BREAK_START_PTCL", "ET_CAR_BREAK_PTCL",
    "ET_CAR_BREAK_BALL", "ET_CAR_BREAK_BALL_BOMB", "ET_CAR_BOMB_FIRE", "ET_CAR_BOMB_MISSILE",
    "ET_CAR_BOMB_MISSILE_SMOKE", "ET_CAR_UFO", "ET_CAR_BOMB_CTRL", "ET_CAR_DIRT", "ET_DMY001", "ET_DMY002",
    "ET_DMY003", "ET_DMY004", "ET_TMP001", "ET_TMP002", "ET_TMP003", "ET_TMP004", "ET_TMP005", "ET_TMP006",
    "ET_TMP007", "ET_TMP008", "ET_TMP009", "ET_TMP010", "ET_TMP011", "ET_TMP012", "ET_TMP013", "ET_TMP014",
    "ET_TMP015", "ET_TMP016", "ET_TMP017", "ET_TMP018", "ET_TMP019", "ET_TMP020", "ET_TMP021", "ET_TMP022",
    "ET_TMP023", "ET_TMP024"
};
typedef void (*EffectHandler)(void *);
EffectHandler effect_init_funcs[69] = {
    (EffectHandler)effect_init_coli_particle, (EffectHandler)effect_init_car_effect, (EffectHandler)effect_init_drift_ptcl,
    (EffectHandler)effect_init_carstab_srip01, (EffectHandler)effect_init_car_colip, (EffectHandler)effect_init_car_thunder01,
    (EffectHandler)effect_init_rocket_start_e3scn, (EffectHandler)effect_init_rstart_e3scn_ptcl, (EffectHandler)effect_init_rstart_e3scn_ptclfrag,
    (EffectHandler)effect_init_rstart_e3scn_ring, (EffectHandler)effect_init_car_front_thunder, (EffectHandler)effect_init_car_front_thunder_out,
    (EffectHandler)effect_init_car_belt, (EffectHandler)effect_init_car_smoke, (EffectHandler)effect_init_car_repair,
    (EffectHandler)effect_init_car_spark, (EffectHandler)effect_init_car_thunder02, (EffectHandler)effect_init_car_thunder03,
    (EffectHandler)effect_init_car_emergency, (EffectHandler)effect_init_bg_thunder01, (EffectHandler)effect_init_car_leaf,
    (EffectHandler)effect_init_car_hitmark, (EffectHandler)effect_init_car_hitmark2, (EffectHandler)effect_init_car_turbo_end,
    (EffectHandler)effect_init_car_jump_ptcl, (EffectHandler)effect_init_hboard_plane, (EffectHandler)effect_init_car_water,
    (EffectHandler)effect_init_car_water_smoke, (EffectHandler)effect_init_car_spin_atk, (EffectHandler)effect_init_car_break_smoke,
    (EffectHandler)effect_init_car_break_start_ptcl, (EffectHandler)effect_init_car_break_ptcl, (EffectHandler)effect_init_car_break_ball,
    (EffectHandler)effect_init_car_break_ball_bomb, (EffectHandler)effect_init_car_bomb_fire, (EffectHandler)effect_init_car_bomb_missile,
    (EffectHandler)effect_init_car_bomb_missile_smoke, (EffectHandler)effect_init_car_ufo, (EffectHandler)effect_init_car_bomb_ctrl,
    (EffectHandler)effect_init_car_dirt, (EffectHandler)effect_init_dummy, (EffectHandler)effect_init_dummy,
    (EffectHandler)effect_init_dummy, (EffectHandler)effect_init_dummy, (EffectHandler)effect_init_dummy,
    (EffectHandler)effect_init_dummy, (EffectHandler)effect_init_dummy, (EffectHandler)effect_init_dummy,
    (EffectHandler)effect_init_dummy, (EffectHandler)effect_init_dummy, (EffectHandler)effect_init_dummy,
    (EffectHandler)effect_init_dummy, (EffectHandler)effect_init_dummy, (EffectHandler)effect_init_dummy,
    (EffectHandler)effect_init_dummy, (EffectHandler)effect_init_dummy, (EffectHandler)effect_init_dummy,
    (EffectHandler)effect_init_dummy, (EffectHandler)effect_init_dummy, (EffectHandler)effect_init_dummy,
    (EffectHandler)effect_init_dummy, (EffectHandler)effect_init_dummy, (EffectHandler)effect_init_dummy,
    (EffectHandler)effect_init_dummy, (EffectHandler)effect_init_dummy, (EffectHandler)effect_init_dummy,
    (EffectHandler)effect_init_dummy, (EffectHandler)effect_init_dummy, NULL
};
EffectHandler effect_update_funcs[69] = {
    (EffectHandler)effect_update_coli_particle, (EffectHandler)effect_update_car_effect, (EffectHandler)effect_update_drift_ptcl,
    (EffectHandler)effect_update_carstab_srip01, (EffectHandler)effect_update_car_colip, (EffectHandler)effect_update_car_thunder01,
    (EffectHandler)effect_update_rocket_start_e3scn, (EffectHandler)effect_update_rstart_e3scn_ptcl, (EffectHandler)effect_update_rstart_e3scn_ptclfrag,
    (EffectHandler)effect_update_rstart_e3scn_ring, (EffectHandler)effect_update_car_front_thunder, (EffectHandler)effect_update_car_front_thunder_out,
    (EffectHandler)effect_update_car_belt, (EffectHandler)effect_update_car_smoke, (EffectHandler)effect_update_car_repair,
    (EffectHandler)effect_update_car_spark, (EffectHandler)effect_update_car_thunder02, (EffectHandler)effect_update_car_thunder03,
    (EffectHandler)effect_update_car_emergency, (EffectHandler)effect_update_bg_thunder01, (EffectHandler)effect_update_car_leaf,
    (EffectHandler)effect_update_car_hitmark, (EffectHandler)effect_update_car_hitmark2, (EffectHandler)effect_update_car_turbo_end,
    (EffectHandler)effect_update_car_jump_ptcl, (EffectHandler)effect_update_hboard_plane, (EffectHandler)effect_update_car_water,
    (EffectHandler)effect_update_car_water_smoke, (EffectHandler)effect_update_car_spin_atk, (EffectHandler)effect_update_car_break_smoke,
    (EffectHandler)effect_update_car_break_start_ptcl, (EffectHandler)effect_update_car_break_ptcl, (EffectHandler)effect_update_car_break_ball,
    (EffectHandler)effect_update_car_break_ball_bomb, (EffectHandler)effect_update_car_bomb_fire, (EffectHandler)effect_update_car_bomb_missile,
    (EffectHandler)effect_update_car_bomb_missile_smoke, (EffectHandler)effect_update_car_ufo, (EffectHandler)effect_update_car_bomb_ctrl,
    (EffectHandler)effect_update_car_dirt, (EffectHandler)effect_update_dummy, (EffectHandler)effect_update_dummy,
    (EffectHandler)effect_update_dummy, (EffectHandler)effect_update_dummy, (EffectHandler)effect_update_dummy,
    (EffectHandler)effect_update_dummy, (EffectHandler)effect_update_dummy, (EffectHandler)effect_update_dummy,
    (EffectHandler)effect_update_dummy, (EffectHandler)effect_update_dummy, (EffectHandler)effect_update_dummy,
    (EffectHandler)effect_update_dummy, (EffectHandler)effect_update_dummy, (EffectHandler)effect_update_dummy,
    (EffectHandler)effect_update_dummy, (EffectHandler)effect_update_dummy, (EffectHandler)effect_update_dummy,
    (EffectHandler)effect_update_dummy, (EffectHandler)effect_update_dummy, (EffectHandler)effect_update_dummy,
    (EffectHandler)effect_update_dummy, (EffectHandler)effect_update_dummy, (EffectHandler)effect_update_dummy,
    (EffectHandler)effect_update_dummy, (EffectHandler)effect_update_dummy, (EffectHandler)effect_update_dummy,
    (EffectHandler)effect_update_dummy, (EffectHandler)effect_update_dummy, NULL
};
EffectHandler effect_draw_funcs[69] = {
    (EffectHandler)effect_draw_coli_particle, (EffectHandler)effect_draw_car_effect, (EffectHandler)effect_draw_drift_ptcl,
    (EffectHandler)effect_draw_carstab_srip01, (EffectHandler)effect_draw_car_colip, (EffectHandler)effect_draw_car_thunder01,
    (EffectHandler)effect_draw_rocket_start_e3scn, (EffectHandler)effect_draw_rstart_e3scn_ptcl, (EffectHandler)effect_draw_rstart_e3scn_ptclfrag,
    (EffectHandler)effect_draw_rstart_e3scn_ring, (EffectHandler)effect_draw_car_front_thunder, (EffectHandler)effect_draw_car_front_thunder_out,
    (EffectHandler)effect_draw_car_belt, (EffectHandler)effect_draw_car_smoke, (EffectHandler)effect_draw_car_repair,
    (EffectHandler)effect_draw_car_spark, (EffectHandler)effect_draw_car_thunder02, (EffectHandler)effect_draw_car_thunder03,
    (EffectHandler)effect_draw_car_emergency, (EffectHandler)effect_draw_bg_thunder01, (EffectHandler)effect_draw_car_leaf,
    (EffectHandler)effect_draw_car_hitmark, (EffectHandler)effect_draw_car_hitmark2, (EffectHandler)effect_draw_car_turbo_end,
    (EffectHandler)effect_draw_car_jump_ptcl, (EffectHandler)effect_draw_hboard_plane, (EffectHandler)effect_draw_car_water,
    (EffectHandler)effect_draw_car_water_smoke, (EffectHandler)effect_draw_car_spin_atk, (EffectHandler)effect_draw_car_break_smoke,
    (EffectHandler)effect_draw_car_break_start_ptcl, (EffectHandler)effect_draw_car_break_ptcl, (EffectHandler)effect_draw_car_break_ball,
    (EffectHandler)effect_draw_car_break_ball_bomb, (EffectHandler)effect_draw_car_bomb_fire, (EffectHandler)effect_draw_car_bomb_missile,
    (EffectHandler)effect_draw_car_bomb_missile_smoke, (EffectHandler)effect_draw_car_ufo, (EffectHandler)effect_draw_car_bomb_ctrl,
    (EffectHandler)effect_draw_car_dirt, (EffectHandler)effect_draw_dummy, (EffectHandler)effect_draw_dummy,
    (EffectHandler)effect_draw_dummy, (EffectHandler)effect_draw_dummy, (EffectHandler)effect_draw_dummy,
    (EffectHandler)effect_draw_dummy, (EffectHandler)effect_draw_dummy, (EffectHandler)effect_draw_dummy,
    (EffectHandler)effect_draw_dummy, (EffectHandler)effect_draw_dummy, (EffectHandler)effect_draw_dummy,
    (EffectHandler)effect_draw_dummy, (EffectHandler)effect_draw_dummy, (EffectHandler)effect_draw_dummy,
    (EffectHandler)effect_draw_dummy, (EffectHandler)effect_draw_dummy, (EffectHandler)effect_draw_dummy,
    (EffectHandler)effect_draw_dummy, (EffectHandler)effect_draw_dummy, (EffectHandler)effect_draw_dummy,
    (EffectHandler)effect_draw_dummy, (EffectHandler)effect_draw_dummy, (EffectHandler)effect_draw_dummy,
    (EffectHandler)effect_draw_dummy, (EffectHandler)effect_draw_dummy, (EffectHandler)effect_draw_dummy,
    (EffectHandler)effect_draw_dummy, (EffectHandler)effect_draw_dummy, NULL
};
EffectHandler effect_exit_funcs[69] = {
    (EffectHandler)effect_exit_coli_particle, (EffectHandler)effect_exit_car_effect, (EffectHandler)effect_exit_drift_ptcl,
    (EffectHandler)effect_exit_carstab_srip01, (EffectHandler)effect_exit_car_colip, (EffectHandler)effect_exit_car_thunder01,
    (EffectHandler)effect_exit_rocket_start_e3scn, (EffectHandler)effect_exit_rstart_e3scn_ptcl, (EffectHandler)effect_exit_rstart_e3scn_ptclfrag,
    (EffectHandler)effect_exit_rstart_e3scn_ring, (EffectHandler)effect_exit_car_front_thunder, (EffectHandler)effect_exit_car_front_thunder_out,
    (EffectHandler)effect_exit_car_belt, (EffectHandler)effect_exit_car_smoke, (EffectHandler)effect_exit_car_repair,
    (EffectHandler)effect_exit_car_spark, (EffectHandler)effect_exit_car_thunder02, (EffectHandler)effect_exit_car_thunder03,
    (EffectHandler)effect_exit_car_emergency, (EffectHandler)effect_exit_bg_thunder01, (EffectHandler)effect_exit_car_leaf,
    (EffectHandler)effect_exit_car_hitmark, (EffectHandler)effect_exit_car_hitmark2, (EffectHandler)effect_exit_car_turbo_end,
    (EffectHandler)effect_exit_car_jump_ptcl, (EffectHandler)effect_exit_hboard_plane, (EffectHandler)effect_exit_car_water,
    (EffectHandler)effect_exit_car_water_smoke, (EffectHandler)effect_exit_car_spin_atk, (EffectHandler)effect_exit_car_break_smoke,
    (EffectHandler)effect_exit_car_break_start_ptcl, (EffectHandler)effect_exit_car_break_ptcl, (EffectHandler)effect_exit_car_break_ball,
    (EffectHandler)effect_exit_car_break_ball_bomb, (EffectHandler)effect_exit_car_bomb_fire, (EffectHandler)effect_exit_car_bomb_missile,
    (EffectHandler)effect_exit_car_bomb_missile_smoke, (EffectHandler)effect_exit_car_ufo, (EffectHandler)effect_exit_car_bomb_ctrl,
    (EffectHandler)effect_exit_car_dirt, (EffectHandler)effect_exit_dummy, (EffectHandler)effect_exit_dummy,
    (EffectHandler)effect_exit_dummy, (EffectHandler)effect_exit_dummy, (EffectHandler)effect_exit_dummy,
    (EffectHandler)effect_exit_dummy, (EffectHandler)effect_exit_dummy, (EffectHandler)effect_exit_dummy,
    (EffectHandler)effect_exit_dummy, (EffectHandler)effect_exit_dummy, (EffectHandler)effect_exit_dummy,
    (EffectHandler)effect_exit_dummy, (EffectHandler)effect_exit_dummy, (EffectHandler)effect_exit_dummy,
    (EffectHandler)effect_exit_dummy, (EffectHandler)effect_exit_dummy, (EffectHandler)effect_exit_dummy,
    (EffectHandler)effect_exit_dummy, (EffectHandler)effect_exit_dummy, (EffectHandler)effect_exit_dummy,
    (EffectHandler)effect_exit_dummy, (EffectHandler)effect_exit_dummy, (EffectHandler)effect_exit_dummy,
    (EffectHandler)effect_exit_dummy, (EffectHandler)effect_exit_dummy, (EffectHandler)effect_exit_dummy,
    (EffectHandler)effect_exit_dummy, (EffectHandler)effect_exit_dummy, NULL
};
u32 effect_rand_seed = 1;

/* effect.c .bss, retail order */
EffectObject *effect_pool;
EffectObject *effect_pool2;
s16 effect_next_serial;
s32 effect_max_disp_us;
s32 effect_max_disp_after_us;
s32 effect_spark_leaf_count;
s32 effect_smoke_count;
u32 effect_hboard_plane_count;
u32 effect_car_water_count;
s32 effect_bg_thunder01_fade_frames;
s32 effect_bg_thunder01_flicker_frames;


/* One step of the shared linear congruential generator: 15 random bits (the inlined form of effect_rand15). */
static inline u16 effect_rand_step(void) {
    return ((effect_rand_seed = effect_rand_seed * 0x41C64E6D + 0x3039) >> 16) & 0x7FFF;
}

/* The squared length of v. */
static inline f32 effect_len_sq(Vec3 *v) {
    f32 x = v->x;
    f32 y = v->y;
    f32 z = v->z;

    return mathutil_sum_of_sq_3(x, y, z);
}

/* fzgx:begin effect_rand15 */
u16 effect_rand15(void) {
    effect_rand_seed = effect_rand_seed * 0x41C64E6D + 0x3039;
    return (effect_rand_seed >> 16) & 0x7FFF;
}
/* fzgx:end effect_rand15 */

/* A random number from 0 to 1. */
#define EFFECT_RAND01() ((f32)effect_rand15() / 32767.0f)

/* fzgx:begin effect_init */
void effect_init(void) {
    s32 id;
    s32 count;
    EffectObject *entry;

    effect_pool = alloc_zeroed_from_heap(__OSCurrHeap, sizeof(EffectObject) * 0xbe, "effect.c", 0xc1);
    effect_pool2 = alloc_zeroed_from_heap(__OSCurrHeap, sizeof(EffectObject) * 0xc8, "effect.c", 0xc2);
    entry = effect_pool;
    effect_next_serial = 0;
    id = 0;
    for (count = 0xbe; count > 0; count--) {
        entry->index = id++;
        entry->serial = -1;
        entry++;
    }
    entry = effect_pool2;
    id = 0;
    for (count = 0xc8; count > 0; count--) {
        entry->index = id++;
        entry->serial = -1;
        entry++;
    }

    ptclput_init();
    avline_init_pool();
    effect_max_disp_us = 0;
    effect_max_disp_after_us = 0;
}
/* fzgx:end effect_init */

/* fzgx:begin Effect */
void Effect(void) {
    s32 count;
    EffectObject *entry;

    if (game_get_submode() != 0x28) {
        entry = effect_pool;
        effect_spark_leaf_count = 0;
        effect_smoke_count = 0;
        effect_hboard_plane_count = 0;
        effect_car_water_count = 0;
        timer_slot_start(9);
        for (count = 0xbe; count > 0; count--) {
            if (entry->state != 0) {
                entry->timer -= 1;
                if (entry->timer == 0 || entry->state == 3) {
                    effect_exit_funcs[entry->type](entry);
                    entry->state = 0;
                } else {
                    entry->prev_pos = entry->pos;
                    effect_update_funcs[entry->type](entry);
                }
            }
            entry++;
        }
        entry = effect_pool2;
        for (count = 0xc8; count > 0; count--) {
            if (entry->state != 0) {
                entry->timer -= 1;
                if (entry->timer == 0 || entry->state == 3) {
                    effect_exit_funcs[entry->type](entry);
                    entry->state = 0;
                } else {
                    entry->prev_pos = entry->pos;
                    effect_update_funcs[entry->type](entry);
                }
            }
            entry++;
        }
        timer_slot_elapsed_us(9);
    }
}
/* fzgx:end Effect */

/* fzgx:begin effect_exit */
void effect_exit(void) {
    s32 count;
    EffectObject *obj;
    s32 index;
    EffectHandler callback;

    ptclput_free();
    avline_free_pool();

    obj = effect_pool;
    count = 0xbe;
    index = 0;
    while (count > 0) {
        if (obj->state != 0) {
            callback = effect_exit_funcs[obj->type];
            callback(obj);
            obj->state = index;
        }
        count--;
        obj = (EffectObject *)((u8 *)obj + 0xe8);
    }

    obj = effect_pool2;
    count = 0xc8;
    index = 0;
    while (count > 0) {
        if (obj->state != 0) {
            callback = effect_exit_funcs[obj->type];
            callback(obj);
            obj->state = index;
        }
        count--;
        obj = (EffectObject *)((u8 *)obj + 0xe8);
    }

    alloc_free_to_heap(__OSCurrHeap, effect_pool,
              "effect.c", 0x156);
    alloc_free_to_heap(__OSCurrHeap, effect_pool2,
              "effect.c", 0x157);

    effect_pool = 0;
    effect_pool2 = 0;
}
/* fzgx:end effect_exit */

/* fzgx:begin EffectDisp */
void EffectDisp(void) {

    u32 value;
    EffectObject *entry;
    s32 count;
    u32 view_count;
    u16 mask;
    u32 best;

    timer_slot_start(9);
    if (game_is_paused2() != 0) {
        effect_rand_seed = 1;
    }
    ptclput_reset();
    avline_reset_pool();
    view_count = camera_get_view_count();
    if (view_count >= 1 && view_count <= 4) {
        mask = 1 << (view_count - 1);
    } else {
        mask = 0xffff;
    }

    entry = effect_pool;
    if ((camera_get_current_view_flags() & 0x80000000) == 0) {
        count = 0xbe;
        while (count > 0) {
            if (entry->state != 0) {
                if ((entry->view_count_mask & mask) != 0) {
                    if ((entry->flags & 0x80000000) == 0) {
                        effect_draw_funcs[entry->type](entry);
                    }
                }
            }
            entry++;
            count--;
        }
        entry = effect_pool2;
        count = 0xc8;
        while (count > 0) {
            if (entry->state != 0) {
                if ((entry->view_count_mask & mask) != 0) {
                    if ((entry->flags & 0x80000000) == 0) {
                        effect_draw_funcs[entry->type](entry);
                    }
                }
            }
            entry++;
            count--;
        }
    } else {
        count = 0xbe;
        while (count > 0) {
            if (entry->state != 0) {
                if ((entry->view_count_mask & mask) != 0) {
                    if ((entry->flags & 0x80000000) == 0) {
                        if ((entry->flags & 0x08000000) != 0) {
                            effect_exit_funcs[entry->type](entry);
                            entry->state = 0;
                        } else {
                            if ((entry->flags & 0x70000000) != 0) {
                                entry->prev_pos = entry->pos;
                            }
                            if (entry->type == 28) {
                                effect_reset_car_spin_atk_trail((SpinAtkEffect *)entry);
                            }
                            effect_draw_funcs[entry->type](entry);
                        }
                    }
                }
            }
            entry++;
            count--;
        }
        entry = effect_pool2;
        count = 0xc8;
        while (count > 0) {
            if (entry->state != 0) {
                if ((entry->view_count_mask & mask) != 0) {
                    if ((entry->flags & 0x80000000) == 0) {
                        if ((entry->flags & 0x08000000) != 0) {
                            effect_exit_funcs[entry->type](entry);
                            entry->state = 0;
                        } else {
                            if ((entry->flags & 0x70000000) != 0) {
                                entry->prev_pos = entry->pos;
                            }
                            if (entry->type == 28) {
                                effect_reset_car_spin_atk_trail((SpinAtkEffect *)entry);
                            }
                            effect_draw_funcs[entry->type](entry);
                        }
                    }
                }
            }
            entry++;
            count--;
        }
    }

    value = timer_slot_elapsed_us(9);
    best = effect_max_disp_us;
    if (value > best) {
        best = value;
    }
    effect_max_disp_us = best;
}
/* fzgx:end EffectDisp */

/* fzgx:begin EffectDispBefore */
void EffectDispBefore(void) {
    EffectObject *effect;
    s32 count;
    s32 remaining;
    EffectObject *effect2;

    count = 0xBE;
    effect = effect_pool;
    do {
        if ((effect->type == 0x19) && ((s8) effect->state != 0) && ((s32) effect->view_count_mask != 0) && !(effect->flags & 0x80000000)) {
            effect_draw_hboard_plane_distort_tex(effect);
        }
        count -= 1;
        effect = (EffectObject *)((u8 *)(effect) + 0xE8);
    } while (count > 0);
    remaining = 0xC8;
    effect2 = effect_pool2;
    do {
        if ((effect2->type == 0x19) && ((s8) effect2->state != 0) && ((s32) effect2->view_count_mask != 0) && !(effect2->flags & 0x80000000)) {
            effect_draw_hboard_plane_distort_tex(effect2);
        }
        remaining -= 1;
        effect2 = (EffectObject *)((u8 *)(effect2) + 0xE8);
    } while (remaining > 0);
}
/* fzgx:end EffectDispBefore */

/* fzgx:begin EffectDispAfter */
void EffectDispAfter(void) {

    s32 count;
    EffectObject *entry;
    u32 max_us;

    if (effect_pool != 0) {
        timer_slot_start(9);

        entry = effect_pool;
        count = 190;
        do {
            if (entry->type == 25 &&
                entry->state != 0 &&
                entry->view_count_mask != (s16)0 &&
                (entry->flags & ~0x7fffffff) == 0) {
                effect_draw_hboard_plane_distort_ring(entry);
            }
            count--;
            entry++;
        } while (count > 0);

        entry = effect_pool2;
        count = 200;
        do {
            if (entry->type == 25 &&
                entry->state != 0 &&
                entry->view_count_mask != (s16)0 &&
                (entry->flags & ~0x7fffffff) == 0) {
                effect_draw_hboard_plane_distort_ring(entry);
            }
            count--;
            entry++;
        } while (count > 0);

        count = timer_slot_elapsed_us(9);
        max_us = effect_max_disp_after_us;
        if (count > max_us) {
            max_us = count;
        }
        effect_max_disp_after_us = max_us;
    }
}
/* fzgx:end EffectDispAfter */

/* fzgx:begin effect_spawn */
/* Claims a free entry of effect_pool; returns its index, or -1. */
static inline s32 effect_alloc_slot(void) {
    EffectObject *p = effect_pool;
    s32 i;

    for (i = 0; i < 190; i++, p++) {
        if (p->state == 0) {
            p->state = 1;
            return i;
        }
    }
    return -1;
}

s16 effect_spawn(const EffectObject *source) {
    EffectObject *entry;
    s32 i;

    if ((s32)game_are_effects_disabled() != 0) {
        return -1;
    }
    i = effect_alloc_slot();
    if (i < 0) {
        return -1;
    }
    entry = effect_pool + i;
    memcpy(entry, source, sizeof(*entry));
    entry->state = 1;
    entry->index = i;
    effect_init_funcs[entry->type](entry);
    entry->serial = effect_next_serial;
    effect_next_serial++;
    if (effect_next_serial < 0) {
        effect_next_serial = 0;
    }
    return entry->serial;
}
/* fzgx:end effect_spawn */

/* fzgx:begin effect_spawn_for_car */
/* Allocate an effect entry, initialize it, and return its sequence number. */

s16 effect_spawn_for_car(const void *source) {
    if ((int)game_are_car_effects_disabled() != 0) {
        return -1;
    }
    return effect_spawn(source);
}
/* fzgx:end effect_spawn_for_car */

/* fzgx:begin effect_spawn_for_car_pool2 */
s16 effect_spawn_for_car_pool2(EffectObject *source) {
    EffectObject *obj;
    s32 i;

    if ((int)game_are_car_effects_disabled() != 0) {
        return -1;
    }
    if ((int)game_are_effects_disabled() != 0) {
        return -1;
    }

    obj = effect_pool2;
    for (i = 0; i < 0xbe; i++, obj++) {
        if ((s8)obj->state == 0) {
            obj->state = 1;
            // Skip the exhaustion path when a free slot is found.
            goto slot_found;
        }
    }
    i = -1;
slot_found:
    if (i < 0) {
        return -1;
    }

    obj = effect_pool2 + i;
    memcpy(obj, source, 0xe8);
    obj->state = 1;
    obj->index = i;
    effect_init_funcs[obj->type](obj);
    obj->serial = effect_next_serial;
    effect_next_serial++;
    if (effect_next_serial < 0) {
        effect_next_serial = 0;
    }
    return obj->serial;
}
/* fzgx:end effect_spawn_for_car_pool2 */

/* fzgx:begin effect_free_type */
void effect_free_type(s32 type) {
    {
        EffectObject *obj;
        void (**table)(void *);
        s32 count;
        s32 zero;

        obj = effect_pool;
        table = effect_exit_funcs;
        zero = 0;
        for (count = 0xbe; count > 0; count--) {
            if (obj->state && obj->type == type) {
                table[obj->type](obj);
                obj->flags |= (u32)0x8000 << 16;
                obj->state = zero;
            }
            obj++;
        }
    }
    {
        s32 count;
        EffectObject *obj;
        void (**table)(void *);
        s32 zero;

        obj = effect_pool2;
        table = effect_exit_funcs;
        zero = 0;
        for (count = 0xc8; count > 0; count--) {
            if (obj->state && obj->type == type) {
                table[obj->type](obj);
                obj->flags |= (u32)0x8000 << 16;
                obj->state = zero;
            }
            obj++;
        }
    }
}
/* fzgx:end effect_free_type */

/* fzgx:begin effect_reset */
void effect_reset(void) {
    EffectObject buffer1;
    EffectObject buffer2;
    int count;
    EffectObject *effect;
    EffectObject *effects;

    effects = effect_pool;
    effect = effects;
    count = 0xbe;
    for (; count > 0; count--, effect++) {
        if ((s8)effect->state != 0) {
            if (effect->type == 1) {
                mem_util_set(&buffer1, 0, sizeof(buffer1));
                buffer1.serial = effect->serial;
                buffer1.state = effect->state;
                buffer1.type = effect->type;
                buffer1.user_data = effect->user_data;
                buffer1.model = effect->model;
                buffer1.view_count_mask = effect->view_count_mask;
                buffer1.car_index = effect->car_index;
                mem_util_set(effect, 0, 0xe8);
                mem_util_copy(effect, &buffer1, sizeof(buffer1));
            } else if (effect->type != 4) {
                effect->state = 3;
                effect->flags |= (u32)1 << 31;
            }
        }
    }

    effects = effect_pool2;
    effect = effects;
    count = 0xc8;
    for (; count > 0; count--, effect++) {
        if ((s8)effect->state != 0) {
            if (effect->type == 1) {
                mem_util_set(&buffer2, 0, sizeof(buffer2));
                buffer2.serial = effect->serial;
                buffer2.state = effect->state;
                buffer2.type = effect->type;
                buffer2.user_data = effect->user_data;
                buffer2.model = effect->model;
                buffer2.view_count_mask = effect->view_count_mask;
                buffer2.car_index = effect->car_index;
                mem_util_set(effect, 0, 0xe8);
                mem_util_copy(effect, &buffer2, sizeof(buffer2));
            } else if (effect->type != 4) {
                effect->state = 3;
                effect->flags |= (u32)1 << 31;
            }
        }
    }
}
/* fzgx:end effect_reset */

/* fzgx:begin effect_init_car_effect */
// effect_init_car_effect: wrapper that calls effect_car_init

void effect_init_car_effect(void *effect) {
    effect_car_init(effect);
}
/* fzgx:end effect_init_car_effect */

/* fzgx:begin effect_update_car_effect */
void effect_update_car_effect(void *effect) {
    effect_car_update(effect);
}
/* fzgx:end effect_update_car_effect */

/* fzgx:begin effect_draw_car_effect */
void effect_draw_car_effect(void *effect) {
    effect_car_draw(effect);
}
/* fzgx:end effect_draw_car_effect */

/* fzgx:begin effect_exit_car_effect */
void effect_exit_car_effect(void *effect) {
    effect_car_exit(effect);
}
/* fzgx:end effect_exit_car_effect */

/* fzgx:begin effect_init_car_colip */
void effect_init_car_colip(void *effect) {
    effect_car_colip_init(effect);
}
/* fzgx:end effect_init_car_colip */

/* fzgx:begin effect_update_car_colip */
void effect_update_car_colip(void *effect) {
    effect_car_colip_update(effect);
}
/* fzgx:end effect_update_car_colip */

/* fzgx:begin effect_draw_car_colip */
// effect_draw_car_colip: empty in retail (single blr).

void effect_draw_car_colip(void) {
}
/* fzgx:end effect_draw_car_colip */

/* fzgx:begin effect_exit_car_colip */
// effect_exit_car_colip: empty in retail (single blr).

void effect_exit_car_colip(void) {
}
/* fzgx:end effect_exit_car_colip */

/* fzgx:begin effect_init_dummy */
// effect_init_dummy: empty in retail (single blr).

void effect_init_dummy(void) {
}
/* fzgx:end effect_init_dummy */

/* fzgx:begin effect_update_dummy */
// effect_update_dummy: empty in retail (single blr).

void effect_update_dummy(void) {
}
/* fzgx:end effect_update_dummy */

/* fzgx:begin effect_draw_dummy */
// effect_draw_dummy: empty in retail (single blr).

void effect_draw_dummy(void) {
}
/* fzgx:end effect_draw_dummy */

/* fzgx:begin effect_exit_dummy */
// effect_exit_dummy: empty in retail (single blr).

void effect_exit_dummy(void) {
}
/* fzgx:end effect_exit_dummy */

/* fzgx:begin effect_init_coli_particle */
EffectHandler effect_dummy_handlers[4] = {(EffectHandler)effect_init_dummy, (EffectHandler)effect_update_dummy, (EffectHandler)effect_draw_dummy, (EffectHandler)effect_exit_dummy};

// effect_init_coli_particle: empty in retail (single blr).

void effect_init_coli_particle(void) {
}
/* fzgx:end effect_init_coli_particle */

/* fzgx:begin effect_update_coli_particle */
// effect_update_coli_particle: empty in retail (single blr).

void effect_update_coli_particle(void) {
}
/* fzgx:end effect_update_coli_particle */

/* fzgx:begin effect_draw_coli_particle */
// effect_draw_coli_particle: empty in retail (single blr).

void effect_draw_coli_particle(void) {
}
/* fzgx:end effect_draw_coli_particle */

/* fzgx:begin effect_exit_coli_particle */
// effect_exit_coli_particle: empty in retail (single blr).

void effect_exit_coli_particle(void) {
}
/* fzgx:end effect_exit_coli_particle */

/* fzgx:begin effect_init_drift_ptcl */
typedef struct DriftPtclEffect {
    u8 pad_00[0x10];
    s32 timer;
    u8 pad_14[0x04];
    s16 car_index;
    u8 pad_1A[0x7A];
    f32 drag;
    f32 drag_target;
} DriftPtclEffect;

void effect_init_drift_ptcl(void *obj) {
    DriftPtclEffect *self = (DriftPtclEffect *)obj;
    if (self->timer == 0) {
        u32 s = effect_rand_seed * 0x41c64e6d + 0x3039;
        u32 r;
        effect_rand_seed = s;
        r = (s >> 16) & 0x7fff;
        self->timer = (s32)(60.0f * (0.1f + (f32)r / 32767.0f));
    }

    {
        f32 t = car_get_speed(self->car_index);
        u32 s = effect_rand_seed * 0x41c64e6d + 0x3039;
        u32 r;
        effect_rand_seed = s;
        r = (s >> 16) & 0x7fff;
        self->drag = 0.05f * ((f32)r / 32767.0f);
        self->drag_target = (0.07 + t / 20000.0f);
    }
}
/* fzgx:end effect_init_drift_ptcl */

/* fzgx:begin effect_update_drift_ptcl */
void effect_update_drift_ptcl(EffectObject *self) {
    f32 scale;
    s32 t;

    self->prev_pos = self->pos;
    scale = 1.0f - self->per_type_vec_a.x;
    self->vel.y += -0.03f;
    self->vel.x *= scale;
    self->vel.y *= scale;
    self->vel.z *= scale;
    self->pos.x += self->vel.x;
    self->pos.y += self->vel.y;
    self->pos.z += self->vel.z;
    self->per_type_vec_a.x += (0.05f * (self->per_type_vec_a.y - self->per_type_vec_a.x));
    self->scale += (0.1f * (self->scale_target - self->scale));
    t = self->timer;
    if (t < 15.0) {
        self->color.x = self->color.x * (1.0f - 1.0f / (t + 1));
        self->color.y = self->color.y * (1.0f - 1.0f / (t + 1));
        self->color.z = self->color.z * (1.0f - 1.0f / (t + 1));
    }
}
/* fzgx:end effect_update_drift_ptcl */

/* fzgx:begin effect_draw_drift_ptcl */
void effect_draw_drift_ptcl(EffectObject *effect)
{
    f32 s;
    f32 ox, oy;
    f32 mtx[3][4];
    BackgroundQuad sprite;
    Vec3 head;
    Vec3 tail;
    Vec3 mid;
    Vec3 dir;
    s16 rotX;
    s16 rotY;
    f32 size;
    f32 scale;
    f32 len;
    f32 dy;
    void *target;

    target = effect->model;
    car_get_body_mtx(effect->car_index, mtx);
    scale = effect->scale;
    mathutil_mtxA_from_mtx(game_scene_work->prev_view_mtx);
    mathutil_mtxA_tf_point(&effect->prev_pos, &tail);
    mathutil_mtxA_from_mtxB();
    mathutil_mtxA_tf_point(&effect->pos, &head);
    tail.x = (f64)(1.5 * tail.x) - (f64)(0.5 * head.x);
    tail.y = (f64)(1.5 * tail.y) - (f64)(0.5 * head.y);
    tail.z = (f64)(1.5 * tail.z) - (f64)(0.5 * head.z);
    if (head.z < 0.0f && tail.z < 0.0f) {
        size = effect->scale;
        dir.x = head.x - tail.x;
        dir.y = head.y - tail.y;
        if (0.0f == dir.x && 0.0f == dir.y) {
            mathutil_mtxA_translate(&effect->pos);
            mathutil_mtxA_set_3x3(mtx);
            mathutil_mtxA_rotate_x(0x4000);
        } else {
            dir.z = 0.0f;
            mathutil_vec_normalize_len(&dir);
            s = scale;
            s *= 0.1f;
            ox = dir.x * s;
            oy = dir.y * s;
            head.x = head.x + ox;
            head.y = head.y + oy;
            tail.x = tail.x - ox;
            tail.y = tail.y - oy;
            mid.x = 0.5f * (head.x + tail.x);
            mid.y = 0.5f * (head.y + tail.y);
            mid.z = 0.5f * (head.z + tail.z);
            len = mathutil_sqrt(mathutil_vec_distance_sq(&head, &tail));
            mathutil_calc_look_at_pitch_yaw(&head, &tail, &rotX, &rotY);
            mathutil_mtxA_from_translate(&mid);
            mathutil_mtxA_rotate_y(rotY);
            mathutil_mtxA_rotate_x(rotX);
            mathutil_mtxA_scale_xyz(1.0f, 1.0f, len / scale);
            mathutil_mtxA_rotate_x(0x4000);
            mathutil_mtxA_rigid_inv_tf_origin(&dir);
            mathutil_mtxA_rotate_y(mathutil_atan2(dir.x, dir.z));
        }
        memset(&sprite, 0, sizeof(sprite));
        mathutil_mtxA_to_mtx(sprite.mtx);
        sprite.half_size = 8.0f * size;
        if ((effect->flags >> 14) & 1) {
            sprite.half_size = sprite.half_size / 2.0f;
        }
        sprite.color.bytes[0] = 255.0f * effect->color.x;
        sprite.color.bytes[1] = 255.0f * effect->color.y;
        sprite.color.bytes[2] = 255.0f * effect->color.z;
        sprite.color.bytes[3] = 0xff;
        ptclput_add_quad(&sprite, target);
    }
}

#undef GAME_VEC3_H
/* fzgx:end effect_draw_drift_ptcl */

/* fzgx:begin effect_exit_drift_ptcl */
// effect_exit_drift_ptcl: empty in retail (single blr).

void effect_exit_drift_ptcl(void) {
}
/* fzgx:end effect_exit_drift_ptcl */

/* fzgx:begin effect_init_carstab_srip01 */
void effect_init_carstab_srip01(EffectObject *effect) {
    u32 seed;
    f32 random;
    f32 ratio;
    f32 scaled;
    f32 seconds;

    effect->view_count_mask = (0x10000 - 1);
    seed = ((effect_rand_seed * (0x41C60000 + 20077)) + 12345);
    effect_rand_seed = seed;
    random = ((seed >> 16) & 0x7FFF);
    ratio = random / 32767.0f;
    scaled = 0.5f * ratio;
    seconds = 0.1f + scaled;
    effect->timer = (s32)(60.0f * seconds);
}
/* fzgx:end effect_init_carstab_srip01 */

/* fzgx:begin effect_update_carstab_srip01 */
void effect_update_carstab_srip01(EffectObject *effect) {
    if (effect->timer < 15.0f) {
        effect->scale = effect->scale * (1.0f - 1.0f / (effect->timer + 1));
    } else {
        f32 delta = (effect->scale_target - effect->scale) * 0.2f;

        effect->scale += delta;
    }
}
/* fzgx:end effect_update_carstab_srip01 */

/* fzgx:begin effect_draw_carstab_srip01 */
#include "mathutil_lc.h"
void effect_draw_carstab_srip01(EffectObject *effect) {
    NodeObj *r;
    Mtx pos;
    Vec3 dir;
    f32 x, y, z;
    f32 len;
    f32 t;

    r = EFFECT_MODEL(EFFECT_MODEL_18);
    mathutil_mtxA_from_mtxB_translate(&effect->pos);
    mathutil_mtxA_rotate_y(effect->rot.y);
    mathutil_mtxA_rotate_x(effect->rot.x);
    mathutil_mtxA_scale_uniform(effect->scale / r->radius);
    if (test_sphere_in_frustum(&r->center, effect->scale) != 0) {
        psvec_set(&dir, mathutilData->mtxA[2][3], mathutilData->mtxA[1][3], mathutilData->mtxA[0][3]);
        mathutil_mtxA_to_mtx(&pos);
        x = dir.x;
        y = dir.y;
        z = dir.z;
        len = mathutil_sqrt(mathutil_sum_of_sq_3(x, y, z));
        t = (len - 0.1f) / len;
        mathutil_mtxA_from_scale_uniform(t);
        mathutil_mtxA_mult_right(&pos);
        objput_set_z_mode(1, 3, 0);
        gxutil_load_pos_nrm_mtx(av_system_mathutil_data->mtxA, 0);
        objput_draw_model_immediate(r);
        objput_set_z_mode(1, 3, 1);
    }
}
/* fzgx:end effect_draw_carstab_srip01 */

/* fzgx:begin effect_exit_carstab_srip01 */
// effect_exit_carstab_srip01: empty in retail (single blr).

void effect_exit_carstab_srip01(void) {
}
/* fzgx:end effect_exit_carstab_srip01 */

/* fzgx:begin effect_init_car_thunder01 */
/* +0x0 = 60.0f */

void effect_init_car_thunder01(EffectObject *effect) {
    if (effect->timer == 0) {
        u32 seed = (0x41C64E6D * effect_rand_seed) + 0x3039;

        f32 value;
        f32 scaled;

        effect_rand_seed = seed;
        value = ((seed >> 16) & 0x7FFF);
        scaled = 0.25f * (value / 32767.0f);
        effect->timer = (60.0f * (0.08f + scaled));
    }
}
/* fzgx:end effect_init_car_thunder01 */

/* fzgx:begin effect_update_car_thunder01 */
void effect_update_car_thunder01(EffectObject *effect) {
    f32 coords[3];
    f32 dist;

    effect->vel.x *= 0.98f;
    effect->vel.y *= 0.98f;
    effect->vel.z *= 0.98f;
    effect->pos.x += effect->vel.x;
    effect->pos.y += effect->vel.y;
    effect->pos.z += effect->vel.z;

    effect->per_type_vec_b.x *= 0.99f;
    effect->per_type_vec_b.y *= 0.99f;
    effect->per_type_vec_b.z *= 0.99f;
    effect->per_type_vec_a.x += effect->per_type_vec_b.x;
    effect->per_type_vec_a.y += effect->per_type_vec_b.y;
    effect->per_type_vec_a.z += effect->per_type_vec_b.z;

    effect->intensity = 0.5f * effect->timer;

    car_get_pos(effect->car_index, coords);

    dist = mathutil_sqrt(mathutil_vec_distance_sq((Vec3 *)coords, (Vec3 *)&effect->pos.x));

    if (dist > 40.0f) {
        effect->state = 3;
    } else if (dist > 20.0f) {
        effect->intensity *= 0.05f * (dist - 20.0f);
    }
}
/* fzgx:end effect_update_car_thunder01 */

/* fzgx:begin effect_draw_car_thunder01 */
static BackgroundCurveKey effect_car_thunder01_curve_x[2] = {{2, 0.0f, 0.0f, 0.0f, 0.0f}, {2, 1.0f, 0.0f, 0.0f, 0.0f}};
static BackgroundCurveKey effect_car_thunder01_curve_y[2] = {{2, 0.0f, 0.0f, 0.0f, 0.0f}, {2, 1.0f, 0.0f, 0.0f, 0.0f}};
static BackgroundCurveKey effect_car_thunder01_curve_z[2] = {{2, 0.0f, 0.0f, 0.0f, 0.0f}, {2, 1.0f, 0.0f, 0.0f, 0.0f}};

static inline f32 effect_vec_len(Vec3 *v) {
    return mathutil_sqrt(mathutil_sum_of_sq_3(v->x, v->y, v->z));
}

static inline f32 effect_jitter(f32 amount) {
    return amount * ((effect_rand15() / 32767.0f) - 0.5f);
}

static inline void effect_vec_to_color(GXColor *c, Vec3 *v) {
    c->r = __OSf32tou8(v->x);
    c->g = __OSf32tou8(v->y);
    c->b = __OSf32tou8(v->z);
    c->a = 255;
}

#define EFFECT_CLAMP(x, lo, hi) ((x) < (lo) ? (lo) : ((x) > (hi) ? (hi) : (x)))

void effect_draw_car_thunder01(EffectObject *effect) {
    ThunderVertex verts[12];
    Vec3 pts[2];
    BgSprite glow;
    Vec3 target;
    Vec3 delta;
    Vec3 mid;
    Vec3 prev;
    Vec3 cur;
    Vec3 start;
    f32 radii[2];
    GXColor color;
    f32 dist;
    f32 len;
    f32 k;
    f32 bright;
    f32 bend;
    f32 scale;
    f32 t;
    f32 step;
    f32 size;
    f32 spark;
    f32 pers_tan;
    f32 radius;
    Vec3 *w;
    s32 i;
    ThunderVertex *out;
    s32 n;
    s16 count;

    if (((EffectCarLod *)car_get_data(effect->car_index))->lod >= 5) {
        EffectCarBody *owner = car_get_body(effect->car_index);
        if ((s8)owner->camera_slot == -1 || camera_is_view_driving(owner->camera_slot) == 0 ||
            camera_get_view_preset_id(owner->camera_slot) != 0) {
            return;
        }
    }

    car_get_pos(effect->car_index, &target);
    pts[1] = target;
    pts[0] = effect->pos;
    psvec_sub(&pts[1], &pts[0], &delta);
    mid = delta;
    dist = effect_vec_len(&delta);
    len = dist;
    if (dist > 1.5f) {
        len -= 1.5f;
        k = (dist - 1.5f) / dist;
        psvec_scale(&mid, k, &mid);
    }
    len *= 0.5f;
    psvec_scale_add(&pts[0], &mid, 0.5f, &mid);
    mathutil_mtxA_from_mtxB();
    if (test_sphere_in_frustum(&mid, len) == 0) {
        return;
    }

    psvec_scale(&delta, 1.5f / dist, &game_scene_work->scratchVec);
    psvec_sub(&pts[1], &game_scene_work->scratchVec, &pts[1]);

    bright = effect->intensity * (0.45f * effect->intensity);
    if (bright > 1.0f) {
        bright = 255.0f;
    } else {
        bright *= 255.0f;
    }
    psvec_scale(&effect->color, bright, &game_scene_work->scratchVec);
    effect_vec_to_color(&color, &game_scene_work->scratchVec);

    scale = effect->intensity;
    psvec_sub(&effect->per_type_vec_a, &target, &game_scene_work->scratchVec);
    bend = -2.0f * scale;
    mathutil_vec_set_len(&game_scene_work->scratchVec, &game_scene_work->scratchVec, 1.0f + scale);

    effect_car_thunder01_curve_x[0].value = pts[1].x;
    effect_car_thunder01_curve_x[0].tanOut = effect_car_thunder01_curve_x[0].tanIn = game_scene_work->scratchVec.x;
    effect_car_thunder01_curve_x[1].value = pts[0].x;
    effect_car_thunder01_curve_x[1].tanOut = effect_car_thunder01_curve_x[1].tanIn = effect->dir.x * bend;
    effect_car_thunder01_curve_y[0].value = pts[1].y;
    effect_car_thunder01_curve_y[0].tanOut = effect_car_thunder01_curve_y[0].tanIn = game_scene_work->scratchVec.y;
    effect_car_thunder01_curve_y[1].value = pts[0].y;
    effect_car_thunder01_curve_y[1].tanOut = effect_car_thunder01_curve_y[1].tanIn = effect->dir.y * bend;
    effect_car_thunder01_curve_z[0].value = pts[1].z;
    effect_car_thunder01_curve_z[0].tanOut = effect_car_thunder01_curve_z[0].tanIn = game_scene_work->scratchVec.z;
    effect_car_thunder01_curve_z[1].value = pts[0].z;
    effect_car_thunder01_curve_z[1].tanOut = effect_car_thunder01_curve_z[1].tanIn = effect->dir.z * bend;

    start = pts[1];
    verts[0].pos = start;
    verts[0].color = color;
    prev = start;
    out = &verts[1];
    step = 1.0f / 12.0f;
    for (i = 5; i > 0; i--) {
        t = 1.0f - ((i + 1) * step);
        cur.x = bg_curve_eval(t, 2, effect_car_thunder01_curve_x);
        cur.y = bg_curve_eval(t, 2, effect_car_thunder01_curve_y);
        cur.z = bg_curve_eval(t, 2, effect_car_thunder01_curve_z);
        {
            ThunderVertex *v = &out[1];
            v->pos.x = cur.x + effect_jitter(0.25f);
            v->pos.y = cur.y + effect_jitter(0.25f);
            v->pos.z = cur.z + effect_jitter(0.25f);
            v->color = color;
        }
        psvec_add(&cur, &prev, &game_scene_work->scratchVec);
        psvec_scale(&game_scene_work->scratchVec, 0.5f, &game_scene_work->scratchVec);
        w = &game_scene_work->scratchVec;
        out[0].pos.x = w->x + effect_jitter(0.15f);
        out[0].pos.y = w->y + effect_jitter(0.15f);
        out[0].pos.z = w->z + effect_jitter(0.15f);
        out[0].color = color;
        prev = cur;
        out += 2;
    }
    out->pos = pts[0];
    out->color = color;

    n = effect->timer * 2 + 5;
    if (n > effect->per_type_short_a) {
        n = effect->per_type_short_a;
    }
    count = n;
    avline_add_buffered(count, 12, verts);

    size = 0.25f * effect->intensity;
    spark = 255.0f * ((0.125f + (0.5f * size)) * (1.0f + (effect_rand15() / 32767.0f)));
    glow.flags = 0;
    psvec_scale(&effect->color, spark, &game_scene_work->scratchVec);
    effect_vec_to_color(&glow.color, &game_scene_work->scratchVec);

    pers_tan = get_perspective_tan();
    mathutil_mtxA_tf_point(&pts[0], &game_scene_work->scratchVec);
    radii[0] = size * EFFECT_CLAMP(-0.4f * game_scene_work->scratchVec.z * pers_tan, 0.2f, 1.5f);
    mathutil_mtxA_tf_point(&pts[1], &game_scene_work->scratchVec);
    radii[1] = size * EFFECT_CLAMP(-0.3f * game_scene_work->scratchVec.z * pers_tan, 0.2f, 1.5f);

    for (i = 0; i <= 1; i++) {
        if (i == 1 && ((effect->flags >> 16) & 1)) {
            return;
        }
        if (test_sphere_in_frustum(&pts[i], radii[i])) {
            if ((effect->flags >> 16) & 1) {
                f32 s = car_get_speed(effect->car_index);
                f32 k = EFFECT_CLAMP(s / 250.0f + (i == 0 ? 0.2f : 0.5f), 1.0f, 2.0f);
                radius = k * radii[i] * (0.6 + (f64)(0.4 * (effect_rand15() / 32767.0f)));
            } else {
                radius = radii[i];
            }
            glow.pos = pts[i];
            glow.size = radius;
            glow.rotZ = 0;
            ptclput_add_sprite(&glow);
        }
    }
}
#undef EFFECT_CLAMP
/* fzgx:end effect_draw_car_thunder01 */

/* fzgx:begin effect_exit_car_thunder01 */
// effect_exit_car_thunder01: empty in retail (single blr).

void effect_exit_car_thunder01(void) {
}
/* fzgx:end effect_exit_car_thunder01 */

/* fzgx:begin effect_init_rocket_start_e3scn */
void effect_init_rocket_start_e3scn(EffectObject *data) {
    data->timer = 2;
}
/* fzgx:end effect_init_rocket_start_e3scn */

/* fzgx:begin effect_update_rocket_start_e3scn */

void effect_update_rocket_start_e3scn(EffectObject *effect) {
 Vec3 new_pos;
 Vec3 old;
 Vec3 dir;
 EffectObject spawn;
 f32 dx,dy,dz;
 old = effect->pos;
 car_get_model_mtx(effect->car_index, av_system_mathutil_data->mtxA);
 mathutil_mtxA_tf_point(&effect->per_type_vec_a, &new_pos);
 mathutil_mtxA_tf_vec_xyz(&dir, 0.0f, 0.0f, 1.0f);
 dx = new_pos.x-old.x;
 dy = new_pos.y-old.y;
 dz = new_pos.z-old.z;
 effect->pos = new_pos;
 memset(&spawn,0,sizeof(spawn));
 spawn.car_index = effect->car_index;
 spawn.type = 9;
 spawn.view_count_mask = 65535;
 spawn.model = EFFECT_MODEL(EFFECT_MODEL_36);
 spawn.pos = new_pos;
 spawn.per_type_vec_a = effect->per_type_vec_a;
 spawn.vel.x = dx;
 spawn.vel.y = dy;
 spawn.vel.z = dz;
 spawn.pos.x -= dx;
 spawn.pos.y -= dy;
 spawn.pos.z -= dz;
 mathutil_vec_to_pitch_yaw(&dir,&spawn.rot.x,&spawn.rot.y);
 spawn.scale = 0.3f;
 effect_rand_seed = effect_rand_seed * 0x41C64E6D + 12345;
 spawn.scale_target = 0.3f + (0.2f * (((effect_rand_seed >> 16)&0x7FFF) / 32767.0f));
 spawn.color = effect->color;
 effect_spawn(&spawn);

}
/* fzgx:end effect_update_rocket_start_e3scn */

/* fzgx:begin effect_draw_rocket_start_e3scn */
// effect_draw_rocket_start_e3scn: empty in retail (single blr).

void effect_draw_rocket_start_e3scn(void) {
}
/* fzgx:end effect_draw_rocket_start_e3scn */

/* fzgx:begin effect_exit_rocket_start_e3scn */
// effect_exit_rocket_start_e3scn: empty in retail (single blr).

void effect_exit_rocket_start_e3scn(void) {
}
/* fzgx:end effect_exit_rocket_start_e3scn */

/* fzgx:begin effect_init_rstart_e3scn_ptcl */
void effect_init_rstart_e3scn_ptcl(EffectObject *out) {
    f32 t;
    f32 scaled;

{
    u32 value;
    value = effect_rand_seed * 0x41c64e6d + 0x3039;
    effect_rand_seed = value;
    t = ((value >> 16) & 0x7fff);
}
    scaled = (0.25f) * (t / (32767.0f));
    out->timer = ((60.0f) * ((0.25f) + scaled));
}
/* fzgx:end effect_init_rstart_e3scn_ptcl */

/* fzgx:begin effect_update_rstart_e3scn_ptcl */

void effect_update_rstart_e3scn_ptcl(EffectObject *effect) {
    EffectObject spawn;

    effect->vel.y += -0.004f;
    effect->vel.x *= 0.98f;
    effect->vel.y *= 0.98f;
    effect->vel.z *= 0.98f;
    effect->pos.x += effect->vel.x;
    effect->pos.y += effect->vel.y;
    effect->pos.z += effect->vel.z;

    memset(&spawn, 0, 0xe8);
    spawn.car_index = effect->car_index;
    spawn.type = 8;
    spawn.view_count_mask = 0xffff;
    spawn.model = EFFECT_MODEL(EFFECT_MODEL_14);
    spawn.pos = effect->pos;
    spawn.vel.x = 0.5f * effect->vel.x;
    spawn.vel.y = 0.5f * effect->vel.y;
    spawn.vel.z = 0.5f * effect->vel.z;
    spawn.scale = 0.25f * effect->scale;
    spawn.scale_target = effect->scale_target * (0.016666668f * (effect_rand15() / 32767.0f));
    spawn.color = effect->color;
    effect_spawn(&spawn);

    if (effect->timer < 15.0f) {
        effect->scale *= 1.0f - 1.0f / (effect->timer + 1);
    }
}
/* fzgx:end effect_update_rstart_e3scn_ptcl */

/* fzgx:begin effect_draw_rstart_e3scn_ptcl */
#include "mathutil_lc.h"
void effect_draw_rstart_e3scn_ptcl(EffectObject *effect) {
    NodeObj *r;
    Mtx pos;
    Vec3 dir;
    f32 len;

    r = effect->model;
    mathutil_mtxA_from_mtxB_translate(&effect->pos);
    mathutil_mtxA_set_3x3_identity();
    mathutil_mtxA_scale_uniform(effect->scale / r->radius);
    if (test_sphere_in_frustum(&r->center, effect->scale) != 0) {
        psvec_set(&dir, mathutilData->mtxA[2][3], mathutilData->mtxA[1][3], mathutilData->mtxA[0][3]);
        len = mathutil_sqrt(mathutil_sum_of_sq_3(dir.x, dir.y, dir.z));
        if (len > effect->scale + 0.1f) {
            mathutil_mtxA_to_mtx(&pos);
            mathutil_mtxA_from_scale_uniform((len - effect->scale) / len);
            mathutil_mtxA_mult_right(&pos);
        }
        objput_set_mul_color(effect->color.x, effect->color.y, effect->color.z, 1.0f);
        objput_set_z_mode(1, 3, 0);
        objput_queue_model(r);
        objput_set_mul_color(1.0f, 1.0f, 1.0f, 1.0f);
        objput_set_z_mode(1, 3, 1);
    }
}
/* fzgx:end effect_draw_rstart_e3scn_ptcl */

/* fzgx:begin effect_exit_rstart_e3scn_ptcl */
// effect_exit_rstart_e3scn_ptcl: empty in retail (single blr).

void effect_exit_rstart_e3scn_ptcl(void) {
}
/* fzgx:end effect_exit_rstart_e3scn_ptcl */

/* fzgx:begin effect_init_rstart_e3scn_ptclfrag */
void effect_init_rstart_e3scn_ptclfrag(EffectObject *out)
{
    u32 rnd;
    u32 n;
    u32 rand_value;

    effect_rand_seed = effect_rand_seed * 0x41C64E6Du + 0x3039u;
    rnd = effect_rand_seed;
    n = (rnd >> 16) & 0x7FFFu;
    out->timer = (((n / 32767.0f * 0.1f) + 0.125f) * 60.0f);

    effect_rand_seed = effect_rand_seed * 0x41C64E6Du + 0x3039u;
    rnd = effect_rand_seed;
    n = (rnd >> 16) & 0x7FFFu;
    out->rot.z = ((n / 32767.0f - 0.5f) * 65536.0f);

    effect_rand_seed = effect_rand_seed * 0x41C64E6Du + 0x3039u;
    rnd = effect_rand_seed;
    rand_value = (rnd >> 16) & 0x7FFFu;
    out->rot_vel.z = ((rand_value / 32767.0f - 0.5f) * 4096.0f);

    out->intensity = 0.5f;
}
/* fzgx:end effect_init_rstart_e3scn_ptclfrag */

/* fzgx:begin effect_update_rstart_e3scn_ptclfrag */
void effect_update_rstart_e3scn_ptclfrag(EffectObject *p)
{
    f32 d;

    d = 1.0f / (p->timer + 1);
    p->vel.x *= 0.96f;
    p->vel.y *= 0.96f;
    p->vel.z *= 0.96f;
    p->pos.x += p->vel.x;
    p->pos.y += p->vel.y;
    p->pos.z += p->vel.z;
    p->rot_vel.z = 0.99f * p->rot_vel.z;
    p->rot.z += p->rot_vel.z;
    p->color.x += (0.05f * (0.4f - p->color.x));
    p->color.y += (0.0505f * (0.4f - p->color.y));
    p->color.z += (0.051f * (0.4f - p->color.z));
    if (p->timer < 15.0f) {
        p->intensity *= 1.0f - d;
        p->scale_target *= 0.95f;
    } else {
        p->intensity += (0.2f * (1.0f - p->intensity));
    }
}
/* fzgx:end effect_update_rstart_e3scn_ptclfrag */

/* fzgx:begin effect_draw_rstart_e3scn_ptclfrag */
void effect_draw_rstart_e3scn_ptclfrag(EffectObject *effect) {
    NodeObj *model;
    u32 scratch_word;
    f32 mul_color;
    u32 in_frustum;
    model = effect->model;
    mathutil_mtxA_from_mtxB_translate(&effect->pos);
    mathutil_mtxA_set_3x3_identity();
    mathutil_mtxA_scale_uniform((effect->scale / model->radius));
    in_frustum = test_sphere_in_frustum(&model->center, effect->scale);
    scratch_word = in_frustum;
    if ((s32)in_frustum != 0) {
    scratch_word = effect->rot.z;
    mathutil_mtxA_rotate_z(scratch_word);
    mul_color = effect->color.x;
    objput_set_mul_color(mul_color, effect->color.y, effect->color.z, effect->intensity);
    scratch_word = 1;
    objput_set_z_mode(scratch_word, 3, 0);
    objput_queue_model(model);
    mul_color = 1.0f;
    objput_set_mul_color(mul_color, mul_color, mul_color, mul_color);
    scratch_word = 1;
    objput_set_z_mode(scratch_word, 3, 1);
    }
}
/* fzgx:end effect_draw_rstart_e3scn_ptclfrag */

/* fzgx:begin effect_exit_rstart_e3scn_ptclfrag */
// effect_exit_rstart_e3scn_ptclfrag: empty in retail (single blr).

void effect_exit_rstart_e3scn_ptclfrag(void) {
}
/* fzgx:end effect_exit_rstart_e3scn_ptclfrag */

/* fzgx:begin effect_init_rstart_e3scn_ring */
void effect_init_rstart_e3scn_ring(EffectObject *effect) {
    u32 next;

    u32 random;
    f32 r;

    next = ((1103515245) * effect_rand_seed) + 12345;
    random = ((next >> 16) & 0x7FFF);
    r = 0.1f * (random / 32767.0f);
    effect_rand_seed = next;
    effect->timer = (s32)(60.0f * (0.125f + r));
}
/* fzgx:end effect_init_rstart_e3scn_ring */

/* fzgx:begin effect_update_rstart_e3scn_ring */
void effect_update_rstart_e3scn_ring(EffectObject *effect) {
    s32 frame;
    f32 t;

    car_get_model_mtx(effect->car_index, av_system_mathutil_data->mtxA);
    mathutil_mtxA_tf_point((u8 *)effect + 0x94, (u8 *)effect + 0x3c);

    effect->rot.z += effect_rand_step();
    effect->scale_target *= 0.95f;
    effect->scale += effect->scale_target;

    frame = effect->timer;
    if (frame < 60.0f) {
        t = 1.0f - 1.0f / (frame + 1);
        effect->color.x *= t;
        effect->color.y *= 0.99f * t;
        effect->color.z *= 0.95f * t;
    }
}
/* fzgx:end effect_update_rstart_e3scn_ring */

/* fzgx:begin effect_draw_rstart_e3scn_ring */
void effect_draw_rstart_e3scn_ring(EffectObject *p)
{
    RingCullModel *child;
    f32 d;
    f32 t;
    f32 vx;
    f32 vy;
    f32 vz;
    Vec3 v; /* never written: retail reads the frame words as the calls above left them */
    Vec3 *pv = &v;
    RingDrawModel *entity;
    u32 mtx[12];

    child = p->model;
    t = ((game_frame_count + p->index) & 1) ? 1.0f : 0.9f;
    mathutil_mtxA_from_mtxB_translate(&p->pos);
    if (test_sphere_in_frustum(&child->vec, p->scale) == 0) {
        return;
    }
    entity = (RingDrawModel *)EFFECT_MODEL(EFFECT_MODEL_14);
    mathutil_mtxA_set_3x3_identity();
    d = p->scale / entity->radius;
    mathutil_mtxA_scale_uniform(d * t);
    vx = pv->x;
    vy = pv->y;
    vz = pv->z;
    t = mathutil_sqrt(mathutil_sum_of_sq_3(vx, vy, vz));
    if (t > 0.1f + (2.0f * p->scale)) {
        mathutil_mtxA_to_mtx(mtx);
        mathutil_mtxA_from_scale_uniform((t - (2.0f * p->scale)) / t);
        mathutil_mtxA_mult_right(mtx);
    }
    objput_set_z_mode(1, 3, 0);
    objput_set_mul_color(p->color.x, p->color.y, p->color.z, 0.2f);
    objput_queue_model(entity);
    t = 1.0f;
    objput_set_mul_color(t, t, t, t);
    objput_set_z_mode(1, 3, 1);
}
/* fzgx:end effect_draw_rstart_e3scn_ring */

/* fzgx:begin effect_exit_rstart_e3scn_ring */
// effect_exit_rstart_e3scn_ring: empty in retail (single blr).

void effect_exit_rstart_e3scn_ring(void) {
}
/* fzgx:end effect_exit_rstart_e3scn_ring */

/* fzgx:begin effect_init_car_front_thunder */
void effect_init_car_front_thunder(EffectObject *obj) {
    u32 seed = effect_rand_seed * 1103515245 + 12345;
    f32 r = ((seed >> 16) & 0x7FFF) / 32767.0f;
    f64 d = 10.0 * (r - 3.0);

    effect_rand_seed = seed;
    obj->timer = (150.0 + d);
    obj->per_type_int = obj->timer - 20;
}
/* fzgx:end effect_init_car_front_thunder */

/* fzgx:begin effect_update_car_front_thunder */
void effect_update_car_front_thunder(EffectObject *effect) {
    effect->state = 2;
    if (effect->timer <= effect->per_type_int) {
        effect->per_type_short_a += 2;
        if (effect->per_type_short_a >= 14) {
            effect->per_type_short_a = 14;
        }
    }
    effect->intensity = 0.5f * effect->timer;
}
/* fzgx:end effect_update_car_front_thunder */

/* fzgx:begin effect_draw_car_front_thunder */
FrontThunderOffset effect_car_front_thunder_shape[14] = {
    {0.0f, 0.0f}, {-0.1f, -0.1f}, {0.1f, -0.38f}, {0.6f, -0.12f}, {0.9f, 0.5f}, {0.97f, 1.0f}, {1.0f, 2.0f},
    {1.01f, 3.0f}, {1.01f, 4.0f}, {1.02f, 6.0f}, {1.02f, 8.0f}, {1.02f, 11.0f}, {1.03f, 13.0f},
    {1.03f, 14.0f}
};


/* effect_car_front_thunder_shape is a table of (y, z) offsets, 8 bytes per point. */


void effect_draw_car_front_thunder(EffectObject *e) {
    FrontThunderOffset *wave;
    FrontThunderPoint pts[14];
    int j;
    s32 i;
    FrontThunderPoint seg[2];
    Vec3 origin;
    Vec3 off;
    GXColor color;
    f32 mtx[3][4];
    f32 t;
    f32 r;
    f32 g;
    f32 b;
    f32 s;
    f32 scale;
    f32 y;

    if (e->timer <= e->per_type_int) {
    car_get_pos(e->car_index, &origin);
    car_get_body_mtx(e->car_index, mtx);
    {
    Vec3 position;
    position = origin;
    {
    Vec3 dir = { 0.0f, 0.1f, -2.4f };
    mathutil_mtxA_set_3x3(mtx);
    mathutil_mtxA_set_translate(&position);
    mathutil_mtxA_tf_point(&dir, &position);

    t = 0.05f * e->timer;
    if (t > 1.0f) {
        r = (255.0f * e->color.x) + (5.0f * ((effect_rand15() / 32767.0f) - 0.5f));
        g = (255.0f * e->color.y) + (5.0f * ((effect_rand15() / 32767.0f) - 0.5f));
        b = (255.0f * e->color.z) + (5.0f * ((effect_rand15() / 32767.0f) - 0.5f));
    } else {
        r = 255.0f * (e->color.x * t);
        g = 255.0f * (e->color.y * t);
        b = 255.0f * (e->color.z * t);
    }
    color.r = __OSf32tou8(r);
    color.g = __OSf32tou8(g);
    color.b = __OSf32tou8(b);
    color.a = 255;

    i = 2;
    do {
        FrontThunderPoint *p;
        s32 n;
        wave = effect_car_front_thunder_shape;
        ++wave;
        /* The table base is kept separate from the current row. */
        pts[0].pos = position;
        pts[0].color = color;
        dir.x = e->per_type_vec_a.x;
        p = pts;
        ++p;
        for (j = 1; j < e->per_type_short_a; j++, p++) {
            off.x = 0.4 * dir.x;
            s = mathutil_sin(e->per_type_vec_a.y);
            off.z = wave->z;
            y = wave->y;
            y *= s;
            off.y = 1.2 * y;
            if (j == 13) {
                off.z += (f64)(3.0 * (effect_rand15() / 32767.0f));
            }
            mathutil_mtxA_set_3x3(mtx);
            mathutil_mtxA_set_translate((Vec3 *)&position);
            mathutil_mtxA_tf_point(&off, &p->pos);
            p->color = color;
            ++wave;
            scale = 0.1 * j;
            p->pos.x += (scale * ((effect_rand15() / 32767.0f) - 0.5f));
            p->pos.y += (scale * ((effect_rand15() / 32767.0f) - 0.5f));
            p->pos.z += (scale * ((effect_rand15() / 32767.0f) - 0.5f));
            dir.x += e->per_type_vec_a.x;
        }

        if (e->timer >= 25) {
            n = 10.0f + (18.0f * ((effect_rand15() / 32767.0f) - 0.5f));
        } else {
            n = e->timer;
        }
        avline_set_line_width(n);
        avline_set_blend(1, 1, 1, 0);
        mathutil_mtxA_from_mtxB();
        if (e->per_type_short_a > 4) {
            avline_draw_strip_vtx(e->per_type_short_a - 3, pts);
            seg[0] = pts[e->per_type_short_a - 4];
            seg[1] = pts[e->per_type_short_a - 3];
            n *= 0.7;
            avline_set_line_width(n);
            avline_draw_strip_vtx(2, seg);
            seg[0] = pts[e->per_type_short_a - 3];
            seg[1] = pts[e->per_type_short_a - 2];
            n *= 0.5;
            avline_set_line_width(n);
            avline_draw_strip_vtx(2, seg);
            seg[0] = pts[e->per_type_short_a - 2];
            seg[1] = pts[e->per_type_short_a - 1];
            n *= 0.5;
            avline_set_line_width(n);
            avline_draw_strip_vtx(2, seg);
        } else {
            avline_draw_strip_vtx(e->per_type_short_a, pts);
        }
    } while (--i > 0);
    }
    }
    }
}
#undef GAME_MAIN_REL_CAR_TYPES_H
#undef GAME_MAIN_REL_CAR_TYPES_H
/* fzgx:end effect_draw_car_front_thunder */

/* fzgx:begin effect_exit_car_front_thunder */
// effect_exit_car_front_thunder: empty in retail (single blr).

void effect_exit_car_front_thunder(void) {
}
/* fzgx:end effect_exit_car_front_thunder */

/* fzgx:begin effect_init_car_front_thunder_out */
void effect_init_car_front_thunder_out(EffectObject *effect) {
    u32 seed;
    f32 normalized;
    f64 value;

    seed = effect_rand_seed * 0x41c64e6d + 0x3039;
    effect_rand_seed = seed;
    normalized = ((seed >> 16) & 0x7fff) / 32767.0f;
    value = 10.0 * (normalized - 3.0);
    effect->timer = (value + 50.0);
}
/* fzgx:end effect_init_car_front_thunder_out */

/* fzgx:begin effect_update_car_front_thunder_out */
void effect_update_car_front_thunder_out(EffectObject *effect) {
    effect->state = 2;
    effect->per_type_short_a += 2;
    if (effect->per_type_short_a >= 15) {
    effect->per_type_short_a = 15;
    }
    effect->intensity = (0.5f * (s32)effect->timer);
}
/* fzgx:end effect_update_car_front_thunder_out */

/* fzgx:begin effect_draw_car_front_thunder_out */
static const Vec3 effect_front_thunder_out_offset = {0.0f, 0.1f, -2.4f};

f32 effect_car_front_thunder_out_shape[15][2] = {
    {0.0f, 0.0f}, {-0.8f, -0.8f}, {-0.8f, -2.0f}, {0.0f, -3.0f}, {1.0f, -3.5f}, {2.0f, -3.5f}, {4.0f, -3.0f},
    {5.8f, -1.0f}, {6.3f, 0.0f}, {6.8f, 3.0f}, {7.1f, 5.0f}, {7.3f, 8.0f}, {8.0f, 9.7f}, {8.5f, 11.0f},
    {8.8f, 12.0f}
};



void effect_draw_car_front_thunder_out(EffectObject *effect) {
    f32 red, green, blue;
    u32 color;
    f32 *shape;
    FrontThunderOutVertex *tail3;
    FrontThunderOutVertex *tail2;
    s32 i;
    FrontThunderOutVertex *point;
    s32 width;
    f32 jitter;
    FrontThunderOutVertex pts[15];
    f32 mtx[3][4];
    FrontThunderOutVertex seg[2];
    Triple car_pos;
    Vec3 point_offset;
    Vec3 position;
    Vec3 offset;
    u8 rgba[4];
    f32 t;
    car_get_pos(effect->car_index, &car_pos);
    car_get_body_mtx(effect->car_index, &mtx);
    position = *(Vec3 *)&car_pos;
    offset = effect_front_thunder_out_offset;
    mathutil_mtxA_set_3x3(&mtx);
    mathutil_mtxA_set_translate(&position);
    mathutil_mtxA_tf_point(&offset, &position);
    t = 0.05f * effect->timer;
    if (t > 1.0f) {
        red = (5.0f * (EFFECT_RAND01() - 0.5f)) + (255.0f * effect->color.x);
        green = (5.0f * (EFFECT_RAND01() - 0.5f)) + (255.0f * effect->color.y);
        blue = (5.0f * (EFFECT_RAND01() - 0.5f)) + (255.0f * effect->color.z);
    } else {
        red = 255.0f * (effect->color.x * t);
        green = 255.0f * (effect->color.y * t);
        blue = 255.0f * (effect->color.z * t);
    }
    rgba[0] = __OSf32tou8(red);
    rgba[1] = __OSf32tou8(green);
    rgba[2] = __OSf32tou8(blue);
    rgba[3] = 255;
    pts[0].pos = position;
    pts[0].color = *(u32 *)rgba;
    offset.x = effect->per_type_vec_a.x;
    for (shape = &effect_car_front_thunder_out_shape[1][0], point = &pts[1], i = 1; i < effect->per_type_short_a; shape += 2, i++, point++) {
        point_offset.x = 0.4 * offset.x;
        point_offset.y = shape[0] * mathutil_sin((s32)effect->per_type_vec_a.y);
        point_offset.z = shape[1];
        if (i == 14) {
            point_offset.z = point_offset.z + (f64)(3.0 * EFFECT_RAND01());
        }
        mathutil_mtxA_set_3x3(&mtx);
        mathutil_mtxA_set_translate((Vec3 *)&position);
        mathutil_mtxA_tf_point(&point_offset, &point->pos);
        point->color = *(u32 *)rgba;
        jitter = 0.1 * i;
        point->pos.x += (jitter * (EFFECT_RAND01() - 0.5f));
        point->pos.y += (jitter * (EFFECT_RAND01() - 0.5f));
        point->pos.z += (jitter * (EFFECT_RAND01() - 0.5f));
        offset.x += effect->per_type_vec_a.x;
    }
    if (effect->timer >= 10) {
        width = (10.0f + (19.0f * (EFFECT_RAND01() - 0.5f)));
    } else {
        width = effect->timer;
    }
    avline_set_line_width(width);
    avline_set_blend(1, 1, 1, 0);
    mathutil_mtxA_from_mtxB();
    if (effect->per_type_short_a > 4) {
        avline_draw_strip_vtx(effect->per_type_short_a - 3, pts);
        seg[0] = pts[effect->per_type_short_a - 4];
        tail3 = &pts[-3];
        seg[1] = tail3[effect->per_type_short_a];
        width *= 0.7;
        avline_set_line_width(width);
        avline_draw_strip_vtx(2, seg);
        seg[0] = tail3[effect->per_type_short_a];
        tail2 = &pts[-2];
        seg[1] = tail2[effect->per_type_short_a];
        width *= 0.5;
        avline_set_line_width(width);
        avline_draw_strip_vtx(2, seg);
        seg[0] = tail2[effect->per_type_short_a];
        seg[1] = pts[effect->per_type_short_a - 1];
        width *= 0.5;
        avline_set_line_width(width);
        avline_draw_strip_vtx(2, seg);
    } else {
        avline_draw_strip_vtx(effect->per_type_short_a, pts);
    }
}

#undef GAME_MAIN_REL_CAR_TEST_TYPES_H
#undef GAME_MAIN_REL_CAR_TYPES_H
/* fzgx:end effect_draw_car_front_thunder_out */

/* fzgx:begin effect_exit_car_front_thunder_out */
// effect_exit_car_front_thunder_out: empty in retail (single blr).

void effect_exit_car_front_thunder_out(void) {
}
/* fzgx:end effect_exit_car_front_thunder_out */

/* fzgx:begin effect_init_car_belt */
void effect_init_car_belt(EffectObject *self) {
    if (self->timer == 0) {
        u32 value = effect_rand_seed * 0x41C64E6D + 0x3039;
        effect_rand_seed = value;
        value = (value >> 16) & 0x7FFF;
        self->timer = ((60.0f) * ((0.100000001f) + value / (32767.0f)));
    }
    self->pos = self->per_type_vec_a;
    car_get_body_mtx(self->car_index, self->mtx[0]);
}
/* fzgx:end effect_init_car_belt */

/* fzgx:begin effect_update_car_belt */
#define GAME_MAIN_REL_EFFECT_TYPES_H

#define GAME_MAIN_REL_CAR_TEST_TYPES_H

void effect_update_car_belt(EffectObject *self) {
    f32 mtx[12];
    f32 pos[3];
    f32 t;
    s32 age;

    self->state = 2;
    car_get_pos(self->car_index, pos);
    car_get_body_mtx(self->car_index, mtx);

    t = 1.0f - self->drag;
    self->vel.x *= t;
    self->vel.y *= t;
    self->vel.z *= t;
    self->pos.x += self->vel.x;
    self->pos.y += self->vel.y;
    self->pos.z += self->vel.z;

    if (self->per_type_state != 0) {
        self->per_type_vec_a.x += (0.2f * self->vel.x);
        self->per_type_vec_a.y += (0.2f * self->vel.y);
        self->per_type_vec_a.z += (0.2f * self->vel.z);
    }

    mathutil_mtx_nlerp_rotation(0.05f, self->mtx, mtx, self->mtx);

    self->drag += (0.05f * (self->drag_target - self->drag));
    self->scale += (0.2f * (self->scale_target - self->scale));

    age = self->timer;
    if (age < 24.0) {
        /* the common factor is CSE'd by the compiler; writing it out per
           component keeps the color load ahead of the literal */
        self->color.x = self->color.x * (1.0f - 1.0f / (age + 1));
        self->color.y = self->color.y * (1.0f - 1.0f / (age + 1));
        self->color.z = self->color.z * (1.0f - 1.0f / (age + 1));
    }
}
#undef GAME_MAIN_REL_EFFECT_TYPES_H
#undef GAME_MAIN_REL_CAR_TEST_TYPES_H
/* fzgx:end effect_update_car_belt */

/* fzgx:begin effect_draw_car_belt */
static inline void effect_mtxA_translate_by_pos(EffectObject *effect) {
 mathutil_mtxA_translate(&effect->pos);
}

#define CLAMP255(v) ((v) < 0.0 ? 0.0 : (v) > 255.0 ? 255.0 : (v))

#define COLORS(R) { d.color.bytes[0]=(u8)CLAMP255(1.5*(u32)(R)); d.color.bytes[1]=(u8)CLAMP255(1.5*(u32)d.color.bytes[1]); d.color.bytes[2]=(u8)CLAMP255(1.5*(u32)d.color.bytes[2]); }

void effect_draw_car_belt(EffectObject *effect) {
 void *model;
 u8 mode;
 f32 (*draw_mtx)[4];
 u8 i;
 f32 zero,scale,length,half;
 BackgroundQuad d;
 Vec3 head,tail,mid,diff;
 Vec3 car_pos;
 s16 ax,ay;
 f32 z,y,x,t;
 car_get_pos(effect->car_index,&car_pos);
 model=effect->model;
 mathutil_mtxA_set_3x3(effect->mtx);
 x=car_pos.x; y=car_pos.y; z=car_pos.z;
 mtx_set_translate((void *)LC_BASE, x, y, z);
 mathutil_mtxA_tf_point(&effect->pos,&head);
 mathutil_mtxA_tf_point(&effect->per_type_vec_a,&tail);
 mathutil_mtxA_from_mtxB();
 mathutil_mtxA_tf_point(&head,&head); mathutil_mtxA_tf_point(&tail,&tail);
 if (camera_is_view_driving(camera_get_current_view()) && effect->car_index==camera_get_current_view_car()) mode=1;
 else if(camera_is_view_driving(camera_get_current_view())) mode=2;
 else mode=3;
 memset(&d,0,64);
 scale=effect->scale;
 d.half_size=0.7071067690849304f*scale;
 d.color.bytes[0]=255.0f*effect->color.x;
 d.color.bytes[1]=255.0f*effect->color.y;
 d.color.bytes[2]=255.0f*effect->color.z;
 d.color.bytes[3]=255;
 d.flags|=2;
 if(mode==1) COLORS(d.color.bytes[0]) else COLORS(d.color.bytes[0])
 zero=0.0f; half=0.5f;
 draw_mtx=d.mtx;
 for(i=mode;i!=0;i--) {
 t=effect->intensity;
 switch(i) {
 case 4: head.x-=t;head.y+=t;tail.x-=t;tail.y+=t;break;
 case 3: t=2.0f*t;head.x+=t;tail.x+=t;break;
 case 2: t=2.0f*t;head.y-=t;tail.y-=t;break;
 case 1: if(mode==1) {head.y=head.y+(2.0f*t);} else {t=2.0f*t;head.x-=t;tail.x-=t;}break;
 }
 diff.x=head.x-tail.x; diff.y=head.y-tail.y;
 if(zero==diff.x && zero==diff.y) {effect_mtxA_translate_by_pos(effect);mathutil_mtxA_set_3x3_identity();}
 else {
 mid.x=0.5f*(head.x+tail.x);
 mid.y=0.5f*(head.y+tail.y);
 mid.z=0.5f*(head.z+tail.z);
 length=0.9*mathutil_sqrt(mathutil_vec_distance_sq((Vec3 *)&head,(Vec3 *)&tail));
 mathutil_calc_look_at_pitch_yaw(&head,&tail,&ax,&ay);
 mathutil_mtxA_from_translate(&mid);mathutil_mtxA_rotate_y(ay);mathutil_mtxA_rotate_x(ax);
 mathutil_mtxA_scale_xyz(1.0f,1.0f,length/scale);
 mathutil_mtxA_rotate_x(0x4000);
 mathutil_mtxA_rigid_inv_tf_origin(&diff);mathutil_mtxA_rotate_y(mathutil_atan2(diff.x,diff.z));
 }
 mathutil_mtxA_to_mtx(draw_mtx);
 d.cull_radius=(length*half>d.half_size)?length*half:d.half_size;
 ptclput_add_quad(&d,model);
 }
}

#undef GAME_MAIN_REL_CAR_TEST_TYPES_H
#undef GAME_MAIN_REL_CAR_TYPES_H
#undef GAME_VEC3_H
#undef CLAMP255
#undef COLORS
/* fzgx:end effect_draw_car_belt */

/* fzgx:begin effect_exit_car_belt */
// effect_exit_car_belt: empty in retail (single blr).

void effect_exit_car_belt(void) {
}
/* fzgx:end effect_exit_car_belt */

/* fzgx:begin effect_init_car_smoke */
void effect_init_car_smoke(EffectObject *obj) {
    obj->per_type_short_b = 0;
}
/* fzgx:end effect_init_car_smoke */

/* fzgx:begin effect_update_car_smoke */
void effect_update_car_smoke(EffectObject *p) {
    f32 t;
    s32 n;
    p->state = 2;
    effect_smoke_count = effect_smoke_count + 1;
    if (effect_smoke_count > 150) {
        p->state = 3;
    }
    if (camera_is_sphere_visible(&p->pos.x, p->scale) == 0) {
        p->state = 3;
    }
    t = 1.0f - p->drag;
    p->vel.x *= t;
    p->vel.y *= t;
    p->vel.z *= t;
    p->vel.y += 0.004f;
    p->vel.x += 0.001f;
    p->pos.x += p->vel.x;
    p->pos.y += p->vel.y;
    p->pos.z += p->vel.z;
    p->drag = p->drag + (0.05f * (p->drag_target - p->drag));
    p->scale = p->scale + (0.01f * (p->scale_target - p->scale));
    p->per_type_short_b += p->per_type_short_a;
    n = p->timer;
    p->color.x = p->color.x * (1.0f - 1.0f / (n + 1));
    p->color.y = p->color.y * (1.0f - 1.0f / (n + 1));
    p->color.z = p->color.z * (1.0f - 1.0f / (n + 1));
}
/* fzgx:end effect_update_car_smoke */

/* fzgx:begin effect_draw_car_smoke */
void effect_draw_car_smoke(EffectObject *self)
{
Vec3 v;
BackgroundQuad out;
AvModel *obj;
EffectObject *s;
f32 cr;
f32 cg;
f32 cb;
f32 scale;
f32 fade;
f32 d;
s = self;
obj = (s->model);
scale = s->scale;
mathutil_mtxA_from_mtxB();
mathutil_mtxA_tf_point(&s->pos, &v);
if (v.z > -0.00000011920929f) { return; }
d = 240.0f * ((2.0f * obj->radius) * scale) / (-v.z * get_perspective_tan());
fade = 1.0f;
if (d < 100.0f) { return; }
if (d < 300.0f) { f32 range = 200.0f; fade = fade * ((d - 100.0f) / range); }
if (d > 10000.0f) { return; }
if (d > 5000.0f) { fade = fade * (1.0f - (d - 5000.0f) / 5000.0f); }
mathutil_mtxA_from_translate(&v);
mathutil_mtxA_rotate_z(s->per_type_short_b);
memset(&out, 0, sizeof(out));
mathutil_mtxA_to_mtx(out.mtx);
out.half_size = 0.70710677f * scale;
cr = 255.0f * (s->color.x);
out.color.bytes[0] = cr * fade;
cg = 255.0f * s->color.y;
out.color.bytes[1] = cg * fade;
cb = 255.0f * s->color.z;
out.color.bytes[2] = cb * fade;
out.color.bytes[3] = 255.0f * fade;
out.cull_radius = 0.70710677f * scale;
ptclput_add_quad(&out, obj);
}
/* fzgx:end effect_draw_car_smoke */

/* fzgx:begin effect_exit_car_smoke */
// effect_exit_car_smoke: empty in retail (single blr).

void effect_exit_car_smoke(void) {
}
/* fzgx:end effect_exit_car_smoke */

/* fzgx:begin effect_init_car_repair */

void effect_init_car_repair(EffectObject *self)
{
    f32 b;
    u32 v;

    if (self->timer == 0) {
        self->timer = (0.4f + 0.1f * (effect_rand_step() / 32767.0f)) * 60.0f;
    }

    v = car_get_camera_slot(self->car_index);

    if (camera_is_view_driving(v) != 0 && camera_get_view_preset_id((u8)v) == 0) {
        *(&self->color.x) = 0.0f;
        self->color.y = 0.0f;
        self->color.z = 0.0f;
    } else {
        b = 0.5f + 0.2f * (effect_rand_step() / 32767.0f);
        self->color.x = (204.0f * (0.5f * (1.0f + b))) / 255.0f;
        self->color.y = (85.0f * b) / 255.0f;
        self->color.z = 0.0f;
    }
}
/* fzgx:end effect_init_car_repair */

/* fzgx:begin effect_exit_car_repair */
// effect_exit_car_repair: empty in retail (single blr).

void effect_exit_car_repair(void) {
}
/* fzgx:end effect_exit_car_repair */

/* fzgx:begin effect_update_car_repair */
void effect_update_car_repair(EffectObject *effect)
{
    s32 camera;
    f32 random;
    f32 scale;
    if (((car_get_surface_flags(effect->car_index) >> 27) & 1) && ((effect->flags >> 18) & 1)) {
        effect->timer++;
    } else {
        effect->flags &= ~0x40000;
    }
    car_get_effect_pos(effect->car_index, &effect->pos);
    camera = car_get_camera_slot(effect->car_index);
    if (camera_is_view_driving(camera) && camera_get_view_preset_id((u8)camera) == 0) {
        effect->color.x += (0.05f * -effect->color.x);
        effect->color.y += (0.05f * -(effect->color.y));
        effect->color.z += (0.05f * -effect->color.z);
    } else {
        effect_rand_seed = effect_rand_seed * 0x41C64E6D + 12345;
        random = 0.5f + (0.1f * (((effect_rand_seed >> 16) & 0x7FFF) / 32767.0f));
        effect->color.x = (204.0f * (0.5f * (1.0f + random))) / 255.0f;
        effect->color.y = (85.0f * random) / 255.0f;
        effect->color.z = 0.0f;
    }
    if (current_background.index == 6) {
        effect->color.x *= 0.2f;
        effect->color.y *= 0.2f;
        effect->color.z *= 0.2f;
    }
    if (effect->timer < 20) {
        scale = 1.0f + (-0.05f * effect->timer);
        effect->color.x *= 1.0f - scale;
        effect->color.y *= 1.0f - scale;
        effect->color.z *= 1.0f - scale;
    }
}
/* fzgx:end effect_update_car_repair */

/* fzgx:begin effect_draw_car_repair */
void effect_draw_car_repair(EffectObject *self) {
BackgroundQuad work;
struct EffectTmpMtx original_mtx;
void *object;
f32 radius;
f32 distance;
f32 scale;
f32 v[3];
object = self->model;
radius = self->scale;
mathutil_mtxA_from_mtxB_translate(&self->pos.x);
mathutil_mtxA_set_3x3_identity();
psvec_set(v, mathutilData->mtxA[2][3], mathutilData->mtxA[1][3], mathutilData->mtxA[0][3]);
distance = mathutil_sqrt(mathutil_sum_of_sq_3(v[0], v[1], v[2]));
if (distance > 0.1f + radius) {
mathutil_mtxA_to_mtx(&original_mtx);
mathutil_mtxA_from_scale_uniform((distance - radius) / distance);
mathutil_mtxA_mult_right(&original_mtx);
}
memset(&work, 0, sizeof(work));
mathutil_mtxA_to_mtx(work.mtx);
scale = 0.70710677f * self->scale;
work.half_size = scale;
work.color.bytes[0] = (255.0f * self->color.x);
work.color.bytes[1] = (255.0f * self->color.y);
work.color.bytes[2] = (255.0f * self->color.z);
work.color.bytes[3] = 0xff;
work.cull_radius = scale;
ptclput_add_quad(&work, object);
}
/* fzgx:end effect_draw_car_repair */

/* fzgx:begin effect_init_car_spark */
void effect_init_car_spark(EffectObject *self) {
    self->intensity = 255.0f;
    if (self->model != 0) {
        f32 init_scale;
        effect_rand_seed = effect_rand_seed * 1103515245 + 12345;
        init_scale = 1.0f;
        self->rot.x = ((effect_rand_seed >> 16) & 0x7fff);
        effect_rand_seed = effect_rand_seed * 1103515245 + 12345;
        self->rot.y = ((effect_rand_seed >> 16) & 0x7fff);
        effect_rand_seed = effect_rand_seed * 1103515245 + 12345;
        self->rot.z = ((effect_rand_seed >> 16) & 0x7fff);
        self->scale = init_scale;
    }
    self->flags |= 0x40000000;
}
/* fzgx:end effect_init_car_spark */

/* fzgx:begin effect_exit_car_spark */
// effect_exit_car_spark: empty in retail (single blr).

void effect_exit_car_spark(void) {
}
/* fzgx:end effect_exit_car_spark */

/* fzgx:begin effect_update_car_spark */
#include "mathutil_lc.h"
static inline void effect_set_translation(EffectObject *obj) {
    mathutil_mtxA_set_translate((Vec3 *)&obj->per_type_vec_a.x);
}

static inline f32 length(Vec3 *v) {
    return mathutil_sqrt(effect_len_sq((Vec3 *)v));
}

void effect_update_car_spark(EffectObject *obj) {
    Vec3 pos;
    Vec3 vel;
    Vec3 up;
    f32 len;
    f32 spin;

    obj->state = 2;
    if (obj->model != 0) {
        if (++effect_spark_leaf_count > 200) {
            obj->state = 3;
        }
        if (camera_is_sphere_visible(&obj->pos, 4.0f) == 0) {
            obj->state = 3;
        }
        obj->vel.y += -0.06f;
        mathutil_mtxA_from_rotate_y(obj->rot.y);
        mathutil_mtxA_rotate_x(obj->rot.x);
        mathutil_mtxA_rotate_z(obj->rot.z);
        up.x = 0.0f;
        up.y = 1.0f;
        up.z = 0.0f;
        mathutil_mtxA_tf_vec(&up, &up);
        length(&obj->vel);
        len = -0.03f * mathutil_vec_dot_prod((Vec3 *)&up, (Vec3 *)&obj->vel);
        obj->vel.x += up.x * len;
        obj->vel.y += (up.y * len);
        obj->vel.z += (up.z * len);
        obj->vel.x *= 0.96f;
        obj->vel.y *= 0.96f;
        obj->vel.z *= 0.96f;
        mathutil_mtxA_set_3x3(obj->mtx);
        effect_set_translation(obj);
        mathutil_mtxA_rigid_inv_tf_point(&obj->pos, &pos);
        mathutil_mtxA_rigid_inv_tf_vec(&obj->vel, &vel);
        if (pos.y < -0.5f) {
            effect_rand_seed = effect_rand_seed * 1103515245 + 12345;
            vel.y = -1.0f * vel.y + (f64)(vel.y * (((effect_rand_seed >> 16) & 0x7FFF) / 32767.0f - 0.5));
            mathutil_mtxA_tf_vec(&up, &up);
            vel.x = vel.x + (f64)(0.2 * up.x * vel.y);
            vel.y = vel.y + (f64)(0.2 * up.y * vel.y);
            vel.z = vel.z + (f64)(0.2 * up.z * vel.y);
        }
        mathutil_mtxA_tf_point(&pos, &obj->pos);
        mathutil_mtxA_tf_vec(&vel, &obj->vel);
        obj->pos.x += obj->vel.x;
        obj->pos.y += obj->vel.y;
        obj->pos.z += obj->vel.z;
        spin = 512.0f / obj->scale;
        obj->rot_vel.x += (s32)(spin * (obj->vel.x + obj->vel.y));
        obj->rot_vel.y += (s32)(spin * (obj->vel.y + obj->vel.z));
        obj->rot_vel.z += (s32)(spin * (obj->vel.z + obj->vel.x));
        obj->rot_vel.x -= obj->rot_vel.x >> 5;
        obj->rot_vel.y -= obj->rot_vel.y >> 5;
        obj->rot_vel.z -= obj->rot_vel.z >> 5;
        obj->rot.x += obj->rot_vel.x;
        obj->rot.y += obj->rot_vel.y;
        obj->rot.z += obj->rot_vel.z;
    } else {
        obj->prev_pos = obj->pos;
        len = 1.0f - obj->drag;
        obj->vel.x *= len;
        obj->vel.y *= len;
        obj->vel.z *= len;
        len = length(&obj->vel);
        effect_rand_seed = effect_rand_seed * 1103515245 + 12345;
        obj->vel.x += (0.1f * (len * (((effect_rand_seed >> 16) & 0x7FFF) / 32767.0f - 0.5f)));
        effect_rand_seed = effect_rand_seed * 1103515245 + 12345;
        obj->vel.y += (0.1f * (len * (((effect_rand_seed >> 16) & 0x7FFF) / 32767.0f - 0.5f)));
        effect_rand_seed = effect_rand_seed * 1103515245 + 12345;
        obj->vel.z += (0.1f * (len * (((effect_rand_seed >> 16) & 0x7FFF) / 32767.0f - 0.5f)));
        obj->vel.y += -0.03f;
        obj->pos.x += obj->vel.x;
        obj->pos.y += obj->vel.y;
        obj->pos.z += obj->vel.z;
        if (((obj->flags >> 12) & 1) == 0) {
            mathutil_mtxA_set_3x3(obj->mtx);
            effect_set_translation(obj);
            mathutil_mtxA_rigid_inv_tf_point(&obj->pos, &pos);
            mathutil_mtxA_rigid_inv_tf_vec(&obj->vel, &vel);
            if (pos.y < -0.5f) {
                effect_rand_seed = effect_rand_seed * 1103515245 + 12345;
                vel.y = -1.0f * vel.y + (f64)(vel.y * (((effect_rand_seed >> 16) & 0x7FFF) / 32767.0f - 0.5));
                vel.z = 0.95f * vel.z;
            }
            mathutil_mtxA_tf_point(&pos, &obj->pos);
            mathutil_mtxA_tf_vec(&vel, &obj->vel);
        }
        obj->drag += (0.03f * (obj->drag_target - obj->drag));
        obj->intensity *= 1.0f - 1.0f / (obj->timer + 1);
    }
}
/* fzgx:end effect_update_car_spark */

/* fzgx:begin effect_draw_car_spark */


static inline void effect_extrapolate(Vec3 *out, Vec3 *prev, Vec3 *a) {
    f64 px, py, pz, ax, ay, az;
    px = 1.5 * prev->x;
    py = 1.5 * prev->y;
    pz = 1.5 * prev->z;
    ax = 0.5 * a->x;
    ay = 0.5 * a->y;
    az = 0.5 * a->z;
    out->x = px - ax;
    out->y = py - ay;
    out->z = pz - az;
}


/* The squared length of v, kept between 0.1 and 0.3. */
static inline f32 effect_clamped_len_sq(Vec3 *v) {
    f32 x = v->x;
    f32 y = v->y;
    f32 z = v->z;

    return mathutil_sum_of_sq_3(x, y, z) < 0.1f   ? 0.1f
           : mathutil_sum_of_sq_3(x, y, z) > 0.3f ? 0.3f
                                                  : mathutil_sum_of_sq_3(x, y, z);
}

void effect_draw_car_spark(EffectObject *effect) {
    BackgroundQuad draw;
    SparkLineVertex b;
    SparkLineVertex a;
    SparkLineVertex *bp;
    Vec3 prev;
    Vec3 mid;
    f32 red;
    f32 green;
    f32 blue;
    f32 dx;
    f32 dz;
    f32 dy;
    f32 len2;
    f32 alpha;
    f32 dist;
    f32 t;
    void *model;
    s32 timer;

    if (camera_get_current_view_flags() & 0x80000000) {
        return;
    }
    if (effect->model != NULL) {
        len2 = effect_clamped_len_sq(&effect->vel);
        mathutil_mtxA_from_mtxB_translate((CamEntry *)&effect->pos);
        mathutil_mtxA_rotate_y(effect->rot.y);
        mathutil_mtxA_rotate_x(effect->rot.x);
        mathutil_mtxA_rotate_z(effect->rot.z);
        timer = effect->timer;
        model = effect->model;
        alpha = 1.0f;
        if (timer < 12) {
            alpha *= 0.083333336f * timer;
        }
        memset(&draw, 0, sizeof(draw));
        mathutil_mtxA_to_mtx(draw.mtx);
        red = 255.0f * alpha;
        green = 51.0f * alpha;
        blue = 0.0f;
        draw.color.bytes[0] = __OSf32tou8(red);
        draw.color.bytes[1] = __OSf32tou8(green);
        draw.color.bytes[2] = __OSf32tou8(blue);
        draw.color.bytes[3] = 0xFF;
        draw.half_size = 0.70710677f * (2.0f * len2);
        ptclput_add_quad(&draw, model);
    } else {
        mathutil_mtxA_from_mtx((Vec3 *)game_scene_work->prev_view_mtx);
        mathutil_mtxA_tf_point((Vec3 *)&effect->prev_pos, (Vec3 *)&prev);
        mathutil_mtxA_from_mtxB();
        mathutil_mtxA_tf_point((Vec3 *)&effect->pos, (Vec3 *)&a.pos);
        bp = &b;
        effect_extrapolate(&b.pos, &prev, &a.pos);
        mathutil_mtxA_from_identity();
        dist = mathutil_sqrt(mathutil_vec_distance_sq(&a.pos, &b.pos));
        mid.x = 0.5f * ((dx = a.pos.x) + (dy = b.pos.y));
        mid.y = 0.5f * (a.pos.y + dy);
        mid.z = 0.5f * (a.pos.z + b.pos.z);
        if (test_sphere_in_frustum(&mid, 0.5f * dist) != 0) {
            t = a.pos.z;
            a.color[0] = 255.0f * effect->color.x;
            a.color[1] = 255.0f * effect->color.y;
            a.color[2] = 255.0f * effect->color.z;
            a.color[3] = 255.0f * effect->intensity;
            b.color[0] = 88.0f * effect->color.x;
            b.color[1] = 88.0f * effect->color.y;
            b.color[2] = 88.0f * effect->color.z;
            b.color[3] = 255.0f * effect->intensity;
            if (t < -3.0) {
                t = 1.5f;
            } else if (t > 0.0) {
                t = 4.5f;
            } else {
                t = 1.5 + (3.0 + t);
            }
            if ((effect->flags >> 12) & 1) {
                t *= 2.0f;
            }
            avline_set_line_width(6.0f * t);
            avline_set_blend(1, 1, 1, 0);
            avline_draw_seg_vtx(&a, bp);
        }
    }
    return;
}
#undef GAME_MAIN_REL_CAMERA_TYPES_H
#undef GAME_VEC3_H
#undef GAME_MAIN_REL_CAR_TEST_TYPES_H
/* fzgx:end effect_draw_car_spark */

/* fzgx:begin effect_init_car_thunder02 */
void effect_init_car_thunder02(EffectObject *effect) {
    if (effect->per_type_state == 1) {
        if ((s32)effect->timer == 0) {
            effect_rand_seed = effect_rand_seed * 0x41C64E6D + 12345;
            effect->timer = (s32)(60.0f * (0.4f + (0.25f * (((effect_rand_seed >> 16) & 0x7FFF) / 32767.0f))));
        }
    } else {
        if ((s32)effect->timer == 0) {
            effect_rand_seed = effect_rand_seed * 0x41C64E6D + 12345;
            effect->timer = (s32)(60.0f * (0.08f + (0.25f * (((effect_rand_seed >> 16) & 0x7FFF) / 32767.0f))));
        }
    }
}
/* fzgx:end effect_init_car_thunder02 */

/* fzgx:begin effect_update_car_thunder02 */
static inline EffectObject *effect_find_by_serial(EffectObject *p, s32 count, s32 key) {
    for (; count != 0; count--, p++) {
        if (p->state && p->serial == key) break;
    }
    if (count == 0) p = 0;
    return p;
}

/* Takes the given part of the colour away. */
static inline void fade_color(Vec3 *color, f32 amount) {
    color->x *= 1.0f - amount;
    color->y *= 1.0f - amount;
    color->z *= 1.0f - amount;
}

void effect_update_car_thunder02(EffectObject *effect) {
EffectObject *obj;
s32 active=0;
s32 key;
u8 *p;
s32 count;
s32 j;
struct {u32 a[12];} matrix;
Vec3 offset;
Triple pos;
Vec3 rel;
f32 z,y,x,t,f;
f32 dx,dz,dy;
EffectCarRestartView *car=effect->user_data;
if(effect->per_type_state==1 && car->restart_timer!=0) {active=1; effect->timer++;}
car_get_body_mtx(effect->car_index,&matrix);
car_get_pos(effect->car_index,&pos);
mathutil_mtxA_set_3x3(&matrix);
if(effect->per_type_state==1 && active) {
key=effect->rot.z;
effect_find_by_serial(effect_pool,190,key);
obj=effect_find_by_serial(effect_pool2,200,key);
if(obj) {
mathutil_mtxA_set_3x3(&matrix);
x=obj->pos.x; y=obj->pos.y; z=obj->pos.z;
mtx_set_translate((void *)LC_BASE, x, y, z);
f=1.2f;
switch(effect->per_type_int) {
case 0: {Vec3 v={1.1f,0.0f,0.9f}; ((f32 *)&v)[1]=-f; rel=v; break;}
case 1: {Vec3 v={-1.1f,0.0f,0.9f}; ((f32 *)&v)[1]=-f; rel=v; break;}
case 2: {Vec3 v={0.0f,0.0f,-0.7f}; ((f32 *)&v)[1]=-f; rel=v; break;}
}
mathutil_mtxA_rotate_y(obj->rot.y); mathutil_mtxA_rotate_x(obj->rot.x); mathutil_mtxA_rotate_z(obj->rot.z);
mathutil_mtxA_tf_point(&rel,&effect->end);
}}
/* angular velocity decay (0x5a, 0x5c): a two-element loop keeps 0.98f and the
   int-to-float bias in registers across both stores */
if(!active) {for(count=0;count<2;count++) (&effect->rot_vel.x)[count]*=0.98f;}
mathutil_mtxA_set_3x3(&matrix);
{ f32 pz,py,px;
px=((f32 *)&pos)[0]; py=((f32 *)&pos)[1];pz=((f32 *)&pos)[2];
mtx_set_translate((void *)LC_BASE, px, py, pz);
}
f=0.01f;
effect->rot.x+=effect->rot_vel.x;effect->rot.y+=effect->rot_vel.y;
effect->scale=effect->scale+(f*(effect->scale_target-effect->scale));
mathutil_mtxA_rotate_y(effect->rot.y); mathutil_mtxA_rotate_x(effect->rot.x);
{Vec3 v={0.0f,0.0f,0.0f};((f32 *)&v)[2]=-effect->scale;offset=v;}
mathutil_mtxA_tf_point(&offset,&effect->pos);
if(!active) {effect->per_type_vec_a.x+=effect->per_type_vec_b.x;effect->per_type_vec_a.y+=effect->per_type_vec_b.y;effect->per_type_vec_a.z+=effect->per_type_vec_b.z;}
effect->intensity=0.5f*(effect->timer<0.0f ? 0.0f : effect->timer>15.0f ? 15.0f : effect->timer);
if(effect->timer<20 && !active) {
fade_color(&effect->color, 1.0f+(-0.05f*effect->timer));
}
if(!active) {
t=mathutil_sqrt(mathutil_vec_distance_sq((Vec3 *)&pos, &effect->end));
if(t>50.0f) effect->state=3;
else if(t>10.0f) fade_color(&effect->color, 0.025f*(t-10.0f));
}
}
#undef GAME_MAIN_REL_CAR_TEST_TYPES_H
#undef GAME_MAIN_REL_CAR_TYPES_H
#undef GAME_VEC3_H
/* fzgx:end effect_update_car_thunder02 */

/* fzgx:begin effect_draw_car_thunder02 */
void effect_draw_car_thunder02(EffectObject *object) {
    FnLocal local;
    FnNode *node;
    FnNode *allocated;

    car_get_pos(object->car_index, &local);
    mathutil_mtxA_from_mtxB();
    if (test_sphere_in_frustum(&object->pos.x, 4.0f)) {
        node = ord_tbl_get_entry_for_pos(&local);
        allocated = ord_tbl_alloc_node(0xc);
        if (allocated != 0) {
            allocated->callback = (void *)effect_draw_car_thunder02_node;
            allocated->object = object;
            ord_tbl_insert_node( (void **)(node), (void **)(allocated));
        }
    }
}
/* fzgx:end effect_draw_car_thunder02 */

/* fzgx:begin effect_draw_car_thunder02_node */
#include "mathutil_lc.h"
static BackgroundCurveKey effect_car_thunder02_curve_x[2] = {{2, 0.0f, 0.0f, 0.0f, 0.0f}, {2, 1.0f, 0.0f, 0.0f, 0.0f}};
static BackgroundCurveKey effect_car_thunder02_curve_y[2] = {{2, 0.0f, 0.0f, 0.0f, 0.0f}, {2, 1.0f, 0.0f, 0.0f, 0.0f}};
static BackgroundCurveKey effect_car_thunder02_curve_z[2] = {{2, 0.0f, 0.0f, 0.0f, 0.0f}, {2, 1.0f, 0.0f, 0.0f, 0.0f}};
#define GAME_MAIN_REL_CAMERA_TYPES_H



void effect_draw_car_thunder02_node(struct Thunder02DrawNode *node, u32 unused_second_arg, u32 unused_third_arg) {
Thunder02Effect *effect;
s32 i;
Thunder02Vertex *vout;
u32 unused_word;
f32 colorR,colorG,colorB;
f32 intensity,bend,size,half_size;
f64 tan_z,tan_y,tan_x;
f64 attached_jitter;
f32 end_tan_x,end_tan_y,end_tan_z,t,rand_z,rand_y,rand_x,jitter,base,random,radius,tan_len,gain,brightness;
f32 span_len,curve_pos_x,curve_pos_y,curve_pos_z,end_dist,start_dist,lz;
u32 seed;
ThunderModel *model; void *quad_model;
Thunder02Vertex verts[16];
struct { u32 a[12]; } loc_DC;
struct { u32 a[12]; } loc_AC;
BackgroundQuad quad;
BgSprite sprite;
Vec3 car_pos;
Vec3 curve_start, curve_end;
f32 vec[3];
GXColor rgba;
Vec3 origin;
uintptr_t curve_z,curve_y,curve_x;
effect = node->owner;

car_get_body_mtx(effect->car_index, &loc_DC);
car_get_effect_pos(effect->car_index, &car_pos);
if (effect->is_ufo == 1) curve_start = effect->end;
else curve_start = car_pos;
curve_end = effect->pos;
vec[0] = curve_end.x - curve_start.x;
vec[1] = curve_end.y - curve_start.y;
vec[2] = curve_end.z - curve_start.z;
span_len = length((Vec3 *)vec);
intensity=(effect->intensity *(0.45f*effect->intensity))*
(0.2f+(0.8f*(effect_rand_step() / 32767.0f)));
if(intensity>1.0f) {
colorR=255.0f*effect->color.x;
colorG=255.0f*effect->color.y;
colorB=255.0f*effect->color.z;
} else {
colorR=255.0f*(effect->color.x *intensity);
colorG=255.0f*(effect->color.y *intensity);
colorB=255.0f*(effect->color.z *intensity);
}
rgba.r=__OSf32tou8(colorR); rgba.g=__OSf32tou8(colorG); rgba.b=__OSf32tou8(colorB); rgba.a=255;
bend=-2.0f*effect->intensity;
tan_len=1.0f+effect->intensity;
vec[0]=effect->ctrl_pos.x -curve_start.x;
vec[1]=effect->ctrl_pos.y -curve_start.y;
vec[2]=effect->ctrl_pos.z -curve_start.z;
mathutil_vec_normalize_len(vec);
tan_x=vec[0]*tan_len; tan_y=vec[1]*tan_len; tan_z=vec[2]*tan_len;
vec[0]=tan_x; vec[1]=tan_y; vec[2]=tan_z;
curve_x=(uintptr_t)(((u8 *)effect_car_thunder02_curve_x));
curve_y=(uintptr_t)(((u8 *)effect_car_thunder02_curve_y));
curve_z=(uintptr_t)(((u8 *)effect_car_thunder02_curve_z));
(*(f32 *)((curve_x)+(8))) =curve_start.x; (*(f32 *)((curve_x)+(12))) =tan_x; (*(f32 *)((curve_x)+(16))) =vec[0]; (*(f32 *)((curve_x)+(28))) =curve_end.x;
end_tan_x=effect->dir.x *bend;
(*(f32 *)((curve_y)+(8))) =curve_start.y; (*(f32 *)((curve_y)+(12))) =tan_y;
(*(f32 *)((curve_x)+(32))) =end_tan_x; (*(f32 *)((curve_x)+(36))) =end_tan_x;
(*(f32 *)((curve_y)+(16))) =vec[1]; (*(f32 *)((curve_y)+(28))) =curve_end.y;
end_tan_y=effect->dir.y *bend;
(*(f32 *)((curve_z)+(8))) =curve_start.z; (*(f32 *)((curve_z)+(12))) =tan_z;
(*(f32 *)((curve_y)+(32))) =end_tan_y; (*(f32 *)((curve_y)+(36))) =end_tan_y;
(*(f32 *)((curve_z)+(16))) =vec[2]; (*(f32 *)((curve_z)+(28))) =curve_end.z;
end_tan_z=effect->dir.z *bend;
(*(f32 *)((curve_z)+(32))) =end_tan_z; (*(f32 *)((curve_z)+(36))) =end_tan_z;
attached_jitter=0.1*span_len;
verts[0].pos=curve_start;
verts[0].color=rgba;
vout=&verts[1];
for(i=14; i>0; i--) {
t=1.0f - ((i+1) / 16.0f);
curve_pos_x=bg_curve_eval(t, 2, effect_car_thunder02_curve_x);
curve_pos_y=bg_curve_eval(t, 2, effect_car_thunder02_curve_y);
curve_pos_z=bg_curve_eval(t, 2, effect_car_thunder02_curve_z);
if(effect->is_ufo == 1) jitter=attached_jitter;
else jitter=0.25f;
rand_x = effect_rand_step() / 32767.0f - 0.5f;
rand_y = effect_rand_step() / 32767.0f - 0.5f;
rand_z = effect_rand_step() / 32767.0f - 0.5f;
vout->pos.x=curve_pos_x+(jitter*rand_x);
vout->pos.y=curve_pos_y+(jitter*rand_y);
vout->pos.z=curve_pos_z+(jitter*rand_z);
vout->color=rgba; vout++;
}
vout->pos=curve_end; vout->color=rgba;
if((s32)((effect->timer <<1)+3)>effect->max_line_width) avline_set_line_width(effect->max_line_width);
else avline_set_line_width(((effect->timer <<1)+3));
avline_set_blend(1,1,1,0);
mathutil_mtxA_from_mtxB();
avline_draw_strip_vtx(16,verts);
seed=effect_rand_seed;
seed*=0x41C64E6D;
seed+=12345;
random=((seed>>16)&0x7FFF)/32767.0f;
model=(ThunderModel *)EFFECT_MODEL(EFFECT_MODEL_20);
base=0.25f*effect->intensity;
effect_rand_seed =seed;
radius=1.0f+base;
gain=0.125f+(0.5f*base);
brightness=255.0f*(gain*(1.0f+random));
gx_cache_set_num_chans(0); gx_cache_set_cull_mode(0);
gx_cache_set_tex_coord_gen2(0,1,4,60,0,125);
gx_cache_set_tev_order(0,0,0,255); gx_cache_set_tev_swap_mode(0,0,0);
gx_cache_set_tev_kcolor_sel(0,12); gx_cache_set_tev_kalpha_sel(0,28); gx_cache_set_tev_direct(0);
gx_cache_set_tev_color_in(0,15,15,15,14); gx_cache_set_tev_color_op(0,0,0,0,1,0);
gx_cache_set_tev_alpha_in(0,7,6,4,7); gx_cache_set_tev_alpha_op(0,0,0,0,1,0);
gx_cache_set_num_tev_stages(1); gx_cache_set_num_tex_gens(1); gx_cache_set_z_mode(1,3,0);
gxutil_set_fog_enable(0); gx_cache_set_blend_mode(1,4,1,0); gx_cache_load_tex_obj(model->tex,0);
memset(&sprite,0,sizeof(sprite));
colorR=brightness*effect->color.x; colorG=brightness*effect->color.y; colorB=brightness*effect->color.z;
sprite.color.r=__OSf32tou8(colorR); sprite.color.g=__OSf32tou8(colorG); sprite.color.b=__OSf32tou8(colorB); sprite.color.a=255;
mathutil_mtxA_from_mtxB_translate((CamEntry *)&curve_end); mathutil_mtxA_set_3x3_identity();
if(test_sphere_in_frustum(&model->pos,radius)!=0) {
psvec_set(vec,mathutilData->mtxA[2][3],mathutilData->mtxA[1][3],mathutilData->mtxA[0][3]);
end_dist=length((Vec3 *)vec);
if(end_dist>0.1f+radius) {
mathutil_mtxA_to_mtx(&loc_AC); mathutil_mtxA_from_scale_uniform((end_dist-radius)/end_dist); mathutil_mtxA_mult_right(&loc_AC);
}
sprite.pos=model->pos;
sprite.size =0.7071067690849304f*radius; sprite.rotZ =0;
bg_draw_sprite(&sprite);
}
mathutil_mtxA_from_mtxB_translate((CamEntry *)&curve_start); mathutil_mtxA_set_3x3_identity();
if(test_sphere_in_frustum(&model->pos,radius)!=0) {
psvec_set(vec,mathutilData->mtxA[2][3],mathutilData->mtxA[1][3],mathutilData->mtxA[0][3]);
start_dist=length((Vec3 *)vec);
if(start_dist>0.1f+radius) {
mathutil_mtxA_to_mtx(&loc_AC); mathutil_mtxA_from_scale_uniform((start_dist-radius)/start_dist); mathutil_mtxA_mult_right(&loc_AC);
}
sprite.pos=model->pos;
sprite.size =0.7071067690849304f*radius; sprite.rotZ =0;
bg_draw_sprite(&sprite);
}
if(effect->is_ufo == 1) {
quad_model=EFFECT_MODEL(EFFECT_MODEL_36) ;
mathutil_mtxA_from_mtxB_translate((CamEntry *)&car_pos);
mathutil_mtxA_set_3x3_rotate_y(effect->rot_y); mathutil_mtxA_rotate_x(effect->rot_x);
memset(&quad,0,sizeof(quad)); mathutil_mtxA_to_mtx(quad.mtx);
size=2.5f*effect->scale;
half_size=0.7071067690849304f*size;
quad.half_size =half_size;
effect_rand_seed =effect_rand_seed *0x41C64E6D+12345;
quad.color.bytes[0]=(255.0f*effect->color.x);
quad.color.bytes[1]=(255.0f*effect->color.y);
quad.color.bytes[2]=(255.0f*effect->color.z);
quad.color.bytes[3]=255; quad.cull_radius =half_size;
ptclput_add_quad(&quad,quad_model);
}
}
#undef GAME_MAIN_REL_CAMERA_TYPES_H
/* fzgx:end effect_draw_car_thunder02_node */

/* fzgx:begin effect_exit_car_thunder02 */
// effect_exit_car_thunder02: empty in retail (single blr).

void effect_exit_car_thunder02(void) {
}
/* fzgx:end effect_exit_car_thunder02 */

/* fzgx:begin effect_init_car_thunder03 */
void effect_init_car_thunder03(EffectObject *effect) {
    if ((s32)effect->timer == 0) {
        effect_rand_seed = effect_rand_seed * 0x41C64E6D + 12345;
        effect->timer = (s32)(60.0f * (0.3f + (0.25f * (((effect_rand_seed >> 16) & 0x7FFF) / 32767.0f))));
    }
}
/* fzgx:end effect_init_car_thunder03 */

/* fzgx:begin effect_update_car_thunder03 */

void effect_update_car_thunder03(EffectObject *effect) {
    f32 mtx[12];
    Vec3 pos;
    Vec3 tail;
    Vec3 eye;
    Thunder03CarBody *owner;
    f32 t;

    if (((car_get_surface_flags(effect->car_index) >> 27) & 1) && ((effect->flags >> 18) & 1)) {
        effect->timer++;
    } else {
        effect->rot_vel.x *= 0.98f;
        effect->rot_vel.y *= 0.98f;
        effect->flags &= ~0x40000;
    }

    owner = car_get_body(effect->car_index);
    car_get_pos(effect->car_index, &pos);
    car_get_body_mtx(effect->car_index, mtx);
    mathutil_mtxA_set_3x3(mtx);
    {
        {
        f32 z, y, x;
        x = pos.x;
        y = pos.y;
        z = pos.z;
        mtx_set_translate((void *)LC_BASE, x, y, z);
    }
    }

    if ((s8)owner->camera_slot != -1 && (s32)camera_is_view_driving(owner->camera_slot) != 0 &&
        camera_get_view_preset_id(owner->camera_slot) == 0) {
        Vec3 offset = {0.0f, 0.0f, 0.0f};

        offset.z = -3.0f;
        eye = offset;
        mathutil_mtxA_tf_point(&eye, &eye);
        {
            {
        f32 z, y, x;
        x = eye.x;
        y = eye.y;
        z = eye.z;
        mtx_set_translate((void *)LC_BASE, x, y, z);
    }
        }
    }

    effect->rot.x += effect->rot_vel.x;
    effect->rot.y += effect->rot_vel.y;
    mathutil_mtxA_rotate_y(effect->rot.y);
    mathutil_mtxA_rotate_x(effect->rot.x);
    {
        Vec3 offset = {0.0f, 0.0f, 0.0f};

        offset.z = 0.5 * -effect->scale;
        tail = offset;
        mathutil_mtxA_tf_point(&tail, &effect->pos);
    }

    effect->intensity = 0.5f * effect->timer;
    {
        u32 seed = effect_rand_seed * 0x41C64E6D + 0x3039;

        effect_rand_seed = seed;
        t = 0.8f + (0.2f * (((seed >> 16) & 0x7FFF) / 32767.0f));
    }
    effect->color.x = (255.0f * (0.5f * (1.0f + t))) / 255.0f;
    effect->color.y = (85.0f * t) / 255.0f;
    effect->color.z = 0.0f;
    if (current_background.index == 6) {
        effect->color.x *= 0.2f;
        effect->color.y *= 0.2f;
        effect->color.z *= 0.2f;
    }
    if (effect->timer < 20) {
        f32 fade;
        effect->color.x *= (fade = 1.0f - (1.0f + (-0.05f * effect->timer)));
        effect->color.y *= fade;
        effect->color.z *= fade;
    }
}
#undef GAME_MAIN_REL_CAR_TEST_TYPES_H
/* fzgx:end effect_update_car_thunder03 */

/* fzgx:begin effect_draw_car_thunder03 */
void effect_draw_car_thunder03(EffectObject *effect) {
    Vec3 car_pos;
    Vec3 pos;
    BackgroundQuad data;
    u8 mtx[0x30];
    BgSprite light;
    Vec3 view_pos;
    ThunderModel *glow;
    void *model;
    s32 lod;
    EffectCarBody *player;
    f32 red;
    f32 green;
    f32 blue;
    f32 radius;
    f32 brightness;
    f32 size;
    f32 color_scale;
    f32 base;
    f32 half;
    f32 dist;

    car_get_effect_pos(effect->car_index, &car_pos);
    lod = ((EffectCarLod *)car_get_data(effect->car_index))->lod;
    player = car_get_body(effect->car_index);
    if (lod >= 3 && (s8)player->camera_slot == -1) {
        return;
    }

    pos = effect->pos;
    model = EFFECT_MODEL(EFFECT_MODEL_36);
    mathutil_mtxA_from_mtxB_translate(&car_pos);
    mathutil_mtxA_set_3x3_rotate_y(effect->rot.y);
    mathutil_mtxA_rotate_x(effect->rot.x);
    memset(&data, 0, sizeof(data));
    mathutil_mtxA_to_mtx(data.mtx);
    size = 0.70710677f * effect->scale;
    data.half_size = size;
    color_scale = 255.0f;
    data.color.bytes[0] = (color_scale * effect->color.x);
    data.color.bytes[1] = (color_scale * effect->color.y);
    data.color.bytes[2] = (color_scale * effect->color.z);
    data.color.bytes[3] = 0xff;
    data.cull_radius = size;
    ptclput_add_quad(&data, model);

    glow = EFFECT_MODEL(EFFECT_MODEL_20);
    base = 0.1f * effect->intensity;
    radius = 1.0f + base;
    half = 0.5f * base;
    brightness = 255.0f * ((0.125f + half) * (1.0f + (((effect_rand_seed = effect_rand_seed * 0x41c64e6d + 0x3039) >> 16) & 0x7fff) / 32767.0f));

    gx_cache_set_num_chans(0);
    gx_cache_set_cull_mode(0);
    gx_cache_set_tex_coord_gen2(0, 1, 4, 60, 0, 125);
    gx_cache_set_tev_order(0, 0, 0, 255);
    gx_cache_set_tev_swap_mode(0, 0, 0);
    gx_cache_set_tev_kcolor_sel(0, 12);
    gx_cache_set_tev_kalpha_sel(0, 28);
    gx_cache_set_tev_direct(0);
    gx_cache_set_tev_color_in(0, 15, 15, 15, 14);
    gx_cache_set_tev_color_op(0, 0, 0, 0, 1, 0);
    gx_cache_set_tev_alpha_in(0, 7, 6, 4, 7);
    gx_cache_set_tev_alpha_op(0, 0, 0, 0, 1, 0);
    gx_cache_set_num_tev_stages(1);
    gx_cache_set_num_tex_gens(1);
    gx_cache_set_z_mode(1, 3, 0);
    gxutil_set_fog_enable(0);
    gx_cache_set_blend_mode(1, 4, 1, 0);
    gx_cache_load_tex_obj(glow->tex, 0);

    memset(&light, 0, sizeof(light));
    red = brightness * effect->color.x;
    green = brightness * effect->color.y;
    blue = brightness * effect->color.z;
    light.color.r = __OSf32tou8(red);
    light.color.g = __OSf32tou8(green);
    light.color.b = __OSf32tou8(blue);
    light.color.a = 0xff;
    mathutil_mtxA_from_mtxB_translate(&pos);
    mathutil_mtxA_set_3x3_identity();
    if (test_sphere_in_frustum(&glow->pos, radius) != 0) {
        /* translation column of the locked-cache matrix */
        psvec_set(&view_pos, mathutilData->mtxA[2][3], mathutilData->mtxA[1][3], mathutilData->mtxA[0][3]);
        dist = mathutil_sqrt(mathutil_sum_of_sq_3(view_pos.x, view_pos.y, view_pos.z));
        if (dist > 0.1f + radius) {
            mathutil_mtxA_to_mtx(mtx);
            mathutil_mtxA_from_scale_uniform((dist - radius) / dist);
            mathutil_mtxA_mult_right(mtx);
        }
        light.pos = glow->pos;
        light.size = 0.70710677f * radius;
        light.rotZ = 0;
        bg_draw_sprite(&light);
    }
}
/* fzgx:end effect_draw_car_thunder03 */

/* fzgx:begin effect_exit_car_thunder03 */
// effect_exit_car_thunder03: empty in retail (single blr).

void effect_exit_car_thunder03(void) {
}
/* fzgx:end effect_exit_car_thunder03 */

/* fzgx:begin effect_init_car_emergency */
// effect_init_car_emergency: empty in retail (single blr).

void effect_init_car_emergency(void) {
}
/* fzgx:end effect_init_car_emergency */

/* fzgx:begin effect_update_car_emergency */
// effect_update_car_emergency: empty in retail (single blr).

void effect_update_car_emergency(void) {
}
/* fzgx:end effect_update_car_emergency */

/* fzgx:begin effect_draw_car_emergency */
void effect_draw_car_emergency(EffectObject *object) {
    u8 result[8];
    void *entry;
    FZeroEvent *event;

    car_get_pos(object->car_index, result);
    mathutil_mtxA_from_mtxB();
    if (test_sphere_in_frustum(&object->pos, object->scale) != 0) {
        entry = ord_tbl_get_entry_for_pos(result);
        event = (FZeroEvent *)ord_tbl_alloc_node(12);
        if (event != 0) {
            event->callback = (void *)effect_draw_car_emergency_node;
            event->owner = object;
            ord_tbl_insert_node(entry, event);
        }
    }
}
/* fzgx:end effect_draw_car_emergency */

/* fzgx:begin effect_draw_car_emergency_node */
void effect_draw_car_emergency_node(EmergencyDrawNode *object) {
    Vec3 result;
    BackgroundQuad data;
    EffectObject *effect;
    void *model;
    f32 color_scale;
    f32 size;

    effect = object->data;
    car_get_effect_pos(effect->car_index, &result);
    model = effect->model;
    mathutil_mtxA_from_mtxB_translate(&result);
    mathutil_mtxA_set_3x3_identity();
    mathutil_mtxA_rotate_y(effect->rot.y);
    mathutil_mtxA_rotate_x(effect->rot.x);
    memset(&data, 0, sizeof(data));
    mathutil_mtxA_to_mtx(data.mtx);
    size = 0.70710677f;
    size = size * effect->scale;
    data.half_size = size;
    color_scale = 255.0f;
    data.color.bytes[0] = (color_scale * effect->color.x);
    data.color.bytes[1] = (color_scale * effect->color.y);
    data.color.bytes[2] = (color_scale * effect->color.z);
    data.color.bytes[3] = 0xff;
    data.cull_radius = size;
    ptclput_add_quad(&data, model);
}
/* fzgx:end effect_draw_car_emergency_node */

/* fzgx:begin effect_exit_car_emergency */
// effect_exit_car_emergency: empty in retail (single blr).

void effect_exit_car_emergency(void) {
}
/* fzgx:end effect_exit_car_emergency */

/* fzgx:begin effect_init_bg_thunder01 */
void effect_init_bg_thunder01(EffectObject *p) {
    s32 n;

    effect_bg_thunder01_fade_frames = 30;
    n = effect_bg_thunder01_flicker_frames = 8;
    p->per_type_int = (n * (0.8f + (0.5f * (effect_rand_step() / 32767.0f))));
    p->timer = p->per_type_int + (effect_bg_thunder01_fade_frames * (0.8f + (0.2f * (effect_rand_step() / 32767.0f))));
    p->user_data = alloc_from_heap(__OSCurrHeap, 0xA0, "effect.c", 0x1254);
    p->rot.x = effect_rand_step() % 4;
}

/* fzgx:end effect_init_bg_thunder01 */

/* fzgx:begin effect_exit_bg_thunder01 */
// Frees the buffer in unk_38.

void effect_exit_bg_thunder01(EffectObject *object) {
    if (object->user_data != 0) {
        alloc_free_to_heap(__OSCurrHeap, (object->user_data), "effect.c", 0x1261);
    }
}
/* fzgx:end effect_exit_bg_thunder01 */

/* fzgx:begin effect_update_bg_thunder01 */
void effect_update_bg_thunder01(EffectObject *effect) {
    f32 factor;

    effect->per_type_int--;
    if (effect->per_type_int > 0) {
        factor = 0.98f;
        effect->vel.x *= factor;
        effect->vel.y *= factor;
        effect->vel.z *= factor;
        effect->pos.x += effect->vel.x;
        effect->pos.y += effect->vel.y;
        effect->pos.z += effect->vel.z;
        effect->intensity = 2.0f;
    } else {
        s32 numerator = effect->timer;
        s32 denominator = effect_bg_thunder01_fade_frames;

        effect->intensity = (f32)numerator / denominator;
    }
}
/* fzgx:end effect_update_bg_thunder01 */

/* fzgx:begin effect_draw_bg_thunder01 */
#define GAME_MAIN_REL_CAMERA_TYPES_H

#define GAME_VEC3_H


static inline void effect_bg_thunder01_vec_sub(Vec3 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

/* orient the current matrix along the segment from start to end; returns its length */

static inline f32 effect_bg_thunder01_orient(EffectObject *effect, Vec3 *startArg, Vec3 *endArg)
{
    Vec3 mid;
    Vec3 start;
    Vec3 end;
    s16 roll;
    s16 yaw;
    s16 pitch;
    f32 len;

    end = *endArg;
    start = *startArg;
    mathutil_mtxA_from_mtxB();
    mathutil_mtxA_to_yaw_pitch_roll(&yaw, &pitch, &roll);
    mid.x = 0.5f * (end.x + start.x);
    mid.y = 0.5f * (end.y + start.y);
    mid.z = 0.5f * (end.z + start.z);
    len = mathutil_sqrt(mathutil_vec_distance_sq((Vec3 *)&end, (Vec3 *)&start));
    mathutil_mtxA_from_mtxB_translate(&mid);
    mathutil_mtxA_rotate_y((s16)-yaw);
    mathutil_mtxA_rotate_z((s16)((s32)(4096.0f * effect->roll_factor) - 0x1000));
    return len;
}

typedef struct {
    u8 pad_0[0x8];
    Vec3 center;
    u8 pad_14[0x10];
    void *textureObjects;
} EffectModel;

static inline EffectModel *effect_bg_thunder01_find_model(const char *name)
{
    void **res = background_find_model(name, 1);
    if (res == NULL) {
        debug_text_puts("nodeNULL");
    }
    return (EffectModel *)*res;
}



void effect_draw_bg_thunder01(EffectObject *effect)
{
    Vec3 end;
    Vec3 start;
    Vec3 delta;
    const char *name;
    EffectModel *model;
    f32 scale;
    f32 alpha;

    end = effect->end;
    start = effect->pos;
    end.x = start.x;
    end.z = start.z;
    effect_bg_thunder01_vec_sub(&delta, &start, &end);
    length(&delta);

    if (effect->per_type_int > 0) {
        if (!(effect->per_type_int & 1)) {
            u32 seed = effect_rand_seed * 1103515245 + 12345;
            effect_rand_seed = seed;
            effect->rot.x = (s32)((seed >> 16) & 0x7FFF) % 4;
        }
        switch (effect->rot.x) {
        case 0:
            name = "LIG_EFF_THUNDER_E1";
            break;
        case 1:
            name = "LIG_EFF_THUNDER_E2";
            break;
        case 2:
            name = "LIG_EFF_THUNDER_E3";
            break;
        default:
            name = "LIG_EFF_THUNDER_E4";
            break;
        }
    } else {
        switch (effect->rot.x) {
        case 0:
            name = "LIG_EFF_THUNDER_E1";
            break;
        case 1:
            name = "LIG_EFF_THUNDER_E2";
            break;
        case 2:
            name = "LIG_EFF_THUNDER_E3";
            break;
        default:
            name = "LIG_EFF_THUNDER_E4";
            break;
        }
    }
    model = effect_bg_thunder01_find_model(name);
    gx_cache_load_tex_obj(model->textureObjects, 0);
    scale = effect_bg_thunder01_orient(effect, &start, &end);
    objput_set_z_mode(1, 3, 0);
    scale = 0.01 * (1.86f * (effect->scale * scale));
    mathutil_mtxA_scale_uniform(scale);
    objput_set_cull_radius_scale(scale);
    gxutil_load_pos_nrm_mtxA();
    alpha = 0.5f * effect->intensity;
    if (alpha > 1.0f) {
        objput_set_alpha(1.0f);
    } else {
        objput_set_alpha(alpha);
    }
    objput_draw_model(model);
    objput_set_z_mode(1, 3, 1);

    if (effect->per_type_state != 0) {
        name = "LIG_EFF_THUNDER_C3";
    } else {
        name = "LIG_EFF_THUNDER_C2";
    }
    model = effect_bg_thunder01_find_model(name);
    gx_cache_load_tex_obj(model->textureObjects, 0);
    effect_bg_thunder01_orient(effect, &start, &end);
    objput_set_z_mode(1, 3, 0);
    mathutil_mtxA_scale_uniform(effect->scale);
    objput_set_cull_radius_scale(effect->scale);
    gxutil_load_pos_nrm_mtxA();
    alpha = 0.5f * effect->intensity;
    if (alpha > 1.0f) {
        objput_set_alpha(1.0f);
    } else {
        objput_set_alpha(alpha);
    }
    objput_draw_model(model);
    objput_set_z_mode(1, 3, 1);
}

#undef GAME_MAIN_REL_CAMERA_TYPES_H
#undef GAME_VEC3_H
/* fzgx:end effect_draw_bg_thunder01 */

/* fzgx:begin effect_init_car_leaf */
void effect_init_car_leaf(EffectObject *effect) {
    u32 value;

    if (effect->timer == 0) {
        value = effect_rand_seed * 1103515245 + 12345;
        effect_rand_seed = value;
        effect->timer = (210.0 + 60.0f * (((value >> 16) & 0x7fff) / 32767.0f));
    }

    effect->cleared_halfword = 0;
    if (0.0f == effect->scale) {
        f64 prod;
        value = effect_rand_seed * 1103515245 + 12345;
        effect_rand_seed = value;
        prod = 0.02 * (((value >> 16) & 0x7fff) / 32767.0f);
        effect->scale = (prod + 0.02);
    }

    value = effect_rand_seed * 1103515245 + 12345;
    effect_rand_seed = value;
    effect->rot.x = (value >> 16) & 0x7fff;

    value = effect_rand_seed * 1103515245 + 12345;
    effect_rand_seed = value;
    effect->rot.y = (value >> 16) & 0x7fff;

    value = effect_rand_seed * 1103515245 + 12345;
    effect_rand_seed = value;
    effect->rot.z = (value >> 16) & 0x7fff;
}
/* fzgx:end effect_init_car_leaf */

/* fzgx:begin effect_update_car_leaf */
static inline f64 effect_clampd(f64 x, f64 lo, f64 hi) { return (x < lo) ? lo : ((x > hi) ? hi : x); }

void effect_update_car_leaf(EffectObject *obj) {
    GravityDir *grav = effect_gravity_dir_ptr;
    Vec3 up;
    f64 drag;
    f32 scale;
    f32 len;
    f32 k;

    if (++effect_spark_leaf_count > 200) {
        obj->state = 3;
    }
    if (camera_is_sphere_visible(&obj->pos, 4.0f) == 0) {
        obj->state = 3;
    }

    obj->vel.x = obj->vel.x + (f64)(0.003 * grav->x);
    obj->vel.y = obj->vel.y + (f64)(0.003 * grav->y);
    obj->vel.z = obj->vel.z + (f64)(0.003 * grav->z);

    mathutil_mtxA_from_rotate_y(obj->rot.y);
    mathutil_mtxA_rotate_x(obj->rot.x);
    mathutil_mtxA_rotate_z(obj->rot.z);

    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    mathutil_mtxA_tf_vec(&up, &up);

    len = mathutil_sqrt(effect_len_sq((Vec3 *)&obj->vel));
    drag = effect_clampd((f64)(0.141 * len) - 0.7f, -0.7f, -0.03f);

    scale = (f32)drag * mathutil_vec_dot_prod((Vec3 *)&up, (Vec3 *)&obj->vel);
    obj->vel.x += up.x * scale;
    obj->vel.y += (up.y * scale);
    obj->vel.z += (up.z * scale);

    obj->vel.x *= 0.96f;
    obj->vel.y *= 0.96f;
    obj->vel.z *= 0.96f;

    obj->pos.x += obj->vel.x;
    obj->pos.y += obj->vel.y;
    obj->pos.z += obj->vel.z;

    k = 512.0f / (10.0f * obj->scale);
    obj->rot_vel.x += (s32)(k * (obj->vel.x + obj->vel.y));
    obj->rot_vel.y += (s32)(k * (obj->vel.y + obj->vel.z));
    obj->rot_vel.z += (s32)(k * (obj->vel.z + obj->vel.x));

    obj->rot_vel.x -= obj->rot_vel.x >> 5;
    obj->rot_vel.y -= obj->rot_vel.y >> 5;
    obj->rot_vel.z -= obj->rot_vel.z >> 5;

    obj->rot.x = obj->rot.x + obj->rot_vel.x;
    obj->rot.y = obj->rot.y + obj->rot_vel.y;
    obj->rot.z = obj->rot.z + obj->rot_vel.z;
}
/* fzgx:end effect_update_car_leaf */

/* fzgx:begin effect_draw_car_leaf */
void effect_draw_car_leaf(EffectObject *obj, u32 lab_unused0, u32 lab_unused1, u32 lab_unused2)
{
    f32 v = 1.0f;

    mathutil_mtxA_from_mtxB_translate(&obj->pos);
    mathutil_mtxA_rotate_y(obj->rot.y);
    mathutil_mtxA_rotate_x(obj->rot.x);
    mathutil_mtxA_rotate_z(obj->rot.z);
    if (v < 0.0) {
        return;
    }
    if (v > 1.0) {
        v = 1.0f;
    }
    mathutil_mtxA_scale_uniform((obj->scale));
    objput_set_cull_radius_scale((obj->scale));
    if (obj->timer < 12) {
        v *= 0.0833333358168602f * obj->timer;
    }
    if (v < 1.0) {
        objput_set_alpha(v);
        objput_draw_model_culled(obj->model);
    }
    else {
        objput_draw_model_culled_mtxA(obj->model);
    }
}
/* fzgx:end effect_draw_car_leaf */

/* fzgx:begin effect_exit_car_leaf */
// effect_exit_car_leaf: empty in retail (single blr).

void effect_exit_car_leaf(void) {
}
/* fzgx:end effect_exit_car_leaf */

/* fzgx:begin effect_init_car_hitmark */
void effect_init_car_hitmark(EffectObject *effect) {
    effect->scale = 5.0f;
}
/* fzgx:end effect_init_car_hitmark */

/* fzgx:begin effect_exit_car_hitmark */
// effect_exit_car_hitmark: empty in retail (single blr).

void effect_exit_car_hitmark(void) {
}
/* fzgx:end effect_exit_car_hitmark */

/* fzgx:begin effect_update_car_hitmark */
void effect_update_car_hitmark(EffectObject *this)
{
    Vec3 v;
    f32 tz, ty, tx;

    car_get_pos(this->car_index, &v);
    car_get_body_mtx(this->car_index, av_system_mathutil_data->mtxA);

    tx = v.x;
    ty = v.y;
    tz = v.z;
    mtx_set_translate((void *)LC_BASE, tx, ty, tz);

    mathutil_mtxA_tf_point(&this->per_type_vec_a, &this->pos);

    this->intensity = this->timer * 0.5f;
    if (this->scale > 0.0f) {
        this->scale = ((this->scale) - 0.3);
    }
}
/* fzgx:end effect_update_car_hitmark */

/* fzgx:begin effect_draw_car_hitmark */
void effect_draw_car_hitmark(HitmarkEffect *effect) {
    void *obj;
    f32 r;
    f32 g;
    f32 size;
    f32 scale;
    f32 b;
    f32 intensity;
    GXColor color;
    HitmarkQuad light;

    obj = effect->obj;
    intensity = 0.25f * effect->intensity;
    scale = (0.125f + (0.25f * intensity)) *
            (1.0f + effect_rand15() / 32767.0f);
    size = 0.2 * (effect->size * (0.800000011920929 + (f64)(0.2 * (effect_rand15() / 32767.0f))));
    memset(&light, 0, 0x40);
    r = scale * effect->r;
    g = scale * effect->g;
    b = scale * effect->b;
    light.color.r = __OSf32tou8(r);
    light.color.g = __OSf32tou8(g);
    light.color.b = __OSf32tou8(b);
    light.color.a = 0xff;
    mathutil_mtxA_set_3x3(av_system_mathutil_data->mtxB);
    {
        f32 z;
        f32 y;
        f32 x;
        x = effect->x;
        y = effect->y;
        z = effect->z;
        mtx_set_translate((void *)LC_BASE, x, y, z);
    }
    mathutil_mtxA_scale_uniform(size);
    objput_set_cull_radius_scale(size);
    objput_set_z_mode(1, 3, 0);
    objput_set_mul_color(r, g, b, 1.0f);
    gxutil_load_pos_nrm_mtxA();
    objput_draw_model_immediate(obj);
    objput_set_mul_color(1.0f, 1.0f, 1.0f, 1.0f);
    objput_set_z_mode(1, 3, 1);
}
/* fzgx:end effect_draw_car_hitmark */

/* fzgx:begin effect_init_car_hitmark2 */
// effect_init_car_hitmark2: empty in retail (single blr).

void effect_init_car_hitmark2(void) {
}
/* fzgx:end effect_init_car_hitmark2 */

/* fzgx:begin effect_exit_car_hitmark2 */
// effect_exit_car_hitmark2: empty in retail (single blr).

void effect_exit_car_hitmark2(void) {
}
/* fzgx:end effect_exit_car_hitmark2 */

/* fzgx:begin effect_update_car_hitmark2 */
void effect_update_car_hitmark2(EffectObject *obj)
{
    f32 t;
    f64 d;
    f32 k = 0.96f;

    obj->vel.x = obj->vel.x * k;
    obj->vel.y = obj->vel.y * k;
    obj->vel.z = obj->vel.z * k;
    obj->pos.x = obj->pos.x + obj->vel.x;
    obj->pos.y = obj->pos.y + obj->vel.y;
    obj->pos.z = obj->pos.z + obj->vel.z;
    /* held in a double so the product and sum stay separate (fmul; fadd; frsp) */
    d = 0.1 * (obj->scale_target - obj->scale);
    obj->scale = obj->scale + d;

    if (obj->timer < 20) {
        t = 1.0f + (-0.05f * obj->timer);
        /* the common factor is CSE'd by the compiler; a named local would
           coalesce it with the chain and move the color load's */
        obj->color.x = obj->color.x * (1.0f - t);
        obj->color.y = obj->color.y * (1.0f - t);
        obj->color.z = obj->color.z * (1.0f - t);
    }
}
/* fzgx:end effect_update_car_hitmark2 */

/* fzgx:begin effect_draw_car_hitmark2 */
void effect_draw_car_hitmark2(EffectObject *self) {
    BackgroundQuad data;
    HitmarkMtx mtx;
    Vec3 vector;
    void *model = self->model;
    f32 radius = self->scale;
    f32 distance;
    f32 scale;

    mathutil_mtxA_from_mtxB_translate(&self->pos);
    mathutil_mtxA_set_3x3_identity();
    mathutil_mtxA_rotate_z(self->rot.z);

    psvec_set(&vector, mathutilData->mtxA[2][3], mathutilData->mtxA[1][3], mathutilData->mtxA[0][3]);
    distance = mathutil_sqrt(mathutil_sum_of_sq_3(vector.x, vector.y, vector.z));
    if (distance > 0.1f + radius) {
        mathutil_mtxA_to_mtx(&mtx);
        mathutil_mtxA_from_scale_uniform((distance - radius) / distance);
        mathutil_mtxA_mult_right(&mtx);
    }

    memset(&data, 0, sizeof(data));
    mathutil_mtxA_to_mtx(data.mtx);
    scale = 0.70710677f * self->scale;
    data.half_size = scale;
    data.color.bytes[0] = (255.0f * self->color.x);
    data.color.bytes[1] = (255.0f * self->color.y);
    data.color.bytes[2] = (255.0f * self->color.z);
    data.color.bytes[3] = 0xff;
    data.cull_radius = scale;
    ptclput_add_quad(&data, model);
}
/* fzgx:end effect_draw_car_hitmark2 */

/* fzgx:begin effect_init_car_turbo_end */
void effect_init_car_turbo_end(EffectObject *p, u32 unused1, u32 unused2, u32 unused3)
{
	if (p->timer == 0) {
		f32 t = effect_rand15() / 32767.0f;
		f64 d = 12.0 * t;
		p->timer = (12.0 + d);
	}

	p->cleared_halfword = 0;

	if (0.0f == p->scale) {
		f32 t = effect_rand15() / 32767.0f;
		p->scale = (1.0 + t);
	}

	p->rot.x = effect_rand15();
	p->rot.y = effect_rand15();
	p->rot.z = effect_rand15();

	p->user_data = alloc_from_heap(__OSCurrHeap, 0xF0, "effect.c", 0x1573);
}
/* fzgx:end effect_init_car_turbo_end */

/* fzgx:begin effect_update_car_turbo_end */
void effect_update_car_turbo_end(EffectObject *p) {

    GravityDir *grav = effect_gravity_dir_ptr;
    Vec3 up;
    Vec3 *trail;
    f32 s;
    f32 k;

    p->vel.x += (f64)(0.003 * grav->x);
    p->vel.y += (f64)(0.003 * grav->y);
    p->vel.z += (f64)(0.003 * grav->z);

    mathutil_mtxA_from_rotate_y(p->rot.y);
    mathutil_mtxA_rotate_x(p->rot.x);
    mathutil_mtxA_rotate_z(p->rot.z);

    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    mathutil_mtxA_tf_vec(&up, &up);

    /* take away 90% of the velocity along the up axis */
    s = -0.9f * mathutil_vec_dot_prod((Vec3 *)&up, (Vec3 *)&p->vel);
    p->vel.x += up.x * s;
    p->vel.y += (up.y * s);
    p->vel.z += (up.z * s);
    p->vel.x *= 0.95f;
    p->vel.y *= 0.95f;
    p->vel.z *= 0.95f;
    p->pos.x += p->vel.x;
    p->pos.y += p->vel.y;
    p->pos.z += p->vel.z;

    k = 512.0f / p->scale;
    (&p->rot_vel.x)[0] += (s32)(k * (p->vel.x + p->vel.y));
    (&p->rot_vel.x)[1] += (s32)(k * (p->vel.y + p->vel.z));
    (&p->rot_vel.x)[2] += (s32)(k * (p->vel.z + p->vel.x));
    (&p->rot_vel.x)[0] -= (&p->rot_vel.x)[0] >> 5;
    (&p->rot_vel.x)[1] -= (&p->rot_vel.x)[1] >> 5;
    (&p->rot_vel.x)[2] -= (&p->rot_vel.x)[2] >> 5;
    p->rot.x += (&p->rot_vel.x)[0];
    p->rot.y += (&p->rot_vel.x)[1];
    p->rot.z += (&p->rot_vel.x)[2];

    if (p->per_type_int > 20) {
        p->per_type_int = 0;
    }
    trail = p->user_data;
    trail[p->per_type_int].x = p->pos.x;
    trail[p->per_type_int].y = p->pos.y;
    trail[p->per_type_int].z = p->pos.z;
    p->per_type_int++;

    if (p->per_type_short_a < 20) {
        p->per_type_short_a++;
    }
}
/* fzgx:end effect_update_car_turbo_end */

/* fzgx:begin effect_draw_car_turbo_end */
void effect_draw_car_turbo_end(EffectObject *object) {
    f32 value = (1.0f);
    f32 car_pos[3];
    f32 world_pos[3];
    f32 pz, py, px;

    car_get_pos(object->car_index, car_pos);
    car_get_body_mtx(object->car_index, av_system_mathutil_data->mtxA);

    px = car_pos[0];
    py = car_pos[1];
    pz = car_pos[2];

    mtx_set_translate((void *)LC_BASE, px, py, pz);

    mathutil_mtxA_tf_point(&object->pos.x, world_pos);
    mathutil_mtxA_from_mtxB_translate(world_pos);
    mathutil_mtxA_rotate_y(object->rot.y);
    mathutil_mtxA_rotate_x(object->rot.x);
    mathutil_mtxA_rotate_z(object->rot.z);
    mathutil_mtxA_scale_uniform(object->scale);
    objput_set_cull_radius_scale(object->scale);

    if (object->timer < 12) {
        value *= (0.0833333358f) * object->timer;
    }
    if (value < (1.0)) {
        objput_set_alpha(value);
        objput_draw_model_culled(object->model);
    } else {
        objput_draw_model_culled_mtxA(object->model);
    }
}
/* fzgx:end effect_draw_car_turbo_end */

/* fzgx:begin effect_exit_car_turbo_end */
// Frees the trail in unk_38.

void effect_exit_car_turbo_end(EffectObject *object) {
    if (object->user_data != 0) {
        alloc_free_to_heap(__OSCurrHeap, (object->user_data), "effect.c", 0x16c1);
    }
}
/* fzgx:end effect_exit_car_turbo_end */

/* fzgx:begin effect_init_car_jump_ptcl */
void effect_init_car_jump_ptcl(EffectObject *object) {
    f32 t;

    if (object->timer == 0) {
        effect_rand_seed = effect_rand_seed * 0x41c64e6d + 0x3039;
        object->timer = ((60.0f) *
            ((0.100000001f) + ((effect_rand_seed >> 16) & 0x7fff) / (32767.0f)));
    }

    effect_rand_seed = effect_rand_seed * 0x41c64e6d + 0x3039;
    t = (0.0299999993f) * (((effect_rand_seed >> 16) & 0x7fff) / (32767.0f));
    object->per_type_vec_a.x = (0.0700000003f) + t;

    effect_rand_seed = effect_rand_seed * 0x41c64e6d + 0x3039;
    t = (0.100000001f) * (((effect_rand_seed >> 16) & 0x7fff) / (32767.0f));
    object->per_type_vec_a.y = (0.0700000003f) + t;
}
/* fzgx:end effect_init_car_jump_ptcl */

/* fzgx:begin effect_update_car_jump_ptcl */
void effect_update_car_jump_ptcl(EffectObject *p)
{
	f32 s;
	s32 t;

	s = 1.0f - p->per_type_vec_a.x;
	p->vel.y += -0.004f;
	p->vel.x = p->vel.x * s;
	p->vel.y = p->vel.y * s;
	p->vel.z = p->vel.z * s;
	p->pos.x = p->pos.x + p->vel.x;
	p->pos.y = p->pos.y + p->vel.y;
	p->pos.z = p->pos.z + p->vel.z;
	p->per_type_vec_a.x = (0.05f * (p->per_type_vec_a.y - p->per_type_vec_a.x)) + p->per_type_vec_a.x;
	p->scale = (0.2f * (p->scale_target - p->scale)) + p->scale;
	t = p->timer;
	if (t < 15.0) {
		p->color.x = p->color.x * (1.0f - 1.0f / (t + 1));
		p->color.y = p->color.y * (1.0f - 1.0f / (t + 1));
		p->color.z = p->color.z * (1.0f - 1.0f / (t + 1));
	}
}
/* fzgx:end effect_update_car_jump_ptcl */

/* fzgx:begin effect_draw_car_jump_ptcl */
void effect_draw_car_jump_ptcl(EffectObject *obj) {
void *model;
f32 size;
f32 radius;
f32 len;
f32 s;
f32 dx, dz, dy;
f32 ox, oy;
BackgroundQuad param;
Vec3 end;
Vec3 start;
Vec3 mid;
Vec3 dir;
s16 rotX;
s16 rotY;
model = obj->model;
memset(&param, 0, sizeof(param));
radius = obj->scale;
mathutil_mtxA_from_mtx(game_scene_work->prev_view_mtx);
mathutil_mtxA_tf_point(&obj->prev_pos, &start);
mathutil_mtxA_from_mtxB();
if (test_sphere_in_frustum(&obj->pos, obj->scale)) {
mathutil_mtxA_tf_point(&obj->pos, &end);
if (end.z < 0.0f && start.z < 0.0f) {
dx = end.x - start.x;
dy = end.y - start.y;
size = obj->scale;
dir.x = dx;
dir.y = dy;
if (0.0f == dx && 0.0f == dy) {
mathutil_mtxA_translate(&obj->pos);
mathutil_mtxA_set_3x3_identity();
} else {
dir.z = 0.0f;
mathutil_vec_normalize_len(&dir);
s = radius;
s *= 0.6f;
ox = dir.x * s;
oy = dir.y * s;
end.x = end.x + ox;
end.y = end.y + oy;
start.x = start.x - ox;
start.y = start.y - oy;
mid.x = 0.5f * (end.x + start.x);
mid.y = 0.5f * (end.y + start.y);
mid.z = 0.5f * (end.z + start.z);
len = mathutil_sqrt(mathutil_vec_distance_sq(&end, &start));
mathutil_calc_look_at_pitch_yaw(&end, &start, &rotX, &rotY);
mathutil_mtxA_from_translate(&mid);
mathutil_mtxA_rotate_y(rotY);
mathutil_mtxA_rotate_x(rotX);
mathutil_mtxA_scale_xyz(1.0f, 1.0f, len / radius);
mathutil_mtxA_rotate_x(0x4000);
mathutil_mtxA_rigid_inv_tf_origin(&dir);
mathutil_mtxA_rotate_y(mathutil_atan2(dir.x, dir.z));
}
mathutil_mtxA_to_mtx(param.mtx);
param.half_size = 2.0f * size;
param.color.bytes[0] = 255.0f * obj->color.x;
param.color.bytes[1] = 255.0f * obj->color.y;
param.color.bytes[2] = 255.0f * obj->color.z;
param.color.bytes[3] = 0xFF;
ptclput_add_quad(&param, model);
}
}
}

/* fzgx:end effect_draw_car_jump_ptcl */

/* fzgx:begin effect_exit_car_jump_ptcl */
// effect_exit_car_jump_ptcl: empty in retail (single blr).

void effect_exit_car_jump_ptcl(void) {
}
/* fzgx:end effect_exit_car_jump_ptcl */

/* fzgx:begin effect_init_hboard_plane */
int effect_init_hboard_plane_impl();
int effect_exit_hboard_plane_impl();
int effect_update_hboard_plane_impl();
void effect_init_hboard_plane(void *effect) {
    effect_init_hboard_plane_impl(effect);
}
/* fzgx:end effect_init_hboard_plane */

/* fzgx:begin effect_update_hboard_plane */
void effect_update_hboard_plane(void *effect) {
    effect_update_hboard_plane_impl(effect);
}
/* fzgx:end effect_update_hboard_plane */

/* fzgx:begin effect_draw_hboard_plane */
void effect_draw_hboard_plane(void *effect) {
    effect_draw_hboard_plane_impl(effect);
}
/* fzgx:end effect_draw_hboard_plane */

/* fzgx:begin effect_exit_hboard_plane */
void effect_exit_hboard_plane(void *effect) {
    effect_exit_hboard_plane_impl(effect);
}
/* fzgx:end effect_exit_hboard_plane */

/* fzgx:begin effect_init_hboard_plane_impl */
f32 effect_hboard_plane_duration = 3e+01f;

int effect_init_hboard_plane_impl(HboardPlaneEffect *obj) {
    EffectChild *child;
    u32 size;
    u32 random;
    f32 initial;
    f32 value;

    obj->tex = alloc_from_heap(__OSCurrHeap, 0x24, "effect.c", 0x17a6);
    child = (EffectChild *)obj->tex;
    size = GXGetTexBufferSize(0x14, 0xe, 0, 0, 0);
    child->image = alloc_from_heap(__OSCurrHeap, size, "effect.c", 0x17ab);

    initial = 30.0f;
    effect_hboard_plane_duration = initial;
    obj->timer = (s32)initial;
    obj->intensity = 0.3f;

    random = ((0x41c64e6d) * (effect_rand_seed)) + 0x3039;
    effect_rand_seed = random;
    obj->rot_x = ((random >> 16) & 0x7fff);

    random = ((0x41c64e6d) * (effect_rand_seed)) + 0x3039;
    effect_rand_seed = random;
    value = ((random >> 16) & 0x7fff);
    obj->rot_vel_x = (4096.0f * (value / 32767.0f - 0.5f));

    obj->model = EFFECT_MODEL(EFFECT_MODEL_38);
    return 1;
}
/* fzgx:end effect_init_hboard_plane_impl */

/* fzgx:begin effect_exit_hboard_plane_impl */
// Releases the effect resources and clears the active effect references.

int effect_exit_hboard_plane_impl(HboardExitEffect *object) {
    HboardExitTex *node = object->tex;

    if (node != 0) {
        alloc_free_delayed( (u32)(__OSCurrHeap), (node->image), 1, "effect.c", 0x17D5);
        node->image = 0;
        alloc_free_to_heap(__OSCurrHeap, (object->tex), "effect.c", 0x17D8);
        object->tex = 0;
    }

    return 1;
}
/* fzgx:end effect_exit_hboard_plane_impl */

/* fzgx:begin effect_update_hboard_plane_impl */

int effect_update_hboard_plane_impl(HboardPlaneEffectView *self) {
    f32 b[13];
    f32 a[3];
    s32 c;

    c = ++effect_hboard_plane_count;
    if (c > 1) {
        self->state = 3;
    }
    car_get_pos(self->car_index, a);
    car_get_body_mtx(self->car_index, b);
    mathutil_mtxA_set_3x3(b);
    {
        f32 z, y, x;
        x = a[0];
        y = a[1];
        z = a[2];
        mtx_set_translate((void *)LC_BASE, x, y, z);
    }
    self->vel_x *= 0.98f;
    self->vel_y *= 0.98f;
    self->local_pos[0] += self->vel_x;
    self->local_pos[1] += self->vel_y;
    self->local_pos[2] += self->vel_z;
    mathutil_mtxA_tf_point( (Vec3 *)(self->local_pos), (Vec3 *)(self->pos));
    mathutil_mtxA_from_mtx((u8 *)self + 0xb8);
    mathutil_mtxA_normalize_axes();
    mathutil_mtxA_rigid_invert();
    mathutil_mtxA_tf_point( (Vec3 *)(self->pos), (Vec3 *)(self->pos));
    self->rot_vel_x = 0.98f * self->rot_vel_x;
    self->rot_x += self->rot_vel_x;
    self->scale_speed *= 1.06f;
    self->scale += self->scale_speed;
    if (self->timer > 15) {
        self->intensity = self->intensity + (0.1f * (1.0f - self->intensity));
    } else {
        self->intensity = self->intensity * (1.0f - 1.0f / (self->timer + 1));
    }
    return 1;
}

#undef GAME_MAIN_REL_EFFECT_TYPES_H
#undef GAME_MAIN_REL_CAR_TEST_TYPES_H
/* fzgx:end effect_update_hboard_plane_impl */

/* fzgx:begin effect_draw_hboard_plane_impl */
// effect_draw_hboard_plane_impl: empty in retail (single blr).

void effect_draw_hboard_plane_impl(void *effect) {
}
/* fzgx:end effect_draw_hboard_plane_impl */

/* fzgx:begin effect_draw_hboard_plane_distort_tex */
typedef struct HboardDistortTex {
    u8 pad_00[0x20];
    void *image_buffer;
} HboardDistortTex;

typedef struct HboardDistortModel {
    u8 pad_00[0x08];
    u8 bound_center[0x0C];
    f32 bound_radius;
} HboardDistortModel;

typedef struct HboardDistortEffect {
    u8 pad_00[0x28];
    f32 radius;
    u8 pad_2C[0x08];
    HboardDistortModel *model;
    HboardDistortTex *tex;
    u8 pos[0x0C];
    u8 pad_48[0x6C];
    f32 mul_color_level;
    u8 mtx[0x0C];
} HboardDistortEffect;

void effect_draw_hboard_plane_distort_tex(void *effect)
{
    HboardDistortEffect *self = (HboardDistortEffect *)effect;
    s32 w;
    s32 h;
    s32 hw;
    s32 hh;
    HboardDistortTex *tex = self->tex;
    HboardDistortModel *obj;
    f32 col;
    f32 vp[6];

    GXGetViewportv(vp);
    w = ((vp[2] < 40.0f) ? vp[2] : 40.0f);
    h = ((vp[3] < 28.0f) ? vp[3] : 28.0f);
    hw = w >> 1;
    hh = h >> 1;
    GXSetViewport(vp[0], vp[1], w, h, 0.0f, 1.0f);
    gx_cache_set_scissor((s32)vp[0], (s32)vp[1], w, h);
    col = self->mul_color_level;
    obj = self->model;
    mathutil_mtxA_from_mtxB_mult_right(self->mtx);
    mathutil_mtxA_normalize_axes();
    mathutil_mtxA_translate(self->pos);
    mathutil_mtxA_scale_uniform(self->radius / obj->bound_radius);
    mathutil_mtxA_rotate_x(-0x8000);
    if (test_sphere_in_frustum(obj->bound_center, self->radius) != 0) {
        objput_set_z_mode(1, 3, 0);
        objput_set_mul_color(col, col, col, 1.0f);
        gxutil_load_pos_nrm_mtxA();
        objput_draw_model_immediate(obj);
        objput_set_z_mode(1, 3, 1);
        objput_set_mul_color(1.0f, 1.0f, 1.0f, 1.0f);
    }
    gx_cache_set_z_mode(1, 3, 1);
    gx_cache_set_tex_copy_src((s32)vp[0], (s32)vp[1], w, h);
    gx_cache_set_tex_copy_dst(hw, hh, 0, 1);
    GXCopyTex(tex->image_buffer, 1);
    GXInitTexObj((HboardTexObj *)tex, tex->image_buffer, hw, hh, 0, 0, 0, 0);
    GXSetViewport(vp[0], vp[1], vp[2], vp[3], vp[4], vp[5]);
    gx_cache_set_scissor((s32)vp[0], (s32)vp[1], (s32)vp[2], (s32)vp[3]);
}
/* fzgx:end effect_draw_hboard_plane_distort_tex */

/* fzgx:begin effect_draw_hboard_plane_distort_ring */
#include "dolphin/GXVert.h"

typedef struct HboardRingEffect {
    u8 pad_00[0x10];
    s32 timer;
    u8 pad_14[0x24];
    void *tex;
    u8 pos[0x0C];
    u8 pad_48[0x70];
    u8 mtx[0x0C];
} HboardRingEffect;

void effect_draw_hboard_plane_distort_ring(void *effect) {
    HboardRingEffect *self = (HboardRingEffect *)effect;
    s32 inneralpha;
    void * obj;
 f32 radius, middle, outer;
 s32 alpha;
 s32 endalpha;
 s32 i;
 struct { f32 s,c; } sc;
 f32 center,y1,y2;
 obj = self->tex;
 mathutil_mtxA_from_mtxB_mult_right(self->mtx);
 mathutil_mtxA_translate(self->pos);
 effect_setup_hboard_plane_tev(obj);
 radius=5.0*(effect_hboard_plane_duration-(f32)self->timer)/effect_hboard_plane_duration;
 middle=1.5f*radius;
 outer=3.5f*radius;
mathutil_sin((65536.0f*(self->timer%(2*(s32)effect_hboard_plane_duration))/(2*(s32)effect_hboard_plane_duration)));
alpha=(180.0f*mathutil_sin((65536.0f*(self->timer%(2*(s32)effect_hboard_plane_duration))/(2*(s32)effect_hboard_plane_duration))));
endalpha=(0.0f*mathutil_sin((65536.0f*(self->timer%(2*(s32)effect_hboard_plane_duration))/(2*(s32)effect_hboard_plane_duration))));
gxutil_draw_noop();
gxutil_set_vtx_desc_direct(0xa00);
gx_cache_set_z_mode(1,7,0);
GXLoadPosMtxImm(av_system_mathutil_data->mtxA,0);
GXBegin(0x98,0,42);
center=0.0f;
for(i=0;i<=20;i++){
 inneralpha=((u8)center);
 mathutil_sin_cos((i*65536/20),&sc);
GXWGFifo.f32=center+(radius*sc.c);
y1=center+(radius*sc.s);
y2=center+(middle*sc.s);
GXWGFifo.f32=y1;
GXWGFifo.f32=0.0f;
GXColor4u8(0, 0, 0, inneralpha);
GXPosition3f32(center+(middle*sc.c), y2, 0.0f);
GXColor4u8(0, 0, 0, (alpha & 0xFF));
}
GXBegin(0x98,0,42);
center=0.0f;

for(i=0;i<=20;i++){
mathutil_sin_cos((i*65536/20),&sc);
GXWGFifo.f32=center+(middle*sc.c);
y1=center+(middle*sc.s);
y2=center+(outer*sc.s);
GXWGFifo.f32=y1;
GXWGFifo.f32=0.0f;
GXColor4u8(0, 0, 0, (alpha & 0xFF));
GXPosition3f32(center+(outer*sc.c), y2, 0.0f);
GXColor4u8(0, 0, 0, (endalpha & 0xFF));
}
gx_cache_set_num_chans(0);
#if VERSION != VERSION_JPN
gx_cache_set_num_ind_stages(0);gx_cache_set_tev_direct(0);
#endif
}
/* fzgx:end effect_draw_hboard_plane_distort_ring */

/* fzgx:begin effect_setup_hboard_plane_tev */
void effect_setup_hboard_plane_tev(void *distort_tex) {
    s32 w;
    s32 h;
    void *buf;
    f32 half;
    f32 zero;
    u32 mtx[12];
    HboardScreenTexObj screen_tex;
    f32 viewport[6];
    f32 proj[7];
    f32 ind_mtx[6];

    buf = boot_picture_image_ptr;
    GXGetViewportv(viewport);
    w = (s32)((2)[viewport]) >> 1;
    h = (s32)((3)[viewport]) >> 1;
    gx_cache_set_tex_copy_src((s32)((0)[viewport]), (s32)((1)[viewport]), (s32)((2)[viewport]), (s32)((3)[viewport]));
    gx_cache_set_tex_copy_dst(w, h, 4, 1);
    GXCopyTex(buf, 0);
    GXInitTexObj(&screen_tex, buf, w, h, 4, 0, 0, 0);
#if VERSION == VERSION_JPN
    gx_cache_set_num_chans(0);
#endif
    gx_cache_set_cull_mode(0);
    GXGetProjectionv(proj);
    mathutil_mtxA_push();
    mathutil_mtxA_push();
    mathutil_mtxA_from_identity();
    {
        f32 hh = -0.5f;
        f32 t = hh * ((1)[proj]);
        hh = 0.5f;
        av_system_mathutil_data->mtxA[0][0] = t;
        av_system_mathutil_data->mtxA[0][2] = hh + (hh * ((2)[proj]));
        av_system_mathutil_data->mtxA[1][1] = hh * ((3)[proj]);
        av_system_mathutil_data->mtxA[1][2] = hh + (hh * ((4)[proj]));
    }
    mathutil_mtxA_to_mtx(mtx);
    mathutil_mtxA_pop();
    mathutil_mtxA_mult_left(mtx);
    GXLoadTexMtxImm(av_system_mathutil_data->mtxA, 30, 0);
    mathutil_mtxA_pop();
    zero = 0.0f;
    half = 0.5f;
    ind_mtx[0] = zero;
    ind_mtx[1] = half;
    ind_mtx[2] = zero;
    ind_mtx[3] = half;
    ind_mtx[4] = zero;
    ind_mtx[5] = zero;
    gx_cache_set_ind_tex_mtx(1, ind_mtx, 0);
    gx_cache_set_num_chans(1);
#if VERSION == VERSION_JPN
    gx_cache_set_chan_ctrl(2, 0, 1, 1, 0, 0, 2);
#else
    gx_cache_set_chan_ctrl(0, 0, 0, 0, 0, 0, 2);
    gx_cache_set_chan_ctrl(2, 0, 0, 1, 0, 0, 2);
#endif
    gx_cache_load_tex_obj(&screen_tex, 0);
    gx_cache_load_tex_obj(distort_tex, 1);
    gx_cache_set_tex_coord_gen2(0, 0, 0, 30, 0, 125);
    gx_cache_set_tev_order(0, 0, 0, 4);
    gx_cache_set_tev_swap_mode(0, 0, 0);
    gx_cache_set_tev_color_in(0, 15, 15, 15, 8);
    gx_cache_set_tev_color_op(0, 0, 0, 0, 1, 0);
    gx_cache_set_tev_alpha_in(0, 7, 7, 7, 5);
    gx_cache_set_tev_alpha_op(0, 0, 0, 0, 1, 0);
    gx_cache_set_z_mode(1, 7, 0);
    gxutil_set_fog_enable(0);
    gx_cache_set_blend_mode(1, 4, 1, 0);
    gx_cache_set_tex_coord_gen2(1, 0, 0, 30, 0, 125);
    gx_cache_set_ind_tex_order(0, 1, 1);
    gx_cache_set_tev_indirect(0, 0, 0, 0, 1, 0, 0, 0, 0, 0);
    gx_cache_set_num_tev_stages(1);
    gx_cache_set_num_tex_gens(2);
    gx_cache_set_num_ind_stages(1);
}
/* fzgx:end effect_setup_hboard_plane_tev */

/* fzgx:begin effect_init_car_water */
/* Unknown retail object: .rodata 2C28, no retail code reads it. */
#if VERSION != VERSION_JPN
const u32 effect_unused_all_ones_pair[2] = {0xFFFFFFFF, 0xFFFFFFFF};
#endif

void effect_init_car_water(EffectObject *obj) {
    u32 random;

    if (obj->timer == 0) {
        u32 timer_rand;
        f32 ratio;

        random = effect_rand_seed * 0x41C64E6D + 0x3039;
        effect_rand_seed = random;
        timer_rand = (random >> 16) & 0x7FFF;
        ratio = timer_rand / 32767.0f;
        obj->timer = (30.0 + 60.0f * ratio);
    }

    obj->cleared_halfword = 0;
    if (0.0f == obj->scale) {
        u16 scale_rand_a;
        u16 scale_rand_b;
        f32 qa;
        f32 qb;
        f64 da;
        f64 db;

        scale_rand_a = (effect_rand_seed = effect_rand_seed * 0x41C64E6D + 0x3039) >> 16 & 0x7FFF;
        qa = scale_rand_a / 32767.0f;

        scale_rand_b = (effect_rand_seed = effect_rand_seed * 0x41C64E6D + 0x3039) >> 16 & 0x7FFF;
        qb = scale_rand_b / 32767.0f;

        da = 0.02 * qa;
        db = 0.5 * qb;
        obj->scale = ((5.0f * (f32)(0.02 + da)) * (0.5 + db));
    }

    random = effect_rand_seed * 0x41C64E6D + 0x3039;
    effect_rand_seed = random;
    obj->rot.x = (random >> 16) & 0x7FFF;
    random = effect_rand_seed * 0x41C64E6D + 0x3039;
    effect_rand_seed = random;
    obj->rot.y = (random >> 16) & 0x7FFF;
    random = effect_rand_seed * 0x41C64E6D + 0x3039;
    effect_rand_seed = random;
    obj->rot.z = (random >> 16) & 0x7FFF;
}
/* fzgx:end effect_init_car_water */

/* fzgx:begin effect_update_car_water */
void effect_update_car_water(EffectObject *p) {
 GravityDir *grav = effect_gravity_dir_ptr;
 f32 factor;
 if ((s32)++effect_car_water_count > 50) p->state = 3;
 if (camera_is_sphere_visible(&p->pos.x, (1.0f)) == 0) p->state = 3;
 {
 p->vel.x += (f64)(0.03 * grav->x);
 p->vel.y += (f64)(0.03 * grav->y);
 p->vel.z += (f64)(0.03 * grav->z);
 p->vel.x *= 0.94f;
 p->vel.y *= 0.94f;
 p->vel.z *= 0.94f;
 p->pos.x += p->vel.x;
 p->pos.y += p->vel.y;
 p->pos.z += p->vel.z;
 factor = 512.0f / (10.0f * p->scale);
 p->rot_vel.x += (s32)(factor * (p->vel.x + p->vel.y));
 p->rot_vel.y += (s32)(factor * (p->vel.y + p->vel.z));
 p->rot_vel.z += (s32)(factor * (p->vel.z + p->vel.x));
 p->rot_vel.x -= p->rot_vel.x >> 5;
 p->rot_vel.y -= p->rot_vel.y >> 5;
 p->rot_vel.z -= p->rot_vel.z >> 5;
 p->rot.x += p->rot_vel.x;
 p->rot.y += p->rot_vel.y;
 p->rot.z += p->rot_vel.z;
 }
}
/* fzgx:end effect_update_car_water */

/* fzgx:begin effect_draw_car_water */
/* Distance from pos to the nearest camera. */
static inline f32 nearest_camera(Vec3 *pos) {
    Vec3 cam;
    u32 count;
    u32 i;
    f32 dist;

    count = camera_get_view_count();
    camera_get_view_pos(0, &cam);
    dist = mathutil_sqrt(mathutil_vec_distance_sq(pos, &cam));
    for (i = 1; i < count; i++) {
        camera_get_view_pos(i, &cam);
        dist = dist < mathutil_sqrt(mathutil_vec_distance_sq(pos, &cam)) ? dist : mathutil_sqrt(mathutil_vec_distance_sq(pos, &cam));
    }
    return dist;
}

void effect_draw_car_water(EffectObject *e) {
    BackgroundQuad pkt;
    Vec3 tpos;
    f32 alpha;
    f32 dist;

    alpha = 1.0f;
    mathutil_mtxA_from_mtxB();
    mathutil_mtxA_tf_point(&e->pos, &tpos);
    mathutil_mtxA_from_translate(&tpos);
    mathutil_mtxA_rotate_y(e->rot.y);
    mathutil_mtxA_rotate_x(e->rot.x);
    mathutil_mtxA_rotate_z(e->rot.z);

    dist = nearest_camera(&e->pos);

    if (dist <= 5.0) {
        return;
    }
    if (dist < 20.0f) {
        dist = dist / 20.0f;
    } else {
        dist = 1.0f;
    }
    memset(&pkt, 0, sizeof(pkt));
    mathutil_mtxA_to_mtx(pkt.mtx);
    pkt.half_size = 0.70710677f * e->scale;
    if (e->timer < 12) {
        alpha *= 0.083333336f * e->timer;
    }
    pkt.color.bytes[0] = (dist * (255.0f * e->color.x * alpha));
    pkt.color.bytes[1] = (dist * (255.0f * e->color.y * alpha));
    pkt.color.bytes[2] = (dist * (255.0f * e->color.z * alpha));
    pkt.color.bytes[3] = 255.0f * dist;
    pkt.cull_radius = pkt.half_size;
    ptclput_add_quad(&pkt, e->model);
}
#undef MIN
/* fzgx:end effect_draw_car_water */

/* fzgx:begin effect_exit_car_water */
// effect_exit_car_water: empty in retail (single blr).

void effect_exit_car_water(void) {
}
/* fzgx:end effect_exit_car_water */

/* fzgx:begin effect_init_car_water_smoke */
void effect_init_car_water_smoke(EffectObject *obj) {
    obj->per_type_short_b = 0;
}
/* fzgx:end effect_init_car_water_smoke */

/* fzgx:begin effect_update_car_water_smoke */
void effect_update_car_water_smoke(EffectObject *p) {
    f32 t;
    s32 n;
    p->state = 2;
    effect_smoke_count = effect_smoke_count + 1;
    if (effect_smoke_count > 150) {
        p->state = 3;
    }
    if (camera_is_sphere_visible(&p->pos.x, p->scale) == 0) {
        p->state = 3;
    }
    t = 1.0f - p->drag;
    p->vel.x *= t;
    p->vel.y *= t;
    p->vel.z *= t;
    p->vel.y += -0.08f;
    p->vel.x += 0.001f;
    p->pos.x += p->vel.x;
    p->pos.y += p->vel.y;
    p->pos.z += p->vel.z;
    p->drag = p->drag + (0.05f * (p->drag_target - p->drag));
    p->scale = p->scale + (0.01f * (p->scale_target - p->scale));
    p->per_type_short_b += p->per_type_short_a;
    n = p->timer;
    p->color.x = p->color.x * (1.0f - 1.0f / (n + 1));
    p->color.y = p->color.y * (1.0f - 1.0f / (n + 1));
    p->color.z = p->color.z * (1.0f - 1.0f / (n + 1));
}
/* fzgx:end effect_update_car_water_smoke */

/* fzgx:begin effect_draw_car_water_smoke */
void effect_draw_car_water_smoke(EffectObject *obj) {
    struct WaterSmokeViewPos { s32 a, b, c; } value;
    BackgroundQuad data;
    void *model;
    s32 red;
    s32 green;
    s32 blue;
    f32 color_scale;
    f32 size;

    model = obj->model;
    mathutil_mtxA_from_mtxB();
    mathutil_mtxA_tf_point(&obj->pos.x, &value);
    mathutil_mtxA_from_translate(&value);
    mathutil_mtxA_rotate_z(obj->per_type_short_b);
    memset(&data, 0, sizeof(data));
    mathutil_mtxA_to_mtx(data.mtx);

    size = 0.70710677f;
    size = size * obj->scale;
    data.half_size = size;
    color_scale = 255.0f;
    red = color_scale * obj->color.x;
    data.color.bytes[0] = red;
    green = color_scale * obj->color.y;
    data.color.bytes[1] = green;
    blue = color_scale * obj->color.z;
    data.color.bytes[3] = 0xff;
    data.cull_radius = size;
    data.color.bytes[2] = blue;

    ptclput_add_quad(&data, model);
}
/* fzgx:end effect_draw_car_water_smoke */

/* fzgx:begin effect_exit_car_water_smoke */
// effect_exit_car_water_smoke: empty in retail (single blr).

void effect_exit_car_water_smoke(void) {
}
/* fzgx:end effect_exit_car_water_smoke */

/* fzgx:begin effect_init_car_spin_atk */
void effect_init_car_spin_atk(EffectObject *obj) {
    Vec3 b[4];
    Vec3 a;
    Vec3 d;

    if (obj->timer == 0) {
        u32 r;
        r = effect_rand_seed * 0x41C64E6D + 0x3039;
        effect_rand_seed = r;
        obj->timer = (60.0f * (0.2f + ((0.2f * (((r >> 16) & 0x7FFF) / 32767.0f)))));
    }
    car_get_pos(obj->car_index, &a);
    car_get_model_mtx(obj->car_index, &b);
    mathutil_mtxA_set_3x3(&b);
    {
        f32 z, y, x;
        x = a.x;
        y = a.y;
        z = a.z;
        mtx_set_translate((void *)LC_BASE, x, y, z);
    }
    {
    Vec3 c = {0.0f, 0.0f, 0.0f};
    c.x = obj->per_type_vec_a.x;
    c.y = obj->per_type_vec_a.y;
    c.z = obj->per_type_vec_a.z;
    d = c;
    }
    mathutil_mtxA_tf_point(&d, &obj->pos);
    obj->prev_pos = obj->pos;
}
/* fzgx:end effect_init_car_spin_atk */

/* fzgx:begin effect_exit_car_spin_atk */
// effect_exit_car_spin_atk: empty in retail (single blr).

void effect_exit_car_spin_atk(void) {
}
/* fzgx:end effect_exit_car_spin_atk */

/* fzgx:begin effect_reset_car_spin_atk_trail */
void effect_reset_car_spin_atk_trail(SpinAtkEffect *effect) {
    Vec3 *dst;
    u32 i;

    effect->segment_count = 0;
    effect->trail_head0 = 0;
    effect->trail_head1 = 0;
    effect->trail_head2 = 0;
    effect->trail_head3 = 0;

    effect->prev_pos = effect->pos;
    dst = effect->trail;

    for (i = 0; i < camera_get_view_count() * 8; i++) {
        *dst++ = effect->pos;
    }
}
/* fzgx:end effect_reset_car_spin_atk_trail */

/* fzgx:begin effect_update_car_spin_atk */

/* Translation column of the current matrix in the locked cache. */

void effect_update_car_spin_atk(EffectObject *e) {
    Vec3 pos;
    Vec3 offset;
    Vec3 local_offset;
    u32 flags;
    f32 rnd;
    f32 scale;

    flags = car_get_flags(e->car_index);
    /* MWCC intrinsic __rlwnm: no C form emits retail's rlwnm (measured; owner 2026-12-04). */
    if (((flags & 0x8) || (flags & 0x20000)) && PPC_RLWNM(e->flags, 19, 31, 31)) {
        e->timer++;
    } else {
        e->rot_vel.x *= 0.98f;
        e->rot_vel.y *= 0.98f;
        e->flags &= ~0x2000;
    }

    car_get_pos(e->car_index, &pos);
{
    f32 mtx[3][4];
    car_get_model_mtx(e->car_index, mtx);
    mathutil_mtxA_set_3x3(mtx);
}
    {
        f32 z, y, x;
        x = pos.x;
        y = pos.y;
        z = pos.z;
        mtx_set_translate((void *)LC_BASE, x, y, z);
    }
    e->rot.y += e->rot_vel.y;
    e->rot.x += e->rot_vel.x;
    mathutil_mtxA_rotate_y(e->rot.y);
    mathutil_mtxA_rotate_x(e->rot.x);
    {
        Vec3 init = { 0.0f, 0.0f, 0.0f };
        local_offset = init;
    }
    local_offset.x = e->per_type_vec_a.x;
    local_offset.y = e->per_type_vec_a.y;
    local_offset.z = e->per_type_vec_a.z;
    offset = local_offset;
    mathutil_mtxA_tf_point(&offset, &e->pos);

    e->intensity = 0.5f * e->timer;
    effect_rand_seed = effect_rand_seed * 0x41C64E6D + 12345;
    rnd = 0.8f + (0.2f * (((effect_rand_seed >> 16) & 0x7FFF) / 32767.0f));
    e->color.x = 255.0f * (0.5f * (1.0f + rnd)) / 255.0f;
    scale = 136.0f * rnd / 255.0f;
    e->color.y = scale;
    e->color.z = scale;
    if (e->timer < 30) {
        e->color.x *= scale = 1.0f - (1.0f + (-0.03f * e->timer));
        e->color.y *= scale;
        e->color.z *= scale;
    }
}
#undef GAME_MAIN_REL_CAR_TYPES_H
#undef GAME_VEC3_H
#undef GAME_MAIN_REL_CAR_TEST_TYPES_H
/* fzgx:end effect_update_car_spin_atk */

/* fzgx:begin effect_draw_car_spin_atk */
void effect_draw_car_spin_atk(EffectObject *object) {
    struct LocalData local;
    struct SpinAtkDrawNode *event;
    void *target;

    car_get_pos(object->car_index, &local);
    mathutil_mtxA_from_mtxB();
    if (test_sphere_in_frustum(&local, 6.0f) != 0) {
        target = ord_tbl_get_entry_for_pos(&local);
        event = (struct SpinAtkDrawNode *)ord_tbl_alloc_node(0xc);
        if (event != 0) {
            event->callback = (void *)effect_draw_car_spin_atk_node;
            event->owner = object;
            ord_tbl_insert_node( (void **)(target), (void **)(event));
        }
    }
}
/* fzgx:end effect_draw_car_spin_atk */

/* fzgx:begin effect_draw_car_spin_atk_node */
void effect_draw_car_spin_atk_node(struct SpinAtkNodeArg *node) {
    u32 rand_mul;
    s16 index;
    Vec3 *point;
    Vec3 *trail_points;
    struct SpinAtkTrailRow *trail_rows;
    s16 head;
    EffectObject *effect;
    u32 i;
    u32 own_view;
    EffectModel *model;
    f64 half;
    f32 (*prev_view_mtx)[4];
    f32 tx, ty, tz;
    u32 segment_count;
    f32 rand_max, gain_scale, gain_base, max_color, radius_scale;
    f32 unit;
    f32 tenth;
    u32 seed;
    u32 trail_ratio;
    u32 random;
    f32 base_size, faded_size, scaled_size, gain;
    f32 red_f, green_f, blue_f;
    f32 radius, brightness;
    f32 dist;
    struct { f32 a[12]; } mtx;
    struct { u32 a[12]; } saved_mtx;
    BgSprite sprite;
    Vec3 car_pos;
    Vec3 mid;
    Vec3 point_pos;
    u8 red, green, blue;
    s32 view;
    s32 is_paused;
    s32 paused_view;
    s32 live_view;
    s32 current_view;

    effect = node->owner;
    view = camera_get_current_view();
    if (camera_get_view_preset_id((view & 0xFF)) == 0 &&
        (s32)camera_is_car_viewed((effect->car_index & 0xFF)) != 0) {
        own_view = 1;
    } else {
        own_view = 0;
    }
    car_get_effect_pos(effect->car_index, &car_pos);
    is_paused = game_is_paused2();
    if (is_paused != 0) {
        paused_view = camera_get_current_view();
        switch (paused_view) {
        case 0: index = ((effect->per_type_short_a - 1) % 8); break;
        case 1: index = ((effect->per_type_short_b - 1) % 8); break;
        case 2: index = ((effect->per_type_short_c - 1) % 8); break;
        case 3: index = ((effect->rot.z - 1) % 8); break;
        default: index = ((effect->per_type_short_a - 1) % 8); break;
        }
    } else {
        struct SpinAtkTrailRow *trail;
        live_view = camera_get_current_view();
        switch (live_view) {
        case 0: head = effect->per_type_short_a; break;
        case 1: head = effect->per_type_short_b; break;
        case 2: head = effect->per_type_short_c; break;
        case 3: head = effect->rot.z; break;
        default: head = effect->per_type_short_a; break;
        }
        trail = effect->user_data;
        trail_points = &trail->a[head] + camera_get_current_view() * 8;
        mathutil_mtxA_from_mtxB();
        mathutil_mtxA_tf_point((Vec3 *)&effect->pos, trail_points + 1);
        half = 0.5;
        prev_view_mtx = game_scene_work->prev_view_mtx;
        mid.x = half * (effect->pos.x + effect->prev_pos.x);
        mid.y = half * (effect->pos.y + effect->prev_pos.y);
        mid.z = half * (effect->pos.z + effect->prev_pos.z);
        tx = half * (av_system_mathutil_data->mtxB[0][3] + prev_view_mtx[0][3]);
        ty = half * (av_system_mathutil_data->mtxB[1][3] + prev_view_mtx[1][3]);
        tz = half * (av_system_mathutil_data->mtxB[2][3] + prev_view_mtx[2][3]);
        mathutil_mtx_slerp_rotation(0.5f, (Vec3 *)prev_view_mtx, (Vec3 *)av_system_mathutil_data->mtxB, &mtx);
        mtx.a[3] = tx;
        mtx.a[7] = ty;
        mtx.a[11] = tz;
        mathutil_mtxA_from_mtx((Vec3 *)&mtx);
        mathutil_mtxA_tf_point(&mid, (Vec3 *)trail_points);
        segment_count = effect->per_type_int;
        if ((s32)segment_count < 8) {
            effect->per_type_int = segment_count + 2;
            index = ((head + 2) % 8);
        } else {
            effect->per_type_int = 8;
            index = ((head + 2) % 8);
        }
        current_view = camera_get_current_view();
        switch (current_view) {
        case 0: effect->per_type_short_a = index; break;
        case 1: effect->per_type_short_b = index; break;
        case 2: effect->per_type_short_c = index; break;
        case 3: effect->rot.z = index; break;
        default: effect->per_type_short_a = index; break;
        }
    }

    tenth = 0.1f;
    unit = 1.0f;
    rand_mul = 0x41C64E6D;

    radius_scale = 0.8f;
    max_color = 255.0f;
    gain_base = 0.125f;
    gain_scale = 0.5f;
    rand_max = 32767.0f;
    i = 0;
    while (i < effect->per_type_int) {
        trail_rows = effect->user_data;
        point = &trail_rows->a[index] + camera_get_current_view() * 8;
        base_size = tenth * effect->intensity;
        trail_ratio = i / effect->per_type_int;
        faded_size = base_size * (unit - trail_ratio);
        model = (EffectModel *)EFFECT_MODEL(EFFECT_MODEL_14);
        seed = effect_rand_seed * rand_mul + 12345;
        random = (seed >> 16) & 0x7FFF;
        effect_rand_seed = seed;
        scaled_size = radius_scale * faded_size;
        gain = gain_base + (gain_scale * faded_size);
        radius = tenth + scaled_size;
        brightness = max_color * (gain * (unit + (random / rand_max)));
        brightness = brightness * (unit - (i / effect->per_type_int));
        if ((u8)own_view != 0) {
            radius *= 0.4f;
            brightness *= 1.5f;
        }
        gx_cache_set_num_chans(0);
        gx_cache_set_cull_mode(0);
        gx_cache_set_tex_coord_gen2(0, 1, 4, 60, 0, 125);
        gx_cache_set_tev_order(0, 0, 0, 255);
        gx_cache_set_tev_swap_mode(0, 0, 0);
        gx_cache_set_tev_kcolor_sel(0, 12);
        gx_cache_set_tev_kalpha_sel(0, 28);
        gx_cache_set_tev_direct(0);
        gx_cache_set_tev_color_in(0, 15, 15, 15, 14);
        gx_cache_set_tev_color_op(0, 0, 0, 0, 1, 0);
        gx_cache_set_tev_alpha_in(0, 7, 6, 4, 7);
        gx_cache_set_tev_alpha_op(0, 0, 0, 0, 1, 0);
        gx_cache_set_num_tev_stages(1);
        gx_cache_set_num_tex_gens(1);
        gx_cache_set_z_mode(1, 3, 0);
        gxutil_set_fog_enable(0);
        gx_cache_set_blend_mode(1, 4, 1, 0);
        gx_cache_load_tex_obj(model->textureObjects, 0);
        memset(&sprite, 0, 24);
        red_f = brightness * effect->color.x;
        green_f = brightness * effect->color.y;
        blue_f = brightness * effect->color.z;
        red = __OSf32tou8(red_f);
        sprite.color.r = red;
        green = __OSf32tou8(green_f);
        sprite.color.g = green;
        blue = __OSf32tou8(blue_f);
        sprite.color.a = 255;
        sprite.color.b = blue;
        point_pos = *(Vec3 *)point;
        mathutil_mtxA_set_3x3_identity();
        mathutil_mtxA_set_translate((Vec3 *)&point_pos);
        if (test_sphere_in_frustum((void *)&model->center, radius) != 0) {
            f32 x = point_pos.x;
            f32 y = point_pos.y;
            f32 z = point_pos.z;
            dist = mathutil_sqrt(mathutil_sum_of_sq_3(x, y, z));
            if (dist > 0.1f + radius) {
                mathutil_mtxA_to_mtx(&saved_mtx);
                mathutil_mtxA_from_scale_uniform((dist - radius) / dist);
                mathutil_mtxA_mult_right(&saved_mtx);
            }
            sprite.pos = model->center;
            sprite.size = 0.7071067690849304f * radius;
            sprite.rotZ = 0;
            bg_draw_sprite(&sprite);
        }
        i++;
        index = ((index + 1) % 8);
    }
}
#undef GAME_MAIN_REL_CAR_TEST_TYPES_H
/* fzgx:end effect_draw_car_spin_atk_node */

/* fzgx:begin effect_init_car_break_smoke */
void effect_init_car_break_smoke(EffectObject *object) {
    object->per_type_short_b = 0;
}
/* fzgx:end effect_init_car_break_smoke */

/* fzgx:begin effect_update_car_break_smoke */
void effect_update_car_break_smoke(u8 *effect) {
    EffectObject *o = (EffectObject *)effect;
    f32 delta;
    f32 accel_x;
    f32 factor;
    f32 scale_rate;
    f32 current;
    f32 fade;
    s32 count_or_timer;

    o->state = 2;
    count_or_timer = effect_smoke_count + 1;
    effect_smoke_count = count_or_timer;
    if (count_or_timer > 0x96) {
        o->state = 3;
    }
    if (camera_is_sphere_visible(&o->pos, o->scale) == 0) {
        o->state = 3;
    }
    factor = (1.0f) - o->drag;
    o->vel.x = o->vel.x * factor;
    o->vel.y = o->vel.y * factor;
    o->vel.z = o->vel.z * factor;
    o->per_type_short_a = (s16) ((f32) (o->per_type_short_a) * factor);
    if (!(((o->flags) >> 0x11U) & 1)) {
        o->vel.y += (0.00800000038f);
    } else {
        o->vel.y += (0.00400000019f);
    }
    accel_x = (0.00100000005f);
    factor = (0.0500000007f);
    scale_rate = (0.00999999978f);
    o->vel.x = o->vel.x + accel_x;
    o->pos.x = o->pos.x + o->vel.x;
    o->pos.y = o->pos.y + o->vel.y;
    o->pos.z = o->pos.z + o->vel.z;
    o->per_type_short_b = (s16) ((o->per_type_short_b) + (o->per_type_short_a));
    current = o->drag;
    delta = factor * (o->drag_target - current);
    o->drag = current + delta;
    current = o->scale;
    delta = scale_rate * (o->scale_target - current);
    o->scale = current + delta;
    if (o->scale_target > (50.0f)) {
        count_or_timer = o->timer;
        if (count_or_timer < 0xDC) {
            fade = count_or_timer;
            fade = (0.0045454544f) * fade;
        } else {
            fade = (1.0f);
        }
    } else {
        count_or_timer = o->timer;
        if (count_or_timer < 0x46) {
            fade = count_or_timer;
            fade = (0.0142857144f) * fade;
        } else {
            fade = (1.0f);
        }
    }
    o->color.x = o->color.x * fade;
    o->color.y = o->color.y * fade;
    o->color.z = o->color.z * fade;
}
/* fzgx:end effect_update_car_break_smoke */

/* fzgx:begin effect_draw_car_break_smoke */
void effect_draw_car_break_smoke(EffectObject *self) {
    f32 value;
    void *entry;
    EffectNode *node;

    value = self->scale / 1e+01f;
    mathutil_mtxA_from_mtxB();
    if (test_sphere_in_frustum(&self->pos, value)) {
        entry = ord_tbl_get_entry_for_pos(&self->pos);
        node = ord_tbl_alloc_node(0xc);
        if (node != 0) {
            node->callback = (void *)effect_draw_smoke_node;
            node->owner = self;
            ord_tbl_insert_node( (void **)(entry), (void **)(node));
        }
    }
}
/* fzgx:end effect_draw_car_break_smoke */

/* fzgx:begin effect_draw_smoke_node */
#include "mathutil_lc.h"
#include "game/rand.h"
void effect_draw_smoke_node(ArgObj *draw_node) {
 SmokeEffectView *obj;
 SmokeModelView *model;
 Vec3 pos;
 Vec3 view_pos;
 Mtx mtx;
 f32 scale;
 f32 alpha;
 f32 ratio;
 f32 len;
 obj=draw_node->obj;
 mathutil_mtxA_from_mtxB();
 mathutil_mtxA_tf_point(&obj->pos,&pos);
 scale=obj->size/10.0f;
 model=obj->model;
 if(pos.z > -1.1920928955078125e-7f) return;
 ratio=get_perspective_tan();
 ratio=(240.0f*((2.0f*model->radius)*scale))/(-pos.z*ratio);
 alpha=1.0f;
 if(ratio<10.0f) return;
 if(ratio<20.0f) alpha*= (ratio-10.0f)/10.0f;
 if(ratio>2000.0f) return;
 if(ratio>1000.0f) alpha*=1.0f-(ratio-1000.0f)/1000.0f;
 mathutil_mtxA_from_translate(&pos);
 psvec_set(&view_pos,mathutilData->mtxA[2][3],mathutilData->mtxA[1][3],mathutilData->mtxA[0][3]);
 len=mathutil_sqrt(mathutil_sum_of_sq_3(view_pos.x,view_pos.y,view_pos.z));
 if(len>2.1f) {
 mathutil_mtxA_to_mtx(&mtx);
 mathutil_mtxA_from_scale_uniform((len-2.0f)/len);
 mathutil_mtxA_mult_right(&mtx);
 }
 mathutil_mtxA_rotate_z(obj->angle);
 mathutil_mtxA_scale_uniform(scale);
 objput_set_cull_radius_scale(scale);
 objput_set_z_mode(1,3,0);
 gxutil_load_pos_nrm_mtxA();
 objput_set_mul_color(obj->r,obj->g,obj->b,obj->timer<60 ? (0.01666666753590107f*obj->timer)*alpha : alpha);
 objput_draw_model_immediate(model);
 objput_set_z_mode(1,3,1);
 objput_set_mul_color(1.0f,1.0f,1.0f,1.0f);
}
/* fzgx:end effect_draw_smoke_node */

/* fzgx:begin effect_exit_car_break_smoke */
// effect_exit_car_break_smoke: empty in retail (single blr).

void effect_exit_car_break_smoke(void) {
}
/* fzgx:end effect_exit_car_break_smoke */

/* fzgx:begin effect_init_car_break_start_ptcl */
// effect_init_car_break_start_ptcl: empty in retail (single blr).

void effect_init_car_break_start_ptcl(void) {
}
/* fzgx:end effect_init_car_break_start_ptcl */

/* fzgx:begin effect_exit_car_break_start_ptcl */
// effect_exit_car_break_start_ptcl: empty in retail (single blr).

void effect_exit_car_break_start_ptcl(void) {
}
/* fzgx:end effect_exit_car_break_start_ptcl */

/* fzgx:begin effect_update_car_break_start_ptcl */
void effect_update_car_break_start_ptcl(EffectObject *effect) {
    Vec3 pos;
    Vec3 rnd2;
    u8 mtx[0x30];
    car_get_pos(effect->car_index, &pos);
    car_get_body_mtx(effect->car_index, mtx);
{
    Vec3 rnd = {0.0f, 0.0f, 0.0f};
    rnd.x = 0.2 * (rand15() / 32767.0f);
    rnd.y = 0.2 * (rand15() / 32767.0f);
    rnd.z = 0.2 * (rand15() / 32767.0f);
    rnd2 = rnd;
}
    mathutil_vec_lerp(&effect->per_type_vec_a, &rnd2, &effect->per_type_vec_a, 0.05f);
    mathutil_mtxA_set_3x3(mtx);
    {
        f32 z, y, x;
        x = pos.x;
        y = pos.y;
        z = pos.z;
        mtx_set_translate((void *)LC_BASE, x, y, z);
    }
    mathutil_mtxA_tf_point(&effect->per_type_vec_a, &effect->pos);
}
/* fzgx:end effect_update_car_break_start_ptcl */

/* fzgx:begin effect_draw_car_break_start_ptcl */
void effect_draw_car_break_start_ptcl(EffectObject *self) {
BackgroundQuad work;
struct EffectTmpMtx original_mtx;
void *object;
f32 radius;
f32 distance;
f32 scale;
f32 v[3];
object = self->model;
radius = self->scale;
mathutil_mtxA_from_mtxB_translate(&self->pos.x);
mathutil_mtxA_set_3x3_identity();
psvec_set(v, mathutilData->mtxA[2][3], mathutilData->mtxA[1][3], mathutilData->mtxA[0][3]);
distance = mathutil_sqrt(mathutil_sum_of_sq_3(v[0], v[1], v[2]));
if (distance > 0.1f + radius) {
mathutil_mtxA_to_mtx(&original_mtx);
mathutil_mtxA_from_scale_uniform((distance - radius) / distance);
mathutil_mtxA_mult_right(&original_mtx);
}
memset(&work, 0, sizeof(work));
mathutil_mtxA_to_mtx(work.mtx);
scale = 0.70710677f * self->scale;
work.half_size = scale;
work.color.bytes[0] = (255.0f * self->color.x);
work.color.bytes[1] = (255.0f * self->color.y);
work.color.bytes[2] = (255.0f * self->color.z);
work.color.bytes[3] = 0xff;
work.cull_radius = scale;
ptclput_add_quad(&work, object);
}
/* fzgx:end effect_draw_car_break_start_ptcl */

/* fzgx:begin effect_init_car_break_ptcl */
// effect_init_car_break_ptcl: empty in retail (single blr).

void effect_init_car_break_ptcl(void) {
}
/* fzgx:end effect_init_car_break_ptcl */

/* fzgx:begin effect_exit_car_break_ptcl */
// effect_exit_car_break_ptcl: empty in retail (single blr).

void effect_exit_car_break_ptcl(void) {
}
/* fzgx:end effect_exit_car_break_ptcl */

/* fzgx:begin effect_update_car_break_ptcl */
void effect_update_car_break_ptcl(EffectObject *effect) {
    Vec3 normal;
    Vec3 d;
    Vec3 side;
    Vec3 up;
    f32 out;
    s32 sect;
    BreakPtclModel *model;
    f32 retain;
    f32 push;
    f32 depth;
    f32 len;
    f32 y;
    f32 z;
    f32 up_weight;
    f32 side_weight;
    s16 rot_x;
    s16 rot_z;
    f32 dot;
    f32 x;
    f32 vdot;

    retain = 1.0f - effect->drag;
    effect->vel.x *= retain;
    effect->vel.y *= retain;
    effect->vel.z *= retain;
    effect->vel.y += -0.03f;
    effect->pos.x += effect->vel.x;
    effect->pos.y += effect->vel.y;
    effect->pos.z += effect->vel.z;
    effect->rot_vel.x -= effect->rot_vel.x >> 5;
    effect->rot_vel.y -= effect->rot_vel.y >> 5;
    effect->rot_vel.z -= effect->rot_vel.z >> 5;
    effect->rot.x += effect->rot_vel.x;
    effect->rot.y += effect->rot_vel.y;
    effect->rot.z += effect->rot_vel.z;
    effect->drag += (0.03f * (effect->drag_target - effect->drag));

    sect = car_get_sect(effect->car_index);
    if (coli_sweep_course(&effect->pos, &effect->prev_pos, &out, &normal, 0x40005, &sect, 1, 0, 0, 0) == 0) {
        return;
    }
    d.x = effect->pos.x - effect->prev_pos.x;
    d.y = effect->pos.y - effect->prev_pos.y;
    d.z = effect->pos.z - effect->prev_pos.z;
    model = effect->model;
    if (effect->scale < 0.04) {
        effect->vel.x *= 0.98;
        effect->vel.y *= 0.98;
        effect->vel.z *= 0.98;
    } else {
        effect->vel.x *= 0.96;
        effect->vel.y *= 0.96;
        effect->vel.z *= 0.96;
    }
    dot = mathutil_vec_dot_prod((Vec3 *)&normal, (Vec3 *)&d);
    if (dot < 0.025) {
        depth = (model->radius * effect->scale) - dot;
        effect->per_type_vec_b = normal;
        effect->scale_target = depth;
        vdot = mathutil_vec_dot_prod((Vec3 *)&effect->vel, (Vec3 *)&normal);
        if (vdot < 0.0) {
            push = vdot;
            push *= -1.0;
            effect->vel.x = effect->vel.x + (push * normal.x);
            effect->vel.y = effect->vel.y + (push * normal.y);
            effect->vel.z = effect->vel.z + (push * normal.z);
            effect->vel.x *= 0.8;
            effect->vel.y *= 0.8;
            effect->vel.z *= 0.8;
            if (effect->scale < 0.04) {
                push *= 0.5f;
            } else {
                push *= 0.3f;
            }
            effect->vel.x = effect->vel.x + (push * normal.x);
            effect->vel.y = effect->vel.y + (push * normal.y);
            effect->vel.z = effect->vel.z + (push * normal.z);
        }

        up.x = 0.0f;
        up.y = 1.0f;
        up.z = 0.0f;
        side = normal;
        mathutil_mtxA_from_rotate_y(effect->rot.y);
        mathutil_mtxA_rotate_x(effect->rot.x);
        mathutil_mtxA_rotate_z(effect->rot.z);
        mathutil_mtxA_tf_vec(&up, &up);
        if ((up.x * normal.x) + (up.y * normal.y) + (up.z * normal.z) < 0.0) {
            side.x = -side.x;
            side.y = -side.y;
            side.z = -side.z;
        }
        up_weight = 0.95f;
        x = side.x;
        side_weight = 0.05f;
        up.x = (x * side_weight) + (up.x * up_weight);
        up.y = (side.y * side_weight) + (up.y * up_weight);
        up.z = (side.z * side_weight) + (up.z * up_weight);
        mathutil_vec_normalize_len(&up);
        rot_x = effect->rot.x;
        rot_z = effect->rot.z;
        mathutil_mtxA_from_rotate_y(-effect->rot.y);
        mathutil_mtxA_rotate_x(0);
        mathutil_mtxA_tf_vec(&up, &up);
        effect->rot.x = mathutil_atan2(up.z, up.y);
        z = up.z;
        y = up.y;
        len = mathutil_sum_of_sq_2(z, y);
        effect->rot.z = -mathutil_atan2(up.x, mathutil_sqrt(len));
        effect->rot_vel.x >>= 2;
        effect->rot_vel.x += (effect->rot.x - rot_x) >> 2;
        effect->rot_vel.y -= effect->rot_vel.y >> 4;
        effect->rot_vel.z >>= 2;
        effect->rot_vel.z += (effect->rot.z - rot_z) >> 2;
    }
}

/* fzgx:end effect_update_car_break_ptcl */

/* fzgx:begin effect_draw_car_break_ptcl */
void effect_draw_car_break_ptcl(EffectObject *effect) {
    f32 lift;
    uintptr_t model;
    f32 z;
    f32 model_scale;
    u32 timer;
    f32 alpha;
    struct { f32 a[3]; } draw_pos;
    lift = effect->scale_target;
    model = (uintptr_t)effect->model;
    draw_pos.a[0] = (effect->pos.x + (lift * effect->per_type_vec_b.x));
    draw_pos.a[1] = (effect->pos.y + (lift * effect->per_type_vec_b.y));
    z = effect->pos.z;
    draw_pos.a[2] = (z + (lift * effect->per_type_vec_b.z));
    model_scale = effect->scale;
    mathutil_mtxA_from_mtxB_translate(&draw_pos);
    mathutil_mtxA_rotate_y(effect->rot.y);
    mathutil_mtxA_rotate_x(effect->rot.x);
    mathutil_mtxA_rotate_z(effect->rot.z);
    mathutil_mtxA_scale_uniform(model_scale);
    objput_set_cull_radius_scale(model_scale);
    gxutil_load_pos_nrm_mtxA();
    timer = effect->timer;
    if ((s32)timer < 20) {
        alpha = (0.05f * (s32)timer);
    } else {
        alpha = 1.0f;
    }
    objput_set_alpha(alpha);
    objput_draw_model((void *)model);
}
/* fzgx:end effect_draw_car_break_ptcl */

/* fzgx:begin effect_init_car_break_ball */

void effect_init_car_break_ball(EffectObject *obj) {
    f32 random;
    f32 scaled;
    f32 offset;

    if (obj->timer == 0) {
{
    u32 value;
        value = effect_rand_seed * 0x41c64e6d + 0x3039;
        effect_rand_seed = value;
        random = ((value >> 16) & 0x7fff) / 32767.0f;
}
        scaled = 0.25f * random;
        offset = 0.3f + scaled;
        obj->timer = (60.0f * offset);
    }
}
/* fzgx:end effect_init_car_break_ball */

/* fzgx:begin effect_update_car_break_ball */
void effect_update_car_break_ball(void *effect) {
    ClosureEffectMatrix matrix;
    Vec3 position;
    Vec3 offset;
    Vec3 displacement;
    EffectObject *p=effect;
    u8 *entry;
    f32 gain;
    u32 random;
    p->rot_vel.x *= (0.980000019f);
    p->rot_vel.y *= (0.980000019f);
    entry=car_get_body(p->car_index);
    car_get_pos(p->car_index,&position);
    car_get_body_mtx(p->car_index,&matrix);
    mathutil_mtxA_set_3x3(&matrix);
    {
        f32 z,y,x;
        x=position.x; y=position.y; z=position.z;
        mtx_set_translate((void *)LC_BASE, x, y, z);
    }
    if((s8)entry[0x475] != -1 && camera_is_view_driving(entry[0x475]) && camera_get_view_preset_id(entry[0x475])==0) {
        Vec3 default_displacement = {0.0f, 0.0f, 0.0f};
        default_displacement.z=-3.0f;
        displacement=default_displacement;
        mathutil_mtxA_tf_point(&displacement,&displacement);
        {
            f32 z,y,x;
            x=displacement.x; y=displacement.y; z=displacement.z;
            mtx_set_translate((void *)LC_BASE, x, y, z);
        }
    }
    p->rot.x+=p->rot_vel.x;
    p->rot.y+=p->rot_vel.y;
    mathutil_mtxA_rotate_y(p->rot.y);
    mathutil_mtxA_rotate_x(p->rot.x);
    {
        Vec3 default_offset = {0.0f, 0.0f, 0.0f};
        default_offset.z=0.5 * -p->scale;
        offset=default_offset;
    }
    mathutil_mtxA_tf_point(&offset,&p->pos);
    p->scale=p->scale+(0.01f*(p->scale_target-p->scale));
    p->intensity=0.5f*(f32)p->timer;
    random=(effect_rand_seed)*1103515245u+12345u;
    effect_rand_seed=random;
    gain=0.8f+(0.2f*(((random>>16)&0x7fffu)/32767.0f));
    p->color.x=(255.0f*(0.5f*(1.0f+gain)))/255.0f;
    {
        f32 level=(136.0f*gain)/255.0f;
        p->color.y=level;
        p->color.z=level;
    }
}
/* fzgx:end effect_update_car_break_ball */

/* fzgx:begin effect_draw_car_break_ball */
void effect_draw_car_break_ball(EffectObject *object) {
    u8 local[4];
    void *result;
    Event *event;

    car_get_pos(object->car_index, local);
    mathutil_mtxA_from_mtxB();
    if (test_sphere_in_frustum(&object->pos.x, object->scale) != 0) {
        result = ord_tbl_get_entry_for_pos(local);
        event = (Event *)ord_tbl_alloc_node(0xc);
        if (event != 0) {
            event->callback = (void *)effect_draw_car_break_ball_node;
            event->owner = object;
            ord_tbl_insert_node(result, event);
        }
    }
}
/* fzgx:end effect_draw_car_break_ball */

/* fzgx:begin effect_draw_car_break_ball_node */
void effect_draw_car_break_ball_node(BreakBallDrawNode *node) {
    Vec3 effect_pos;
    BackgroundQuad data;
    EffectObject *object;
    EffectCarBody *owner;
    void *model;
    s16 lod;

    object = node->owner;
    car_get_effect_pos(object->car_index, &effect_pos);
    lod = ((EffectCarLod *)car_get_data(object->car_index))->lod;
    owner = car_get_body(object->car_index);
    if (lod >= 3 && (s8)owner->camera_slot == -1) {
        return;
    }
    model = EFFECT_MODEL(EFFECT_MODEL_36);
    mathutil_mtxA_from_mtxB_translate(&effect_pos);
    mathutil_mtxA_set_3x3_rotate_y(object->rot.y);
    mathutil_mtxA_rotate_x(object->rot.x);
    memset(&data, 0, sizeof(data));
    mathutil_mtxA_to_mtx(data.mtx);

    data.half_size = 0.70710677f * object->scale;
    data.color.bytes[0] = 255.0f * object->color.x;
    data.color.bytes[1] = 255.0f * object->color.y;
    data.color.bytes[2] = 255.0f * object->color.z;
    data.color.bytes[3] = 0xff;
    data.cull_radius = data.half_size;
    ptclput_add_quad(&data, model);
}
/* fzgx:end effect_draw_car_break_ball_node */

/* fzgx:begin effect_exit_car_break_ball */
// effect_exit_car_break_ball: empty in retail (single blr).

void effect_exit_car_break_ball(void) {
}
/* fzgx:end effect_exit_car_break_ball */

/* fzgx:begin effect_init_car_break_ball_bomb */
void effect_init_car_break_ball_bomb(EffectObject *object) {
    u32 next;

    if (object->timer == 0) {
        next = effect_rand_seed * 0x41C64E6D + 0x3039;
        effect_rand_seed = next;
        object->timer = (60.0f * (0.3f + (0.25f * (((next >> 16) & 0x7FFF) / 32767.0f))));
    }
}
/* fzgx:end effect_init_car_break_ball_bomb */

/* fzgx:begin effect_update_car_break_ball_bomb */
static inline void effect_vec_scale(Vec3 *v, f32 k)
{
    v->x *= k;
    v->y *= k;
    v->z *= k;
}

static inline void effect_vec_add(Vec3 *a, Vec3 *b, Vec3 *out)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static inline void effect_advance_car_break_ball_bomb(EffectObject *p)
{
    f32 keep;

    keep = 1.0f - p->drag;
    effect_vec_scale((Vec3 *)&p->vel.x, keep);
    p->rot_vel.x *= 0.98f;
    p->rot_vel.y *= 0.98f;
    effect_vec_add((Vec3 *)&p->pos.x, (Vec3 *)&p->vel.x, (Vec3 *)&p->pos.x);
    p->rot.x += p->rot_vel.x;
    p->rot.y += p->rot_vel.y;
    p->scale += p->scale_target;
    p->intensity = 0.5f * p->timer;
    p->drag = p->drag + (0.03f * (p->drag_target - p->drag));

}

void effect_update_car_break_ball_bomb(EffectObject *p)
{
    f32 v;
    f32 fade;

    effect_advance_car_break_ball_bomb(p);
    v = 0.8f + (0.2f * (effect_rand_step() / 32767.0f));
    p->color.x = 255.0f * (0.5f * (1.0f + v)) / 255.0f;
    p->color.y = 136.0f * v / 255.0f;
    p->color.z = 0.0f;

    if (p->timer < 25) {
        p->color.x *= fade = 1.0f - (1.0f + (-0.04f * p->timer));
        p->color.y *= fade;
        p->color.z *= fade;
    }
}

/* fzgx:end effect_update_car_break_ball_bomb */

/* fzgx:begin effect_draw_car_break_ball_bomb */
// Queues the draw node when the effect is in view.

void effect_draw_car_break_ball_bomb(EffectObject *object) {
    void *result;
    EffectEvent *event;

    mathutil_mtxA_from_mtxB();
    if (test_sphere_in_frustum(&object->pos, object->scale) != 0) {
        result = ord_tbl_get_entry_for_pos(&object->pos);
        event = (EffectEvent *)ord_tbl_alloc_node(0xc);
        if (event != 0) {
            event->callback = (void *)effect_draw_car_break_ball_bomb_node;
            event->owner = object;
            ord_tbl_insert_node( (void **)(result), (void **)(event));
        }
    }
}
/* fzgx:end effect_draw_car_break_ball_bomb */

/* fzgx:begin effect_draw_car_break_ball_bomb_node */
/* The translation column of the locked-cache matrix. The chained copy (the stcoli.c coli_test_capsule_road idiom) keeps the
 * matrix base a named value, numbered ahead of the .rodata pool base, so MWCC gives effect r31 and the pool base
 * r30 as retail does. */


void effect_draw_car_break_ball_bomb_node(BreakBombDrawNode *event) {
    Vec3 view_pos;
    BgSprite light;
    u8 mtx[0x30];
    EffectObject *effect;
    BreakBombModel *model;
    f32 red;
    f32 green;
    f32 blue;
    f32 radius;
    f32 brightness;
    f32 base;
    f32 dist;
    u8 b;

    effect = event->owner;
    model = EFFECT_MODEL(EFFECT_MODEL_21);
    base = 0.1f * effect->intensity;
    brightness = 255.0f * ((0.125f + (0.5f * base)) * (1.0f + (((effect_rand_seed = effect_rand_seed * 0x41c64e6d + 0x3039) >> 16) & 0x7fff) / 32767.0f));

    gx_cache_set_num_chans(0);
    gx_cache_set_cull_mode(0);
    gx_cache_set_tex_coord_gen2(0, 1, 4, 60, 0, 125);
    gx_cache_set_tev_order(0, 0, 0, 255);
    gx_cache_set_tev_swap_mode(0, 0, 0);
    gx_cache_set_tev_kcolor_sel(0, 12);
    gx_cache_set_tev_kalpha_sel(0, 28);
    gx_cache_set_tev_direct(0);
    gx_cache_set_tev_color_in(0, 15, 15, 15, 14);
    gx_cache_set_tev_color_op(0, 0, 0, 0, 1, 0);
    gx_cache_set_tev_alpha_in(0, 7, 6, 4, 7);
    gx_cache_set_tev_alpha_op(0, 0, 0, 0, 1, 0);
    gx_cache_set_num_tev_stages(1);
    gx_cache_set_num_tex_gens(1);
    gx_cache_set_z_mode(1, 3, 0);
    gxutil_set_fog_enable(0);
    gx_cache_set_blend_mode(1, 4, 1, 0);
    gx_cache_load_tex_obj(model->tex, 0);

    memset(&light, 0, sizeof(light));
    red = brightness * effect->color.x;
    green = brightness * effect->color.y;
    blue = brightness * effect->color.z;
    light.color.r = __OSf32tou8(red);
    light.color.g = __OSf32tou8(green);
    b = __OSf32tou8(blue); /* retail stores the alpha byte before blue's */
    light.color.a = 0xff;
    light.color.b = b;
    mathutil_mtxA_from_mtxB_translate(&effect->pos);
    mathutil_mtxA_set_3x3_identity();
    radius = 2.0 * effect->scale;
    if (test_sphere_in_frustum(&model->pos, radius) != 0) {
        psvec_set(&view_pos, mathutilData->mtxA[2][3], mathutilData->mtxA[1][3], mathutilData->mtxA[0][3]);
        dist = mathutil_sqrt(mathutil_sum_of_sq_3(view_pos.x, view_pos.y, view_pos.z));
        if (dist > 0.1f + radius) {
            mathutil_mtxA_to_mtx(mtx);
            mathutil_mtxA_from_scale_uniform((dist - radius) / dist);
            mathutil_mtxA_mult_right(mtx);
        }
        light.pos = model->pos;
        light.size = 0.70710677f * radius;
        light.rotZ = 0;
        bg_draw_sprite(&light);
    }
}
/* fzgx:end effect_draw_car_break_ball_bomb_node */

/* fzgx:begin effect_exit_car_break_ball_bomb */
// effect_exit_car_break_ball_bomb: empty in retail (single blr).

void effect_exit_car_break_ball_bomb(void) {
}
/* fzgx:end effect_exit_car_break_ball_bomb */

/* fzgx:begin effect_init_car_bomb_fire */
static inline f32 effect_clampf(f32 x, f32 lo, f32 hi) {
    if (x < lo) return lo;
    if (x > hi) return hi;
    return x;
}

void effect_init_car_bomb_fire(EffectObject *obj) {
    f32 zero = 0.0f;

    if (obj->intensity == zero) {
        obj->intensity = 1.0f;
    }
    if (obj->intensity > 1.0f) {
        obj->scale_target = obj->scale_target * obj->intensity;
        obj->timer = obj->timer * effect_clampf(obj->intensity / 7.0f, 1.0f, 1.2f);
    }
}
/* fzgx:end effect_init_car_bomb_fire */

/* fzgx:begin effect_exit_car_bomb_fire */
// effect_exit_car_bomb_fire: empty in retail (single blr).

void effect_exit_car_bomb_fire(void) {
}
/* fzgx:end effect_exit_car_bomb_fire */

/* fzgx:begin effect_update_car_bomb_fire */
void effect_update_car_bomb_fire(EffectObject *p) {
    p->vel.x *= 0.98f;
    p->vel.y *= 0.98f;
    p->vel.z *= 0.98f;
    p->pos.x += p->vel.x;
    p->pos.y += p->vel.y;
    p->pos.z += p->vel.z;
    if (p->scale > 50.0f * (p->intensity / 2.0f)) {
        p->scale_target *= 0.9200000137090683; /* the retail double (0.4f * 2.3 gives the same bits) */
    }
    p->scale += p->scale_target;
    if (p->intensity > 1.0f) {
        s32 n = p->timer;
        if (n < 50) {
            p->color.x = p->color.x * (1.0f - (1.0f + (f32)(-0.02 * n)));
            p->color.y = p->color.y * (1.0f - (1.0f + (f32)(-0.02 * n)));
            p->color.z = p->color.z * (1.0f - (1.0f + (f32)(-0.02 * n)));
        }
    } else {
        s32 n = p->timer;
        if (n < 40) {
            p->color.x = p->color.x * (1.0f - (1.0f + (-0.025f * n)));
            p->color.y = p->color.y * (1.0f - (1.0f + (-0.025f * n)));
            p->color.z = p->color.z * (1.0f - (1.0f + (-0.025f * n)));
        }
    }
}
/* fzgx:end effect_update_car_bomb_fire */

/* fzgx:begin effect_draw_car_bomb_fire */
void effect_draw_car_bomb_fire(EffectObject *self) {
	BackgroundQuad work;
	struct BombFireMtx original_mtx;
	void *object;
	f32 radius;
	f32 distance;
	f32 scale;
	f32 v[3];
	object = self->model;
	radius = self->scale;
	mathutil_mtxA_from_mtxB_translate(&self->pos.x);
	mathutil_mtxA_set_3x3_identity();
	mathutil_mtxA_rotate_z(self->rot.z);
	psvec_set(v, mathutilData->mtxA[2][3], mathutilData->mtxA[1][3], mathutilData->mtxA[0][3]);
distance = mathutil_sqrt(mathutil_sum_of_sq_3(v[0], v[1], v[2]));
if (distance > 0.1f + radius) {
		mathutil_mtxA_to_mtx(&original_mtx);
		mathutil_mtxA_from_scale_uniform((distance - radius) / distance);
		mathutil_mtxA_mult_right(&original_mtx);
	}
	memset(&work, 0, sizeof(work));
	mathutil_mtxA_to_mtx(work.mtx);
	scale = 0.70710677f * self->scale;
	work.half_size = scale;
	work.color.bytes[0] = (255.0f * self->color.x);
	work.color.bytes[1] = (255.0f * self->color.y);
	work.color.bytes[2] = (255.0f * self->color.z);
	work.color.bytes[3] = 0xff;
	work.cull_radius = scale;
	ptclput_add_quad(&work, object);
}
/* fzgx:end effect_draw_car_bomb_fire */

/* fzgx:begin effect_init_car_ufo */
void effect_init_car_ufo(EffectObject *effect) {
    effect->timer = 10;
    car_get_body_mtx(effect->car_index, (u8 *)effect + 0xb8);
}
/* fzgx:end effect_init_car_ufo */

/* fzgx:begin effect_exit_car_ufo */
// effect_exit_car_ufo: empty in retail (single blr).

void effect_exit_car_ufo(void) {
}
/* fzgx:end effect_exit_car_ufo */

/* fzgx:begin effect_update_car_ufo */
void effect_update_car_ufo(EffectObject *eff) {
    s32 moving;
    s32 t;
    f32 bob;
    u8 mtx[0x30];
    Vec3 pos;
    Vec3 local_pos;
    Vec3 v;

    moving = 0;
    if (((EffectCarRestartView *)eff->user_data)->restart_timer != 0) {
        t = eff->timer;
        moving = 1;
        if (t < 20) {
            eff->timer = t + 2;
        } else {
            eff->timer = t + 1;
        }
    }
    car_get_pos(eff->car_index, (Triple *)&pos);
    car_get_body_mtx(eff->car_index, mtx);
    if (moving != 0) {
        bob = 0.3 * mathutil_sin((182.04444885253906f * game_frame_count));
        mathutil_mtxA_set_3x3(mtx);
        /* set the current matrix's translation */
        {
        f32 z, y, x;
        x = pos.x;
        y = pos.y;
        z = pos.z;
        mtx_set_translate((void *)LC_BASE, x, y, z);
    }
        {
            Vec3 init = {0.0f, 0.0f, 0.0f};
            v = init;
        }
        v.y = 5.0 + bob;
        local_pos = v;
        mathutil_mtxA_tf_point(&local_pos, &eff->pos);
    } else {
        eff->rot_vel.x *= 0.98;
        eff->rot_vel.y *= 0.98;
        eff->rot_vel.z *= 0.98;
    }
    eff->rot.x = 768.0f * mathutil_sin((182.04444885253906f * game_frame_count));
    eff->rot.y += eff->rot_vel.y;
    eff->rot.z += eff->rot_vel.z;
    mathutil_mtxA_to_mtx(eff->mtx);
}
#undef GAME_MAIN_REL_CAR_TEST_TYPES_H
#undef GAME_MAIN_REL_CAR_TYPES_H
#undef GAME_VEC3_H
/* fzgx:end effect_update_car_ufo */

/* fzgx:begin effect_draw_car_ufo */

void effect_draw_car_ufo(EffectObject *this)
{
    u8 *sub = this->user_data;
    f32 alpha;
    void *g;
    u32 buf[12];

    alpha = (this->timer < 0x14) ? 0.05f * this->timer : 1.0f;
    mathutil_mtxA_from_translate_xyz(((game_frame_count % 30)) / 29.0f, 0.0f, 0.0f);
    mathutil_mtxA_to_mtx(buf);
    g = EFFECT_MODEL(EFFECT_MODEL_62);
    mathutil_mtxA_from_mtxB_translate(&this->pos.x);
    mathutil_mtxA_mult_right(sub + 0xEC);
    mathutil_mtxA_rotate_y(this->rot.y);
    mathutil_mtxA_rotate_x(this->rot.x);
    mathutil_mtxA_rotate_z(this->rot.z);
    mathutil_mtxA_scale_uniform(0.5f);
    objput_set_cull_radius_scale(0.5f);
    gxutil_load_pos_nrm_mtxA();
    objput_set_alpha(alpha);
    objput_load_or_clear_tex_mtxs(1);
    objput_set_tex_mtx(0, buf);
    objput_draw_model(g);
    objput_load_or_clear_tex_mtxs(0);
}
/* fzgx:end effect_draw_car_ufo */

/* fzgx:begin effect_init_car_bomb_ctrl */
void effect_init_car_bomb_ctrl(EffectObject *effect) {
    u32 *seed_ptr;
    u32 seed;
    u32 value;
    f32 rand_factor;
    f32 target_scale;
    f32 start_scale;

    seed_ptr = &effect_rand_seed;
    seed = *seed_ptr;
    value = seed * 0x41c64e6d;
    value += 0x3039;
    rand_factor = 0.8f + (0.2f * (((value >> 16) & 0x7fff) / 32767.0f));
    *seed_ptr = value;
    target_scale = 3.5f * rand_factor;
    start_scale = 0.5f * rand_factor;
    effect->scale_target = target_scale;
    effect->scale = start_scale;
}
/* fzgx:end effect_init_car_bomb_ctrl */

/* fzgx:begin effect_exit_car_bomb_ctrl */
// effect_exit_car_bomb_ctrl: empty in retail (single blr).

void effect_exit_car_bomb_ctrl(void) {
}
/* fzgx:end effect_exit_car_bomb_ctrl */

/* fzgx:begin effect_update_car_bomb_ctrl */

#define EFFECT_GAME_RAND01() ((f32)rand15() / 32767.0f)


static inline void effect_jitter_xy(f32 *v) {
    f32 x, y;
    x = EFFECT_RAND01();
    y = EFFECT_RAND01();
    *v++ += (0.25f * (x - 0.5f));
    *v += (0.25f * (y - 0.5f));
}

static inline f32 effect_mul(f32 v, f32 k) {
    return v * k;
}

void effect_update_car_bomb_ctrl(EffectObject *ctrl) {
    s16 angle_y;
    s16 car_index;
    f32 unused_float, offset_len, old_scale, random;
    u8 count;
    f32 speed_factor;
    f32 velocity_factor;
    f32 size_factor;
    f32 random_z, random_y, random_x;
    EffectObject effect;
    struct { u32 a[12]; } mtx;
    Vec3 spawn_pos;
    struct BombGroundNormal normal;
    Vec3 car_pos;
    BombPrevPos prev_pos;
    Vec3 off;
    Vec3 cross;
    f32 car_speed;
    f32 vec_len;
    f32 tz, ty, tx;
    f64 clamped;
    car_index = ctrl->car_index;
    car_get_body_mtx(car_index, &mtx);
    car_get_pos(car_index, &car_pos);
    car_get_ground_normal(car_index, &normal);
    car_get_prev_pos(car_index, &prev_pos);
    car_speed = car_get_speed(ctrl->car_index);
    if (car_speed < 100.0f) {
        if (effect_rand15() % 3 != 0) return;
    } else {
        if (effect_rand15() % 3 == 0) return;
    }
    old_scale = ctrl->scale;
    ctrl->scale = old_scale + (0.01f * (ctrl->scale_target - old_scale));
    vec_len = mathutil_sqrt(effect_len_sq((Vec3 *)&ctrl->per_type_vec_a));
    offset_len = vec_len;
    if (offset_len < 0.0f) offset_len = 0.0f;
    else if (offset_len > 0.7f) offset_len = 0.7f;
    mathutil_vec_set_len(&ctrl->per_type_vec_a, &spawn_pos, offset_len);
    mathutil_mtxA_set_3x3(&mtx);
    tx = car_pos.x;
    ty = car_pos.y;
    tz = car_pos.z;
    mtx_set_translate((void *)LC_BASE, tx, ty, tz);
    mathutil_mtxA_tf_point(&spawn_pos, &spawn_pos);
    ctrl->pos = spawn_pos;
    psvec_sub(&car_pos, &prev_pos, &ctrl->vel);
    if (car_speed < 500.0f) count = 1;
    if (500.0f <= car_speed && car_speed < 800.0f) count = 2;
    if (800.0f <= car_speed && car_speed < 1000.0f) count = 2;
    if (1000.0f <= car_speed) count = 2;
    while (count) {
        memset(&effect, 0, 0xE8);
        {
        f32 pz, py, px;
        f32 randvz;
        f32 spread = 0.4f;
        f32 rvz, rvy, rvx;
        effect.car_index = ctrl->car_index;
        effect.type = 29;
        effect.view_count_mask = 0xFFFF;
        effect.model = EFFECT_MODEL(EFFECT_MODEL_41);
        effect.color.x = 255.0f;
        effect.color.y = 102.0f;
        effect.color.z = 0.0f;
        effect.pos = spawn_pos;
        px = effect.pos.x;
        py = effect.pos.y;
        pz = effect.pos.z;
        effect.vel = ctrl->vel;
        random_x = 60.0f * (0.9f + (0.6f * EFFECT_RAND01()));
        effect.timer = random_x;
        effect.vel.x += (f64)(spread * (EFFECT_RAND01() - 0.5));
        randvz = EFFECT_RAND01();
        effect.vel.z += (f64)(spread * (randvz - 0.5));
        velocity_factor = car_speed / 2500.0f;
        effect.vel.x += (((Vec3 *)&normal)->x * velocity_factor);
        effect.vel.y += (((Vec3 *)&normal)->y * velocity_factor);
        effect.vel.z += (((Vec3 *)&normal)->z * velocity_factor);
        effect.pos.x = px - effect.vel.x;
        effect.pos.y = py - effect.vel.y;
        effect.pos.z = pz - effect.vel.z;
        }
        speed_factor = car_speed / 500.0f;
        clamped = speed_factor < 0.0 ? 0.0 : speed_factor > 2.5f ? 2.5f : speed_factor;
        effect.scale = 0.1 + clamped;
        effect.scale_target = 30.0 + (f64)(5.0 * EFFECT_RAND01());
        size_factor = 0.8f + (0.2f * EFFECT_RAND01());
        effect.color.x = (255.0f * (0.5f * (1.0f + size_factor))) / 255.0f;
        effect.color.y = (224.0f * size_factor) / 255.0f;
        effect.color.z = (176.0f * size_factor) / 255.0f;
        effect.drag = 0.0003 * EFFECT_RAND01();
        effect.drag_target = (0.02 + car_speed / 1000.0f);
        effect.per_type_short_a = 364;
        effect_spawn(&effect);
        memset(&effect, 0, 0xE8);
        effect.type = 22;
        effect.view_count_mask = 0xFFFF;
        effect.model = EFFECT_MODEL(EFFECT_MODEL_45);
        effect.pos.x = spawn_pos.x + (f64)(0.20000000298023224 * (EFFECT_RAND01() - 0.5));
        effect.pos.y = spawn_pos.y + (f64)(0.20000000298023224 * (EFFECT_RAND01() - 0.5));
        effect.pos.z = spawn_pos.z + (f64)(0.20000000298023224 * (EFFECT_RAND01() - 0.5));
        effect.vel = ctrl->vel;
        effect.pos.x -= effect.vel.x;
        effect.pos.y -= effect.vel.y;
        effect.pos.z -= effect.vel.z;
        size_factor = 0.8f + (0.2f * EFFECT_RAND01());
        effect.scale_target = 3.5f * size_factor;
        clamped = speed_factor < 0.0 ? 0.0 : speed_factor > 2.5f ? 2.5f : speed_factor;
        effect.color.z = 0.0f;
        effect.scale = size_factor * (0.5 + clamped);
        size_factor = 0.8f + (0.2f * EFFECT_RAND01());
        effect.timer = 22;
        effect.rot.z = effect_rand15();
        effect.color.x = (255.0f * (0.5f * (1.0f + size_factor))) / 255.0f;
        effect.color.y = (136.0f * size_factor) / 255.0f;
        effect_spawn(&effect);
        count--;
    }
    memset(&effect, 0, 0xE8);
    effect.car_index = ctrl->car_index;
    effect.type = 16;
    effect.view_count_mask = 1;
    effect.rot.x = effect_rand15();
    {
        angle_y = effect_rand15();
        effect.rot.y = angle_y;
        effect.rot_vel.x = (16.0f + (4096.0f * EFFECT_RAND01()));
        effect.rot_vel.y = (16.0f + (4096.0f * EFFECT_RAND01()));
    }
    effect.scale = 3.0f * (0.4f + (0.6f * EFFECT_GAME_RAND01()));
    effect.scale_target = 6.0f * (0.8f + (0.2f * EFFECT_GAME_RAND01()));
    mathutil_mtxA_set_3x3(&mtx);
    {
        f32 z, y, x;
        x = car_pos.x;
        y = car_pos.y;
        z = car_pos.z;
        mtx_set_translate((void *)LC_BASE, x, y, z);
    }
    mathutil_mtxA_rotate_y(effect.rot.y);
    mathutil_mtxA_rotate_x(effect.rot.x);
    {
        Vec3 back = {0.0f, 0.0f, 0.0f};
        back.z = -effect.scale;
        off = back;
        mathutil_mtxA_tf_point(&off, &effect.pos);
    }
    effect.per_type_vec_a.x = (0.5f * (effect.pos.x + ((Vec3 *)&car_pos)->x));
    effect.per_type_vec_a.y = (0.5f * (effect.pos.y + ((Vec3 *)&car_pos)->y));
    effect.per_type_vec_a.z = (0.5f * (effect.pos.z + ((Vec3 *)&car_pos)->z));
    effect.per_type_vec_b.x = ctrl->vel.x;
    effect.per_type_vec_b.y = ctrl->vel.y;
    effect.per_type_vec_b.z = ctrl->vel.z;
    {
        effect_jitter_xy(&effect.per_type_vec_b.x);
        effect.per_type_vec_b.z += (0.25f * (EFFECT_RAND01() - 0.5f));
        random = effect_rand15() / 32767.0f;
        size_factor = 0.8f + (0.2f * random);
        effect.color.x = effect_mul((255.0f * (0.5f * (1.0f + size_factor))) / 255.0f, 1.0f);
        size_factor = (85.0f * size_factor) / 255.0f;
        effect.color.y = size_factor;
        effect.color.z = effect_mul(size_factor, 0.0f);
    }

    {
        mathutil_vec_cross_prod((Vec3 *)&ctrl->vel, (Vec3 *)&effect.per_type_vec_b, (Vec3 *)&cross);
        effect.dir.x = cross.x + (0.4f * (EFFECT_RAND01() - 0.5f));
        effect.dir.y = cross.y + (0.4f * (EFFECT_RAND01() - 0.5f));
        effect.dir.z = cross.z + (0.4f * (EFFECT_RAND01() - 0.5f));
    }
    mathutil_vec_normalize_len((EffectPaddedVecTriple *)&effect.dir);
    effect.per_type_short_a = 24;
    effect_spawn(&effect);
}
#undef GAME_MAIN_REL_CAR_TEST_TYPES_H
#undef GAME_MAIN_REL_CAR_TYPES_H
#undef EFFECT_GAME_RAND01
/* fzgx:end effect_update_car_bomb_ctrl */

/* fzgx:begin effect_draw_car_bomb_ctrl */
#include "mathutil_lc.h"
void effect_draw_car_bomb_ctrl(EffectObject *effect)
{
	Vec3 v;
	BackgroundQuad buf;
	VecObj o;
	f32 a;
	f32 d;
	f32 s;
	void *g;
	EffectObject *t = effect;

	g = EFFECT_MODEL(EFFECT_MODEL_45);
	a = t->scale;
	mathutil_mtxA_from_mtxB_translate(&t->pos);
	mathutil_mtxA_set_3x3_identity();
	psvec_set(&v, mathutilData->mtxA[2][3], mathutilData->mtxA[1][3], mathutilData->mtxA[0][3]);
	d = mathutil_sqrt(mathutil_sum_of_sq_3(v.x, v.y, v.z));
	if (d > 0.1f + a) {
		mathutil_mtxA_to_mtx(&o);
		mathutil_mtxA_from_scale_uniform((d - a) / d);
		mathutil_mtxA_mult_right(&o);
	}
	memset(&buf, 0, sizeof(buf));
	mathutil_mtxA_to_mtx(buf.mtx);
	s = 0.70710677f * t->scale;
	buf.half_size = s;
	buf.color.bytes[0] = (255.0f * t->color.x);
	buf.color.bytes[1] = (255.0f * t->color.y);
	buf.color.bytes[2] = (255.0f * t->color.z);
	buf.color.bytes[3] = 0xFF;
	buf.cull_radius = s;
	ptclput_add_quad(&buf, g);
}
/* fzgx:end effect_draw_car_bomb_ctrl */

/* fzgx:begin effect_init_car_dirt */
void effect_init_car_dirt(EffectObject *effect) {
    effect->timer = 30;
    effect->intensity = 0.1f;
}
/* fzgx:end effect_init_car_dirt */

/* fzgx:begin effect_exit_car_dirt */
// effect_exit_car_dirt: empty in retail (single blr).

void effect_exit_car_dirt(void) {
}
/* fzgx:end effect_exit_car_dirt */

/* fzgx:begin effect_update_car_dirt */
void effect_update_car_dirt(EffectObject *p)
{
    Vec3fBig   mtx;
    Vec3      car_pos;
    f32        c, b, a;
    f32        old;
    f64        t;

    if (((car_get_surface_flags(p->car_index) >> 29) & 1) == 0) {
        p->timer = 1;
    }
    car_get_pos(p->car_index, &car_pos);
    car_get_body_mtx(p->car_index, &mtx);
    p->vel.x *= 0.98;
    p->vel.y *= 0.98;
    p->vel.z *= 0.98;
    psvec_add(&p->per_type_vec_a, &p->vel, &p->per_type_vec_a);
    mathutil_mtxA_set_3x3(&mtx);
    a = car_pos.x;
    b = car_pos.y;
    c = car_pos.z;
    mtx_set_translate((void *)LC_BASE, a, b, c);
    mathutil_mtxA_tf_point(&p->per_type_vec_a, &p->pos);
    old = p->scale;
    t = 0.02 * (p->scale_target - old);
    p->scale = old + t;
    t = 0.05 * (1.0 - p->intensity);
    p->intensity = p->intensity + t;
}
/* fzgx:end effect_update_car_dirt */

/* fzgx:begin effect_draw_car_dirt */
void effect_draw_car_dirt(EffectObject *obj) {
    u8 body_mtx[0x30];
    BackgroundQuad buf;
    f32 s;
    void *model;

    model = EFFECT_MODEL(EFFECT_MODEL_36);
    car_get_body_mtx(obj->car_index, body_mtx);
    mathutil_mtxA_from_mtxB_translate((u8 *)obj + 0x3c);
    mathutil_mtxA_mult_right(body_mtx);
    mathutil_mtxA_set_3x3_rotate_y(0);
    mathutil_mtxA_rotate_x(0x4000);
    memset(&buf, 0, sizeof(buf));
    mathutil_mtxA_to_mtx(buf.mtx);
    s = 0.70710677f * obj->scale;
    buf.half_size = s;
    buf.color.bytes[0] = 255.0f * obj->color.x * obj->intensity;
    buf.color.bytes[1] = 255.0f * obj->color.y * obj->intensity;
    buf.color.bytes[2] = 255.0f * obj->color.z * obj->intensity;
    buf.color.bytes[3] = 0xFF;
    buf.cull_radius = s;
    ptclput_add_quad(&buf, model);
}
/* fzgx:end effect_draw_car_dirt */

/* fzgx:begin effect_init_car_bomb_missile */
void effect_init_car_bomb_missile(EffectObject *object) {
    object->intensity = 1.0f;
}
/* fzgx:end effect_init_car_bomb_missile */

/* fzgx:begin effect_exit_car_bomb_missile */
// effect_exit_car_bomb_missile: empty in retail (single blr).

void effect_exit_car_bomb_missile(void) {
}
/* fzgx:end effect_exit_car_bomb_missile */

/* fzgx:begin effect_update_car_bomb_missile */
#define F(p,n) (*(f32 *)((u8 *)(p)+(n)))

#define S(p,n) (*(s16 *)((u8 *)(p)+(n)))

#define U(p,n) (*(u16 *)((u8 *)(p)+(n)))

#define I(p,n) (*(s32 *)((u8 *)(p)+(n)))

#define B(p,n) (*(s8 *)((u8 *)(p)+(n)))

#define V(p,n) (*(Vec3 *)((u8 *)(p)+(n)))

void effect_update_car_bomb_missile(void *effect) {

    u8 spawn[232];
    void *body;
    s16 i;
    u32 unused_word_a,unused_word_b,unused_word_c,unused_word_d,unused_word_e;
    s32 n;
    f32 retain,drag,unused_float_a,unused_float_b,unused_float_c,unused_float_d,brightness,unused_float_e;
    f64 unused_double_a,unused_double_b,unused_double_c,unused_double_d;
    retain=1.0f-F(effect,136);
    F(effect,72)=F(effect,72)*retain;
    F(effect,76)=F(effect,76)*retain;
    F(effect,80)=F(effect,80)*retain;
    F(effect,76)+= -0.015;
    psvec_add((u8 *)effect+60,(u8 *)effect+72,(u8 *)effect+60);
    drag=F(effect,136);
    F(effect,136)=drag+(0.03f*(F(effect,140)-drag));
    if(I(effect,16)<40) F(effect,180)=(F(effect,180)*(I(effect,16)/40.0f));
    n=I(effect,16);
    if(n<40) {
        /* the fade factor is re-spelled per component: MWCC CSEs the register-only expression */
        F(effect,28)*=1.0f-(1.0f+(-0.025f*n));
        F(effect,32)*=1.0f-(1.0f+(-0.025f*n));
        F(effect,36)*=1.0f-(1.0f+(-0.025f*n));
    }
    body=car_get_body(S(effect,24));
    memset(spawn,0,232);
    S(spawn,24)=S(effect,24);
    S(spawn,12)=36;
    U(spawn,26)=0xFFFF;
    ((EffectObject *)spawn)->model = EFFECT_MODEL(EFFECT_MODEL_41);
    for(i=1;i>0;i--) {
        V(spawn,60)=V(effect,60);
        V(spawn,72)=V(effect,72);
        I(spawn,16)=(F(effect,180)*(60.0f*(0.5f+(0.2f*EFFECT_RAND01()))));
        F(spawn,72)*=0.9f;
        F(spawn,76)*=0.9f;
        F(spawn,80)*=0.9f;
        F(spawn,60)-=F(spawn,72);
        F(spawn,64)-=F(spawn,76);
        F(spawn,68)-=F(spawn,80);
        F(spawn,40)=F(effect,40)*(F(effect,180)*(0.3f+(0.2f*EFFECT_RAND01())));
        F(spawn,44)=F(effect,40)*(F(effect,180)*(10.0+(5.0f*EFFECT_RAND01())));
        brightness=0.8f+(0.2f*EFFECT_RAND01());
        F(spawn,28)=(255.0f*(0.5f*(1.0f+brightness)))/255.0f;
        F(spawn,32)=(224.0f*brightness)/255.0f;
        F(spawn,36)=(176.0f*brightness)/255.0f;
        F(spawn,136)=0.003*EFFECT_RAND01();
        F(spawn,140)=0.02f;
        S(spawn,172)=364;
        if(B(body,1141)!=-1) effect_spawn_for_car_pool2((EffectObject *)spawn);
        else effect_spawn_for_car(spawn);
    }
}
#undef F
#undef S
#undef U
#undef I
#undef B
#undef V
/* fzgx:end effect_update_car_bomb_missile */

/* fzgx:begin effect_draw_car_bomb_missile */
#include "mathutil_lc.h"
void effect_draw_car_bomb_missile(EffectObject *effect)
{
	Vec3 v;
	BackgroundQuad buf;
	VecObj o;
	f32 a;
	f32 d;
	f32 s;
	void *g;
	EffectObject *t = effect;

	g = EFFECT_MODEL(EFFECT_MODEL_10);
	a = 0.3f * t->intensity;
	mathutil_mtxA_from_mtxB_translate(&t->pos);
	mathutil_mtxA_set_3x3_identity();
	psvec_set(&v, mathutilData->mtxA[2][3], mathutilData->mtxA[1][3], mathutilData->mtxA[0][3]);
	d = mathutil_sqrt(mathutil_sum_of_sq_3(v.x, v.y, v.z));
	if (d > 0.1f + a) {
		mathutil_mtxA_to_mtx(&o);
		mathutil_mtxA_from_scale_uniform((d - a) / d);
		mathutil_mtxA_mult_right(&o);
	}
	memset(&buf, 0, sizeof(buf));
	mathutil_mtxA_to_mtx(buf.mtx);
	s = 0.70710677f * a;
	buf.half_size = s;
	buf.color.bytes[0] = (255.0f * t->color.x);
	buf.color.bytes[1] = (255.0f * t->color.y);
	buf.color.bytes[2] = (255.0f * t->color.z);
	buf.color.bytes[3] = 0xFF;
	buf.cull_radius = s;
	ptclput_add_quad(&buf, g);
}
/* fzgx:end effect_draw_car_bomb_missile */

/* fzgx:begin effect_init_car_bomb_missile_smoke */
typedef struct BombMissileSmokeEffect {
    u8 pad_00[0x10];
    s32 timer;
    u8 pad_14[0xAE - 0x14];
    u16 angle;
} BombMissileSmokeEffect;

void effect_init_car_bomb_missile_smoke(u8 *object) {
    BombMissileSmokeEffect *obj = (BombMissileSmokeEffect *)object;
    u32 value;

    if (obj->timer == 0) {
        value = effect_rand_seed * 0x41c64e6d + 0x3039;
        effect_rand_seed = value;
        obj->timer = (s32)(60.0f *
            (0.2f + ((value & 0x7fff8000) >> 16) / 32767.0f));
    }
    obj->angle = 0;
}
/* fzgx:end effect_init_car_bomb_missile_smoke */

/* fzgx:begin effect_update_car_bomb_missile_smoke */
void effect_update_car_bomb_missile_smoke(EffectObject *obj) {
    obj->vel.x *= 0.9f;
    obj->vel.y *= 0.9f;
    obj->vel.z *= 0.9f;
    obj->per_type_short_a *= 0.9f;
    obj->vel.x += 0.001f;
    obj->pos.x += obj->vel.x;
    obj->pos.y += obj->vel.y;
    obj->pos.z += obj->vel.z;
    obj->per_type_short_b += obj->per_type_short_a;
    obj->drag += (0.05f * (obj->drag_target - obj->drag));
    obj->scale += (0.01f * (obj->scale_target - obj->scale));
    if (obj->timer < 0x1e) {
        f32 rate = 0.01f;
        obj->color.x = -obj->color.x * rate;
        obj->color.y = -obj->color.y * rate;
        obj->color.z = -obj->color.z * rate;
    }
}
/* fzgx:end effect_update_car_bomb_missile_smoke */

/* fzgx:begin effect_draw_car_bomb_missile_smoke */
// Queues the draw node when the effect is in view.

void effect_draw_car_bomb_missile_smoke(EffectObject *effect) {
    f32 radius;
    void *entry;
    SmokeDrawNode *node;

    radius = effect->scale / 1e+01f;
    mathutil_mtxA_from_mtxB();

    if (test_sphere_in_frustum(&effect->pos, radius) == 0) {
        return;
    }

    entry = ord_tbl_get_entry_for_pos(&effect->pos);
    node = (SmokeDrawNode *)ord_tbl_alloc_node(0xc);
    if (node == 0) {
        return;
    }

    node->callback = (void *)effect_draw_smoke_node;
    node->owner = effect;
    ord_tbl_insert_node( (void **)(entry), (void **)(node));
}
/* fzgx:end effect_draw_car_bomb_missile_smoke */

/* fzgx:begin effect_exit_car_bomb_missile_smoke */
// effect_exit_car_bomb_missile_smoke: empty in retail (single blr).

void effect_exit_car_bomb_missile_smoke(void) {
}
/* fzgx:end effect_exit_car_bomb_missile_smoke */
