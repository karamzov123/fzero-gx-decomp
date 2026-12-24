/* Built with -fp_contract off (TU-wide build setting, MWCC's default; SMB1's game code from the same engine builds this way).
 * Retail fuses only the sums of squares and cross products of the math library's inline-asm kernels. */
#include "version.h"
#include "game/scene_models.h"
#include "rel/main_rel/frustum.h"
#include "rel/main_rel/camera_view.h"
#include "dol/gxutil.h"
#include "dol/mathutil.h"
#include "dol/mem_util.h"
#include "msl/string.h"
#include "dolphin/os/OSError.h"
#include "rel/main_rel/heap.h"
#include "types.h"
#include "game/main_rel/course_work.h"
#include "ppc_intrinsics.h"
#include "game/vec3.h"
#include "mathutil.h"
#include "mathutil_vec_cross_prod.h"
#include "mathutil_vec_distance_sq.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/bg_san.h"

void bg_san_init_flag(CourseFlag *flag, void *model);
void bg_san_update_flag(CourseFlag *flag, void *model, s32 index);
void bg_san_calc_flag_normals(CourseFlag *flag);
void bg_san_free_flag(CourseFlag *flag, void *model);
extern void background_update_common(void);
extern void background_draw_common(void);
extern void background_init_common(void);
extern u32 background_get_view_count_mask(void);
extern void screen_effect_free_heap(void);
extern void *ord_tbl_get_entry(s32);
extern void *ord_tbl_alloc_node(s32);
extern void ord_tbl_insert_node(void *, void *);

#include "rel/main_rel/bg_lig.h"

#include "dol/boot_picture.h"
#ifdef __MWERKS__
extern u32 ScrefcSetMode(s32, void *, s32);
#else
extern u8 ScrefcSetMode(s32, void *, s32);
#endif
#ifdef __MWERKS__
extern void screen_effect_set_image(u32, s32, void *);
#else
extern void screen_effect_set_image(u8, u8, void *);
#endif
extern void bg_san_init_sand_clouds(void *obj, s32 unused);
extern void camera_reset_viewport(s32 index);
struct BgSanDustEntry;
extern void bg_san_draw_dust(struct BgSanDustEntry *base);
struct BgSanSandCloudWork;
extern void bg_san_update_sand_clouds(struct BgSanSandCloudWork *obj, u32 index);
struct BgSanDustView;
extern void bg_san_update_dust(struct BgSanDustView *obj);

extern void phys_append_shadow_tev_stage(void *obj);
#include "game/game_main.h"
extern s32 alloc_switch_to_main_heap(void);
extern void alloc_restore_heap(void);
extern void screen_effect_free_all(void);

void bg_san_load(void) {
    u32 local[4] = {0, 0x0280012C, 0, 1};
    u32 result;

    result = ScrefcSetMode(0x1d, local, 0);
    screen_effect_set_image(result, 0, boot_picture_image_ptr);
}

#include "rel/main_rel/bg_lig.h"
#include "game/rand.h"

extern void bg_san_init_dust(void *);
extern u8 camera_get_2p_split_type(void);
extern void screen_effect_set_distort_tex(void *obj);
extern void screen_effect_free_all(void);

extern s32 alloc_switch_to_main_heap(void);
extern void alloc_restore_heap(void);
void bg_san_init(void) {
    BackgroundWork *obj;
    s32 i;
    s32 view_count;

    view_count = camera_get_view_count();
    obj = current_background.work;
    obj->spot_light_count = 0;
    background_init_common();
    obj->cloud_brightness = (0.0f);
    bg_san_init_dust(obj);

    if (obj->distort_texture != 0
        && (view_count == 1 || (view_count == 2 && camera_get_2p_split_type() == 1))) {
        screen_effect_set_distort_tex((void *)obj->distort_texture);
    } else {
        screen_effect_free_all();
        screen_effect_free_heap();
    }

    bg_san_init_spot_lights((BgSanWork *)obj);
    alloc_switch_to_main_heap();

    if (bg_san_flags[0].nodes != NULL) {
        bg_san_free_flag(&bg_san_flags[0], ((BgSanWork *)obj)->flag_model_a);
        mem_util_set(&bg_san_flags[0], 0, sizeof(CourseFlag));
    }

    if (bg_san_flags[1].nodes != NULL) {
        bg_san_free_flag(&bg_san_flags[1], ((BgSanWork *)obj)->flag_model_b);
        mem_util_set(&bg_san_flags[1], 0, sizeof(CourseFlag));
    }

    if (((BgSanWork *)obj)->flag_model_a != 0) {
        mem_util_set(&bg_san_flags[0], 0, sizeof(CourseFlag));
        bg_san_init_flag(&bg_san_flags[0], ((BgSanWork *)obj)->flag_model_a);
    }

    if (((BgSanWork *)obj)->flag_model_b) {
        mem_util_set(&bg_san_flags[1], 0, sizeof(CourseFlag));
        bg_san_init_flag(&bg_san_flags[1], ((BgSanWork *)obj)->flag_model_b);
    }

    alloc_restore_heap();
    for (i = 0; i < 0x78; i++) {
        if (((BgSanWork *)obj)->flag_model_a != 0) {
            bg_san_update_flag(&bg_san_flags[0], ((BgSanWork *)obj)->flag_model_a, 0);
            bg_san_calc_flag_normals(&bg_san_flags[0]);
        }
        if (((BgSanWork *)obj)->flag_model_b != 0) {
            bg_san_update_flag(&bg_san_flags[1], ((BgSanWork *)obj)->flag_model_b, 1);
            bg_san_calc_flag_normals(&bg_san_flags[1]);
        }
    }
}

#include "dol/boot_picture.h"
#ifdef __MWERKS__
extern u32 ScrefcSetMode(s32, void *, s32);
#else
extern u8 ScrefcSetMode(s32, void *, s32);
#endif
#ifdef __MWERKS__
extern void screen_effect_set_image(u32, s32, void *);
#else
extern void screen_effect_set_image(u8, u8, void *);
#endif
extern void bg_san_init_sand_clouds(void *obj, s32 unused);
extern void camera_reset_viewport(s32 index);
struct BgSanDustEntry;
extern void bg_san_draw_dust(struct BgSanDustEntry *base);
extern void bg_san_init_sand_clouds();
extern void camera_reset_viewport(s32 index);

// Places the sand clouds of every view.
void bg_san_start(void) {
    BackgroundWork *obj;
    s32 count;
    s32 i;

    obj = current_background.work;
    count = camera_get_view_count();
    for (i = 0; i < count; i++) {
        camera_setup_view(i);
        bg_san_init_sand_clouds(obj, i);
        camera_reset_viewport(i);
    }
}

