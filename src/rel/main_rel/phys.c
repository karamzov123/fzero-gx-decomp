/* Built with -fp_contract off (TU-wide build setting, MWCC's default; SMB1's game code from the same engine builds this way).
 * Retail fuses only the sums of squares, dot products and cross products of the math library's inline-asm kernels. */
#include "game/main_rel/car_types.h"
#include "game/mode.h"
#include "rel/main_rel/course_background.h"
#include "game/scene_models.h"
#include "game/pad_state.h"
#include "rel/main_rel/camera_view.h"
#include "rel/main_rel/objput_api.h"
#include "rel/main_rel/sound_se.h"
#include "rel/main_rel/frustum.h"
#include "dolphin/gx/GXFunc.h"
#include "dol/gxutil.h"
#include "font.h"
#include "dol/mathutil.h"
#include "dol/mem_util.h"
#include "msl/string.h"
#include "msl/stdio.h"
#include "rel/main_rel/heap.h"
#include "types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/background_curve.h"
#include "game/pad.h"
#include "rel/main_rel/phys.h"
#include "psvec.h"
#include "rel/main_rel/bg_for.h"
#include "rel/main_rel/spline.h"
#include "mathutil_lc.h"
#include "mathutil_mtxA_get_translate_cols.h"
#include "ppc_intrinsics.h"
#include "rel/main_rel/car_test.h"
#include "game/vec3.h"
#include "game/main_rel/phys_types.h"
#include "dol/av_model.h"
#include "mathutil_vec_dot_prod.h"
#include "mathutil_vec_cross_prod.h"
#include "mathutil.h"
#include "mathutil_sum_of_sq_2.h"
#include "mathutil_dot_3.h"
#include "mathutil_mtxA_get_translate_vec.h"
#include "font_color.h"
#include "rel/main_rel/perspective.h"
#include "rel/main_rel/screen.h"
#include "rel/main_rel/background_api.h"
#include "rel/main_rel/sound_api.h"
#include "rel/main_rel/screen_effect_api.h"
#include "rel/main_rel/avline_api.h"


typedef float f32;

typedef signed short s16;


typedef unsigned char u8;

typedef unsigned long long u64;

typedef unsigned short u16;


struct PhysRandSeed {
    u32 seed;
};



typedef struct {
    u8 pad_0[0x8];
    f32 pers;
    f32 asp;
} Camera;


typedef struct {
    f32 x, y, z, w;
} PhysAlignQuat;


typedef struct {
    f32 x;
    f32 y;
    f32 z;
} HitPoint;


extern void avline_draw_strip_color(u16, void *, void *);
extern void phys_split_vec(Vec3 *a, Vec3 *b, Vec3 *along, Vec3 *side, f32 along_scale, f32 side_scale);
extern void mathutil_vec_to_euler(const Vec3 *input, s16 *output);
extern void mathutil_mtxA_rotate_z(s32);
extern void mathutil_mtxA_rotate_y(s32);
extern void mathutil_mtxA_rotate_x(s32);
extern void phys_set_obj_alpha(void *base, f32 value);
extern void phys_draw_hit_vecs(PhysObj *);
extern f32 phys_get_obj_alpha(PhysObj *self);
#include "game/game_main.h"
extern void background_draw_object_range(void *objects, u32 first, u32 last, Vec3 *print);
extern s32 test_scaled_sphere_in_frustum(void *center, f32 radius, f32 scale);
extern void objput_draw_model_at_entry(void *obj, s32 index);
extern void debug_text_printf(const char *format, ...);
extern void phys_print_info_at_obj(void *base, Cb print);
extern void phys_print_flags_at_obj(void *obj, Cb print);
extern void phys_print_speed_at_obj(PhysObj *, void (*)(const char *, ...));
extern f32 mathutil_vec_cos_between(Vec3 *a, Vec3 *b);
#ifdef __MWERKS__
extern void mathutil_vec_set_len(f32 scale, Vec3 *a, Vec3 *out);
#else
extern void mathutil_vec_set_len(const f32 *src, f32 *dst, f32 length);
#define mathutil_vec_set_len(scale, src, dst) (mathutil_vec_set_len)((const f32 *)(src), (f32 *)(dst), (scale))
#endif
extern u32 game_rand_seed;
extern void phys_set_obj_rot(void *base, const void *value);
extern void mathutil_quat_from_two_vecs(f32 *quat, Vec3 *from, Vec3 *to);
extern void mathutil_mtxA_from_quat(void *);
extern void sound_play_se_at_pos(u32 sound_id, Vec3 *pos);
extern CarBody *car_get_body(s32 index);
extern void mathutil_mtxA_rigid_inv_tf_vec(Vec3 *, Vec3 *);
extern f32 mathutil_rsqrt(f32);
extern s32 phys_collide_obj_pair(PhysObj *a, PhysObj *b);
extern void mathutil_mtxA_get_3x3(void *);
extern s32 phys_calc_cylinder_end_hit(Vec3 *a, Vec3 *b, void *mtx, Vec3 *point, Vec3 *normal, Vec3 *push, Vec3 *out, f32 radius);
extern void mathutil_vec_lerp(Vec3 *a, Vec3 *b, Vec3 *out, f32 t);
extern void phys_calc_hit_vels(Vec3 *axis, Vec3 *vel_a, Vec3 *vel_b, Vec3 *out_a, Vec3 *out_b, f32 speed_a, f32 speed_b, f32 mass_a, f32 mass_b, f32 restitution, f32 unused);
extern void car_phys_take_damage(CarBody *, f32);
extern u8 * coli_get_state(void);
extern s32 coli_find_nearest_sect(Vec3 *pos, f32 *out_ratio);
extern s32 coli_sweep_course(Vec3 *, Vec3 *, f32 *, HitPoint *, s32, s32 *, u32, void *, void *, void *);
extern s16 phys_calc_cylinder_hit(Vec3 *prev_pos, Vec3 *pos, void *mtx, Vec3 *point, Vec3 *normal, Vec3 *push, Vec3 *out, f32 radius, f32 height);
extern void phys_set_obj_vel(void *object, void *source);
extern void phys_set_obj_scale(void *base, void *value);
extern void phys_set_obj_normal(void *base, const void *value);
extern void phys_set_obj_restitution(void *base, f32 value);
extern void phys_set_obj_mass(void *base, f32 value);
extern void phys_set_obj_static_friction(void *base, f32 value);
extern void phys_set_obj_pos(void *base, void *value);
extern void phys_set_obj_force(void *base, void *value);
extern void phys_set_obj_accel(void *base, void *value);
extern void phys_set_obj_ang_vel(void *base, void *value);
extern void phys_set_obj_air_drag(void *, f32);
extern s16 phys_get_obj_count(s16);
extern void * phys_get_obj(s16, s16);
extern void phys_reset_obj(PhysObj *obj, u8 *str);
extern void phys_copy_placements(void);
extern void phys_init_obj(s16 type, s16 index, PhysObj * obj);
extern void phys_place_objs_on_stage(void);
extern void phys_set_obj_flags(void *base, u64 mask);
extern BgCasCoinSpawner *bg_cas_get_coin_spawner(void);
extern void phys_alloc_tables(void);
extern void phys_init_shadow_view(f32, f32);
#include "game/story_progress.h"
extern void C_MTXLightFrustum(f32 (*out)[4], f32 t, f32 b, f32 l, f32 r, f32 n, f32 scaleS, f32 scaleT, f32 transS, f32 transT);
extern void mathutil_mtx_mult(void *, void *, void *);
extern s32 phys_shadow_volumes_view_callback(u32 unused_first_arg, u32 unused_second_arg);
extern void phys_draw_obj(PhysObj *);

extern void sprite_draw_pixels_now(const FontDrawPacket *, u32, u16, u16, void *);
extern void phys_move_obj_by_curves(PhysObj *obj);
extern void phys_land_to_stand(PhysObj *obj, Vec3 *dir);
extern void phys_collide_objs(PhysObj *obj, PhysObj *base, s16 limit);
extern s8 car_get_count(void);
extern s32 phys_collide_car(CarBody *car, PhysObj *obj);
extern s32 phys_collide_stage(PhysObj *obj);
extern void phys_calc_objs(PhysObj *objs, s16 count);
extern void debug_text_set_pos(s16, s16);
extern void phys_test_edit_params(u8 *obj, s16 count);
extern void phys_test_calc_objs(PhysObj *objs, s16 count);
extern u32 bg_common_marker_object_ids[2];
extern s32 mathutil_strn_equal(void *, void *, u32);
extern struct AvModelArchive *stage_get_model_archive(void);
extern AvModelArchive *background_model_archive;
extern struct AvModel *phys_find_archive_model(AvModelArchive *table, const char* string);
extern void phys_find_obj_placed_objects(PhysObj *obj);
#ifdef __MWERKS__
extern void coli_calc_road_frames(f32 ratio, s32 index, void *curve_cache);
#else
extern void coli_calc_road_frames(s32 index, f32 ratio, void *curve_cache);
#define coli_calc_road_frames(t, index, curve_cache) (coli_calc_road_frames)((index), (t), (curve_cache))
#endif
extern s16 phys_get_obj_id(void *base);
extern s16 phys_get_obj_type(void *base);
extern s16 phys_get_obj_sect(PhysObj *self);
extern u32 phys_get_obj_hit_car_mask(void *base);
extern Vec3 *phys_get_obj_pos_ptr(PhysObj *self);
extern Vec3 *phys_get_obj_vel_ptr(PhysObj *self);
extern f32 phys_get_obj_speed(PhysObj *self);
extern Vec3 *phys_get_obj_rot_ptr(PhysObj *self);
extern Vec3 *phys_get_obj_scale_ptr(PhysObj *self);
extern f32 phys_get_obj_restitution(void *base);
extern f32 phys_get_obj_mass(void *base);
extern f32 phys_get_obj_static_friction(void *base);
extern f32 phys_get_obj_kinetic_friction(void *base);
extern void * phys_get_obj_force_ptr(void *base);
extern void * phys_get_obj_accel_ptr(void *base);
extern void * phys_get_obj_ang_vel_ptr(void *base);
extern f32 phys_get_obj_radius(void *base);
extern f32 phys_get_obj_air_drag(void *base);
extern void avline_draw_seg_color(Vec3 *a, Vec3 *b, u8 *c);
extern void phys_test_draw_floor_grid(s16 a, s16 b, f32 w, f32 h);
extern void av_disp_setup_first_material(void *);
extern void av_material_load_sphere_map_mtxs(void);
extern void phys_test_draw_menu(PhysDebugObj *obj);
extern void GXDrawCylinder(u8 numEdges);
extern void *game_camera_get(void);

char *phys_type_names[6] = {"PYLON", "FLAG0", "ROCK", "SROCK", "COIN", "ETANK"};

/* fzgx-tu: phys_draw_hit_vecs */
#include "dolphin/gx/GXStruct.h"

/* The retail .bss of this TU, 0x7AE88..0x7B180, defined once in address order: the six {table pointer, entry
 * count} pairs of the physics tables (explicit-zero scalars, emitted at their definition), then phys_shadow,
 * one 0x294-byte object (flag word + block: retail addresses the block as 7AEB8 + 0x210 etc.) and the 7B14C
 * counters. Both are tentatives: 7AEB8 is placed at its first use (phys_alloc_tables..E3324); 7B14C is unreferenced in this
 * unit and is emitted at the end. */
PhysObj *phys_pylon_objs = NULL;
s16 phys_pylon_count = 0;
PhysObj *phys_flag0_objs = NULL;
s16 phys_flag0_count = 0;
PhysObj *phys_rock_objs = NULL;
s16 phys_rock_count = 0;
PhysObj *phys_srock_objs = NULL;
s16 phys_srock_count = 0;
PhysObj *phys_coin_objs = NULL;
s16 phys_coin_count = 0;
PhysObj *phys_etank_objs = NULL;
s16 phys_etank_count = 0;
s16 phys_test_cannon_state;
Vec3 phys_test_floor_normal;
Vec3 phys_test_cannon_pos;
f32 phys_test_launch_speed;
Vec3 phys_test_launch_vel;
s16 phys_test_floor_angle;
s16 phys_test_obj_count;
s16 phys_test_cannon_angle_z;
s16 phys_test_cannon_angle_y;
PhysShadowState phys_shadow;
/* Plain static helpers defined ahead of every function of the TU: MWCC pools their literals (-1.0f and the
 * unit_sign limits) at the definition, which is where retail has them (pool 0x0..0x13). The calls are inlined and
 * the out-of-line copies are dead-stripped at link (strip_allow.txt). */
static void phys_vec_flip(Vec3 *v) {
    psvec_scale(v, -1.0f, v);
}

static inline f32 clamp_f32(f32 x, f32 lo, f32 hi) {
    return x < lo ? lo : x > hi ? hi : x;
}

/* squared length of a vector */
static inline f32 phys_vec_sq_len(const Vec3 *v) {
    f32 x = v->x;
    f32 y = v->y;
    f32 z = v->z;

    return mathutil_sum_of_sq_3(x, y, z);
}

/* dot product of two vectors whose components are already loaded */
static inline f32 phys_dot(register f32 ax, register f32 ay, register f32 az, register f32 bx, register f32 by, register f32 bz) {
    register f32 dot;

    MATHUTIL_DOT_3(dot, ax, ay, az, bx, by, bz);
    return dot;
}


/* 1 if c is +1, -1 if it is -1 (within one ulp), else 0 */
static s16 unit_sign(f32 c) {
    if (0.9999998807907104f <= c && 1.0000001192092896f >= c) {
        return 1;
    }
    if (-1.0000001192092896f <= c && -0.9999998807907104f >= c) {
        return -1;
    }
    return 0;
}

/* a direction vector shorter than this has no usable angles */
static BOOL phys_dir_tiny(f32 len) {
    return PPC_FABS(len) < 1.1920928955078125e-07;
}

/* draw scale of a direction vector: its length times 5, clamped to 0..5 */
static f32 phys_dir_scale(f32 len) {
    return clamp_f32(5.0f * len, 0.0f, 5.0f);
}

static void phys_draw_color(u32 first) {
    f32 a, b;
    if (first) {
        a = 1.0f;
        b = 0.0f;
        objput_set_add_color(a,b,b,a);
    } else {
        a = 0.0f;
        b = 1.0f;
        objput_set_add_color(a,b,a,b);
    }
}


typedef struct PhysHitVecMtx { f32 m[3][4]; } PhysHitVecMtx;
static inline void matrix_translation(PhysHitVecMtx *m) {
    mathutil_mtxA_get_translate_cols(&mathutilData->mtxA[0][0], &m->m[0][3], &m->m[1][3], &m->m[2][3]);
}
static inline void draw_vec(Vec3 *v, s16 *angles) {
    f32 x;
    f32 y;
    f32 len;
    f32 z;
    f32 scale;
    x = v->x;
    y = v->y;
    z = v->z;
    len = mathutil_sum_of_sq_3(x, y, z);
    len = mathutil_sqrt(len);
    if (!phys_dir_tiny(len)) {
        mathutil_vec_to_euler(v, angles);
        mathutil_mtxA_rotate_z(angles[2]);
        mathutil_mtxA_rotate_y(angles[1]);
        mathutil_mtxA_rotate_x(angles[0]);
        scale = phys_dir_scale(len);
        mathutil_mtxA_scale_xyz(1.0f, 1.0f, scale);
        gxutil_load_pos_nrm_mtxA();
        objput_draw_model_immediate(common_models->entries[7].model);
    }
}

void phys_draw_hit_vecs(PhysObj *obj) {
    u64 flags;
    CarBody *car;
    PhysHitVecMtx obj_mtx;
    PhysHitVecMtx partner_mtx;
    Vec3 partner_view_pos;
    Vec3 obj_view_pos;
    Vec3 partner_pos;
    Vec3 delta1;
    Vec3 delta2;
    Vec3 velocity_across;
    Vec3 velocity_along;
    Vec3 momentum_across;
    Vec3 momentum_along;
    s16 angles1[3];
    s16 angles2[3];
    s16 angles3[3];
    s16 angles4[3];

    if (obj->hit_partner != 0) {
        flags = obj->flags;
        if ((flags & PHYS_HIT_PHYS) != 0) {
            mem_util_copy(&partner_pos, &((PhysObj *)obj->hit_partner)->pos, 12);
        } else if ((flags & PHYS_HIT_CAR) != 0) {
            mem_util_copy(&partner_pos, &((CarBody *)obj->hit_partner)->pos, 12);
        } else {
            return;
        }
        avline_set_line_width(20);
        mathutil_mtxA_from_identity();
        mathutil_mtxA_tf_point(&obj->pos, &obj_view_pos);
        mathutil_mtxA_tf_point(&partner_pos, &partner_view_pos);
        mathutil_mtxA_from_mtxB();
        gxutil_load_pos_nrm_mtxA();
        {
            GXColor color = {0, 255, 0, 255};
            avline_draw_strip_color(2, &obj_view_pos, &color);
        }
        psvec_sub(&partner_pos, &obj->pos, &delta1);
        mathutil_mtx_from_identity(&obj_mtx);
        mathutil_mtxA_from_mtx(&obj->mtx);
        matrix_translation(&obj_mtx);
        mathutil_mtxA_from_mtxB_mult_right(&obj_mtx);
        phys_split_vec(&obj->vel, ((Vec3 *)(&delta1)), ((Vec3 *)(&velocity_along)), ((Vec3 *)(&velocity_across)),
                   obj->speed, obj->speed);
        mathutil_mtxA_push();
        phys_draw_color(1);
        draw_vec(&velocity_along, angles1);
        mathutil_mtxA_pop();
        phys_draw_color(0);
        draw_vec(&velocity_across, angles2);
        objput_set_add_color(0.0f, 0.0f, 0.0f, 0.0f);
        if ((obj->flags & PHYS_HIT_CAR) != 0) {
            car = obj->hit_partner;
            psvec_sub(&partner_pos, &obj->pos, &delta2);
            mathutil_mtx_from_identity(&partner_mtx);
            mathutil_mtxA_from_mtx(car->mtx);
            matrix_translation(&partner_mtx);
            mathutil_mtxA_from_mtxB_mult_right(&partner_mtx);
            phys_split_vec(&car->momentum, ((Vec3 *)(&delta2)), ((Vec3 *)(&momentum_along)), ((Vec3 *)(&momentum_across)), car->speed, car->speed);
            mathutil_mtxA_push();
            phys_draw_color(1);
            draw_vec(&momentum_along, angles3);
            mathutil_mtxA_pop();
            phys_draw_color(0);
            draw_vec(&momentum_across, angles4);
            objput_set_add_color(0.0f, 0.0f, 0.0f, 0.0f);
        }
    }
}

void phys_draw_obj_vecs(PhysObj *obj) {
    DDMtx matrix;
    s16 angle1[3];
    s16 angle2[3];
    s16 angle3[3];
    f32 magnitude;
    f32 scale;
    phys_set_obj_alpha(obj, 0.0f);
    if (obj->id > 100) return;
    mathutil_mtx_from_identity(&matrix);
    mathutil_mtxA_from_mtx(&obj->mtx);
    mathutil_mtxA_get_translate_cols(&mathutilData->mtxA[0][0], &matrix.m[0][3], &matrix.m[1][3], &matrix.m[2][3]);
    mathutil_mtxA_from_mtxB_mult_right(&matrix);
    magnitude = obj->speed;
    if (!phys_dir_tiny(magnitude)) {
        mathutil_vec_to_euler(&obj->vel, angle1);
        mathutil_mtxA_rotate_z(angle1[2]);
        mathutil_mtxA_rotate_y(angle1[1]);
        mathutil_mtxA_rotate_x(angle1[0]);
        scale = phys_dir_scale(magnitude);
        mathutil_mtxA_scale_xyz(1.0f, 1.0f, scale);
        gxutil_load_pos_nrm_mtxA();
        objput_draw_model_immediate(common_models->entries[7].model);
    }
    objput_set_add_color(1.0f, 1.0f, 0.0f, 1.0f);
    mathutil_mtxA_from_mtxB_mult_right(&matrix);
    {
        f32 sum;
        f32 z;
        f32 y;
        f32 x;
        x = obj->force.x;
        y = obj->force.y;
        z = obj->force.z;
        sum = mathutil_sum_of_sq_3(x, y, z);
        magnitude = mathutil_sqrt(sum);
    }
    if (!phys_dir_tiny(magnitude)) {
        mathutil_vec_to_euler(&obj->force, angle2);
        mathutil_mtxA_rotate_z(angle2[2]);
        mathutil_mtxA_rotate_y(angle2[1]);
        mathutil_mtxA_rotate_x(angle2[0]);
        scale = phys_dir_scale(magnitude);
        mathutil_mtxA_scale_xyz(1.0f, 1.0f, scale);
        gxutil_load_pos_nrm_mtxA();
        objput_draw_model_immediate(common_models->entries[7].model);
    }
    objput_set_add_color(0.0f, 0.0f, 0.0f, 0.0f);
    phys_draw_hit_vecs((PhysObj *)obj);
    mathutil_mtx_from_identity(&matrix);
    mathutil_mtxA_from_mtx(&obj->mtx);
    mathutil_mtxA_get_translate_cols(&mathutilData->mtxA[0][0], &matrix.m[0][3], &matrix.m[1][3], &matrix.m[2][3]);
    mathutil_mtxA_from_mtxB_mult_right(&matrix);
    objput_set_add_color(0.0f, 1.0f, 0.0f, 0.0f);
    {
        f32 sum;
        f32 z;
        f32 y;
        f32 x;
        x = obj->ang_vel.x;
        y = obj->ang_vel.y;
        z = obj->ang_vel.z;
        sum = mathutil_sum_of_sq_3(x, y, z);
        magnitude = mathutil_sqrt(sum);
    }
    if (!phys_dir_tiny(magnitude)) {
        mathutil_vec_to_euler(&obj->ang_vel, angle3);
        mathutil_mtxA_rotate_z(angle3[2]);
        mathutil_mtxA_rotate_y(angle3[1]);
        mathutil_mtxA_rotate_x(angle3[0]);
        scale = phys_dir_scale(magnitude);
        mathutil_mtxA_scale_xyz(1.0f, 1.0f, scale);
        gxutil_load_pos_nrm_mtxA();
        objput_draw_model_immediate(common_models->entries[7].model);
    }
    objput_set_add_color(0.0f, 0.0f, 0.0f, 0.0f);
    mathutil_mtxA_from_mtxB_mult_right(&obj->mtx);
    mathutil_mtxA_translate(&obj->local_hit_point);
    mathutil_mtxA_scale_uniform(0.1f);
    gxutil_load_pos_nrm_mtxA();
    objput_set_alpha(0.5f);
    objput_set_add_color(1.0f, 0.0f, 0.0f, 0.0f);
    objput_draw_model_immediate(common_models->entries[4].model);
    objput_set_add_color(0.0f, 0.0f, 0.0f, 0.0f);
    mathutil_mtx_from_identity(&matrix);
    mathutil_mtxA_from_translate(&obj->stage_hit_pos);
    mathutil_mtxA_to_mtx(&matrix);
    mathutil_mtxA_from_mtxB_mult_right(&matrix);
    mathutil_mtxA_rotate_x(0xC000);
    mathutil_mtxA_scale_uniform(10.0f);
    gxutil_load_pos_nrm_mtxA();
    objput_draw_model_immediate(common_models->entries[5].model);
}

