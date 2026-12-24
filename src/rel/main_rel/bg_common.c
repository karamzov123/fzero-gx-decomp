/* Built with -fp_contract off (TU-wide build setting, MWCC's default; SMB1's game code from the same engine builds this way).
 * Retail fuses only the sums of squares and cross products of the math library's inline-asm kernels. */
#include "dolphin/gx/GXStruct.h"
#include "fpscr.h"
#include "game/scene_models.h"
#include "dol/av_model.h"
#include "rel/main_rel/load_api.h"
#include "rel/main_rel/objput_api.h"
#include "rel/main_rel/sound_se.h"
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
#include "rel/main_rel/heap.h"
#include <dolphin/os/OSThread.h>
#include "types.h"
#include "game/spot_light.h"
#include "version.h"
#include "game/vec3.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/background_curve.h"
#include "dolphin/ar.h"

typedef struct {
    u32 head;
    u8 *names[8];
    u32 tail[2];
} BgCommonEventNames;

typedef struct {
    s32 type;
    char *str;
} BackgroundNameRule;

typedef struct {
    u8 vtx[4];
    f32 normal[3];
} StarterBoxFace;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} StarterBoxVertex;

extern BgCommonEventNames bg_common_replay_event_names;
extern BackgroundNameRule bg_common_object_rules[8];
extern StarterBoxFace starter_box_faces[6];
extern StarterBoxVertex starter_box_vertices[8];

#include "game/main_rel/rain.h"

/* GFZJ01 ships its own build of this file: the source is nine lines shorter before the
   debug calls below (their __LINE__ arguments). */
#if VERSION == VERSION_JPN
#define BG_COMMON_LINE(usa) ((usa) - 9)
#else
#define BG_COMMON_LINE(usa) (usa)
#endif




typedef struct {
    f32 x;
    f32 y;
    f32 z;
} StarterVec;

typedef struct {
    StarterVec dir;
    StarterVec up;
} StarterBasis;

typedef struct {
    f32 pos[3];
    StarterVec start;
    StarterVec mid;
    StarterVec end;
    StarterBasis basis;
    u8 mtx[0x30];
    f32 angle;
    u16 timer;
    u8 seconds_left;
    u8 hidden;
    s16 rot_y;
    s16 rot_vel;
    s16 rot_accel;
    s16 rot_jerk;
} StarterRecord;

extern void bg_noise_setup_tev();
extern void *ord_tbl_get_entry(s32 index);
extern void sun_flare_draw_node(void *);
extern void starter_load_compo(void);
extern void starter_free_compo(void);
#ifdef __MWERKS__
extern void avline_set_line_width(s32 line_width);
#else
extern void avline_set_line_width(u8 line_width);
#endif
extern void avline_set_blend(s32 type, s32 src, s32 dst, s32 op);
extern void avline_queue_seg_list(u16 n, void *src);
extern u8 get_line_active;
extern void *starter_compo_images[2];
extern s32 OSIsThreadTerminated(void *thread);
extern void OSCancelThread(void *thread);
extern void load_cancel_all(void);
extern void load_free_slot_at(s32 addr, s32 free_locked);


extern void start_gate_init(void);
extern s32 bg_common_register_entry(u32 rule, CourseObject *object);
extern void background_for_each_named_object(CourseObject *, s32, void *, void *);
extern void bg_noise_init(void);
extern void bg_noise_update(void);
extern void start_gate_update(void);


typedef struct {
    CourseObject *frame_object;
    CourseObject *panel1_object;
    CourseObject *panel2_object;
    s16 countdown_frame;
} StartGateState;


extern void start_gate_update_view(void);

/* .bss, in retail order: the two `= 0` scalars come first, the rest in first-use order */
uintptr_t starter_compo_jpeg_work = 0;
uintptr_t starter_compo_jpeg = 0;
u32 bg_common_marker_object_ids[2];
f32 bg_noise_level;
s32 starter_path_random;
StarterRecord starter_states[4];
StartGateState start_gate_state;
volatile s32 starter_compo_state; /* loader state, written by the loader thread starter_compo_decode_thread: 0 busy, 1 done, 2 cancel */
u32 starter_compo_sizes[210];
ARQRequest starter_compo_arq_request;
u32 starter_compo_aram_addrs[210];

/* texture streaming (starter_load_compo) and the loader thread (starter_compo_read_done_callback) */
u32 starter_compo_arc_addr;
u32 starter_compo_max_jpeg_size;
u32 starter_compo_image_size;
volatile u8 starter_compo_image_index; /* double-buffer index, flipped by the loader thread starter_compo_decode_thread */
u8 starter_compo_tex_obj_count;
uintptr_t starter_compo_tex_objs[3];
OSThread starter_compo_thread;
u8 starter_compo_thread_stack[0x1000] __attribute__((aligned(32)));

// Init handler shared by all backgrounds.
void bg_common_init(void) {
    start_gate_init();
    background_for_each_named_object(stcoli_data->objects, stcoli_data->object_count,
               bg_common_object_rules, bg_common_register_entry);
    bg_noise_init();
    bg_common_marker_object_ids[0] = -1;
    bg_common_marker_object_ids[1] = -1;
}

// bg_common_start: empty in retail (single blr).
void bg_common_start(void) {
}

void bg_common_update(void) {
    bg_noise_update();
    start_gate_update();
}

// bg_common_exit: empty in retail (single blr).
void bg_common_exit(void) {
}

// Draw handler shared by all backgrounds; the start gate view is skipped in modes 10 and 14.
void bg_common_draw(void) {
    s16 state = mode_current;

    if (state != 10 && state != 14) {
        start_gate_update_view();
    }
}


void spot_light_init_peek(SpotLight *light) {
    light->peek.count = light->point_count;
    light->peek.points = light->peek_points;
}


void spot_light_exit(SpotLight *light) {
    if (light->point_count != 0) {
        peek_z_remove_node(&light->peek);
    }
}


void spot_light_update_rot(SpotLight *light, u32 view_count_mask) {
    CourseObject *obj;
    CourseObjectAnim *anim;
    f32 t;
    f32 len;

    if (!((light->flags >> 30) & 1)) {
        return;
    }
    obj = light->object;
    anim = obj->anim;
    if (obj == 0) {
        return;
    }
    if (anim == 0) {
        return;
    }
    t = current_background.frames_f32[0] - anim->start;
    len = anim->end - anim->start;
    if (obj->anim_flags & 1) {
        if (t > len) {
            t = len;
        }
    } else {
        t -= len * fpscr_floor(t / len);
    }
    t += anim->start;
    t /= 6.0e1f;
    if (anim->rot[0].keys != 0) {
        obj->rot_x = 182.04445f * bg_curve_eval(t, anim->rot[0].count, anim->rot[0].keys);
    }
    if (anim->rot[1].keys != 0) {
        obj->rot_y = 182.04445f * bg_curve_eval(t, anim->rot[1].count, anim->rot[1].keys);
    }
    if (anim->rot[2].keys != 0) {
        obj->rot_z = 182.04445f * bg_curve_eval(t, anim->rot[2].count, anim->rot[2].keys);
    }
}


/* bg_common.c .data 0x3F188..0x3F428 in retail order */
u8 bg_common_str_overtake[0xC] __attribute__((aligned(8))) = {
    0x4FU, 0x56U, 0x45U, 0x52U, 0x54U, 0x41U, 0x4BU, 0x45U, 0x00U, 0x00U, 0x00U, 0x00U
};
char bg_common_str_jump[5] __attribute__((aligned(4))) = "JUMP";
char bg_common_str_enemyhit[9] __attribute__((aligned(4))) = "ENEMYHIT";
char bg_common_str_wallhit[8] __attribute__((aligned(8))) = "WALLHIT";
char bg_common_str_sidebyside[11] __attribute__((aligned(8))) = "SIDEBYSIDE";
char bg_common_str_start[6] __attribute__((aligned(4))) = "START";
char bg_common_str_goal[5] __attribute__((aligned(4))) = "GOAL";
BgCommonEventNames bg_common_replay_event_names __attribute__((aligned(4))) = {
    0x4C415000U,
    {
    (u8 *)&bg_common_str_overtake,
    (u8 *)&bg_common_str_jump,
    (u8 *)&bg_common_str_enemyhit,
    (u8 *)&bg_common_str_wallhit,
    (u8 *)&bg_common_str_sidebyside,
    (u8 *)&bg_common_str_start,
    (u8 *)&bg_common_str_goal,
    (u8 *)&bg_common_replay_event_names,
    },
    { 0x00000003U, 0x00000000U },
};
char bg_common_str_noise[7] __attribute__((aligned(8))) = "_NOISE";
char bg_common_str_gatewaku01[11] __attribute__((aligned(8))) = "GATEWAKU01";
char bg_common_str_gatewaku02[11] __attribute__((aligned(4))) = "GATEWAKU02";
char bg_common_str_gatepanel01[12] __attribute__((aligned(8))) = "GATEPANEL01";
char bg_common_str_gatepanel02[12] __attribute__((aligned(4))) = "GATEPANEL02";
char bg_common_str_flag[5] __attribute__((aligned(8))) = "FLAG";
char bg_common_str_repairpoint[12] __attribute__((aligned(8))) = "REPAIRPOINT";
BackgroundNameRule bg_common_object_rules[8] __attribute__((aligned(4))) = {
    { 2, bg_common_str_noise },
    { 0, bg_common_str_gatewaku01 },
    { 0, bg_common_str_gatewaku02 },
    { 0, bg_common_str_gatepanel01 },
    { 0, bg_common_str_gatepanel02 },
    { 0, bg_common_str_flag },
    { 0, bg_common_str_repairpoint },
    { 3, 0 }
};
void *starter_compo_images[0x2] __attribute__((aligned(4))) = {
    0x00000000U, 0x00000000U
};
StarterBoxFace starter_box_faces[6] __attribute__((aligned(4))) = {
    { {0x00U, 0x01U, 0x03U, 0x02U}, {1.0f, 0.0f, 0.0f} },
    { {0x00U, 0x04U, 0x05U, 0x01U}, {0.0f, 1.0f, 0.0f} },
    { {0x00U, 0x02U, 0x06U, 0x04U}, {0.0f, 0.0f, 1.0f} },
    { {0x04U, 0x06U, 0x07U, 0x05U}, {-1.0f, 0.0f, 0.0f} },
    { {0x02U, 0x03U, 0x07U, 0x06U}, {0.0f, -1.0f, 0.0f} },
    { {0x01U, 0x05U, 0x07U, 0x03U}, {0.0f, 0.0f, -1.0f} }
};
StarterBoxVertex starter_box_vertices[8] __attribute__((aligned(4))) = {
    { 22.2999992f, 7.80000019f, 14.6000004f },
    { 22.2999992f, 7.80000019f, -6.69999981f },
    { 22.2999992f, -7.0f, 14.6000004f },
    { 22.2999992f, -7.0f, -6.69999981f },
    { -22.2999992f, 7.80000019f, 14.6000004f },
    { -22.2999992f, 7.80000019f, -6.69999981f },
    { -22.2999992f, -7.0f, 14.6000004f },
    { -22.2999992f, -7.0f, -6.69999981f }
};
char bg_common_str_bg_common_c[12] __attribute__((aligned(4))) = "bg_common.c";

