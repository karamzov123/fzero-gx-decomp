#include "types.h"
#include "dolphin/gx/GXFunc.h"
#include "dol/gxutil.h"
#include "dol/mathutil.h"
#include "dol/mem_util.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/spline.h"
#include "psvec.h"
#include "game/vec3.h"

extern void GXInitTexObjLOD(void *obj, u32 min_filt, u32 mag_filt, f32 min_lod, f32 max_lod, f32 lod_bias, u8 bias_clamp, u8 do_edge_lod, u32 max_aniso);
extern void gx_cache_set_ind_tex_order(s32 stage, s32 coord, s32 map);
extern void gx_cache_set_ind_tex_coord_scale(s32 index, s32 s, s32 t);
extern void gx_cache_set_ind_tex_mtx(int index, void *offset, s8 value);
#ifdef __MWERKS__
extern void gx_cache_set_tev_ind_warp(s32 stage, s32 indStage, s32 signedOffset, s32 replace, s32 matrix);
#else
extern void gx_cache_set_tev_ind_warp(s32 stage, s32 indStage, u8 signedOffset, u8 replace, s32 matrix);
#endif
extern void bg_big_init_water_layers(u8);
extern void bg_big_init_water_tex_mtxs(u8);
extern void bg_big_init_water_motion(u8);

#include "types.h"
#include "game/vec3.h"
#include "rel/main_rel/globals.h"

typedef struct {
    s32 active;      // 0x0
    Vec3 pos;        // 0x4
    Vec3 vel;        // 0x10
    Vec3 scale;      // 0x1C
    f32 mtx[3][4];   // 0x28
    s32 tex;         // 0x58
    s8 off[4];       // 0x5C
} BgBigWaterLayer;

typedef struct {
    s32 active;        // 0x0
    u8 id;             // 0x4
    u8 pad_5[3];
    s32 flags[3];      // 0x8
    BgBigWaterLayer scroll[3]; // 0x14
    BgBigWaterLayer warp[3]; // 0x134
    u8 tex_index[4];         // 0x254
    f32 warp_s[3];         // 0x258
    f32 warp_t[3];         // 0x264
} BgBigWater;

extern void GXInitTexObjLOD(void *obj, u32 min_filt, u32 mag_filt, f32 min_lod, f32 max_lod, f32 lod_bias, u8 bias_clamp, u8 do_edge_lod, u32 max_aniso);
extern void gx_cache_set_ind_tex_order(s32, s32, s32);
extern void gx_cache_set_ind_tex_coord_scale(s32, s32, s32);
extern void gx_cache_set_ind_tex_mtx(int index, void *offset, s8 value);
#ifdef __MWERKS__
extern void gx_cache_set_tev_ind_warp(s32, s32, s32, s32, s32);
#else
extern void gx_cache_set_tev_ind_warp(s32, s32, u8, u8, s32);
#endif
void bg_big_init_water_layers(u8 index);
void bg_big_init_water_tex_mtxs(u8 index);
void bg_big_init_water_motion(u8 index);

s32 bg_big_noops_enabled;
BgBigWater bg_big_waters[5];
u8 bg_big_water_tex_count;
void *bg_big_water_tex_objs[14];

s32 *bg_big_get_noops_enabled_ptr(void) {
    return &bg_big_noops_enabled;
}

void bg_big_init_waters(void **values, u8 count) {
    u8 ids[5] = {0x49, 0x4A, 0x4B, 0x4C, 0x64};
    void **src;
    void **dst;
    int i;

    mem_util_set(bg_big_waters, 0, 0xc30);
    bg_big_waters[0].id = ids[0];
    bg_big_waters[1].id = ids[1];
    bg_big_waters[2].id = ids[2];
    bg_big_waters[3].id = ids[3];
    bg_big_waters[4].id = ids[4];
    bg_big_water_tex_count = count;

    dst = bg_big_water_tex_objs;
    src = values;
    for (i = 0; i < bg_big_water_tex_count; i++) {
        *dst = *src;
        GXInitTexObjLOD(*dst, 1, 1, 0.0f, 0.0f, 0.0f, 0, 0, 0);
        src++;
        dst++;
    }
}

