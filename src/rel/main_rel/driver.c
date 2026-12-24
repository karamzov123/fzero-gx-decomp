/* Built with -fp_contract off (TU-wide build setting, MWCC's default; SMB1's game code from the same engine builds this way).
 * Retail fuses only the sum of squares of the math library's inline-asm kernels. */
#include "game/driver.h"
#include "game/driver_pose.h"
#include "game/main_rel/car_types.h"
#include "types.h"
#include "game/rel_module.h"
#include "rel/main_rel/objput_api.h"
#include "dol/gxutil.h"
#include "dol/mathutil.h"
#include "dol/mem_util.h"
#include "msl/stdio.h"
#include "rel/main_rel/heap.h"
#include "dolphin/gx/GXStruct.h"
#include "rel/main_rel/archive_load.h"
#include "dolphin/types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/driver.h"
#include "rel/main_rel/prog.h"
#include "mathutil.h"
#include "psvec.h"
#include "psvec_set_xyz.h"
#include "rel/main_rel/car.h"

typedef struct {
    signed char gpr;
    signed char fpr;
    unsigned short reserved;
    char *input_arg_area;
    char *reg_save_area;
} DriverVaListState;

typedef struct Resource {
    u8 pad_0[8];
    void *file;
} Resource;

struct DriverDrawModel {
	u8 pad_0[4];
	u32 flags;
	u8 pad_8[0x16];
	u8 count;
};

typedef struct DriverFoundModel {
    u8 start_to_center[0x14];
    f32 radius;
} DriverFoundModel;

#include "game/vec3.h"

typedef Vec3 DriverVec;
#include "game/skeleton.h"
#include "dol/avfile.h"
#include "rel/main_rel/archive.h"
#include "rel/main_rel/sel_static_api.h"

typedef DriverVaListState VsprintfVaList;

typedef void (*VIRetraceCallback)(u32 retraceCount);

extern VIRetraceCallback VISetPreRetraceCallback(VIRetraceCallback callback);
extern VIRetraceCallback VISetPostRetraceCallback(VIRetraceCallback callback);
extern void pad_poll_in_retrace(void);
extern void driver_load(s8 car_kind, s8 chara_id, Driver *driver, s32 arc, Vec3 *seat);
extern void *mdlload_texture_list(void *name);
extern u32 av_disp_calc_tex_size();
extern uintptr_t av_load_get_texture_data(void *file, u32 index);
extern void av_load_free_texture_list(void *value);
extern void driver_draw(Driver *self, s32 enlarged);
extern void driver_update(Driver *driver, CarBody *car);
extern void driver_calc_mtxA_from_pose(DriverPose *pose, u32 joint);
extern void mathutil_mtxA_invert(void);
extern void av_load_free_model_archive(void *value);
extern void debug_text_printf(const char *format, ...);
extern void debug_text_set_color(u8 color_code);
#include "mathutil_data.h"
extern void mathutil_mtxA_rotate_y(s32 angle);
extern void mathutil_mtxA_rotate_z(s32);
extern void mathutil_mtxA_rotate_x(u32);
extern DriverFoundModel *av_load_find_model(void *, void *);
extern void driver_init_pose(Driver *obj, Skeleton *src, s8 kind, s8 type, Vec3 *seat);
extern void mathutil_mtxA_from_rotate_z(s16 angle);
extern void mathutil_mtxA_set_3x3_rotate_z(s32 angle);
extern void **av_disp_get_mtx_table(void);
extern void av_disp_reset_model_mtxs(struct DriverDrawModel *, void *);
extern void driver_update_torso(Driver *driver, CarBody *veh);
extern void driver_update_head(Driver *driver, CarBody *veh);
extern void debug_print_set_kind(u8 value);
#ifdef __MWERKS__
extern s32 vsprintf(u32 s, u32 format, u32 args);
#else
#include <stdarg.h>
extern int vsprintf(char *buf, const char *format, va_list args);
#endif
extern int debug_print_puts(const char *str);
extern void mathutil_mtxA_to_euler_zyx(void *self);
extern void driver_update_arm(Driver *obj, CarBody *body, s32 side);
extern void debug_print_set_pos_in_cells(u32 col, u32 row);
extern void debug_print_set_pos(u16 x, u16 y);
extern void debug_print_set_color_code(u8 value);
extern void debug_print_init(void);
extern void skl_set_mtxA_rot_from_x_axis(Vec3 *dir);

DriverJointIds driver_joint_ids = {0x00, 0x01, 0x05, 0x07, 0x08, 0x0C, 0x0D, 0x10, 0x12, 0x17};

void driver_load_for_cars(Car *cars, u32 count) {
    Car *e;
    u32 i;
    s32 t;
    s32 j;
    s8 c;
    s8 v;
    Vec3 *vec;

    for (i = 0; i < count; i++) {
        e = cars + i;
        for (t = 0; t < 3; t++) {
            e->drivers[t] = 0;
        }
    }

    e = cars;
    for (i = 0; i < count; i++, e++) {
        c = e->kind;
        if (c < 0) {
            continue;
        }
        if (c == 0x22 || c == 0x27) {
            continue;
        }
        if (e->flags & 0x100000) {
            continue;
        }
        for (j = 0; j < 3; j++) {
            if (j == 0) {
                v = sels_get_car_chara_id(c);
            } else {
                v = sels_get_partner_chara_id(c, (j - 1));
            }
            if (v >= 0) {
                if (!(c >= 0x29 && e->parts != 0)) {
                    vec = 0;
                } else {
                    s16 k = e->parts[1].index; /* the cockpit */
                    if (k >= 0x19 && k <= 0x31) {
                        vec = &driver_cockpit_seat_offsets[k - 0x19];
                    } else {
                        vec = 0;
                    }
                }
                if (vec) {
                    Vec3 seat_point;
                    psvec_add(vec, parts_get_cockpit_point(e->parts), &seat_point);
                    vec = &seat_point;
                }
                e->drivers[j] = alloc_zeroed_from_heap(__OSCurrHeap, sizeof(Driver), "driver.c", 0x9e);
                if (e->drivers[j] != 0) {
                    driver_load(c, v, e->drivers[j], e->archive_id, vec);
                }
            }
        }
    }
}

static char driver_texture_format[] = "%s_100.tpl";
static char driver_texture_variant_format[] = "%s_100_cv%d.tpl";

static inline void driver_copy_textures(Car *entry, s32 variant) {
    char buffer[128];
    s8 car_kind;
    s32 j;
    Driver *slot;
    s8 chara_id;
    Resource *resource;

    car_kind = entry->kind;
    for (j = 0; j < 3; j++) {
        slot = entry->drivers[j];
        if (slot != NULL) {
            if (j == 0) {
                chara_id = sels_get_car_chara_id(car_kind);
            } else {
                chara_id = sels_get_partner_chara_id(car_kind, j - 1);
            }
            if (chara_id >= 0) {
                if (variant == 0) {
                    sprintf(buffer, driver_texture_format, rob_chara_file_names[chara_id]);
                } else {
                    sprintf(buffer, driver_texture_variant_format, rob_chara_file_names[chara_id], variant);
                }
                resource = mdlload_texture_list(buffer);
                mem_util_copy((void *)av_load_get_texture_data(((Resource *)slot->textures)->file, 0),
                            (void *)av_load_get_texture_data(resource->file, 0), av_disp_calc_tex_size(resource));
                av_load_free_texture_list(resource);
            }
        }
    }
}

