/* Built with -fp_contract off (TU-wide build setting, MWCC's default; SMB1's game code from the same engine builds this way).
 * Retail fuses only the sums of squares of the math library's inline-asm kernels. */
#include "version.h"
#include "game/scene_models.h"
#include "rel/main_rel/frustum.h"
#include "rel/main_rel/camera_view.h"
#include "dol/gxutil.h"
#include "dol/mathutil.h"
#include "msl/string.h"
#include "rel/main_rel/heap.h"
#include "types.h"
#include "dolphin/gx/GXStruct.h"
#include "ppc_intrinsics.h"
#include "rel/main_rel/globals.h"
#include "psvec.h"
#include "dolphin/hw_regs.h"
#include "dolphin/os/OSFastCast.h"
#include "lc_mtx.h"
#include "mathutil.h"
#include "mathutil_vec_distance_sq.h"
#include "mathutil_mtxA_set_translate.h"
#include "game/main_rel/car_types.h"
extern void av_copy_memcpy_words(void *dst, void *src, s32 size);
extern u32 burner_clear_color;
extern void render_claim_clear_color(GXColor color);
extern void mathutil_mtxA_set_3x3_identity(void);
extern s32 mathutil_atan2(f32, f32);
extern void mathutil_mtxA_rotate_x(s16);
extern void mathutil_mtxA_rotate_y(s32);
extern s32 mathutil_strn_equal(const char *, const char *, s32);
extern s32 mathutil_str_equal(const char *, const char *);
extern u32 background_get_view_count_mask(void);
extern u8 result_mode;
extern u8 stage_is_file_load_disabled(void);
extern void av_load_free_texture_list(struct AvTextureList *list);
extern void av_load_free_model_archive(void *archive);
extern void objput_draw_model_with_func(void (*callback)(void), void *obj, void *callback_arg0, void *callback_arg1);
extern void *sels_get_machine_records(void);
extern void parts_calc_car_parameters(u8 body, u8 cockpit, u8 booster, void *out);

#include "game/scene_work.h"
extern u16 effect_rand15(void);
extern void car_get_pos(u32 index, void *out);
extern u32 coli_get_trigger_area_flags(void *pos, s32 mask);
extern int strtable_find(StringTable *table, const char *value);
extern f32 burner_flame_floats[16];
extern void mathutil_mtxA_from_scale_uniform(f32);
#include "font.h"
#include "rel/main_rel/perspective.h"
extern void sprite_draw_now(void *);

typedef struct BurnerObj {
    struct BurnerObj *prev;
    struct BurnerObj *next;
    s32 type;
    Vec3 pos;           /* 0x0C: local position */
    Vec3 dir;           /* 0x18: local direction */
    f32 size;
    Vec3 color;         /* 0x28: normal colour */
    Vec3 boostColor;    /* 0x34: boost colour */
    u32 state;          /* 0x40: 0 normal, 1 boost, 2 burst */
    s32 frame;
    void *owner;        /* 0x48 */
    Vec3 worldDir;
    Vec3 worldPos;
    Vec3 vel;
    s16 angle;
    f32 strength;          /* 0x74 */
    u8 trail[0x3F0];
    Vec3 curColor;      /* 0x468 */
    f32 mtx[3][4];      /* 0x474 */
    f32 brightness;
    s32 burstTimer;     /* 0x4A8 */
} BurnerObj;

typedef struct {
    BurnerObj *prev;
    BurnerObj *next;
    s8 used[120];
    BurnerObj objs[120];
} BurnerPool;

typedef struct BurnerType {
    void (*init)(BurnerObj *obj);
    void (*remove)(BurnerObj *obj, struct BurnerType *type);
    void (*update)(BurnerObj *obj, struct BurnerType *type);
    void (*queue)(BurnerObj *obj, struct BurnerType *type);
    void (*f10)(void);
} BurnerType;

void burner_flame_init();
void burner_flame_remove();
void burner_flame_update();
void burner_flame_queue();
void burner_flame_noop();
void *burner_alloc(void);
void burner_free(BurnerObj *obj);
void burner_link(BurnerObj *obj);
void burner_unlink(BurnerObj *obj);
void burner_create(BurnerObj *src);

BurnerType burner_types[2] = {
    {burner_flame_init, burner_flame_remove, burner_flame_update, burner_flame_queue, burner_flame_noop},
};

f32 burner_new_burner_brightness = 0.0f;
BurnerPool *burner_pool;
u32 burner_trail_index;
s32 burner_trail_is_filled;

void burner_init(void) {
    burner_pool = alloc_zeroed_from_heap(__OSCurrHeap, sizeof(BurnerPool), "burner.c", 378);
    burner_pool->next = NULL;
    burner_pool->prev = NULL;
    burner_trail_index = 0;
    burner_trail_is_filled = 0;
}