// Turns the water of one record on and sets up its layers, texture matrices and motion.
void bg_big_activate_water(u8 index) {
    bg_big_waters[index].active = 1;
    bg_big_init_water_layers(index);
    bg_big_init_water_tex_mtxs(index);
    bg_big_init_water_motion(index);
}

// Turns the water of one record off.
void bg_big_deactivate_water(u8 index) {
    bg_big_waters[index].active = 0;
}

// Chooses which lower and upper water layers of one record are drawn.
void bg_big_init_water_layers(u8 index) {
    BgBigWater *entry = &bg_big_waters[index];

    entry->scroll[0].active = 0;
    entry->warp[0].active = 0;
    entry->scroll[1].active = 0;
    entry->warp[1].active = 0;
    entry->scroll[2].active = 0;
    entry->warp[2].active = 0;

    switch (index) {
    case 0:
        entry->scroll[0].active = 1;
        entry->warp[0].active = 1;
        break;
    case 1:
        entry->warp[0].active = 1;
        entry->warp[1].active = 1;
        break;
    case 2:
        entry->warp[0].active = 1;
        entry->warp[2].active = 1;
        break;
    case 3:
        entry->warp[0].active = 1;
        entry->warp[2].active = 1;
        break;
    case 4:
        entry->warp[0].active = 1;
        entry->warp[1].active = 1;
        break;
    default:
        break;
    }
}

void bg_big_init_water_tex_mtxs(u8 index) {
    s32 *p;
    BgBigWater *entry = &bg_big_waters[index];
    s32 tex[6] = {0x2D, 0x30, 0x2A, 0x27, 0x39, 0x36};
    int i;
    s32 *q;
    s8 n = 0;
    s8 next_tex_coord_off = 0, next_tex_map_off = 0, next_ind_stage_off = 0, next_ind_mtx_off = 0;
    int j;

    p = tex;

    for (i = 0; i < 3; i++) {
        BgBigWaterLayer *layer = &entry->warp[i];
        if (layer->active != 0) {
            layer->tex = *p++;
            n++;
            layer->off[0] = next_tex_coord_off++;
            layer->off[1] = next_tex_map_off++;
            layer->off[2] = next_ind_stage_off++;
            layer->off[3] = next_ind_mtx_off++;
        }
    }
    q = tex + n;
    for (j = 0; j < 3; j++) {
        BgBigWaterLayer *layer = &entry->scroll[j];
        if (layer->active != 0) {
            layer->tex = *q++;
            layer->off[0] = next_tex_coord_off++;
            layer->off[1] = -1 - j;
        }
    }
}

