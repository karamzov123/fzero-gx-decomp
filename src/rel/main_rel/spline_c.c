/* main_rel spline_c.c (original name unknown): fn_1_F75D8..fn_1_F79C8.
   Owns .text 0xF75D8..0xF7A20, .rodata 0x6E20..0x6E38 and .bss 0x7F050..0x7F0A0. */
#include "types.h"
#include "version.h"
#include "ppc_intrinsics.h"
extern void fn_1_F5D94(void *);
#include "rel/main_rel/globals.h"
#include "rel/main_rel/spline.h"

struct fn_1_F65A0_Arg0;
typedef struct SplineTimeEntry {
    u32 time0;
    u32 time1;
    char name[16];
    s16 unk18;
    u8 unk1A;
    u8 unk1B;
    u8 unk1C;
    u8 unk1D;
    u8 unk1E;
    u8 unk1F;
} SplineTimeEntry;

typedef struct SplineTimeTable {
    SplineTimeEntry entries[10];
    SplineTimeEntry best;
    s16 unk160;
    u8 unk162;
    u8 unk163;
    u8 unk164;
    u8 unk165;
    u8 unk166;
    u8 unk167;
    u8 unk168;
} SplineTimeTable;

extern void fn_1_F8918(u8 *, u8 *);
extern s32 memcmp(u8 *, Obj_1_bss_7F0C0 *, u32);
extern void fn_1_F85A0(Obj_1_bss_7F0C0 *, u8 *);
#if VERSION == VERSION_PAL
/* PAL keeps the menu language in the saved spline state. */
extern s32 lbl_801A66B4;
extern void rgn_fn_1_A08(s32 language);
#endif
extern u16 lbl_1_data_414[36];

#include "types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/light.h"
#include "psvec.h"

/* begin game/main_rel/light_types.h (deltawave784/fzgx, CC0) */
#ifndef GAME_MAIN_REL_LIGHT_TYPES_H
#define GAME_MAIN_REL_LIGHT_TYPES_H

// Types (and the externs that name them) of light.c, hoisted out of its prologue so that
// a block can compile standalone and under the prologue. Hand-owned (librarian).

typedef struct {
    u32 unk_0;
    u32 unk_4;
    u32 unk_8;
} Triple_80074D28;

#endif  // GAME_MAIN_REL_LIGHT_TYPES_H

/* end game/main_rel/light_types.h */

typedef struct {
    u8 r, g, b, a;
} LightColor_F75D8;

typedef struct {
    f32 x, y, z;
} LightVec_F75D8;

typedef struct {
    u32 dummy[16];
} LightObj_F75D8;

typedef struct {
    LightVec_F75D8 pos;       /* 0x00 */
    LightVec_F75D8 dir;       /* 0x0C */
    LightColor_F75D8 ambient; /* 0x18 */
    LightColor_F75D8 color;   /* 0x1C */
    s8 distFn;                /* 0x20 */
    u8 pad_21[3];
    f32 refDist;              /* 0x24 */
    f32 refBright;            /* 0x28 */
    s8 spotFn;                /* 0x2C */
    u8 pad_2D[3];
    f32 cutoff;               /* 0x30 */
} LightDesc_F75D8;

/* Per-player light overrides, read by fn_1_F75D8. Their writers are not in retail. */
s32 lbl_1_bss_7F050[4];
LightColor_F75D8 lbl_1_bss_7F060[4];
s32 lbl_1_bss_7F070[4];
LightColor_F75D8 lbl_1_bss_7F080[4];
s32 lbl_1_bss_7F090[4];

extern s32 fn_1_5910(void);
extern void fn_1_7BB80(LightObj_F75D8 *, s32);
extern void fn_1_7BCCC(Triple_80074D28 *);
extern void fn_1_7BD6C(s32);
extern void lbl_8006DAEC(void);
extern void lbl_8006D758(void);
extern void lbl_8006DCA4(void);
extern f32 lbl_8006D668(LightVec_F75D8 *);
extern void lbl_8006D5F0(LightVec_F75D8 *, LightVec_F75D8 *, f32);
extern void lbl_8006E1B0(void *, LightVec_F75D8 *);
extern void lbl_8006E1C0(LightVec_F75D8 *, LightVec_F75D8 *);
extern void GXInitLightColor(LightObj_F75D8 *, LightColor_F75D8 *);
extern void GXInitLightPos(LightObj_F75D8 *, f32, f32, f32);
extern void GXInitLightDir(LightObj_F75D8 *, f32, f32, f32);
extern void GXInitLightSpot(LightObj_F75D8 *, f32, s32);
extern void GXInitLightDistAttn(LightObj_F75D8 *, f32, f32, s32);
extern void fn_80074CF4(f32, f32, f32);
extern void lbl_8006DB30(void);