// Per-frame update: sand clouds, dust, spot lights and flags.
void bg_san_update(void) {
    CourseFlag *second_flag;
    BackgroundWork *obj;
    u32 view_count_mask;
    s32 count;
    s32 i;

    obj = current_background.work;
    view_count_mask = background_get_view_count_mask();
    background_update_common();
    count = camera_get_view_count();
    for (i = 0; i < count; i++) {
        camera_setup_view(i);
        bg_san_update_sand_clouds((struct BgSanSandCloudWork *)obj, i);
        camera_reset_viewport(i);
    }

    bg_san_update_dust((struct BgSanDustView *)obj);
    bg_san_update_spot_lights((BgSanWork *)obj, view_count_mask);
    if (((BgSanWork *)obj)->flag_model_a != 0) {
        bg_san_update_flag(&bg_san_flags[0], ((BgSanWork *)obj)->flag_model_a, 0);
        bg_san_calc_flag_normals(&bg_san_flags[0]);
    }
    if (((BgSanWork *)obj)->flag_model_b != 0) {
        second_flag = &bg_san_flags[1];
        bg_san_update_flag(second_flag, ((BgSanWork *)obj)->flag_model_b, 1);
        bg_san_calc_flag_normals(second_flag);
    }
    current_background.material_callbacks[0] = (void *)phys_append_shadow_tev_stage;
}


void bg_san_exit(void) {
    CourseFlag *flag;
    BgSanWork *work;
    void *model_a;
    void *model_b;

    work = (BgSanWork *)current_background.work;
    alloc_switch_to_main_heap();
    model_a = work->flag_model_a;
    if (model_a != NULL) {
        bg_san_free_flag(&bg_san_flags[0], model_a);
        mem_util_set(&bg_san_flags[0], 0, sizeof(CourseFlag));
        work->flag_model_a = NULL;
    }
    model_b = work->flag_model_b;
    if (model_b != NULL) {
        flag = &bg_san_flags[1];
        bg_san_free_flag(flag, model_b);
        mem_util_set(flag, 0, sizeof(CourseFlag));
        work->flag_model_b = NULL;
    }
    alloc_restore_heap();
    screen_effect_free_all();
    screen_effect_free_heap();
    bg_san_exit_spot_lights((BgSanWork *)work);
}

void bg_san_draw(void) {
    BackgroundWork *obj = current_background.work;
    u32 value = background_get_view_count_mask();
    bg_san_draw_sand_clouds((BgSanCloudWork *)obj);
    bg_san_draw_dust((struct BgSanDustEntry *)obj);
    bg_san_draw_spot_lights((BgSanWork *)obj, value);
    background_draw_common();
}

// bg_san_noop: empty in retail (single blr).
void bg_san_noop(void) {
}

// Copies a three-component float vector into the indexed light buffer entry.
void bg_san_set_creature_prev_pos(f32 *src, s16 index) {
    f32 *dst = (f32 *)current_background.work;

    dst[index * 3] = src[0];
    dst += index * 3;
    dst[1] = src[1];
    dst[2] = src[2];
}

typedef struct {
    u32 x;
    u32 y;
    u32 z;
} Vec3Bits;

// Copies the last position of creature `index` to `dst`.
void bg_san_get_creature_prev_pos(Vec3Bits *dst, s16 index) {
    u32 *base = (u32 *)current_background.work;
    Vec3Bits *src = (Vec3Bits *)(base + index * 3);

    *dst = *src;
}

typedef Vec3 Vec;

/* one of the 20 records of 0x30 bytes from current_background.work + 0x30 (bg_san_init_dust clears them) */
typedef struct {
    u8 pad_0[0x30];
    f32 pos_x;
    f32 pos_y;
    f32 pos_z;
    Vec vel;
    f32 color_r;
    f32 color_g;
    f32 color_b;
    f32 size;
    s16 angle;
    s16 angular_speed;
    s16 life;
} BgSanDust;

extern u32 game_rand_seed;
extern void mathutil_mtxA_from_rotate_y(s16);
/* one step of the executable's random generator, game_rand_seed */
void bg_san_spawn_dust(Vec *pos, f32 scale) {
    f32 size = 100.0f * scale;
    f32 speed = 3.0f * scale;
    u8 *base = (u8 *)current_background.work;
    BgSanDust *rec;
    s32 n = 0;
    s32 i = 0;
    f32 t;

    while (n < 5) {
        /* retail keeps the unreachable branch this if/else leaves (b; b) */
        if (i < 20) {
            rec = (BgSanDust *)(base + i * 0x30);
        } else {
            return;
        }
        if (rec->life <= 0) {
            t = 0.7 + 0.3 * (rand15() / 32767.0f);
            rec->pos_x = pos->x;
            rec->pos_y = pos->y;
            rec->pos_z = pos->z;
            rec->color_r = 235.0f * t;
            rec->color_g = 80.0f * t;
            rec->color_b = 30.0f * t;
            rec->size = size;
            rec->angle = 0;
            rec->angular_speed = 512.0 * ((rand15() / 32767.0f) - 0.5);
            rec->life = scale * (300.0 * (0.7 + 0.3 * (rand15() / 32767.0f)));
            rec->vel.x = 0.0f;
            rec->vel.z = speed;
            rec->vel.y = scale * (17.0 * (0.3 + 0.7 * (rand15() / 32767.0f)));
            mathutil_mtxA_from_rotate_y(3276.8f * n);
            mathutil_mtxA_tf_vec(&rec->vel, &rec->vel);
            n++;
        }
        i++;
    }
}

void bg_san_init_dust(void *obj) {
    memset((u8 *)obj + 0x30, 0, 0x3c0);
}

typedef struct BgSanDustView {
	u8 pad0[0x30];
	f32 pos_x;
	f32 pos_y;
	f32 pos_z;
	f32 vel_x;
	f32 vel_y;
	f32 vel_z;
	f32 color_r;
	f32 color_g;
	f32 color_b;
	f32 size;
	s16 angle;
	s16 angular_speed;
	s16 life;
} BgSanDustView;



void bg_san_update_dust(BgSanDustView *obj) {
	s32 i;

	for (i = 0; i < 0x14; i++) {
		if (obj->life > 0) {
			f64 t;

			obj->vel_x *= 0.98;
			obj->vel_y *= 0.98;
			obj->vel_z *= 0.98;
			obj->vel_y = obj->vel_y - 0.08f;
			obj->pos_x = obj->pos_x + obj->vel_x;
			obj->pos_y = obj->pos_y + obj->vel_y;
			obj->pos_z = obj->pos_z + obj->vel_z;
			obj->angle = obj->angle + obj->angular_speed;
			obj->angular_speed *= 0.99;
			t = 0.02 * (400.0f - obj->size);
			obj->size = obj->size + t;
			if (obj->life < 0x50) {
				f32 t = obj->life / 80.0f;

				obj->color_r = obj->color_r * t;
				obj->color_g = obj->color_g * t;
				obj->color_b = obj->color_b * t;
			}
			if (obj->life > 0) {
				obj->life--;
			}
		}
		obj = (BgSanDustView *)((u8 *)obj + 0x30);
	}
}