/* fzgx-tu: phys_draw_obj */
#include "game/vec3.h"


#define FLAGS (obj->flags)
#define MAX(a,b) ((a) > (b) ? (a) : (b))



void phys_draw_obj(PhysObj *obj) {
    uintptr_t obj_addr;
    f32 scratch_float;
    f32 blue_alpha;
    f32 green_alpha;
    f32 unit_or_scale;
    CourseObject *placed_objects;
    s16 i;
    CourseObject *placed;
    s32 degrees;
    f32 deg_to_angle;
    f32 alpha;
    union { f64 value; u32 words[2]; } conversion;
    DDMtx mtx;
    DDMtx tempMtx;
    s16 angles[3];
    f32 length;
    obj_addr = (uintptr_t)obj;

    if (obj != 0) {
    if ((FLAGS & PHYS_NODISP) == 0) {
    if ((FLAGS & PHYS_DISPVEC) != 0) {
        phys_draw_obj_vecs((PhysObj *)obj_addr);
    }
    if ((FLAGS & PHYS_CHK_BYCOL) != 0) {
        if ((FLAGS & PHYS_HIT_STG) != 0) {
            scratch_float = 0.0f;
            blue_alpha = 1.0f;
            objput_set_add_color(scratch_float, scratch_float, blue_alpha, blue_alpha);
        }
        if ((FLAGS & PHYS_STABLE) != 0) {
            scratch_float = 1.0f;
            objput_set_add_color(scratch_float, scratch_float, 0.0f, scratch_float);
        }
        if ((FLAGS & PHYS_LAND) != 0) {
            scratch_float = 0.0f;
            green_alpha = 1.0f;
            objput_set_add_color(scratch_float, green_alpha, scratch_float, green_alpha);
        }
        if ((FLAGS & PHYS_LAND2STAND) != 0) {
            unit_or_scale = 1.0f;
            scratch_float = 0.0f;
            objput_set_add_color(scratch_float, unit_or_scale, unit_or_scale, unit_or_scale);
        }
    }
    mathutil_mtxA_from_mtxB_mult_right(&obj->mtx);
    if ((FLAGS & PHYS_OBEY_BG_OP) != 0) {
        placed_objects = stcoli_data->objects;
        placed = &placed_objects[obj->placed_object_index];
        placed->flags &= 0x7FFFFFFF;
        alpha = phys_get_obj_alpha(obj);
        placed->transparency = 1.0f - alpha;
        mathutil_mtxA_from_mtx((Vec3 *)&obj->mtx);
        if (obj->type == PHYS_TYPE_ETANK || obj->type == PHYS_TYPE_FLAG0) {
            degrees = (game_frame_count * 6) % 360;
            deg_to_angle = 182.04444885253906f;
            mathutil_mtxA_rotate_y((deg_to_angle * (u32)degrees));
        }
        mathutil_mtxA_to_mtx(&mtx);
        background_draw_object_range(stcoli_data->objects, obj->placed_object_index, obj->placed_object_index, (Vec3 *)&mtx);
        placed->flags |= 0x80000000;
        for (i = 0; i < 4; i++) {
            if (obj->extra_placed_object_indices[i] != -1) {
                placed = &stcoli_data->objects[obj->extra_placed_object_indices[i]];
                placed->flags &= 0x7FFFFFFF;
                alpha = phys_get_obj_alpha(obj);
                placed->transparency = 1.0f - alpha;
                mathutil_mtxA_from_mtx((Vec3 *)&obj->mtx);
                mathutil_mtxA_to_mtx(&mtx);
                background_draw_object_range(stcoli_data->objects, obj->extra_placed_object_indices[i], obj->extra_placed_object_indices[i], (Vec3 *)&mtx);
                placed->flags |= 0x80000000;
            }
        }
    } else {
        FLAGS |= PHYS_OUTOF_CLIP;
        if (test_scaled_sphere_in_frustum(&obj->model->center, obj->model->radius, MAX(MAX(obj->scale.x, obj->scale.y), obj->scale.z)) != 0) {
            if (phys_get_obj_alpha(obj) != 0.0f) {
                FLAGS &= ~PHYS_OUTOF_CLIP;
                gxutil_load_pos_nrm_mtxA();
                objput_set_alpha(obj->alpha);
                if (*(u32 *)obj == 0) {
                    return;
                }
                if ((FLAGS & PHYS_USE_TRNSL) != 0) {
                    objput_draw_model_at_entry(*(void **)obj, 1);
                } else {
                    objput_draw_model_immediate(*(void **)obj);
                }
            }
        }
    }
    if ((FLAGS & PHYS_COLI_DISP) != 0) {
        mathutil_mtxA_from_mtxB_mult_right(obj->mtx);
        switch (obj->shape) {
        case 1:
            scratch_float = obj->cylinder_radius;
            mathutil_mtxA_scale_xyz(scratch_float, obj->cylinder_height, scratch_float);
            gxutil_load_pos_nrm_mtxA();
            objput_set_alpha(0.5f);
            objput_draw_model_immediate(common_models->entries[3].model);
            break;
        case 0:
        default:
            mathutil_mtxA_scale_uniform(obj->radius);
            gxutil_load_pos_nrm_mtxA();
            objput_set_alpha(0.5f);
            objput_draw_model_immediate(common_models->entries[4].model);
            break;
        }
    }
    if ((FLAGS & PHYS_DISP_NORMAL) != 0) {
        mathutil_mtx_from_identity(&tempMtx);
        mathutil_mtxA_from_mtx((Vec3 *)obj->mtx);
        mathutil_mtxA_get_translate_cols(&mathutilData->mtxA[0][0], &tempMtx.m[0][3], &tempMtx.m[1][3], &tempMtx.m[2][3]);
        mathutil_mtxA_from_mtxB_mult_right(&tempMtx);
        unit_or_scale = 1.0f;
        objput_set_add_color(0.0f, unit_or_scale, unit_or_scale, unit_or_scale);
        length = mathutil_sqrt(phys_vec_sq_len(&obj->normal));
        if (!phys_dir_tiny(length)) {
            mathutil_vec_to_euler((const Vec3 *)&obj->normal, angles);
            mathutil_mtxA_rotate_z(angles[2]);
            mathutil_mtxA_rotate_y(angles[1]);
            mathutil_mtxA_rotate_x(angles[0]);
            unit_or_scale = phys_dir_scale(length);
            scratch_float = 1.0f;
            mathutil_mtxA_scale_xyz(scratch_float, scratch_float, unit_or_scale);
            gxutil_load_pos_nrm_mtxA();
            objput_draw_model_immediate(common_models->entries[7].model);
        }
        scratch_float = 0.0f;
        objput_set_add_color(scratch_float, scratch_float, scratch_float, scratch_float);
    }
    if ((FLAGS & PHYS_INFO) != 0 || (FLAGS & PHYS_ID_SECT_DISP) != 0) {
        phys_print_info_at_obj(obj, debug_text_printf);
    }
    if ((FLAGS & PHYS_FLG_INFO) != 0) {
        phys_print_flags_at_obj(obj, debug_text_printf);
    }
    if ((FLAGS & PHYS_DISP_VELOCITY) != 0) {
        phys_print_speed_at_obj(obj, debug_text_printf);
    }
    scratch_float = 0.0f;
    objput_set_add_color(scratch_float, scratch_float, scratch_float, scratch_float);
    }
    }
}

static inline f32 phys_min1(f32 x) {
    if (x < 1.0f) {
        return x;
    }
    return 1.0f;
}
/* out = (a x b) x b, normalised */
static inline void phys_perp(Vec3 *a, Vec3 *b, Vec3 *out) {
    Vec3 *n = out;

    mathutil_vec_cross_prod(a, b, out);
    mathutil_vec_cross_prod(out, b, out);
    if (phys_vec_sq_len(out) > 0.0f) {
        mathutil_vec_normalize_len(n);
    }
}

/* c = the part of src along the surface, pointing the way src goes, scaled to len */
static inline void phys_deflect(Vec3 *src, Vec3 *up, Vec3 *c, f32 len, f32 side) {
    Vec3 v;

    mem_util_copy(&v, src, 12);
    phys_perp(&v, up, c);
    if (!(mathutil_vec_dot_prod(&v, c) > 0.0f)) {
        phys_vec_flip(c);
    }
    psvec_scale(c, len * side, c);
}

/* The movement step of phys_calc_objs and phys_test_calc_objs: phys_accelerate, phys_land_to_stand, phys_slide, phys_advance. These are plain
 * static functions at this place: retail pools the gravity constant here (0x67C8), long before the two callers, which
 * hold inlined copies. The out-of-line copies are stripped (strip_allow.txt). */
static void phys_accelerate(PhysObj *e) {
    Vec3 f;
    Vec3 s;
    Vec3 g;

    if ((e->flags & PHYS_NOGRAVITY) == 0) {
        psvec_scale(&e->normal, -0.98f / 360.0f * e->mass, &g);
        psvec_add(&e->force, &g, &e->force);
    }
    if (0.0f != e->air_drag && (e->flags & PHYS_NOAIR) == 0) {
        psvec_scale(&e->vel, -e->air_drag, &f);
        psvec_add(&e->force, &f, &e->force);
        psvec_scale(&e->ang_vel, -phys_min1(e->air_drag / e->mass), &s);
        psvec_add(&e->ang_vel, &s, &e->ang_vel);
    }
}

/* friction and deflection along a surface with normal up */
static void phys_slide(PhysObj *e, Vec3 *up) {
    f32 len;
    f32 dot;
    f32 friction;
    f32 side;
    f32 k;
    Vec3 friction_force;
    Vec3 c;

    if ((e->flags & PHYS_LAND) != 0) {
        len = mathutil_sqrt(phys_vec_sq_len(&e->force));
        if ((e->flags & PHYS_STAY) == 0 || 0.0f != len) {
            dot = mathutil_vec_cos_between(&e->force, up);
            if (!(dot > 0.0f)) {
                k = -(((e->flags & PHYS_STAY) != 0) ? e->static_friction : e->kinetic_friction);
                friction = dot * (k * len);
                side = mathutil_sqrt(1.0f - dot * dot);
                phys_deflect(&e->force, up, &c, len, side);
                mem_util_copy(&e->force, &c, 12);
                if ((e->flags & PHYS_STAY) != 0) {
                    mathutil_vec_set_len(-friction, &e->force, &friction_force);
                } else {
                    mathutil_vec_set_len(-friction, &e->vel, &friction_force);
                }
                psvec_add(&friction_force, &e->force, &e->force);
            }
        }
    }
}

static void phys_advance(PhysObj *e) {
    if ((e->flags & PHYS_STOP) == 0) {
        psvec_scale(&e->force, 1.0f / e->mass, &e->accel);
        psvec_add(&e->vel, &e->accel, &e->vel);
    }
}

/* fzgx-tu: phys_split_vec */
void phys_split_vec(Vec3 *a, Vec3 *b, Vec3 *along, Vec3 *side, f32 along_scale, f32 side_scale) {
    Vec3 vec;
    f32 c;
    f32 s;

    c = mathutil_vec_cos_between( (Vec3 *)(a), (Vec3 *)(b));
    s = mathutil_sqrt(1.0f - c * c);
    mem_util_copy(along, b, sizeof(Vec3));
    mathutil_vec_set_len(along_scale * c, (Vec3 *)(along), (Vec3 *)(along));
    mem_util_copy(&vec, a, sizeof(Vec3));
    mathutil_vec_cross_prod(&vec, b, side);
    mathutil_vec_cross_prod(side, b, side);
    if (phys_vec_sq_len(side) > 0.0f) {
        mathutil_vec_normalize_len( (void *)(Vec3 *)(side));
    }
    if (!(mathutil_vec_dot_prod(&vec, side) > 0.0f)) {
        phys_vec_flip(side);
    }
    psvec_scale(side, side_scale * s, side);
}

/* fzgx-tu: phys_bounce_obj */
/* splits a into its parts along and across b, scaled; c and s are the cosine and sine of the angle between them */
static inline void phys_split(Vec3 *a, Vec3 *b, Vec3 *along, Vec3 *side, f32 along_scale, f32 side_scale, f32 c, f32 s) {
    Vec3 pos;

    mem_util_copy(along, b, sizeof(Vec3));
    mathutil_vec_set_len(along_scale * c, along, along);
    mem_util_copy(&pos, a, sizeof(Vec3));
    phys_perp(&pos, b, side);
    if (!(mathutil_vec_dot_prod(&pos, side) > 0.0f)) {
        phys_vec_flip(side);
    }
    psvec_scale(side, side_scale * s, side);
}

/* zeroes v if it is no longer than r; tells whether it did */
static inline BOOL phys_vec_stop(Vec3 *v, f32 r) {
    Vec3 *p;
    if (r < 0.0f) {
        return FALSE;
    }
    p = v;
    if (phys_vec_sq_len(v) <= r * r) {
        mem_util_set(p, 0, sizeof(Vec3));
        return TRUE;
    }
    return FALSE;
}

void phys_bounce_obj(PhysObj *obj, Vec3 *dir, f32 min_speed) {
    Vec3 push;
    Vec3 side;
    f32 s;
    f32 k;
    f32 cos;

    if ((obj->flags & PHYS_LAND) != 0) {
        return;
    }
    cos = mathutil_vec_cos_between(&obj->vel, dir);
    if (cos > 0.0f) {
        return;
    }
    s = mathutil_sqrt(1.0f - cos * cos);
    k = obj->speed;
    phys_split(&obj->vel, dir, &push, &side, k * -obj->restitution, k, cos, s);
    if (phys_vec_stop(&push, min_speed) == TRUE) {
        obj->flags |= PHYS_LAND;
        if ((obj->flags & PHYS_STABLE) == 0) {
            obj->flags |= PHYS_LAND2STAND;
        }
    }
    psvec_add(&push, &side, &obj->vel);
    psvec_scale(&obj->ang_vel, 1.0f - obj->static_friction, &obj->ang_vel);
}

/* fzgx-tu: phys_land_to_stand */
static inline s16 phys_sign_with_epsilon(f32 v) {
    if (v < -1.1920929e-07f) {
        return -1;
    } else if (v > 1.1920929e-07f) {
        return 1;
    }
    return 0;
}

void phys_land_to_stand(PhysObj *obj, Vec3 *dir) {
    Vec3 out;
    Vec3 up = { 0.0f, 1.0f, 0.0f };

    if ((obj->flags & PHYS_LAND2STAND) == 0) {
        return;
    }
    switch (obj->shape) {
    case 1:
        if ((obj->flags & PHYS_OUTOF_CLIP) != 0) {
            Vec3 axisA = { 0.0f, 1.0f, 0.0f };
            Vec3 axisB = { 1.0f, 0.0f, 0.0f };
            Vec3 rot;
            PhysAlignQuat quat;
            BgForMatrixAngles angles;
            u32 seed;

            mathutil_mtxA_from_mtx(obj->mtx);
            seed = game_rand_seed * 0x676A4B6B + 0x33CB;
            game_rand_seed = seed;
            if ((s32)((seed >> 16) & 0x7FFF) % 2 != 0) {
                mathutil_mtxA_tf_vec(&axisA, &axisA);
                mathutil_vec_normalize_len( (void *)((Vec3 *)(&axisA)));
                mem_util_copy(&out, &axisA, sizeof(Vec3));
            } else {
                mathutil_mtxA_tf_vec(&axisB, &axisB);
                mathutil_vec_normalize_len( (void *)((Vec3 *)(&axisB)));
                mem_util_copy(&out, &axisB, sizeof(Vec3));
            }
            mathutil_quat_from_two_vecs( (f32 *)(PhysAlignQuat *)(&quat), (Vec3 *)(&out), (Vec3 *)(dir));
            mathutil_mtxA_from_quat( (void *)(PhysAlignQuat *)(&quat));
            mathutil_mtxA_to_euler_zyx(&angles);
            rot.x = 9.58738e-05f * angles.angle_x;
            rot.y = 9.58738e-05f * angles.angle_y;
            rot.z = 9.58738e-05f * angles.angle_z;
            phys_set_obj_rot(obj, &rot);
        } else {
            Vec3 side[1];
            Vec3 top[1];
            Vec3 base[1];
            Vec3 hit_dir[1];
            Vec3 normal[1];
            Vec3 rot;
            PhysAlignQuat quat;
            BgForMatrixAngles angles;
            s32 same;
            f32 d;

            same = 0;
            top[0].y = 1.5f * obj->local_hit_point.y;
            top[0].x = top[0].z = 0.0f;
            if (obj->local_hit_point.x == 0.0f && obj->local_hit_point.y == 0.0f && obj->local_hit_point.z == 0.0f) {
                return;
            }
            mathutil_mtxA_from_mtx(obj->mtx);
            mathutil_mtxA_tf_point(top, top);
            mathutil_mtxA_tf_point(&obj->local_hit_point, base);
            mathutil_mtxA_tf_vec(&obj->local_hit_point, hit_dir);
            mathutil_mtxA_tf_vec(&up, &up);
            mathutil_vec_normalize_len( (void *)((Vec3 *)(&up)));
            mathutil_vec_cross_prod(hit_dir, dir, side);
            mathutil_vec_cross_prod(side, dir, normal);
            d = -mathutil_vec_dot_prod(normal, base);
            if (phys_sign_with_epsilon((d + mathutil_vec_dot_prod(normal, top)) * (d + mathutil_vec_dot_prod(normal, &obj->pos))) > 0) {
                same = 1;
            }
            if (same == 1) {
                mem_util_copy(&out, &up, sizeof(Vec3));
            } else {
                mathutil_vec_cross_prod(side, &up, &out);
                mathutil_vec_normalize_len( (void *)((Vec3 *)(&out)));
            }
            if (mathutil_vec_dot_prod(dir, &out) < 0.0f) {
                phys_vec_flip(&out);
            }
            mathutil_quat_from_two_vecs( (f32 *)(PhysAlignQuat *)(&quat), (Vec3 *)(&out), (Vec3 *)(dir));
            mathutil_mtxA_from_quat( (void *)(PhysAlignQuat *)(&quat));
            mathutil_mtxA_to_euler_zyx(&angles);
            rot.x = 9.58738e-05f * angles.angle_x;
            rot.y = 9.58738e-05f * angles.angle_y;
            rot.z = 9.58738e-05f * angles.angle_z;
            psvec_scale(&rot, 0.1f, &obj->ang_vel);
        }
        break;
    }
}

/* fzgx-tu: phys_move_obj_by_curves */
static inline f32 phys_vec_distance_sq(Vec3 *a, Vec3 *b) {
    f32 x = a->x, y = a->y, z = a->z;

    x -= b->x;
    y -= b->y;
    z -= b->z;
    return mathutil_sum_of_sq_3(x, y, z);
}

void phys_move_obj_by_curves(PhysObj *obj) {
    BackgroundCurve *curves = obj->curves;
    f32 slope_delta;
    f32 slope;
    f32 next_slope;
    f32 dist_sq;
    f32 time = obj->curve_frame / 60.0f;
    f32 next;
    void *player_car;
    BgForMatrixAngles angles;
    if (obj->curve_frame < 0) time = 0.0f;
    mathutil_mtxA_push();
    mathutil_mtxA_from_translate(obj->curve_base_pos);
    mathutil_mtxA_rotate_z((182.04444885253906f * obj->curve_base_rot->z));
    mathutil_mtxA_rotate_y((182.04444885253906f * obj->curve_base_rot->y));
    mathutil_mtxA_rotate_x((182.04444885253906f * obj->curve_base_rot->x));
    mathutil_mtxA_translate_xyz(bg_curve_eval(time, curves[3].count, curves[3].keys), bg_curve_eval(time, curves[4].count, curves[4].keys), bg_curve_eval(time, curves[5].count, curves[5].keys));
    mathutil_mtxA_rotate_z((182.04444885253906f * bg_curve_eval(time, curves[2].count, curves[2].keys)));
    mathutil_mtxA_rotate_y((182.04444885253906f * bg_curve_eval(time, curves[1].count, curves[1].keys)));
    mathutil_mtxA_rotate_x((182.04444885253906f * bg_curve_eval(time, curves[0].count, curves[0].keys)));
    psvec_set(&obj->pos, mathutilData->mtxA[2][3], mathutilData->mtxA[1][3], mathutilData->mtxA[0][3]);
    mathutil_mtxA_to_euler_zyx(&angles);
    obj->rot.x = 9.58738019107841e-05f * angles.angle_x;
    obj->rot.y = 9.58738019107841e-05f * angles.angle_y;
    obj->rot.z = 9.58738019107841e-05f * angles.angle_z;
    mathutil_mtxA_pop();
    if ((obj->flags & PHYS_STOP) == 0) obj->curve_frame++;
    if (mode_current == MD_STORY && obj->type == PHYS_TYPE_ROCK) {
        next = obj->curve_frame / 60.0f;
        slope = bg_curve_eval_slope(time, curves[4].count, curves[4].keys);
        next_slope = bg_curve_eval_slope(next, curves[4].count, curves[4].keys);
        if (slope < next_slope) {
            player_car = car_get_body(0);
            dist_sq = phys_vec_distance_sq(&((CarBody *)player_car)->pos, &obj->pos);
            if (dist_sq < 1000000.0f) {
                slope_delta = next_slope-slope;
                if (slope_delta > 5.0f && dist_sq < 250000.0f) {
                    if (obj->scale.x > 20.0f) sound_play_se_at_pos(0xA90A0300, &obj->pos);
                    else sound_play_se_at_pos(0xA90A0100, &obj->pos);
                } else {
                    if (slope_delta > 5.0f && obj->scale.x > 20.0f) sound_play_se_at_pos(0xA90A0200, &obj->pos);
                    else sound_play_se_at_pos(0xA90A0000, &obj->pos);
                }
            }
        }
    }
}


