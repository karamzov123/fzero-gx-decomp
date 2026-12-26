/* Exhaust flames of the machines. */
#include "dolphin/gx/GXEnum.h"
#include "game/main_rel/car_flags.h"
#include "game/inline_math.h"
#include "game/skeleton.h"
#include "rel/main_rel/camera_api.h"
#include "dol/render.h"
#include "rel/main_rel/sel_static_api.h"
#include "rel/main_rel/sel_static_disp_d_api.h"
#include "rel/main_rel/game_b_api.h"
#include "rel/main_rel/background_d_api.h"
#include "game/main_rel/live_camera_types.h"
#include "rel/main_rel/coli_api.h"
#include "minmax.h"
#include "rel/main_rel/ord_tbl_api.h"
#include "game/main_rel/sprites.h"
#include "dol/av_model.h"
#include "game/vec3.h"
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
#include "game/main_rel/car_types.h"
#include "rel/main_rel/sprite_api.h"
extern void av_copy_memcpy_words(void *dst, void *src, s32 size);
extern u32 burner_clear_color;
extern u8 result_mode;
extern void av_load_free_texture_list(struct AvTextureList *list);
extern void av_load_free_model_archive(void *archive);
extern void objput_draw_model_with_func(void (*callback)(void), void *obj, void *callback_arg0, void *callback_arg1);

/* state of a burner flame */
enum {
    BURNER_NORMAL = 0,
    BURNER_BOOST = 1, /* while the machine boosts */
    BURNER_BURST = 2, /* one long burst */
};

#include "game/scene_work.h"
extern f32 burner_flame_floats[16];
#include "font.h"
#include "rel/main_rel/perspective.h"
#include "rel/main_rel/background_api.h"
#include "rel/main_rel/screen_effect_api.h"
#include "rel/main_rel/car_api.h"
#include "rel/main_rel/effect_api.h"
#include "game/car_id.h"

#include "game/main_rel/burner_types.h"
#include "game/mode.h"
#include "mathutil_data.h"
#include "game/effect.h"

