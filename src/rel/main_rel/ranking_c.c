/* Built with -fp_contract off (TU-wide build setting, MWCC's default; SMB1's game code from the same engine builds this way).
 * Retail fuses only the squared distance of the math library's inline-asm kernels. */
#include "types.h"
#include "rel/main_rel/camera_view.h"
#include "mathutil.h"
#include "mathutil_vec_distance_sq.h"
#include "psvec.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/ranking.h"
#include "game/rand.h"

/* ranking_c.c: background floating-object grid update (main.rel, one translation unit) */

typedef Vec3 RankingVector;




typedef struct {
    s32 active;
    s32 cooldown;
    RankingVector velocity;
    RankingVector spin;
    RankingVector copy;
    s32 ix;
    s32 iy;
    s32 iz;
    CourseObject *model;
} RankingSlot;

/* the course object's work (Obj_1_data_2A7E0.unk_3C): the floating objects and the grid cells they stand in */
typedef struct RankingWork {
    s32 count;
    s32 lap; /* of the car the camera follows */
    s32 next; /* the slot that starts to move next */
    u32 grid[20][20][40];
    RankingSlot slots[400];
} RankingWork;

typedef struct {
    u8 pad_0[0x118];
    u32 unk_118;
} RankingCar;






typedef struct {
    u8 r, g, b, a;
} RankingColor;

extern void fn_1_9A508(void);
extern void fn_1_9A7A8(void *);
extern void fn_1_9AD54(void);
extern void fn_1_9AD88(void);
extern f32 lbl_8006D188(u32);
extern void fn_1_627C(s32 index);
extern void *fn_1_8627C(s32);
extern u32 lbl_801A63C0;
#include "game/game_main.h"
#include "game/scene_work.h"

/* Auto-inlined into ranking_c_spawn_object; -inline auto also emits an out-of-line copy
 * whose literals land at the head of .rodata (0xD958..0xD977) and whose code
 * is stripped by the linker (strip_allow.txt). */
static void snap_to_grid(RankingSlot *record) {
    CourseObject *obj = record->model;
    s32 *grid_x = &record->ix;
    s32 ix, iy, iz;
    f32 *z_component;

    *grid_x = (s32)(10.0f + obj->pos.x / 100.0f) < 0 ? 0
            : (s32)(10.0f + obj->pos.x / 100.0f) > 19 ? 19
            : (s32)(10.0f + obj->pos.x / 100.0f);
    record->iy = (s32)(10.0f + obj->pos.y / 100.0f) < 0 ? 0
               : (s32)(10.0f + obj->pos.y / 100.0f) > 19 ? 19
               : (s32)(10.0f + obj->pos.y / 100.0f);
    record->iz = (s32)(20.0f + obj->pos.z / 100.0f) < 0 ? 0
               : (s32)(20.0f + obj->pos.z / 100.0f) > 39 ? 39
               : (s32)(20.0f + obj->pos.z / 100.0f);
    ix = record->ix;
    iy = record->iy;
    iz = record->iz;
    obj = record->model;
    obj->pos.x = (100.0f * ix) - 1000.0f;
    obj->pos.y = (100.0f * iy) - 1000.0f;
    z_component = &obj->pos.z;
    *z_component = 100.0f * (f32)iz - 2000.0f;
}

void ranking_c_noop_1586A8(void) {
}

void ranking_c_init(void) {
    RankingWork *manager;
    s32 record_index;
    RankingSlot *record;
    s32 x;
    s32 y;
    s32 z;

    manager = (RankingWork *)lbl_1_data_2A7E0.unk_3C;
    manager->count = 0;
    /* The 400-record effect pool follows the 20-by-20-by-40 occupancy grid. */
    record = manager->slots;
    for (record_index = 0; record_index < 400; record_index++, record++) {
        record->active = 0;
        {
            RankingVector v = {0.0f, 0.0f, 0.0f};
            record->velocity = v;
        }
        {
            RankingVector v = {0.0f, 0.0f, 0.0f};
            record->spin = v;
        }
    }
    /* Only the first 20 words of each 40-word grid row are reset by retail. */
    for (x = 0; x < 20; x++) {
        for (y = 0; y < 20; y++) {
            for (z = 0; z < 20; z++) {
                manager->grid[x][y][z] = 0;
            }
        }
    }
    fn_1_9A508();
}