typedef struct BgSanDustEntry {
    u8 pad0[0x24];
    f32 size;
    u8 pad28[0x4];
    s16 life;
    u8 pad2e[0x2];
} BgSanDustEntry;

struct BgSanDustNode;
typedef struct {
    u8 pad0[0x4];
    void (*callback)(struct BgSanDustNode *);
    BgSanDustEntry *entry;
} BgSanDustDrawNode;



extern void *ord_tbl_get_entry_for_pos(BgSanDustEntry *entry);
extern void bg_san_draw_dust_particle(struct BgSanDustNode *);

void bg_san_draw_dust(BgSanDustEntry *base) {
    void *data;
    BgSanDustEntry *entry;
    s32 i;
    BgSanDustDrawNode *event;

    mathutil_mtxA_from_mtxB();

    for (i = 0; i < 0x14; i++) {
        entry = base + i + 1;
        if (entry->life > 0 &&
            test_sphere_in_frustum(entry, 0.70710677f * entry->size)) {
            data = ord_tbl_get_entry_for_pos(entry);
            event = ord_tbl_alloc_node(0xc);
            if (event != 0) {
                event->callback = bg_san_draw_dust_particle;
                event->entry = entry;
                ord_tbl_insert_node(data, event);
            }
        }
    }
}

#include "rel/main_rel/background.h"

typedef struct {
	u8 pad_0[0x18];
	f32 r;
	f32 g;
	f32 b;
	f32 size;
	s16 angle;
} BgSanDustSource;

typedef struct BgSanDustNode {
	u8 pad_0[8];
	BgSanDustSource *source;
} BgSanDustNode;

extern void mathutil_mtxA_rotate_z(s32 angle);
/* Retail emits this conversion inline at each of its three call sites: bg_san_draw_dust_particle's
   172 instructions contain no call to a scaling helper, and the symbol does not exist in
   symbols.txt. A plain `static` would emit it out of line and add 28 bytes of .text,
   which is what failed the 16-target link. */
static inline u8 scale_to_byte(f32 value, f32 scale) {
	return (value * scale);
}

void bg_san_draw_dust_particle(BgSanDustNode *node) {
	BackgroundQuad obj;
	u32 stackbuf[3];
	uintptr_t handle;
	BgSanDustSource *src;
	u32 *model_words;

	src = node->source;
	model_words = (u32 *)effect_models->entries[EFFECT_MODEL_46].model;
	mathutil_mtxA_from_mtxB();
	mathutil_mtxA_tf_point(src, stackbuf);
	mathutil_mtxA_from_translate(stackbuf);
	mathutil_mtxA_rotate_z((s16)src->angle);
	memset(&obj, 0, 0x40);
	mathutil_mtxA_to_mtx(obj.mtx);
	obj.half_size = 0.70710677f * src->size;
	obj.color.bytes[0] = scale_to_byte((u8)src->r, 1.0f);
	obj.color.bytes[1] = scale_to_byte((u8)src->g, 1.0f);
	obj.color.bytes[2] = scale_to_byte((u8)src->b, 1.0f);
	obj.color.bytes[3] = 0xFF;
	obj.flags |= 2;
	obj.cull_radius = 2.0 * obj.half_size;
	handle = model_words[9];
	gx_cache_set_num_chans(0);
	gx_cache_set_cull_mode(1);
	gx_cache_load_tex_obj((void *)handle, 0);
	gx_cache_set_tex_coord_gen2(0, 1, 4, 0x3c, 0, 0x7d);
	gx_cache_set_tev_order(0, 0, 0, 0xff);
	gx_cache_set_tev_swap_mode(0, 0, 0);
	gx_cache_set_tev_kcolor_sel(0, 0xc);
	gx_cache_set_tev_kalpha_sel(0, 0x1c);
	gx_cache_set_tev_direct(0);
	gx_cache_set_tev_color_in(0, 0xf, 0xe, 8, 0xf);
	gx_cache_set_tev_color_op(0, 0, 0, 0, 1, 0);
	gx_cache_set_tev_alpha_in(0, 7, 6, 4, 7);
	gx_cache_set_tev_alpha_op(0, 0, 0, 0, 1, 0);
	gx_cache_set_num_tev_stages(1);
	gx_cache_set_num_tex_gens(1);
	gx_cache_set_z_mode(1, 7, 0);
	gxutil_set_fog_enable(0);
	gx_cache_set_blend_mode(1, 3, 1, 7);
	gx_cache_set_z_mode(1, 3, 0);
	mathutil_mtxA_from_identity();
	bg_draw_quad(&obj);
}

#include "rel/main_rel/bg_lig.h"

extern u32 game_rand_seed;
#include "mathutil_data.h"
extern void camera_get_view_prev_pos(u8, Vec3 *);
extern void camera_get_view_interest(u8, Vec3 *);
extern void camera_get_view_up(u8, Vec3 *);
extern f32 car_get_speed(s32);
extern void car_get_body_mtx(s32, void *);
extern void get_perspective(f32 *, f32 *, f32 *, f32 *);
extern f32 get_perspective_tan(void);
/* SMB1 mathutil_mtxA_tf_vec / mathutil_vec_normalize_len (DOL mathutil asm) */
#define BG_SAN_CLAMP(x, lo, hi) ((x) < (lo) ? (lo) : ((x) > (hi) ? (hi) : (x)))

// A rand15() value as a float in [-0.5, 0.5].
static inline f32 centered_randf(s32 r) {
    return r / 32767.0f - 0.5f;
}

// out = base + dir * len
static inline void vec3_add_scaled(Vec3 *out, Vec3 *base, Vec3 *dir, f32 len) {
    out->x = base->x + dir->x * len;
    out->y = base->y + dir->y * len;
    out->z = base->z + dir->z * len;
}

// max scaled down by t
static inline f32 lerp_to_zero(f32 t, f32 max) {
    return max - t * max;
}