void driver_set_color_for_cars(Car *entries, u32 count) {
    u32 i;
    Car *entry;
    s16 variant;

    av_file_change_dir("chara/");
    for (i = 0, entry = entries; i < count; i++, entry++) {
        variant = entry->cv % 4;
        if (variant != 0) {
            driver_copy_textures(entry, variant);
        }
    }
    av_file_change_dir("..");
}

void driver_set_color_for_car(Car *obj, s32 variant) {
    av_file_change_dir("chara/");
    driver_copy_textures(obj, variant);
    av_file_change_dir("..");
}

void driver_free_for_car(Car *car) {
    s32 index;

    for (index = 0; index < 3; index++) {
        if (car->drivers[index] != 0) {
            if (car->drivers[index]->textures != 0) {
                av_load_free_texture_list(car->drivers[index]->textures);
                car->drivers[index]->textures = 0;
            }
            if (car->drivers[index]->model != 0) {
                av_load_free_model_archive(car->drivers[index]->model);
                car->drivers[index]->model = 0;
            }
            alloc_free_to_heap(__OSCurrHeap, car->drivers[index], "driver.c", 0x115);
            car->drivers[index] = 0;
        }
    }
}


void driver_update_for_car(Car *car) {
    s32 index;

    if (car->lod == 0 || car->lod == 1) {
        for (index = 0; index < 3; index++) {
            if (car->drivers[index] != 0) {
                driver_update(car->drivers[index], car->body);
            }
        }
    }
}


void driver_draw_for_car(Car *car, s32 enlarged) {
    s32 index;

    if (car->lod == 0 || car->lod == 1) {
        for (index = 0; index < 3; index++) {
            if (car->drivers[index] != 0) {
                driver_draw(car->drivers[index], enlarged);
            }
        }
    }
}

void driver_alloc_list(void) {
    s32 index;

    driver_list = alloc_zeroed_from_heap(__OSCurrHeap, 44 * sizeof(Driver *), "driver.c", 0x145);
    for (index = 0; index < 44; index++) {
        driver_list[index] = alloc_zeroed_from_heap(__OSCurrHeap, sizeof(Driver), "driver.c", 0x147);
    }
}

void driver_load_list(void) {
    s32 index;

    for (index = 0; index < 44; index++) {
        driver_load(41, index, driver_list[index], -1, NULL);
    }
}

void driver_draw_list_entry(u32 chara_id, Vec3 *seat) {
    Driver *driver = driver_list[chara_id];
    Vec3 old = driver->seat;

    driver->seat = *seat;
    driver_update(driver, NULL);
    driver_draw(driver, 0);
    driver->seat = old;
}

void driver_free_list(void) {
    s32 index;

    for (index = 0; index < 44; index++) {
        if (driver_list[index] != 0) {
            alloc_free_to_heap(__OSCurrHeap, driver_list[index], "driver.c", 0x168);
            driver_list[index] = 0;
        }
    }

    if (driver_list != 0) {
        alloc_free_to_heap(__OSCurrHeap, driver_list, "driver.c", 0x169);
        driver_list = 0;
    }
}

void driver_get_cockpit_seat_offset(s32 index, Vec3 *out) {
    Vec3 *table = driver_cockpit_seat_offsets;
    *out = table[index - 25];
}

typedef signed char s8;

typedef unsigned char u8;

typedef float f32;

/* The vec_set_xyz calls: F-Zero AX (disc GFZJ8P Rev C, main.dol, 8002e674) has them at the same places. At (-0.1, 0, 0.1) it loads z,
 * then x, and only then stores x, y and z, as an inline's arguments are; where it stores members one by one, further
 * down, each store follows its own load. With plain stores 27 rows differ: retail keeps 0.0f in one register through
 * all of these stores. */
static inline void driver_init(Driver *obj, s8 kind, s8 chara_id) {
    obj->roll = 0.0f;
    obj->yaw = 0.0f;
    obj->pitch = 0.0f;
    obj->head_roll = 0.0f;
    vec_set_xyz(&obj->seat_offset, 0.0f, 0.0f, 0.0f);
    obj->chara_id = chara_id;
    obj->in_custom_car = (kind >= 0x29);
    if (obj->in_custom_car != 0) {
        if (chara_id == 0x21) {
            vec_set_xyz(&obj->seat_offset, 0.0f, 0.0f, -0.1f);
        } else if (chara_id == 0x2a) {
            vec_set_xyz(&obj->seat_offset, 0.1f, 0.0f, 0.1f);
        } else if (chara_id == 0x2b) {
            vec_set_xyz(&obj->seat_offset, -0.1f, 0.0f, 0.1f);
        } else if (chara_id == 0x15) {
            vec_set_xyz(&obj->seat_offset, 0.0f, 0.0f, 0.1f);
        } else if (chara_id == 0x29) {
            vec_set_xyz(&obj->seat_offset, 0.0f, 0.0f, -0.1f);
        }
    }
}
void driver_init_pose(Driver *obj, Skeleton *src, s8 kind, s8 type, Vec3 *seat) {
    f32 (*joints)[3][4];
    DriverPose *entry;
    s32 i;
    driver_init(obj, kind, type);
    if (seat != NULL) {
        obj->seat = *seat;
    } else {
        obj->seat = driver_seat_positions[type];
    }
    if (src != NULL) {
        joints = obj->joints;
        for (i = 0; i < 10; i++, joints++) {
            mathutil_mtx_copy(src->joints[(s8)(&driver_joint_ids.root_joint_id)[i]].mtx, joints);
        }
        obj->hand_offset[0].x = src->joints[9].mtx[0][3];
        obj->hand_offset[0].y = src->joints[9].mtx[1][3];
        obj->hand_offset[0].z = src->joints[9].mtx[2][3];
        obj->hand_offset[1].x = src->joints[14].mtx[0][3];
        obj->hand_offset[1].y = src->joints[14].mtx[1][3];
        obj->hand_offset[1].z = src->joints[14].mtx[2][3];
        obj->upper_arm = src->joints[8].length;
        obj->forearm = src->joints[9].length;
    } else {
        f32 (*joints)[3][4];
        s32 j;
        joints = obj->joints;
        for (j = 0; j < 10; j++, joints++) {
            driver_calc_mtxA_from_pose(&driver_poses[type], j);
            mathutil_mtxA_to_mtx(joints);
        }
        entry = driver_poses;
        entry += type;
        obj->hand_offset[0].x = entry->hand_pos.x;
        obj->hand_offset[0].y = entry->hand_pos.y;
        obj->hand_offset[0].z = entry->hand_pos.z;
        obj->hand_offset[1].x = -entry->hand_pos.x;
        obj->hand_offset[1].y = entry->hand_pos.y;
        obj->hand_offset[1].z = entry->hand_pos.z;
        obj->upper_arm = entry->len1;
        obj->forearm = entry->len2;
    }
    mathutil_mtxA_from_mtx(obj->joints[1]);
    mathutil_mtxA_to_mtx(obj->mtx[0]);
    mathutil_mtxA_invert();
    mathutil_mtxA_push();
    mathutil_mtxA_mult_right(obj->joints[3]);
    mathutil_mtxA_to_mtx(obj->mtx[1]);
    mathutil_mtxA_pop();
    mathutil_mtxA_push();
    mathutil_mtxA_mult_right(obj->joints[5]);
    mathutil_mtxA_to_mtx(obj->mtx[2]);
    mathutil_mtxA_pop();
    mathutil_mtxA_push();
    mathutil_mtxA_mult_right(obj->joints[2]);
    mathutil_mtxA_to_mtx(obj->mtx[3]);
    mathutil_mtxA_pop();
}