void burner_flame_init();
void burner_flame_remove();
void burner_flame_update();
void burner_flame_queue(BurnerObj *burner, BurnerType *type);
void burner_flame_noop();
BurnerObj *burner_alloc(void);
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
void Burner(void *context) {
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

void BurnerDisp(void *context) {
    BurnerObj *obj = burner_pool->next;

    while (obj != NULL) {
        BurnerObj *next = obj->next;

        burner_types[obj->type].queue(obj, &burner_types[obj->type]);
        obj = next;
    }
}

void burner_create_car_burners(CarBody *car, CarFmi *fmi) {
    BurnerObj burner;
    s32 i;

    memset(&burner, 0, sizeof(burner));
    burner.owner = car;
    for (i = 0; i < fmi->burner_count; i++) {
        burner.type = fmi->burners[i].type;
        burner.dir = fmi->burners[i].dir;
        burner.pos = fmi->burners[i].pos;
        burner.size = fmi->burners[i].strength / 14.0f;
        burner.color.x = fmi->burners[i].color.x;
        burner.color.y = fmi->burners[i].color.y;
        burner.color.z = fmi->burners[i].color.z;
        burner.boostColor.x = fmi->burners[i].boost_color.x;
        burner.boostColor.y = fmi->burners[i].boost_color.y;
        burner.boostColor.z = fmi->burners[i].boost_color.z;
        burner.brightness = burner_new_burner_brightness;
        burner_create(&burner);
    }
}

void burner_free_car_burners(CarBody *owner) {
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
void burner_reset_car(CarBody *owner) {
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

BurnerObj *burner_alloc(void) {
    BurnerObj *burner;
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
    burner = &burner_pool->objs[120 - n];
    burner->prev = NULL;
    burner->next = NULL;
    return burner;
}

void burner_free(BurnerObj *burner) {
    burner_pool->used[((uintptr_t)burner - (uintptr_t)burner_pool->objs) / sizeof(BurnerObj)] = 0;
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

void burner_flame_init(BurnerObj *burner) {
    CarBody *owner = burner->owner;

    burner->state = BURNER_NORMAL;
    burner->curColor = burner->color;
    burner->frame = effect_rand15() & 1;
    mathutil_mtxA_from_translate(&owner->pos);
    mathutil_mtxA_mult_right(owner->body_mtx);
    mathutil_mtxA_tf_point(&burner->pos, &burner->worldPos);
}

void burner_flame_remove(void) {
}

/* Steps a booster flame: the length and brightness of normal driving, a burst or a boost, and the sparks it
 * throws. */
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
    s16 car_index;
    f32 old;
    f32 strength;

    p = obj->owner;
    i = 0;
    flags = p->flags;
    short_burst_flag = flags & BODY_ENGINE_KICK;
    prevPos = obj->worldPos;
    boost_flag = flags & BODY_BOOSTING;
    long_burst_flag = flags & BODY_LAUNCHED;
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
    cnt *= cnt;
    obj->frame++;
    cur = obj->state;
    ratio = cnt / 900.0f;
    switch (cur) {
    case BURNER_NORMAL:
        if (boost_flag != 0) {
            obj->state = BURNER_BOOST;
            obj->strength *= 2.0f;
            if (obj->strength > 10.0f) {
                obj->strength = 10.0f;
            }
        }
        if (long_burst_flag != 0) {
            obj->state = BURNER_BURST;
        }
        if (i == 0) {
            break;
        }
        if (obj->state == BURNER_BURST) {
            scale = 0.8 * ratio;
            old = obj->strength;
            strength = old * (1.0 + scale);
            obj->strength = strength;
        } else {
            scale = 0.1 * ratio;
            old = obj->strength;
            strength = old * (1.0 + scale);
            obj->strength = strength;
        }
        strength = obj->strength;
        if (strength > 10.0f) {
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
        entry.type = ET_ROCKET_START_E3SCN;
        car_index = p->index;
        entry.car_index = car_index;
        car_get_model_mtx(car_index, av_system_mathutil_data->mtxA);
        mathutil_mtxA_tf_point(&obj->pos, &entry.pos);
        entry.per_type_vec_a = obj->pos;
        entry.color.x = 0.003921569f * obj->color.x;
        entry.color.y = 0.003921569f * obj->color.y;
        entry.color.z = 0.003921569f * obj->color.z;
        effect_spawn(&entry);
        break;
    case BURNER_BURST:
        if (i == 0) {
            obj->state = BURNER_NORMAL;
        }
        break;
    case BURNER_BOOST:
        if (boost_flag == 0) {
            obj->state = BURNER_NORMAL;
        }
        break;
    }
    mathutil_mtxA_from_mtx(p->mtx);
    if (p->kind > CAR_RAINP) {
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
    if (mode_current != MD_WINNING) {
        strength = p->accel;
        accel = CLAMP_LOW_FIRST(strength, 0.0, 1.0);
        goal_strength = goal_strength * accel;
    }
    if (p->restart_timer != 0) {
        goal_strength *= 0.0f;
    }
    if (boost_flag != 0) {
        goal_strength *= 2.0f;
    }
    if (i != 0) {
        if (obj->state == BURNER_BURST) {
            scale = 0.8 * ratio;
            goal_strength = goal_strength * (1.0 + scale);
        } else {
            scale = 0.1 * ratio;
            goal_strength = goal_strength * (1.0 + scale);
        }
    }
    old = obj->strength;
    strength = 0.15f * (goal_strength - old);
}
    obj->strength = old + strength;
    strength = obj->strength;
    if (strength > 10.0f) {
        obj->strength = 10.0f;
    }
    obj->angle = (u16)effect_rand15() - 0x8000;
    if ((boost_flag != 0) || (i != 0)) {
        tgt = obj->boostColor;
    } else {
        tgt = obj->color;
    }
    old = obj->curColor.x;
    strength = 0.1f * (tgt.x - old);
    obj->curColor.x = old + strength;
    old = obj->curColor.y;
    strength = 0.11f * (tgt.y - old);
    obj->curColor.y = old + strength;
    old = obj->curColor.z;
    strength = 0.12f * (tgt.z - old);
    obj->curColor.z = old + strength;
    obj->worldPos = newPos;
    obj->vel = delta;
    obj->worldDir = new_dir;
    if (p->kind > CAR_RAINP) {
        booster_car = car_get_data((s8)p->index);
        if ((booster_car != NULL) && (booster_car->parts != NULL)) {
            mathutil_mtxA_from_mtx(p->mtx);
            mathutil_mtxA_translate(parts_get_booster_point(booster_car->parts));
            mathutil_mtxA_to_mtx(obj->mtx);
        }
    } else {
        mathutil_mtx_copy(p->mtx, obj->mtx);
    }
}

typedef struct BurnerNode {
    OrdTblNode node;
    BurnerObj *burner;
} BurnerNode;

void burner_flame_draw_node(OrdTblNode *node);

void burner_flame_queue(BurnerObj *burner, BurnerType *type) {
    Vec3 p;
    OrdTblNode *data;
    BurnerNode *event;
    f32 r;

    p = burner->worldPos;
    r = 0.5f * (10.0f * (burner->strength / 0.5f));
    p.x = p.x + burner->worldDir.x * r;
    p.y = p.y + burner->worldDir.y * r;
    p.z = p.z + burner->worldDir.z * r;
    r += 1.7f;

    mathutil_mtxA_from_mtxB();
    if (test_sphere_in_frustum(&p, r)) {
        mathutil_mtxA_from_mtxB();
        data = ord_tbl_get_entry_for_pos(&burner->worldPos);
        event = ord_tbl_alloc_node(sizeof(BurnerNode));
        if (event != 0) {
            event->node.drawFunc = burner_flame_draw_node;
            event->burner = burner;
            ord_tbl_insert_node(data, &event->node);
        }
    }
}

extern f32 burner_calc_near_camera_fade(CarBody *owner);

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

/* Draws a booster flame as a row of glowing sprites from the nozzle, fading what comes too near the camera. */
void burner_flame_draw_node(OrdTblNode *node) {
    BurnerObj *burner = ((BurnerNode *)node)->burner;
    s16 ang;
    AvModel *trail_model;
    CarBody *owner = burner->owner;
    s32 i;
    Vec3 pos;
    Vec3 dir;
    Vec3 fwd;
    Vec3 color;
    f32 size;
    f32 bright;
    f32 strength;
    f32 sprite_size;
    f32 t;
    f32 fade;
    f32 pers_tan;
    f32 z;
    AvModel *emit;

    color = burner->curColor;
    bright = burner_calc_near_camera_fade(owner);
    if (1.0f == bright) {
        if (burner->brightness > 0.0f) {
            bright = burner->brightness;
        }
    }
    size = burner->size;
    if (burner->strength > 1.0) {
        size *= 1.0f + (burner->strength - 1.0f) / 40.0f;
    }
    if (burner->burstTimer) {
        size *= 1.0f + (burner->burstTimer * burner->burstTimer) / 900.0f / 5.0f;
    }
    fade = 1.0f - 0.05f * (burner->frame & 1);
    pers_tan = get_perspective_tan();
    dir = burner->worldDir;
    mathutil_mtxA_from_mtxB();
    mathutil_mtxA_tf_vec(&dir, &fwd);
    gx_cache_set_num_chans(0);
    gx_cache_set_cull_mode(GX_CULL_NONE);
    gx_cache_set_tex_coord_gen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, 0, GX_PTIDENTITY);
    gx_cache_set_tev_order(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    gx_cache_set_tev_swap_mode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP0);
    gx_cache_set_tev_kcolor_sel(GX_TEVSTAGE0, GX_TEV_KCSEL_K0);
    gx_cache_set_tev_kalpha_sel(GX_TEVSTAGE0, GX_TEV_KASEL_K0_A);
    gx_cache_set_tev_direct(GX_TEVSTAGE0);
    gx_cache_set_tev_color_in(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_KONST, GX_CC_ONE, GX_CC_ZERO);
    gx_cache_set_tev_color_op(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
    gx_cache_set_tev_alpha_in(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_KONST, GX_CA_TEXA, GX_CA_ZERO);
    gx_cache_set_tev_alpha_op(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
    gx_cache_set_num_tev_stages(1);
    gx_cache_set_num_tex_gens(1);
#if VERSION != VERSION_JPN
    gx_cache_set_num_ind_stages(0);
    gx_cache_set_tev_direct(GX_TEVSTAGE0);
#endif
    gx_cache_set_z_mode(1, GX_LEQUAL, 0);
    gxutil_set_fog_enable(0);
    gx_cache_set_blend_mode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_CLEAR);
    if (camera_is_view_driving(camera_get_current_view())) {
        if (owner->index == camera_get_current_view_car()) {
            gx_cache_set_z_mode(1, GX_ALWAYS, 0);
        }
    }

    emit = effect_models->entries[EFFECT_MODEL_CIR_GRAD_B_R1S1].model;
    if (burner->strength > 1.0f) {
        mathutil_mtxA_from_mtxB();
        mathutil_mtxA_mult_right(burner->mtx);
        mathutil_mtxA_translate(&burner->pos);
        sprite_size = size * ((0.8f + 1.6000001f / burner->strength) * fade);
        if (owner->kind == CAR_FSTING) {
            sprite_size *= 0.6f;
        }
        if (test_sphere_in_frustum(&emit->center, sprite_size)) {
            BgSprite sprite;
            Vec3 scaled_color;
            gx_cache_load_tex_obj(emit->textureObjects, GX_TEXMAP0);
            sprite.flags = 0;
            sprite.pos = emit->center;
            sprite.size = 0.70710677f * sprite_size;
            sprite.rotZ = burner->angle;
            t = burner->strength - 1.0f;
            burner_limit_max(&t, 1.0f);
            scaled_color.x = bright * (color.x * t);
            scaled_color.y = bright * (color.y * t);
            scaled_color.z = bright * (color.z * t);
            sprite.color.r = __OSf32tou8(scaled_color.x);
            sprite.color.g = __OSf32tou8(scaled_color.y);
            sprite.color.b = __OSf32tou8(scaled_color.z);
            sprite.color.a = 255;
            bg_draw_sprite(&sprite);
        }
    }

    if ((1.0f + fwd.z) * burner->strength > 0.0f) {
        emit = effect_models->entries[EFFECT_MODEL_CIR_GRAD_A_R1S1].model;
        mathutil_mtxA_from_mtxB_translate(&burner->worldPos);
        mathutil_mtxA_set_3x3_identity();
        sprite_size = (1.7f * fade) * size;
        if (owner->kind == CAR_FSTING) {
            sprite_size *= 0.6f;
        }
        if (test_sphere_in_frustum(&emit->center, sprite_size)) {
            BgSprite sprite;
            Vec3 scaled_color;
            z = LC_MTX[11];
            psvec_set(&pos, z, LC_MTX[7], LC_MTX[3]);
            burner_pull_to_camera(z, 1.7f);
            gx_cache_load_tex_obj(emit->textureObjects, GX_TEXMAP0);
            sprite.flags = 0;
            sprite.pos = emit->center;
            sprite.size = 0.70710677f * sprite_size;
            sprite.rotZ = 0;
            t = burner->strength;
            burner_limit_max(&t, 1.0f);
            t = t * (0.5f * (1.0f + fwd.z));
            scaled_color.x = bright * (color.x * t);
            scaled_color.y = bright * (color.y * t);
            scaled_color.z = bright * (color.z * t);
            sprite.color.r = __OSf32tou8(scaled_color.x);
            sprite.color.g = __OSf32tou8(scaled_color.y);
            sprite.color.b = __OSf32tou8(scaled_color.z);
            sprite.color.a = 255;
            bg_draw_sprite(&sprite);
        }
    }

    if (fwd.z > 0.0f) {
        strength = burner->strength;
        if (strength > 1.2f) {
            f32 excess = strength - 1.2f;
            emit = effect_models->entries[EFFECT_MODEL_CROSS_LIGHT_A_R1S1].model;
            mathutil_mtxA_from_mtxB_translate(&burner->worldPos);
            mathutil_mtxA_set_3x3_identity();
            sprite_size = 0.24f + 0.64f * fwd.z;
            psvec_set(&pos, LC_MTX[11], LC_MTX[7], LC_MTX[3]);
            if (pos.z < 0.0f) {
                sprite_size = pers_tan * (sprite_size * (-0.2f * pos.z));
                if (test_sphere_in_frustum(&emit->center, sprite_size)) {
                    BgSprite sprite;
                    Vec3 scaled_color;
                    z = pos.z;
                    burner_pull_to_camera(z, 2.0f);
                    gx_cache_load_tex_obj(emit->textureObjects, GX_TEXMAP0);
                    sprite.flags = 0;
                    sprite.pos = emit->center;
                    sprite.size = 0.70710677f * sprite_size;
                    t = (2.0f * excess) / (-0.2f * pos.z);
                    burner_limit_max(&t, 0.5f);
                    t *= fwd.z;
                    t = t * (0.5f + 0.5f * (burner->frame & 1));
                    scaled_color.x = bright * (color.x * t);
                    scaled_color.y = bright * (color.y * t);
                    scaled_color.z = bright * (color.z * t);
                    sprite.color.r = __OSf32tou8(scaled_color.x);
                    sprite.color.g = __OSf32tou8(scaled_color.y);
                    sprite.color.b = __OSf32tou8(scaled_color.z);
                    sprite.color.a = 255;
                    mathutil_mtxA_scale_xyz(1.0f, 0.6f, 1.0f);
                    psvec_set(&pos, LC_MTX[11], LC_MTX[7], LC_MTX[3]);
                    sprite.rotZ = (32768.0f * pos.x + 24576.0f * pos.y) / pos.z;
                    bg_draw_sprite(&sprite);
                    sprite.rotZ = (s16)((53248.0f * pos.x + 40960.0f * pos.y) / pos.z) + 0x6000;
                    sprite.size *= 0.75f;
                    bg_draw_sprite(&sprite);
                }
            }
        }
    }

    {
        BgSprite buf[21];
        f32 apparent_length;
        f32 edge;
        f32 glow;

        memset(buf, 0, 0x1e1);
        mathutil_mtxA_from_mtxB();
        mathutil_mtxA_tf_point(&burner->worldPos, &pos);
        edge = 1.0 - PPC_FABS(mathutil_vec_cos_between(&pos, &fwd));
        apparent_length = 0.11313709f * (10.0f + 80.0f * edge);
        apparent_length = -(apparent_length * size / (pos.z * pers_tan));
        if (apparent_length > 0.05f) {
            GXColor sprite_color;
            Vec3 scaled_color;
            s32 sprite_count;
            BgSprite *out;
            f32 strength_left;
            f32 color_y;
            f32 color_z;
            f32 sprite_size;

            if (apparent_length > 0.15f) {
                glow = 1.0f;
            } else {
                glow = 9.999999f * (apparent_length - 0.05f);
            }
            strength_left = burner->strength;
            color_y = color.y;
            color_z = color.z;
            sprite_size = 0.11313709f * (1.0f + 0.9f * strength_left);
            sprite_size *= size;
            trail_model = effect_models->entries[EFFECT_MODEL_SMOKE_HI_CONT_A_R4S1].model;
            scaled_color.x = bright * (color.x * glow);
            scaled_color.y = bright * (color_y * glow);
            scaled_color.z = bright * (color_z * glow);
            sprite_color.r = __OSf32tou8(scaled_color.x);
            sprite_color.g = __OSf32tou8(scaled_color.y);
            sprite_color.b = __OSf32tou8(scaled_color.z);
            sprite_color.a = 255;
            ang = burner->angle;
            out = buf;
            sprite_count = 0;
            pos = burner->worldPos;
            camera_get_view_follow_mtx(camera_get_current_view(), av_system_mathutil_data->mtxA);
            mathutil_mtxA_set_translate(&burner->worldPos);
            mathutil_mtxA_rigid_invert();
            while (strength_left > 0.0f) {
                mathutil_mtxA_tf_point(&pos, &burner->trail[burner_trail_index][sprite_count]);
                out->pos = pos;
                out->pos.x += 0.2f * (EFFECT_RAND01() - 0.5f);
                out->pos.y += 0.2f * (EFFECT_RAND01() - 0.5f);
                out->pos.z += 0.2f * (EFFECT_RAND01() - 0.5f);
                out->size = 0.70710677f * sprite_size;
                out->rotZ = ang;
                if (strength_left < 4.0f) {
                    scaled_color.x = bright * (glow * (color.x * (strength_left / 4.0f)));
                    scaled_color.y = bright * (glow * (color_y * (strength_left / 4.0f)));
                    scaled_color.z = bright * (glow * (color_z * (strength_left / 4.0f)));
                    out->color.r = __OSf32tou8(scaled_color.x);
                    out->color.g = __OSf32tou8(scaled_color.y);
                    out->color.b = __OSf32tou8(scaled_color.z);
                    out->color.a = 255;
                } else {
                    out->color = sprite_color;
                }
                strength_left -= 0.5f;
                out++;
                pos.x += 0.4f * (dir.x * sprite_size);
                pos.y += 0.4f * (dir.y * sprite_size);
                pos.z += 0.4f * (dir.z * sprite_size);
                sprite_count++;
                ang += 0x2345;
                sprite_size *= 0.95f;
            }
            gx_cache_load_tex_obj(trail_model->textureObjects, GX_TEXMAP0);
            mathutil_mtxA_from_mtxB();
            if (sprite_count > 0) {
                bg_draw_sprite_list(sprite_count, buf);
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
                    f32 glow;
                    f32 strength_left;
                    f32 color_y = color.y;
                    f32 color_z = color.z;

                    for (i = 0; i < 4; i++) {
                        BgSprite sprites[21];
                        GXColor sprite_color;
                        Vec3 scaled_color;
                        s32 sprite_count;
                        BgSprite *out;
                        s32 trail_point;
                        s32 recency;
                        f32 sprite_size;

                        memset(sprites, 0, 0x1e1);
                        mathutil_mtxA_from_mtxB();
                        mathutil_mtxA_tf_point(&burner->worldPos, &pos);
                        strength_left = burner->strength;
                        glow = 1.0f;
                        trail_model = effect_models->entries[EFFECT_MODEL_SMOKE_HI_CONT_A_R4S1].model;
                        sprite_size = 0.11313709f * (1.0f + 0.9f * strength_left);
                        sprite_size *= size;
                        if (i < (s32)burner_trail_index) {
                            recency = i + 4;
                            recency -= burner_trail_index;
                        } else {
                            recency = i - burner_trail_index;
                        }
                        glow = glow * (0.25f * recency);
                        scaled_color.x = bright * (color.x * glow);
                        scaled_color.y = bright * (color_y * glow);
                        scaled_color.z = bright * (color_z * glow);
                        sprite_color.r = __OSf32tou8(scaled_color.x);
                        sprite_color.g = __OSf32tou8(scaled_color.y);
                        sprite_color.b = __OSf32tou8(scaled_color.z);
                        sprite_color.a = 255;
                        ang = burner->angle;
                        out = sprites;
                        sprite_count = 0;
                        pos = burner->worldPos;
                        camera_get_view_follow_mtx(camera_get_current_view(), av_system_mathutil_data->mtxA);
                        mathutil_mtxA_set_translate(&burner->worldPos);
                        for (trail_point = 0; strength_left > 0.0f; strength_left -= 0.5f, trail_point++) {
                            Vec3 *newest = &burner->trail[burner_trail_index][trail_point];
                            Vec3 *older = &burner->trail[i][trail_point];
                            f32 dist_sq = mathutil_vec_distance_sq(older, newest);
                            if (dist_sq < 0.05) {
                                continue;
                            }
                            {
                                mathutil_mtxA_tf_point(older, &out->pos);
                                out->pos.x += 0.15f * (EFFECT_RAND01() - 0.5f);
                                out->pos.y += 0.15f * (EFFECT_RAND01() - 0.5f);
                                out->pos.z += 0.15f * (EFFECT_RAND01() - 0.5f);
                                out->size = 0.70710677f * sprite_size * clampf(2.0f * dist_sq, 0.1f, 1.0f);
                                out->rotZ = ang;
                                if (strength_left < 4.0f) {
                                    scaled_color.x = bright * (glow * (color.x * (strength_left / 4.0f)));
                                    scaled_color.y = bright * (glow * (color_y * (strength_left / 4.0f)));
                                    scaled_color.z = bright * (glow * (color_z * (strength_left / 4.0f)));
                                    out->color.r = __OSf32tou8(scaled_color.x);
                                    out->color.g = __OSf32tou8(scaled_color.y);
                                    out->color.b = __OSf32tou8(scaled_color.z);
                                    out->color.a = 255;
                                } else {
                                    out->color = sprite_color;
                                }
                                ang += 0x2345;
                                sprite_count++;
                                pos.x += 0.4f * (dir.x * sprite_size);
                                pos.y += 0.4f * (dir.y * sprite_size);
                                pos.z += 0.4f * (dir.z * sprite_size);
                                out++;
                                sprite_size *= 0.95f;
                            }
                        }
                        gx_cache_load_tex_obj(trail_model->textureObjects, GX_TEXMAP0);
                        mathutil_mtxA_from_mtxB();
                        if (sprite_count > 0) {
                            bg_draw_sprite_list(sprite_count, sprites);
                        }
                    }
                }
            }
        }
    }
}

void burner_flame_noop(void) {
}

static inline f32 clampz(f32 t)
{
    if (t > 0.0f) {
        return t;
    }
    return 0.0f;
}

/* 0 when the car is close to the current camera, rising to 1 at a squared distance of 50 */
f32 burner_calc_near_camera_fade(CarBody *owner)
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