void ranking_c_noop_158980(void) {
}

void ranking_c_update(void) {
    RankingWork *data;
    s32 count;
    s32 i;
    RankingSlot *slot;
    s32 j;
    RankingSlot *other;
    s32 collided;
    RankingCar *camera;
    s32 mode;
    f32 width_x, center_x, x;
    f32 width_y, center_y, y, upper_x, z;
    f32 wrap_width_y, wrap_center_y, wrap_y, wrap_upper_y;
    f32 wrap_width_z, wrap_center_z, wrap_z, wrap_upper_z;
    s32 inside_x, inside_y, inside_z;
    f64 damp;
    f32 spin_y, spin_z;

    data = (RankingWork *)lbl_1_data_2A7E0.unk_3C;
    fn_1_9AD54();
    count = fn_1_58C4();
    for (i = 0; i < count; i++) {
        fn_1_5948(i);
        mode = camera_get_mode();
        if (mode >= 0) {
            camera = fn_1_8627C(mode);
            if (camera != 0) {
                data->lap = camera->unk_118 + 1;
                break;
            }
        }
        fn_1_627C(i);
    }
    slot = data->slots;
    for (i = 0; i < data->count; i++, slot++) {
        if (data->lap == 2) {
            slot->spin.x = lbl_8006D188((s32)(65536.0f * (lbl_801A66A0 % 300) / 300.0f));
            slot->spin.y = lbl_8006D188((s32)(65536.0f * (lbl_801A66A0 % 600) / 600.0f));
            slot->spin.z = lbl_8006D188((s32)(65536.0f * (lbl_801A66A0 % 900) / 900.0f));
            spin_y = 768.0f;
            spin_z = 1280.0f;
            slot->model->rot_x += (s32)(256.0f * slot->spin.x);
            slot->model->rot_y += (s32)(spin_y * slot->spin.y);
            slot->model->rot_z += (s32)(spin_z * slot->spin.z);
        } else {
            damp = 0.01;
            slot->model->rot_x = (slot->model->rot_x + damp * -slot->model->rot_x);
            slot->model->rot_y = (slot->model->rot_y + damp * -slot->model->rot_y);
            slot->model->rot_z = (slot->model->rot_z + damp * -slot->model->rot_z);
        }
        slot->model->flags &= 0xFEFFFFFF;
        if (slot->active != 0 && (data->lap == 1 || data->lap >= 3)) {
            if (slot->cooldown != 0) {
                slot->cooldown--;
            }
            psvec_add(&slot->model->pos, &slot->velocity, &slot->model->pos);
            fn_1_681C(0, (u32 *)&lbl_801A66CC->scratchVec);
            width_x = 800.0f;
            x = slot->model->pos.x;
            center_x = lbl_801A66CC->scratchVec.x;
            upper_x = width_x + center_x;
            if (x > upper_x) inside_x = 0;
            else if (x < center_x - width_x) inside_x = 0;
            else inside_x = 1;
            if (inside_x) {
                width_y = 500.0f;
                y = slot->model->pos.y;
                if (y > width_y + (center_y = lbl_801A66CC->scratchVec.y)) inside_y = 0;
                else if (y < center_y - width_y) inside_y = 0;
                else inside_y = 1;
                if (inside_y) {
                    z = slot->model->pos.z;
                    if (z > upper_x) inside_z = 0;
                    else if (z < lbl_801A66CC->scratchVec.z - 800.0f) inside_z = 0;
                    else inside_z = 1;
                    /* All axes are inside the bounds; skip the wrapping block. */
                    if (inside_z) goto no_wrap;
                }
            }
            if (x > upper_x) slot->model->pos.x = center_x - 800.0f;
            else if (x < center_x - 800.0f) slot->model->pos.x = upper_x;
            wrap_width_y = 500.0f;
            wrap_y = slot->model->pos.y;
            wrap_center_y = lbl_801A66CC->scratchVec.y;
            wrap_upper_y = wrap_width_y + wrap_center_y;
            if (wrap_y > wrap_upper_y) slot->model->pos.y = wrap_center_y - wrap_width_y;
            else if (wrap_y < wrap_center_y - wrap_width_y) slot->model->pos.y = wrap_upper_y;
            wrap_width_z = 800.0f;
            wrap_z = slot->model->pos.z;
            wrap_center_z = lbl_801A66CC->scratchVec.z;
            wrap_upper_z = wrap_width_z + wrap_center_z;
            if (wrap_z > wrap_upper_z) slot->model->pos.z = wrap_center_z - wrap_width_z;
            else if (wrap_z < wrap_center_z - wrap_width_z) slot->model->pos.z = wrap_upper_z;
no_wrap:
            other = data->slots;
            collided = 0;
            for (j = 0; j < data->count; j++, other++) {
                if (i != j && slot->cooldown == 0) {
                    if (mathutil_vec_distance_sq((Vec3 *)&slot->model->pos, (Vec3 *)&other->model->pos) <= 40000.0f) {
                        lbl_801A66CC->scratchVec = slot->velocity;
                        slot->velocity = other->velocity;
                        other->velocity = lbl_801A66CC->scratchVec;
                        collided = 1;
                    }
                }
            }
            if (collided) {
                slot->active = 0;
                data->slots[data->next].active = 1;
                data->slots[data->next].cooldown = 60;
                data->next++;
            }
        }
        if ((s32)data->next >= data->count) data->next = 0;
    }
    {
        RankingColor color = {100, 100, 100, 0};
        fn_1_9A7A8(&color);
    }
}

