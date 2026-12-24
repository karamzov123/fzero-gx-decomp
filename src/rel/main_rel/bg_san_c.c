#include "version.h"
#include "game/mode.h"
#include "game/scene_models.h"
#include "rel/main_rel/frustum.h"
#include "rel/main_rel/camera_view.h"
#include "dolphin/gx/GXFunc.h"
#include "dol/gxutil.h"
#include "dol/mathutil.h"
#include "types.h"
#include "ppc_intrinsics.h"
#include "game/vec3.h"
#include "game/main_rel/course_work.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/bg_san.h"

extern void background_update_common(void);
extern void background_draw_common(void);
extern void background_init_common(void);
extern void bg_por_init_ship_trails();
extern u32 background_get_view_count_mask(void);
extern s16 stage_get_course_id();
extern s16 game_get_submode(void);
extern void *ord_tbl_alloc_node(s32);
extern void ord_tbl_insert_node(void *, void *);
extern void bg_por_draw_ship_trails(void *, f32);

// bg_por_load: empty in retail (single blr).
void bg_por_load(void) {
}

#include "rel/main_rel/bg_san.h"

void bg_por_init(void) {
    BackgroundWork *obj;

    obj = current_background.work;
    background_init_common();
    bg_por_init_ship_trails(obj);
}

#include "types.h"

extern void camera_reset_viewport();

void bg_por_start(void) {
    BgSanRainWork *work = (BgSanRainWork *)current_background.work;
    s32 index;
    s32 count = camera_get_view_count();

    for (index = 0; index < count; index++) {
        camera_setup_view(index);
        rain_init_view(&work->rain, index);
        camera_reset_viewport(index);
    }
}


extern void camera_reset_viewport();
extern void bg_por_update_ship_trails();

void bg_por_update(void) {
    s32 count;
    s32 index;
    BgSanRainWork *work;

    work = (BgSanRainWork *)current_background.work;
    background_update_common();
    count = camera_get_view_count();
    for (index = 0; index < count; index++) {
        camera_setup_view(index);
        if (stage_get_course_id() == 42) {
            if (game_get_submode() != SMD_GAME_COURSE_VIEW) {
                rain_update_view(&work->rain, index, 0.0f, work->view_distance[index], 30.0f);
            }
        }
        camera_reset_viewport(index);
    }
    bg_por_update_ship_trails(work);
}

// bg_por_exit: empty in retail (single blr).
void bg_por_exit(void) {
}

extern void bg_por_queue_ship_trails();

// The draw handler.
void bg_por_draw(void) {
    s32 view;
    BgSanRainWork *work;

    view = camera_get_current_view();
    work = (BgSanRainWork *)current_background.work;
    bg_por_queue_ship_trails(work, background_get_view_count_mask());
    background_draw_common();
    if (stage_get_course_id() == 42) {
        if (game_get_submode() != SMD_GAME_COURSE_VIEW) {
            rain_draw_view(
                &work->rain,
                work->view_distance[view],
                30.0f
            );
        }
    }
}

// bg_por_noop: empty in retail (single blr).
void bg_por_noop(void) {
}

typedef struct V3 { f32 x, y, z; } V3;
typedef struct BgPorTrailPoint { V3 pos; f32 tex_t; } BgPorTrailPoint;
typedef struct Src { u8 pad[0xc]; V3 pos; } Src;
typedef struct BgPorShipTrail {
    Src *src;
    V3 pos;
    s32 age;
    f32 alpha;
    s16 head;
    f32 tex_t;
    BgPorTrailPoint upper[128];
    BgPorTrailPoint lower[128];
} BgPorShipTrail;
typedef struct Obj {
    u8 pad[0x10];
    s32 count;
    BgPorShipTrail entries[1];
} Obj;

void bg_por_init_ship_trails(Obj *obj) {
    BgPorShipTrail *e = obj->entries;
    if (camera_get_view_count() < 2) {
        f32 one;
        f32 zero;
        Src *s;
        s32 n;
        zero = 0.0f;
        one = 1.0f;
        n = obj->count;
        for (; n > 0; n--) {
            s32 i;
            BgPorTrailPoint *p;
            s = e->src;
            obj->entries[0].head = 0;
            obj->entries[0].tex_t = zero;
            for (i = 128, p = obj->entries[0].upper; i != 0; i--, p++) {
                p->pos = s->pos;
                p->tex_t = zero;
            }
            for (i = 128, p = obj->entries[0].lower; i != 0; i--, p++) {
                p->pos = s->pos;
                p->tex_t = zero;
            }
            e->pos = s->pos;
            e->age = 0;
            e->alpha = one;
            e++;
        }
    }
}