#include "mathutil.h"
#include "mathutil_lc.h"
#include "mathutil_vec_cross_prod.h"
#include "mathutil_vec_distance_sq.h"
#include "psvec.h"
#include "rel/main_rel/bg_lig.h"
#include "rel/main_rel/camera.h"

#ifndef GAME_MAIN_REL_BG_LIG_TYPES_H
#define GAME_MAIN_REL_BG_LIG_TYPES_H


#endif  // GAME_MAIN_REL_BG_LIG_TYPES_H
#ifndef GAME_MAIN_REL_CAMERA_TYPES_H
#define GAME_MAIN_REL_CAMERA_TYPES_H

#ifndef GAME_VEC3_H
#define GAME_VEC3_H

#endif  // GAME_VEC3_H

typedef struct {
    u8 data[0x10];
} CamEntry;

#endif  // GAME_MAIN_REL_CAMERA_TYPES_H

/* end game/main_rel/camera_types.h */
/* game/vec3.h: inlined above */


extern s32 project_z_to_depth24(f32);
extern void project_points_to_screen(s32, const Vec3 *, PeekZPoint *);
extern void mathutil_mtxA_set_3x3_identity(void);
extern void mathutil_mtxA_rotate_x(s32);
extern void mathutil_mtxA_rotate_y(s32);
extern void mathutil_mtxA_rotate_z(s32);
extern void objput_queue_model(void *);
extern void objput_set_z_mode(u8 compareEnable, u8 compareFunc, u8 updateEnable);
extern void objput_set_mul_color(f32, f32, f32, f32);
extern void objput_set_add_color(f32, f32, f32, f32);
static inline f32 bg_common_vec_len_sq(const void *v)
{
    f32 x = ((const Vec3 *)v)->x;
    f32 y = ((const Vec3 *)v)->y;
    f32 z = ((const Vec3 *)v)->z;

    return mathutil_sum_of_sq_3(x, y, z);
}


void spot_light_draw(SpotLight *light, u32 view_count_mask) {
    struct AvModel *model;
    CourseObject *object;
    struct AvModel *beam_model;
    f32 radius_growth, radius_base, color_b, color_g, inv_flare_model_radius, beam_length, dist, scratch_size, beam_radius, t, radius, fade, inv_beam_model_radius, scratch_factor;
    f32 zero, half_length, scratch_value, unused_float_a, old_visibility, view_z;
    s32 roll_angle;
    s16 base_angle, angle, segment_count;
    f32 remain, intensity, scratch, unused_float_b, facing, halo_intensity, unused_float_c;
    u32 depth24, unused_word_a;
    PeekZPoint *peek_point;
    f32 prev_visibility, unused_float_d, visible_count;
    Vec3 *point;
    s32 remaining;
    f32 distance, glow_gain, glow_excess, unused_float_e, glow_scale, unused_float_f, glow_alpha, unused_float_g, flare_excess, unit, unused_float_h, unused_float_i, flare_alpha;
    u32 unused_word_b, unused_word_c;
    f32 mtx[12];
    f32 proj_params[7];
    Vec3 beam_dir;
    Vec3 light_color;
    Vec3 light_pos;
    s32 i;
    object = light->object;
    beam_model = effect_models->entries[EFFECT_MODEL_20].model;
    light_color = light->color;
    if (((light->flags >> 30) & 1) != 0) {
        beam_length = object->scale.x;
        scratch_factor = 1.0f / beam_length;
        beam_radius = object->scale.z;
        inv_beam_model_radius = 1.0f / beam_model->radius;
        mathutil_mtxA_from_mtxB_translate((CamEntry *)&object->pos);
        mathutil_mtxA_rotate_z(object->rot_z);
        mathutil_mtxA_rotate_y(object->rot_y);
        mathutil_mtxA_rotate_x(object->rot_x);
    } else {
        beam_length = light->length;
        scratch_factor = 1.0f / beam_length;
        beam_radius = light->radius;
        inv_beam_model_radius = 1.0f / beam_model->radius;
        mathutil_mtxA_from_mtxB_translate((CamEntry *)&light->pos);
        mathutil_mtxA_rotate_z(light->rot_z);
        mathutil_mtxA_rotate_y(light->rot_y);
        mathutil_mtxA_rotate_x(light->rot_x);
    }
    half_length = 0.5f * beam_length;
    zero = 0.0f;
    light_pos.y = zero;
    light_pos.x = half_length;
    light_pos.z = zero;
    if (test_sphere_in_frustum(&light_pos, half_length + 5.0f * beam_radius) == 0) {
        old_visibility = light->visibility;
        light->visibility = old_visibility + 0.2f * (-1.0f - old_visibility);
    } else {
        scratch_value = 0.0f;
        mathutil_mtxA_tf_vec_xyz(&beam_dir, 1.0f, scratch_value, scratch_value);
        psvec_set(&light_pos, mathutilData->mtxA[2][3], mathutilData->mtxA[1][3], mathutilData->mtxA[0][3]);
        view_z = light_pos.z;
        if (view_z < 0.0f) {
            roll_angle = ((32768.0f * light_pos.x + 16384.0f * light_pos.y) / view_z);
        } else {
            roll_angle = 0;
        }
        objput_set_z_mode(1, 3, 0);
        scratch_value = 0.0f;
        objput_set_add_color(scratch_value, scratch_value, scratch_value, scratch_value);
        if (((light->flags >> 27) & 1) == 0) {
            scratch_value = beam_dir.z;
            if (scratch_value < 0.0f) {
                fade = 1.0f + scratch_value;
            } else {
                fade = 1.0f;
            }
            objput_set_mul_color(light_color.x * fade, (color_g = light_color.y) * (intensity = fade), (color_b = light_color.z) * (scratch = fade), fade);
            dist = 0.0f;
            base_angle = roll_angle;
            radius_base = 1.0f;
            segment_count = 0;
            radius_growth = 2.0f;
            scratch_size = 0.25f;
            for (; dist < beam_length; dist = dist + scratch_size * radius) {
                t = dist * scratch_factor;
                radius = beam_radius * (radius_base + radius_growth * t);
                if (test_sphere_in_frustum(&beam_model->center, radius) != 0) {
                    angle = (base_angle + (s32)(98304.0f * t));
                    remain = 1.0f - t;
                    if (remain < 1.0f) {
                        intensity = remain * fade;
                        objput_set_mul_color(light_color.x * intensity, color_g * intensity, color_b * intensity, intensity);
                    }
                    mathutil_mtxA_push();
                    scratch = 0.0f;
                    mathutil_mtxA_translate_xyz(dist, scratch, scratch);
                    mathutil_mtxA_set_3x3_identity();
                    mathutil_mtxA_rotate_z(angle);
                    mathutil_mtxA_scale_uniform(radius * inv_beam_model_radius);
                    objput_queue_model(beam_model);
                    mathutil_mtxA_pop();
                    segment_count++;
                    if (segment_count > 100) {
                        OSPanic(bg_common_str_bg_common_c, 505, "SPOT LIGHT DISP OVER(length/width)");
                    }
                }
            }
        }
        scratch_size = 3.0f * beam_radius;
        if (test_sphere_in_frustum(&beam_model->center, scratch_size) != 0) {
            facing = 1.0f + beam_dir.z;
            halo_intensity = 0.2f + 0.4f * facing;
            objput_set_mul_color(light_color.x * halo_intensity, light_color.y * halo_intensity, light_color.z * halo_intensity, halo_intensity);
            mathutil_mtxA_push();
            mathutil_mtxA_set_3x3_identity();
            mathutil_mtxA_rotate_z((s16)((s16)roll_angle << 1));
            mathutil_mtxA_scale_uniform(scratch_size * inv_beam_model_radius);
            objput_queue_model(beam_model);
            mathutil_mtxA_pop();
        }
        if (light->point_count == 0 || light_pos.z > -(scratch_size = scratch_size + dist)) {
            light->visibility = 1.0f;
        } else {
            GXGetProjectionv(proj_params);
            depth24 = project_z_to_depth24(light_pos.z + scratch_size);
            peek_point = light->peek.points;
            visible_count = 0.0f;
            for (i = 0; i < light->point_count; i++) {
                if (peek_point->depth > depth24) {
                    visible_count += 1.0f;
                }
                peek_point++;
            }
            if (0.0f == visible_count) {
                visible_count = -0.1f;
            }
            prev_visibility = light->visibility;
            light->visibility = prev_visibility + 0.25f * (visible_count - prev_visibility);
            remaining = light->point_count;
            point = light->points;
            for (; remaining > 0; remaining--) {
                *point++ = light_pos;
            }
            project_points_to_screen(light->point_count, light->points, light->peek.points);
            peek_z_add_node(&light->peek);
        }
        if (light->visibility > 0.0f) {
            if (beam_dir.z > 0.6f) {
                glow_gain = 2.5f;
                glow_excess = beam_dir.z - 0.6f;
                scratch_factor = glow_gain * glow_excess;
                glow_scale = 0.4f;
                model = effect_models->entries[EFFECT_MODEL_23].model;
                scratch_size = glow_scale * (beam_radius * (1.0f + 2.0e1f * scratch_factor));
                if (test_sphere_in_frustum(&model->center, scratch_size) != 0) {
                    mathutil_mtxA_push();
                    glow_alpha = scratch_factor * light->visibility;
                    objput_set_mul_color(light_color.x * glow_alpha, light_color.y * glow_alpha, light_color.z * glow_alpha, glow_alpha);
                    mathutil_mtxA_set_3x3_identity();
                    mathutil_mtxA_to_mtx(mtx);
                    mathutil_mtxA_from_identity();
                    distance = mathutil_sqrt(bg_common_vec_len_sq(&light_pos));
                    mathutil_mtxA_scale_uniform(1.0f / distance);
                    mathutil_mtxA_mult_right(mtx);
                    mathutil_mtxA_scale_uniform(scratch_size * inv_beam_model_radius);
                    objput_queue_model(model);
                    mathutil_mtxA_pop();
                }
            }
            model = effect_models->entries[EFFECT_MODEL_20].model;
            if (beam_dir.z > 0.85f) {
                flare_excess = beam_dir.z - 0.85f;
                unit = 1.0f;
                inv_flare_model_radius = unit / model->radius;
                scratch_factor = 6.6666665f * flare_excess;
                scratch_size = 1.5f * (beam_radius * (unit + 3.0e1f * scratch_factor));
                if (test_sphere_in_frustum(&model->center, scratch_size) != 0) {
                    mathutil_mtxA_push();
                    flare_alpha = 0.5f * scratch_factor * light->visibility;
                    objput_set_mul_color(light_color.x * flare_alpha, light_color.y * flare_alpha, light_color.z * flare_alpha, flare_alpha);
                    mathutil_mtxA_set_3x3_identity();
                    mathutil_mtxA_rotate_z((s16)(-roll_angle));
                    mathutil_mtxA_to_mtx(mtx);
                    mathutil_mtxA_from_identity();
                    distance = mathutil_sqrt(bg_common_vec_len_sq(&light_pos));
                    mathutil_mtxA_scale_uniform(1.0f / distance);
                    mathutil_mtxA_mult_right(mtx);
                    mathutil_mtxA_scale_uniform(scratch_size * inv_flare_model_radius);
                    objput_queue_model(model);
                    mathutil_mtxA_pop();
                }
            }
        }
        scratch_value = 1.0f;
        objput_set_mul_color(scratch_value, scratch_value, scratch_value, scratch_value);
        scratch_value = 0.0f;
        objput_set_add_color(scratch_value, scratch_value, scratch_value, scratch_value);
        objput_set_z_mode(1, 3, 1);
    }
}