/* fzgx-tu: phys_calc_cylinder_end_hit */
/* signed distance of p from the plane through point */
static inline f32 plane_dist(Vec3 *p, Vec3 *point, Vec3 *normal) {
    Vec3 d;
    psvec_sub(p, point, &d);
    return mathutil_vec_dot_prod(&d, normal);
}

static inline f32 xz_sq(Vec3 *v) {
    return mathutil_sum_of_sq_2(v->x, v->z);
}

s32 phys_calc_cylinder_end_hit(Vec3 *a, Vec3 *b, void *mtx, Vec3 *point, Vec3 *normal, Vec3 *push, Vec3 *out, f32 radius) {
    Vec3 axis = {0.0f, 1.0f, 0.0f}; /* unused; retail keeps its image. REVIEW NOTE: the name is inferred */
    Vec3 up = {0.0f, 1.0f, 0.0f};
    Vec3 nrm;
    Vec3 npt;
    Vec3 pos;
    f32 ofs;
    f32 side;
    f32 dist;
    f32 d;
    f32 reach;
    s16 sign;

    mem_util_set(out, 0, 12);
    {
        register f32 px, py, pz;
        register f32 nx, ny, nz;
        register f32 ax, ay, az;
        register f32 bx, by, bz;
        register f32 dot_point, dot_a, dot_b;

        nx = normal->x;
        ny = normal->y;
        nz = normal->z;
        px = point->x;
        py = point->y;
        pz = point->z;
        ax = a->x;
        ay = a->y;
        az = a->z;
        bx = b->x;
        by = b->y;
        bz = b->z;
        MATHUTIL_DOT_3(dot_point, nx, ny, nz, px, py, pz);
        MATHUTIL_DOT_3(dot_a, nx, ny, nz, ax, ay, az);
        MATHUTIL_DOT_3(dot_b, nx, ny, nz, bx, by, bz);
        ofs = -dot_point;
        side = (ofs + dot_a) * (ofs + dot_b);
    }
    if (side < -0.01f) {
        sign = -1;
    } else if (side > 0.01f) {
        sign = 1;
    } else {
        sign = 0;
    }
    dist = plane_dist(b, point, normal);
    mathutil_mtxA_from_mtx(mtx);
    mathutil_mtxA_rigid_inv_tf_vec(normal, &nrm);
    if (unit_sign(mathutil_vec_cos_between( ((Vec3 *)(&nrm)), ((Vec3 *)(&up))))) {
        /* floor or ceiling */
        if (sign > 0) {
            return 0;
        }
        mathutil_vec_set_len(-1.01f * dist, ((Vec3 *)(normal)), ((Vec3 *)(push)));
        return 1;
    }
    mathutil_mtxA_rigid_inv_tf_point( (void *)((Vec3 *)(point)), (void *)((Vec3 *)(&npt)));
    if (sign >= 0) {
        if (dist > radius) {
            return 0;
        }
        d = -mathutil_vec_dot_prod(&nrm, &npt);
        reach = PPC_FABS(d) * mathutil_rsqrt(xz_sq(&nrm));
        if (reach > radius) {
            return 0;
        }
        nrm.y = 0.0f;
        mathutil_vec_normalize_len( (void *)((Vec3 *)(&nrm)));
        psvec_scale(&nrm, radius, out);
        if (d * (nrm.x * out->x + nrm.z * out->z - d) > 0.0f) {
            phys_vec_flip(out);
        }
        mathutil_mtxA_tf_vec( (void *)(Vec3 *)(out), (void *)(Vec3 *)(&pos));
        psvec_scale(normal, 0.0001f * plane_dist(&pos, point, normal), push);
    } else {
        f32 cross_d;
        cross_d = -mathutil_vec_dot_prod(&nrm, &npt);
        reach = PPC_FABS(cross_d) * mathutil_rsqrt(xz_sq(&nrm));
        nrm.y = 0.0f;
        mathutil_vec_normalize_len( (void *)((Vec3 *)(&nrm)));
        psvec_scale(&nrm, radius, out);
        if (reach <= radius) {
            if (cross_d * (nrm.x * out->x + nrm.z * out->z - cross_d) <= 0.0f) {
                phys_vec_flip(out);
            }
        } else {
            phys_vec_flip(out);
        }
        mathutil_mtxA_tf_vec( (void *)(Vec3 *)(out), (void *)(Vec3 *)(&pos));
        psvec_scale(normal, 0.0001f * plane_dist(&pos, point, normal), push);
    }
    return 3;
}


/* fzgx-tu: phys_calc_cylinder_hit */

typedef struct PhysCylinderMtx { f32 m[3][4]; } PhysCylinderMtx;

static inline void phys_calc_plane_push(Vec3 *a, Vec3 *b, Vec3 *normal, Vec3 *push, f32 scale) {
    f32 dist;
    Vec3 d;
    psvec_sub(a, b, &d);
    dist = mathutil_vec_dot_prod(&d, normal);
    mathutil_vec_set_len(scale * dist, normal, push);
}


s16 phys_calc_cylinder_hit(Vec3 *prev_pos, Vec3 *pos, void *mtx, Vec3 *point, Vec3 *normal,
               Vec3 *push, Vec3 *out, f32 radius, f32 height) {
    PhysCylinderMtx mtxB;
    PhysCylinderMtx mtxA;
    Vec3 up = {0.0f, 1.0f, 0.0f};
    Vec3 nrm;
    Vec3 offset_pos;
    Vec3 offset_prev_pos;
    Vec3 off;
    Vec3 lpos;
    Vec3 lprev;
    Vec3 rot;
    Vec3 pt;
    f32 dist;
    f32 boundSquared;
    f32 cosv;
    f32 dd;
    f32 side;
    s16 sign;
    s16 result;

    mathutil_mtxA_from_mtx(mtx);
    boundSquared = mathutil_sum_of_sq_2(radius, height);
    dist = plane_dist(pos, point, normal);
    if (dist * dist > boundSquared) {
        mem_util_set(out, 0, 12);
        return 0;
    }
    mathutil_mtxA_rigid_inv_tf_vec(normal, &nrm);
    cosv = mathutil_vec_cos_between(&up, &nrm);
    if (PPC_FABS(cosv) < 1.1920928955078125e-07) {
        mem_util_set(out, 0, 12);
        mathutil_vec_set_len(-radius, normal, &off);
        psvec_add(prev_pos, &off, &offset_prev_pos);
        psvec_add(pos, &off, &offset_pos);
        {
        register f32 px, py, pz;
        register f32 nx, ny, nz;
        register f32 sx, sy, sz;
        register f32 tx, ty, tz;
        register f32 dotPoint, dot_prev, dot_pos;

        nx = normal->x;
        ny = normal->y;
        nz = normal->z;
        px = point->x;
        py = point->y;
        pz = point->z;
        sx = offset_prev_pos.x;
        sy = offset_prev_pos.y;
        sz = offset_prev_pos.z;
        tx = offset_pos.x;
        ty = offset_pos.y;
        tz = offset_pos.z;
        MATHUTIL_DOT_3(dotPoint, nx, ny, nz, px, py, pz);
        MATHUTIL_DOT_3(dot_prev, nx, ny, nz, sx, sy, sz);
        MATHUTIL_DOT_3(dot_pos, nx, ny, nz, tx, ty, tz);
        dd = -dotPoint;
        side = (dd + dot_prev) * (dd + dot_pos);
        }
        if (side < -1.1920928955078125e-07f) {
            sign = -1;
        } else if (side > 1.1920928955078125e-07f) {
            sign = 1;
        } else {
            sign = 0;
        }
        if (sign > 0) {
            return 0;
        }
        phys_calc_plane_push(&offset_pos, point, normal, push, -1.0099999904632568f);
        mathutil_mtxA_rigid_inv_tf_point(&offset_pos, out);
        return 2;
    }
    height = 0.5f * height;
    mathutil_mtxA_rigid_inv_tf_point(point, &pt);
    mem_util_set(&rot, 0, 12);
    rot.y = height;
    if (cosv > 0.0f) {
        mathutil_mtxA_rotate_x(-0x8000);
    }
    mathutil_mtxA_translate(&rot);
    mathutil_mtxA_to_mtx(&mtxB);
    mathutil_mtxA_get_translate_vec(&mathutilData->mtxA[0][0], &lpos);
    mathutil_mtxA_get_3x3(&mtxA);
    mathutil_mtxA_from_translate(prev_pos);
    mathutil_mtxA_mult_right(&mtxA);
    mathutil_mtxA_translate(&rot);
    mathutil_mtxA_get_translate_vec(&mathutilData->mtxA[0][0], &lprev);
    result = phys_calc_cylinder_end_hit(&lprev, &lpos, &mtxB, point, normal, push, out, radius);
    if (result != 0) {
        mathutil_mtxA_from_identity();
        if (cosv > 0.0f) {
            mathutil_mtxA_rotate_x(-0x8000);
        }
        out->y = height;
        mathutil_mtxA_translate(out);
        mathutil_mtxA_get_translate_vec(&mathutilData->mtxA[0][0], out);
    }
    return result;
}

/* fzgx-tu: phys_calc_hit_vels */
void phys_calc_hit_vels(Vec3 *axis, Vec3 *vel_a, Vec3 *vel_b, Vec3 *out_a, Vec3 *out_b, f32 speed_a, f32 speed_b, f32 mass_a, f32 mass_b, f32 restitution, f32 unused) {
    Vec3 along_b;
    Vec3 along_c;
    Vec3 side_b;
    Vec3 side_c;
    Vec3 dir;
    f32 len_b;
    f32 len_c;
    f32 u; /* declared before t: retail keeps u in f27 above t in f26 */
    f32 t;
    f32 weight;
    Vec3 *src;

    phys_split_vec(vel_a, axis, &along_b, &side_b, speed_a, speed_a);
    phys_split_vec(vel_b, axis, &along_c, &side_c, speed_b, speed_b);
    len_b = mathutil_sqrt(phys_vec_sq_len(&along_b));
    len_c = mathutil_sqrt(phys_vec_sq_len(&along_c));
    weight = 1.0f + restitution;
    t = (len_b * (weight * mass_a) + len_c * (mass_b - mass_a * restitution)) / (mass_a + mass_b);
    u = t + -restitution * (len_b - len_c);
    src = &along_b;
    if (phys_vec_sq_len(src) != 0.0f) {
        mem_util_copy(&dir, src, sizeof(Vec3));
    } else {
        src = &along_c;
        if (phys_vec_sq_len(src) != 0.0f) {
            mem_util_copy(&dir, src, sizeof(Vec3));
        } else {
            mem_util_set(out_a, 0, sizeof(Vec3));
            mem_util_set(out_b, 0, sizeof(Vec3));
            return;
        }
    }
    mathutil_vec_normalize_len( (void *)(Vec3 *)(&dir));
    psvec_scale(&dir, u, &along_b);
    psvec_scale(&dir, t, &along_c);
    psvec_add(&along_b, &side_b, out_a);
    psvec_add(&along_c, &side_c, out_b);
}


/* fzgx-tu: phys_collide_car */
/* local view of one physics object */


#define CLAMP(x, lo, hi) ((x) < (lo) ? (lo) : (x) > (hi) ? (hi) : (x))

static inline BOOL phys_sweep_sphere(Vec3 *start, Vec3 *move, f32 radius, f32 *t) {
    f32 mx, my, mz;
    f32 sx, sy, sz;
    f32 a;
    f32 b;
    f32 c;
    f32 disc;

    mx = move->x;
    my = move->y;
    mz = move->z;
    a = mathutil_sum_of_sq_3(mx, my, mz);
    if (a < 1.1920928955078125e-07f) {
        return FALSE;
    }
    sx = start->x;
    sy = start->y;
    sz = start->z;
    c = mathutil_sum_of_sq_3(sx, sy, sz) - radius * radius;
    b = phys_dot(sx, sy, sz, mx, my, mz);
    disc = b * b - a * c;
    if (disc < 0.0f) {
        return FALSE;
    }
    if (c <= 0.0f) {
        *t = 0.0f;
        return TRUE;
    }
    if (c + (b + (a + b)) > 0.0f) {
        if (b >= 0.0f) {
            return FALSE;
        }
        if (-b >= a) {
            return FALSE;
        }
    }
    *t = -(b + mathutil_sqrt(disc)) / a;
    return TRUE;
}

/* Moves the one whose flags (0x40000, 0x80000) make it give way out of the other along n, or both a little. A machine has no
 * such flags: phys_collide_car passes a constant for it. */
static inline void phys_separate_pair(Vec3 *a, Vec3 *b, u32 fa, u32 fb, Vec3 *n, f32 r) {
    Vec3 push_vec;
    Vec3 push_to_a;
    Vec3 push_to_b;
    u32 sent_a;
    u32 sent_b;

    sent_a = 0;
    sent_b = 0;
    if (((fa & 0x80000ULL) && !(fb & 0x80000ULL)) || (!(fa & 0x40000ULL) && (fb & 0x40000ULL))) {
        sent_a = 1;
    }
    if (((fb & 0x80000ULL) && !(fa & 0x80000ULL)) || (!(fb & 0x40000ULL) && (fa & 0x40000ULL))) {
        sent_b = 1;
    }
    if (sent_b == 1) {
        mathutil_vec_set_len(1.5f * r, n, &push_to_b);
        psvec_add(a, &push_to_b, b);
    } else if (sent_a == 1) {
        mathutil_vec_set_len(-(1.5f * r), n, &push_to_a);
        psvec_add(b, &push_to_a, a);
    } else {
        mathutil_vec_set_len(-(0.01f * r), n, &push_vec);
        psvec_add(a, &push_vec, a);
        psvec_scale(&push_vec, -1.0f, &push_vec);
        psvec_add(b, &push_vec, b);
    }
}

s32 phys_collide_car(CarBody *car, PhysObj *obj) {
    Vec3 out;
    Vec3 d;
    Vec3 car_hit;
    Vec3 obj_hit;
    Vec3 push;
    Vec3 along;
    Vec3 side;
    Vec3 rel_vel;
    Vec3 local;
    Vec3 move;
    Vec3 start;
    f32 side_len;
    f32 len;
    f32 radius;
    f32 mass;
    f32 t;
    f32 spin;
    s32 spin_attack;
    u64 flags;

    mass = car->mass;
    flags = obj->flags;
    if ((flags & PHYS_NOCOLI_CAR) != 0) {
        return 0;
    }
    if ((flags & PHYS_DIF_SECT_OK) == 0) {
        s32 sect = obj->sects[0];
        if (*car->progress->sects > sect + 1 || *car->progress->sects < sect - 1) {
            return 0;
        }
    }
    spin_attack = 0;
    if ((car->flags & 8) && (flags & PHYS_CARHIT_VANISH) != 0) {
        spin_attack = 1;
    }
    radius = 0.99f * obj->radius * obj->scale.x + 2.0f * (spin_attack ? 2.0f : 1.0f);

    psvec_sub(&obj->prev_pos, &car->prev_pos, &start);
    psvec_sub(&obj->pos, &car->pos, &move);
    psvec_sub(&move, &start, &move);
    if (!phys_sweep_sphere(&start, &move, radius, &t)) {
        return 0;
    }
    t = CLAMP(t, -0.0f, 1.0f);
    mathutil_vec_lerp(&obj->prev_pos, &obj->pos, &obj_hit, t);
    mathutil_vec_lerp(&car->prev_pos, &car->pos, &car_hit, t);
    psvec_sub(&car_hit, &obj_hit, &d);
    phys_split_vec(&d, (Vec3 *)&car->ground_normal, &along, &side, radius, radius);
    len = mathutil_sqrt(phys_vec_sq_len(&along));
    side_len = mathutil_sqrt(phys_vec_sq_len(&side));
    psvec_scale(&side, (len + side_len) / side_len, &push);

    if ((obj->flags & PHYS_CARHIT_VANISH) == 0) {
        if ((obj->flags & PHYS_NOSENT) != 0) {
            phys_separate_pair(&obj->pos, &car->pos, (u32)obj->flags, 0x80000, &d, radius);
            mem_util_copy(&d, &d, sizeof(Vec3));
        } else if ((obj->flags & PHYS_SENT) != 0) {
            phys_separate_pair(&obj->pos, &car->pos, (u32)obj->flags, 0x40000, &d, radius);
            psvec_sub(&car->pos, &obj->pos, &d);
        } else {
            mem_util_copy(&obj->pos, &obj_hit, sizeof(Vec3));
            mem_util_copy(&car->pos, &car_hit, sizeof(Vec3));
            phys_separate_pair(&obj->pos, &car->pos, (u32)obj->flags, 0, &d, radius);
        }
    }

    obj->flags |= PHYS_HIT_CAR;
    obj->hit_partner = car;
    obj->hit_car_mask |= 1 << car->index;
    if ((obj->flags & PHYS_CARHIT_VANISH) != 0) {
        if ((car->flags & 0x200) == 0) {
            obj->flags |= (PHYS_NODISP | PHYS_NOCALC | PHYS_GET);
        }
        return 1;
    }
    if ((obj->flags & PHYS_LATE_VANISH) != 0) {
        obj->vanish_start_time = game_frame_count;
    } else {
        obj->flags &= ~PHYS_LAND2STAND;
    }
    switch (obj->type) {
    case PHYS_TYPE_PYLON:
        sound_se_play(0xA9093200);
        break;
    case PHYS_TYPE_SROCK:
        if (car->flags & 0x200) {
            sound_play_car_slot_se(1, 0xA9090400);
        } else {
            sound_play_car_slot_se(0, 0xA9090400);
        }
        break;
    case PHYS_TYPE_ROCK:
        if (car->flags & 0x200) {
            sound_play_car_slot_se(1, 0xA9093100);
        } else {
            sound_play_car_slot_se(0, 0xA9093100);
        }
        break;
    }
    if ((obj->flags & PHYS_NOCOLI_SENT) != 0) {
        return 0;
    }
    if ((obj->flags & PHYS_IGN_UPVEC) != 0) {
        phys_calc_hit_vels( (Vec3 *)(&push), (Vec3 *)(&obj->vel), (Vec3 *)(&car->momentum), (Vec3 *)(&obj->vel), (Vec3 *)(&out), obj->speed, car->speed / 216.0, obj->mass,
                   mass, 1.0f, 0.0f);
    } else {
        phys_calc_hit_vels( (Vec3 *)(&d), (Vec3 *)(&obj->vel), (Vec3 *)(&car->momentum), (Vec3 *)(&obj->vel), (Vec3 *)(&out), obj->speed, car->speed / 216.0, obj->mass,
                   mass, 1.0f, 0.0f);
    }
    if ((obj->flags & PHYS_INFCAR) != 0) {
        if ((obj->flags & PHYS_DMG_CAR) != 0) {
            psvec_scale(&car->momentum, 1.0f / mass, &rel_vel);
            psvec_sub(&rel_vel, &out, &rel_vel);
            car_phys_take_damage(car, 5.0f * mathutil_sqrt(phys_vec_sq_len(&rel_vel)));
        }
        psvec_scale(&out, mass, &car->momentum);
        obj->flags |= PHYS_EFFECT;
        mem_util_copy(&obj->car_momentum_after_hit, &car->momentum, sizeof(Vec3));
    } else {
        spin = 3.1415927410125732 * (4.0 * (car->speed / 216.0)) / 60.0;
        mathutil_mtxA_from_mtx(car->mtx);
        mathutil_mtxA_rigid_inv_tf_point( (void *)(Vec3 *)(&obj->pos), (void *)(Vec3 *)(&local));
        {
            f32 x = local.x;
            spin *= CLAMP(x, -1.0f, 1.0f);
        }
        obj->ang_vel.z = spin;
    }
    return 1;
}


/* fzgx-tu: phys_collide_stage */