typedef struct {
    u8 view_move_sq[0x10];
    s32 count;
} BgPorShipTrailList;

extern void bg_por_update_ship_trail();

// Updates the ship trails.
void bg_por_update_ship_trails(BgPorShipTrailList *context) {
    u8 *entry;
    s32 count;

    if (camera_get_view_count() < 2) {
        count = context->count;
        entry = (u8 *)context + 0x14;
        while (count > 0) {
            bg_por_update_ship_trail(entry);
            count -= 1;
            entry += 0x1020;
        }
    }
}

typedef struct BgPorShipTrailHead {
    u8 view_move_sq[0x10];
    s32 count;
    void *first_src;
    u8 first_pos_to_upper[0x80c];
    f32 lower_first_x;
    f32 lower_first_y;
    f32 lower_first_z;
} BgPorShipTrailHead;

typedef struct BgPorPosition {
    f32 x;
    f32 y;
    f32 z;
} BgPorPosition;

typedef struct BgPorTrailNode {
    u8 next[0x4];
    void (*drawFunc)(void);
    u32 view_count_mask;
} BgPorTrailNode;

extern void *ord_tbl_get_entry_for_pos(BgPorPosition *position);
extern void bg_por_draw_ship_trails(void *, f32);

// Builds a scaled position event when the object is active.
void bg_por_queue_ship_trails(BgPorShipTrailHead *object, u32 view_count_mask) {
    BgPorPosition position;
    void *result;
    BgPorTrailNode *allocation;

    if (camera_get_view_count() < 2 && object->count != 0) {
        position.x = (((f32 *)object->first_src)[3] + object->lower_first_x) * 0.5f;
        position.y = (((f32 *)object->first_src)[4] + object->lower_first_y) * 0.5f;
        position.z = (((f32 *)object->first_src)[5] + object->lower_first_z) * 0.5f;
        mathutil_mtxA_from_mtxB();
        result = ord_tbl_get_entry_for_pos(&position);
        allocation = (BgPorTrailNode *)ord_tbl_alloc_node(sizeof(BgPorTrailNode));
        if (allocation != 0) {
            allocation->drawFunc = (void (*)(void))bg_por_draw_ship_trails;
            allocation->view_count_mask = view_count_mask;
            ord_tbl_insert_node(result, allocation);
        }
    }
}

typedef struct {
    f32 x, y, z;
} BgPorVec;

typedef struct {
    BgPorVec pos;
    f32 tex_t;
} BgPorRibbonPoint;

typedef struct {
    s16 head;
    f32 tex_t;
    BgPorRibbonPoint upper[128];
    BgPorRibbonPoint lower[128];
} BgPorRibbon;

typedef struct {
    u32 flags;
    u8 pad_4[0x8];
    BgPorVec pos;
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    f32 scale;
} BgPorShipObject;

typedef struct {
    BgPorShipObject *source;
    BgPorVec pos;
    s32 age;
    u8 pad_14[4];
    BgPorRibbon trail;
} BgPorShipEffect;