// Resets the noise scroll and sets the noise TEV callback.
void bg_noise_init(void) {
    bg_noise_level = 0.0f;
    current_background.material_callbacks[2] = bg_noise_setup_tev;
}

void bg_noise_update(void) {
    f32 current = bg_noise_level;

    if (current > 0.0f) {
        bg_noise_level = current - 0.01f;
    }
}

extern void bg_noise_setup_tev();
extern void *ord_tbl_get_entry(s32 index);
extern void sun_flare_draw_node(void *);
extern void starter_load_compo(void);
extern void starter_free_compo(void);
#ifdef __MWERKS__
extern void avline_set_line_width(s32 line_width);
#else
extern void avline_set_line_width(u8 line_width);
#endif
extern void avline_set_blend(s32 type, s32 src, s32 dst, s32 op);
extern void avline_queue_seg_list(u16 n, void *src);
extern u8 get_line_active;
extern void *starter_compo_images[2];
extern s32 OSIsThreadTerminated(void *thread);
extern void OSCancelThread(void *thread);
extern void load_cancel_all(void);
extern void load_free_slot_at(s32 addr, s32 free_locked);
extern u32 bg_common_marker_object_ids[2];


extern u16 effect_rand15(void);
extern void gx_cache_set_ind_tex_mtx(int, void *, s8);
extern void gx_cache_set_ind_tex_order(s32, s32, s32);
extern void gx_cache_set_ind_tex_coord_scale(s32, s32, s32);
extern void gx_cache_set_tev_ind_warp(s32, s32, u8, u8, s32);

typedef struct {
    s32 tev_stage;
    s32 tex_coord;
    s32 tex_mtx;
    s32 tex_map;
    s32 ind_stage;
    s32 post_mtx;
    s32 av_ind_mtx;
    s32 ind_mtx;
    s32 cleared_20;
    s32 copied_24;
    s32 copied_28;
} BgTexState;

typedef struct {
    u8 pad_0[0xC];
    BgTexState state;
} BgMaterialCall;

#define CLAMP(x, lo, hi) ((x) < (lo) ? (lo) : ((x) > (hi) ? (hi) : (x)))

void bg_noise_setup_tev(BgMaterialCall *obj) {
    f32 mtx[2][3];
    BgTexState s;
    f32 scale;
    f32 v;

    s = obj->state;
    gx_cache_load_tex_obj(((AvModel *)effect_models->entries[EFFECT_MODEL_27].model)->textureObjects, s.tex_map);

    scale = 2.0f * bg_noise_level;
    v = (((u16)effect_rand15() / 32767.0f - 0.5) * CLAMP(scale, 0.0, 3.0));
    mtx[0][0] = v;
    mtx[0][1] = 0.0f;
    mtx[0][2] = 0.0f;
    mtx[1][0] = 0.0f;
    mtx[1][1] = v;
    mtx[1][2] = 0.0f;
    gx_cache_set_ind_tex_mtx(s.ind_mtx, mtx, 1);

    gx_cache_set_tex_coord_gen2(s.tex_coord, 1, 4, 0x3c, 0, 0x7d);
    gx_cache_set_ind_tex_order(s.ind_stage, s.tex_coord, s.tex_map);
    gx_cache_set_ind_tex_coord_scale(s.ind_stage, 0, 0);
    gx_cache_set_tev_ind_warp(0, s.ind_stage, 1, 0, s.ind_mtx);

    s.ind_stage++;
    s.tex_coord++;
    s.ind_mtx++;
    obj->state = s;
}

extern void mathutil_mtxA_from_rotate_z(s16 angle);


void sun_flare_init(CourseFlare *flare, f32 target, u32 num) {
    s32 j;
    Vec3 *offset;
    u32 value;
    u32 count;
    AvModel *model;
    s32 i;

    if (flare->object != NULL) {
        value = num & 0xff;
        for (i = 0; i < 4; i++) {
            flare->peek[i].node.count = flare->count[i];
            flare->peek[i].node.points = flare->peek[i].points;
            memset(flare->visibility[i], 0, (u32)(4.0f * flare->count[i]));
            flare->target[i] = target;
            count = (value < 0x14) ? value : 0x14;
            flare->count[i] = (s32)count;
            offset = flare->offsets[i];
            model = flare->object->models->lods->model;
            j = flare->count[i];
            while (j > 0) {
                mathutil_mtxA_from_rotate_z(((4.0f * j) / flare->count[i] * 65536.0f));
                mathutil_mtxA_tf_vec_xyz(offset, 0.3f * model->radius * (j / flare->count[i]), 0.0f, 0.0f);
                j--;
                offset++;
            }
        }
    }
}

void sun_flare_exit(CourseFlare *flare) {
    s32 i;
    CourseFlarePeek *peek;

    peek = flare->peek;
    for (i = 4; i > 0; i--) {
        peek_z_remove_node(&peek->node);
        peek++;
    }
}

typedef void (*OrdTblCallback)(void *);

typedef struct OrdTblCallbackNode {
    u8 pad0[4];
    OrdTblCallback callback;
    void *context;
} OrdTblCallbackNode;

extern OrdTblCallbackNode *ord_tbl_alloc_node(s32 size);
extern void ord_tbl_insert_node(void *tblEntry, OrdTblCallbackNode *newNode);

void sun_flare_draw(CourseFlare *flare) {
    void *value;
    OrdTblCallbackNode *object;

    if (flare->object != NULL) {
        value = ord_tbl_get_entry(0);
        object = ord_tbl_alloc_node(sizeof(OrdTblCallbackNode));
        if (object != 0) {
            object->callback = sun_flare_draw_node;
            object->context = flare;
            ord_tbl_insert_node(value, object);
        }
    }
}

#include "mathutil_lc.h"
#include "psvec.h"


extern s32 project_z_to_depth24(f32);
extern void project_points_to_screen(s32, const Vec3 *, PeekZPoint *);
extern void mathutil_mtxA_set_3x3_identity(void);
extern void mathutil_mtxA_rotate_x(s32);
extern void mathutil_mtxA_rotate_y(s32);
extern void mathutil_mtxA_rotate_z(s32);
extern void objput_set_z_mode(u8 compareEnable, u8 compareFunc, u8 updateEnable);
extern void objput_set_mul_color(f32, f32, f32, f32);
extern void objput_set_add_color(f32, f32, f32, f32);
extern void get_perspective(f32 *, f32 *, f32 *, f32 *);
extern void gx_cache_set_alpha_update(u8);