/* Dispatchs each queued burner callback, then advances the burner frame. */
void Burner(void) {
    BurnerObj *obj = burner_pool->next;

    while (obj != NULL) {
        BurnerObj *next = obj->next;

        burner_types[obj->type].update(obj, &burner_types[obj->type]);
        obj = next;
    }

    burner_trail_index += 1;
    if ((s32)burner_trail_index >= 4) {
        burner_trail_index = 0;
    }
}

void burner_exit(void) {
    BurnerObj *obj = burner_pool->next;

    while (obj != NULL) {
        BurnerObj *next = obj->next;

        burner_types[obj->type].remove(obj, &burner_types[obj->type]);
        obj = next;
    }

    alloc_free_to_heap(__OSCurrHeap, burner_pool, "burner.c", 0x1d0);
}

void BurnerDisp(void) {
    BurnerObj *obj = burner_pool->next;

    while (obj != NULL) {
        BurnerObj *next = obj->next;

        burner_types[obj->type].queue(obj, &burner_types[obj->type]);
        obj = next;
    }
}

/* One burner of a machine part, in the part's data file. */
typedef struct BurnerEmitter {
    s8 type;
    u8 pad_1[3];
    Vec3 pos;
    Vec3 dir;
    f32 strength;
    Vec3 color;
    Vec3 boostColor;
} BurnerEmitter;

typedef struct BurnerPartData {
    u8 pad_0[3];
    s8 emitter_count;
    u8 pad_4[0x3C];
    BurnerEmitter emitters[1];
} BurnerPartData;

void burner_create_car_burners(void *owner, BurnerPartData *part) {
    BurnerObj obj;
    s32 i;

    memset(&obj, 0, sizeof(obj));
    obj.owner = owner;
    for (i = 0; i < part->emitter_count; i++) {
        obj.type = part->emitters[i].type;
        obj.dir = part->emitters[i].dir;
        obj.pos = part->emitters[i].pos;
        obj.size = part->emitters[i].strength / 14.0f;
        obj.color.x = part->emitters[i].color.x;
        obj.color.y = part->emitters[i].color.y;
        obj.color.z = part->emitters[i].color.z;
        obj.boostColor.x = part->emitters[i].boostColor.x;
        obj.boostColor.y = part->emitters[i].boostColor.y;
        obj.boostColor.z = part->emitters[i].boostColor.z;
        obj.brightness = burner_new_burner_brightness;
        burner_create(&obj);
    }
}

void burner_free_car_burners(void *owner) {
    BurnerObj *obj = burner_pool->next;

    while (obj != NULL) {
        BurnerObj *next = obj->next;

        if (obj->owner == owner) {
            burner_types[obj->type].remove(obj, &burner_types[obj->type]);
            burner_unlink(obj);
            burner_free(obj);
        }

        obj = next;
    }
}

// Reset each linked burner's timing values and advance the shared update slot.
void burner_reset_all(void) {
    BurnerObj *obj = burner_pool->next;

    while (obj != NULL) {
        BurnerObj *next = obj->next;

        obj->strength = 0.0f;
        obj->brightness = 0.0f;
        obj = next;
    }

    burner_trail_index += 1;
    if ((s32)burner_trail_index >= 4) {
        burner_trail_index = 0;
    }
}

// Reset the burners of one owner while walking the global entry list.
void burner_reset_car(void *owner) {
    BurnerObj *obj = burner_pool->next;

    while (obj != NULL) {
        BurnerObj *next = obj->next;

        if (obj->owner == owner) {
            obj->strength = 0.0f;
            obj->burstTimer = 0;
        }
        obj = next;
    }
}

void burner_set_new_burner_brightness(f32 value) {
    burner_new_burner_brightness = value;
}

void burner_create(BurnerObj *src) {
    BurnerObj *obj = burner_alloc();

    av_copy_memcpy_words(obj, src, sizeof(BurnerObj));
    burner_link(obj);
    burner_types[obj->type].init(obj);
}

void *burner_alloc(void) {
    BurnerObj *obj;
    s8 *used = burner_pool->used;
    s32 n;

    for (n = 120; n != 0; n--, used++) {
        if (*used == 0) {
            break;
        }
    }
    if (n == 0) {
        return NULL;
    }
    *used = 1;
    obj = &burner_pool->objs[120 - n];
    obj->prev = NULL;
    obj->next = NULL;
    return obj;
}

void burner_free(BurnerObj *obj) {
    burner_pool->used[((uintptr_t)obj - (uintptr_t)burner_pool->objs) / sizeof(BurnerObj)] = 0;
}