#include "game/game_main.h"
extern void mathutil_mtxA_rotate_z(s32);
extern void mathutil_mtxA_rotate_y(s32);
extern void mathutil_mtxA_rotate_x(s32);
void bg_por_update_ship_trail(BgPorShipEffect *effect) {
    BgPorRibbon *slot; /* the trail shifted to the head entry: slot->upper[0] is upper[head] */
    BgPorShipObject *source;
    BgPorRibbon *trail;
    BgPorVec vecs[2];
    f32 dist;
    f32 drop;
    f32 dz;
    f32 dy;
    f32 dx;
    f32 rise;
    s32 i;
    BgPorRibbonPoint *upper;
    BgPorRibbonPoint *lower;

    if (camera_get_view_count() >= 2) {
        return;
    }
    source = effect->source;
    trail = &effect->trail;
    if (game_frame_count & 1) {
        return;
    }
    if (effect->age < 0xF8) {
        effect->age++;
    }
    dx = source->pos.x - effect->pos.x;
    dy = source->pos.y - effect->pos.y;
    dz = source->pos.z - effect->pos.z;
    vecs[1].x = dx;
    vecs[1].y = dy;
    vecs[1].z = dz;
    dist = dx * dx;
    dist += dy * dy;
    dist += dz * dz;
    dist = mathutil_sqrt(dist);
    trail->head = (trail->head + 1) % 128;
    slot = (BgPorRibbon *)((u8 *)trail + trail->head * sizeof(BgPorRibbonPoint));
    mathutil_mtxA_from_translate(&source->pos);
    mathutil_mtxA_rotate_z(source->rot_z);
    mathutil_mtxA_rotate_y(source->rot_y);
    mathutil_mtxA_rotate_x(source->rot_x);
    rise = 25.0f;
    rise *= source->scale;
    {
        BgPorVec offset = {0.0f, 0.0f, 0.0f};
        offset.y = rise;
        vecs[0] = offset;
        mathutil_mtxA_tf_point(&vecs[0], &vecs[0]);
        slot->upper[0].pos = vecs[0];
    }
    {
        BgPorVec offset = {0.0f, 0.0f, 0.0f};
        offset.y = -rise;
        vecs[0] = offset;
        mathutil_mtxA_tf_point(&vecs[0], &vecs[0]);
        slot->lower[0].pos = vecs[0];
    }
    drop = 0.1f * dist;
    trail->tex_t -= drop;
    slot->upper[0].tex_t = trail->tex_t;
    slot->lower[0].tex_t = trail->tex_t;
    upper = trail->upper;
    lower = trail->lower;
    for (i = 0; i < 128; i++, upper++, lower++) {
        if (i != trail->head) {
            upper->tex_t += 0.02f * dist;
            lower->tex_t += 0.02f * dist;
        }
    }
    effect->pos = source->pos;
}

typedef struct BgPorTrailVec {
    f32 x;
    f32 y;
    f32 z;
} BgPorTrailVec;
BgPorTrailVec bg_por_last_car_pos[4];

typedef struct BgPorTrailShipView {
    u8 pad_0[0x4];
    u32 mask;
    u8 pad_8[0x4];
    BgPorTrailVec pos;
} BgPorTrailShipView;

typedef struct BgPorTrailItem {
    BgPorTrailShipView *obj;
    u8 pad_4[0x10];
    f32 alpha;
    u8 pad_18[0x808];
    BgPorTrailVec lower_first_pos;
    u8 pad_82C[0x7F4];
} BgPorTrailItem;

typedef struct BgPorTrailWork {
    u8 pad_0[0x10];
    s32 count;
    BgPorTrailItem items[1];
} BgPorTrailWork;


typedef struct CarProgress {
    u8 pad_0[0xB8];
    s32 idx;
} CarProgress;




typedef struct BgPorTrailModelView {
    u8 pad_0[0x24];
    void *tex;
} BgPorTrailModelView;


s32 bg_por_last_car = -1;
#include "mathutil_data.h"

extern s32 camera_is_live_course_shot(void);
extern f32 bg_por_nearest_view_dist();
extern s32 camera_is_free_active(void);
extern u32 camera_get_current_view_flags(void);
extern void car_get_pos(s32, BgPorTrailVec *);
extern u32 car_get_flags(s32);
extern u32 coli_get_draw_area_flags(BgPorTrailVec *, s32);
extern u8 *car_get_progress(s32);
extern void bg_por_draw_ship_trail();