void sun_flare_draw_node(void *ord_node) {
    f32 zero;
    f32 unit;
    f32 view_z;
    f32 scratch_value;
    f32 inv_z;
    f32 proj_y;
    f32 proj_x;
    s32 remaining;
    f32 *vis;
    PeekZPoint *peek_point;
    f32 prev_vis;
    f32 prev_vis_opaque;
    f32 prev_vis_hidden;
    Vec3 *points;
    s32 point_count;
    Vec3 *offset;
    Vec3 *point;
    f32 near_margin;
    f32 min_visibility;
    f32 count_scale;
    s32 sample;
    f32 *vis_ptr;
    f32 view_len;
    f32 limit_low;
    f32 intensity_clamped;
    f32 limit_high;
    f32 angle_base;
    f32 angle_offset;
    f32 size_base;
    f32 size;
    f32 halo_angle_range;
    f32 halo_angle_base;
    f32 max_intensity;
    f32 halo_size;
    struct { u32 a[12]; } mtx;
    struct { f32 a[7]; } proj_params;
    Vec3 view_pos;
    f32 fovy;
    f32 aspect;
    f32 near_z;
    f32 far_z;
    s32 sun_depth;
    AvModel *halo_model;
    s32 angle_acc;
    s32 ray_count;
    CourseObject *object;
    s32 halo_angle;
    AvModel *ray_model;
    AvModel *sun_model;
    s32 angle;
    f32 vis_value;
    f32 screen_x;
    f32 screen_y;
    f32 visibility_sum;
    f32 ray_dim;
    f32 near_scale;
    f32 inv_proj_y;
    f32 intensity;
    f32 *visibility;
    Vec3 *offsets;
    s32 view;
    CourseFlare *flare;
    PeekZNode *node;

    view = camera_get_current_view();
    get_perspective(&fovy, &aspect, &near_z, &far_z);
    flare = ((OrdTblCallbackNode *)ord_node)->context;
    object = flare->object;
    sun_model = object->models->lods->model;
    mathutil_mtxA_from_mtxB();
    mathutil_mtxA_translate(&object->pos);
    mathutil_mtxA_rotate_z(object->rot_z);
    mathutil_mtxA_rotate_y(object->rot_y);
    mathutil_mtxA_rotate_x(object->rot_x);
    mathutil_mtxA_scale(&object->scale);
    mathutil_mtxA_translate(&sun_model->center);
    zero = 0.0f;
    objput_set_add_color(zero, zero, zero, zero);
    GXGetProjectionv((f32 *)&proj_params);
    unit = 1.0f;
    inv_proj_y = unit / proj_params.a[3];
    view_z = mathutilData->mtxA[2][3];
    psvec_set(&view_pos, view_z, mathutilData->mtxA[1][3], mathutilData->mtxA[0][3]);
    if (!(view_z >= -near_z)) {
        inv_z = unit / view_z;
        proj_y = (view_pos.y * proj_params.a[3]);
        proj_x = (inv_z * (view_pos.x * proj_params.a[1]));
        node = &flare->peek[view].node;
        screen_x = proj_params.a[2] + proj_x;
        screen_y = proj_params.a[4] + inv_z * proj_y;
        sun_depth = project_z_to_depth24(view_z + sun_model->radius);
        peek_point = node->points;
        visibility = flare->visibility[view];
        vis = visibility;
        for (remaining = flare->count[view]; remaining > 0; remaining--) {
            if (peek_point->depth > sun_depth) {
                prev_vis = *vis;
                scratch_value = 0.5f;
                *vis = prev_vis + scratch_value * (flare->target[view] - prev_vis);
            } else if (peek_point->alpha == 255) {
                prev_vis_opaque = *vis;
                scratch_value = 0.5f;
                *vis = prev_vis_opaque + scratch_value * (-0.1f - prev_vis_opaque);
            } else {
                prev_vis_hidden = *vis;
                scratch_value = 0.5f;
                *vis = prev_vis_hidden + scratch_value * (-0.1f - prev_vis_hidden);
            }
            vis++;
            peek_point++;
        }
        points = flare->points[view];
        offsets = flare->offsets[view];
        point_count = flare->count[view];
        offset = offsets;
        point = points;
        for (remaining = point_count; remaining > 0; remaining--) {
            *point = view_pos;
            point->x += offset->x;
            point->y += offset->y;
            offset++;
            point++;
        }
        project_points_to_screen(flare->count[view], points, node->points);
        peek_z_add_node(node);
        mathutil_mtxA_set_3x3_identity();
        mathutil_mtxA_to_mtx(&mtx);
        near_margin = 1.0f;
        near_scale = -(near_margin + near_z) / view_pos.z;
        mathutil_mtxA_from_identity();
        mathutil_mtxA_scale_uniform(near_scale);
        mathutil_mtxA_mult_right(&mtx);
        visibility_sum = 0.0f;
        vis_ptr = visibility;
        psvec_set(&view_pos, mathutilData->mtxA[2][3], mathutilData->mtxA[1][3], mathutilData->mtxA[0][3]);
        mathutil_mtxA_push();
        count_scale = flare->count[view];
        min_visibility = visibility_sum;
        for (sample = count_scale; sample > 0; sample--) {
            scratch_value = *vis_ptr;
            if (scratch_value < min_visibility) {
            } else {
                visibility_sum += scratch_value;
            }
            vis_ptr++;
        }
        count_scale = 2.0f / count_scale;
        visibility_sum *= count_scale;
        visibility_sum -= 0.8f;
        view_len = view_pos.x;
        limit_high = view_pos.y;
        limit_low = view_pos.z;
        view_len = mathutil_sqrt(mathutil_sum_of_sq_3(view_len, limit_high, limit_low));
        limit_high = 1.0f;
        intensity = visibility_sum * (-view_pos.z / view_len);
        intensity_clamped = intensity;
        if (intensity > limit_high) {
            intensity_clamped = limit_high;
        } else {
            limit_low = 0.0f;
            if (intensity < limit_low) intensity_clamped = limit_low;
        }
        ray_dim = 1.0f - 0.7f * intensity_clamped;
        objput_set_z_mode(1, 3, 0);
        scratch_value = 8192.0f;
        angle_base = 24576.0f;
        ray_model = flare->model;
        angle = (angle_base + scratch_value * (0.7f * screen_x + screen_y));
        mathutil_mtxA_push();
        ray_count = flare->count[view];
        angle_acc = ray_count << 16;
        while (ray_count > 0) {
            vis_value = *visibility;
            if (!(vis_value <= 0.0f)) {
                mathutil_mtxA_push();
                mathutil_mtxA_translate(offsets);
                angle_offset = angle_acc / flare->count[view];
                mathutil_mtxA_rotate_z((s32)(angle + angle_offset));
                scratch_value = ray_dim * (vis_value * (8.0f / flare->count[view]));
                objput_set_mul_color(scratch_value, scratch_value, scratch_value, 1.0f);
                size_base = 0.2f;
                size = size_base * (1.0f + vis_value);
                scratch_value = (inv_proj_y * (size * -view_pos.z)) / (ray_model->radius * near_scale);
                mathutil_mtxA_scale_uniform(scratch_value);
                gx_cache_set_alpha_update(0);
                gxutil_load_pos_nrm_mtxA();
                objput_draw_model_immediate((void *)ray_model);
                gx_cache_set_alpha_update(1);
                mathutil_mtxA_pop();
            }
            angle_acc -= 0x10000;
            ray_count--;
            visibility++;
            offsets++;
        }
        mathutil_mtxA_pop();
        scratch_value = 1.0f;
        objput_set_mul_color(scratch_value, scratch_value, scratch_value, scratch_value);
        objput_set_z_mode(1, 3, 1);
        scratch_value = 0.5f * screen_y;
        halo_angle_range = 4096.0f;
        halo_angle_base = 24576.0f;
        halo_model = flare->model;
        halo_angle = (halo_angle_base + halo_angle_range * (screen_x + scratch_value));
        if (intensity > 0.0f) {
            objput_set_z_mode(1, 3, 0);
            mathutil_mtxA_rotate_z((s16)halo_angle);
            max_intensity = 1.0f;
            scratch_value = intensity;
            if (intensity > max_intensity) scratch_value = max_intensity;
            objput_set_mul_color(scratch_value, scratch_value, scratch_value, 1.0f);
            halo_size = 4.0f;
            scratch_value = halo_size * -view_pos.z;
            scratch_value *= inv_proj_y;
            scratch_value /= (halo_model->radius * near_scale);
            mathutil_mtxA_scale_uniform(scratch_value);
            gx_cache_set_alpha_update(0);
            gxutil_load_pos_nrm_mtxA();
            objput_draw_model_immediate((void *)halo_model);
            gx_cache_set_alpha_update(1);
            scratch_value = 1.0f;
            objput_set_mul_color(scratch_value, scratch_value, scratch_value, scratch_value);
            objput_set_z_mode(1, 3, 1);
        }
        mathutil_mtxA_pop();
    }
}

void starter_init(void) {
    starter_load_compo();
}

#include "mathutil_lc.h"
extern void bg_noise_setup_tev();
extern void *ord_tbl_get_entry(s32 index);
extern void sun_flare_draw_node(void *);
extern void starter_load_compo(void);
extern void starter_free_compo(void);
#ifdef __MWERKS__
extern void avline_set_line_width(s32 line_width);
#else
extern void avline_set_line_width(u8 line_width);
#endif
extern void avline_set_blend(s32 type, s32 src, s32 dst, s32 op);
extern void avline_queue_seg_list(u16 n, void *src);
extern u8 get_line_active;
extern void *starter_compo_images[2];
extern s32 OSIsThreadTerminated(void *thread);
extern void OSCancelThread(void *thread);
extern void load_cancel_all(void);
extern void load_free_slot_at(s32 addr, s32 free_locked);
extern u32 bg_common_marker_object_ids[2];


extern s32 starter_path_random;
#include "mathutil_data.h"

extern void camera_reset_viewport(int);
extern void car_get_pos(s32, StarterVec *);
extern void car_get_body_mtx(s32, void *);
extern u32 game_rand_seed;
extern s32 camera_get_view_kind(s32);
extern void camera_reset_viewport(int);
void starter_calc_path(int index, int use_matrix);

// Start of the course: pick the camera pattern and reset every player's record.
static void starter_reset(void) {
    s32 count;
    StarterRecord *rec;
    s32 i;

    u32 seed = game_rand_seed * 0x676A4B6B + 0x33CB;
    game_rand_seed = seed;
    starter_path_random = (seed >> 16) & 0x7FFF;
    count = camera_get_view_count();
    for (i = 0; i < count; i++) {
        rec = &starter_states[i];
        if ((s16)camera_get_view_kind(i) == 1) {
            starter_calc_path(i, 1);
            camera_setup_view(i);
            switch (starter_path_random % 2) {
            case 0:
                rec->rot_vel = 600;
                rec->rot_accel = 0;
                rec->rot_jerk = 0;
                break;
            case 1:
            default:
                rec->rot_vel = 0;
                rec->rot_accel = 0;
                rec->rot_jerk = 0;
                break;
            }
            rec->angle = -20.0f;
            { struct VecWords { u32 a, b, c; };
              *(struct VecWords *)&rec->pos = *(struct VecWords *)&rec->start; }
            rec->hidden = 0;
            camera_reset_viewport(i);
        }
    }
}