// Respawns a sand cloud at a random point in front of the camera.
void bg_san_spawn_sand_cloud(BgSanSandCloud *e, u32 index) {
    Vec3 eye;
    Vec3 prev_eye;
    Vec3 target;
    Vec3 dir;
    Vec3 up;
    Vec3 side;
    Vec3 pos;
    f32 a;
    f32 b;
    f32 c;
    f32 d;
    s32 car;
    f32 speed;
    f32 base;
    f32 dist;
    f32 t;
    f32 s;
    f32 k;
    s32 r;

    camera_get_view_pos(index, &eye);
    camera_get_view_prev_pos(index, &prev_eye);
    camera_get_view_interest(index, &target);
    camera_get_view_up(index, &up);
    car = camera_get_current_view_car();
    if (car < 0) {
        return;
    }
    speed = car_get_speed(car);
    {
        Vec3 zero = {0.0f, 0.0f, 0.0f};
        pos = zero;
    }
    {
        Vec3 down = {0.0f, 0.0f, -1.0f};
        dir = down;
    }
    car_get_body_mtx(car, av_system_mathutil_data->mtxA);
    mathutil_mtxA_tf_vec(&dir, &dir);
    mathutil_vec_normalize_len(&dir);
    get_perspective(&a, &b, &c, &d);
    pos = eye;
    t = 1.5f * (rand15() / 32767.0f) - 0.5f;
    base = speed / 10.0f;
    r = rand15();
    dist = base + (c + t * (100.0f - c));
    vec3_add_scaled(&pos, &pos, &dir, dist);
    s = (dist / 10.0f) * get_perspective_tan() * centered_randf(r);
    r = rand15();
    vec3_add_scaled(&pos, &pos, &up, s);
    mathutil_vec_cross_prod(&dir, &up, &side);
    s = b * (dist * get_perspective_tan()) * centered_randf(r);
    vec3_add_scaled(&pos, &pos, &side, s);
    pos.x += 5.0f;
    e->pos = pos;
    k = BG_SAN_CLAMP(lerp_to_zero(t, 1.0f), 0.0f, 0.6f);
    e->color.x = 170.0f * k;
    e->color.y = 120.0f * k;
    e->color.z = 32.0f * k;
    e->size = (90.0f + base) * (0.6f + 0.4f * (rand15() / 32767.0f));
    e->angle = rand15();
    e->angular_speed = 768.0f * centered_randf(rand15());
    e->fade = 15;
}

// Spawns the sand clouds when there is a single view.
void bg_san_init_sand_clouds(void *obj, s32 unused) {
    u8 *entry = obj;
    s32 i;

    if ((u32)camera_get_view_count() < 2) {
        i = 0;
        do {
            bg_san_spawn_sand_cloud((BgSanSandCloud *)(entry + 0x3f0), 0);
            i++;
            entry += 0x30;
        } while (i < 0xf);
    }
}

#include "rel/main_rel/bg_lig.h"
#include "rel/main_rel/bg_lig.h"




typedef Vec3 BgSanVec;

typedef struct BgSanSandCloudWork {
    u8 pad_000[0x3f0];
    BgSanSandCloud entries[14];
    BgSanVec near_cloud_pos;
    u8 pad_69c[0xc];
    f32 near_cloud_r;
    f32 near_cloud_g;
    f32 near_cloud_b;
    f32 near_cloud_size;
    u8 pad_6b8[0x4];
    s16 near_cloud_fade;
    u8 pad_6be[0x2];
    f32 cloud_brightness;
} BgSanSandCloudWork;

extern void camera_get_view_prev_pos(u8, BgSanVec *);
extern void camera_get_view_interest(u8, BgSanVec *);
extern f32 car_get_speed(s32);
extern u32 coli_get_trigger_area_flags(BgSanVec *, s32);
extern s32 camera_is_sphere_visible(void *, f32);
#define BG_SAN_MIN(a, b) ((a) < (b) ? (a) : (b))

/* distance between two points */
static inline f32 vec3_dist(BgSanVec *a, BgSanVec *b) {
    return mathutil_sqrt(mathutil_vec_distance_sq(a, b));
}

/* distance from a point to the nearest view */
static inline f32 bg_san_nearest_view_dist(BgSanVec *pos, BgSanVec *cam) {
    f32 dist;
    u32 i;
    u32 count = camera_get_view_count();

    camera_get_view_pos(0, cam);
    dist = vec3_dist(pos, cam);
    for (i = 1; i < count; i++) {
        camera_get_view_pos(i, cam);
        dist = BG_SAN_MIN(dist, vec3_dist(pos, cam));
    }
    return dist;
}

// Updates the sand clouds and their target for the current view.
void bg_san_update_sand_clouds(BgSanSandCloudWork *obj, u32 index) {
    BgSanVec cam;
    BgSanVec prev_eye;
    BgSanVec from;
    BgSanVec to;
    BgSanVec dir;
    BgSanVec probe;
    BgSanSandCloudWork *e;
    s32 i;
    s32 car;
    u32 flags;
    f32 best;
    f32 drift_z;
    f32 drift_x;
    f32 speed;

    camera_get_view_pos(index, &cam);
    camera_get_view_prev_pos(index, &prev_eye);
    car = camera_get_current_view_car();
    if (car < 0) {
        return;
    }
    if ((u32)camera_get_view_count() >= 2) {
        return;
    }
    speed = car_get_speed(car);
    flags = coli_get_trigger_area_flags(&cam, 3);
    if (flags & 1) {
        obj->cloud_brightness = obj->cloud_brightness + 0.05 * (1.0f - obj->cloud_brightness);
    } else if (flags & 2) {
        obj->cloud_brightness = obj->cloud_brightness + 0.05 * (0.5f - obj->cloud_brightness);
    } else {
        obj->cloud_brightness = obj->cloud_brightness + 0.05 * -obj->cloud_brightness;
    }

    drift_x = 2.5f;
    e = obj;
    drift_z = 0.1f;
    for (i = 0; i < 14; i++) {
        e->entries[0].pos.x += drift_x;
        e->entries[0].pos.z += drift_z;
        e->entries[0].angle += e->entries[0].angular_speed;
        best = bg_san_nearest_view_dist(&e->entries[0].pos, &probe);
        if (camera_is_sphere_visible(e->entries, e->entries[0].size) == 0) {
            e->entries[0].fade++;
        } else if (best > 50.0f + speed / 10.0f) {
            e->entries[0].fade++;
        } else if (e->entries[0].fade > 0) {
            e->entries[0].fade--;
        }
        if (e->entries[0].fade > 15) {
            bg_san_spawn_sand_cloud(e->entries, index);
        }
        e = (BgSanSandCloudWork *)((u8 *)e + sizeof(BgSanSandCloud));
    }

    if (obj->near_cloud_fade > 0) {
        obj->near_cloud_fade--;
    }
    camera_get_view_pos(index, &from);
    camera_get_view_interest(index, &to);
    dir.x = to.x - from.x;
    dir.y = to.y - from.y;
    dir.z = to.z - from.z;
    mathutil_vec_normalize_len(&dir);
    vec3_add_scaled(&obj->near_cloud_pos, &from, &dir, 20.0f);
    obj->near_cloud_size = 70.0f;
    obj->near_cloud_r = 170.0f;
    obj->near_cloud_g = 120.0f;
    obj->near_cloud_b = 33.0f;
}

