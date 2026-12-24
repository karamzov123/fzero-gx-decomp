/* main_rel spline_c.c (original name unknown): CalcLights..load_game_progress_from_save.
   Owns .text 0xF75D8..0xF7A20, .rodata 0x6E20..0x6E38 and .bss 0x7F050..0x7F0A0. */
#include "dolphin/gx/GXStruct.h"
#include "types.h"
#include "game/game_progress.h"
#include "game/save_data.h"
#include "rel/main_rel/camera_view.h"
#include "dol/mathutil.h"
#include "msl/string.h"
#include "version.h"
#include "ppc_intrinsics.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/spline.h"

extern void game_progress_unscramble(u8 *, u8 *);
extern void game_progress_scramble(GameProgress *, u8 *);
#if VERSION == VERSION_PAL
/* PAL keeps the menu language in the saved progress. */
#include "game/game_main.h"
extern void main_set_language(s32 language);
#endif
extern u16 story_seen_chapters;

#include "types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/light.h"
#include "psvec.h"

typedef struct {
    u32 x;
    u32 y;
    u32 z;
} SpecularDir;




typedef struct {
    f32 x, y, z;
} LightVec3f;

typedef struct {
    u32 dummy[16];
} LightObjWords;

typedef struct {
    LightVec3f pos;       /* 0x00 */
    LightVec3f dir;       /* 0x0C */
    GXColor ambient; /* 0x18 */
    GXColor color;   /* 0x1C */
    s8 distFn;                /* 0x20 */
    u8 pad_21[3];
    f32 refDist;              /* 0x24 */
    f32 refBright;            /* 0x28 */
    s8 spotFn;                /* 0x2C */
    u8 pad_2D[3];
    f32 cutoff;               /* 0x30 */
} CalcLightDesc;

/* Per-view light overrides, read by CalcLights. Their writers are not in retail. */
s32 light_ambient_override_flags[4];
GXColor light_ambient_override_colors[4];
s32 light_diffuse_override_flags[4];
GXColor light_diffuse_override_colors[4];
s32 spline_c_unused_four_words[4];

extern void light_load_obj(LightObjWords *, s32);
extern void light_load_spec(SpecularDir *);
extern void light_set_mask(s32);
extern void mathutil_vec_set_len(LightVec3f *, LightVec3f *, f32);
extern void GXInitLightColor(void *lt_obj, GXColor color);
extern void GXInitLightPos(LightObjWords *, f32, f32, f32);
extern void GXInitLightDir(LightObjWords *, f32, f32, f32);
extern void GXInitLightSpot(void *lt_obj, f32 cutoff, u32 spot_func);
extern void GXInitLightDistAttn(void *lt_obj, f32 ref_dist, f32 ref_br, u32 dist_func);
extern void av_material_set_ambient_color(f32, f32, f32);
void CalcLights(CalcLightDesc **lights, s32 useOverride, s32 in_view_space, s32 unused) {
    s32 i;
    CalcLightDesc **p;
    CalcLightDesc *light;
    s32 idx;
    s32 lightId = 1;
    GXColor ambient;
    LightVec3f pos;
    LightVec3f dir;
    LightObjWords obj;

    mathutil_mtxA_push();
    if (useOverride) {
        idx = camera_get_current_view();
    } else {
        idx = 0;
    }
    if (in_view_space) {
        mathutil_mtxA_from_identity();
    } else {
        mathutil_mtxA_from_mtxB();
    }

    p = lights;
    for (i = 0; i < 32; i++) {
        light = *p;
        if (light == NULL) {
            break;
        }
        if (i == 0) {
            if (useOverride && light_ambient_override_flags[idx] != 0) {
                ambient = light_ambient_override_colors[idx];
            } else {
                ambient = light->ambient;
            }
        }
        dir = light->dir;
        mathutil_vec_normalize_len(&dir);
        if (light->distFn == 0 && light->spotFn == 0) {
            mathutil_vec_set_len(&dir, &pos, -100000.0f);
            mathutil_mtxA_tf_point(&pos, &pos);
        } else {
            mathutil_mtxA_tf_point(light, &pos);
        }
        mathutil_mtxA_tf_vec(&dir, &dir);
        if (useOverride && light_diffuse_override_flags[idx] != 0) {
            GXColor color = light_diffuse_override_colors[idx];
            GXInitLightColor(&obj, color);
        } else {
            GXColor color = light->color;
            GXInitLightColor(&obj, color);
        }
        GXInitLightPos(&obj, pos.x, pos.y, pos.z);
        GXInitLightDir(&obj, dir.x, dir.y, dir.z);
        GXInitLightSpot(&obj, light->cutoff, light->spotFn);
        GXInitLightDistAttn(&obj, light->refDist, light->refBright, light->distFn);
        light_load_obj(&obj, lightId++);
        if (i == 0) {
            psvec_scale(&dir, -1.0f, &dir);
            light_load_spec((SpecularDir *)&dir);
        }
        p++;
    }

    light_set_mask(1);
    av_material_set_ambient_color(ambient.r / 255.0f, ambient.g / 255.0f, ambient.b / 255.0f);
    mathutil_mtxA_pop();
}
void CalcSingleLight(void *light) {
    CalcLightDesc *lights[2];

    lights[0] = light;
    lights[1] = NULL;
    CalcLights(lights, 0, 1, 0);
}
void GameCalcLight(void *lights) {
    CalcLights(lights, 1, 0, 0);
}
void CarCalcLight(void *lights) {
    CalcLights(lights, 1, 0, 1);
}
// Returns whether the progress differs from the one in the save data.
s32 is_game_progress_dirty(void) {
    u8 buffer[0x5360];

    game_progress_unscramble(memcard_game_data.scrambled, buffer);
    return memcmp(buffer, &game_progress, 0x5360) != 0;
}
s32 sync_game_progress_save(void) {
    u8 buffer[0x5360];
    u8 *scrambled;

    scrambled = memcard_game_data.scrambled;
    game_progress_unscramble(scrambled, buffer);
    if (memcmp(buffer, &game_progress, 0x5360) == 0) {
        return 0;
    }
#if VERSION == VERSION_PAL
    game_progress_extra->language = main_language;
#endif
    game_progress_scramble(&game_progress, scrambled);
    return 1;
}
// Reads the progress out of the save data.
void load_game_progress_from_save(void) {
    game_progress_unscramble(memcard_game_data.scrambled, (u8 *)&game_progress);
    game_progress_extra = &game_progress.extra;
#if VERSION == VERSION_PAL
    if (game_progress_extra->language != main_language) {
        main_set_language(game_progress_extra->language);
    }
#endif
    story_seen_chapters = 0xffff;
}