void starter_calc_path(int index, int use_matrix) {
    static const StarterVec default_pos = { 0.0f, 0.0f, 0.0f };
    static const StarterBasis default_basis = { { 0.0f, 0.0f, 1.0f }, { 0.0f, 1.0f, 0.0f } };
    static const f32 start_far_dir = 1040.0f;
    static const f32 mid_up = 9.5f;
    static const f32 mid_dir = 40.0f;
    static const f32 start_high_up = 29.5f;
    static const f32 end_dir = 140.0f;
    static const f32 end_up = 109.5f;
    u32 id;
    StarterRecord *state;
    s32 car;
    StarterVec pos;
    f32 a;
    f32 b;

    id = index;
    camera_setup_view(index);
    car = camera_get_current_view_car();
    state = &starter_states[index];
    if (car == -1) {
        pos = default_pos;
        state->basis = default_basis;
        mathutil_mtx_from_identity(state->mtx);
    } else {
        mathutil_mtxA_push();
        car_get_pos(car, &pos);
        if (use_matrix != 0) {
            f32 zero;
            car_get_body_mtx(car, av_system_mathutil_data->mtxA);
            zero = 0.0f;
            mathutilData->mtxA[0][3] = zero;
            mathutilData->mtxA[1][3] = zero;
            mathutilData->mtxA[2][3] = zero;
            state->basis.dir.x = -av_system_mathutil_data->mtxA[0][2];
            state->basis.dir.y = -av_system_mathutil_data->mtxA[1][2];
            state->basis.dir.z = -av_system_mathutil_data->mtxA[2][2];
            state->basis.up.x = av_system_mathutil_data->mtxA[0][1];
            state->basis.up.y = av_system_mathutil_data->mtxA[1][1];
            state->basis.up.z = av_system_mathutil_data->mtxA[2][1];
            mathutil_mtxA_to_mtx(state->mtx);
        }
        mathutil_mtxA_pop();
    }

    switch (starter_path_random % 2) {
    case 0:
        a = start_far_dir;
        b = mid_up;
        break;
    case 1:
    default:
        a = mid_dir;
        b = start_high_up;
        break;
    }

    state->start.x = pos.x + state->basis.dir.x * a + state->basis.up.x * b;
    state->start.y = pos.y + state->basis.dir.y * a + state->basis.up.y * b;
    state->start.z = pos.z + state->basis.dir.z * a + state->basis.up.z * b;
    state->mid.x = pos.x + mid_dir * state->basis.dir.x + mid_up * state->basis.up.x;
    state->mid.y = pos.y + mid_dir * state->basis.dir.y + mid_up * state->basis.up.y;
    state->mid.z = pos.z + mid_dir * state->basis.dir.z + mid_up * state->basis.up.z;
    a = end_dir;
    b = end_up;
    state->end.x = pos.x + state->basis.dir.x * a + state->basis.up.x * b;
    state->end.y = pos.y + state->basis.dir.y * a + state->basis.up.y * b;
    state->end.z = pos.z + state->basis.dir.z * a + state->basis.up.z * b;
    camera_reset_viewport(id);
}

extern void bg_noise_setup_tev();
extern void *ord_tbl_get_entry(s32 index);
extern void sun_flare_draw_node(void *);
extern void starter_load_compo(void);
extern void starter_free_compo(void);
#ifdef __MWERKS__
extern void avline_set_line_width(s32 line_width);
#else
extern void avline_set_line_width(u8 line_width);
#endif
extern void avline_set_blend(s32 type, s32 src, s32 dst, s32 op);
extern void avline_queue_seg_list(u16 n, void *src);
extern u8 get_line_active;
extern void *starter_compo_images[2];
extern s32 OSIsThreadTerminated(void *thread);
extern void OSCancelThread(void *thread);
extern void load_cancel_all(void);
extern void load_free_slot_at(s32 addr, s32 free_locked);
extern u32 bg_common_marker_object_ids[2];

#ifndef GAME_MAIN_REL_BG_COMMON_TYPES_H
#define GAME_MAIN_REL_BG_COMMON_TYPES_H

#endif  // GAME_MAIN_REL_BG_COMMON_TYPES_H

extern u32 game_rand_seed;
extern s16 game_get_submode(void);
extern s32 camera_get_view_kind(s32);
extern u32 car_get_flags(s32);
extern s32 replay_is_playing(void);
extern u8 sound_starter_se_played;
extern void starter_calc_path(int, int);
extern void camera_reset_viewport(int);
extern void starter_compo_read_done_callback(void);
extern void ARQPostRequest(ARQRequest *, u32, u32, u32, uintptr_t, uintptr_t, u32, ARQCallback);


void Starter(void *countdown, f32 unused_value) {
    StarterRecord *rec;
    s32 view_count;
    s32 j;
    u8 phase;
    s32 elapsed, span, rest;
    s16 compo_frame;
    u16 frame;
    u16 now;

    frame = *(u16 *)countdown;
    start_gate_state.countdown_frame = frame;
    if (frame == 420) {
        starter_reset();
    }
    view_count = camera_get_view_count();
    for (j = 0; j < view_count; j++) {
        s32 bounds[5] = { 420, 360, 300, 40, 0 };
        rec = &starter_states[j];
        if (rec->hidden == 0 && (s16)camera_get_view_kind(j) == 1 && replay_is_playing() == 0) {
            now = *(u16 *)countdown;
            for (phase = 0; phase < 5; phase++) {
                if (now > bounds[phase]) break;
            }
            camera_setup_view(j);
            if ((car_get_flags(camera_get_current_view_car()) & 0x8000) == 0) {
                if ((game_race_state.flags & 0x100) != 0 && game_get_submode() == 40)
                    starter_calc_path(j, 1);
                else
                    starter_calc_path(j, 0);
            }
            camera_reset_viewport(j);
            span = bounds[phase - 1] - bounds[phase];
            elapsed = *(u16 *)countdown - bounds[phase];
            rest = span - elapsed;
            switch (phase) {
            case 1:
                rec->pos[0] = (rec->start.x * elapsed + rec->mid.x * rest) / span;
                rec->pos[1] = (rec->start.y * elapsed + rec->mid.y * rest) / span;
                rec->pos[2] = (rec->start.z * elapsed + rec->mid.z * rest) / span;
                rec->rot_y = rec->rot_vel * elapsed + (elapsed * (rec->rot_accel * elapsed)) / 2 + (elapsed * (elapsed * (rec->rot_jerk * elapsed))) / 6;
                break;
            case 2:
                rec->pos[0] = rec->mid.x;
                rec->pos[1] = rec->mid.y;
                rec->pos[2] = rec->mid.z;
                rec->angle = (-20.0f * elapsed + 15.0f * rest) / span;
                if (sound_starter_se_played == 0) {
                    sound_se_play(0xA9091800);
                    sound_starter_se_played = 1;
                }
                break;
            case 3:
                rec->pos[0] = rec->mid.x;
                rec->pos[1] = rec->mid.y;
                rec->pos[2] = rec->mid.z;
                break;
            case 4:
                rec->pos[0] = (rec->mid.x * elapsed + rec->end.x * rest) / span;
                rec->pos[1] = (rec->mid.y * elapsed + rec->end.y * rest) / span;
                rec->pos[2] = (rec->mid.z * elapsed + rec->end.z * rest) / span;
                rec->rot_y = rec->rot_vel * rest + (rest * (rec->rot_accel * rest)) / 2 + (rest * (rest * (rec->rot_jerk * rest))) / 6;
                sound_se_play(0xA9091900);
                break;
            }
            now = *(u16 *)countdown;
            rec->seconds_left = now / 60;
            rec->timer = now;
            if (phase == 4) {
                camera_setup_view(j);
                mathutil_mtxA_from_mtxB();
                if (test_sphere_in_frustum(rec, 5.0f) == 0) rec->hidden = 1;
                camera_reset_viewport(j);
            }
        }
    }
    if (starter_compo_state == 1) {
        s16 index;
        void *dest = (void *)starter_compo_jpeg;
        compo_frame = 178 - (start_gate_state.countdown_frame - 60) / 2;
        index = compo_frame < 0 ? 0 : compo_frame > 209 ? 209 : compo_frame;
        DCInvalidateRange(dest, starter_compo_sizes[index]);
        ARQPostRequest(&starter_compo_arq_request, 0, 1, 1, starter_compo_aram_addrs[index],
            starter_compo_jpeg, starter_compo_sizes[index], (ARQCallback)starter_compo_read_done_callback);
    }
}

#include "dolphin/types.h"
#include "dolphin/GXVert.h"

typedef struct { f32 x, y, z; } Vec;

#include "game/game_main.h"

extern u32 camera_get_current_view_kind(void);
extern void light_apply_set(u16 index);
extern s32 replay_is_playing(void);
extern void mathutil_mtxA_rotate_x(s32);
extern void mathutil_mtxA_rotate_y(s32);
extern void objput_set_z_mode(u8 compareEnable, u8 compareFunc, u8 updateEnable);
extern void objput_set_tex_mtx(s32, void *);
extern void av_disp_set_cull_flip(s32);
typedef struct StarterState {
    Vec pos;            /* 0x00 (0) */
    u8 pad_0C[0x3C];
    u8 mtx[0x30];       /* 0x48 (72) */
    f32 angle;          /* 0x78 (120) */
    u8 pad_7C[3];
    u8 hidden;          /* 0x7F (127) */
    s16 rot_y;          /* 0x80 (128) */
    u8 pad_82[6];
} StarterState;

/* StarterDisp's draw passes: the race.gma NULL1-NULL6 parts, the same mirrored in x, then NULL7 and CENTER (not with
 * four players). */
enum {
    STARTER_PASS_NORMAL,
    STARTER_PASS_MIRRORED,
    STARTER_PASS_CENTER
};