struct BgSanSandCloudSource;
extern void bg_san_draw_sand_cloud(struct BgSanSandCloudSource *);
typedef void (*BgSanSandCloudCallback)(struct BgSanSandCloudSource *);

typedef struct {
    u32 next;
    BgSanSandCloudCallback callback;
    void *data;
} BgSanSandCloudDrawNode;

typedef struct {
    u8 pad_000[0x3f0];
    u8 callback_data[0x24];
    f32 size;
} BgSanCloudSlot;

// Queues the draw nodes of the sand clouds in view.
void bg_san_draw_sand_clouds(BgSanCloudWork *obj) {
    void *callback_data;
    void *owner;
    u8 i;
    f32 factor;
    BgSanCloudSlot *entry;

    if ((u32)camera_get_view_count() >= 2) {
        return;
    }
    if (obj->cloud_brightness < 0.1f) {
        return;
    }

    factor = 0.70710677f;
    i = 0;
    for (; i < 0xf; i++) {
        mathutil_mtxA_from_mtxB();
        entry = (BgSanCloudSlot *)((u8 *)obj + (i * 0x30));
        callback_data = entry->callback_data;
        if (test_sphere_in_frustum(callback_data, factor * entry->size) != 0) {
            owner = ord_tbl_get_entry(0);
            {
                BgSanSandCloudDrawNode *callback = (BgSanSandCloudDrawNode *)ord_tbl_alloc_node(0xc);
                if (callback != 0) {
                    callback->callback = bg_san_draw_sand_cloud;
                    callback->data = callback_data;
                    ord_tbl_insert_node(owner, callback);
                }
            }
        }
    }
}

#include "rel/main_rel/background.h"

typedef Vec3 BgSanVec;

typedef struct BgSanSandCloudSource {
    BgSanVec pos;      /* 0x00 */
    u8 pad_C[0xC];
    f32 r;           /* 0x18 */
    f32 g;           /* 0x1C */
    f32 b;           /* 0x20 */
    f32 size;        /* 0x24 */
    s16 angle;       /* 0x28 */
    u8 pad_2A[0x2];
    s16 fade;        /* 0x2C */
} BgSanSandCloudSource;

typedef struct {
    u8 pad_0[0x8];
    BgSanSandCloudSource *source;
} BgSanSandCloudNode;

extern void mathutil_mtxA_rotate_z(s32 angle);
#define BG_SAN_CLAMP01(x) ((x) < 0.0f ? 0.0f : ((x) > 1.0f ? 1.0f : (x)))

typedef struct BgSanModelHeader {
    u8 pad_0[0x24];
    void *textureObjects;
} BgSanModelHeader;

/* Draws one sand cloud. */
void bg_san_draw_sand_cloud(BgSanSandCloudSource *src) {
    BackgroundQuad packet;
    BgSanVec view_pos;
    BgSanVec cam;
    BgSanModelHeader *scene;
    void *view;
    BackgroundWork *env;
    f32 dist;
    f32 size;
    f32 bright;
    f32 scale;
    s16 fade;

    env = current_background.work;
    scene = (BgSanModelHeader *)effect_models->entries[EFFECT_MODEL_46].model;
    src = ((BgSanSandCloudNode *)src)->source;

    mathutil_mtxA_from_mtxB();
    mathutil_mtxA_tf_point(&src->pos, &view_pos);
    mathutil_mtxA_from_translate(&view_pos);
    mathutil_mtxA_rotate_z((s16)src->angle);

    dist = bg_san_nearest_view_dist(&src->pos, &cam);

    if (dist < 20.0f) {
        dist = dist / 20.0f;
    } else {
        dist = 1.0f;
    }

    fade = src->fade;
    if (fade > 0) {
        dist *= 1.0f - fade / 15.0f;
    }

    memset(&packet, 0, sizeof(packet));
    mathutil_mtxA_to_mtx(packet.mtx);

    size = src->size;
    scale = BG_SAN_CLAMP01(dist);
    bright = env->cloud_brightness;
    packet.half_size = 0.70710677f * size;
    packet.color.bytes[0] = (bright * ((u8)src->r * scale));
    packet.color.bytes[1] = (bright * ((u8)src->g * scale));
    packet.color.bytes[2] = (bright * ((u8)src->b * scale));
    packet.color.bytes[3] = 0xFF;

    if (scale * bright < 0.1f) {
        return;
    }

    packet.flags |= 2;
    packet.cull_radius = 2.0 * packet.half_size;
    view = scene->textureObjects;
    gx_cache_set_num_chans(0);
    gx_cache_set_cull_mode(1);
    gx_cache_load_tex_obj(view, 0);
    gx_cache_set_tex_coord_gen2(0, 1, 4, 0x3C, 0, 0x7D);
    gx_cache_set_tev_order(0, 0, 0, 0xFF);
    gx_cache_set_tev_swap_mode(0, 0, 0);
    gx_cache_set_tev_kcolor_sel(0, 0xC);
    gx_cache_set_tev_kalpha_sel(0, 0x1C);
    gx_cache_set_tev_direct(0);
    gx_cache_set_tev_color_in(0, 0xF, 0xE, 8, 0xF);
    gx_cache_set_tev_color_op(0, 0, 0, 0, 1, 0);
    gx_cache_set_tev_alpha_in(0, 7, 6, 4, 7);
    gx_cache_set_tev_alpha_op(0, 0, 0, 0, 1, 0);
    gx_cache_set_num_tev_stages(1);
    gx_cache_set_num_tex_gens(1);
    gx_cache_set_z_mode(1, 7, 0);
    gxutil_set_fog_enable(0);
    gx_cache_set_blend_mode(1, 3, 1, 7);
    mathutil_mtxA_from_identity();
    bg_draw_quad(&packet);
}

void bg_san_init_spot_lights(BgSanWork *work) {
    s32 count = work->spots.count;
    SpotLight *light = work->spots.lights;

    while (count > 0) {
        light->point_count = 1;
        spot_light_init_peek(light);
        count--;
        light++;
    }
}

void bg_san_exit_spot_lights(BgSanWork *work) {
    s32 count = work->spots.count;
    SpotLight *light = work->spots.lights;

    while (count > 0) {
        spot_light_exit(light);
        count--;
        light++;
    }
}