s32 phys_collide_stage(PhysObj *obj) {
    Vec3 cur;
    Vec3 prev;
    Vec3 ofs;
    HitPoint hit_normal;
    Vec3 push;
    f32 info;
    f32 t;
    f32 sc;
    f32 scale;
    void *p;
    s32 ret;
    s16 r;
    u32 now;
    u32 dt;

    ret = 0;
    if ((obj->flags & PHYS_NOCOLI_STG) != 0) {
        return 0;
    }
    scale = 1.0099999904632568f * obj->radius;
    sc = scale * obj->scale.y;
    mem_util_copy(&cur, &obj->pos, sizeof(Vec3));
    mem_util_copy(&prev, &obj->prev_pos, sizeof(Vec3));
    mem_util_copy(&ofs, &obj->normal, sizeof(Vec3));
    psvec_scale(&ofs, -sc, &ofs);
    psvec_add(&cur, &ofs, &cur);
    psvec_add(&prev, &ofs, &prev);
    p = ((void *)coli_get_state());
    obj->sects[0] = coli_find_nearest_sect( (Vec3 *)(&cur), &info);
    obj->sects[1] = obj->sects[2] = obj->sects[3] = obj->sects[0];
    switch (obj->shape) {
    case 1:
        if (obj->sects[0] >= 0 &&
            coli_sweep_course(&cur, &prev, &t, &hit_normal, 1, &obj->sects[0],
                       stcoli_data->segments[obj->sects[0]].checkpoint_count, 0, 0, 0) != 0) {
            mem_util_copy(&obj->stage_hit_normal, &hit_normal, sizeof(Vec3));
            mathutil_vec_normalize_len( (void *)(Vec3 *)(&obj->stage_hit_normal));
            if ((obj->flags & PHYS_UPD_LOAD_NRM) != 0) {
                mem_util_copy(&obj->normal, &obj->stage_hit_normal, sizeof(Vec3));
            }
            mathutil_vec_lerp( (Vec3 *)(&prev), (Vec3 *)(&cur), (Vec3 *)(&obj->stage_hit_pos), t);
        }
        r = phys_calc_cylinder_hit( (Vec3 *)(&obj->prev_pos), (Vec3 *)(&obj->pos), (void *)(Vec3 *)(&obj->mtx), (Vec3 *)(&obj->stage_hit_pos), (Vec3 *)(&obj->stage_hit_normal), (Vec3 *)(&push), (Vec3 *)(&obj->local_hit_point),
                       obj->cylinder_radius * obj->scale.x, obj->cylinder_height * obj->scale.y);
        if (r != 0) {
            ret = 1;
            obj->flags |= PHYS_HIT_STG;
            if (r != 3) {
                obj->flags |= PHYS_STABLE;
            }
            psvec_add(&obj->pos, &push, &obj->pos);
            phys_bounce_obj(obj, &obj->stage_hit_normal, 0.05000000074505806f * obj->restitution);
        }
        break;
    case 0:
    default:
        if (obj->sects[0] >= 0 &&
            coli_sweep_course(&cur, &prev, &t, &hit_normal, 5, &obj->sects[0],
                       stcoli_data->segments[obj->sects[0]].checkpoint_count, 0, 0, 0) != 0) {
            if ((((struct { u8 pad_0[0x118]; u32 hit3_flags; } *)p)->hit3_flags & 4) != 0) {
                phys_bounce_obj(obj, (Vec3 *)&hit_normal, 0.05000000074505806f * obj->restitution);
            }
            ret = 1;
            obj->flags |= PHYS_HIT_STG;
            mem_util_copy(&obj->stage_hit_normal, &hit_normal, sizeof(Vec3));
            if ((obj->flags & PHYS_UPD_LOAD_NRM) != 0) {
                mem_util_copy(&obj->normal, &obj->stage_hit_normal, sizeof(Vec3));
            }
            psvec_scale(&ofs, 1.0010000467300415f, &ofs);
            psvec_sub(&cur, &ofs, &cur);
            mem_util_copy(&obj->pos, &cur, sizeof(Vec3));
            phys_bounce_obj(obj, &obj->stage_hit_normal, 0.05000000074505806f * obj->restitution);
        }
        break;
    }
    if ((obj->flags |= PHYS_LATE_VANISH) != 0 && obj->vanish_start_time != -1 && ret != 0) {
        now = game_frame_count;
        dt = now - obj->vanish_start_time;
        if (dt < 360) {
            if (dt < 120) {
                obj->vanish_start_time = now - (obj->vanish_delay - 30);
            } else {
                obj->vanish_start_time = now - (obj->vanish_delay - 120);
            }
        }
    }
    /* Retail tests ret here (an unused cmpwi r30,0 before the return): the
     * original source had a final test of ret whose two paths compile to the
     * same code. */
    if (ret) {
        return ret;
    }
    return ret;
}


/* fzgx-tu: phys_collide_obj_pair */
s32 phys_collide_obj_pair(PhysObj *a, PhysObj *b) {
    Vec3 n;
    Vec3 move;
    Vec3 start;
    f32 r;
    f32 t;

    if ((a->flags & PHYS_NOCOLI_PHYS) != 0 || (b->flags & PHYS_NOCOLI_PHYS) != 0) {
        return 0;
    }
    if ((a->coli_group_mask & b->coli_group_mask) == 0) {
        return 0;
    }

    psvec_sub(&a->prev_pos, &b->prev_pos, &start);
    psvec_sub(&a->pos, &b->pos, &move);
    psvec_sub(&move, &start, &move);
    r = 0.99f * a->radius * a->scale.x + 0.99f * b->radius * b->scale.x;
    if (phys_sweep_sphere(&start, &move, r, &t) == 0) {
        return 0;
    }

    mathutil_vec_lerp( (Vec3 *)(void *)(&a->prev_pos), (Vec3 *)(void *)(&a->pos), (Vec3 *)(void *)(&a->pos), t);
    mathutil_vec_lerp( (Vec3 *)(void *)(&b->prev_pos), (Vec3 *)(void *)(&b->pos), (Vec3 *)(void *)(&b->pos), t);
    psvec_sub(&b->pos, &a->pos, &n);

    phys_separate_pair(&a->pos, &b->pos, (u32)a->flags, (u32)b->flags, &n, r);

    if ((a->flags & PHYS_NOCOLI_SENT) != 0 || (b->flags & PHYS_NOCOLI_SENT) != 0) {
        return 0;
    }
    phys_calc_hit_vels( ((Vec3 *)(void *)(&n)), ((Vec3 *)(void *)(&a->vel)), ((Vec3 *)(void *)(&b->vel)), ((Vec3 *)(void *)(&a->vel)), ((Vec3 *)(void *)(&b->vel)), a->speed, b->speed, a->mass,
               b->mass, 0.5f * (a->restitution + b->restitution), 0.0f);
    a->flags |= PHYS_HIT_PHYS;
    b->flags |= PHYS_HIT_PHYS;
    a->hit_partner = b;
    b->hit_partner = a;
    return 1;
}

/* fzgx-tu: phys_collide_objs */
struct PhysObj;


void phys_collide_objs(PhysObj *obj, PhysObj *base, s16 limit) {
    s16 index;

    if ((obj->flags & PHYS_NOCOLI_PHYS) != 0) {
        return;
    }

    if (obj->type != base->type) {
        index = 0;
    } else {
        index = obj->id + 1;
    }

    while (index < limit) {
        phys_collide_obj_pair( obj, &base[index]);
        index++;
    }
}

/* fzgx-tu: phys_reset_obj */
void phys_reset_obj(PhysObj *obj, u8 *str) {
    while (*str != 0) {
        switch (*str) {
        case 0x65:
            phys_set_obj_restitution(obj, (0.899999976f));
            break;
        case 0x6D:
            phys_set_obj_mass(obj, (1.0f));
            break;
        case 0x75:
            phys_set_obj_static_friction(obj, (0.5f));
            break;
        case 0x6B:
            phys_set_obj_air_drag(obj, (1.0f));
            break;
        case 0x46:
            phys_set_obj_force(obj, 0);
            break;
        case 0x61:
            phys_set_obj_accel(obj, 0);
            break;
        case 0x76:
            phys_set_obj_vel(obj, 0);
            break;
        case 0x70:
            phys_set_obj_pos(obj, 0);
            if ((obj->flags & PHYS_BY_COLIDATA) == 0 && (obj->flags & (PHYS_NODISP | PHYS_NOCALC)) == 0) {
                f32 ten = (10.0f);

                obj->pos.y = ten;
                obj->pos.z = ten * obj->id;
                obj->pos.x = (3.0f) * obj->type;
                mem_util_copy(&obj->prev_pos, &obj->pos, 12);
            }
            break;
        case 0x77:
            phys_set_obj_ang_vel(obj, 0);
            break;
        case 0x72:
            phys_set_obj_rot(obj, 0);
            break;
        case 0x6E:
            phys_set_obj_normal(obj, 0);
            break;
        case 0x66:
            obj->flags = 0;
            break;
        case 0x73:
            phys_set_obj_scale(obj, 0);
            break;
        case 0x74:
            phys_set_obj_alpha(obj, (1.0f));
            break;
        case 0x54:
            obj->age = 0;
            obj->cleared_word = 0;
            obj->curve_frame = 0;
            break;
        }
        str++;
    }
}

u8 phys_reset_letters[0xC] = "FavpwrsnftT";

/* fzgx-tu: phys_alloc_tables */


/* Allocates one physics table and numbers its entries. */
static inline PhysObj *phys_new_table(s16 count, s16 kind) {
    PhysObj *objs;
    s16 i;
    PhysObj *cursor;

    objs = alloc_zeroed_from_heap(__OSCurrHeap, count * sizeof(PhysObj), "phys.c", 0x7b7);
    for (cursor = objs, i = 0; i < count; i++, cursor++) {
        cursor->type = kind;
        cursor->id = i;
    }
    return objs;
}

void phys_alloc_tables(void) {
    PhysObj *objs;

    objs = phys_pylon_objs;
    if (phys_pylon_count != 0 && objs == 0) {
        objs = phys_new_table(phys_pylon_count, 0);
    }
    phys_pylon_objs = objs;
    objs = phys_flag0_objs;
    if (phys_flag0_count != 0 && objs == 0) {
        objs = phys_new_table(phys_flag0_count, 1);
    }
    phys_flag0_objs = objs;
    objs = phys_rock_objs;
    if (phys_rock_count != 0 && objs == 0) {
        objs = phys_new_table(phys_rock_count, 2);
    }
    phys_rock_objs = objs;
    objs = phys_srock_objs;
    if (phys_srock_count != 0 && objs == 0) {
        objs = phys_new_table(phys_srock_count, 3);
    }
    phys_srock_objs = objs;
    objs = phys_coin_objs;
    if (phys_coin_count != 0 && objs == 0) {
        objs = phys_new_table(phys_coin_count, 4);
    }
    phys_coin_objs = objs;
    objs = phys_etank_objs;
    if (phys_etank_count != 0 && objs == 0) {
        objs = phys_new_table(phys_etank_count, 5);
    }
    phys_etank_objs = objs;
}

/* fzgx-tu: phys_find_obj_placed_objects */
typedef struct {
u32 placed_object_index;
u32 skeleton_lap_or_dice_count;
u32 motion_range_count_or_next_cube;
u32 motion_ranges;
u32 ship_count_or_motes_enabled;
u32 win_position_1_y;
u32 win_position_1_z;
u32 win_position_2_x;
u32 rain;
u32 win_position_2_z;
u32 win_position_3_x;
u32 win_position_3_y;
u32 win_position_3_z;
u32 win_position_4_x;
u8 win_position_4_y;
u8 win_position_4_y_byte1;
u8 win_position_4_y_byte2;
u8 win_position_4_y_byte3;
u32 win_position_4_z;
u32 per_course_word_40;
u32 per_course_word_44;
u32 per_course_word_48;
u32 win_object_kind_2;
u32 win_object_kind_3;
u32 win_object_kind_4;
u16 win_object_kind_5_high;
u16 win_object_kind_5_low;
u8 podium_spot_count;
u8 podium_count;
u8 ground_count;
u8 pad_5F[0x1];
u32 podium_spot_object_0;
u8 pad_64[0x10];
u32 podium_object_0;
u8 pad_78[0xC];
u32 podium_object_4;
u32 podium_object_5;
u8 pad_8C[0x4];
u32 podium_object_7;
u8 pad_94[0x18];
u32 podium_object_14;
u32 podium_object_15;
u32 podium_object_16;
u32 podium_object_17;
u32 podium_object_18;
u32 podium_object_19;
u32 ground_object_0;
u32 ground_object_1;
u32 ground_object_2;
u32 ground_object_3;
u32 ground_object_4;
u32 ground_object_5;
u32 ground_object_6;
u32 ground_object_7;
u32 ground_object_8;
u32 ground_object_9;
u32 ground_object_10;
u32 ground_object_11;
u32 ground_object_12;
u32 ground_object_13;
u8 pad_FC[0x8];
u32 ground_object_16;
u8 pad_108[0xC];
u32 win_model_3;
u32 win_model_4;
u32 win_model_0;
u32 win_model_1;
u32 win_model_2;
u8 pad_128[0x24];
u32 per_course_word_14C;
u32 per_course_word_150;
u32 per_course_word_154;
u32 per_course_word_158;
u32 per_course_word_15C;
u32 per_course_word_160;
u32 per_course_word_164;
u32 per_course_word_168;
u32 effect_slot;
u32 dice_model;
u32 per_course_word_174;
u32 per_course_word_178;
u32 per_course_word_17C;
u32 per_course_word_180;
u32 per_course_word_184;
u32 per_course_word_188;
u32 per_course_word_18C;
u32 per_course_word_190;
u32 per_course_word_194;
u32 per_course_word_198;
u8 pad_19C[0x50];
u32 per_course_word_1EC;
u32 per_course_word_1F0;
u32 per_course_word_1F4;
u32 per_course_word_1F8;
u32 per_course_word_1FC;
u32 per_course_word_200;
u32 per_course_word_204;
u32 per_course_word_208;
u32 per_course_word_20C;
u32 per_course_word_210;
u32 per_course_word_214;
u32 per_course_word_218;
u32 per_course_word_21C;
u32 per_course_word_220;
u32 per_course_word_224;
u32 per_course_word_228;
u32 per_course_word_22C;
u32 per_course_word_230;
u32 per_course_word_234;
u32 per_course_word_238;
u8 pad_23C[0xC8];
f32 window_tex_t_0;
u8 pad_308[0xFC];
f32 window_tex2_t_0;
u8 pad_408[0x1C];
u32 comet_model;
u32 path_trail_model;
u32 sky_trail_model;
f32 comet_density;
u8 pad_434[0x28C];
f32 cloud_brightness;
u8 pad_6C4[0x8];
u32 distort_texture;
u32 unread_model_1_textures;
u32 spot_light_count;
u32 spot_light_0_object;
u8 pad_6DC[0x4];
u32 spot_light_0_flags;
u8 pad_6E4[0x2BC];
u32 per_view_words;
u32 per_view_word_1;
u32 per_view_word_2;
u32 per_view_word_3;
u32 per_view_word_4;
u32 per_view_word_5;
u32 per_view_word_6;
u32 per_view_word_7;
u8 pad_9C0[0x130];
f32 unread_radius;
u8 pad_AF4[0xE0];
u32 water_tex;
u32 bg_big_flare_object;
u8 pad_BDC[0x528];
u32 tower_model;
u32 search_part_count;
u8 pad_110C[0x4];
u32 search_main_object;
u8 pad_1114[0x470];
u32 leaf_model;
u32 bg_for_flare_object;
u8 pad_158C[0x320];
u32 bg_big_flare_model;
u8 pad_18B0[0x3A8];
u32 flag_model_a;
u32 flag_model_b;
u8 pad_1C60[0x5FC];
u32 bg_for_flare_model;
u32 green_light_model;
u8 pad_2264[0x4C0];
u32 cube_array_base_address;
u8 pad_2728[0xD63C];
u32 marker_object_id;
} PhysBackgroundWork;
typedef struct {
s16 index;
u8 add_color;
u8 pad_3[0x11];
u32 frame_2;
u8 pad_18[0x4];
f32 frames_f32;
u8 pad_20[0xC];
u32 material_callbacks;
u8 pad_30[0x4];
u32 material_callback_2;
u32 view_hook;
PhysBackgroundWork *work;
u8 pad_40[0x8];
u32 lap_mask;
u32 view_count_mask;
u32 draw_area_mask;
u32 multi_view;
u32 underwater;
u32 car;
u32 view;
u32 ord_entries_halved;
u32 saved_ord_entries;
u32 saved_ord_max;
u8 grid_car_count;
u8 pad_71[0x3];
u32 start_board_active;
u32 grid_mtxs;
u32 grid_model;
u32 board_model;
u8 pad_84[0x4];
u32 view_count;
u32 view_lod;
u8 pad_90[0xC];
f32 anim_time_offset;
u16 difficulty_mask;
u8 pad_A2[0x56];
} PhysBackground;


void phys_find_obj_placed_objects(PhysObj *obj) {
char buf[0x20];
s16 result;
PhysBackgroundWork *state;
s32 i;
CourseObject *entry;
s16 j;
state = ((PhysBackground *)&current_background)->work;
if ((obj->flags & PHYS_OBEY_BG_OP) != 0) {
switch (background_index_by_course[stage_get_course_id()]) {
case 1:
switch (obj->type) {
case PHYS_TYPE_FLAG0:
result = state->placed_object_index;
break;
default:
result = -1;
break;
}
break;
case 13:
switch (obj->type) {
case PHYS_TYPE_COIN:
result = state->placed_object_index;
break;
default:
result = -1;
break;
}
break;
case 6:
switch (obj->type) {
case PHYS_TYPE_ETANK:
result = (s16)state->marker_object_id;
break;
default:
result = -1;
break;
}
break;
default:
result = -1;
break;
}
if (result == -1) {
switch (obj->type) {
case PHYS_TYPE_FLAG0:
result = bg_common_marker_object_ids[0];
break;
case PHYS_TYPE_ETANK:
result = bg_common_marker_object_ids[1];
break;
default:
result = -1;
break;
}
}
if (result == -1) {
obj->extra_placed_object_indices[0] = -1;
obj->extra_placed_object_indices[1] = -1;
obj->extra_placed_object_indices[2] = -1;
obj->extra_placed_object_indices[3] = -1;
switch (obj->type) {
case PHYS_TYPE_ETANK:
strcpy(buf, "LIGS_ENEBALL01");
for (i = 0; i < stcoli_data->object_count; i++) { if (mathutil_strn_equal(stcoli_data->objects[i].models->lods->name, buf, strlen(buf))) { result = i; break; } } ;
strcpy(buf, "LIGS_ENERING01_A_LOD");
for (i = 0; i < stcoli_data->object_count; i++) { if (mathutil_strn_equal(stcoli_data->objects[i].models->lods->name, buf, strlen(buf))) { obj->extra_placed_object_indices[0] = i; break; } } ;
strcpy(buf, "LIGS_ENERING02_A_LOD");
for (i = 0; i < stcoli_data->object_count; i++) { if (mathutil_strn_equal(stcoli_data->objects[i].models->lods->name, buf, strlen(buf))) { obj->extra_placed_object_indices[1] = i; break; } } ;
strcpy(buf, "LIGS_ENERING03_A_LOD");
for (i = 0; i < stcoli_data->object_count; i++) { if (mathutil_strn_equal(stcoli_data->objects[i].models->lods->name, buf, strlen(buf))) { obj->extra_placed_object_indices[2] = i; break; } } ;
break;
case PHYS_TYPE_FLAG0:
strcpy(buf, "POD");
for (i = 0; i < stcoli_data->object_count; i++) { if (mathutil_strn_equal(stcoli_data->objects[i].models->lods->name, buf, strlen(buf))) { result = i; break; } } ;
strcpy(buf, "ENELING01");
for (i = 0; i < stcoli_data->object_count; i++) { if (mathutil_strn_equal(stcoli_data->objects[i].models->lods->name, buf, strlen(buf))) { obj->extra_placed_object_indices[0] = i; break; } } ;
strcpy(buf, "ENELING02");
for (i = 0; i < stcoli_data->object_count; i++) { if (mathutil_strn_equal(stcoli_data->objects[i].models->lods->name, buf, strlen(buf))) { obj->extra_placed_object_indices[1] = i; break; } } ;
strcpy(buf, "ENEFLASH01");
for (i = 0; i < stcoli_data->object_count; i++) { if (mathutil_strn_equal(stcoli_data->objects[i].models->lods->name, buf, strlen(buf))) { obj->extra_placed_object_indices[2] = i; break; } } ;
break;
case PHYS_TYPE_COIN:
strcpy(buf, "COIN");
for (i = 0; i < stcoli_data->object_count; i++) { if (mathutil_strn_equal(stcoli_data->objects[i].models->lods->name, buf, strlen(buf))) { result = i; break; } } ;
break;
}
}
if (result == -1) {
obj->flags &= ~PHYS_OBEY_BG_OP;
} else {
obj->placed_object_index = result;
entry = &stcoli_data->objects[obj->placed_object_index];
switch (obj->type) {
case PHYS_TYPE_COIN:
entry->models->flags |= 0x20;
break;
}
entry->flags |= 0x80000000;
for (j = 0; j < 4; j++) {
if (obj->extra_placed_object_indices[j] != -1) {
stcoli_data->objects[obj->extra_placed_object_indices[j]].flags |= 0x80000000;
}
}
}
}
}