// Initialize the selected car data and build its localized display values.
void driver_load(s8 car_kind, s8 chara_id, Driver *driver, s32 arc, Vec3 *seat) {
    char buffer[0x80];
    s32 index;
    const char *format_value;

    index = chara_id;
    driver->parts = rob_100_part_tables[index];
    driver->part_count = rob_100_part_counts[index];

    if (arc != -1) {
        archive_set_enabled( (1));
        archive_set_disc_fallback( (1));
        ArchiveSetCurrent(arc);
    } else {
        archive_set_enabled( (0));
    }

    archive_change_dir("chara");
    format_value = rob_chara_file_names[index];
    sprintf(buffer, driver_texture_format, format_value);
    driver->textures = archive_load_tpl(buffer);
    sprintf(buffer, "%s_100.gma", format_value);
    driver->model = archive_load_gma(buffer, driver->textures);
    archive_change_dir("..");
    archive_set_enabled( (0));
    archive_set_disc_fallback( (0));
    driver_init_pose(driver, 0, car_kind, chara_id, seat);
}

void driver_calc_mtxA_from_pose(DriverPose *pose, u32 joint) {
    switch (joint) {
    case 0:
        mathutil_mtxA_from_rotate_z(0U);
        mathutil_mtxA_rotate_y(0U);
        mathutil_mtxA_rotate_x(pose->root_rot_x);
        return;
    case 1:
        mathutil_mtxA_from_rotate_z(0x4000U);
        mathutil_mtxA_rotate_y(pose->torso_rot_y);
        mathutil_mtxA_rotate_x(0x4000U);
        return;
    case 2:
        mathutil_mtxA_set_3x3_rotate_z(0x4000U);
        mathutil_mtxA_rotate_y(pose->head_rot_y);
        mathutil_mtxA_rotate_x(0U);
        av_system_mathutil_data->mtxA[0][3] = 0.0f;
        av_system_mathutil_data->mtxA[1][3] = pose->head_offset_y;
        av_system_mathutil_data->mtxA[2][3] = pose->head_offset_z;
        return;
    case 3:
        mathutil_mtxA_set_3x3_rotate_z(pose->upper_arm_rot.z);
        mathutil_mtxA_rotate_y(pose->upper_arm_rot.y);
        mathutil_mtxA_rotate_x(pose->upper_arm_rot.x);
        av_system_mathutil_data->mtxA[0][3] = pose->upper_arm_offset.x;
        av_system_mathutil_data->mtxA[1][3] = pose->upper_arm_offset.y;
        av_system_mathutil_data->mtxA[2][3] = pose->upper_arm_offset.z;
        return;
    case 4:
        mathutil_mtxA_set_3x3_rotate_z(pose->forearm_rot.z);
        mathutil_mtxA_rotate_y(pose->forearm_rot.y);
        mathutil_mtxA_rotate_x(pose->forearm_rot.x);
        av_system_mathutil_data->mtxA[0][3] = pose->forearm_offset.x;
        av_system_mathutil_data->mtxA[1][3] = pose->forearm_offset.y;
        av_system_mathutil_data->mtxA[2][3] = pose->forearm_offset.z;
        return;
    case 5:
        mathutil_mtxA_set_3x3_rotate_z((s16) (-0x4000 - (pose->upper_arm_rot.z + 0x4000)));
        mathutil_mtxA_rotate_y(pose->upper_arm_rot.y);
        mathutil_mtxA_rotate_x((s16) (-0x4000 - (pose->upper_arm_rot.x + 0x4000)));
        av_system_mathutil_data->mtxA[0][3] = (f32) -pose->upper_arm_offset.x;
        av_system_mathutil_data->mtxA[1][3] = pose->upper_arm_offset.y;
        av_system_mathutil_data->mtxA[2][3] = pose->upper_arm_offset.z;
        return;
    case 6:
        mathutil_mtxA_set_3x3_rotate_z((s16) (0x4000 - (pose->forearm_rot.z - 0x4000)));
        mathutil_mtxA_rotate_y(pose->forearm_rot.y);
        mathutil_mtxA_rotate_x((s16) (0x4000 - (pose->forearm_rot.x - 0x4000)));
        av_system_mathutil_data->mtxA[0][3] = (f32) -pose->forearm_offset.x;
        av_system_mathutil_data->mtxA[1][3] = pose->forearm_offset.y;
        av_system_mathutil_data->mtxA[2][3] = pose->forearm_offset.z;
        return;
    case 7:
        mathutil_mtxA_from_rotate_z(-0x4000U);
        mathutil_mtxA_rotate_y(pose->waist_rot_y);
        mathutil_mtxA_rotate_x(-0x4000U);
        return;
    case 8:
        mathutil_mtxA_set_3x3_rotate_z((s16) (0x4000 - (pose->leg_rot.z - 0x4000)));
        mathutil_mtxA_rotate_y(pose->leg_rot.y);
        mathutil_mtxA_rotate_x((s16) (0x4000 - (pose->leg_rot.x - 0x4000)));
        av_system_mathutil_data->mtxA[0][3] = (f32) -pose->leg_offset.x;
        av_system_mathutil_data->mtxA[1][3] = pose->leg_offset.y;
        av_system_mathutil_data->mtxA[2][3] = pose->leg_offset.z;
        return;
    case 9:
        mathutil_mtxA_set_3x3_rotate_z(pose->leg_rot.z);
        mathutil_mtxA_rotate_y(pose->leg_rot.y);
        mathutil_mtxA_rotate_x(pose->leg_rot.x);
        av_system_mathutil_data->mtxA[0][3] = pose->leg_offset.x;
        av_system_mathutil_data->mtxA[1][3] = pose->leg_offset.y;
        av_system_mathutil_data->mtxA[2][3] = pose->leg_offset.z;
        /* fallthrough */
    default:
        return;
    }
}


static inline s8 driver_get_joint_index(s32 c) {
	const s8 *p = (const s8 *)&driver_joint_ids;
	s32 k;
	for (k = 0; k < 10; k++) {
		if ((s8)c == *p) {
			return k;
		}
		p++;
	}
	return 0;
}

void driver_draw(Driver *self, s32 enlarged) {
	s32 i;
	void **out;
	void *model;
	CharacterPart *part;
	struct DriverDrawModel *rec;
	s32 ok;

	model = self->model;
	out = (void **)av_disp_get_mtx_table();
	mathutil_mtxA_push();
	for (i = 0; i < self->part_count; i++) {
		part = &self->parts[i];
		rec = (struct DriverDrawModel *)av_load_find_model(model, part->model_name);
		if (rec != 0) {
			mathutil_mtxA_from_mtxB_translate(&self->pos);
			mathutil_mtxA_rotate_z(self->rot_z);
			mathutil_mtxA_rotate_y(self->rot_y);
			mathutil_mtxA_rotate_x(self->rot_x);
			if (self->in_custom_car != 0) {
				mathutil_mtxA_translate(&driver_custom_car_offsets[self->chara_id]);
			}
			if (self->in_custom_car != 0) {
				mathutil_mtxA_scale_uniform(driver_custom_car_scales[self->chara_id]);
			}
			ok = 1;
			if ((rec->flags & 0xC) != 0 && part->joints != NULL) {
				s32 j;
				for (j = 0; j < rec->count; j++) {
					const s8 *str = (const s8 *)part->joints;
					u8 c = str[j];
					s8 idx = driver_get_joint_index(c);
					out[j] = self->joints[idx];
				}
			} else if ((rec->flags & 0xC) != 0) {
				av_disp_reset_model_mtxs(rec, 0);
			} else {
				ok = 0;
			}
			if (ok != 0) {
				if (enlarged != 0) {
					mathutil_mtxA_scale_uniform(5.0f);
					objput_set_cull_radius_scale(5.0f);
				}
				gxutil_load_pos_nrm_mtxA();
				objput_draw_model_immediate(rec);
			}
		}
	}
	mathutil_mtxA_pop();
}