void burner_link(BurnerObj *obj) {
    BurnerObj *next = burner_pool->next;

    obj->next = next;
    obj->prev = (BurnerObj *)burner_pool;
    if (next != NULL) {
        next->prev = obj;
    }
    burner_pool->next = obj;
}

void burner_unlink(BurnerObj *obj) {
    BurnerObj *next = obj->next;
    BurnerObj *prev = obj->prev;

    prev->next = next;
    if (next != NULL) {
        next->prev = prev;
    }
}

void burner_flame_init(BurnerObj *obj) {
    CarBody *owner = obj->owner;

    obj->state = 0;
    obj->curColor = obj->color;
    obj->frame = (u32)effect_rand15() & 1;
    mathutil_mtxA_from_translate(&owner->pos);
    mathutil_mtxA_mult_right(owner->body_mtx);
    mathutil_mtxA_tf_point(&obj->pos, &obj->worldPos);
}

// burner_flame_remove: empty in retail (single blr).
void burner_flame_remove(void) {
}

extern Car *car_get_data(s8 index);
extern void car_get_model_mtx(int index, void *mtx);
extern u16 effect_rand15(void);
#include "game/mode.h"
#include "mathutil_data.h"


#include "game/effect.h"

void burner_flame_update(BurnerObj *obj) {
    EffectObject entry;
    Vec3 newPos;
    Vec3 delta;
    Vec3 prevPos;
    Vec3 new_dir;
    Vec3 tgt;
    CarBody *p;
    f64 scale;
    f64 accel;
    f32 ratio;
    s32 cnt;
    s32 cur;
    s32 prev;
    u32 flags;
    s32 short_burst_flag;
    s32 long_burst_flag;
    s32 boost_flag;
    s32 i;
    Car *car;
    Car *booster_car;
    s16 id;
    f32 old;
    f32 v;

    p = (CarBody *)obj->owner;
    i = 0;
    flags = p->flags;
    short_burst_flag = flags & 0x80000;
    prevPos = obj->worldPos;
    boost_flag = flags & 0x20;
    long_burst_flag = flags & 0x100000;
    if (short_burst_flag != 0) {
        obj->burstTimer = 0x1e;
    }
    if (long_burst_flag != 0) {
        obj->burstTimer = 0x3c;
    }
    prev = obj->burstTimer;
    if (prev != 0) {
        i = 1;
        obj->burstTimer = prev - 1;
    }
    cnt = obj->burstTimer;
    cnt = cnt * cnt;
    obj->frame++;
    cur = obj->state;
    ratio = cnt / 900.0f;
    switch (cur) {
    case 0:
        if (boost_flag != 0) {
            obj->state = 1;
            obj->strength *= 2.0f;
            if (obj->strength > 10.0f) {
                obj->strength = 10.0f;
            }
        }
        if (long_burst_flag != 0) {
            obj->state = 2;
        }
        if (i == 0) {
            break;
        }
        if (obj->state == 2) {
            scale = 0.8 * ratio;
            old = obj->strength;
            v = (old * (1.0 + scale));
            obj->strength = v;
        } else {
            scale = 0.1 * ratio;
            old = obj->strength;
            v = (old * (1.0 + scale));
            obj->strength = v;
        }
        v = obj->strength;
        if (v > 10.0f) {
            obj->strength = 10.0f;
        }
        if ((short_burst_flag | long_burst_flag) == 0) {
            break;
        }
        if (p->index != camera_get_current_view_car()) {
            break;
        }
        if (camera_get_view_count() != 1) {
            break;
        }
        memset(&entry, 0, sizeof(entry));
        entry.type = 6;
        id = p->index;
        entry.car_index = id;
        car_get_model_mtx(id, av_system_mathutil_data->mtxA);
        mathutil_mtxA_tf_point(&obj->pos, &entry.pos);
        entry.per_type_vec_a = obj->pos;
        entry.color.x = 0.003921568859368563f * obj->color.x;
        entry.color.y = 0.003921568859368563f * obj->color.y;
        entry.color.z = 0.003921568859368563f * obj->color.z;
        effect_spawn(&entry);
        break;
    case 2:
        if (i == 0) {
            obj->state = 0;
        }
        break;
    case 1:
        if (boost_flag == 0) {
            obj->state = 0;
        }
        break;
    }
    mathutil_mtxA_from_mtx((u8 *)p->mtx);
    if (p->kind > 0x28) {
        car = car_get_data((s8)p->index);
        if (car != NULL) {
            if (car->parts != NULL) {
                mathutil_mtxA_translate(parts_get_booster_point(car->parts));
            }
        }
    }
    mathutil_mtxA_tf_point(&obj->pos, &newPos);
    delta.x = newPos.x - prevPos.x;
    delta.y = newPos.y - prevPos.y;
    delta.z = newPos.z - prevPos.z;
    mathutil_mtxA_tf_vec(&obj->dir, &new_dir);
    mathutil_vec_normalize_len(&new_dir);
{
    f32 goal_strength;
    goal_strength = p->engine_speed;
    if (mode_current != 0xe) {
        v = p->accel;
        accel = v < 0.0 ? 0.0 : (v > 1.0 ? 1.0 : v);
        goal_strength = (goal_strength * accel);
    }
    if (p->restart_timer != 0) {
        goal_strength *= 0.0f;
    }
    if (boost_flag != 0) {
        goal_strength *= 2.0f;
    }
    if (i != 0) {
        if (obj->state == 2) {
            scale = 0.8 * ratio;
            goal_strength = (goal_strength * (1.0 + scale));
        } else {
            scale = 0.1 * ratio;
            goal_strength = (goal_strength * (1.0 + scale));
        }
    }
    old = obj->strength;
    v = 0.15f * (goal_strength - old);
}
    obj->strength = old + v;
    v = obj->strength;
    if (v > 10.0f) {
        obj->strength = 10.0f;
    }
    obj->angle = (u16)effect_rand15() - 0x8000;
    if ((boost_flag != 0) || (i != 0)) {
        tgt = obj->boostColor;
    } else {
        tgt = obj->color;
    }
    old = obj->curColor.x;
    v = 0.1f * (tgt.x - old);
    obj->curColor.x = old + v;
    old = obj->curColor.y;
    v = 0.11f * (tgt.y - old);
    obj->curColor.y = old + v;
    old = obj->curColor.z;
    v = 0.12f * (tgt.z - old);
    obj->curColor.z = old + v;
    obj->worldPos = newPos;
    obj->vel = delta;
    obj->worldDir = new_dir;
    if (p->kind > 0x28) {
        booster_car = car_get_data((s8)p->index);
        if ((booster_car != NULL) && (booster_car->parts != NULL)) {
            mathutil_mtxA_from_mtx((u8 *)p->mtx);
            mathutil_mtxA_translate(parts_get_booster_point(booster_car->parts));
            mathutil_mtxA_to_mtx(obj->mtx);
        }
    } else {
        mathutil_mtx_copy((u8 *)p->mtx, obj->mtx);
    }
}