/* fzgx-tu: phys_init_obj */
void phys_init_obj(s16 type, s16 index, PhysObj * obj) {
    s16 obj_type;
    f32 type_radius;
    f32 rock_restitution;
    f32 rock_mass;
    f32 rock_static_friction;
    f32 rock_kinetic_friction;
    f32 rock_air_drag;
    f32 srock_restitution;
    f32 srock_mass;
    f32 srock_static_friction;
    f32 srock_kinetic_friction;
    f32 srock_air_drag;
    u32 seed;
    u32 rand_value;
    s32 step;
    f32 step_f;
    f32 etank_restitution;
    f32 etank_mass;
    f32 etank_friction;
    f32 etank_air_drag;
    struct { u32 a[6]; } radii = {{0x3FE00000, 0x40F00000, 0x3F800000, 0x3F800000, 0x3F800000, 0x40A00000}};
    /* frame */
    AvModelArchive *rock_archive;
    struct AvModel *rock_course_model;
    struct AvModel *rock_background_model;
    AvModelArchive *srock_archive;
    struct AvModel *srock_course_model;
    struct AvModel *srock_background_model;
    /* 2 instruction(s) not lifted: see the ??? markers */
    obj_type = type;
    type_radius = ((f32 *)radii.a)[obj->type];
    obj->radius = type_radius;
    obj->coli_group_mask = (1 << obj->type);
    switch (obj_type) {
    case PHYS_TYPE_PYLON: {
    obj->shape = 0;
    obj->cylinder_radius = obj->radius;
    obj->cylinder_height = 2.0f * obj->radius;
    obj->restitution = 0.5f;
    obj->mass = 1.0f;
    obj->static_friction = 0.9f;
    obj->kinetic_friction = 0.8f;
    obj->air_drag = 0.0016666667f;
    obj->model = 0;
    obj->flags |= PHYS_UPD_LOAD_NRM;
    obj->flags |= PHYS_SENT;
    obj->flags |= PHYS_NOCOLI_PHYS;
    obj->flags |= PHYS_RIVIVE;
    obj->flags |= PHYS_LATE_VANISH;
    obj->vanish_delay = 600;
    obj->vanish_start_time = -1;
    break; }
    case PHYS_TYPE_FLAG0: {
    obj->shape = 0;
    obj->restitution = 0.3f;
    obj->mass = 1.0f;
    obj->static_friction = 0.5f;
    obj->kinetic_friction = 0.5f;
    obj->air_drag = 0.016666668f;
    obj->model = 0;
    obj->flags |= PHYS_CARHIT_VANISH;
    obj->flags |= PHYS_NOGRAVITY;
    obj->flags |= PHYS_NOCOLI_PHYS;
    obj->flags |= PHYS_NOCOLI_STG;
    obj->flags |= PHYS_USE_TRNSL;
    obj->flags |= PHYS_OBEY_BG_OP;
    obj->flags |= PHYS_NOAIR;
    break; }
    case PHYS_TYPE_ROCK: {
    rock_restitution = 0.1f;
    obj->shape = 0;
    rock_mass = 10000000.0f;
    obj->restitution = rock_restitution;
    rock_static_friction = 0.9f;
    obj->mass = rock_mass;
    rock_kinetic_friction = 0.8f;
    obj->static_friction = rock_static_friction;
    rock_air_drag = 0.0016666667f;
    obj->kinetic_friction = rock_kinetic_friction;
    obj->air_drag = rock_air_drag;
    rock_archive = stage_get_model_archive();
    rock_course_model = phys_find_archive_model( rock_archive, "IWA");
    obj->model = rock_course_model;
    if (rock_course_model == 0) {
    rock_background_model = phys_find_archive_model( background_model_archive, "IWA");
    obj->model = rock_background_model;
    if (rock_background_model == 0) {
    obj->model = 0;
    }
    }
    psvec_scale(&obj->scale, 1.0f, &obj->scale);
    obj->flags |= PHYS_UPD_LOAD_NRM;
    obj->flags |= PHYS_INFCAR;
    obj->flags |= PHYS_NOSENT;
    obj->flags |= PHYS_NOGRAVITY;
    obj->flags |= PHYS_NOCOLI_PHYS;
    obj->flags |= PHYS_NOCOLI_STG;
    obj->flags |= PHYS_STOP;
    obj->flags |= PHYS_OBEY_STCOLI;
    obj->flags |= PHYS_IGN_UPVEC;
    obj->flags |= PHYS_DMG_CAR;
    obj->flags |= PHYS_POST_BG;
    obj->flags |= PHYS_USE_SHADOW;
    break; }
    case PHYS_TYPE_SROCK: {
    srock_restitution = 0.1f;
    obj->shape = 0;
    srock_mass = 5000000.0f;
    obj->restitution = srock_restitution;
    srock_static_friction = 0.9f;
    obj->mass = srock_mass;
    srock_kinetic_friction = 0.8f;
    obj->static_friction = srock_static_friction;
    srock_air_drag = 0.0016666667f;
    obj->kinetic_friction = srock_kinetic_friction;
    obj->air_drag = srock_air_drag;
    srock_archive = stage_get_model_archive();
    srock_course_model = phys_find_archive_model( srock_archive, "IWA");
    obj->model = srock_course_model;
    if (srock_course_model == 0) {
    srock_background_model = phys_find_archive_model( background_model_archive, "IWA");
    obj->model = srock_background_model;
    if (srock_background_model == 0) {
    obj->model = 0;
    }
    }
    psvec_scale(&obj->scale, 1.0f, &obj->scale);
    obj->flags |= PHYS_UPD_LOAD_NRM;
    obj->flags |= PHYS_INFCAR;
    obj->flags |= PHYS_NOSENT;
    obj->flags |= PHYS_NOGRAVITY;
    obj->flags |= PHYS_NOCOLI_PHYS;
    obj->flags |= PHYS_NOCOLI_STG;
    obj->flags |= PHYS_STOP;
    obj->flags |= PHYS_OBEY_STCOLI;
    obj->flags |= PHYS_POST_BG;
    break; }
    case PHYS_TYPE_COIN: {
    obj->shape = 0;

    seed = (*((struct PhysRandSeed *)&game_rand_seed)).seed * 0x676A4B6B + 13259;
    rand_value = (seed >> 16) & 0x7FFF;
    (*((struct PhysRandSeed *)&game_rand_seed)).seed = seed;
    step = (s32)rand_value % 6;
    step_f = step;
    obj->restitution = 0.5f + step_f / 10.0f;
    obj->mass = 100.0f;
    obj->static_friction = 0.9f;
    obj->kinetic_friction = 0.8f;
    obj->air_drag = 0.0016666667f;
    obj->model = 0;
    obj->flags |= PHYS_SENT;
    obj->flags |= PHYS_NOCOLI_PHYS;
    obj->flags |= PHYS_NOCOLI_STG;
    obj->flags |= PHYS_OBEY_BG_OP;
    obj->flags |= PHYS_DIF_SECT_OK;
    obj->flags |= PHYS_COLI_P_CAR;
    break; }
    case PHYS_TYPE_ETANK: {
    etank_restitution = 0.3f;
    obj->shape = 0;
    etank_mass = 1.0f;
    obj->restitution = etank_restitution;
    etank_friction = 0.5f;
    obj->mass = etank_mass;
    etank_air_drag = 0.016666668f;
    obj->static_friction = etank_friction;
    obj->kinetic_friction = etank_friction;
    obj->air_drag = etank_air_drag;
    obj->model = 0;
    obj->flags |= PHYS_CARHIT_VANISH;
    obj->flags |= PHYS_NOGRAVITY;
    obj->flags |= PHYS_NOCOLI_PHYS;
    obj->flags |= PHYS_NOCOLI_STG;
    obj->flags |= PHYS_OBEY_BG_OP;
    obj->flags |= PHYS_NOAIR;
    }
    }
    phys_find_obj_placed_objects(obj);
}

/* fzgx-tu: phys_place_objs_on_stage */

typedef struct {
    u8 pad_00[0x54];
    Vec3 pos;
    Vec3 prev_pos;
    u8 pad_6c[0x18];
    f32 radius;
    u8 pad_88[0x18];
    Vec3 home_normal;
    u32 first_home_sect;
    u32 second_home_sect;
    u32 third_home_sect;
    u32 fourth_home_sect;
    u8 pad_bc[0x44];
    s32 first_sect;
    s32 second_sect;
    s32 third_sect;
    s32 fourth_sect;
    u8 pad_110[0xC];
    Vec3 stage_hit_normal;
    Vec3 normal;
    u8 pad_134[4];
    u64 flags;
    u32 coli_group_mask;
    u8 pad_144[0x64];
} PhysPlaceObj;


void phys_place_objs_on_stage(void) {
    s16 n;
    PhysPlaceObj *obj;
    s16 j;
    u8 *road_normal;
    PhysPlaceObj *list;
    s16 i;
    s16 *p;
    s16 k;
    f32 ftmp;
    s32 a;
    s32 b;
    s32 c;

    for (i = 0; i < 6; i++) {
        n = phys_get_obj_count(i);
        list = (PhysPlaceObj *)phys_get_obj(i, 0);
        road_normal = coli_get_state() + 0x45c;
        obj = list;
        for (j = 0; j < n; ) {
            a = ((u32)coli_find_nearest_sect( (Vec3 *)(void *)(&obj->pos.x), (f32 *)(void *)(&ftmp)));
            obj->first_sect = a;
            obj->first_home_sect = a;
            b = obj->first_home_sect;
            obj->fourth_home_sect = b;
            obj->third_home_sect = b;
            obj->second_home_sect = b;
            c = obj->first_sect;
            obj->fourth_sect = c;
            obj->third_sect = c;
            obj->second_sect = c;
            if ((obj->flags & PHYS_UPD_LOAD_NRM) != 0) {
                coli_calc_road_frames(ftmp, obj->first_sect, 0);
                mem_util_copy(&obj->normal.x, road_normal, 12);
                mathutil_vec_normalize_len(&obj->normal.x);
                mem_util_copy(&obj->home_normal.x, &obj->normal.x, 12);
            }
            j++;
            obj = obj + 1;
        }
        if (i == 0 && stage_get_course_id() == 6) {
            Vec3 lv = {0.0f, 1.0f, 0.0f};
            s16 arr[80] = {
            262, 2, 88, 166, 88, 166, 88, 166, 88, 166,
            88, 166, 88, 166, 88, 166, 88, 166, 254, 1,
            88, 166, 88, 166, 88, 167, 88, 167, 88, 167,
            88, 167, 88, 167, 88, 167, 90, 168, 92, 168,
            256, 2, 95, 168, 92, 168, 254, 0, 254, 0,
            254, 0, 254, 0, 254, 0, 254, 0, 254, 0,
            254, 0, 254, 0, 254, 0, 258, 2, 2, 259,
            254, 1, 254, 1, 254, 1, 254, 1, 254, 1
        };
            obj = list;
            p = arr;
            for (k = 0; k < n; k++) {
                obj->first_sect = *p;
                c = obj->first_sect;
                obj->fourth_sect = c;
                obj->third_sect = c;
                obj->second_sect = c;
                if (obj->first_sect > 0x50 && obj->first_sect < 0xc8) {
                    f32 neg = -1.0f;
                    psvec_scale(&lv.x, neg, &obj->normal.x);
                    obj->coli_group_mask = 1;
                } else {
                    mem_util_copy(&obj->normal.x, &lv.x, 12);
                    obj->coli_group_mask = 2;
                }
                obj = obj + 1;
                p++;
            }
        }
        obj = list;
        for (j = 0; j < n; j++) {
            if ((obj->flags & PHYS_NOGRAVITY) == 0) {
                Vec3 vtmp;
                psvec_scale(&obj->normal.x, 0.5f * obj->radius, &vtmp.x);
                psvec_add(&obj->pos.x, &vtmp.x, &obj->pos.x);
                psvec_add(&obj->prev_pos.x, &vtmp.x, &obj->prev_pos.x);
            }
            mem_util_copy(&obj->stage_hit_normal.x, &obj->normal.x, 12);
            obj = obj + 1;
        }
    }
}

/* fzgx-tu: phys_copy_placements */


void phys_copy_placements(void) {
    s16 *cp;
    u8 group;
    s16 j;
    s16 angles[3];
    s16 k;
    s16 i;
    s16 type;
    CourseSpawn *rec;
    CourseStoryObject *story;
    PhysObj *obj;
    BackgroundCurve *curves;
    s16 n;
    s16 counts[6];

    n = stcoli_data->spawn_count;
    mem_util_set(counts, 0, sizeof(counts));
    rec = stcoli_data->spawns;
    for (i = 0; i < n; i++, rec++) {
        if (rec->flags & 0x40000000) {
            type = 1;
        } else if (rec->flags & 0x80000000) {
            type = 5;
        } else {
            continue;
        }
        cp = counts;
        obj = ((PhysObj *)phys_get_obj(type, cp[type]));
        mem_util_copy(&obj->pos, &rec->pos, 12);
        mem_util_copy(&obj->prev_pos, &rec->pos, 12);
        mem_util_copy(&obj->scale, &rec->scale, 12);
        mem_util_copy(&obj->home_pos, &rec->pos, 12);
        obj->rot.x = 9.58738019107841e-05f * rec->rot_x;
        obj->rot.y = 9.58738019107841e-05f * rec->rot_y;
        obj->rot.z = 9.58738019107841e-05f * rec->rot_z;
        obj->flags |= PHYS_BY_COLIDATA;
        cp[type]++;
    }

    if (stcoli_data->story_object_count > 0) {
        story = stcoli_data->story_objects;
        if (stage_get_course_id() == 37) {
            group = (mode_current == MD_STORY) ? (u8)story_progress.difficulty : 0;
            for (j = 0; j < stcoli_data->story_object_count; j++, story++) {
                if ((story->group & 0xFU) == group) {
                    obj = ((PhysObj *)phys_get_obj(1, counts[1]));
                    mem_util_copy(&obj->pos, &story->pos, 12);
                    mem_util_copy(&obj->prev_pos, &story->pos, 12);
                    mem_util_copy(&obj->scale, &story->scale, 12);
                    obj->rot.x = 0.01745329238474369f * story->rot.x;
                    obj->rot.y = 0.01745329238474369f * story->rot.y;
                    obj->rot.z = 0.01745329238474369f * story->rot.z;
                    obj->flags |= PHYS_BY_COLIDATA;
                    counts[1]++;
                }
            }
        } else {
            mathutil_mtxA_push();
            for (k = 0; k < stcoli_data->story_object_count; k++, story++) {
                obj = ((PhysObj *)phys_get_obj(2, k));
                curves = story->anim;
                obj->placed_object_index = story->group;
                obj->curve_frame = -story->delay * 20;
                obj->curves = curves;
                obj->curve_base_scale = &story->scale;
                obj->curve_base_rot = &story->rot;
                obj->curve_base_pos = &story->pos;
                mathutil_mtxA_from_translate( (void *)(Vec3 *)(&story->pos));
                mathutil_mtxA_rotate_z(182.04444885253906f * story->rot.z);
                mathutil_mtxA_rotate_y(182.04444885253906f * story->rot.y);
                mathutil_mtxA_rotate_x(182.04444885253906f * story->rot.x);
                mathutil_mtxA_translate_xyz(bg_curve_eval(0.0f, curves[3].count, curves[3].keys), bg_curve_eval(0.0f, curves[4].count, curves[4].keys),
                             bg_curve_eval(0.0f, curves[5].count, curves[5].keys));
                mathutil_mtxA_rotate_z(182.04444885253906f * bg_curve_eval(0.0f, curves[2].count, curves[2].keys));
                mathutil_mtxA_rotate_y(182.04444885253906f * bg_curve_eval(0.0f, curves[1].count, curves[1].keys));
                mathutil_mtxA_rotate_x(182.04444885253906f * bg_curve_eval(0.0f, curves[0].count, curves[0].keys));
                obj->scale.x = story->scale.x * story->size.x;
                obj->scale.y = story->scale.y * story->size.y;
                obj->scale.z = story->scale.z * story->size.z;
                /* Locked cache: the current matrix at LC_BASE is not a data symbol. */
                mathutil_mtxA_get_translate_vec(&mathutilData->mtxA[0][0], &obj->pos);
                obj->prev_pos = obj->pos;
                mathutil_mtxA_to_euler_zyx( (BgForMatrixAngles *)(s16 *)(angles));
                obj->rot.x = 9.58738019107841e-05f * angles[0];
                obj->rot.y = 9.58738019107841e-05f * angles[1];
                obj->rot.z = 9.58738019107841e-05f * angles[2];
            }
            mathutil_mtxA_pop();
        }
    }
}

/* REVIEW NOTE: retail holds these nine floats here (0x6970) as one object: -3.0f is not shared with phys_shadow_volumes_view_callback's later
 * -3.0f literal. No code in any region reads them, so what they are for is not known. */
static const f32 phys_pad_1[9] = {-3.0f, 3.0f, -3.0f, 3.0f, 10.0f, 0.5f, 0.5f, 0.5f, 0.5f};

/* fzgx-tu: phys_init */
/* gives every object of one type its course attribute string */
static inline void phys_attr_type(s16 type) {
    s16 j;
    s16 n;
    PhysObj *e;
    u8 *str = phys_reset_letters;

    n = phys_get_obj_count(type);
    e = phys_get_obj(type, 0);
    for (j = 0; j < n; j++, e++) {
        phys_reset_obj(e, str);
    }
}

static inline void phys_attr_all(void) {
    s16 i;

    for (i = 0; i < 6; i++) {
        phys_attr_type(i);
    }
}

static inline void phys_init_all(void) {
    s16 j;
    PhysObj *e;
    s16 n;
    s16 i;

    for (i = 0; i < 6; i++) {
        n = phys_get_obj_count(i);
        e = phys_get_obj(i, 0);
        for (j = 0; j < n; j++, e++) {
            phys_init_obj(i, j, e);
        }
    }
}

/* mode 13 puts group 4 into state 3 */
static inline void phys_hide_casino_coins(void) {
    s16 i;

    switch (background_index_by_course[(s16)stage_get_course_id()]) {
    case 13:
        for (i = 0; i < phys_get_obj_count(4); i++) {
            phys_set_obj_flags(phys_get_obj(4, i), 3);
        }
        break;
    }
}

/* course header +0xA4/+0xA8: the miscellaneous trigger list (0x24 each); counts the entries whose +0x20 top bit is set */
static inline void phys_count_etank_placements(void) {
    s16 i;
    CourseSpawn *trigger;
    s16 n;

    n = stcoli_data->spawn_count;
    phys_etank_count = i = 0;
    trigger = stcoli_data->spawns;
    for (; i < n; i++, trigger++) {
        if (trigger->flags & 0x80000000) {
            phys_etank_count++;
        }
    }
}

/* course header +0xB4/+0xB8: the story object triggers (0x38 each); counts those whose byte +3 low nibble is the
   story selector (.bss 0x9C+1 in story mode, else 0) */
static inline s32 phys_count_story_placements(void) {
    u8 sel;
    s16 i;
    s32 total;
    CourseStoryObject *trigger;
    s32 count;

    trigger = stcoli_data->story_objects;
    sel = mode_current == MD_STORY ? (u8)story_progress.difficulty : 0;
    count = 0;
    total = stcoli_data->story_object_count;
    for (i = 0; i < total; i++, trigger++) {
        if ((u32)(trigger->group & 0xF) == sel) {
            count++;
        }
    }
    return count;
}

void phys_init(void) {
    switch (background_index_by_course[(s16)stage_get_course_id()]) {
    case 13:
        phys_coin_count = bg_cas_get_coin_spawner()->coin_max;
        break;
    }
    phys_count_etank_placements();
    if ((s16)stage_get_course_id() == 37) {
        phys_flag0_count = phys_count_story_placements();
        phys_rock_count = 0;
    } else {
        phys_flag0_count = 0;
        phys_rock_count = stcoli_data->story_object_count;
    }
    phys_alloc_tables();
    phys_attr_all();
    phys_copy_placements();
    phys_init_all();
    phys_place_objs_on_stage();
    phys_hide_casino_coins();
    if (phys_get_obj_count(2) != 0) {
        phys_init_shadow_view(320.0f, 224.0f);
        phys_shadow.flags |= 0x80000000;
    } else {
        phys_shadow.flags &= ~0x80000000;
    }
}

/* fzgx-tu: phys_free */
/* frees the view of the shadow and all six tables */
static inline void phys_free_all(void) {
    PhysObj *pylon_objs;
    PhysObj *flag0_objs;
    PhysObj *rock_objs;
    PhysObj *srock_objs;
    PhysObj *coin_objs;
    PhysObj *etank_objs;
    
    if ((phys_shadow.flags & ~0x7FFFFFFF) != 0) {
    render_view_free_image(&phys_shadow.block.view);
    phys_shadow.flags = (phys_shadow.flags & 0x7FFFFFFF);
    }
    pylon_objs = phys_pylon_objs;
    if (pylon_objs != 0) {
    alloc_free_to_heap(__OSCurrHeap, pylon_objs, "phys.c", 2647);
    phys_pylon_objs = 0;
    phys_pylon_count = 0;
    }
    flag0_objs = phys_flag0_objs;
    if (flag0_objs != 0) {
    alloc_free_to_heap(__OSCurrHeap, flag0_objs, "phys.c", 2648);
    phys_flag0_objs = 0;
    phys_flag0_count = 0;
    }
    rock_objs = phys_rock_objs;
    if (rock_objs != 0) {
    alloc_free_to_heap(__OSCurrHeap, rock_objs, "phys.c", 2649);
    phys_rock_objs = 0;
    phys_rock_count = 0;
    }
    srock_objs = phys_srock_objs;
    if (srock_objs != 0) {
    alloc_free_to_heap(__OSCurrHeap, srock_objs, "phys.c", 2650);
    phys_srock_objs = 0;
    phys_srock_count = 0;
    }
    coin_objs = phys_coin_objs;
    if (coin_objs != 0) {
    alloc_free_to_heap(__OSCurrHeap, coin_objs, "phys.c", 2651);
    phys_coin_objs = 0;
    phys_coin_count = 0;
    }
    etank_objs = phys_etank_objs;
    if (etank_objs != 0) {
    alloc_free_to_heap(__OSCurrHeap, etank_objs, "phys.c", 2652);
    phys_etank_objs = 0;
    phys_etank_count = 0;
    }
}

void phys_free(void) {
    phys_free_all();
}

/* fzgx-tu: phys_restart */
#include "game/main_rel/phys_types.h"
#include "types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/bg_for.h"


void phys_restart(void) {
    phys_attr_all();
    phys_copy_placements();
    phys_init_all();
    phys_place_objs_on_stage();
    phys_hide_casino_coins();
}

/* fzgx-tu: PhysObjDisp */
#include "types.h"
#include "game/pad.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/phys.h"


typedef struct {
    u8 pad_0[0xA];
    s16 type;
    u8 pad_C[0x2];
    s16 placed_object_index;
    u8 pad_10[0x128];
    u64 flags;
    u8 pad_140[0x68];
} PhysEntry;

void PhysObjDisp(void) {
    PhysEntry *entry;
    s16 i;
    s16 group;
    s16 count;

    background_setup_view();
    for (group = 0; group < 6; group++) {
        count = phys_get_obj_count(group);
        entry = (PhysEntry *)phys_get_obj(group, 0);
        if (entry != 0 && entry->type == PHYS_TYPE_COIN &&
            (entry->flags & PHYS_POST_BG) == 0) {
            av_disp_setup_first_material(stcoli_data->objects[entry->placed_object_index].models->lods->model);
            av_material_load_sphere_map_mtxs();
        }
        for (i = 0; i < count; i++, entry++) {
            if ((entry->flags & PHYS_POST_BG) == 0) {
                phys_draw_obj((PhysObj *)entry);
            }
        }
    }
    background_restore_ord_tbl();
}

