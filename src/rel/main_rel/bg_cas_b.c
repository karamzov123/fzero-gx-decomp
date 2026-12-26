/* Scenery functions of the group bg_big: moving objects and their state. */
#include "dolphin/gx/GXEnum.h"
#include "dol/av_material.h"
#include "dolphin/gx/GXInternal.h"
#include "dol/gx_state_cache.h"
#include "minmax.h"
#include "types.h"
#include "dolphin/gx/GXFunc.h"
#include "dol/gxutil.h"
#include "dol/mathutil.h"
#include "dol/mem_util.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/spline.h"
#include "psvec.h"
#include "game/vec3.h"

#ifdef __MWERKS__
#else
#endif
extern void bg_big_init_water_layers(u8);
extern void bg_big_init_water_tex_mtxs(u8);
extern void bg_big_init_water_motion(u8);


#include "game/main_rel/bg_cas_b_types.h"

#ifdef __MWERKS__
#else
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
        GXInitTexObjLOD(*dst, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, 0, 0, GX_ANISO_1);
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
    BgBigWater *water = &bg_big_waters[index];

    water->scroll[0].active = 0;
    water->warp[0].active = 0;
    water->scroll[1].active = 0;
    water->warp[1].active = 0;
    water->scroll[2].active = 0;
    water->warp[2].active = 0;

    switch (index) {
    case 0:
        water->scroll[0].active = 1;
        water->warp[0].active = 1;
        break;
    case 1:
        water->warp[0].active = 1;
        water->warp[1].active = 1;
        break;
    case 2:
        water->warp[0].active = 1;
        water->warp[2].active = 1;
        break;
    case 3:
        water->warp[0].active = 1;
        water->warp[2].active = 1;
        break;
    case 4:
        water->warp[0].active = 1;
        water->warp[1].active = 1;
        break;
    default:
        break;
    }
}

void bg_big_init_water_tex_mtxs(u8 index) {
    s32 *p;
    BgBigWater *water = &bg_big_waters[index];
    s32 tex[6] = {0x2D, 0x30, 0x2A, 0x27, 0x39, 0x36};
    int i;
    s32 *q;
    s8 n = 0;
    s8 next_tex_coord_off = 0, next_tex_map_off = 0, next_ind_stage_off = 0, next_ind_mtx_off = 0;
    int j;

    p = tex;

    for (i = 0; i < 3; i++) {
        BgBigWaterLayer *layer = &water->warp[i];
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
        BgBigWaterLayer *layer = &water->scroll[j];
        if (layer->active != 0) {
            layer->tex = *q++;
            layer->off[0] = next_tex_coord_off++;
            layer->off[1] = -1 - j;
        }
    }
}