// Initializes the driver's chara_id from the active configuration and shared systems.
void driver_update(Driver *driver, CarBody *car) {
    s16 orientation[3];
    void *base;

    if (car != 0) {
        base = car->mtx;
    } else {
        base = av_system_mathutil_data->mtxA;
    }

    mathutil_mtxA_push();
    mathutil_mtxA_from_mtx(base);
    mathutil_mtxA_translate(&driver->seat);
    mathutil_mtxA_translate(&driver->seat_offset);
    mathutil_mtxA_to_euler_zyx(orientation);

    driver->pos.x = av_system_mathutil_data->mtxA[0][3];
    driver->pos.y = av_system_mathutil_data->mtxA[1][3];
    driver->pos.z = av_system_mathutil_data->mtxA[2][3];
    driver->rot_x = orientation[0];
    driver->rot_y = orientation[1];
    driver->rot_z = orientation[2];

    driver_update_torso(driver, car);
    driver_update_head(driver, car);
    driver_update_arm(driver, car, 1);
    driver_update_arm(driver, car, 0);
    mathutil_mtxA_pop();
}

void driver_update_torso(Driver *driver, CarBody *veh)
{
    mathutil_mtxA_from_mtx(driver);
    if (veh == NULL) {
        driver->pitch = 0.0f;
        driver->yaw = 0.0f;
        driver->roll = 0.0f;
    } else {
        f32 rad = -veh->angular_momentum.y / veh->inertia_y;
        f32 side_speed = 0.5f * (veh->local_momentum_x / veh->mass);
        f32 yaw = 50.0f * side_speed + 10.0f * (57.2957763671875f * rad);
        f32 roll = -10.0f * (side_speed + 57.2957763671875f * rad);
        f32 speed_z;
        f32 limit;
        s32 locked;

        speed_z = veh->local_momentum_z / veh->mass;

        driver->pitch += 0.2f * (-30.0f * ((speed_z < -1.8518518209457397f ? -(1.8518518209457397f + speed_z) : 0.0f) / 4.166666507720947f) - driver->pitch);

        locked = 0;
        if (driver->in_custom_car != 0) {
            u8 chara_id = driver->chara_id;
            if (chara_id == 0x21 || chara_id == 0x2a || chara_id == 0x2b) {
                locked = 1;
            }
        }
        limit = locked ? 0.0f : 25.0f;
        if (yaw > limit) {
            yaw = limit;
        } else if (yaw < -limit) {
            yaw = -limit;
        }
        driver->yaw += 0.2f * (yaw - driver->yaw);

        if (roll > 30.0f) {
            roll = 30.0f;
        } else if (roll < -30.0f) {
            roll = -30.0f;
        }
        driver->roll += 0.2f * (roll - driver->roll);
    }
    mathutil_mtxA_rotate_z((182.04444885253906f * driver->pitch));
    mathutil_mtxA_rotate_y((s32)(182.04444885253906f * driver->yaw));
    mathutil_mtxA_rotate_x((s32)(182.04444885253906f * driver->roll));
    mathutil_mtxA_to_mtx(driver->joints[1]);
}

/* The TU's shared literal pool (lbl_1_rodata_4A28 .. +0x58) in retail order, so the
 * function's own literals dedupe onto retail's displacements. */

void driver_update_head(Driver *driver, CarBody *veh) {
    mathutil_mtxA_push();
    if (veh == NULL) {
        driver->head_roll = 0.0f;
    } else {
        f32 yaw_rate;
        f32 speed;
        f32 yaw;
        f32 roll;

        yaw_rate = -veh->angular_momentum.y / veh->inertia_y;
        speed = -veh->local_momentum_z / veh->mass;
        speed -= 0.46296295523643494f;
        if (speed < 0.0f) {
            speed = 0.0f;
        }
        speed = speed / 4.166666507720947f;
        if (speed > 1.0f) {
            speed = 1.0f;
        }
        yaw = 15.0f * (57.2957763671875f * yaw_rate);
        speed = speed * (-30.0f * veh->steer);
        roll = yaw + speed;
        if (roll > 45.0f) {
            roll = 45.0f;
        } else if (roll < -45.0f) {
            roll = -45.0f;
        }
        driver->head_roll = driver->head_roll + 0.1f * (roll - driver->head_roll);
    }
    mathutil_mtxA_mult_right(driver->mtx[3]);
    mathutil_mtxA_rotate_x((s32)(182.04444885253906f * (0.75f * driver->yaw)));
    mathutil_mtxA_rotate_y((s32)(182.04444885253906f * driver->pitch));
    mathutil_mtxA_rotate_z((182.04444885253906f * driver->head_roll));
    mathutil_mtxA_to_mtx(driver->joints[2]);
    mathutil_mtxA_pop();
}

#include "mathutil_lc.h"
#include "mathutil_mtxA_set_translate.h"
#include "mathutil_mtxA_translate_col.h"
/* primes the shared literal pool lbl_1_rodata_4A28 in retail order */

#define MTXA (mathutilData->mtxA)