/* fzgx-tu: PhysObjPostDisp */
#include "game/main_rel/phys_types.h"


void PhysObjPostDisp(void) {

    if (phys_shadow.flags & (1U << 31)) {
        FontDrawPacket packet = sprite_default_packet;
        packet.x = (320.0f);
        packet.y = (240.0f);
        packet.z = (255.0f);
        packet.scale_x *= ((640.0f) / phys_shadow.block.view.texture_width);
        packet.scale_y *= ((480.0f) / phys_shadow.block.view.texture_height);
        if (screen_is_wide()) {
            packet.scale_x *= (1.27058828f);
            packet.scale_y *= (1.27058828f);
        }
        packet.color = (GXColor){0, 0, 0, 0};
        packet.alpha = (0.5f);
        packet.flags = 10;
        sprite_draw_pixels_now(&packet, phys_shadow.block.view.format,
                   phys_shadow.block.view.texture_width, phys_shadow.block.view.texture_height,
                   phys_shadow.block.view.image);
    }

    background_setup_view();
    {
        s16 i;
        for (i = 0; i < 6; i++) {
            s16 count = phys_get_obj_count(i);
            PhysObj *obj = phys_get_obj(i, 0);
            if (obj != NULL && obj->type == PHYS_TYPE_COIN &&
                (obj->flags & PHYS_POST_BG)) {
                CourseObject *arr = stcoli_data->objects;
                av_disp_setup_first_material(arr[obj->placed_object_index].models->lods->model);
                av_material_load_sphere_map_mtxs();
            }
            obj = phys_get_obj(i, 0);
            {
                s16 j;
                for (j = 0; j < count; j++, obj++) {
                    if (obj->flags & PHYS_POST_BG) {
                        phys_draw_obj(obj);
                    }
                }
            }
        }
    }
    background_restore_ord_tbl();
}

/* fzgx-tu: phys_calc_objs */
#include "mathutil_vec_dot_prod.h"
#include "game/main_rel/phys_types.h"
#include "game/vec3.h"
#include "ppc_intrinsics.h"
#include "types.h"
#include "game/pad.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/phys.h"


#include "psvec.h"


/* local view of one physics object (0x1A8 bytes) */

/* local view of a machine */


static inline f32 phys_max0(f32 x) {
    if (x > 0.0f) {
        return x;
    }
    return 0.0f;
}

/* phys_collide_car for each machine against this object; in its own inline, retail's counter zero doubles as the
 * 64-bit mask zero (li r29,0) */
static inline void phys_collide_cars(PhysObj *obj) {
    CarBody *car;
    s16 j;
    s16 n;

    n = car_get_count();
    if ((obj->flags & PHYS_NOCOLI_CAR) != 0) {
        return;
    }
    for (j = 0; j < n; j++) {
        car = car_get_body(j);
        if ((obj->flags & PHYS_COLI_P_CAR) == 0 || car->port != -1) {
            phys_collide_car(car, obj);
        }
    }
}


void phys_calc_objs(PhysObj *objs, s16 count) {
    PhysObj *cur;
    PhysObj *p;
    PhysObj *obj;
    CarBody *car;
    s16 obj_idx;
    s16 i;
    s16 j;
    s32 can_revive;
    Vec3 d;
    Vec3 h;
    Vec3 up;

    if (count <= 0) {
        return;
    }

    for (cur = objs, i = 0; i < count; cur++, i++) {
        cur->hit_car_mask = 0;
        if ((cur->flags & PHYS_NOCALC) == 0) {
            if ((cur->flags & PHYS_HIT_STG) != 0) {
                cur->stage_hit_time = game_frame_count;
            }
            if (game_frame_count - cur->stage_hit_time > 4) {
                cur->flags &= ~PHYS_LAND;
                cur->flags &= ~PHYS_STABLE;
            }
            if ((cur->flags & PHYS_LAND) != 0) {
                cur->land_time = game_frame_count;
            }
            if (game_frame_count - cur->land_time > 4) {
                cur->flags &= ~PHYS_LAND2STAND;
            }
            if ((cur->flags & PHYS_LAND2STAND) == 0) {
                cur->cleared_word = 0;
            }
            cur->flags &= ~(PHYS_HIT_PHYS | PHYS_HIT_STG | PHYS_HIT_CAR);
            cur->hit_partner = 0;
            mem_util_set(&cur->force, 0, 12);
        }
        if ((cur->flags & PHYS_NOCALC) == 0) {
            cur->flags &= ~PHYS_DISPVEC;
            cur->flags &= ~PHYS_DISP_NORMAL;
            cur->flags &= ~PHYS_COLI_DISP;
        }
    }

    for (cur = objs, j = 0; j < count; cur++, j++) {
        if ((cur->flags & PHYS_NOCALC) != 0) {
            continue;
        }
        if ((cur->flags & PHYS_OBEY_STCOLI) != 0) {
            phys_move_obj_by_curves(cur);
        } else if (cur->pos.y < -10000.0f) {
            cur->flags |= (PHYS_NODISP | PHYS_NOCALC);
        } else {
            phys_accelerate(cur);
            phys_land_to_stand(cur, &cur->stage_hit_normal);
            phys_slide(cur, &cur->stage_hit_normal);
            phys_advance(cur);
        }
    }

    for (cur = objs, i = 0; i < count; cur++, i++) {
        if ((cur->flags & PHYS_NOCALC) == 0) {
            phys_collide_objs(cur, objs, count);
        }
    }

    for (p = objs, obj_idx = 0; obj_idx < count; p++, obj_idx++) {
        if ((p->flags & PHYS_NOCALC) != 0) {
            continue;
        }
        phys_collide_cars(p);
    }

    for (cur = objs, obj_idx = 0; obj_idx < count; cur++, obj_idx++) {
        if ((cur->flags & PHYS_NOCALC) == 0) {
            phys_collide_stage(cur);
        }
    }

    for (obj = objs, obj_idx = 0; obj_idx < count; obj++, obj_idx++) {
        if ((obj->flags & PHYS_NOCALC) != 0) {
            continue;
        }
        if ((obj->flags & PHYS_STOP) == 0) {
            mem_util_copy(&obj->prev_pos, &obj->pos, 12);
            obj->speed = mathutil_sqrt(phys_vec_sq_len(&obj->vel));
            if (PPC_FABS(obj->speed) < 1.1920928955078125e-07) {
                obj->flags |= PHYS_STAY;
                phys_set_obj_vel(obj, 0);
            } else {
                obj->flags &= ~PHYS_STAY;
                psvec_add(&obj->pos, &obj->vel, &obj->pos);
            }
            psvec_add(&obj->rot, &obj->ang_vel, &obj->rot);
        }
        if ((obj->flags & PHYS_LATE_VANISH) != 0) {
            if (obj->vanish_start_time != -1) {
                if (game_frame_count - obj->vanish_start_time > obj->vanish_delay) {
                    obj->alpha = phys_max0(obj->alpha - 0.05000000074505806f);
                }
                if (obj->alpha <= 0.0f) {
                    obj->flags |= PHYS_NOCOLI_CAR;
                    can_revive = 1;
                    for (j = 0; j < car_get_count(); j++) {
                        car = car_get_body(j);
                        psvec_sub(&car->pos, &obj->home_pos, &d);
                        if (phys_vec_sq_len(&d) < 22500.0f) {
                            can_revive = 0;
                            break;
                        }
                    }
                    if ((obj->flags & PHYS_RIVIVE) != 0) {
                        if (can_revive == 1) {
                            obj->vanish_start_time = -1;
                            obj->vanish_delay = 600;
                            if ((obj->flags & PHYS_BY_COLIDATA) != 0) {
                                phys_set_obj_pos(obj, &obj->home_pos);
                                phys_set_obj_normal(obj, &obj->home_normal);
                            } else {
                                phys_set_obj_pos(obj, 0);
                                up = (Vec3){0.0f, 1.0f, 0.0f};
                                phys_set_obj_normal(obj, &up);
                            }
                            mem_util_copy(obj->sects, obj->home_sects, 16);
                            phys_reset_obj(obj, (u8 *)"Favwr");
                            if ((obj->flags & PHYS_NOGRAVITY) == 0) {
                                psvec_scale(&obj->normal, 0.5f * obj->radius, &h);
                                psvec_add(&obj->pos, &h, &obj->pos);
                                psvec_add(&obj->prev_pos, &h, &obj->prev_pos);
                            }
                        }
                    } else {
                        obj->flags |= (PHYS_NODISP | PHYS_NOCALC);
                    }
                }
            } else {
                obj->alpha = phys_min1(0.05000000074505806f + obj->alpha);
                if (obj->alpha >= 1.0f && (obj->flags & PHYS_NOCOLI_CAR) != 0) {
                    obj->flags &= ~PHYS_NOCOLI_CAR;
                }
            }
        }
        mathutil_mtxA_from_translate(&obj->pos);
        mathutil_mtxA_rotate_z((10430.3779296875f * obj->rot.z));
        mathutil_mtxA_rotate_y((10430.3779296875f * obj->rot.y));
        mathutil_mtxA_rotate_x((10430.3779296875f * obj->rot.x));
        mathutil_mtxA_scale(&obj->scale);
        mathutil_mtxA_to_mtx(obj->mtx);
    }
}

/* fzgx-tu: PhysObjCalc */
#include "types.h"
#include "game/pad.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/phys.h"


void PhysObjCalc(void) {
    s16 i;

    for (i = 0; i < 6; i++) {
        phys_calc_objs(phys_get_obj(i, 0), phys_get_obj_count(i));
    }
}

/* fzgx-tu: phys_print_info */


void phys_print_info(PhysObj *obj, s16 x, s16 y, Cb print) {
    u32 flags_lo;
    u32 flags_lo_hit_car;
    u32 flags_lo_hit_stg;
    s32 i;
    s16 bit;
    u32 hit_car_mask;
    f32 *fv;
    char hit_str[0x20];

    if ((uintptr_t)print == (uintptr_t)font_printf) {
        font_set_pos((s16)x, (s16)y);
        font_set_scale(0.4f, 0.4f);
    } else {
        if ((uintptr_t)print == (uintptr_t)debug_text_printf) {
            debug_text_set_pos(x, y);
        }
    }
    flags_lo = (u32)obj->flags;
    if ((obj->flags & PHYS_ID_SECT_DISP) != 0) {
        print("%2d\n", phys_get_obj_id(obj));
        print("%2d\n", phys_get_obj_sect(obj));
    } else {
        print("id  : %2d\n", phys_get_obj_id(obj));
        print("type: %s\n", phys_type_names[phys_get_obj_type(obj)]);
        print("e   : %5.3f\n", phys_get_obj_restitution(obj));
        print("m   : %5.3f\n", phys_get_obj_mass(obj));
        print("u   : %5.3f\n", phys_get_obj_static_friction(obj));
        print("mu  : %5.3f\n", phys_get_obj_kinetic_friction(obj));
        print("k   : %5.3f\n", 60.0f * phys_get_obj_air_drag(obj));
        fv = phys_get_obj_force_ptr(obj);
        print("F   : ");
        print("%5.3f ", fv[0]);
        print("%5.3f ", fv[1]);
        print("%5.3f\n", fv[2]);
        fv = phys_get_obj_accel_ptr(obj);
        print("a   : ");
        print("%5.3f ", fv[0]);
        print("%5.3f ", fv[1]);
        print("%5.3f\n", fv[2]);
        fv = (f32 *)phys_get_obj_vel_ptr(obj);
        print("v   : ");
        print("%5.3f ", fv[0]);
        print("%5.3f ", fv[1]);
        print("%5.3f\n", fv[2]);
        print("magv: %5.3f\n", phys_get_obj_speed(obj));
        fv = (f32 *)phys_get_obj_pos_ptr(obj);
        print("pos : ");
        print("%5.3f ", fv[0]);
        print("%5.3f ", fv[1]);
        print("%5.3f\n", fv[2]);
        fv = phys_get_obj_ang_vel_ptr(obj);
        print("w   : ");
        print("%5.3f ", fv[0]);
        print("%5.3f ", fv[1]);
        print("%5.3f\n", fv[2]);
        fv = (f32 *)phys_get_obj_rot_ptr(obj);
        print("rot : ");
        print("%5.3f ", fv[0]);
        print("%5.3f ", ((1)[fv]));
        print("%5.3f\n", ((2)[fv]));
        print("r   : %5.3f\n", phys_get_obj_radius(obj));
        fv = (f32 *)phys_get_obj_scale_ptr(obj);
        print("scl : ");
        print("%5.3f ", fv[0]);
        print("%5.3f ", fv[1]);
        print("%5.3f\n", fv[2]);
        print("sect: %3d\n", obj->sects[0]);
        print("norm: ");
        print("%5.3f ", obj->normal.x);
        print("%5.3f ", obj->normal.y);
        print("%5.3f\n", obj->normal.z);
        hit_str[0] = 0;
        flags_lo_hit_car = (u32)obj->flags;
        if ((obj->flags & PHYS_HIT_CAR) != 0) {
            strcpy(hit_str, "Car ");
        }
        flags_lo_hit_stg = (u32)obj->flags;
        if ((obj->flags & PHYS_HIT_STG) != 0) {
            strcat(hit_str, "Stg ");
        }
        flags_lo = (u32)obj->flags;
        if ((obj->flags & PHYS_HIT_PHYS) != 0) {
            strcat(hit_str, "Phys ");
        }
        print("HIT : %s\n", hit_str);
        print("car :");
        i = 0;
        while ((s16)i < 32) {
            hit_car_mask = phys_get_obj_hit_car_mask(obj);
            bit = i;
            if (((1 << bit) & hit_car_mask) != 0) {
                print("%d ", bit);
            }
            i++;
        }
        print("\n");
    }
}


/* fzgx-tu: phys_print_info_at_obj */
#include "game/main_rel/phys_types.h"
#include "types.h"
#include "game/pad.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/phys.h"


void phys_print_info_at_obj(void *base, Cb print) {
    struct {
        f32 values[2];
        u32 pad[2];
    } locals;

    mathutil_mtxA_from_mtxB(base, print);
    mathutil_mtxA_project_to_screen_culled(&((PhysObj *)base)->pos, locals.values, get_perspective_tan());
    phys_print_info(base, locals.values[0], locals.values[1], print);
}

/* fzgx-tu: phys_print_flags_at_obj */
#include "game/main_rel/phys_types.h"
typedef struct {
    f32 screen_x;
    f32 screen_y;
    f32 view_z;
} Out;


/* Prints the name of every set bit of obj->flags. Retail counts the bit in a saved register claimed before the
 * strength-reduced table pointer, which an inlined function's counter gets and a local of phys_print_flags_at_obj does not. */
static inline void phys_print_flags(Obj *obj, Cb print, const char **names) {
    s16 i;

    for (i = 0; i < 0x40; i++) {
        if (obj->flags & (1 << i)) {
            print("%s\n", names[i]);
        }
    }
}

void phys_print_flags_at_obj(void *obj, Cb print) {
    Out out;
    s16 y;
    s16 x;

    mathutil_mtxA_from_mtxB(obj, print);
    mathutil_mtxA_project_to_screen_culled(&((PhysObj *)obj)->pos, &out.screen_x, get_perspective_tan());
    y = out.screen_y;
    x = out.screen_x;
    {
        const char *tab[47] = {"NODISP", "NOCALC", "INFO", "NOGRAVITY", "NOCOLI_CAR", "NOCOLI_STG", "NOCOLI_PHYS", "DISPVEC", "NOAIR", "INFCAR", "CARHIT_VANISH", "BY_COLIDATA", "FLG_INFO", "STOP", "CHK_BYCOL", "LAND", "UPD_LOAD_NRM", "ID_SECT_DISP", "NOSENT", "SENT", "COLI_DISP", "DISP_VELOCITY", "DISP_NORMAL", "NOCOLI_SENT", "USE_TRNSL", "OBEY_BG_OP", "DIF_SECT_OK", "STABLE", "STAY", "HIT_PHYS", "HIT_STG", "HIT_CAR", "LAND2STAND", "COLI_P_CAR", "OUTOF_CLIP", "GET", "OBEY_STCOLI", "USE_SHADOW", "IGN_UPVEC", "DMG_CAR", "LATE_VANISH", "RIVIVE", "EFFECT", "POST_BG", "FLG2", "FLG1", "FLG0"};

        if (print == font_printf) {
            font_set_pos((s16)x, (s16)y);
            font_set_scale(0.4f, 0.4f);
        } else if (print == debug_text_printf) {
            debug_text_set_pos(x, y);
        }
        phys_print_flags((Obj *)obj, print, tab);
    }
}

/* fzgx-tu: phys_print_speed_at_obj */
#include "game/main_rel/phys_types.h"
#include "types.h"
#include "rel/main_rel/phys.h"


void phys_print_speed_at_obj(PhysObj *obj, void (*fmt)(const char *, ...))
{
    PhysScreenPos v;
    s16 b;
    s16 a;

    mathutil_mtxA_from_mtxB(obj, fmt);
    mathutil_mtxA_project_to_screen_culled(&obj->pos, &v, get_perspective_tan());
    b = v.y;
    a = v.x;
    if (fmt == font_printf) {
        font_set_pos(a, b);
        font_set_scale(0.4f, 0.4f);
    } else if (fmt == debug_text_printf) {
        debug_text_set_pos(a, b);
    }
    if (PPC_FABSF(obj->speed) < 1.1920928955078125e-07) {
        return;
    }
    fmt("%2.2f Km/H\n", 216.0 * obj->speed);
    fmt("%2.2f m/f\n", obj->speed);
}

/* REVIEW NOTE: inferred. Nothing calls it and the linker strips it (strip_allow.txt). Retail keeps its three format strings
 * here in .data (a name, a number, and a number with the line end), between those of phys_print_speed_at_obj and phys_test_calc_objs: they
 * print one labelled vector on a line. The print parameter is that of phys_print_speed_at_obj and phys_print_flags_at_obj. */
static void phys_print_vec(const char *name, Vec3 *v, void (*fmt)(const char *, ...)) {
    fmt("%s : ", name);
    fmt("%2.2f ", v->x);
    fmt("%2.2f ", v->y);
    fmt("%2.2f\n", v->z);
}

/* fzgx-tu: phys_get_obj_count */
#include "game/main_rel/phys_types.h"
s16 phys_get_obj_count(s16 type) {

    switch (type) {
    case 0:
        return phys_pylon_count;
    case 1:
        return phys_flag0_count;
    case 2:
        return phys_rock_count;
    case 3:
        return phys_srock_count;
    case 4:
        return phys_coin_count;
    case 5:
        return phys_etank_count;
    default:
        return -1;
    }
}

/* fzgx-tu: phys_get_obj */
void * phys_get_obj(s16 type, s16 index) {

    switch (type) {
    case 0:
        return &phys_pylon_objs[index];
    case 1:
        return &phys_flag0_objs[index];
    case 2:
        return &phys_rock_objs[index];
    case 3:
        return &phys_srock_objs[index];
    case 4:
        return &phys_coin_objs[index];
    case 5:
        return &phys_etank_objs[index];
    default:
        return (void *)0;
    }
}

/* fzgx-tu: phys_count_remaining_objs */


typedef struct { u8 pad[0x138]; u64 flags; u8 tail[0x68]; } PhysObjFlagsView;
static inline s16 phys_count_objs_with_flags(s16 type, u64 mask, u64 zero) {
 s32 i;
 s16 count = 0;
 s16 n = phys_get_obj_count(type);
 PhysObjFlagsView *base = (PhysObjFlagsView *)phys_get_obj(type, 0);
 for(i = 0; (s16)i < n; i++, base++) {
  if((base->flags & mask) != zero) count++;
 }
 return count;
}
s16 phys_count_remaining_objs(s16 type) {
 s16 total = phys_get_obj_count(type);
 s16 count = phys_count_objs_with_flags(type, 0x800000000ULL, 0);
 return count == -1 ? count : (s16)(total - count);
}

/* fzgx-tu: phys_get_obj_id */
s16 phys_get_obj_id(void *base) {
    return ((PhysObj *)base)->id;
}

/* fzgx-tu: phys_get_obj_type */
s16 phys_get_obj_type(void *base) {
    return ((PhysObj *)base)->type;
}

/* fzgx-tu: phys_get_obj_alpha */
// Returns the float at offset 4 of the object.
f32 phys_get_obj_alpha(PhysObj *self) {
    return self->alpha;
}

/* fzgx-tu: phys_get_obj_sect */
s16 phys_get_obj_sect(PhysObj *self) {
    return self->sects[0];
}

/* fzgx-tu: phys_get_obj_pos_ptr */
// Returns a pointer to the member at offset 0x54.
Vec3 *phys_get_obj_pos_ptr(PhysObj *self) {
    return &self->pos;
}

/* fzgx-tu: phys_get_obj_vel_ptr */
// Returns a pointer to the member at offset 0x44.
Vec3 *phys_get_obj_vel_ptr(PhysObj *self) {
    return &self->vel;
}

/* fzgx-tu: phys_get_obj_speed */
f32 phys_get_obj_speed(PhysObj *self) {
    return self->speed;
}

/* fzgx-tu: phys_get_obj_rot_ptr */
Vec3 *phys_get_obj_rot_ptr(PhysObj *self) {
    return &self->rot;
}

/* fzgx-tu: phys_get_obj_scale_ptr */
Vec3 *phys_get_obj_scale_ptr(PhysObj *self) {
    return &self->scale;
}

/* fzgx-tu: phys_has_obj_flags */
struct PhysFlagTestObj {
    u8 pad_0[0x138];
    u64 flags;
};

s32 phys_has_obj_flags(struct PhysFlagTestObj *obj, u64 mask) {
    return (obj->flags & mask) ? 1 : 0;
}