void fn_1_F75D8(LightDesc_F75D8 **lights, s32 useOverride, s32 mode, s32 unused) {
    s32 i;
    LightDesc_F75D8 **p;
    LightDesc_F75D8 *light;
    s32 idx;
    s32 lightId = 1;
    LightColor_F75D8 ambient;
    LightVec_F75D8 pos;
    LightVec_F75D8 dir;
    LightObj_F75D8 obj;

    lbl_8006DAEC();
    if (useOverride) {
        idx = fn_1_5910();
    } else {
        idx = 0;
    }
    if (mode) {
        lbl_8006D758();
    } else {
        lbl_8006DCA4();
    }

    p = lights;
    for (i = 0; i < 32; i++) {
        light = *p;
        if (light == NULL) {
            break;
        }
        if (i == 0) {
            if (useOverride && lbl_1_bss_7F050[idx] != 0) {
                ambient = lbl_1_bss_7F060[idx];
            } else {
                ambient = light->ambient;
            }
        }
        dir = light->dir;
        lbl_8006D668(&dir);
        if (light->distFn == 0 && light->spotFn == 0) {
            lbl_8006D5F0(&dir, &pos, -100000.0f);
            lbl_8006E1B0(&pos, &pos);
        } else {
            lbl_8006E1B0(light, &pos);
        }
        lbl_8006E1C0(&dir, &dir);
        if (useOverride && lbl_1_bss_7F070[idx] != 0) {
            LightColor_F75D8 color = lbl_1_bss_7F080[idx];
            GXInitLightColor(&obj, &color);
        } else {
            LightColor_F75D8 color = light->color;
            GXInitLightColor(&obj, &color);
        }
        GXInitLightPos(&obj, pos.x, pos.y, pos.z);
        GXInitLightDir(&obj, dir.x, dir.y, dir.z);
        GXInitLightSpot(&obj, light->cutoff, light->spotFn);
        GXInitLightDistAttn(&obj, light->refDist, light->refBright, light->distFn);
        fn_1_7BB80(&obj, lightId++);
        if (i == 0) {
            psvec_scale(&dir, -1.0f, &dir);
            fn_1_7BCCC((Triple_80074D28 *)&dir);
        }
        p++;
    }

    fn_1_7BD6C(1);
    fn_80074CF4(ambient.r / 255.0f, ambient.g / 255.0f, ambient.b / 255.0f);
    lbl_8006DB30();
}
void fn_1_F7870(u32 value) {
    u32 values[2];

    values[0] = value;
    values[1] = 0;
    fn_1_F75D8((LightDesc_F75D8 **)values, 0, 1, 0);
}
void fn_1_F78AC(void *arg0) {
    fn_1_F75D8(arg0, 1, 0, 0);
}
void fn_1_F78D8(void *arg0) {
    fn_1_F75D8(arg0, 1, 0, 1);
}
// Builds the spline workspace and reports whether its serialized data is valid.
s32 fn_1_F7904(void) {
    u8 buffer[0x5360];

    fn_1_F8918(&lbl_1_bss_718E0.pad_1A2[0x1e], buffer);
    return memcmp(buffer, &lbl_1_bss_7F0C0, 0x5360) != 0;
}
s32 fn_1_F7954(void) {
    u8 buffer[0x5360];
    u8 *workspace;

    workspace = (u8 *)&lbl_1_bss_718E0 + 0x1c0;
    fn_1_F8918(workspace, buffer);
    if (memcmp(buffer, &lbl_1_bss_7F0C0, 0x5360) == 0) {
        return 0;
    }
#if VERSION == VERSION_PAL
    ((u8 *)lbl_1_bss_84420)[0x86] = lbl_801A66B4;
#endif
    fn_1_F85A0(&lbl_1_bss_7F0C0, workspace);
    return 1;
}
// Initialize spline data and publish the active spline region.
void fn_1_F79C8(void) {
    fn_1_F8918(&lbl_1_bss_718E0.pad_1A2[0x1e], (u8 *)&lbl_1_bss_7F0C0);
    lbl_1_bss_84420 = (u32)((u8 *)&lbl_1_bss_7F0C0 + 0x4b5c);
#if VERSION == VERSION_PAL
    if (((u8 *)lbl_1_bss_84420)[0x86] != lbl_801A66B4) {
        rgn_fn_1_A08(((u8 *)lbl_1_bss_84420)[0x86]);
    }
#endif
    lbl_1_data_414[0] = 0xffff;
}