void driver_update_arm(Driver *obj, CarBody *body, s32 side) {
    DriverVec tip;
    DriverVec dir;
    DriverVec bend;
    DriverVec mid;
    f32 a;
    f32 b;
    f32 offset_x;
    f32 *mtx;
    DriverVec *ofs;
    s32 first_joint;
    s32 second_joint;
    f32 *second_mtx;
    f32 v;
    f32 r1sq;
    f32 x;
    f32 y;
    f32 upper_len;
    f32 lenDiff;
    f32 dist;

    if (body != NULL) {
        v = body->steer;
    } else {
        v = 0.0f;
    }
    if (side != 0) {
        mtx = obj->mtx[1][0];
        offset_x = 0.05f;
        ofs = &obj->hand_offset[0];
        first_joint = 3;
        second_joint = 4;
        if (v > 0.0f) {
            a = v;
            b = 0.0f;
        } else {
            a = 0.0f;
            b = v;
        }
    } else {
        mtx = obj->mtx[2][0];
        offset_x = -0.05f;
        ofs = &obj->hand_offset[1];
        first_joint = 5;
        second_joint = 6;
        if (v > 0.0f) {
            a = 0.0f;
            b = v;
        } else {
            a = v;
            b = 0.0f;
        }
    }

    mathutil_mtxA_push();
    mathutil_mtxA_rotate_x((s32)(182.04445f * (25.0f * b)));
    mathutil_mtxA_mult_right(mtx);
    mathutil_mtxA_rotate_x((s32)(182.04445f * (25.0f * a)));
    mtx = &obj->joints[first_joint][0][0];
    mathutil_mtxA_to_mtx(mtx);

    mathutil_mtxA_from_identity();
    mathutil_mtxA_set_translate(ofs);
    mathutil_mtxA_translate_x(offset_x);
    mathutil_mtxA_rotate_z((182.04445f * (-60.0f * v)));
    mathutil_mtxA_translate_xyz(-offset_x, 0.0f, 0.02f);
    psvec_set(&tip.x, MTXA[2][3], MTXA[1][3], MTXA[0][3]);
    second_mtx = &obj->joints[second_joint][0][0];
    mathutil_mtxA_from_mtx(mtx);

    dir.x = tip.x - av_system_mathutil_data->mtxA[0][3];
    dir.y = tip.y - av_system_mathutil_data->mtxA[1][3];
    dir.z = tip.z - av_system_mathutil_data->mtxA[2][3];
    dist = mathutil_sqrt(mathutil_sum_of_sq_3(dir.x, dir.y, dir.z));
    mathutil_vec_normalize_len(&dir);
    skl_set_mtxA_rot_from_x_axis( (Vec3 *)(void *)(&dir));

    upper_len = obj->upper_arm;
    r1sq = upper_len * upper_len;
    lenDiff = r1sq - (obj->forearm * obj->forearm);
    x = (lenDiff + dist * dist) / (2.0f * dist);
    if (upper_len > x) {
        y = mathutil_sqrt(r1sq - x * x);
    } else {
        y = 0.0f;
        x = upper_len;
    }
    y = -y;
    mathutil_mtxA_tf_vec_xyz(&bend, x, y, 0.0f);
    mid.x = mtx[3] + bend.x;
    mid.y = mtx[7] + bend.y;
    mid.z = mtx[11] + bend.z;
    mathutil_vec_normalize_len(&bend);
    skl_set_mtxA_rot_from_x_axis( (Vec3 *)(void *)(&bend));
    mathutil_mtxA_to_mtx(mtx);

    bend.x = tip.x - mid.x;
    bend.y = tip.y - mid.y;
    bend.z = tip.z - mid.z;
    mathutil_vec_normalize_len(&bend);
    skl_set_mtxA_rot_from_x_axis( (Vec3 *)(void *)(&bend));
    mathutil_mtxA_set_translate(&mid);
    mathutil_mtxA_to_mtx(second_mtx);
    mathutil_mtxA_pop();
}

u32 retrace_count;

void retrace_count_callback(u32 retraceCount) {
    retrace_count += 1;
}

void retrace_update_pads_callback(u32 retraceCount) {
    pad_poll_in_retrace();
}

void retrace_init(void) {
    retrace_count = 0;
    VISetPreRetraceCallback(retrace_count_callback);
    VISetPostRetraceCallback(retrace_update_pads_callback);
}

// Returns the number of retrace callbacks so far.
u32 retrace_get_count(void) {
    return retrace_count;
}

void debug_text_printf(const char *format, ...) {
    char buffer[0x200];
#ifdef __MWERKS__
    VsprintfVaList args;

    debug_print_set_kind(0);
    __builtin_va_info(&args);
    vsprintf((u32)buffer, (u32)(format), (u32)(VsprintfVaList *)(&args));
#else
    va_list args;

    debug_print_set_kind(0);
    va_start(args, format);
    vsprintf(buffer, format, args);
    va_end(args);
#endif
    debug_print_puts(buffer);
}

// debug_text_puts: Take an argument, call debug_print_set_kind(0), then debug_print_puts with original arg.

void debug_text_puts(const char *text) {
    debug_print_set_kind(0);
    debug_print_puts(text);
}

void debug_text_set_pos_in_cells(int col, int row) {
    debug_print_set_kind(0);
    debug_print_set_pos_in_cells(col, row);
}

// Sets the position of the debug text.
void debug_text_set_pos(u16 x, u16 y) {
    debug_print_set_kind(0);
    debug_print_set_pos(x, y);
}

// Sets the colour of the debug text.
void debug_text_set_color(u8 color_code) {
    debug_print_set_kind(0);
    debug_print_set_color_code(color_code);
}

void debug_text_clear(void) {
    debug_print_set_kind(0);
    debug_print_init();
}