/* fzgx-tu: phys_get_obj_restitution */
f32 phys_get_obj_restitution(void *base) {
    return ((PhysObj *)base)->restitution;
}

/* fzgx-tu: phys_get_obj_mass */
f32 phys_get_obj_mass(void *base) {
    return ((PhysObj *)base)->mass;
}

/* fzgx-tu: phys_get_obj_static_friction */
f32 phys_get_obj_static_friction(void *base) {
    return ((PhysObj *)base)->static_friction;
}

/* fzgx-tu: phys_get_obj_kinetic_friction */
f32 phys_get_obj_kinetic_friction(void *base) {
    return ((PhysObj *)base)->kinetic_friction;
}

/* fzgx-tu: phys_get_obj_hit_car_mask */
u32 phys_get_obj_hit_car_mask(void *base) {
    return ((PhysObj *)base)->hit_car_mask;
}

/* fzgx-tu: phys_get_obj_force_ptr */
void * phys_get_obj_force_ptr(void *base) {
    return &((PhysObj *)base)->force;
}

/* fzgx-tu: phys_get_obj_accel_ptr */
void * phys_get_obj_accel_ptr(void *base) {
    return &((PhysObj *)base)->accel;
}

/* fzgx-tu: phys_get_obj_ang_vel_ptr */
void * phys_get_obj_ang_vel_ptr(void *base) {
    return &((PhysObj *)base)->ang_vel;
}

/* fzgx-tu: phys_get_obj_radius */
f32 phys_get_obj_radius(void *base) {
    return ((PhysObj *)base)->radius;
}

/* fzgx-tu: phys_get_obj_air_drag */
f32 phys_get_obj_air_drag(void *base) {
    return ((PhysObj *)base)->air_drag;
}

/* fzgx-tu: phys_set_obj_alpha */
void phys_set_obj_alpha(void *base, f32 value) {
    ((PhysObj *)base)->alpha = value;
}

/* fzgx-tu: phys_set_obj_vel */
// Initializes the object's 12-byte value, clearing it or copying from the source.
void phys_set_obj_vel(void *object, void *source) {
    if (source == 0) {
        mem_util_set(&((PhysObj *)object)->vel, 0, 0xc);
    } else {
        mem_util_copy(&((PhysObj *)object)->vel, source, 0xc);
    }
}

/* fzgx-tu: phys_set_obj_rot */
// Clears or copies the object's 12-byte value at offset 0x78.
void phys_set_obj_rot(void *base, const void *value) {
    if (value == 0) {
        mem_util_set(&((PhysObj *)base)->rot, 0, 0xc);
    } else {
        mem_util_copy(&((PhysObj *)base)->rot, (void *)value, 0xc);
    }
}

/* fzgx-tu: phys_set_obj_scale */
// Resets the object's three-component value or copies a replacement into it.
typedef struct PhysScaleObj {
    u8 pad_000[0xF4];
    f32 x;
    f32 y;
    f32 z;
} PhysScaleObj;

void phys_set_obj_scale(void *base, void *value) {
    PhysScaleObj *obj = (PhysScaleObj *)base;

    if (value == 0) {
        f32 reset_value = 1.0f;

        obj->z = reset_value;
        obj->y = reset_value;
        obj->x = reset_value;
    } else {
        mem_util_copy(&obj->x, value, 0xc);
    }
}

/* fzgx-tu: phys_set_obj_normal */
// Copies the supplied three-word value, or the shared default when no value is provided.
void phys_set_obj_normal(void *base, const void *value) {
    if (value == 0) {
        Vec3 up = {0.0f, 1.0f, 0.0f};
        mem_util_copy(&((PhysObj *)base)->normal, &up, 0xc);
    } else {
        mem_util_copy(&((PhysObj *)base)->normal, (void *)value, 0xc);
    }
}

/* fzgx-tu: phys_set_obj_flags */
typedef struct PhysFlagWordsObj {
    u8 pad_000[0x138];
    u32 flags_hi;
    u32 flags_lo;
} PhysFlagWordsObj;

void phys_set_obj_flags(void *base, u64 mask) {
    PhysFlagWordsObj *obj = (PhysFlagWordsObj *)base;
    u32 old_flags_lo = obj->flags_lo;
    u32 old_flags_hi = obj->flags_hi;
    obj->flags_lo = old_flags_lo | (u32)mask;
    obj->flags_hi = old_flags_hi | (u32)(mask >> 32);
}

/* fzgx-tu: phys_clear_obj_flags */
struct PhysFlagClearObj {
    u8 pad_0[0x138];
    u64 flags;
};

void phys_clear_obj_flags(struct PhysFlagClearObj *obj, u64 mask) {
    obj->flags &= ~mask;
}

/* fzgx-tu: phys_set_obj_restitution */
void phys_set_obj_restitution(void *base, f32 value) {
    ((PhysObj *)base)->restitution = value;
}

/* fzgx-tu: phys_set_obj_mass */
void phys_set_obj_mass(void *base, f32 value) {
    ((PhysObj *)base)->mass = value;
}

/* fzgx-tu: phys_set_obj_static_friction */
// phys_set_obj_static_friction: Store float value at offset 0x20 in base pointer
void phys_set_obj_static_friction(void *base, f32 value) {
    ((PhysObj *)base)->static_friction = value;
}

/* fzgx-tu: phys_set_obj_pos */
void phys_set_obj_pos(void *base, void *value) {
    if (value == NULL) {
        mem_util_set((&((PhysObj *)base)->pos), 0, 0xC);
    } else {
        mem_util_copy((&((PhysObj *)base)->pos), value, 0xC);
    }

    if (value == NULL) {
        mem_util_set((&((PhysObj *)base)->prev_pos), 0, 0xC);
    } else {
        mem_util_copy((&((PhysObj *)base)->prev_pos), value, 0xC);
    }
}

/* fzgx-tu: phys_set_obj_force */
void phys_set_obj_force(void *base, void *value) {
    if (value == NULL) {
        mem_util_set((&((PhysObj *)base)->force), 0, 0xC);
    } else {
        mem_util_copy((&((PhysObj *)base)->force), value, 0xC);
    }
}

/* fzgx-tu: phys_set_obj_accel */
void phys_set_obj_accel(void *base, void *value) {
    if (value == NULL) {
        mem_util_set((&((PhysObj *)base)->accel), 0, 0xC);
    } else {
        mem_util_copy((&((PhysObj *)base)->accel), value, 0xC);
    }
}

/* fzgx-tu: phys_set_obj_ang_vel */
void phys_set_obj_ang_vel(void *base, void *value) {
    if (value == NULL) {
        mem_util_set((&((PhysObj *)base)->ang_vel), 0, 0xC);
    } else {
        mem_util_copy((&((PhysObj *)base)->ang_vel), value, 0xC);
    }
}

/* fzgx-tu: phys_set_obj_air_drag */
void phys_set_obj_air_drag(void *base, f32 value) {
    ((PhysObj *)base)->air_drag = value;
}

/* fzgx-tu: phys_test_draw_floor_grid */

void phys_test_draw_floor_grid(s16 a, s16 b, f32 w, f32 h) {
    GXColor color = {0xFF, 0xFF, 0xFF, 0xFF};
    Vec3 line_start;
    Vec3 line_end;
    s16 i;
    f32 xpos;
    f32 zpos;
    f32 stepx;
    f32 stepz;
    f32 cur;

    avline_set_line_width(6);
    stepx = w / a;
    stepz = h / b;
    xpos = 0.5f * -w;
    zpos = 0.5f * -h;
    cur = xpos;
    for (i = 0; i < a + 1; i++) {
        mem_util_set(&line_start, 0, 0xC);
        mem_util_set(&line_end, 0, 0xC);
        line_end.x = cur;
        line_start.x = cur;
        line_start.z = zpos;
        line_end.z = -zpos;
        avline_draw_seg_color(&line_start, &line_end, (u8 *)&color);
        cur += stepx;
    }
    for (i = 0; i < b + 1; i++) {
        mem_util_set(&line_start, 0, 0xC);
        mem_util_set(&line_end, 0, 0xC);
        line_end.z = zpos;
        line_start.z = zpos;
        line_start.x = xpos;
        line_end.x = -xpos;
        avline_draw_seg_color(&line_start, &line_end, (u8 *)&color);
        zpos += stepz;
    }
}

Vec3 phys_test_floor_pos = {0.0f, -20.0f, 0.0f};

/* The line of phys_test_draw_menu's menu that the cursor is on. The explicit zero keeps it here in .bss, ahead of the test state
 * that phys_test_calc_objs uses first. */
s16 phys_test_param_cursor = 0;

/* fzgx-tu: phys_test_calc_objs */
#include "game/main_rel/phys_types.h"
#include "game/vec3.h"
#include "ppc_intrinsics.h"
#include "types.h"
#include "psvec.h"


/* local view of one physics object (0x1A8 bytes) */

#include "game/pad.h"
#include "game/rand.h"


static inline void phys_test_place_obj_in_grid(PhysObj *e, f32 scale, s32 n) {
    e->pos.x = scale * (e->id % n) - 0.5f * scale * n;
    e->pos.y = scale * (e->id / (n * n));
    e->pos.z = scale * ((e->id % (n * n)) / n) - 0.5f * scale * n;
    mem_util_copy(&e->prev_pos, &e->pos, 0xC);
}


/* signed distance of p above the plane through o with normal n */
static inline void phys_calc_signed_plane_dist(Vec3 *p, Vec3 *o, Vec3 *n, f32 *dist) {
    Vec3 d;

    psvec_sub(p, o, &d);
    *dist = mathutil_vec_dot_prod(&d, n);
}

/* height of the object above the floor plane */
static inline void phys_test_calc_floor_dist(PhysObj *e, Vec3 *n, f32 *dist) {
    phys_calc_signed_plane_dist(&e->pos, &phys_test_floor_pos, n, dist);
}


void phys_test_calc_objs(PhysObj *objs, s16 count) {
    Vec3 up = {0.0f, 1.0f, 0.0f}; /* unused; retail keeps its image */
    PhysObj *p;
    PhysObj *mover;
    PhysObj *collider;
    PhysObj *lander;
    PhysObj *q;
    PhysObj *e;
    s16 j;
    s16 i;
    Vec3 sphere_push;
    Vec3 push;
    f32 mtx[3][4];
    s16 res;
    f32 dist;
    f32 r;
    Vec3 *n;
    s32 touch;

    if (count <= 0) {
        return;
    }

    for (p = objs, i = 0; i < count; p++, i++) {
        p->hit_car_mask = 0;
        if ((p->flags & PHYS_NOCALC) == 0) {
            if ((p->flags & PHYS_HIT_STG) != 0) {
                p->stage_hit_time = game_frame_count;
            }
            if (game_frame_count - p->stage_hit_time > 4) {
                p->flags &= ~PHYS_LAND;
                p->flags &= ~PHYS_STABLE;
            }
            if ((p->flags & PHYS_LAND) != 0) {
                p->land_time = game_frame_count;
            }
            if (game_frame_count - p->land_time > 4) {
                p->flags &= ~PHYS_LAND2STAND;
            }
            if ((p->flags & PHYS_LAND2STAND) == 0) {
                p->cleared_word = 0;
            }
            p->flags &= ~(PHYS_HIT_PHYS | PHYS_HIT_STG | PHYS_HIT_CAR);
            p->hit_partner = 0;
            mem_util_set(&p->force, 0, 12);
        }
        if ((p->flags & PHYS_NOCALC) == 0) {
            p->flags &= ~PHYS_DISPVEC;
            p->flags &= ~PHYS_DISP_NORMAL;
            p->flags &= ~PHYS_COLI_DISP;
        }
    }

    for (e = objs, j = 0; j < count; e++, j++) {
        if ((e->flags & PHYS_NOCALC) == 0) {
            if ((pad_buttons[0].held.analog >> 8) & 1) {
                phys_reset_obj(e, (u8 *)"Favpwr");
                phys_test_place_obj_in_grid(e, 3.0f * (e->radius * e->scale.x), 5);
                e->vel.z = (rand15() % 10) / 50.0f;
                e->vel.y = (rand15() % 10) / 50.0f;
                e->vel.x = (rand15() % 10) / 50.0f;
                e->flags &= ~PHYS_NOGRAVITY;
                e->ang_vel.x = 0.01745329238474369f * (rand15() % 20 + 1);
                e->ang_vel.y = 0.01745329238474369f * (rand15() % 20 + 1);
                e->ang_vel.z = 0.01745329238474369f * (rand15() % 20 + 1);
            } else if ((pad_buttons[1].held.buttons >> 11) & 1) {
                phys_reset_obj(e, (u8 *)"Favpwr");
                e->flags |= PHYS_NOGRAVITY;
                phys_test_place_obj_in_grid(e, 3.0f * (e->radius * e->scale.x), 5);
                if (phys_test_cannon_state != 0) {
                    phys_test_cannon_state = 0;
                }
            }
        }
    }

    for (mover = objs, i = 0; i < count; mover++, i++) {
        if ((mover->flags & PHYS_NOCALC) != 0) {
            continue;
        }
        phys_accelerate(mover);
        phys_land_to_stand(mover, &phys_test_floor_normal);
        phys_slide(mover, &phys_test_floor_normal);
        phys_advance(mover);
    }

    if (phys_test_cannon_state == 0) {
        phys_set_obj_vel(objs, 0);
        phys_set_obj_pos(objs, &phys_test_cannon_pos);
    } else if (phys_test_cannon_state == 1) {
        mathutil_vec_set_len(-phys_test_launch_speed, &phys_test_cannon_pos, &phys_test_launch_vel);
        phys_set_obj_vel(objs, &phys_test_launch_vel);
        phys_test_cannon_state = 2;
    }

    for (collider = objs, i = 0; i < count; collider++, i++) {
        if ((collider->flags & PHYS_NOCALC) == 0) {
            phys_collide_objs(collider, objs, count);
        }
    }

    for (lander = objs, i = 0; i < count; lander++, i++) {
        if ((lander->flags & PHYS_NOCALC) != 0) {
            continue;
        }
        if ((lander->flags & PHYS_UPD_LOAD_NRM) != 0) {
            phys_set_obj_normal(lander, &phys_test_floor_normal);
        }
        if (lander->shape != 1) {
            mathutil_mtxA_from_translate(&phys_test_floor_pos);
            mathutil_mtxA_rotate_z(182.04444885253906f * phys_test_floor_angle);
            mathutil_mtxA_to_mtx(mtx);
            n = &phys_test_floor_normal;
            r = lander->radius * lander->scale.x;
            phys_test_calc_floor_dist(lander, n, &dist);
            if (dist > r) {
                touch = 0;
            } else {
                psvec_scale(n, r - dist, &sphere_push);
                touch = 1;
            }
            if (touch == 1) {
                psvec_add(&lander->pos, &sphere_push, &lander->pos);
                phys_bounce_obj(lander, &phys_test_floor_normal, 0.05f * lander->restitution);
                lander->flags |= PHYS_HIT_STG;
            }
        } else {
            res = phys_calc_cylinder_hit(&lander->prev_pos, &lander->pos, lander->mtx, &phys_test_floor_pos, &phys_test_floor_normal,
                             &push, &lander->local_hit_point, lander->cylinder_radius * lander->scale.x, lander->cylinder_height * lander->scale.y);
            if (res != 0) {
                lander->flags |= PHYS_HIT_STG;
                if (res != 3) {
                    lander->flags |= PHYS_STABLE;
                }
                psvec_add(&lander->pos, &push, &lander->pos);
                phys_bounce_obj(lander, &phys_test_floor_normal, 0.05f * lander->restitution);
            }
        }
    }

    for (q = objs, i = 0; i < count; q++, i++) {
        if ((q->flags & PHYS_NOCALC) != 0) {
            continue;
        }
        if ((q->flags & PHYS_STOP) == 0) {
            mem_util_copy(&q->prev_pos, &q->pos, 12);
            q->speed = mathutil_sqrt(phys_vec_sq_len(&q->vel));
            if (PPC_FABS(q->speed) < 1.1920928955078125e-07) {
                q->flags |= PHYS_STAY;
                phys_set_obj_vel(q, 0);
            } else {
                q->flags &= ~PHYS_STAY;
                psvec_add(&q->pos, &q->vel, &q->pos);
            }
            psvec_add(&q->rot, &q->ang_vel, &q->rot);
        }
        mathutil_mtxA_from_translate(&q->pos);
        mathutil_mtxA_rotate_z((10430.3779296875f * q->rot.z));
        mathutil_mtxA_rotate_y((10430.3779296875f * q->rot.y));
        mathutil_mtxA_rotate_x((10430.3779296875f * q->rot.x));
        mathutil_mtxA_scale(&q->scale);
        mathutil_mtxA_to_mtx(q->mtx);
    }
}

/* fzgx-tu: phys_test_edit_params */
#include "game/main_rel/phys_types.h"
#include "types.h"
#include "game/pad.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/phys.h"


typedef struct {
    u8 pad_0[0x18];
    f32 restitution;
    f32 mass;
    f32 static_friction;
    f32 kinetic_friction;
    f32 air_drag;
    u8 pad_2C[0x1A8 - 0x2C];
} PhysTestParamsView;

void phys_test_edit_params(u8 *obj, s16 count) {
    PhysTestParamsView *p = (PhysTestParamsView *)obj;
    f32 f;
    s32 v;
    s32 t;
    s16 i;
    f = 0.0f;
    if (count == 0) {
        return;
    }
    if (PAD_BIT(pad_buttons[0].repeat.buttons, 3) || PAD_BIT((&pad_buttons[0].repeat.buttons)[10], 3)) {
        phys_test_param_cursor = phys_test_param_cursor - 1;
    }
    if (PAD_BIT(pad_buttons[0].repeat.buttons, 2) || PAD_BIT((&pad_buttons[0].repeat.buttons)[10], 2)) {
        phys_test_param_cursor = phys_test_param_cursor + 1;
    }
    if (PAD_BIT(pad_buttons[0].repeat.buttons, 0) || PAD_BIT((&pad_buttons[0].repeat.buttons)[10], 0)) {
        f = -0.1f;
    }
    if (PAD_BIT(pad_buttons[0].repeat.buttons, 1) || PAD_BIT((&pad_buttons[0].repeat.buttons)[10], 1)) {
        f = 0.1f;
    }
    if (PAD_BIT(pad_buttons[0].held.buttons, 8) || PAD_BIT((&pad_buttons[0].held.buttons)[10], 8)) {
        f *= 10.0f;
    }
    if (PAD_BIT(pad_buttons[0].held.buttons, 9) || PAD_BIT((&pad_buttons[0].held.buttons)[10], 9)) {
        f = f / 10.0f;
    }
    v = phys_test_param_cursor;
    if (v > 4) {
        t = 0;
    } else {
        t = 4;
        if ((s16)v >= 0) {
            t = v;
        }
    }
    phys_test_param_cursor = t;
    for (i = 0; i < count;) {
        switch (phys_test_param_cursor) {
        case 0:
            p->restitution += f;
            break;
        case 1:
            p->mass += f;
            break;
        case 2:
            p->static_friction += f;
            break;
        case 3:
            p->kinetic_friction += f;
            break;
        case 4:
            p->air_drag += f / 60.0f;
            break;
        }
        i++;
        p++;
    }
}

/* fzgx-tu: phys_test_draw_menu */
#include "game/main_rel/phys_types.h"
#include "psvec.h"

#ifndef GAME_MAIN_REL_PHYS_TYPES_H
#define GAME_MAIN_REL_PHYS_TYPES_H

#endif  // GAME_MAIN_REL_PHYS_TYPES_H


void phys_test_draw_menu(PhysDebugObj *obj) {
    const char *words[5] = {"e", "m", "u", "mu", "k"};
    s16 i;

    font_set_scale(0.5f, 0.5f);
    font_set_pos(10.0f, 10.0f);
    font_printf("[\x82\xd4\x82\xc2\x82\xe8\x82\xc4\x82\xb7\x82\xc6]\n");
    font_printf("L(0)     : \x83I\x83u\x83W\x83" "F\x82\xe8\x82\xb9\x82\xc1\x82\xc6" "2\x82\xde\x81[\x82\xd4\n");
    font_printf("Y(1)     : \x83I\x83u\x83W\x83" "F\x82\xe8\x82\xb9\x82\xc1\x82\xc6(\x82\xcc\x81[\x82\xae\x82\xe7\x82\xd1\x82\xc4\x82\xa1)\n");
    font_printf("Y(0)     : \x83J\x83\x81\x83\x89\x82\xe8\x82\xb9\x82\xc1\x82\xc6\n");
    font_printf("+(0|1)   : \x83p\x83\x89\x83\x81\x81[\x83^\x82\xa2\x82\xc0\x82\xe8\n");
    font_printf("STICK(1) : \x82\xe4\x82\xa9(Ang : %3d)\n", phys_test_floor_angle);
    font_printf("Z(1)     : \x82\xe4\x82\xa9\x82\xe8\x82\xb9\x82\xc1\x82\xc6\n");
    font_printf("C(1)     : \x82\xd9\x82\xa4\x82\xbe\x82\xa2\x82\xd9\x82\xa4\x82\xb1\x82\xa4\n");
    font_printf("LR(1)    : \x82\xcd\x82\xc1\x82\xb5\x82\xe1\x82\xbb\x82\xad\x82\xc7(%2.2fKm/H)\n", 216.0 * phys_test_launch_speed);
    font_printf("A(1)     : \x82\xcd\x82\xc1\x82\xb5\x82\xe1-!(B(1)\x82\xe8\x82\xb9\x82\xc1\x82\xc6)\n");
    font_set_pos(450.0f, 5.0f);
    font_printf("[%s\x83p\x83\x89\x83\x81\x81[\x83^]\n", phys_type_names[obj->type]);

    for (i = 0; i < 5; i++) {
        if (i == phys_test_param_cursor) {
            GXColor green = {0x00, 0xFF, 0x00, 0x00};
            font_set_color(green);
        }
        font_printf("%3s: ", words[i]);
        switch (i) {
        case 0:
            font_printf("%5.3f\n", obj->restitution);
            break;
        case 1:
            font_printf("%5.3f\n", obj->mass);
            break;
        case 2:
            font_printf("%5.3f\n", obj->static_friction);
            break;
        case 3:
            font_printf("%5.3f\n", obj->kinetic_friction);
            break;
        case 4:
            font_printf("%5.3f\n", 60.0f * obj->air_drag);
            break;
        default:
            font_printf("\n");
            break;
        }
        {
            GXColor white = {0xFF, 0xFF, 0xFF, 0x00};
            font_set_color(white);
        }
    }
}