#include "rel/main_rel/bg_lig.h"


extern f32 mathutil_sin(s32 value);

void bg_san_update_spot_lights(BgSanWork *work, u32 view_count_mask) {
    s32 count = work->spots.count;
    SpotLight *light = work->spots.lights;

    while (count > 0) {
        u32 flags = light->flags;

        if ((flags >> 28) & 1) {
            f32 x = 0.65f;
            f32 y = 0.75f;
            light->color.x = x;
            light->color.y = y;
            light->color.z = 1.0f;
        } else if ((flags >> 29) & 1) {
            f32 y = 0.0f;
            f32 x = 1.0f;
            light->color.x = x;
            light->color.y = y;
            light->color.z = y;
        } else {
            light->color.x = PPC_FABS(mathutil_sin(
                (game_frame_count * 182.04444885253906f)));
            light->color.y = PPC_FABS(mathutil_sin(
                (game_frame_count * 182.04444885253906f * 0.5)));
            light->color.z = PPC_FABS(mathutil_sin(
                (game_frame_count * 182.04444885253906f * 2.0)));
        }

        spot_light_update_rot(light, view_count_mask);
        count--;
        light++;
    }
}

// Applies the operation to each entry in the object.
void bg_san_draw_spot_lights(BgSanWork *work, u32 view_count_mask) {
    s32 count = work->spots.count;
    SpotLight *light = work->spots.lights;

    while (count > 0) {
        spot_light_draw(light, view_count_mask);
        count--;
        light++;
    }
}

typedef struct {
    u8 pad_0[0x24];
    u32 textureObjects;
} FnInputData;

typedef struct {
    FnInputData *model;
} FnInput;

u32 bg_san_register_model(s32 index, FnInput *input) {
    FnInputData *data = input->model;
    BackgroundWork *state = current_background.work;
    u32 value = data->textureObjects;

    switch (index) {
    case 0:
        state->distort_texture = value;
        break;
    case 1:
        state->unread_model_1_textures = value;
        break;
    case 2:
        if (((BgSanWork *)state)->flag_model_a == 0) {
            ((BgSanWork *)state)->flag_model_a = data;
        }
        break;
    case 3:
        if (((BgSanWork *)state)->flag_model_b == 0) {
            ((BgSanWork *)state)->flag_model_b = data;
        }
        break;
    }

    return 1;
}

typedef struct {
    CourseObject *object;
    u8 pad_4[0x4];
    u32 flags;
    u8 pad_C[0xA0];
} BgSanSpotLight;

typedef struct {
    u8 pad_0[0x6D4];
    s32 light_count;
    BgSanSpotLight lights[1];
} BgSanSpotLightWork;

s32 bg_san_register_entry(s32 rule, CourseObject *object) {
    BgSanSpotLightWork *base = (BgSanSpotLightWork *)current_background.work;

    switch (rule) {
    case 0:
        base->lights[base->light_count].flags |= 0x40000000;
        base->lights[base->light_count].flags |= 0x10000000;
        base->lights[base->light_count].object = object;
        base->light_count += 1;
        if (base->light_count >= 0x20) {
            OSPanic("bg_san.c", 0x4E7, "SPOT LIGHT OVER!");
        }
        break;
    case 1:
        base->lights[base->light_count].flags |= 0x40000000;
        base->lights[base->light_count].flags |= 0x20000000;
        base->lights[base->light_count].object = object;
        base->light_count += 1;
        if (base->light_count >= 0x20) {
            OSPanic("bg_san.c", 0x4EE, "SPOT LIGHT OVER!");
        }
        break;
    case 2:
        base->lights[base->light_count].flags |= 0x40000000;
        base->lights[base->light_count].flags |= 0x10000000;
        base->lights[base->light_count].flags |= 0x08000000;
        base->lights[base->light_count].object = object;
        base->light_count += 1;
        if (base->light_count >= 0x20) {
            OSPanic("bg_san.c", 0x4F6, "SPOT LIGHT OVER!");
        }
        break;
    case 3:
        base->lights[base->light_count].flags |= 0x40000000;
        base->lights[base->light_count].flags |= 0x20000000;
        base->lights[base->light_count].flags |= 0x08000000;
        base->lights[base->light_count].object = object;
        base->light_count += 1;
        if (base->light_count >= 0x20) {
            OSPanic("bg_san.c", 0x4FE, "SPOT LIGHT OVER!");
        }
        break;
    }
    return 1;
}



/* one 0x44-byte node of the state's node array */

/* one 0xC-byte link between two nodes */


/* 0x40-byte vertex of the model returned by av_disp_get_effective_vertices */
typedef struct {
    Vec3 position;
    u8 pad_C[0x29];
    u8 is_free;
    u8 pad_36[0xA];
} FlagInitVertex;

extern void *av_disp_get_effective_header(void *);
extern void *av_disp_get_effective_vertices(void *);
#define CLAMP_D9224(x, lo, hi) ((x) < (lo) ? (lo) : ((x) > (hi) ? (hi) : (x)))