typedef struct {
    f32 x, y, z;
} BurnerQueueVec;

typedef struct {
    u8 pad0[0x4c];
    BurnerQueueVec dir;
    BurnerQueueVec pos;
    u8 pad64[0x10];
    f32 strength;
} BurnerQueueView;

typedef struct {
    u8 pad0[0x4];
    void (*callback)(void);
    BurnerQueueView *entry;
} BurnerQueueNode;

extern void *ord_tbl_get_entry_for_pos(BurnerQueueVec *pos);



extern u16 effect_rand15(void);

extern void * ord_tbl_alloc_node(u32 amount);
void burner_flame_draw_node();
extern void ord_tbl_insert_node(void **tblEntry, void **newNode);
extern u32 burner_clear_color;
extern void mathutil_mtxA_set_3x3_identity(void);
extern s32 mathutil_atan2(f32, f32);
extern void mathutil_mtxA_rotate_x(s16);
extern void mathutil_mtxA_rotate_y(s32);
extern s32 mathutil_strn_equal(const char *, const char *, s32);
extern s32 mathutil_str_equal(const char *, const char *);
extern u32 background_get_view_count_mask(void);
extern u8 result_mode;
extern u8 stage_is_file_load_disabled(void);
extern void av_load_free_texture_list(struct AvTextureList *list);
extern void av_load_free_model_archive(void *archive);
extern void objput_draw_model_with_func(void (*callback)(void), void *obj, void *callback_arg0, void *callback_arg1);
extern void * sels_get_machine_records(void);
extern void parts_calc_car_parameters(u8 body, u8 cockpit, u8 booster, void *out);

extern void car_get_pos(u32 index, void *out);
extern u32 coli_get_trigger_area_flags(void *pos, s32 mask);
extern int strtable_find(StringTable *table, const char *value);
extern f32 burner_flame_floats[16];
extern void mathutil_mtxA_from_scale_uniform(f32);

extern void sprite_draw_now(void *);






void burner_flame_queue(BurnerQueueView *b) {
    BurnerQueueVec p;
    void *data;
    BurnerQueueNode *event;
    f32 r;

    p = b->pos;
    r = 0.5f * (10.0f * (b->strength / 0.5f));
    p.x = p.x + b->dir.x * r;
    p.y = p.y + b->dir.y * r;
    p.z = p.z + b->dir.z * r;
    r += 1.7f;

    mathutil_mtxA_from_mtxB();
    if (test_sphere_in_frustum( (BurnerQueueVec *)(&p), r)) {
        mathutil_mtxA_from_mtxB();
        data = ord_tbl_get_entry_for_pos(&b->pos);
        event = (BurnerQueueNode *)ord_tbl_alloc_node(0xc);
        if (event != 0) {
            event->callback = burner_flame_draw_node;
            event->entry = b;
            ord_tbl_insert_node( (void **)(data), (void **)(event));
        }
    }
}