void ranking_c_noop_15903C(void) {
}

void ranking_c_finish(void) {
    fn_1_9AD88();
}

void ranking_c_noop_159060(void) {
}

s32 ranking_c_return_zero(u32 arg0, void *arg1) {
    return 0;
}

static inline void clear_record_copy(RankingSlot *record) {
    RankingVector initial = {0.0f, 0.0f, 0.0f};
    record->copy = initial;
}

static inline void set_direction_x(RankingSlot *record, f32 magnitude) {
    RankingVector vec = {0.0f, 0.0f, 0.0f};
    vec.x = magnitude;
    record->velocity = vec;
}

static inline void set_direction_y(RankingSlot *record, f32 magnitude) {
    RankingVector vec = {0.0f, 0.0f, 0.0f};
    vec.y = magnitude;
    record->velocity = vec;
}

static inline void set_direction_z(RankingSlot *record, f32 magnitude) {
    RankingVector vec = {0.0f, 0.0f, 0.0f};
    vec.z = magnitude;
    record->velocity = vec;
}

s32 ranking_c_spawn_object(s32 arg0, CourseObject *arg1) {
    RankingWork *effects;
    RankingSlot *record;
    f32 magnitude;
    s32 axis;

    effects = (RankingWork *)lbl_1_data_2A7E0.unk_3C;
    switch (arg0) {
    case 0:
        if (arg1 == 0) break;
        arg1->matrix = 0;
        record = &effects->slots[effects->count];
        record->model = arg1;
        clear_record_copy(record);
        if (effects->count < 50) {
            record->active = 1;
            record->cooldown = 60;
        } else {
            record->active = 0;
        }
        magnitude = (10.0 * (0.8 + (rand15() / 32767.0f) * 0.2));
        axis = rand15() % 3;
        switch (axis) {
        case 0:
            set_direction_x(record, magnitude);
            break;
        case 1:
            set_direction_y(record, magnitude);
            break;
        case 2:
            set_direction_z(record, magnitude);
            break;
        }
        if (rand15() % 2) {
            record->velocity.x *= -1.0f;
            record->velocity.y *= -1.0f;
            record->velocity.z *= -1.0f;
        }
        snap_to_grid(record);
        effects->grid[record->ix][record->iy][record->iz] = 1;
        effects->count++;
        effects->next = 50;
        break;
    default:
        break;
    }
    return 1;
}
