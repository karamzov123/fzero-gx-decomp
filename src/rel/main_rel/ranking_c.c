#include "types.h"
#include "psvec.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/ranking.h"

/* ranking_c.c: background floating-object grid update (main.rel, one translation unit) */

typedef struct {
    f32 x, y, z;
} RankingVector;

typedef struct {
    u32 flags;
    u8 pad_4[8];
    RankingVector position;
    s16 angle_x, angle_y, angle_z;
    u8 pad_1E[0x1E];
    u32 unk_3C;
} RankingModel;

typedef struct {
    s32 active;
    s32 cooldown;
    RankingVector velocity;
    RankingVector spin;
    RankingVector copy;
    s32 ix;
    s32 iy;
    s32 iz;
    RankingModel *model;
} RankingSlot;

typedef struct {
    u8 pad_0[0x118];
    u32 unk_118;
} RankingCar;

typedef struct {
    u8 pad_0[0xD4];
    RankingVector vector;
} RankingScratch;

typedef struct {
    u8 r, g, b, a;
} RankingColor;

extern void fn_1_9A508(void);
extern void fn_1_9A7A8(void *);
extern void fn_1_9AD54(void);
extern void fn_1_9AD88(void);
extern f32 lbl_8006D188(u32);
extern s16 camera_get_mode(void);
extern s32 fn_1_58C4(void);
extern u32 fn_1_5948(u32);
extern u32 fn_1_627C(u32);
extern void *fn_1_8627C(s32);
extern void fn_1_681C(u32, u32 *);
extern u32 lbl_801A63C0;
extern u32 lbl_801A66A0;
extern RankingScratch *lbl_801A66CC;

static inline s32 random15(void) {
    lbl_801A63C0 = lbl_801A63C0 * 0x676A4B6B + 0x33CB;
    return (lbl_801A63C0 >> 16) & 0x7FFF;
}

/* Auto-inlined into fn_1_15906C; -inline auto also emits an out-of-line copy
 * whose literals land at the head of .rodata (0xD958..0xD977) and whose code
 * is stripped by the linker (strip_allow.txt). */
static void snap_to_grid(RankingSlot *record) {
    RankingModel *obj = record->model;
    s32 *grid_x = &record->ix;
    s32 ix, iy, iz;
    f32 *z_component;

    *grid_x = (s32)(10.0f + obj->position.x / 100.0f) < 0 ? 0
            : (s32)(10.0f + obj->position.x / 100.0f) > 19 ? 19
            : (s32)(10.0f + obj->position.x / 100.0f);
    record->iy = (s32)(10.0f + obj->position.y / 100.0f) < 0 ? 0
               : (s32)(10.0f + obj->position.y / 100.0f) > 19 ? 19
               : (s32)(10.0f + obj->position.y / 100.0f);
    record->iz = (s32)(20.0f + obj->position.z / 100.0f) < 0 ? 0
               : (s32)(20.0f + obj->position.z / 100.0f) > 39 ? 39
               : (s32)(20.0f + obj->position.z / 100.0f);
    ix = record->ix;
    iy = record->iy;
    iz = record->iz;
    obj = record->model;
    obj->position.x = (100.0f * ix) - 1000.0f;
    obj->position.y = (100.0f * iy) - 1000.0f;
    z_component = &obj->position.z;
    *z_component = (f32)(100.0f * (f32)iz) - 2000.0f;
}

void fn_1_1586A8(void) {
}

void fn_1_1586AC(void) {
    Obj_1_data_2A7E0_At3C *manager;
    s32 record_index;
    RankingSlot *record;
    s32 x;
    s32 y;
    s32 z;

    manager = lbl_1_data_2A7E0.unk_3C;
    manager->unk_0 = 0;
    /* The 400-record effect pool follows the 20-by-20-by-40 occupancy grid. */
    record = (RankingSlot *)((u8 *)manager + 0xFA0C);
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
                *(u32 *)((u8 *)manager + x * 3200 + y * 160 + z * 4 + 12) = 0;
            }
        }
    }
    fn_1_9A508();
}

void fn_1_158980(void) {
}