void StarterDisp(void) {
    Vec *vertices;
    StarterBoxFace *face;
    AvModelArchive **models;
    StarterState *state;
    s32 is_four_view;
    s32 pass;
    s32 i;
    Vec loc[4];

    state = (StarterState *)((u8 *)starter_states + camera_get_current_view() * 136);
    is_four_view = 0;
    if (state->hidden == 0 && (s16)camera_get_current_view_kind() == 1) {
    switch (replay_is_playing()) {
    case 0:
    if ((u32)camera_get_view_count() == 4) is_four_view = 1;
    light_apply_set(0);
    mathutil_mtxA_from_mtxB();
    mathutil_mtxA_translate(&state->pos);
    mathutil_mtxA_rotate_y(state->rot_y);
    mathutil_mtxA_mult_right(state->mtx);
    gxutil_load_pos_nrm_mtxA();
    gxutil_draw_noop();
    gxutil_set_vtx_desc_direct(512);
    gx_cache_set_num_tev_stages(1);
    gx_cache_set_tev_order(0, 255, 255, 255);
    gx_cache_set_tev_op(0, 4);
    gx_cache_set_blend_mode(1, 0, 1, 0);
    gx_cache_set_z_mode(1, 7, 1);
    gx_cache_set_cull_mode(1);
    for (i = 0; i < 6; i++) {
        face = &starter_box_faces[i];
        vertices = (Vec *)starter_box_vertices;
        loc[0] = vertices[face->vtx[0]];
        loc[1] = vertices[face->vtx[1]];
        loc[2] = vertices[face->vtx[2]];
        loc[3] = vertices[face->vtx[3]];
        GXBegin(128, 0, 4);
        GXPosition3f32(loc[0].x, loc[0].y, loc[0].z);
        GXPosition3f32(loc[1].x, loc[1].y, loc[1].z);
        GXPosition3f32(loc[2].x, loc[2].y, loc[2].z);
        GXPosition3f32(loc[3].x, loc[3].y, loc[3].z);
    }
    gx_cache_set_cull_mode(0);
    objput_set_z_mode(1, 1, 1);
    models = scene_models;
    for (pass = STARTER_PASS_NORMAL; pass <= (is_four_view ? STARTER_PASS_MIRRORED : STARTER_PASS_CENTER); pass++) {
        mathutil_mtxA_from_mtxB();
        mathutil_mtxA_translate(&state->pos);
        mathutil_mtxA_rotate_y(state->rot_y);
        mathutil_mtxA_mult_right(state->mtx);
        if (pass == STARTER_PASS_MIRRORED) {
            mathutil_mtxA_scale_xyz(-1.0f, 1.0f, 1.0f);
            av_disp_set_cull_flip(1);
        }
        mathutil_mtxA_push();
        if (pass != STARTER_PASS_CENTER) {
            if (is_four_view == 0 || pass != STARTER_PASS_NORMAL) {
                mathutil_mtxA_peek();
                mathutil_mtxA_rotate_x((s16)(((game_frame_count % 300) << 16) / 300));
                if (is_four_view) mathutil_mtxA_translate_xyz(2.3f, 0.0f, 0.0f);
                gxutil_load_pos_nrm_mtxA();
                objput_draw_model_immediate(models[SCENE_MODELS_RACE]->entries[1].model);
            }
            mathutil_mtxA_peek();
            mathutil_mtxA_rotate_x((s16)(-((game_frame_count % 300) << 16) / 300));
            if (is_four_view) mathutil_mtxA_translate_xyz(2.3f, 0.0f, 0.0f);
            gxutil_load_pos_nrm_mtxA();
            objput_draw_model_immediate(models[SCENE_MODELS_RACE]->entries[2].model);
            mathutil_mtxA_peek();
            mathutil_mtxA_rotate_x((s16)(-((game_frame_count % 100) << 16) / 100));
            if (is_four_view) mathutil_mtxA_translate_xyz(2.3f, 0.0f, 0.0f);
            gxutil_load_pos_nrm_mtxA();
            objput_draw_model_immediate(models[SCENE_MODELS_RACE]->entries[3].model);
            mathutil_mtxA_peek();
            mathutil_mtxA_rotate_x((s16)(((game_frame_count % 60) << 16) / 60));
            if (is_four_view) mathutil_mtxA_translate_xyz(2.3f, 0.0f, 0.0f);
            gxutil_load_pos_nrm_mtxA();
            objput_draw_model_immediate(models[SCENE_MODELS_RACE]->entries[4].model);
            mathutil_mtxA_peek();
            if (is_four_view) mathutil_mtxA_translate_xyz(2.3f, 0.0f, 0.0f);
            gxutil_load_pos_nrm_mtxA();
            objput_draw_model_immediate(models[SCENE_MODELS_RACE]->entries[5].model);
        }
        if (pass == STARTER_PASS_NORMAL) {
            mathutil_mtxA_from_identity();
            objput_set_tex_mtx(0, av_system_mathutil_data->mtxA);
            mathutil_mtxA_peek();
            mathutil_mtxA_rotate_x((182.04445f * state->angle));
            if (is_four_view) mathutil_mtxA_translate_xyz(2.3f, 0.0f, 0.0f);
            gxutil_load_pos_nrm_mtxA();
            objput_draw_model_immediate(models[SCENE_MODELS_RACE]->entries[6].model);
        } else if (pass == STARTER_PASS_CENTER) {
            mathutil_mtxA_from_identity();
            objput_set_tex_mtx(0, av_system_mathutil_data->mtxA);
            mathutil_mtxA_peek();
            mathutil_mtxA_rotate_x((182.04445f * state->angle));
            gxutil_load_pos_nrm_mtxA();
            objput_draw_model_immediate(models[SCENE_MODELS_RACE]->entries[18].model);
            mathutil_mtxA_peek();
            mathutil_mtxA_rotate_x((182.04445f * state->angle));
            gxutil_load_pos_nrm_mtxA();
            objput_draw_model_immediate(models[SCENE_MODELS_RACE]->entries[7].model);
        } else if (pass == STARTER_PASS_MIRRORED) {
            mathutil_mtxA_from_translate_xyz(1.0f, 0.0f, 0.0f);
            mathutil_mtxA_scale_xyz(-1.0f, 1.0f, 1.0f);
            objput_set_tex_mtx(0, av_system_mathutil_data->mtxA);
            mathutil_mtxA_peek();
            mathutil_mtxA_rotate_x((182.04445f * state->angle));
            if (is_four_view) mathutil_mtxA_translate_xyz(2.3f, 0.0f, 0.0f);
            gxutil_load_pos_nrm_mtxA();
            objput_draw_model_immediate(models[SCENE_MODELS_RACE]->entries[6].model);
        }
        mathutil_mtxA_pop();
        if (pass == STARTER_PASS_MIRRORED) av_disp_set_cull_flip(0);
    }
    objput_set_z_mode(1, 3, 1);
    }
    }
}

// starter_exit: simple wrapper function calling starter_free_compo
void starter_exit(void) {
    starter_free_compo();
}

// Resets the state of the start gate.
void start_gate_init(void) {
    start_gate_state.countdown_frame = -1;
    start_gate_state.frame_object = 0;
    start_gate_state.panel1_object = 0;
    start_gate_state.panel2_object = 0;
}

// start_gate_update: empty in retail (single blr).
void start_gate_update(void) {
}

extern void bg_noise_setup_tev();
extern void *ord_tbl_get_entry(s32 index);
extern void sun_flare_draw_node(void *);
extern void starter_load_compo(void);
extern void starter_free_compo(void);
#ifdef __MWERKS__
extern void avline_set_line_width(s32 line_width);
#else
extern void avline_set_line_width(u8 line_width);
#endif
extern void avline_set_blend(s32 type, s32 src, s32 dst, s32 op);
extern void avline_queue_seg_list(u16 n, void *src);
extern u8 get_line_active;
extern void *starter_compo_images[2];
extern s32 OSIsThreadTerminated(void *thread);
extern void OSCancelThread(void *thread);
extern void load_cancel_all(void);
extern void load_free_slot_at(s32 addr, s32 free_locked);
extern u32 bg_common_marker_object_ids[2];

struct StartGateLapEntries { u32 a[10]; };
extern s16 game_get_submode(void);
extern uintptr_t car_get_bodies(void);
extern u8 game_get_lap_count(void);
extern void *car_get_progress(s32);

typedef struct StartGateProgress {
    u8 pad_000[0x11C];
    s32 line_cross_count;
} StartGateProgress;