extern void gxutil_load_pos_nrm_mtx(void *matrix, s32 id);
extern u32 GXGetTexObjFmt(void *);
extern u16 GXGetTexObjHeight(void *);
extern u16 GXGetTexObjWidth(void *);
extern u32 GXGetTexObjData(void *);
extern void GXInitTexObj(void *obj, void* image_ptr, u16 width, u16 height, u32 format, u32 wrap_s, u32 wrap_t, u8 mipmap);
/* Pool primer: reproduces the TU's shared literal pool layout (0.0f). */
void bg_por_draw_ship_trails(void *node, f32 unused_value) {
    BgPorTrailVec mid;
    BgPorTrailVec b;
    BgPorTrailVec a;
    BgPorTrailVec pos;
    BgPorTrailItem *item;
    s32 count;
    u32 ctx;
    s32 car;
    u32 flags;
    void *tex;
    BgPorTrailWork *group;
    f32 dist;

    if (camera_get_view_count() >= 2) {
        return;
    }

    ctx = ((BgPorTrailNode *)node)->view_count_mask;
    group = (BgPorTrailWork *)current_background.work;
    item = group->items;
    tex = ((BgPorTrailModelView *)effect_models->entries[EFFECT_MODEL_56].model)->tex;

    mathutil_mtxA_from_mtxB();
    gxutil_load_pos_nrm_mtx(av_system_mathutil_data->mtxA, 0);
    gx_cache_set_cull_mode(0);
    gx_cache_set_blend_mode(1, 4, 1, 0);
    gx_cache_load_tex_obj(tex, 0);
    GXInitTexObj(tex, (void *)(uintptr_t)GXGetTexObjData(tex), GXGetTexObjWidth(tex), GXGetTexObjHeight(tex),
                 GXGetTexObjFmt(tex), 0, 1, 0);
    gxutil_set_vtx_desc_direct(0x2A00);
    gx_cache_set_chan_ctrl(4, 0, 1, 1, 0, 2, 2);
    gx_cache_set_tev_direct(0);
    gx_cache_set_tex_coord_gen2(0, 1, 4, 60, 0, 125);
    gx_cache_set_tev_order(0, 0, 0, 4);
    gx_cache_set_tev_op(0, 0);
    gx_cache_set_num_tev_stages(1);
    gx_cache_set_num_tex_gens(1);
    gx_cache_set_num_chans(1);
    gx_cache_set_num_ind_stages(0);

    for (count = group->count; count > 0; count--, item++) {
        b = item->obj->pos;
        a = item->lower_first_pos;
        mid.x = 0.5f * (a.x + b.x);
        mid.y = 0.5f * (a.y + b.y);
        mid.z = 0.5f * (a.z + b.z);

        dist = bg_por_nearest_view_dist(&mid);
        if (dist > 2000.0f) {
            if (dist > 2500.0f) {
                item->alpha = 0.0f;
                continue;
            }
            item->alpha = 1.0f - (dist - 2000.0f) / 500.0f;
        } else {
            item->alpha = 1.0f;
        }

        mathutil_mtxA_from_mtxB();
        if (test_sphere_in_frustum(&mid, 650.0f) == 0 && game_get_submode() != SMD_GAME_COURSE_VIEW) {
            continue;
        }

        flags = 0;
        car = camera_get_current_view_car();
        if (camera_is_free_active() != 0 && bg_por_last_car >= 0) {
            car = bg_por_last_car;
        }
        bg_por_last_car = car;

        if (car >= 0) {
            CarProgress *cam;

            car_get_pos(car, &pos);
            if (car_get_flags(car) & 0x800) {
                pos = bg_por_last_car_pos[camera_get_current_view()];
            } else if (camera_is_live_course_shot() != 0) {
                if (camera_get_current_view_flags() & 0x80000000) {
                    bg_por_last_car_pos[camera_get_current_view()] = pos;
                } else {
                    pos = bg_por_last_car_pos[camera_get_current_view()];
                }
            } else {
                bg_por_last_car_pos[camera_get_current_view()] = pos;
            }
            flags = coli_get_draw_area_flags(&pos, -1);
            cam = (CarProgress *)car_get_progress(car);
            if (cam != NULL) {
                s32 idx = cam->idx;
                if (idx >= 0) {
                    CourseTrackNode *data = stcoli_data->segments[idx].track;
                    if (data != NULL) {
                        flags |= data->draw_area_flags;
                    }
                }
            }
        }

        if (flags & item->obj->mask) {
            bg_por_draw_ship_trail(item, ctx);
        } else if (game_get_submode() == SMD_GAME_COURSE_VIEW) {
            bg_por_draw_ship_trail(item, ctx);
        }
    }
}

#include "psvec.h"
#include "rel/main_rel/bg_lig.h"
#include "dolphin/types.h"
#include "dolphin/gx.h"

#ifndef GAME_MAIN_REL_BG_SAN_TYPES_H
#define GAME_MAIN_REL_BG_SAN_TYPES_H

#ifndef GAME_MAIN_REL_SHARED_TYPES_H
#define GAME_MAIN_REL_SHARED_TYPES_H

#endif  // GAME_MAIN_REL_SHARED_TYPES_H

#endif  // GAME_MAIN_REL_BG_SAN_TYPES_H

/* end game/main_rel/bg_san_types.h */

extern void bg_por_draw_ship_trail();