void fn_1_158984(void) {
    Obj_1_data_2A7E0_At3C *data;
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

    data = lbl_1_data_2A7E0.unk_3C;
    fn_1_9AD54();
    count = fn_1_58C4();
    for (i = 0; i < count; i++) {
        fn_1_5948(i);
        mode = camera_get_mode();
        if (mode >= 0) {
            camera = fn_1_8627C(mode);
            if (camera != 0) {
                data->unk_4 = camera->unk_118 + 1;
                break;
            }
        }
        fn_1_627C(i);
    }
    slot = (RankingSlot *)((u8 *)data + 0xFA0C);
    for (i = 0; i < (s32)data->unk_0; i++, slot++) {
        if ((s32)data->unk_4 == 2) {
            slot->spin.x = lbl_8006D188((s32)(65536.0f * (lbl_801A66A0 % 300) / 300.0f));
            slot->spin.y = lbl_8006D188((s32)(65536.0f * (lbl_801A66A0 % 600) / 600.0f));
            slot->spin.z = lbl_8006D188((s32)(65536.0f * (lbl_801A66A0 % 900) / 900.0f));
            spin_y = 768.0f;
            spin_z = 1280.0f;
            slot->model->angle_x += (s32)(256.0f * slot->spin.x);
            slot->model->angle_y += (s32)(spin_y * slot->spin.y);
            slot->model->angle_z += (s32)(spin_z * slot->spin.z);
        } else {
            damp = 0.01;
            slot->model->angle_x = (slot->model->angle_x + (f64)(damp * -slot->model->angle_x));
            slot->model->angle_y = (slot->model->angle_y + (f64)(damp * -slot->model->angle_y));
            slot->model->angle_z = (slot->model->angle_z + (f64)(damp * -slot->model->angle_z));
        }
        slot->model->flags &= 0xFEFFFFFF;
        if (slot->active != 0 && ((s32)data->unk_4 == 1 || (s32)data->unk_4 >= 3)) {
            if (slot->cooldown != 0) {
                slot->cooldown--;
            }
            psvec_add(&slot->model->position, &slot->velocity, &slot->model->position);
            fn_1_681C(0, (u32 *)&lbl_801A66CC->vector);
            width_x = 800.0f;
            x = slot->model->position.x;
            center_x = lbl_801A66CC->vector.x;
            upper_x = width_x + center_x;
            if (x > upper_x) inside_x = 0;
            else if (x < center_x - width_x) inside_x = 0;
            else inside_x = 1;
            if (inside_x) {
                width_y = 500.0f;
                y = slot->model->position.y;
                if (y > width_y + (center_y = lbl_801A66CC->vector.y)) inside_y = 0;
                else if (y < center_y - width_y) inside_y = 0;
                else inside_y = 1;
                if (inside_y) {
                    z = slot->model->position.z;
                    if (z > upper_x) inside_z = 0;
                    else if (z < lbl_801A66CC->vector.z - 800.0f) inside_z = 0;
                    else inside_z = 1;
                    /* All axes are inside the bounds; skip the wrapping block. */
                    if (inside_z) goto no_wrap;
                }
            }
            if (x > upper_x) slot->model->position.x = center_x - 800.0f;
            else if (x < center_x - 800.0f) slot->model->position.x = upper_x;
            wrap_width_y = 500.0f;
            wrap_y = slot->model->position.y;
            wrap_center_y = lbl_801A66CC->vector.y;
            wrap_upper_y = wrap_width_y + wrap_center_y;
            if (wrap_y > wrap_upper_y) slot->model->position.y = wrap_center_y - wrap_width_y;
            else if (wrap_y < wrap_center_y - wrap_width_y) slot->model->position.y = wrap_upper_y;
            wrap_width_z = 800.0f;
            wrap_z = slot->model->position.z;
            wrap_center_z = lbl_801A66CC->vector.z;
            wrap_upper_z = wrap_width_z + wrap_center_z;
            if (wrap_z > wrap_upper_z) slot->model->position.z = wrap_center_z - wrap_width_z;
            else if (wrap_z < wrap_center_z - wrap_width_z) slot->model->position.z = wrap_upper_z;
no_wrap:
            other = (RankingSlot *)(&data->unk_2724 + 0x34BA);
            collided = 0;
            for (j = 0; j < (s32)data->unk_0; j++, other++) {
                if (i != j && slot->cooldown == 0) {
                    RankingModel *model;
                    RankingModel *other_model;
                    f32 dz, dy, dx;
                    other_model = other->model;
                    model = slot->model;
                    dx = model->position.x;
                    dx -= other_model->position.x;
                    dy = model->position.y;
                    dy -= other_model->position.y;
                    dz = model->position.z;
                    dz -= other_model->position.z;
                    dx *= dx;
                    dx += dy * dy;
                    dx += dz * dz;
                    if (dx <= 40000.0f) {
                        lbl_801A66CC->vector = slot->velocity;
                        slot->velocity = other->velocity;
                        other->velocity = lbl_801A66CC->vector;
                        collided = 1;
                    }
                }
            }
            if (collided) {
                slot->active = 0;
                *(s32 *)((u8 *)data + data->unk_8 * 0x3C + 0xFA0C) = 1;
                *(s32 *)((u8 *)data + data->unk_8 * 0x3C + 0xFA10) = 60;
                data->unk_8++;
            }
        }
        if ((s32)data->unk_8 >= (s32)data->unk_0) data->unk_8 = 0;
    }
    {
        RankingColor color = {100, 100, 100, 0};
        fn_1_9A7A8(&color);
    }
}

void fn_1_15903C(void) {
}

void fn_1_159040(void) {
    fn_1_9AD88();
}

void fn_1_159060(void) {
}

int fn_1_159064(void) {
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

#pragma fp_contract off
s8 fn_1_15906C(u32 arg0, RankingModel *arg1, f32 arg2) {
    Obj_1_data_2A7E0_At3C *effects;
    RankingSlot *record;
    f32 magnitude;
    s32 axis;

    effects = lbl_1_data_2A7E0.unk_3C;
    switch (arg0) {
    case 0:
        if (arg1 == 0) break;
        arg1->unk_3C = 0;
        record = (RankingSlot *)((u8 *)effects + effects->unk_0 * 60 + 0xFA0C);
        record->model = arg1;
        clear_record_copy(record);
        if ((s32)effects->unk_0 < 50) {
            record->active = 1;
            record->cooldown = 60;
        } else {
            record->active = 0;
        }
        magnitude = (10.0 * (0.8 + (random15() / 32767.0f) * 0.2));
        axis = random15() % 3;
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
        if (random15() % 2) {
            record->velocity.x *= -1.0f;
            record->velocity.y *= -1.0f;
            record->velocity.z *= -1.0f;
        }
        snap_to_grid(record);
        /* The grid begins after the three-word effect-manager header. */
        {
            struct RankingGridRow { u32 cell[20][40]; };
            ((struct RankingGridRow *)((u8 *)effects + 12))[record->ix]
                .cell[record->iy][record->iz] = 1;
        }
        effects->unk_0++;
        effects->unk_8 = 50;
        break;
    default:
        break;
    }
    return 1;
}
#pragma fp_contract reset