void start_gate_update_view(void) {
    CourseObject *panel2;
    StartGateState *gate;
    CourseObject *panel1;
    s32 car;
    StartGateProgress *progress;
    AvModel *model;
    AvTexture *texture;
    CourseObject *frame_object;
    AvModel *source;
    s32 i;
    void *tex_objs;
    AvModel *frame_model;
    AvTexture *frame_texture;
    s32 tex_index;
    u32 index;
    struct StartGateLapEntries lap_entries;
    f32 slow_speed;
    f32 normal_speed;
    car = camera_get_current_view_car();
    gate = (StartGateState *)&start_gate_state;
    panel1 = gate->panel1_object;
    if (panel1 != 0) {
        if (game_get_submode() == 39) {
            slow_speed = 0.21f;
            panel1->motion->uv_scroll[1][0] = slow_speed;
            panel1->motion->uv_scroll[1][1] = slow_speed;
        } else {
            normal_speed = 0.25f;
            panel1->motion->uv_scroll[1][0] = normal_speed;
            panel1->motion->uv_scroll[1][1] = normal_speed;
        }
    }
#if VERSION == VERSION_JPN
    /* GFZJ01 has no car_get_bodies gate and no null check on the result. */
    if (car == -1 || car < 0) return;
    progress = (StartGateProgress *)car_get_progress(car);
#else
    if (car_get_bodies() == 0) return;
    if (car == -1 || car < 0) car = 0;
    progress = (StartGateProgress *)car_get_progress(car);
    if (progress == 0) return;
#endif
    panel1 = gate->panel1_object;
    if (panel1 != 0) {
        model = panel1->models->lods->model;
        texture = (AvTexture *)(model + 1);
        if (game_get_lap_count() - 1 <= progress->line_cross_count && game_get_lap_count() != 0)
            source = scene_models[SCENE_MODELS_RACE]->entries[12].model;
        else
            source = scene_models[SCENE_MODELS_RACE]->entries[11].model;
        tex_objs = source->textureObjects;
        i = 0;
        while (i < model->textureCount) {
            if (texture->replaceable == 1) texture->object = tex_objs;
            texture++;
            i++;
        }
    }
    frame_object = start_gate_state.frame_object;
    if (frame_object != 0) {
        frame_model = frame_object->models->lods->model;
        frame_texture = (AvTexture *)(frame_model + 1);
        {
            static const struct StartGateLapEntries table = { { 17, 15, 14, 13, 19, 20, 27, 28, 29, 30 } };
            lap_entries = table;
        }
        if (game_get_lap_count() >= 1) {
            if ((game_get_lap_count() - progress->line_cross_count - 1) < 0) index = 0;
            else if ((u32)(game_get_lap_count() - progress->line_cross_count - 1) > 9) index = 9;
            else index = game_get_lap_count() - progress->line_cross_count - 1;
            index = lap_entries.a[index];
        } else index = lap_entries.a[9];
        source = scene_models[SCENE_MODELS_RACE]->entries[index].model;
        tex_objs = source->textureObjects;
        tex_index = 0;
        while (tex_index < frame_model->textureCount) {
            if (frame_texture->replaceable == 1) frame_texture->object = tex_objs;
            frame_texture++;
            tex_index++;
        }
    }
    panel2 = start_gate_state.panel2_object;
    if (panel2 != 0 && (panel2->flags & 0x80000000) == 0) {
        if (progress->line_cross_count == 0 || (u32)camera_get_view_count() != 1) panel2->flags |= 0x80000000;
        if (start_gate_state.countdown_frame <= 22) panel2->rot_x = 16384;
        else if (start_gate_state.countdown_frame <= 60) panel2->rot_x = ((60 - start_gate_state.countdown_frame) << 14) / 38;
        else panel2->rot_x = 0;
    }
}

extern void rain_get_view_axes(u32 view, Vec3 *pos, Vec3 *up, Vec3 *dir, Vec3 *side);
extern void rain_spawn_drop(RainMotion *, RainLine *, GXColor, GXColor, Vec3 *, Vec3 *, Vec3 *, Vec3 *);


/* camera_get_view_count returns the number of views: the entry count per view */
static inline u32 rain_get_view_drop_count(void) {
    u32 limit;

    camera_get_view_count();
    limit = 0x400U / camera_get_view_count();
    if (0x200U / camera_get_view_count() > limit) {
        limit = 0x400U / camera_get_view_count();
    } else {
        limit = 0x200U / camera_get_view_count();
    }
    return limit;
}

void rain_init_view(RainWork *rain, s32 view) {
    u8 *line;
    s32 i;
    Vec3 pos;
    Vec3 up;
    Vec3 dir;
    Vec3 side;

    rain->lines_per_view = rain_get_view_drop_count();
    rain->start_color = (GXColor){0x60, 0x60, 0x60, 0xA0};
    rain->end_color = (GXColor){0x80, 0x80, 0x80, 0xC0};

    i = view * rain->lines_per_view;
    line = (u8 *)rain + i * sizeof(RainLine);
    while (i < (view + 1) * rain->lines_per_view) {
        rain_get_view_axes(view, &pos, &up, &dir, &side);
        rain_spawn_drop(&rain->motions[i], (RainLine *)(line + sizeof(rain->motions)), rain->start_color, rain->end_color, &pos, &up, &dir, &side);
        line += sizeof(RainLine);
        i++;
    }
}

#include "psvec.h"

#include "game/vec3.h"

extern void camera_get_view_interest(u8, void *);
extern void camera_get_view_up(u8, void *);
extern s32 camera_get_mode(void);
void rain_get_view_axes(u32 view, Vec3 *pos, Vec3 *up, Vec3 *dir, Vec3 *side) {
    camera_get_view_pos(view, pos);
    camera_get_view_interest(view, dir);
    camera_get_view_up(view, up);
    if ((s8)camera_get_mode() == 9) {
        up->x = 0.0f;
        up->y = 1.0f;
        up->z = 0.0f;
    }
    psvec_sub(dir, pos, dir);
    mathutil_vec_normalize_len(dir);
    mathutil_vec_cross_prod(dir, up, side);
}

#include "psvec_madd.h"
#include "game/rand.h"

extern u32 game_rand_seed;
extern void camera_get_view_prev_pos(u8, void *);
extern s32 camera_get_mode(void);
extern void mathutil_vec_set_len(void *, void *, f32);
extern s32 camera_is_view_driving(u8);
extern void get_perspective(f32 *, f32 *, f32 *, f32 *);
extern f32 get_perspective_tan(void);


static inline f32 rain_rand15_to_spread(s32 k) {
    return 2.5f * (k / 32767.0f) - 1.25f;
}

void rain_spawn_drop(RainMotion *entry, RainLine *p, GXColor col, GXColor col2, Vec3 *pos,
                 Vec3 *up, Vec3 *dir, Vec3 *side) {
    f32 b; f32 c; f32 a; f32 d; Vec3 acc; s32 k; f32 dist; f32 scale_up; f32 m; f32 scale_side; f32 r; f32 s;
    if ((s32)camera_get_view_count() <= 2) {
        get_perspective(&a, &b, &c, &d);
        acc = *pos;
        c -= 3.0f;
        r = rand15() / 32767.0f;
        dist = c + r * (30.0f - c);
        psvec_madd(&acc, dir, dist);
        k = rand15();
        scale_up = (3.0f + dist) * get_perspective_tan() * rain_rand15_to_spread(k);
        psvec_madd(&acc, up, scale_up);
        k = rand15();
        s = (3.0f + dist) * get_perspective_tan();
        m = b * s;
        scale_side = m * rain_rand15_to_spread(k);
        psvec_madd(&acc, side, scale_side);
        entry->velocity.x = 0.0f;
        entry->velocity.y = -0.5f;
        entry->velocity.z = 0.0f;
        entry->life = 45.0f - dist;
        p->start = acc;
        s = 1.0f - 0.3f * r;
        p->start_color[0] = col.r * s;
        p->start_color[1] = col.g * s;
        p->start_color[2] = col.b * s;
        p->start_color[3] = col.a;
        p->end_color[0] = col2.r * s;
        p->end_color[1] = col2.g * s;
        p->end_color[2] = col2.b * s;
        p->start_color[3] = col.a;
    }
}

#include "psvec.h"

extern u32 game_rand_seed;
extern void camera_get_view_interest(u8, void *);
extern void camera_get_view_up(u8, void *);
extern void camera_get_view_prev_pos(u8, void *);
extern s32 camera_get_mode(void);
extern void mathutil_vec_set_len(void *, void *, f32);
extern s32 camera_is_view_driving(u8);
extern void get_perspective(f32 *, f32 *, f32 *, f32 *);
extern f32 get_perspective_tan(void);


/* the body of rain_get_view_axes, which retail inlines here */
static inline void rain_get_view_axes_inline(u32 id, Vec3 *pos, Vec3 *up, Vec3 *dir, Vec3 *side) {
    camera_get_view_pos(id, pos);
    camera_get_view_interest(id, dir);
    camera_get_view_up(id, up);
    if ((s8)camera_get_mode() == 9) {
        up->x = 0.0f;
        up->y = 1.0f;
        up->z = 0.0f;
    }
    psvec_sub(dir, pos, dir);
    mathutil_vec_normalize_len(dir);
    mathutil_vec_cross_prod(dir, up, side);
}

/* the body of rain_spawn_drop, which retail inlines here */
static inline void rain_spawn_drop_inline(RainMotion *entry, RainLine *p, u8 *col, u8 *col2, Vec3 *pos,
                                    Vec3 *up, Vec3 *dir, Vec3 *side) {
    f32 b;
    f32 c;
    f32 a;
    f32 d;
    Vec3 acc;
    s32 k;
    f32 dist;
    f32 scale_up;
    f32 m;
    f32 scale_side;
    f32 r;
    f32 s;

    if ((s32)camera_get_view_count() <= 2) {
        get_perspective(&a, &b, &c, &d);
        acc = *pos;
        c -= 3.0f;
        r = rand15() / 32767.0f;
        k = rand15();
        dist = c + r * (30.0f - c);
        psvec_scale_add(&acc, dir, dist, &acc);
        s = (3.0f + dist) * get_perspective_tan();
        scale_up = s * (2.5f * (k / 32767.0f) - 1.25f);
        k = rand15();
        psvec_scale_add(&acc, up, scale_up, &acc);
        s = (3.0f + dist) * get_perspective_tan();
        m = b * s;
        scale_side = m * (2.5f * (k / 32767.0f) - 1.25f);
        psvec_scale_add(&acc, side, scale_side, &acc);
        entry->velocity.x = 0.0f;
        entry->velocity.y = -0.5f;
        entry->velocity.z = 0.0f;
        entry->life = 45.0f - dist;
        p->start = acc;
        s = 1.0f - 0.3f * r;
        p->start_color[0] = col[0] * s;
        p->start_color[1] = col[1] * s;
        p->start_color[2] = col[2] * s;
        p->start_color[3] = col[3];
        p->end_color[0] = col2[0] * s;
        p->end_color[1] = col2[1] * s;
        p->end_color[2] = col2[2] * s;
        /* retail stores byte 0xF a second time here (stb at 0xF(r24)); byte 0x1F is never written */
        p->start_color[3] = col[3];
    }
}