typedef Vec3 BurnerVec;


typedef struct {
    BurnerVec pos;
    f32 size;
    s16 rot;
    u16 flags;
    GXColor color;
} BurnerSprite;

typedef struct {
    u8 pad_0[0x4];
    s16 index;
    s16 kind;
    u8 pad_8[0x74];
    BurnerVec pos;     /* 0x7C */
    u8 pad_88[0x3ED];
    s8 camera_slot;              /* 0x475 */
} BurnerCarBody;

typedef struct {
    u8 pad_0[0x8];
    BurnerVec pos;
    u8 pad_14[0x10];
    void *tex;
} BurnerFlameModel;

typedef struct {
    u8 pad_0[0xC];
    u8 pos[0x18];
    f32 size;
    u8 pad_28[0x1C];
    s32 frame;
    BurnerCarBody *owner;
    BurnerVec worldDir;
    BurnerVec worldPos;
    u8 pad_64[0xC];
    s16 angle;
    f32 strength;
    BurnerVec trail[4][21];
    BurnerVec color;
    u8 mtx[0x30];
    f32 brightness;
    s32 burstTimer;
} BurnerDrawView;

typedef struct {
    u8 pad_0[0x8];
    BurnerDrawView *burner;
} BurnerDrawNode;


extern f32 burner_calc_near_camera_fade(BurnerCarBody *owner);
extern f32 mathutil_vec_cos_between(void *, void *);
extern u16 effect_rand15(void);
extern int camera_is_view_driving(u8);
extern void bg_draw_sprite_list(s32, BurnerSprite *);
extern void bg_draw_sprite(BurnerSprite *);
extern void camera_get_view_follow_mtx(u8, void *);
extern void mathutil_mtxA_set_3x3_identity(void);
extern void mathutil_mtxA_rigid_invert(void);


#define LC_MTX ((f32 *)LC_BASE)

static inline void burner_pull_to_camera(f32 z, f32 depth) {
    if (z < -(depth + 0.1f)) {
        mathutil_mtxA_to_mtx(av_system_mathutil_data->scratchMtx);
        mathutil_mtxA_from_identity();
        mathutil_mtxA_scale_uniform((depth + z) / z);
        mathutil_mtxA_mult_right(av_system_mathutil_data->scratchMtx);
    }
}

static inline void burner_limit_max(f32 *v, f32 hi) {
    if (*v > hi) {
        *v = hi;
    }
}

static inline f32 burner_clamp(f32 v, f32 lo, f32 hi) {
    return v < lo ? lo : (v > hi ? hi : v);
}