void bg_san_init_flag(CourseFlag *flag, void *model) {
    u32 *count;
    FlagInitVertex *verts;
    u32 i;
    u32 j;
    u32 k;
    u32 c;
    CourseFlagNode *a;
    CourseFlagNode *b;
    CourseFlagNode *p;
    CourseFlagNode *first;
    CourseFlagNode *best;
    f32 min;
    f32 d;
    f32 f;
    Vec3 ref;
    CourseFlagNode fixed_swap_node;
    CourseFlagNode rotated_node;
    CourseFlagNode node32_swap;
    CourseFlagNode node31_swap;
    CourseFlagNode column_swap_node;
    CourseFlagNode first_column_swap_node;
    CourseFlagNode x_swap_node;

    if (model != NULL) {
        flag->node_count = 0;
        flag->link_count = 0;
        count = av_disp_get_effective_header(model);
        verts = av_disp_get_effective_vertices(model);
        flag->nodes = alloc_zeroed_from_heap(__OSCurrHeap, *count * sizeof(CourseFlagNode), "bg_san.c", 0x516);
        flag->positions = alloc_zeroed_from_heap(__OSCurrHeap, *count * sizeof(Vec3), "bg_san.c", 0x517);
        for (i = 0; i < *count; i++) {
            flag->positions[i] = verts->position;
            verts++;
        }

        verts = av_disp_get_effective_vertices(model);
        flag->node_count = 0;
        for (i = 0; i < *count; i++, verts++) {
            CourseFlagNode *nodes = flag->nodes;
            u32 found = -1;
            u32 m = flag->node_count;
            CourseFlagNode *g = nodes;

            for (j = 0; j < m; j++, g++) {
                if (mathutil_vec_distance_sq((Vec3 *)&g->pos, (Vec3 *)&verts->position) < 1e-05) {
                    found = j;
                    break;
                }
            }

            if (found != -1) {
                g = &nodes[found];
                g->vtx_indices[g->vtx_count] = i;
                flag->nodes[found].vtx_count++;
            } else {
                g = &nodes[flag->node_count];
                g->rest_pos = verts->position;
                g->prev_pos = g->rest_pos;
                g->pos = g->prev_pos;
                {
                    Vec3 zero = {0.0f, 0.0f, 0.0f};
                    g->vel = zero;
                }
                g->fixed = verts->is_free;
                mem_util_set(g->vtx_indices, 0xFF, sizeof(g->vtx_indices));
                g->vtx_count = 1;
                g->vtx_indices[0] = i;
                g->cleared_byte = 0;
                flag->node_count++;
            }
        }

        p = flag->nodes;
        for (i = 0; i < flag->node_count; i++, p++) {
            if (p->fixed & 1) {
                p->weight = -1.0f;
                p->fixed = 0;
            } else {
                p->weight = 0.0f;
                p->fixed = 1;
            }
        }

        a = flag->nodes;
        for (i = 0; i < flag->node_count - 1; i++, a++) {
            b = &flag->nodes[i] + 1;
            for (j = i + 1; j < flag->node_count; j++, b++) {
                if (!(a->fixed & 1) && (b->fixed & 1)) {
                    fixed_swap_node = *a;
                    *a = *b;
                    *b = fixed_swap_node;
                }
            }
        }

        a = flag->nodes;
        for (i = 0; i < flag->node_count - 1; i++, a++) {
            b = &flag->nodes[i] + 1;
            for (j = i + 1; j < flag->node_count; j++, b++) {
                if (!(a->fixed & 1) && !(b->fixed & 1) && a->pos.x > b->pos.x) {
                    x_swap_node = *a;
                    *a = *b;
                    *b = x_swap_node;
                }
            }
        }

        a = flag->nodes;
        for (i = 0; i < flag->node_count; i++, a++) {
            if (!(a->fixed & 1)) {
                break;
            }
        }

        first = a;
        for (i = 0; i < 8; i++, a++) {
            for (j = i + 1, b = a + 1; j < 9; j++, b++) {
                if (a->pos.y < b->pos.y) {
                    first_column_swap_node = *a;
                    *a = *b;
                    *b = first_column_swap_node;
                }
            }
        }

        for (k = 0, first += 9; k < 10; k++, first += 11) {
            for (i = 0, a = first; i < 10; i++, a++) {
                for (j = i + 1, b = a + 1; j < 11; j++, b++) {
                    if (a->pos.y < b->pos.y) {
                        column_swap_node = *a;
                        *a = *b;
                        *b = column_swap_node;
                    }
                }
            }
        }

        best = flag->nodes;
        min = 100000.0f;
        ref.x = best[33].pos.x;
        ref.y = best[42].pos.y;
        for (i = 0, a = best; i < flag->node_count - 1; i++, a++) {
            if (a->fixed & 1) {
                /* Planar distance through the 3D kernel: z is a literal 0.0f, which retail squares. */
                d = mathutil_sqrt(mathutil_sum_of_sq_3(a->pos.x - ref.x, a->pos.y - ref.y, 0.0f));
                if (min > d) {
                    min = d;
                    best = a;
                }
            }
        }
        node31_swap = flag->nodes[31];
        flag->nodes[31] = *best;
        *best = node31_swap;

        best = flag->nodes;
        min = 100000.0f;
        ref.x = best[41].pos.x;
        ref.y = best[52].pos.y;
        for (i = 0, a = best; i < flag->node_count; i++, a++) {
            if (a->fixed & 1) {
                d = mathutil_sqrt(mathutil_sum_of_sq_3(a->pos.x - ref.x, a->pos.y - ref.y, 0.0f));
                if (min > d) {
                    min = d;
                    best = a;
                }
            }
        }
        node32_swap = flag->nodes[32];
        flag->nodes[32] = *best;
        *best = node32_swap;

        rotated_node = flag->nodes[32];
        for (i = 33, a = &flag->nodes[33]; i < 42; i++, a++) {
            a[-1] = a[0];
        }
        flag->nodes[41] = rotated_node;

        for (i = 0, a = &flag->nodes[31]; i < flag->node_count - 31; i++, a++) {
            f = ((s32)i / 11 + 1) / 12.0f;
            a->weight = -CLAMP_D9224(f, 0.0f, 1.0f);
            if (i == 0 || i == 10) {
                a->weight = 0.0f;
            }
        }

        flag->link_count = 220;
        flag->links = alloc_zeroed_from_heap(__OSCurrHeap, flag->link_count * sizeof(CourseFlagLink), "bg_san.c", 0x5C7);

        c = 0;
        for (i = 0, a = &flag->nodes[31]; i < flag->node_count - 32; i++, a++) {
            if ((i + 1) % 11 != 0) {
                flag->links[c].a = a;
                flag->links[c].b = a + 1;
                flag->links[c].rest_len_sq = mathutil_sum_of_sq_3(a->pos.x - (a + 1)->pos.x, a->pos.y - (a + 1)->pos.y, a->pos.z - (a + 1)->pos.z);
                c++;
            }
        }
        for (i = 0, a = &flag->nodes[31]; i < flag->node_count - 42; i++, a++) {
            flag->links[c].a = a;
            flag->links[c].b = a + 11;
            flag->links[c].rest_len_sq = mathutil_sum_of_sq_3(a->pos.x - (a + 11)->pos.x, a->pos.y - (a + 11)->pos.y, a->pos.z - (a + 11)->pos.z);
            c++;
        }
    }
}


/* one 0x44-byte node of the state's node array */

/* one 0xC-byte link between two nodes */


/* 0x40-byte vertex of the model returned by av_disp_get_effective_vertices */
typedef struct {
    Vec3 position;
    u8 pad_C[0x34];
} FlagUpdateVertex;


extern f32 mathutil_rsqrt_and_sqrt(f32, f32 *);
extern u32 game_rand_seed;

/* one step of the executable's random generator, game_rand_seed, scaled to [0, 1]; returned as f64 so the
 * callers' scale and offset are applied in double precision, as retail does */
static inline f64 course_flag_randf(void) {
    return rand15() / 32767.0f;
}

/* random push added to a node's velocity */
static inline void course_flag_jitter_node(CourseFlagNode *node) {
    node->vel.x += 0.02f * course_flag_randf() - 0.005f;
    node->vel.y += 0.004f * (f32)course_flag_randf();
    node->vel.z += 0.02f * 10.0 * course_flag_randf() - 0.02f * 5.0;
}
/* Steps the node and link arrays of `flag`: moves free nodes by their velocity, relaxes the links four
 * times, damps the velocities and adds a random push, then copies each node's position into the model's
 * vertices listed in the node. */