/* fzgx-tu: phys_test_init */
#include "game/pad.h"

/* prepares one group for the test mode and lays it out in a 5 by 5 by 5 grid */
static inline void phys_test_place(PhysObj *e, s16 count) {
    s16 j;

    for (j = 0; j < count; j++, e++) {
        e->flags |= PHYS_NOGRAVITY;
        e->flags &= ~PHYS_NOCOLI_PHYS;
        if (e->shape == 1) {
            e->flags |= PHYS_NOCOLI_PHYS;
        }
        e->flags &= ~PHYS_UPD_LOAD_NRM;
        e->flags &= ~PHYS_OBEY_BG_OP;
        phys_test_place_obj_in_grid(e, 3.0f * (e->radius * e->scale.x), 5);
    }
}

void phys_test_init(void) {
    GXColor green = {0x00, 0xFF, 0x00, 0xFF}; /* unused; retail keeps its image */
    s16 type;
    s16 v;
    s16 i;

    type = 2;
    if (PAD_BIT(pad_buttons[0].held.analog, 7)) {
        type = 0;
    }
    if (PAD_BIT(pad_buttons[0].held.analog, 5)) {
        type = 1;
    }
    if (PAD_BIT(pad_buttons[0].held.analog, 4)) {
        type = 2;
    }
    if (PAD_BIT(pad_buttons[0].held.analog, 6)) {
        type = 4;
    }
    if (PAD_BIT(pad_buttons[0].held.buttons, 11)) {
        type = 3;
        if (PAD_BIT(pad_buttons[0].held.analog, 7)) {
            type = 5;
        }
        if (PAD_BIT(pad_buttons[0].held.analog, 4)) {
            type = 3;
        }
    }
    phys_test_obj_count = 5;
    if (PAD_BIT((&pad_buttons[0].held.analog)[10], 7)) {
        phys_test_obj_count = 100;
    }
    if (PAD_BIT((&pad_buttons[0].held.analog)[10], 6)) {
        phys_test_obj_count = 1;
    }
    if (PAD_BIT((&pad_buttons[0].held.analog)[10], 4) || PAD_BIT((&pad_buttons[0].held.analog)[10], 5)) {
        phys_test_obj_count = 25;
    }
    phys_test_floor_angle = 0;
    v = phys_test_obj_count;
    switch (type) {
    case 0: phys_pylon_count = v; break;
    case 1: phys_flag0_count = v; break;
    case 2: phys_rock_count = v; break;
    case 3: phys_srock_count = v; break;
    case 4: phys_coin_count = v; break;
    case 5: phys_etank_count = v; break;
    }
    phys_alloc_tables();
    phys_attr_all();
    phys_init_all();
    for (i = 0; i < 6; i++) {
        phys_test_place(phys_get_obj(i, 0), phys_get_obj_count(i));
    }
}

/* fzgx-tu: phys_test_free */
void phys_test_free(void) {
    phys_free_all();
}

/* fzgx-tu: phys_test_draw */

void phys_test_draw(void) {
    void *obj;

    mathutil_mtxA_from_mtxB();
    mathutil_mtxA_translate(&phys_test_floor_pos);
    mathutil_mtxA_rotate_z(182.04444885253906f * phys_test_floor_angle);
    gxutil_load_pos_nrm_mtxA();
    phys_test_draw_floor_grid(100, 100, 1000.0f, 1000.0f);
    {
        GXColor cyan_color = {0x00, 0xFF, 0xFF, 0x00};
        GXColor red_color = {0xFF, 0x00, 0x00, 0x00};
        GXColor *color;
        mathutil_mtxA_from_mtxB();
        color = &red_color;
        if (phys_test_cannon_state == 2) {
            color = &cyan_color;
        }
        {
            Vec3 origin = {0.0f, 0.0f, 0.0f};
            avline_draw_seg_color( (Vec3 *)(&origin), (Vec3 *)(&phys_test_cannon_pos), (u8 *)(GXColor *)(color));
        }
    }
    PhysObjDisp();
    if (phys_pylon_count != 0) {
        obj = phys_pylon_objs;
    }
    if (phys_flag0_count != 0) {
        obj = phys_flag0_objs;
    }
    if (phys_rock_count != 0) {
        obj = phys_rock_objs;
    }
    if (phys_srock_count != 0) {
        obj = phys_srock_objs;
    }
    if (phys_coin_count != 0) {
        obj = phys_coin_objs;
    }
    if (phys_etank_count != 0) {
        obj = phys_etank_objs;
    }
    phys_test_draw_menu( (PhysDebugObj *)(void *)(obj));
}

/* fzgx-tu: phys_test_calc */
#include "game/main_rel/phys_types.h"
#include "game/vec3.h"
#include "types.h"
#include "game/pad.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/phys.h"


/* local view of pad_buttons */
typedef struct {
    u8 pad_0[0x14];
    u16 port1_held_buttons;
    u16 port1_held_analog;
    u8 pad_18[0x4];
    u16 port1_pressed_buttons;
    u8 pad_1E[0x32];
} PhysTestPads;
#define BUTTONS ((PhysTestPads *)&pad_buttons)

void phys_test_calc(void) {
    Vec3 up = {0.0f, 1.0f, 0.0f};
    f32 mtx[3][4];
    s16 group;

    phys_test_floor_angle += 5.0f * pad_axis_values[1].stickX;
    phys_test_floor_angle = (phys_test_floor_angle + 360) % 360;
    mathutil_mtxA_from_translate(&phys_test_floor_pos);
    mathutil_mtxA_rotate_z(182.04444885253906f * phys_test_floor_angle);
    mathutil_mtxA_to_mtx(mtx);
    mathutil_mtxA_from_mtx(mtx);
    mathutil_mtxA_tf_vec(&up, &phys_test_floor_normal);
    if ((BUTTONS->port1_held_buttons >> 4) & 1) {
        phys_test_floor_angle = 0;
    }
    for (group = 0; group < 6; group++) {
        phys_test_edit_params((u8 *)phys_get_obj(group, 0), phys_get_obj_count(group));
    }
    {
        Vec3 offset = {50.0f, 0.0f, 0.0f};
        if ((BUTTONS->port1_held_analog >> 7) & 1) {
            phys_test_cannon_angle_z += 0xB6;
        }
        if ((BUTTONS->port1_held_analog >> 6) & 1) {
            phys_test_cannon_angle_z -= 0xB6;
        }
        phys_test_cannon_angle_z %= 0x10000;
        if ((BUTTONS->port1_held_analog >> 5) & 1) {
            phys_test_cannon_angle_y -= 0xB6;
        }
        if ((BUTTONS->port1_held_analog >> 4) & 1) {
            phys_test_cannon_angle_y += 0xB6;
        }
        phys_test_cannon_angle_y %= 0x10000;
        mathutil_mtxA_from_identity();
        mathutil_mtxA_rotate_y(phys_test_cannon_angle_y);
        mathutil_mtxA_rotate_z(phys_test_cannon_angle_z);
        mathutil_mtxA_tf_point(&offset, &phys_test_cannon_pos);
    }
    if ((BUTTONS->port1_pressed_buttons >> 8) & 1) {
        phys_test_cannon_state = 1;
    }
    if ((BUTTONS->port1_pressed_buttons >> 9) & 1) {
        phys_test_cannon_state = 0;
    }
    if ((BUTTONS->port1_held_analog >> 9) & 1) {
        phys_test_launch_speed += 0.1f;
    }
    if ((BUTTONS->port1_held_analog >> 8) & 1) {
        phys_test_launch_speed -= 0.1f;
    }
    for (group = 0; group < 6; group++) {
        phys_test_calc_objs((PhysObj *)(u8 *)phys_get_obj(group, 0), phys_get_obj_count(group));
    }
}

/* fzgx-tu: phys_find_archive_model */
#include "game/main_rel/phys_types.h"


struct AvModel *phys_find_archive_model(AvModelArchive *table, const char* string) {
    AvModelEntry *entry;
    struct AvModel *best_value;
    s32 best_length;
    s32 count;

    if (table == 0) {
        return 0;
    }

    entry = table->entries;
    count = table->count;
    best_length = 0;
    best_value = 0;

    while (count > 0) {
        u32 length;

        if (strstr(entry->name, (const char *)string) != 0) {
            length = strlen(string);
            if ((u8)entry->name[length] == 0) {
                length++;
            }
            if ((s32)length > best_length) {
                best_value = entry->model;
                best_length = length;
            }
        }

        count--;
        entry++;
    }

    return best_value;
}

/* fzgx-tu: phys_init_shadow_view */
void phys_init_shadow_view(f32 width, f32 height) {
    RenderView *view = &phys_shadow.block.view;

    render_view_init(view, width, height);
    render_view_alloc_image(view);
}

/* fzgx-tu: phys_append_shadow_tev_stage */
typedef struct {
    u8 pad_0[0xC];
    u32 tev_stage;
    u32 tex_coord;
    u32 tex_mtx;
    u32 tex_map;
} PhysShadowTevState;

void phys_append_shadow_tev_stage(PhysShadowTevState *obj) {
    s16 i;
    u8 work[0x30];

    gx_cache_set_tev_order(obj->tev_stage, obj->tex_coord, obj->tex_map, 4);
    gx_cache_set_tev_op(obj->tev_stage, 1);
    gx_cache_set_tex_coord_gen2(obj->tex_coord, 0, 0, obj->tex_mtx, 0, 0x7d);
    gx_cache_load_tex_obj(phys_shadow.block.tex_obj, obj->tex_map);
    i = 0;
    while (i < phys_shadow.block.count) {
        C_MTXLightFrustum((f32 (*)[4])work, phys_shadow.block.light_top, phys_shadow.block.light_bottom,
                    phys_shadow.block.light_left, phys_shadow.block.light_right, phys_shadow.block.light_near,
                    phys_shadow.block.light_scale_s, phys_shadow.block.light_scale_t, phys_shadow.block.light_trans_s, phys_shadow.block.light_trans_t);
        mathutil_mtx_mult(work, phys_shadow.block.mtx[i], work);
        GXLoadTexMtxImm(work, obj->tex_mtx, 0);
        i++;
    }

    obj->tev_stage++;
    obj->tex_map++;
    obj->tex_mtx++;
    obj->tex_coord++;
}

/* fzgx-tu: phys_shadow_volumes_view_callback */
#include "game/main_rel/phys_types.h"
extern PhysShadowState phys_shadow;
/* stcoli_data: .bss size 0x4, referenced by 77 functions, shape {'object': 259, 'pointer': 61} */

typedef struct PhysShadowModelView {
u8 pad0[8]; Vec3 center; f32 radius;
u8 pad18[0xc]; void *tex_objs;
} PhysShadowModelView;
typedef struct PhysShadowObjView {
PhysShadowModelView *model; u32 alpha; s16 id; u8 pada[0x4a];
Vec3 pos; u8 pad60[0x24]; f32 radius;
u8 pad88[0x3c]; f32 matrix[12];
f32 sx, sy, sz; s32 sect;
u8 pad104[0x34]; u64 flags; u8 pad140[0x68];
} PhysShadowObjView;
typedef struct PhysShadowAngles { s16 x,y,z; } PhysShadowAngles;
typedef struct PhysShadowMtx { f32 m[12]; } PhysShadowMtx;
static inline CourseObject *phys_find_placed_object(char *name) {
s16 i;
for (i=0; i < stcoli_data->object_count; i++) {
if (mathutil_strn_equal(stcoli_data->objects[i].models->lods->name,
name,((u32)strlen(name))))
return &stcoli_data->objects[i];
}
return 0;
}
static inline s32 phys_objs_overlap_xz(PhysShadowObjView *a, PhysShadowObjView *b) {
Vec3 d;
f32 r;
psvec_sub(&a->pos, &b->pos, &d);
d.y=0.0f;
r=a->radius*a->sx;
if ((r+b->radius*b->sx)*(r+b->radius*b->sx) >= phys_vec_sq_len(&d)) return 1;
return 0;
}
s32 phys_shadow_volumes_view_callback(u32 unused_first_arg, u32 unused_second_arg) {
s32 unread_zero_a;
s32 unread_zero_b;
CarBody *car;
CarBody *fetched_body;
PhysShadowMtx matrix;
char name[32];
Vec3 delta;
Vec3 base;
Vec3 facing;
f32 quat[4];
Vec3 origin;
PhysShadowAngles angles;
CourseObject *entry;
PhysShadowModelView *model;
PhysShadowObjView *p;
s16 j;
s16 sect;
s16 i;
s16 k;
s32 visible;
s32 near;
s32 middle;
s16 distance;
s32 difference;
s32 edges;
f32 factor1;
f32 factor2;
f32 size;
f32 depth;
f32 f;

fetched_body=((CarBody *)car_get_body(race_select.port));
unread_zero_a=0;
unread_zero_b=0;
car=fetched_body;
entry=phys_find_placed_object("BIGROCK01");
model=(PhysShadowModelView *)entry->models->lods->model;
gx_cache_load_tex_obj(model->tex_objs,0);
gx_cache_load_tex_obj(model->tex_objs,1);
origin=(Vec3){0.0f, 0.0f, 0.0f};
mathutil_mtxA_from_translate(&origin);
mathutil_mtxA_to_mtx(&matrix);
mathutil_mtxA_from_mtxB_mult_right(&matrix);
gxutil_load_pos_nrm_mtxA();
f=0.0f;
objput_set_mul_color(f,f,f,f);
for (sect=2;sect<=34;sect++) {
if (*car->progress->sects+3 < sect || *car->progress->sects-2 > sect) continue;
sprintf(name,"BIGROCK%02d",sect);
if (sect==11) sprintf(name,"BIGROCK011");
entry=phys_find_placed_object(name);
model=(PhysShadowModelView *)entry->models->lods[entry->models->count-1].model;
if (test_sphere_in_frustum(&model->center,model->radius)) objput_draw_model_immediate(model);
}
for (j=1;j<=5;j++) {
sprintf(name,"C38_ROAD%02d",j);
entry=phys_find_placed_object(name);
model=(PhysShadowModelView *)entry->models->lods[entry->models->count-1].model;
if (test_sphere_in_frustum(&model->center,model->radius)) objput_draw_model_immediate(model);
}
f=1.0f;
objput_set_mul_color(f,f,f,f);
gx_cache_set_z_mode(1,1,0);
for(i=0;i<6;i++) {
for(k=0;k<phys_get_obj_count(i);k++) {
visible=0; near=0; middle=0;
p=phys_get_obj(i,k);
mathutil_mtxA_from_mtxB_mult_right(&p->matrix);
if(test_scaled_sphere_in_frustum(&p->model->center,p->model->radius,(((p->sx>p->sy?p->sx:p->sy))>p->sz?((p->sx>p->sy?p->sx:p->sy)):p->sz) )) visible=1;
difference=p->sect-*car->progress->sects;
distance=difference < 0 ? -difference : difference;
if(distance<2) near=1;
else if(distance<4) middle=1;
else continue;
if (!(p->flags & PHYS_USE_SHADOW)) continue;
if(visible!=1 && near!=1) continue;
edges=5;
if(near==1) edges=16;
else if(middle==1) edges=6;
base=(Vec3){0.0f, 0.0f, 1.0f};
size=p->sx*p->radius;
depth=2.0f*size;
camera_get_view_pos((u8)car->camera_slot, (u32 *)(void *)(&delta));
psvec_sub(&p->pos,&delta,&delta);
delta.y=0.0f;
mathutil_mtxA_rotate_x(0x4000);
f=phys_vec_sq_len(&delta);
if((2.0f+size)*(2.0f+size)>=f) {
if(((struct { u8 pad_0[0xa4]; s16 view_preset; } *)game_camera_get())->view_preset==0) continue;
mem_util_copy(&facing,&car->ground_normal,12);
mathutil_quat_from_two_vecs( (f32 *)(void *)(quat), (Vec3 *)(void *)(&base), (Vec3 *)(void *)(&facing));
mathutil_mtxA_from_quat(quat);
mathutil_mtxA_to_euler_zyx( (BgForMatrixAngles *)(void *)(&angles));
factor1=-3.0f*size;
psvec_scale(&facing,factor1,&facing);
} else {
facing.x=0.0f; facing.y=1.0f; facing.z=0.0f;
mathutil_quat_from_two_vecs( (f32 *)(void *)(quat), (Vec3 *)(void *)(&base), (Vec3 *)(void *)(&facing));
mathutil_mtxA_from_quat(quat);
mathutil_mtxA_to_euler_zyx( (BgForMatrixAngles *)(void *)(&angles));
factor2=-2.0f*size;
psvec_scale(&facing,factor2,&facing);
}
mathutil_mtxA_from_translate(&p->pos);
mathutil_mtxA_translate(&facing);
mathutil_mtxA_rotate_z(angles.z);
mathutil_mtxA_rotate_y(angles.y);
mathutil_mtxA_rotate_x(angles.x);
mathutil_mtxA_scale_xyz(size,size,depth);
mathutil_mtxA_to_mtx(&matrix);
mathutil_mtxA_from_mtxB_mult_right(&matrix);
gxutil_load_pos_nrm_mtxA();
if(p->id==4 && phys_objs_overlap_xz(p,&((PhysShadowObjView *)phys_rock_objs)[3]) ) continue;
if(p->id==15 && phys_objs_overlap_xz(p,&((PhysShadowObjView *)phys_rock_objs)[16]) ) continue;
if(p->id==22 && phys_objs_overlap_xz(p,&((PhysShadowObjView *)phys_rock_objs)[23]) ) continue;
if(p->id==63 && phys_objs_overlap_xz(p,&((PhysShadowObjView *)phys_rock_objs)[72]) ) continue;
if(p->id==69 && phys_objs_overlap_xz(p,&((PhysShadowObjView *)phys_rock_objs)[72]) ) continue;
if(p->id==103 && phys_objs_overlap_xz(p,&((PhysShadowObjView *)phys_rock_objs)[117]) ) continue;
if(p->id==104 && phys_objs_overlap_xz(p,&((PhysShadowObjView *)phys_rock_objs)[118]) ) continue;
if(p->id==115 && phys_objs_overlap_xz(p,&((PhysShadowObjView *)phys_rock_objs)[116]) ) continue;
gx_cache_set_z_mode(1,1,0);
gx_cache_set_blend_mode(2,1,0,10);
gx_cache_set_cull_mode(1);
GXDrawCylinder(edges);
gx_cache_set_blend_mode(2,1,0,10);
gx_cache_set_cull_mode(2);
GXDrawCylinder(edges);
}
}
gx_cache_set_cull_mode(2);
gx_cache_set_blend_mode(0,1,0,10);
gx_cache_set_z_mode(1,1,1);
return 0;
}

/* LOST CODE (docs/LOST_CODE.md): a function that named two models is gone. Only the two names are left.
 * STRIPPED-FUNCTION STAND-IN, not original code: retail .data ends with two model names that no
 * remaining function reads (a stripped variant of phys_shadow_volumes_view_callback); this stand-in emits them and is stripped. */
static void phys_stripped_model_names(char *name) {
    strcpy(name, "BIGROCK02");
    strcpy(name, "C38_ROAD02");
}

/* fzgx-tu: PhysShadowPreRend */
void PhysShadowPreRend(void) {
    Camera *camera;
    f32 fov_y;

    if ((phys_shadow.flags & (0xFFFFFFFFu << 31)) == 0) {
        return;
    }

    camera = ((Camera *)game_camera_get());
    phys_shadow.block.view.fov_y = camera->pers;
    camera = ((Camera *)game_camera_get());
    fov_y = phys_shadow.block.view.fov_y;
    phys_shadow.block.view.aspect = camera->asp;

    if (fov_y < 1.0f || fov_y > 179.0f) {
        phys_shadow.block.view.fov_y = 55.0f;
        phys_shadow.block.view.aspect = get_aspect_ratio();
    }

    phys_shadow.block.view.near_plane = 0.1f;
    phys_shadow.block.view.far_plane = 90000.0f;
    render_view_draw_to_image(&phys_shadow.block.view, (RenderViewCallback)phys_shadow_volumes_view_callback, NULL);
}

/* LOST CODE (docs/LOST_CODE.md): two functions that seem to draw debug lines are gone. Only a vector, colours and a
 * size are left.
 * STRIPPED-FUNCTION STAND-IN, not original code: stripped-function stand-ins. Retail's .rodata ends with a
 * {0, 0, 1} vector, six green colours, 200.0f and a yellow colour that no function of the TU reads: the locals of
 * functions the linker stripped after PhysShadowPreRend. These stand-ins create them in place and are stripped too. */
static void phys_stripped_axis(Vec3 *axis, GXColor *colors, f32 *size) {
    Vec3 z = {0.0f, 0.0f, 1.0f};
    GXColor green[6] = {{0x00, 0xFF, 0x00, 0x00}, {0x00, 0xFF, 0x00, 0x00}, {0x00, 0xFF, 0x00, 0x00},
                          {0x00, 0xFF, 0x00, 0x00}, {0x00, 0xFF, 0x00, 0x00}, {0x00, 0xFF, 0x00, 0x00}};
    s32 i;

    *axis = z;
    for (i = 0; i < 6; i++) {
        colors[i] = green[i];
    }
    *size = 200.0f;
}

static void phys_stripped_yellow(GXColor *color) {
    GXColor yellow = {0xFF, 0xFF, 0x00, 0x00};
    *color = yellow;
}