void burner_flame_draw_node(BurnerDrawNode *event) {
    BurnerDrawView *b = event->burner;
    s16 ang;
    BurnerFlameModel *em;
    BurnerCarBody *owner = b->owner;
    s32 i;
    BurnerVec pos;
    BurnerVec dir;
    BurnerVec fwd;
    BurnerVec color;
    f32 size;
    f32 bright;
    f32 strength;
    f32 sz;
    f32 t;
    f32 fade;
    f32 pers_tan;
    f32 z;
    BurnerFlameModel *emit;

    color = b->color;
    bright = burner_calc_near_camera_fade(owner);
    if (1.0f == bright) {
        if (b->brightness > 0.0f) {
            bright = b->brightness;
        }
    }
    size = b->size;
    if (b->strength > 1.0) {
        size *= 1.0f + (b->strength - 1.0f) / 40.0f;
    }
    if (b->burstTimer) {
        size *= 1.0f + (b->burstTimer * b->burstTimer) / 900.0f / 5.0f;
    }
    fade = 1.0f - 0.05f * (b->frame & 1);
    pers_tan = get_perspective_tan();
    dir = b->worldDir;
    mathutil_mtxA_from_mtxB();
    mathutil_mtxA_tf_vec(&dir, &fwd);
    gx_cache_set_num_chans(0);
    gx_cache_set_cull_mode(0);
    gx_cache_set_tex_coord_gen2(0, 1, 4, 60, 0, 125);
    gx_cache_set_tev_order(0, 0, 0, 255);
    gx_cache_set_tev_swap_mode(0, 0, 0);
    gx_cache_set_tev_kcolor_sel(0, 12);
    gx_cache_set_tev_kalpha_sel(0, 28);
    gx_cache_set_tev_direct(0);
    gx_cache_set_tev_color_in(0, 15, 14, 12, 15);
    gx_cache_set_tev_color_op(0, 0, 0, 0, 1, 0);
    gx_cache_set_tev_alpha_in(0, 7, 6, 4, 7);
    gx_cache_set_tev_alpha_op(0, 0, 0, 0, 1, 0);
    gx_cache_set_num_tev_stages(1);
    gx_cache_set_num_tex_gens(1);
#if VERSION != VERSION_JPN
    gx_cache_set_num_ind_stages(0);
    gx_cache_set_tev_direct(0);
#endif
    gx_cache_set_z_mode(1, 3, 0);
    gxutil_set_fog_enable(0);
    gx_cache_set_blend_mode(1, 4, 1, 0);
    if (camera_is_view_driving(camera_get_current_view())) {
        if (owner->index == camera_get_current_view_car()) {
            gx_cache_set_z_mode(1, 7, 0);
        }
    }

    emit = (BurnerFlameModel *)effect_models->entries[EFFECT_MODEL_17].model;
    if (b->strength > 1.0f) {
        mathutil_mtxA_from_mtxB();
        mathutil_mtxA_mult_right(b->mtx);
        mathutil_mtxA_translate(b->pos);
        sz = size * ((0.8f + 1.6000001f / b->strength) * fade);
        if (owner->kind == 4) {
            sz *= 0.6f;
        }
        if (test_sphere_in_frustum(&emit->pos, sz)) {
            BurnerSprite p;
            BurnerVec c;
            gx_cache_load_tex_obj(emit->tex, 0);
            p.flags = 0;
            p.pos = emit->pos;
            p.size = 0.70710677f * sz;
            p.rot = b->angle;
            t = b->strength - 1.0f;
            burner_limit_max(&t, 1.0f);
            c.x = bright * (color.x * t);
            c.y = bright * (color.y * t);
            c.z = bright * (color.z * t);
            p.color.r = __OSf32tou8(c.x);
            p.color.g = __OSf32tou8(c.y);
            p.color.b = __OSf32tou8(c.z);
            p.color.a = 255;
            bg_draw_sprite(&p);
        }
    }

    if ((1.0f + fwd.z) * b->strength > 0.0f) {
        emit = (BurnerFlameModel *)effect_models->entries[EFFECT_MODEL_14].model;
        mathutil_mtxA_from_mtxB_translate(&b->worldPos);
        mathutil_mtxA_set_3x3_identity();
        sz = (1.7f * fade) * size;
        if (owner->kind == 4) {
            sz *= 0.6f;
        }
        if (test_sphere_in_frustum(&emit->pos, sz)) {
            BurnerSprite p;
            BurnerVec c;
            z = LC_MTX[11];
            psvec_set(&pos, z, LC_MTX[7], LC_MTX[3]);
            burner_pull_to_camera(z, 1.7f);
            gx_cache_load_tex_obj(emit->tex, 0);
            p.flags = 0;
            p.pos = emit->pos;
            p.size = 0.70710677f * sz;
            p.rot = 0;
            t = b->strength;
            burner_limit_max(&t, 1.0f);
            t = t * (0.5f * (1.0f + fwd.z));
            c.x = bright * (color.x * t);
            c.y = bright * (color.y * t);
            c.z = bright * (color.z * t);
            p.color.r = __OSf32tou8(c.x);
            p.color.g = __OSf32tou8(c.y);
            p.color.b = __OSf32tou8(c.z);
            p.color.a = 255;
            bg_draw_sprite(&p);
        }
    }

    if (fwd.z > 0.0f) {
        strength = b->strength;
        if (strength > 1.2f) {
            f32 ex = strength - 1.2f;
            emit = (BurnerFlameModel *)effect_models->entries[EFFECT_MODEL_23].model;
            mathutil_mtxA_from_mtxB_translate(&b->worldPos);
        mathutil_mtxA_set_3x3_identity();
            sz = 0.24f + 0.64f * fwd.z;
            psvec_set(&pos, LC_MTX[11], LC_MTX[7], LC_MTX[3]);
            if (pos.z < 0.0f) {
                sz = pers_tan * (sz * (-0.2f * pos.z));
                if (test_sphere_in_frustum(&emit->pos, sz)) {
                    BurnerSprite p;
                    BurnerVec c;
                    z = pos.z;
                    burner_pull_to_camera(z, 2.0f);
                    gx_cache_load_tex_obj(emit->tex, 0);
                    p.flags = 0;
                    p.pos = emit->pos;
                    p.size = 0.70710677f * sz;
                    t = (2.0f * ex) / (-0.2f * pos.z);
                    burner_limit_max(&t, 0.5f);
                    t = t * fwd.z;
                    t = t * (0.5f + 0.5f * (b->frame & 1));
                    c.x = bright * (color.x * t);
                    c.y = bright * (color.y * t);
                    c.z = bright * (color.z * t);
                    p.color.r = __OSf32tou8(c.x);
                    p.color.g = __OSf32tou8(c.y);
                    p.color.b = __OSf32tou8(c.z);
                    p.color.a = 255;
                    mathutil_mtxA_scale_xyz(1.0f, 0.6f, 1.0f);
                    psvec_set(&pos, LC_MTX[11], LC_MTX[7], LC_MTX[3]);
                    p.rot = (32768.0f * pos.x + 24576.0f * pos.y) / pos.z;
                    bg_draw_sprite(&p);
                    p.rot = (s16)((53248.0f * pos.x + 40960.0f * pos.y) / pos.z) + 0x6000;
                    p.size *= 0.75f;
                    bg_draw_sprite(&p);
                }
            }
        }
    }

    {
        BurnerSprite buf[21];
        f32 fa;
        f32 edge;
        f32 g;

        memset(buf, 0, 0x1e1);
        mathutil_mtxA_from_mtxB();
        mathutil_mtxA_tf_point(&b->worldPos, &pos);
        edge = (1.0 - PPC_FABS(mathutil_vec_cos_between(&pos, &fwd)));
        fa = 0.11313709f * (10.0f + 80.0f * edge);
        fa = -(fa * size / (pos.z * pers_tan));
        if (fa > 0.05f) {
            GXColor col;
            BurnerVec c;
            s32 n;
            BurnerSprite *pp;
            f32 rem;
            f32 cy;
            f32 cz;
            f32 sz;

            if (fa > 0.15f) {
                g = 1.0f;
            } else {
                g = 9.999999f * (fa - 0.05f);
            }
            rem = b->strength;
            cy = color.y;
            cz = color.z;
            sz = 0.11313709f * (1.0f + 0.9f * rem);
            sz *= size;
            em = (BurnerFlameModel *)effect_models->entries[EFFECT_MODEL_45].model;
            c.x = bright * (color.x * g);
            c.y = bright * (cy * g);
            c.z = bright * (cz * g);
            col.r = __OSf32tou8(c.x);
            col.g = __OSf32tou8(c.y);
            col.b = __OSf32tou8(c.z);
            col.a = 255;
            ang = b->angle;
            pp = buf;
            n = 0;
            pos = b->worldPos;
            camera_get_view_follow_mtx(camera_get_current_view(), av_system_mathutil_data->mtxA);
            mathutil_mtxA_set_translate(&b->worldPos);
            mathutil_mtxA_rigid_invert();
            while (rem > 0.0f) {
                mathutil_mtxA_tf_point(&pos, &b->trail[burner_trail_index][n]);
                pp->pos = pos;
                pp->pos.x += 0.2f * ((u16)effect_rand15() / 32767.0f - 0.5f);
                pp->pos.y += 0.2f * ((u16)effect_rand15() / 32767.0f - 0.5f);
                pp->pos.z += 0.2f * ((u16)effect_rand15() / 32767.0f - 0.5f);
                pp->size = 0.70710677f * sz;
                pp->rot = ang;
                if (rem < 4.0f) {
                                        c.x = bright * (g * (color.x * (rem / 4.0f)));
                    c.y = bright * (g * (cy * (rem / 4.0f)));
                    c.z = bright * (g * (cz * (rem / 4.0f)));
                    pp->color.r = __OSf32tou8(c.x);
                    pp->color.g = __OSf32tou8(c.y);
                    pp->color.b = __OSf32tou8(c.z);
                    pp->color.a = 255;
                } else {
                    pp->color = col;
                }
                rem -= 0.5f;
                pp++;
                pos.x += 0.4f * (dir.x * sz);
                pos.y += 0.4f * (dir.y * sz);
                pos.z += 0.4f * (dir.z * sz);
                n++;
                ang += 0x2345;
                sz *= 0.95f;
            }
            gx_cache_load_tex_obj(em->tex, 0);
            mathutil_mtxA_from_mtxB();
            if (n > 0) {
                bg_draw_sprite_list(n, buf);
            }
        }
    }

    if (camera_get_view_count() < 2) {
        if (owner->index == camera_get_current_view_car()) {
            if (camera_is_view_driving(camera_get_current_view())) {
                if (burner_trail_is_filled == 0 && (s32)burner_trail_index >= 3) {
                    burner_trail_is_filled = 1;
                }
                if (burner_trail_is_filled != 0) {
                    f32 g;
                    f32 rem;
                    f32 cy = color.y;
                    f32 cz = color.z;

                    for (i = 0; i < 4; i++) {
                        BurnerSprite sprites[21];
                        GXColor col;
                        BurnerVec c;
                        s32 n;
                        BurnerSprite *pp;
                        s32 j;
                        s32 recency;
                        f32 sz;

                        memset(sprites, 0, 0x1e1);
                        mathutil_mtxA_from_mtxB();
                        mathutil_mtxA_tf_point(&b->worldPos, &pos);
                        rem = b->strength;
                        g = 1.0f;
                        em = (BurnerFlameModel *)effect_models->entries[EFFECT_MODEL_45].model;
                        sz = 0.11313709f * (1.0f + 0.9f * rem);
            sz *= size;
                        if (i < (s32)burner_trail_index) {
                            recency = i + 4;
                            recency -= burner_trail_index;
                        } else {
                            recency = i - burner_trail_index;
                        }
                        g = g * (0.25f * recency);
                        c.x = bright * (color.x * g);
                        c.y = bright * (cy * g);
                        c.z = bright * (cz * g);
                        col.r = __OSf32tou8(c.x);
                        col.g = __OSf32tou8(c.y);
                        col.b = __OSf32tou8(c.z);
                        col.a = 255;
                        ang = b->angle;
                        pp = sprites;
                        n = 0;
                        pos = b->worldPos;
                        camera_get_view_follow_mtx(camera_get_current_view(), av_system_mathutil_data->mtxA);
                        mathutil_mtxA_set_translate(&b->worldPos);
                        for (j = 0; rem > 0.0f; rem -= 0.5f, j++) {
                            BurnerVec *newest = &b->trail[burner_trail_index][j];
                            BurnerVec *older = &b->trail[i][j];
                            f32 dist_sq = mathutil_vec_distance_sq(older, newest);
                            if (dist_sq < 0.05) {
                                continue;
                            }
                            {
                                mathutil_mtxA_tf_point(older, pp);
                                pp->pos.x += 0.15f * ((u16)effect_rand15() / 32767.0f - 0.5f);
                                pp->pos.y += 0.15f * ((u16)effect_rand15() / 32767.0f - 0.5f);
                                pp->pos.z += 0.15f * ((u16)effect_rand15() / 32767.0f - 0.5f);
                                pp->size = 0.70710677f * sz * burner_clamp(2.0f * dist_sq, 0.1f, 1.0f);
                                pp->rot = ang;
                                if (rem < 4.0f) {
                                                                        c.x = bright * (g * (color.x * (rem / 4.0f)));
                                    c.y = bright * (g * (cy * (rem / 4.0f)));
                                    c.z = bright * (g * (cz * (rem / 4.0f)));
                                    pp->color.r = __OSf32tou8(c.x);
                                    pp->color.g = __OSf32tou8(c.y);
                                    pp->color.b = __OSf32tou8(c.z);
                                    pp->color.a = 255;
                                } else {
                                    pp->color = col;
                                }
                                ang += 0x2345;
                                n++;
                                pos.x += 0.4f * (dir.x * sz);
                                pos.y += 0.4f * (dir.y * sz);
                                pos.z += 0.4f * (dir.z * sz);
                                pp++;
                                sz *= 0.95f;
                            }
                        }
                        gx_cache_load_tex_obj(em->tex, 0);
                        mathutil_mtxA_from_mtxB();
                        if (n > 0) {
                            bg_draw_sprite_list(n, sprites);
                        }
                    }
                }
            }
        }
    }
}