void bg_big_init_water_motion(u8 idx) {
    BgBigWater *water;
    int i;

    water = &bg_big_waters[idx];

    for (i = 0; i < 3; i++) {
        water->scroll[i].pos.x = 0.0f;
        water->scroll[i].pos.y = 0.0f;
        water->scroll[i].pos.z = 0.0f;
        water->scroll[i].scale.x = 1.0f;
        water->scroll[i].scale.y = 1.0f;
        water->scroll[i].scale.z = 1.0f;
        water->warp[i].pos.x = (i == 1) ? 0.5f : 0.0f;
        water->warp[i].pos.y = 0.0f;
        water->warp[i].pos.z = 0.0f;
        water->warp[i].vel.x = 0.0f;
        water->warp[i].vel.y = 0.0f;
        water->warp[i].vel.z = 0.0f;
        water->warp_s[i] = 0.1f;
        water->warp_t[i] = 0.2f;
        water->tex_index[i] = 0;
    }

    for (i = 0; i < 3; i++) {
        switch (idx) {
        case 0:
            water->scroll[i].vel.x = 0.2f / 60.0f;
            water->scroll[i].vel.y = 0.3f / 60.0f;
            water->warp[i].scale.x = 0.25f;
            water->warp[i].scale.y = 0.25f;
            break;
        case 1:
            water->scroll[i].vel.x = 0.1f / 60.0f;
            water->scroll[i].vel.y = 0.15f / 60.0f;
            water->warp[i].scale.x = 0.3f;
            water->warp[i].scale.y = 0.25f;
            break;
        case 2:
            water->warp[i].scale.x = 1.0f;
            water->warp[i].scale.y = 1.0f;
            break;
        case 3:
            water->warp[i].scale.x = 1.0f;
            water->warp[i].scale.y = 1.0f;
            break;
        case 4:
            water->warp[i].scale.x = 1.0f;
            water->warp[i].scale.y = 0.25f;
            water->warp_s[i] = 0.05f;
            water->warp_t[i] = 0.03f;
            break;
        }
        water->warp[i].vel.x = water->scroll[i].vel.x / 3.0f;
        water->warp[i].vel.y = water->scroll[i].vel.y / 3.0f;
    }

    switch (idx) {
    case 0:
        break;
    case 1:
        water->warp_s[0] = 0.3f;
        water->warp_t[0] = 0.3f;
        water->warp[0].vel.x = 0.005f;
        water->warp[0].vel.y = 0.005f;
        break;
    case 2:
        water->warp[0].vel.x = 0.001f;
        water->warp[0].vel.y = 0.001f;
        water->warp_s[0] = 0.0f;
        water->warp_t[0] = 0.3f;
        water->warp_t[2] = 0.07f;
        break;
    case 3:
        water->warp[0].vel.x = 0.015f;
        water->warp[0].vel.y = 0.0f;
        water->warp_s[0] = 0.1f;
        water->warp_t[0] = 0.2f;
        water->warp[2].vel.x = 0.01f;
        water->warp[2].vel.y = 0.0f;
        water->warp[2].scale.x = 0.25f;
        water->warp[2].scale.y = 0.25f;
        water->warp_s[2] = 0.05f;
        water->warp_t[2] = 0.05f;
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

void bg_big_setup_water_tev(AvMaterialCall *state) {
    AvTevState base;
    AvTevState cur;
    f32 mtx[6];
    u8 i;
    AvMaterial *material;
    s32 j;
    int count;
    BgBigWater *water;
    s32 k;
    BgBigWaterLayer *layer;
    s32 x, tex, y, z, w;
    s32 scroll_tex_coord, scroll_tex_mtx, scroll_tex_map;

    cur = state->tev;
    base = state->tev;
    material = state->material;
    for (i = 0; i < 5; i++) {
        water = &bg_big_waters[i];
        if (water->active == 0) {
            continue;
        }
        if (material->id != water->id) {
            continue;
        }
        count = base.stage;
        for (j = 0; j < 3; j++) {
            k = count - j - 1;
            if (k < 0) {
                continue;
            }
            if (water->flags[j] != 0) {
                gx_cache_set_tev_direct(k);
                gx_cache_set_tev_op(k, GX_PASSCLR);
                gx_cache_set_tev_order(k, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
            }
            layer = &water->warp[j];
            if (layer->active != 0) {
                x = base.coord + layer->off[0];
                y = base.map + layer->off[1];
                z = base.indStage + layer->off[2];
                w = base.indTexMtxId + layer->off[3];
                tex = layer->tex;
                cur.coord = MAX(cur.coord, x + 1);
                cur.texMtx = MAX(cur.texMtx, tex + 3);
                cur.map = MAX(cur.map, y + 1);
                cur.indStage = MAX(cur.indStage, z + 1);
                cur.indTexMtxId = MAX(cur.indTexMtxId, w + 1);
                mtx[0] = water->warp_s[j];
                mtx[1] = 0.0f;
                mtx[2] = 0.0f;
                mtx[3] = 0.0f;
                mtx[4] = water->warp_t[j];
                mtx[5] = 0.0f;
                GXLoadTexMtxImm(layer->mtx, tex, GX_MTX2x4);
                gx_cache_set_tex_coord_gen2(x, GX_TG_MTX2x4, GX_TG_TEX0, tex, 0, GX_PTIDENTITY);
                gx_cache_load_tex_obj(bg_big_water_tex_objs[water->tex_index[j]], y);
                gx_cache_set_ind_tex_order(z, x, y);
                gx_cache_set_tev_ind_warp(k, z, 0, 0, w);
                gx_cache_set_ind_tex_coord_scale(z, GX_ITS_1, GX_ITS_1);
                gx_cache_set_ind_tex_mtx(w, mtx, 0);
            } else {
                gx_cache_set_tev_direct(k);
            }
            layer = &water->scroll[j];
            if (layer->active != 0) {
                scroll_tex_coord = base.coord + layer->off[0];
                scroll_tex_map = base.map + layer->off[1];
                scroll_tex_mtx = layer->tex;
                cur.coord = MAX(cur.coord, scroll_tex_coord + 1);
                cur.texMtx = MAX(cur.texMtx, scroll_tex_mtx + 3);
                cur.map = MAX(cur.map, scroll_tex_map + 1);
                gx_cache_load_tex_obj(bg_big_water_tex_objs[water->tex_index[j]], scroll_tex_map);
                GXLoadTexMtxImm(layer->mtx, scroll_tex_mtx, GX_MTX2x4);
                gx_cache_set_tex_coord_gen2(scroll_tex_coord, GX_TG_MTX2x4, GX_TG_TEX0, scroll_tex_mtx, 0, GX_PTIDENTITY);
                gx_cache_set_tev_order(k, scroll_tex_coord, scroll_tex_map, GX_COLOR0A0);
            }
        }
        state->tev = cur;
        break;
    }
}

void bg_big_first_gated_noop(void) {
}

void bg_big_second_gated_noop(void) {
}