void rain_update_view(RainWork *rain, s32 view, f32 t, f32 num, f32 den) {
    s32 dist_test;
    Vec3 pos;
    Vec3 up;
    Vec3 dir;
    Vec3 side;
    Vec3 delta;
    Vec3 prev_pos;
    Vec3 half;
    Vec3 move;
    f32 s;
    s32 start;
    s32 i;
    s32 end;
    RainMotion *entry;
    RainLine *p;
    GXColor col;
    GXColor col2;

    if ((s32)camera_get_view_count() <= 2) {
        rain->lines_per_view = rain_get_view_drop_count();
        rain->start_color.r = rain->start_color.g = rain->start_color.b = 32.0f * t + 96.0f * (1.0f - t);
        rain->start_color.a = (48.0f * t) + 160.0f * (1.0f - t);
        rain->end_color.r = rain->end_color.g = rain->end_color.b = 64.0f * t + 128.0f * (1.0f - t);
        rain->end_color.a = (48.0f * t) + 192.0f * (1.0f - t);
        rain_get_view_axes_inline(view, &pos, &up, &dir, &side);
        camera_get_view_prev_pos(view, &prev_pos);
        psvec_sub(&pos, &prev_pos, &delta);
        s = 0.5f + 0.25f * num / den;
        mathutil_mtxA_from_mtxB();
        start = view * rain->lines_per_view;
        end = start + rain->lines_per_view;
        dist_test = !camera_is_view_driving(view);
        entry = &rain->motions[start];
        for (i = start; i < end; i++, entry++) {
            p = &rain->lines[i];
            psvec_add(p, entry, p);
            if (entry->life == 0 || test_sphere_in_frustum(p, 5.0f) == 0 ||
                (dist_test != 0 && mathutil_vec_distance_sq(&p->start, &pos) > 100.0f)) {
                col2 = rain->end_color;
                col = rain->start_color;
                rain_spawn_drop_inline(entry, p, &col.r, &col2.r, &pos, &up, &dir, &side);
            } else {
                entry->life--;
            }
            psvec_scale_add(entry, &delta, -0.5f, &half);
            mathutil_vec_set_len(&half, &move, s);
            psvec_add(p, &move, &p->end);
        }
    }
}


void rain_draw_view(RainWork *rain, f32 distance, f32 limit) {
    s32 view = camera_get_current_view();
    s32 depth = 4.0f * distance / limit + 12.0f;

    if ((s32)camera_get_view_count() <= 2) {
        mathutil_mtxA_from_mtxB();
        avline_set_line_width(depth);
        avline_set_blend(1, 4, 5, 0);
        avline_queue_seg_list((s32)((u16)(rain->lines_per_view * 2)), &rain->lines[view * rain->lines_per_view]);
        avline_set_line_width(6);
    }
}

extern s32 load_is_busy(void);
extern void load_update(void);
extern void reset_exec(void);
extern u32 load_get_file_addr(char *);
extern void *load_get_start_addr(void *);
extern u32 GXGetTexBufferSize(u16 width, u16 height, u32 format, u8 mipmap, u8 max_lod);
extern void GXInitTexObj(void *obj, void* image_ptr, u16 width, u16 height, u32 format, u32 wrap_s, u32 wrap_t, u8 mipmap);

/* local views of the two models this function reads from the common model list (scene_models[2]): a texture
 * count at 0x18 and 0x20-byte texture records from 0x40, each with a GXTexObj pointer at 0x8 and a flag at 0xD */
typedef struct {
    u8 pad_0[0x8];
    void *object;
    u8 pad_C;
    u8 replaceable;
    u8 pad_E[0x12];
} StarterCompoTexture;

typedef struct {
    u8 pad_0[0x18];
    u16 textureCount;
    u8 pad_1A[0x26];
    StarterCompoTexture textures[1];
} StarterCompoModel;


void starter_load_compo(void) {
    char name[0x80];
    u8 info[0x5C];
    StarterCompoModel *models[2];
    s32 j;
    AvModelEntry *set;
    StarterCompoModel *model;
    s16 k;
    s16 i;
    StarterCompoTexture *tex;
    u32 size;

    load_queue_file("jpeg/compo.arc", 3);
    while (load_is_busy() != 0) {
        load_update();
        reset_exec();
    }
    starter_compo_arc_addr = load_get_file_addr("jpeg/compo.arc");
    starter_compo_max_jpeg_size = 0;
    for (i = 0; i < 210; i++) {
        sprintf(name, "jpeg/compo/compo%03d.jpg", i + 1);
        if (load_open(name, info) == 0) {
            OSReport("file '%s' ", name);
            OSPanic(bg_common_str_bg_common_c, BG_COMMON_LINE(0x83A), "is not in ARAM");
        }
        starter_compo_sizes[i] = load_get_size(info);
        starter_compo_aram_addrs[i] = (u32)(uintptr_t)load_get_start_addr(info);
        load_close(info);
        if (starter_compo_max_jpeg_size < starter_compo_sizes[i]) {
            starter_compo_max_jpeg_size = starter_compo_sizes[i];
        }
    }
    if (starter_compo_jpeg != 0) {
        OSReport("already allocated jpeg_decode_ram!\n");
    } else {
        starter_compo_jpeg =
            (uintptr_t)alloc_from_heap(__OSCurrHeap, starter_compo_max_jpeg_size, bg_common_str_bg_common_c, BG_COMMON_LINE(0x847));
    }
    size = GXGetTexBufferSize(0x80, 0x80, 6, 0, 0);
    starter_compo_image_size = size;
    if (starter_compo_images[0] != 0 || starter_compo_images[1] != 0 || starter_compo_jpeg_work != 0) {
        OSReport("already allocated jpeg_buff!\n");
    } else {
        starter_compo_images[0] = alloc_zeroed_from_heap(__OSCurrHeap, size, bg_common_str_bg_common_c, BG_COMMON_LINE(0x84F));
        starter_compo_images[1] =
            alloc_zeroed_from_heap(__OSCurrHeap, starter_compo_image_size, bg_common_str_bg_common_c, BG_COMMON_LINE(0x850));
        starter_compo_jpeg_work = (uintptr_t)alloc_zeroed_from_heap(__OSCurrHeap, 0x4000, bg_common_str_bg_common_c, BG_COMMON_LINE(0x851));
    }
    starter_compo_image_index = 0;
    starter_compo_tex_obj_count = 0;
    starter_compo_state = 1;
    set = scene_models[SCENE_MODELS_RACE]->entries;
    models[0] = (StarterCompoModel *)set[6].model;
    models[1] = (StarterCompoModel *)set[7].model;
    for (j = 0; j < 2; j++) {
        model = models[j];
        tex = model->textures;
        for (k = 0; k < model->textureCount; k++) {
            if (tex->replaceable == 1) {
                starter_compo_tex_objs[starter_compo_tex_obj_count++] = (uintptr_t)tex->object;
                GXInitTexObj(tex->object, starter_compo_images[starter_compo_image_index], 0x80,
                             0x80, 6, 0, 0, 0);
            }
            tex++;
        }
    }
}

void starter_free_compo(void) {
    u32 *addr;
    void **data;
    s32 i;

    starter_compo_state = 2;
    if (OSIsThreadTerminated(&starter_compo_thread) == 0) {
        OSCancelThread(&starter_compo_thread);
    }

    data = starter_compo_images;
    alloc_free_to_heap(__OSCurrHeap, data[1], (const char *)((*(u8 (*)[12])&bg_common_str_bg_common_c)), BG_COMMON_LINE(0x8a5));
    alloc_free_to_heap(__OSCurrHeap, data[0], (const char *)((*(u8 (*)[12])&bg_common_str_bg_common_c)), BG_COMMON_LINE(0x8a6));

    data[1] = 0;
    data[0] = 0;
    alloc_free_to_heap(__OSCurrHeap, (void *)starter_compo_jpeg_work, (const char *)((*(u8 (*)[12])&bg_common_str_bg_common_c)), BG_COMMON_LINE(0x8a9));

    starter_compo_jpeg_work = 0;
    alloc_free_to_heap(__OSCurrHeap, (void *)starter_compo_jpeg, (const char *)((*(u8 (*)[12])&bg_common_str_bg_common_c)), BG_COMMON_LINE(0x8ab));
    starter_compo_jpeg = 0;
    load_cancel_all();

    i = 0;
    addr = starter_compo_aram_addrs;
    for (; i < 0xd2; i++) {
        load_free_slot_at(*addr, 1);
        addr++;
    }
    load_free_slot_at(starter_compo_arc_addr, 1);
}


extern s32 jpeg_decode(void *jpeg, int mode, void *image, void *u_or_width, void *v_or_height, void *work);

s32 starter_compo_decode_thread(void) {
    if (starter_compo_state == 2) {
        return 0;
    }

    jpeg_decode((void *)starter_compo_jpeg, 0, starter_compo_images[starter_compo_image_index], 0, 0, (void *)starter_compo_jpeg_work);
    starter_compo_image_index = 1 - starter_compo_image_index;
    starter_compo_state = 1;
    return 0;
}

extern s32 starter_compo_decode_thread(void);
extern s32 OSIsThreadTerminated(void *thread);
extern BOOL OSCreateThread(void *thread, void *(*func)(void *), void *param, void *stack, u32 stackSize, s32 priority, u16 attr);
extern s32 OSResumeThread(void *thread);

void starter_compo_read_done_callback(void) {
    if (OSIsThreadTerminated(&starter_compo_thread) == 0 || starter_compo_state == 2) {
        return;
    }
    starter_compo_state = 0;
    OSCreateThread(&starter_compo_thread, (void *(*)(void *))starter_compo_decode_thread, 0,
                   starter_compo_thread_stack + sizeof(starter_compo_thread_stack), 0x1000, 0x1E, 1);
    OSResumeThread(&starter_compo_thread);
}

s32 bg_common_register_entry(u32 rule, CourseObject *object) {
    u32 *counter;
    CourseObject *entry;

    switch (rule) {
    case 0:
        object->flags |= 0x08000000;
        break;
    case 1:
        start_gate_state.frame_object = object;
        break;
    case 3:
        start_gate_state.panel1_object = object;
        break;
    case 4:
        start_gate_state.panel2_object = object;
        object->matrix = 0;
        object->flags &= 0x7FFFFFFF;
        break;
    case 5:
        counter = &bg_common_marker_object_ids[0];
        entry = stcoli_data->objects;
        *counter = 0;
        while (entry != object) {
            entry++;
            *counter = *counter + 1;
        }
        break;
    case 6:
        counter = &bg_common_marker_object_ids[1];
        entry = stcoli_data->objects;
        *counter = 0;
        while (entry != object) {
            entry++;
            *counter = *counter + 1;
        }
        break;
    }
    return 1;
}

void bg_noise_set_level(f32 level) {
    bg_noise_level = level;
}