// burner_flame_noop: empty in retail (single blr).
void burner_flame_noop(void) {
}

extern int camera_is_view_driving(u8);

static inline f32 clampz(f32 t)
{
    if (t > 0.0f) {
        return t;
    }
    return 0.0f;
}

/* 0 when the car is close to the current camera, rising to 1 at a squared distance of 50 */
f32 burner_calc_near_camera_fade(BurnerCarBody *owner)
{
    Vec3 camera;
    f32 r = 1.0f;
    f32 d;

    if (camera_is_view_driving(owner->camera_slot)) {
        if (owner->camera_slot == camera_get_current_view()) {
            camera_get_view_pos(owner->camera_slot, &camera);
            d = mathutil_vec_distance_sq(&camera, &owner->pos);
            if (clampz(d - 15.0f) / 35.0f < 0.0f) {
                r = 0.0f;
            } else if (clampz(d - 15.0f) / 35.0f > 1.0f) {
                r = 1.0f;
            } else {
                r = clampz(d - 15.0f) / 35.0f;
            }
        }
    }
    return r;
}

#if VERSION != VERSION_JPN
/* Unknown retail object: 12 zero bytes after the "burner.c" literal in GFZE01/GFZP01 .data; GFZJ01 has none. */
extern u8 burner_pad_1[12];

u8 burner_pad_1[12] __attribute__((aligned(4))) = {
    0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U
};
#endif