void bg_big_init_water_motion(u8 idx) {
    BgBigWater *p;
    int i;

    p = &bg_big_waters[idx];

    for (i = 0; i < 3; i++) {
        p->scroll[i].pos.x = 0.0f;
        p->scroll[i].pos.y = 0.0f;
        p->scroll[i].pos.z = 0.0f;
        p->scroll[i].scale.x = 1.0f;
        p->scroll[i].scale.y = 1.0f;
        p->scroll[i].scale.z = 1.0f;
        p->warp[i].pos.x = (i == 1) ? 0.5f : 0.0f;
        p->warp[i].pos.y = 0.0f;
        p->warp[i].pos.z = 0.0f;
        p->warp[i].vel.x = 0.0f;
        p->warp[i].vel.y = 0.0f;
        p->warp[i].vel.z = 0.0f;
        p->warp_s[i] = 0.1f;
        p->warp_t[i] = 0.2f;
        p->tex_index[i] = 0;
    }

    for (i = 0; i < 3; i++) {
        switch (idx) {
        case 0:
            p->scroll[i].vel.x = (0.2f / 60.0f);
            p->scroll[i].vel.y = (0.3f / 60.0f);
            p->warp[i].scale.x = 0.25f;
            p->warp[i].scale.y = 0.25f;
            break;
        case 1:
            p->scroll[i].vel.x = (0.1f / 60.0f);
            p->scroll[i].vel.y = (0.15f / 60.0f);
            p->warp[i].scale.x = 0.3f;
            p->warp[i].scale.y = 0.25f;
            break;
        case 2:
            p->warp[i].scale.x = 1.0f;
            p->warp[i].scale.y = 1.0f;
            break;
        case 3:
            p->warp[i].scale.x = 1.0f;
            p->warp[i].scale.y = 1.0f;
            break;
        case 4:
            p->warp[i].scale.x = 1.0f;
            p->warp[i].scale.y = 0.25f;
            p->warp_s[i] = 0.05f;
            p->warp_t[i] = 0.03f;
            break;
        }
        p->warp[i].vel.x = p->scroll[i].vel.x / 3.0f;
        p->warp[i].vel.y = p->scroll[i].vel.y / 3.0f;
    }

    switch (idx) {
    case 0:
        break;
    case 1:
        p->warp_s[0] = 0.3f;
        p->warp_t[0] = 0.3f;
        p->warp[0].vel.x = 0.005f;
        p->warp[0].vel.y = 0.005f;
        break;
    case 2:
        p->warp[0].vel.x = 0.001f;
        p->warp[0].vel.y = 0.001f;
        p->warp_s[0] = 0.0f;
        p->warp_t[0] = 0.3f;
        p->warp_t[2] = 0.07f;
        break;
    case 3:
        p->warp[0].vel.x = 0.015f;
        p->warp[0].vel.y = 0.0f;
        p->warp_s[0] = 0.1f;
        p->warp_t[0] = 0.2f;
        p->warp[2].vel.x = 0.01f;
        p->warp[2].vel.y = 0.0f;
        p->warp[2].scale.x = 0.25f;
        p->warp[2].scale.y = 0.25f;
        p->warp_s[2] = 0.05f;
        p->warp_t[2] = 0.05f;
        break;
    case 4:
        break;
    }
}

void bg_big_update_waters(void) {
    BgBigWater *entries;
    BgBigWater *entry;
    u8 i;
    s32 j;

    entries = bg_big_waters;
    for (i = 0; i < 5; i++) {
        entry = &entries[i];
        if (entry->active != 0) {
            for (j = 0; j < 3; j++) {
                if (entry->scroll[j].active != 0) {
                    entry->scroll[j].pos.x += entry->scroll[j].vel.x;
                    entry->scroll[j].pos.y += entry->scroll[j].vel.y;
                    entry->scroll[j].pos.z += entry->scroll[j].vel.z;
                    mathutil_mtxA_from_identity();
                    mathutil_mtxA_scale(&entry->scroll[j].scale);
                    mathutil_mtxA_translate(&entry->scroll[j].pos);
                    mathutil_mtxA_to_mtx(entry->scroll[j].mtx);
                }
                if (entry->warp[j].active != 0) {
                    entry->warp[j].pos.x += entry->warp[j].vel.x;
                    entry->warp[j].pos.y += entry->warp[j].vel.y;
                    entry->warp[j].pos.z += entry->warp[j].vel.z;
                    mathutil_mtxA_from_identity();
                    mathutil_mtxA_scale(&entry->warp[j].scale);
                    mathutil_mtxA_translate(&entry->warp[j].pos);
                    mathutil_mtxA_to_mtx(entry->warp[j].mtx);
                }
            }
        }
    }
}

#define MAX(a, b) ((a) > (b) ? (a) : (b))


typedef struct {
    s32 tev_stage;  // 0x0
    s32 tex_coord;      // 0x4
    s32 tex_mtx;    // 0x8
    s32 tex_map;      // 0xc
    s32 ind_stage;      // 0x10
    s32 post_mtx;
    s32 av_ind_mtx;
    s32 ind_mtx;      // 0x1c
    s32 cleared_20;
    s32 copied_24;
    s32 copied_28;
} MaterialGxUse;

typedef struct {
    u8 pad_0[0x15];
    u8 id;
} Material;