extern f32 mathutil_sin(s32);
extern f32 mathutil_vec_cos_between(Vec3 *, Vec3 *);
#ifdef __MWERKS__
extern u32 mathutil_acos(f32);
#else
extern s16 mathutil_acos(f32);
#endif
extern void mathutil_vec_set_len(Vec3 *, Vec3 *, f32);

typedef struct BgPorDrawVec {
    f32 x; f32 y; f32 z;
} BgPorDrawVec;
typedef struct BgPorDrawShipObject {
    u8 pad_0[0x4];
    u32 mask;
    u8 pad_8[0x4];
    BgPorDrawVec pos;
    u8 pad_18[0x8];
    f32 scale;
} BgPorDrawShipObject;

typedef struct BgPorTrailRingPoint { Vec3 pos; f32 tex_t; } BgPorTrailRingPoint;
typedef struct BgPorTrailRing { s16 head; u8 pad_2[6]; BgPorTrailRingPoint upper[128]; BgPorTrailRingPoint lower[128]; } BgPorTrailRing;

static inline void bg_por_vec_cross(Vec3 *a, Vec3 *b, Vec3 *out) {
    f32 x = a->y * b->z;
    f32 y = a->z * b->x;
    f32 z = a->x * b->y;
    z -= ((a->y) * b->x);
    x -= a->z * b->y;
    y -= a->x * b->z;
    out->y = y;
    out->x = x;
    out->z = z;
}

#include "dolphin/GXVert.h"

typedef struct BgPorTrailDrawView {
    BgPorDrawShipObject *obj;   /* 0x00 */
    u8 pad_04[0x0C];
    s32 age;                      /* 0x10 */
    f32 alpha;                      /* 0x14 */
    u8 trail[0x808];                /* 0x18 */
} BgPorTrailDrawView;