/* retail data of this TU that follows the driver_calc_mtxA_from_pose switch table */
Vec3 driver_seat_positions[44] = {
    {0.0f, 0.62f, 1.085f},
    {0.0f, 0.35999998f, -0.4715f},
    {0.0f, 0.55f, 0.115f},
    {0.0f, 0.50500005f, 0.4f},
    {0.0f, 0.52500004f, -1.0100001f},
    {0.0f, 0.63000005f, -1.29f},
    {0.0f, 0.43000004f, -0.665f},
    {0.0f, 0.435f, -0.61f},
    {0.0f, 0.825f, -0.31f},
    {0.0f, 0.64000005f, 0.2f},
    {0.0f, 0.62f, -1.02f},
    {0.0f, 0.39000002f, -0.96000004f},
    {0.0f, 0.73f, 0.4625f},
    {0.0f, 0.48499998f, -0.3f},
    {0.0f, 0.63000005f, 0.089999996f},
    {0.0f, 0.45000002f, 0.4975f},
    {0.0f, 0.585f, -0.20750001f},
    {0.0f, 0.615f, -0.175f},
    {0.0f, 1.0f, -0.66f},
    {0.0f, 0.93f, 1.04f},
    {0.0f, 0.92f, 1.0600001f},
    {0.71500003f, 0.41500002f, 0.925f},
    {0.0f, 0.52f, 0.29000002f},
    {0.0f, 0.44000003f, -1.115f},
    {0.0f, 0.375f, -0.27f},
    {0.0f, 0.76f, -0.030000001f},
    {0.0f, 0.39000002f, -0.020000001f},
    {0.0f, 0.73f, 0.035f},
    {0.0f, 0.85f, -0.07f},
    {0.0f, 1.455f, 0.81000006f},
    {0.0f, 0.8f, -0.065f},
    {0.0f, 0.65000004f, -0.19f},
    {0.0f, 1.475f, 0.59499997f},
    {0.0f, 0.85f, -1.7200001f},
    {0.0f, 2.0f, 0.0f},
    {0.0f, 0.565f, -0.1f},
    {0.0f, 0.65000004f, -0.725f},
    {0.0f, 0.7f, -0.92f},
    {-0.29000002f, 0.7f, -0.29000002f},
    {0.0f, 2.0f, 0.0f},
    {0.0f, 0.685f, -0.43000004f},
    {-0.71500003f, 0.345f, 0.805f},
    {0.42f, 0.85f, -1.17f},
    {-0.42f, 0.85f, -1.17f},
};
DriverPose driver_poses[44] = {
    {5461, -1075, 15645, {-13470, 11405, -16668}, {12909, 12235, 10276}, 5461, {30492, 15819, 31839}, 0.16962f, 0.016737f,
     {-0.167718f, 0.089449f, -0.002795f}, {-0.169178f, 0.035926f, -0.106301f}, {-0.065767f, -0.111901f, -0.061715f}, {-0.13f, 0.095f, -0.275f}, 0.116534f, 0.182986f},
    {8192, -3896, 16027, {-14526, 13427, -18654}, {14973, 12457, 11016}, 8192, {16456, 12371, 15714}, 0.194106f, 0.067651f,
     {-0.085861f, 0.141558f, 0.067288f}, {-0.09428f, 0.10348f, -0.066566f}, {-0.0405f, -0.065951f, -0.062421f}, {-0.0725f, 0.142f, -0.1785f}, 0.139419f, 0.120364f},
    {3671, -2221, 15241, {-15262, 10773, -16052}, {12996, 14576, 12411}, 3671, {19167, 15001, 19058}, 0.219085f, 0.040336f,
     {-0.102679f, 0.165886f, 0.027731f}, {-0.100232f, 0.08907f, -0.101084f}, {-0.045f, -0.092384f, -0.031269f}, {-0.091225f, 0.111561f, -0.239479f}, 0.15f, 0.1405f},
    {6371, -2750, 15827, {-13500, 14032, -18273}, {13188, 14258, 8547}, 6371, {20656, 13990, 22958}, 0.206467f, 0.050336f,
     {-0.116365f, 0.15843f, 0.043653f}, {-0.120909f, 0.133618f, -0.066289f}, {-0.043292f, -0.064662f, -0.04222f}, {-0.1f, 0.156f, -0.2145f}, 0.112799f, 0.151342f},
    {1820, 7354, 14002, {-13730, 1486, -18495}, {8161, 12639, 6008}, 1820, {23371, 13641, 27127}, 0.253386f, -0.177284f,
     {-0.155598f, 0.192365f, -0.176055f}, {-0.190124f, 0.02413f, -0.200694f}, {-0.07f, -0.098482f, -0.017361f}, {-0.142242f, 0.055228f, -0.352834f}, 0.1735f, 0.1625f},
    {2494, 5510, 12940, {-14323, 9414, -16232}, {8438, 14537, 7047}, 2498, {22657, 15458, 22477}, 0.180939f, -0.122168f,
     {-0.1375f, 0.137654f, -0.071642f}, {-0.136012f, 0.035428f, -0.20115f}, {-0.065f, -0.103246f, -0.030357f}, {-0.114703f, 0.052506f, -0.353726f}, 0.165f, 0.155f},
    {6371, -2207, 15973, {-12684, 10671, -18626}, {4896, 14253, -451}, 6371, {27066, 15782, 26882}, 0.220495f, 0.043515f,
     {-0.116148f, 0.155943f, 0.023976f}, {-0.129475f, 0.094888f, -0.078465f}, {-0.055f, -0.060825f, -0.039534f}, {-0.101101f, 0.093661f, -0.215557f}, 0.119998f, 0.140002f},
    {8344, -6111, 12799, {-22346, 15049, -27731}, {18257, 12244, 12690}, 8344, {21154, 12948, 25540}, 0.190501f, 0.115964f,
     {-0.136106f, 0.115055f, 0.085344f}, {-0.158304f, 0.103417f, -0.1094f}, {-0.059f, -0.075243f, -0.076779f}, {-0.125f, 0.1935f, -0.3385f}, 0.19635f, 0.248417f},
    {1820, 681, 16249, {-10185, 12250, -19847}, {12604, 9545, 4061}, 1820, {-25893, 12156, -23798}, 0.314158f, -0.004689f,
     {-0.213205f, 0.217005f, 0.000663f}, {-0.238583f, 0.1434f, -0.185394f}, {-0.119409f, -0.092647f, -0.013794f}, {-0.125f, 0.19f, -0.345f}, 0.20169f, 0.201362f},
    {7281, -3264, 15976, {-14563, 12912, -19587}, {9492, 15418, 4588}, 7281, {-19335, 15659, -19401}, 0.191384f, 0.05362f,
     {-0.096415f, 0.129309f, 0.053397f}, {-0.110437f, 0.085087f, -0.080799f}, {-0.04013f, -0.057149f, -0.044683f}, {-0.1f, 0.09f, -0.205f}, 0.141988f, 0.124736f},
    {6917, -2798, 16239, {-14075, 7124, -19455}, {8163, 13854, 3775}, 6917, {30330, 14708, 32200}, 0.217846f, 0.052659f,
     {-0.116f, 0.148953f, 0.052349f}, {-0.147872f, 0.043848f, -0.037022f}, {-0.055f, -0.058673f, -0.042662f}, {-0.1f, 0.061971f, -0.243894f}, 0.141598f, 0.213111f},
    {6371, -2366, 14843, {-14868, 9130, -17551}, {12678, 13568, 10468}, 6371, {21380, 15063, 21161}, 0.219607f, 0.041293f,
     {-0.08f, 0.150994f, 0.046134f}, {-0.089101f, 0.070013f, -0.051516f}, {-0.038536f, -0.053727f, -0.034564f}, {-0.07f, 0.1f, -0.18f}, 0.127186f, 0.133313f},
    {3276, -801, 12432, {-14697, 9026, -17911}, {5907, 15090, 3127}, 3276, {26380, 15636, 27307}, 0.2509f, 0.008824f,
     {-0.109517f, 0.188742f, 0.011132f}, {-0.121103f, 0.110188f, -0.082106f}, {-0.0472f, -0.094973f, -0.023221f}, {-0.098707f, 0.11711f, -0.270126f}, 0.122467f, 0.189476f},
    {8192, -3213, 16071, {-17695, 11475, -23584}, {17652, 11301, 11475}, 8192, {24369, 14500, 24668}, 0.19461f, 0.054723f,
     {-0.097502f, 0.117237f, 0.057946f}, {-0.133943f, 0.073107f, -0.054551f}, {-0.039f, -0.053034f, -0.049498f}, {-0.105f, 0.13f, -0.175f}, 0.126218f, 0.136317f},
    {2730, -3550, 16257, {-13395, 9802, -20820}, {11368, 12538, 4787}, 2730, {-32298, 14652, -30740}, 0.253115f, 0.08049f,
     {-0.123749f, 0.190137f, 0.026329f}, {-0.171565f, 0.084581f, -0.132261f}, {-0.079435f, -0.095757f, -0.023063f}, {-0.11f, 0.115f, -0.31f}, 0.196415f, 0.190544f},
    {3640, -2549, 16202, {-15180, 8834, -18691}, {13059, 13821, 9942}, 3640, {-22253, 15522, -22441}, 0.234108f, 0.069672f,
     {-0.102902f, 0.151598f, 0.049134f}, {-0.120505f, 0.073331f, -0.041619f}, {-0.049927f, -0.068985f, -0.022442f}, {-0.1f, 0.102199f, -0.182804f}, 0.121126f, 0.145558f},
    {0, 8905, 13973, {-11209, -370, -23397}, {4822, 10538, -1266}, 0, {-23633, 15354, -23909}, 0.193877f, -0.200199f,
     {-0.116f, 0.141805f, -0.14592f}, {-0.221021f, 0.009879f, -0.139942f}, {-0.048827f, -0.083966f, 0.0025f}, {-0.14f, 0.0f, -0.27f}, 0.16873f, 0.153549f},
    {2711, -1681, 16288, {-14356, 9656, -15749}, {-4958, 15018, -5987}, 2711, {-27486, 14419, -26200}, 0.212538f, 0.030258f,
     {-0.114896f, 0.150798f, 0.00487f}, {-0.110308f, 0.075547f, -0.095334f}, {-0.04989f, -0.070708f, -0.016214f}, {-0.096025f, 0.066311f, -0.224428f}, 0.125398f, 0.130209f},
    {5825, -2072, 14107, {-12677, 8584, -19506}, {8849, 12566, 3308}, 5825, {24896, 14523, 26545}, 0.220474f, 0.044883f,
     {-0.115278f, 0.154242f, 0.032053f}, {-0.142195f, 0.067011f, -0.06637f}, {-0.052626f, -0.06281f, -0.036297f}, {-0.09f, 0.084141f, -0.209691f}, 0.134242f, 0.153488f},
    {7281, -2018, 14368, {-13875, 14014, -14679}, {10351, 15358, 9632}, 7281, {19351, 13557, 21966}, 0.246317f, 0.048261f,
     {-0.115845f, 0.181674f, 0.050925f}, {-0.109529f, 0.143394f, -0.116858f}, {-0.048364f, -0.086643f, -0.069427f}, {-0.1f, 0.156f, -0.277f}, 0.17221f, 0.16092f},
    {8192, -2258, 16189, {-14852, 14569, -16690}, {15510, 13176, 13735}, 8192, {16355, 13624, 15568}, 0.216167f, 0.042505f,
     {-0.082128f, 0.148185f, 0.043848f}, {-0.082883f, 0.122496f, -0.102371f}, {-0.043237f, -0.063811f, -0.060276f}, {-0.0725f, 0.1625f, -0.2325f}, 0.14846f, 0.136535f},
    {1820, -1297, 14630, {-16446, 8173, -20218}, {16545, 13481, 12749}, 1820, {16819, 15372, 16792}, 0.262078f, 0.026176f,
     {-0.074203f, 0.183272f, 0.023886f}, {-0.107671f, 0.096363f, -0.068901f}, {-0.048311f, -0.111563f, -0.017133f}, {-0.09f, 0.145f, -0.25f}, 0.131463f, 0.188347f},
    {3640, -2660, 16167, {-12690, 9726, -16573}, {7575, 13463, 4581}, 3643, {-28723, 15635, -29007}, 0.232076f, 0.054499f,
     {-0.108472f, 0.165082f, 0.034812f}, {-0.109796f, 0.092136f, -0.063526f}, {-0.04732f, -0.068979f, -0.022461f}, {-0.078488f, 0.106845f, -0.183811f}, 0.122448f, 0.12516f},
    {3640, -2509, 16023, {-12669, 8533, -19676}, {5147, 13525, -744}, 3640, {18589, 13411, 18280}, 0.289835f, 0.064099f,
     {-0.131642f, 0.203911f, 0.07015f}, {-0.166019f, 0.098648f, -0.048069f}, {-0.052111f, -0.096332f, -0.032392f}, {-0.115f, 0.095f, -0.23f}, 0.161982f, 0.188984f},
    {8192, -4192, 16329, {-15021, 10883, -21131}, {13719, 13646, 7880}, 8192, {32031, 15622, 32623}, 0.209066f, 0.078361f,
     {-0.114896f, 0.154345f, 0.043898f}, {-0.141443f, 0.100094f, -0.059793f}, {-0.055f, -0.053034f, -0.049498f}, {-0.115f, 0.125f, -0.195f}, 0.119998f, 0.140002f},
    {7281, -3176, 15633, {-12813, 14955, -11790}, {14761, 13251, 15887}, 7281, {19029, 13688, 20924}, 0.217642f, 0.062366f,
     {-0.100912f, 0.140896f, 0.065175f}, {-0.092068f, 0.122129f, -0.085324f}, {-0.041542f, -0.06699f, -0.055864f}, {-0.09f, 0.1655f, -0.2255f}, 0.151922f, 0.146746f},
    {2730, -2331, 15946, {-10929, 8141, -19607}, {8012, 11002, 1496}, 2730, {25223, 15015, 24971}, 0.357803f, 0.076695f,
     {-0.206695f, 0.27374f, 0.073494f}, {-0.251083f, 0.134677f, -0.071067f}, {-0.114738f, -0.070678f, -0.016345f}, {-0.145f, 0.15f, -0.26f}, 0.205443f, 0.217219f},
    {5461, -2281, 15308, {-14169, 9376, -21319}, {12332, 12696, 5882}, 5461, {21995, 14773, 24270}, 0.251823f, 0.047861f,
     {-0.116f, 0.176342f, 0.050455f}, {-0.159128f, 0.092094f, -0.068543f}, {-0.055f, -0.064038f, -0.034083f}, {-0.115f, 0.12f, -0.21f}, 0.152047f, 0.150785f},
    {3640, -1579, 16365, {-11354, 7507, -21288}, {8074, 11071, 411}, 3640, {23600, 11676, 24484}, 0.322305f, 0.059795f,
     {-0.154389f, 0.249356f, 0.027568f}, {-0.211498f, 0.136985f, -0.082931f}, {-0.063f, -0.089271f, -0.03249f}, {-0.135f, 0.14f, -0.22f}, 0.167627f, 0.156999f},
    {8192, -4004, 14088, {-15870, 8559, -23414}, {15832, 9211, 8551}, 8192, {17851, 8573, 20859}, 0.287379f, 0.121101f,
     {-0.138654f, 0.204653f, 0.068987f}, {-0.210861f, 0.114264f, -0.055142f}, {-0.0565f, -0.070707f, -0.070714f}, {-0.12617f, 0.205f, -0.20624f}, 0.169683f, 0.19554f},
    {5461, -1179, 15858, {-13574, 11257, -16021}, {4600, 14930, 2512}, 5461, {-23319, 13977, -22477}, 0.239264f, 0.033043f,
     {-0.138514f, 0.151957f, 0.027827f}, {-0.135722f, 0.071773f, -0.122049f}, {-0.0565f, -0.086601f, -0.050002f}, {-0.11434f, 0.077025f, -0.279013f}, 0.17f, 0.1585f},
    {8192, -1951, 15812, {-9920, 10118, -19397}, {6795, 11945, -1292}, 8192, {24792, 13494, 25580}, 0.442488f, 0.064299f,
     {-0.215761f, 0.343732f, 0.081858f}, {-0.253844f, 0.215581f, -0.113245f}, {-0.11339f, -0.089792f, -0.086256f}, {-0.160845f, 0.204004f, -0.319993f}, 0.236512f, 0.226997f},
    {4551, -521, 16341, {-12784, 10878, -19319}, {311, 14596, -5761}, 4551, {22794, 13952, 23532}, 0.204527f, 0.020856f,
     {-0.084475f, 0.155235f, 0.002633f}, {-0.104237f, 0.086857f, -0.119432f}, {-0.05016f, -0.066765f, -0.028374f}, {-0.085f, 0.075f, -0.25f}, 0.141301f, 0.132509f},
    {5461, -3356, 15768, {-18001, 8012, -27239}, {19536, 12396, 9594}, 5461, {16223, 14480, 16238}, 0.152614f, 0.04579f,
     {-0.067721f, 0.098967f, 0.029578f}, {-0.10036f, 0.079838f, -0.006972f}, {-0.04531f, -0.020299f, -0.011719f}, {-0.085f, 0.1f, -0.07f}, 0.052604f, 0.067933f},
    {7281, -2020, 14368, {-17614, 12660, -17552}, {18965, 14623, 18915}, 7281, {-17886, 16378, -17887}, 0.201469f, 0.0501f,
     {-0.091381f, 0.118053f, 0.035368f}, {-0.096492f, 0.072621f, -0.087203f}, {-0.03894f, -0.082534f, -0.069249f}, {-0.105f, 0.107f, -0.295f}, 0.13082f, 0.210793f},
    {7281, -2344, 16024, {-14214, 11377, -20086}, {10361, 14552, 4802}, 7281, {21815, 12562, 24157}, 0.197176f, 0.042262f,
     {-0.079601f, 0.138425f, 0.024706f}, {-0.094116f, 0.099259f, -0.055512f}, {-0.034105f, -0.048561f, -0.040745f}, {-0.0775f, 0.1075f, -0.16f}, 0.090441f, 0.106121f},
    {8192, -2246, 16170, {-16943, 14614, -18720}, {16774, 13831, 14978}, 8192, {16402, 13636, 15645}, 0.174624f, 0.031569f,
     {-0.06859f, 0.111639f, 0.035681f}, {-0.073872f, 0.088452f, -0.103137f}, {-0.0405f, -0.065954f, -0.062418f}, {-0.07f, 0.117f, -0.2185f}, 0.14084f, 0.118906f},
    {1820, -2441, 16368, {-14794, 9124, -18269}, {9484, 14725, 6439}, 1820, {-27335, 15919, -27501}, 0.167319f, 0.029259f,
     {-0.076665f, 0.122719f, 0.038407f}, {-0.09039f, 0.047625f, -0.05296f}, {-0.036315f, -0.061084f, -0.00823f}, {-0.073955f, 0.059291f, -0.178575f}, 0.119061f, 0.127221f},
    {910, -6428, 15099, {-22007, 12958, -27669}, {21023, 12262, 14795}, 910, {30063, 14499, 30174}, 0.162572f, 0.075609f,
     {-0.064056f, 0.059576f, 0.049549f}, {-0.099063f, 0.040957f, -0.066792f}, {-0.028085f, -0.059153f, -0.005174f}, {-0.09f, 0.1f, -0.21f}, 0.122911f, 0.155167f},
    {910, 0, 15987, {-20222, 11248, -31024}, {24791, 13902, 13418}, 910, {-18385, 14812, -18647}, 0.308951f, -0.003616f,
     {-0.071675f, 0.182083f, 8.8e-05f}, {-0.121221f, 0.173718f, -0.093569f}, {-0.111384f, -0.024827f, -0.002229f}, {-0.115f, 0.195f, -0.185f}, 0.106285f, 0.094081f},
    {2912, -2254, 16372, {-14387, 11186, -16873}, {10250, 14666, 8067}, 2912, {16384, 15150, 16384}, 0.226503f, 0.036251f,
     {-0.116148f, 0.163525f, 0.026369f}, {-0.119312f, 0.096146f, -0.097585f}, {-0.055f, -0.073867f, -0.018575f}, {-0.1f, 0.115f, -0.26f}, 0.141118f, 0.164643f},
    {2730, -631, 12767, {26894, 13525, 22320}, {19803, 8138, 14440}, 2730, {-25985, 12741, -27213}, 0.192352f, 0.023132f,
     {-0.08503f, 0.116707f, 0.009747f}, {-0.097138f, 0.135636f, -0.070178f}, {-0.060429f, -0.046915f, -0.009986f}, {-0.085f, 0.2f, -0.135f}, 0.083024f, 0.092151f},
    {5461, -3356, 15768, {-18001, 8012, -27239}, {19536, 12396, 9594}, 5461, {16223, 14480, 16238}, 0.152614f, 0.04579f,
     {-0.067721f, 0.098967f, 0.029578f}, {-0.10036f, 0.079838f, -0.006972f}, {-0.04531f, -0.020299f, -0.011719f}, {-0.085f, 0.1f, -0.07f}, 0.052604f, 0.067933f},
    {5461, -3356, 15768, {-18001, 8012, -27239}, {19536, 12396, 9594}, 5461, {16223, 14480, 16238}, 0.152614f, 0.04579f,
     {-0.067721f, 0.098967f, 0.029578f}, {-0.10036f, 0.079838f, -0.006972f}, {-0.04531f, -0.020299f, -0.011719f}, {-0.085f, 0.1f, -0.07f}, 0.052604f, 0.067933f},
};
f32 driver_custom_car_scales[44] = {
    1.0f, 1.0f, 1.0f, 1.0f, 0.9f, 1.0f, 1.0f, 0.9f, 0.8f, 1.0f, 1.0f,
    1.0f, 1.0f, 1.0f, 0.85f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1.0f, 1.0f, 1.0f, 1.0f, 0.75f, 1.0f, 0.85f, 0.85f, 0.85f, 0.65f, 1.0f,
    1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0.75f, 0.75f, 1.0f, 1.0f, 1.0f, 1.0f,
};
Vec3 driver_custom_car_offsets[44] = {
    {0.0f, 0.04f, 0.01f},
    {0.0f, 0.0f, -0.04f},
    {0.0f, 0.0f, 0.02f},
    {0.0f, 0.0f, -0.02f},
    {0.0f, 0.01f, 0.12f},
    {0.0f, 0.01f, 0.12f},
    {0.0f, 0.03f, 0.01f},
    {0.0f, 0.02f, 0.0f},
    {0.0f, -0.03f, -0.01f},
    {0.0f, 0.04f, -0.01f},
    {0.0f, 0.04f, 0.0f},
    {0.0f, -0.01f, -0.01f},
    {0.0f, -0.01f, 0.04f},
    {0.0f, -0.02f, -0.02f},
    {0.0f, 0.0f, 0.02f},
    {0.0f, 0.01f, -0.01f},
    {0.0f, 0.06f, 0.09f},
    {0.0f, 0.03f, 0.02f},
    {0.0f, 0.01f, 0.0f},
    {0.0f, -0.05f, 0.0f},
    {0.0f, 0.0f, 0.02f},
    {0.0f, 0.0f, -0.06f},
    {0.0f, 0.03f, 0.0f},
    {0.0f, -0.02f, 0.0f},
    {0.0f, -0.03f, -0.03f},
    {0.0f, 0.01f, 0.0f},
    {0.0f, 0.01f, 0.0f},
    {0.0f, 0.01f, 0.0f},
    {0.0f, -0.03f, 0.0f},
    {0.0f, -0.05f, -0.03f},
    {0.0f, 0.0f, 0.0f},
    {0.0f, -0.04f, 0.0f},
    {0.0f, 0.05f, 0.04f},
    {0.0f, 0.03f, -0.1f},
    {0.0f, 0.02f, 0.06f},
    {0.0f, 0.02f, 0.0f},
    {0.0f, 0.01f, 0.0f},
    {0.0f, 0.08f, 0.0f},
    {0.0f, 0.03f, -0.03f},
    {0.0f, -0.04f, -0.02f},
    {0.0f, 0.01f, 0.01f},
    {0.0f, 0.0f, -0.06f},
    {0.0f, 0.03f, -0.1f},
    {0.0f, 0.03f, -0.1f},
};
Vec3 driver_cockpit_seat_offsets[25] = {
    {0.0f, 0.14f, 0.09f},
    {0.0f, -0.02f, 0.19f},
    {0.0f, 0.36f, -1.26f},
    {0.0f, 0.3f, 0.1f},
    {0.0f, 0.49f, 0.11f},
    {0.0f, 0.05f, 0.02f},
    {0.0f, 0.26f, 0.06f},
    {0.0f, 0.36f, 0.2f},
    {0.0f, 0.22f, 0.07f},
    {0.0f, 0.28f, 0.12f},
    {0.0f, 0.16f, 0.1f},
    {0.0f, 0.04f, 0.14f},
    {0.0f, 0.2f, 0.1f},
    {0.0f, 0.14f, 0.0f},
    {0.0f, 0.26f, 0.03f},
    {0.0f, 0.14f, 0.1f},
    {0.0f, 0.06f, 0.14f},
    {0.0f, 0.3f, 0.22f},
    {0.0f, 0.3f, -0.35f},
    {0.0f, 0.4f, 0.12f},
    {0.0f, 0.24f, 0.08f},
    {0.0f, 0.24f, 0.08f},
    {0.0f, 0.24f, 0.08f},
    {0.0f, 0.12f, 0.11f},
    {0.0f, 0.16f, -0.01f},
};