typedef struct {
    u32 first;
    Material *material; // 0x4
    u32 textures;
    MaterialGxUse alloc;  // 0xc
} MaterialCallbackArg;


void bg_big_setup_water_tev(MaterialCallbackArg *state) {
    MaterialGxUse base;
    MaterialGxUse cur;
    f32 mtx[6];
    u8 i;
    Material *material;
    s32 j;
    int count;
    BgBigWater *entry;
    s32 k;
    BgBigWaterLayer *layer;
    s32 x, tex, y, z, w;
    s32 scroll_tex_coord, scroll_tex_mtx, scroll_tex_map;

    cur = state->alloc;
    base = state->alloc;
    material = state->material;
    for (i = 0; i < 5; i++) {
        entry = &bg_big_waters[i];
        if (entry->active == 0) {
            continue;
        }
        if (material->id != entry->id) {
            continue;
        }
        count = base.tev_stage;
        for (j = 0; j < 3; j++) {
            k = count - j - 1;
            if (k < 0) {
                continue;
            }
            if (entry->flags[j] != 0) {
                gx_cache_set_tev_direct(k);
                gx_cache_set_tev_op(k, 4);
                gx_cache_set_tev_order(k, 0xff, 0xff, 0xff);
            }
            layer = &entry->warp[j];
            if (layer->active != 0) {
                x = base.tex_coord + layer->off[0];
                y = base.tex_map + layer->off[1];
                z = base.ind_stage + layer->off[2];
                w = base.ind_mtx + layer->off[3];
                tex = layer->tex;
                cur.tex_coord = MAX(cur.tex_coord, x + 1);
                cur.tex_mtx = MAX(cur.tex_mtx, tex + 3);
                cur.tex_map = MAX(cur.tex_map, y + 1);
                cur.ind_stage = MAX(cur.ind_stage, z + 1);
                cur.ind_mtx = MAX(cur.ind_mtx, w + 1);
                mtx[0] = entry->warp_s[j];
                mtx[1] = 0.0f;
                mtx[2] = 0.0f;
                mtx[3] = 0.0f;
                mtx[4] = entry->warp_t[j];
                mtx[5] = 0.0f;
                GXLoadTexMtxImm(layer->mtx, tex, 1);
                gx_cache_set_tex_coord_gen2(x, 1, 4, tex, 0, 0x7d);
                gx_cache_load_tex_obj(bg_big_water_tex_objs[entry->tex_index[j]], y);
                gx_cache_set_ind_tex_order(z, x, y);
                gx_cache_set_tev_ind_warp(k, z, 0, 0, w);
                gx_cache_set_ind_tex_coord_scale(z, 0, 0);
                gx_cache_set_ind_tex_mtx(w, mtx, 0);
            } else {
                gx_cache_set_tev_direct(k);
            }
            layer = &entry->scroll[j];
            if (layer->active != 0) {
                scroll_tex_coord = base.tex_coord + layer->off[0];
                scroll_tex_map = base.tex_map + layer->off[1];
                scroll_tex_mtx = layer->tex;
                cur.tex_coord = MAX(cur.tex_coord, scroll_tex_coord + 1);
                cur.tex_mtx = MAX(cur.tex_mtx, scroll_tex_mtx + 3);
                cur.tex_map = MAX(cur.tex_map, scroll_tex_map + 1);
                gx_cache_load_tex_obj(bg_big_water_tex_objs[entry->tex_index[j]], scroll_tex_map);
                GXLoadTexMtxImm(layer->mtx, scroll_tex_mtx, 1);
                gx_cache_set_tex_coord_gen2(scroll_tex_coord, 1, 4, scroll_tex_mtx, 0, 0x7d);
                gx_cache_set_tev_order(k, scroll_tex_coord, scroll_tex_map, 4);
            }
        }
        state->alloc = cur;
        break;
    }
}

// bg_big_first_gated_noop: empty in retail (single blr).
void bg_big_first_gated_noop(void) {
}

// bg_big_second_gated_noop: empty in retail (single blr).
void bg_big_second_gated_noop(void) {
}