void bg_por_draw_ship_trail(void *ship_trail) {
    BgPorTrailDrawView *self = (BgPorTrailDrawView *)ship_trail;
    s32 v3_r2;
    BgPorDrawShipObject *source;
    u8 *trail;
    s32 i;
    BgPorTrailRingPoint *lower_point;
    f32 upper_t, upper_sine, lower_t, lower_sine;
    u8 alpha;
    s32 lower_alpha, lower_next;
    if (camera_get_view_count() < 2) {
        trail = self->trail;
        source = self->obj;
        if (self->age >= 128) {
            GXBegin(152, 0, 30);
            {
            Vec3 upper_to_view, upper_segment;
            s32 upper_index = (*(s16 *)trail + 1) % 128;
            Vec3 upper_side = { 0.5f, 0.0f, 0.0f };
            Vec3 upper_cross, upper_offset, upper_view_pos;
            BgPorTrailRingPoint *upper_point;
            s32 next;
            for (i = 0; i < 15; i++) {
                upper_t = i / 14.0f;
                camera_get_view_pos(camera_get_current_view(), &upper_view_pos);
                next = upper_index;
                upper_index = (upper_index + 8) % 128;
                upper_point = (BgPorTrailRingPoint *)(trail + (next << 4) + 8);
                psvec_sub(&upper_point->pos, &upper_view_pos, &upper_to_view);
                psvec_sub(&upper_point->pos, &((BgPorTrailRing *)trail)->upper[upper_index].pos, &upper_segment);
                bg_por_vec_cross(&upper_to_view, &upper_segment, &upper_cross);
                if (0.0 != upper_cross.x ||
                    0.0 != upper_cross.y ||
                    0.0 != upper_cross.z) {
                    mathutil_vec_set_len(&upper_cross, &upper_side, 0.5f);
                }
                psvec_scale(&upper_side, ((2.5 * source->scale) * (1.0 + upper_t)), &upper_offset);
                upper_sine = PPC_FABS(mathutil_sin(mathutil_acos(mathutil_vec_cos_between(&upper_to_view, &upper_segment))));
                alpha = (upper_sine * (255.0f * mathutil_sin((32768.0f * upper_t))));
                if (self->age < 248) {
                    alpha *= (self->age - 128) / 120.0f;
                }
                alpha *= self->alpha;
                {
                GXPosition3f32(upper_point->pos.x + upper_offset.x, upper_point->pos.y + upper_offset.y, upper_point->pos.z + upper_offset.z);
                GXColor4u8(255, 255, 255, alpha);
                GXTexCoord2f32(0.0f, upper_point->tex_t);
                GXPosition3f32(upper_point->pos.x - upper_offset.x, upper_point->pos.y - upper_offset.y, upper_point->pos.z - upper_offset.z);
                GXColor4u8(255, 255, 255, alpha);
                GXTexCoord2f32(1.0f, upper_point->tex_t);
                }
            }
            }
            GXBegin(152, 0, 30);
            {
            Vec3 lower_to_view, lower_segment;
            s32 lower_index = (*(s16 *)trail + 1) % 128;
            Vec3 lower_side = { 0.5f, 0.0f, 0.0f };
            Vec3 lower_cross, lower_offset, lower_view_pos;
            for (v3_r2 = 0; v3_r2 < 15; v3_r2++) {
                lower_t = v3_r2 / 14.0f;
                camera_get_view_pos(camera_get_current_view(), &lower_view_pos);
                lower_next = lower_index;
                lower_index = (lower_index + 8) % 128;
                lower_point = (BgPorTrailRingPoint *)((uintptr_t)trail + (lower_next << 4) + 2056);
                psvec_sub(&lower_point->pos, &lower_view_pos, &lower_to_view);
                psvec_sub(&lower_point->pos, (trail + (lower_index << 4) + 2056), &lower_segment);
                bg_por_vec_cross(&lower_to_view, &lower_segment, &lower_cross);
                if (0.0 != lower_cross.x ||
                    0.0 != lower_cross.y ||
                    0.0 != lower_cross.z) {
                    mathutil_vec_set_len(&lower_cross, &lower_side, 0.5f);
                }
                psvec_scale(&lower_side, ((2.5 * source->scale) * (1.0 + lower_t)), &lower_offset);
                lower_sine = PPC_FABS(mathutil_sin(mathutil_acos(mathutil_vec_cos_between(&lower_to_view, &lower_segment))));
                lower_alpha = (lower_sine * (255.0f * mathutil_sin((32768.0f * lower_t))));
                if (self->age < 248) {
                    lower_alpha = ((u8)lower_alpha * ((self->age - 128) / 120.0f));
                }
                {
                    GXPosition3f32(lower_point->pos.x + lower_offset.x, lower_point->pos.y + lower_offset.y, lower_point->pos.z + lower_offset.z);
                    GXColor4u8(255, 255, 255, lower_alpha);
                    GXTexCoord2f32(0.0f, lower_point->tex_t);
                    GXPosition3f32(lower_point->pos.x - lower_offset.x, lower_point->pos.y - lower_offset.y, lower_point->pos.z - lower_offset.z);
                    GXColor4u8(255, 255, 255, lower_alpha);
                    GXTexCoord2f32(1.0f, lower_point->tex_t);
                }
            }
            }
        }
    }
}

static inline f32 distance_squared(Vec3 *a, Vec3 *b) {
    f32 dx = a->x;
    f32 dy = a->y;
    f32 dz = a->z;

    dx -= b->x;
    dy -= b->y;
    dz -= b->z;

    dx = dx * dx;
    dx += dy * dy;
    dx += dz * dz;
    return dx;
}

f32 bg_por_nearest_view_dist(Vec3 *pos) {
    Vec3 point;
    u32 i;
    f32 best;
    u32 count;

    count = camera_get_view_count();
    camera_get_view_pos(0, &point);
    best = mathutil_sqrt(distance_squared(pos, &point));
    for (i = 1; i < count; i++) {
        camera_get_view_pos(i, &point);
        best = best < mathutil_sqrt(distance_squared(pos, &point))
                   ? best
                   : mathutil_sqrt(distance_squared(pos, &point));
    }
    return best;
}

// bg_por_register_model: returns a constant.
s32 bg_por_register_model(u32 kind, void *model) {
    return 0;
}

typedef struct {
    u8 pad_0[0x14];
    CourseObject *object;
    u8 pad_18[0x1008];
} BgPorShipEntry;

int bg_por_register_entry(int kind, CourseObject *source) {
    BackgroundWork *obj = current_background.work;
    switch (kind) {
    case 0:
        if ((s32)obj->ship_count_or_motes_enabled < 20) {
            BgPorShipEntry *entry = (BgPorShipEntry *)obj;
            entry += obj->ship_count_or_motes_enabled;
            entry->object = source;
            obj->ship_count_or_motes_enabled = obj->ship_count_or_motes_enabled + 1;
        }
        break;
    default:
        break;
    }
    return 1;
}