void bg_san_update_flag(CourseFlag *flag, void *model, s32 index) {
    FlagUpdateVertex *verts;
    u32 j;
    u32 pass;
    CourseFlagLink *link;
    CourseFlagNode *a;
    CourseFlagNode *b;
    u32 i;
    CourseFlagNode *node;
    f32 len;
    Vec3 d;
    Vec3 *dp = &d;
    f32 inv;
    f32 r;
    f32 wa;
    f32 wb;
    f32 fa;
    f32 fb;

    if (flag != NULL && model != NULL) {
        verts = (FlagUpdateVertex *)av_disp_get_effective_vertices(model);

        for (i = 0, node = flag->nodes; i < flag->node_count; i++, node++) {
            if (!(node->fixed & 1)) {
                node->prev_pos = node->pos;
                node->pos.x += node->vel.x;
                node->pos.y += node->vel.y;
                node->pos.z += node->vel.z;
                node->pos.y -= 0.0013611111376020642;
                node->vel.y -= 0.0027222223579883575f;
            }
        }

        for (pass = 0; pass < 4; pass++) {
            for (j = 0, link = flag->links; j < flag->link_count; j++, link++) {
                a = link->a;
                b = link->b;
                if (a != NULL && b != NULL) {
                    dp->x = a->pos.x - b->pos.x;
                    dp->y = a->pos.y - b->pos.y;
                    dp->z = a->pos.z - b->pos.z;
                    len = mathutil_sum_of_sq_3(dp->x, dp->y, dp->z);
                    if (len - 0.0001f > link->rest_len_sq) {
                        inv = mathutil_rsqrt_and_sqrt(len, &len);
                        r = mathutil_sqrt(link->rest_len_sq);
                        len = inv * (len - r);
                        dp->x *= len;
                        dp->y *= len;
                        dp->z *= len;
                        wa = a->weight;
                        wb = b->weight;
                        r = 1.0f / (wa + wb);
                        fa = wa * r;
                        fb = wb * r;
                        a->pos.x -= dp->x * fa;
                        a->pos.y -= dp->y * fa;
                        a->pos.z -= dp->z * fa;
                        b->pos.x += dp->x * fb;
                        b->pos.y += dp->y * fb;
                        b->pos.z += dp->z * fb;
                    }
                }
            }
        }

        for (i = 0, node = flag->nodes; i < flag->node_count; i++, node++) {
            node->vel.x *= 0.9;
            node->vel.y *= 0.9;
            node->vel.z *= 0.9;
            node->vel.x += 0.1 * (node->pos.x - node->prev_pos.x);
            node->vel.y += 0.1 * (node->pos.y - node->prev_pos.y);
            node->vel.z += 0.1 * (node->pos.z - node->prev_pos.z);
            /* retail repeats the same push on both paths of index (the loop is compiled twice) */
            if (index == 0) {
                course_flag_jitter_node(node);
            } else {
                course_flag_jitter_node(node);
            }
        }

        for (i = 0, node = flag->nodes; i < flag->node_count; i++, node++) {
            for (j = 0; j < node->vtx_count; j++) {
                verts[node->vtx_indices[j]].position = node->pos;
            }
        }
    }
}

#include "psvec.h"
#include "rel/main_rel/bg_lig.h"

struct VertexLocal { Vec3 position; Vec3 normal; u8 rest[40]; };

/* Recomputes the normals of the flag's 11-wide grid (nodes 31 and up) and stores them in the model's vertices. */
void bg_san_calc_flag_normals(CourseFlag *flag) {
    void *model;
    struct VertexLocal *vertices;
    u32 i;
    CourseFlagNode *node;
    u32 j;
    Vec3 a;
    Vec3 b;
    Vec3 normal;

    if (flag != NULL) {
        model = flag->model;
        if (model != NULL) {
            vertices = (struct VertexLocal *)av_disp_get_effective_vertices(model);
            node = &flag->nodes[31];
            for (i = 0; i < flag->node_count - 31; i++, node++) {
                if (i > flag->node_count - 12) {
                    if (i + 1 == 11) {
                        psvec_sub(&node[-1].pos, &node->pos, &a);
                        psvec_sub(&node[-11].pos, &node->pos, &b);
                        mathutil_vec_normalize_len(&a);
                        mathutil_vec_normalize_len(&b);
                        mathutil_vec_cross_prod(&a, &b, &normal);
                    } else {
                        psvec_sub(&node[-11].pos, &node->pos, &a);
                        psvec_sub(&node[1].pos, &node->pos, &b);
                        mathutil_vec_normalize_len(&a);
                        mathutil_vec_normalize_len(&b);
                        mathutil_vec_cross_prod(&a, &b, &normal);
                    }
                } else {
                    if (i + 1 == 11) {
                        psvec_sub(&node[11].pos, &node->pos, &a);
                        psvec_sub(&node[-1].pos, &node->pos, &b);
                        mathutil_vec_normalize_len(&a);
                        mathutil_vec_normalize_len(&b);
                        mathutil_vec_cross_prod(&a, &b, &normal);
                    } else {
                        psvec_sub(&node[1].pos, &node->pos, &a);
                        psvec_sub(&node[11].pos, &node->pos, &b);
                        mathutil_vec_normalize_len(&a);
                        mathutil_vec_normalize_len(&b);
                        mathutil_vec_cross_prod(&a, &b, &normal);
                    }
                }
                for (j = 0; j < node->vtx_count; j++) {
                    vertices[node->vtx_indices[j]].normal = normal;
                }
            }
        }
    }
}

void bg_san_free_flag(CourseFlag *flag, void *model) {
    u32 *count;
    struct VertexLocal *vertex;
    u32 i;

    if (flag != NULL) {
        count = av_disp_get_effective_header(model);
        vertex = av_disp_get_effective_vertices(model);
        for (i = 0; i < *count; i++) {
            vertex->position = flag->positions[i];
            vertex++;
        }
        if (flag->nodes != NULL) {
            alloc_free_to_heap(__OSCurrHeap, flag->nodes, "bg_san.c", 0x6B6);
        }
        if (flag->links != NULL) {
            alloc_free_to_heap(__OSCurrHeap, flag->links, "bg_san.c", 0x6B9);
        }
        if (flag->positions != NULL) {
            alloc_free_to_heap(__OSCurrHeap, flag->positions, "bg_san.c", 0x6BC);
        }
    }
}

CourseFlag bg_san_flags[2];
