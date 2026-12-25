/* Materials: turns model materials and texture layers into TEV, texture-matrix and lighting state. */
#include "dolphin/gx/GXEnum.h"
#include "dolphin/gx/GXInternal.h"
#include "dol/av.h"
#include "types.h"
#include "dolphin/gx/GXFunc.h"
#include "dolphin/os/OSCache.h"
#include "dol/mathutil.h"
#include "msl/string.h"
#include "mathutil_lc.h"
#include "mathutil_mtxA_set_translate_at.h"
#include "psvec_set_xyz.h"
#include "ppc_intrinsics.h"
#include "game/vec3.h"
#include "dol/av_material.h"
#include "dol/gx_state_cache.h"


GXTexObj av_material_refraction_screen_tex;
f32 av_material_tex_mtx0[3][4];
f32 av_material_tex_mtx[3][3][4];
s32 av_material_tex_mtx_set[4]; /* the fourth word is never accessed */
f32 av_material_ambient_color[4];
Vec3 av_material_eye;
Vec3 av_material_specular_light_dir;
GXTexObj av_material_refraction_offset_tex;
f32 av_material_unit_z_mtx[3][4];
u8 av_material_step_texels[0x40] __attribute__((aligned(32)));
GXTexObj av_material_step_tex;
u8 av_material_refraction_offset_texels[0x4000] __attribute__((aligned(32)));
AvMaterialState av_material_state;

s32 av_material_mul_color_set;
s32 av_material_add_color_set;
GXStateColor av_material_mul_color;
GXStateColor av_material_add_color;
s32 av_material_tex_mtx0_set;
s32 av_material_light_mask;
f32 av_material_specular_scale_r;
f32 av_material_specular_scale_g;
f32 av_material_specular_scale_b;
s32 av_material_specular_attn_off;
s32 av_material_blend_override_source;
s32 av_material_blend_override_dest;
s32 av_material_texture_disabled;
u32 av_material_refraction_enabled;
GXStateColor av_material_refraction_color;
f32 av_material_refraction_scale;
s32 av_material_fixed_eye_enabled;
s32 av_material_lit_sphere_enabled;
AvMaterialCallback av_material_callback;

#include "mathutil_data.h"

/* the AvTexture.flags that make a layer other than a plain texture */
#define AV_TEX_KIND 0x50A003

void av_material_set_blend_mode(AvMaterial *material);
void av_material_load_specular_mtxs(void);
void av_material_append_untextured_stage(AvMaterial *material, AvTevState *tev, AvTevInput *input);
void av_material_set_lit_channels(AvMaterial *material);
void av_material_set_unlit_color(AvMaterial *material, AvTevInput *input);
void av_material_update_specular_color(AvMaterial *material);
void av_material_setup_mul_color_stage(s32 stage);
void av_material_setup_add_color_stage(s32 stage);
s32 av_material_append_texture_layers(AvMaterial *material, AvTevState *tev, AvTexture *textures, AvTevInput *input);

/* LOST CODE (docs/LOST_CODE.md): a function that cleared this file's state is gone. Only the order it gave .bss and
 * the pool is left.
 * STRIPPED-FUNCTION STAND-IN, not original code: MWCC lays .bss out in first-access order and the literal
 * pool in first-use order. Retail's .bss starts with av_material_refraction_screen_tex and puts av_material_eye before av_material_specular_light_dir, and
 * its pool starts with 0.0f and 255.0f, although no function left in the TU touches them in that order: the
 * linker stripped the code that did. This uncalled stub stands in for it and is stripped the same way.
 * av_material_refraction_enabled, av_material_refraction_color, av_material_refraction_scale and av_material_fixed_eye_enabled are read but never set apart from their defaults in
 * av_material_init: the linker removed setters. F-Zero AX (GFZJ8P Rev C, main.dol) has the same functions in this file,
 * the same pool order and no setter either.
 * Tried: -inline deferred with the file reversed gives every function and the .bss order without the stub, but not
 * the pool, which then starts with the white colour of av_material_init and 1.0f (retail: 0.0f, 255.0f, 1.0f). */
static void avmaterial_stripped_layout(void) {
    memset(&av_material_refraction_screen_tex, 0, 0);
    memset(av_material_tex_mtx0, 0, 0);
    memset(av_material_tex_mtx, 0, 0);
    memset(av_material_tex_mtx_set, 0, 0);
    memset(av_material_ambient_color, 0, 0);
    memset(&av_material_eye, 0, 0);
    mathutil_mtxA_scale_uniform(0.0f);
    mathutil_mtxA_scale_uniform(255.0f);
}

void av_material_set_tex_mtx(s32 index, void *matrix) {
    if (index == 0) {
        if (matrix != 0) {
            mathutil_mtx_copy(matrix, av_material_tex_mtx0);
            av_material_tex_mtx0_set = 1;
        } else {
            av_material_tex_mtx0_set = 0;
        }
    } else {
        if (matrix != 0) {
            mathutil_mtx_copy(matrix, av_material_tex_mtx[index - 1]);
            av_material_tex_mtx_set[(s32)(index - 1)] = 1;
        } else {
            av_material_tex_mtx_set[(s32)(index - 1)] = 0;
        }
    }
}

void av_material_set_blend_override(s32 source, s32 dest) {
    av_material_blend_override_source = source;
    av_material_blend_override_dest = dest;
}

void av_material_reset_blend_override(void) {
    av_material_blend_override_source = -1;
    av_material_blend_override_dest = -1;
}

AvMaterialCallback av_material_set_callback(AvMaterialCallback callback) {
    AvMaterialCallback previous = av_material_callback;

    av_material_callback = callback;
    return previous;
}

void av_material_set_mul_color(f32 r, f32 g, f32 b, f32 a) {
    if (1.0f != r || 1.0f != g || 1.0f != b || 1.0f != a) {
        av_material_mul_color_set = 1;
        av_material_mul_color.r = 255.0f * r;
        av_material_mul_color.g = 255.0f * g;
        av_material_mul_color.b = 255.0f * b;
        av_material_mul_color.a = 255.0f * a;
    } else {
        av_material_mul_color_set = 0;
        av_material_mul_color.r = 0xFF;
        av_material_mul_color.g = 0xFF;
        av_material_mul_color.b = 0xFF;
        av_material_mul_color.a = 0xFF;
    }
}

void av_material_set_mul_color_u8(GXStateColor *color) {
    if (color->r != 0xFF || color->g != 0xFF || color->b != 0xFF || color->a != 0xFF) {
        av_material_mul_color_set = 1;
        av_material_mul_color.r = color->r;
        av_material_mul_color.g = color->g;
        av_material_mul_color.b = color->b;
        av_material_mul_color.a = color->a;
    } else {
        av_material_mul_color_set = 0;
        av_material_mul_color.r = 0xFF;
        av_material_mul_color.g = 0xFF;
        av_material_mul_color.b = 0xFF;
        av_material_mul_color.a = 0xFF;
    }
}

void av_material_set_add_color(f32 r, f32 g, f32 b, f32 a) {
    if (0.0f != r || 0.0f != g || 0.0f != b || 0.0f != a) {
        av_material_add_color_set = 1;
        av_material_add_color.r = 255.0f * r;
        av_material_add_color.g = 255.0f * g;
        av_material_add_color.b = 255.0f * b;
        av_material_add_color.a = 255.0f * a;
    } else {
        av_material_add_color_set = 0;
        av_material_add_color.r = 0;
        av_material_add_color.g = 0;
        av_material_add_color.b = 0;
        av_material_add_color.a = 0;
    }
}

void av_material_set_add_color_u8(GXStateColor *color) {
    if (color->r || color->g || color->b || color->a) {
        av_material_add_color_set = 1;
        av_material_add_color.r = color->r;
        av_material_add_color.g = color->g;
        av_material_add_color.b = color->b;
        av_material_add_color.a = color->a;
    } else {
        av_material_add_color_set = 0;
        av_material_add_color.r = 0;
        av_material_add_color.g = 0;
        av_material_add_color.b = 0;
        av_material_add_color.a = 0;
    }
}

void av_material_set_ambient_color(f32 r, f32 g, f32 b) {
    av_material_ambient_color[0] = r;
    av_material_ambient_color[1] = g;
    av_material_ambient_color[2] = b;
}

s32 av_material_set_light_mask(s32 lights) {
    s32 previous = av_material_light_mask;

    av_material_light_mask = lights;
    return previous;
}

void av_material_set_specular_attn(s32 enable) {
    av_material_specular_attn_off = enable == 0;
}

void av_material_set_specular_light_dir(Vec3 *direction) {
    av_material_specular_light_dir = *direction;
    mathutil_vec_normalize_len(&av_material_specular_light_dir);
}

void av_material_set_specular_scale(f32 r, f32 g, f32 b) {
    av_material_specular_scale_r = r;
    av_material_specular_scale_g = g;
    av_material_specular_scale_b = b;
}

void av_material_set_texture_enable(s32 enable) {
    av_material_texture_disabled = enable == 0;
}

void av_material_append_refraction_stage(AvMaterial *material, AvTevState *tev, AvTevInput *input) {
    f32 scale;
    f32 indirect[2][3];

    if (av_material_refraction_enabled != 0) {
        mathutil_mtxA_push();
        GXLoadTexMtxImm(av_system_mathutil_data->mtxA, GX_TEXMTX0, GX_MTX3x4);
        av_system_mathutil_data->mtxA[2][0] = 0.0f;
        av_system_mathutil_data->mtxA[2][1] = 0.0f;
        av_system_mathutil_data->mtxA[2][2] = 0.0f;
        mathutil_mtxA_set_translate_at(mathutilData->mtxA[0], 1.0f, 0.0f, 0.0f);
        GXLoadTexMtxImm(av_system_mathutil_data->mtxA, GX_TEXMTX5, GX_MTX3x4);
        mathutil_mtxA_from_identity();
        av_system_mathutil_data->mtxA[0][0] = 0.5f * -gxutil_projection[1];
        av_system_mathutil_data->mtxA[1][1] = 0.5f * gxutil_projection[3];
        av_system_mathutil_data->mtxA[0][2] = 0.5f;
        av_system_mathutil_data->mtxA[1][2] = 0.5f;
        GXLoadTexMtxImm(av_system_mathutil_data->mtxA, GX_PTTEXMTX4, GX_MTX3x4);
        mathutil_mtxA_from_identity();
        av_system_mathutil_data->mtxA[0][0] = 0.5f;
        av_system_mathutil_data->mtxA[1][1] = 0.5f;
        av_system_mathutil_data->mtxA[0][2] = 0.5f;
        av_system_mathutil_data->mtxA[1][2] = 0.5f;
        GXLoadTexMtxImm(av_system_mathutil_data->mtxA, GX_PTTEXMTX3, GX_MTX3x4);
        mathutil_mtxA_pop();
        gx_cache_load_tex_obj(&av_material_refraction_offset_tex, tev->map);
        gx_cache_set_ind_tex_order(tev->indStage, tev->coord, tev->map);
        gx_cache_set_tex_coord_gen2(tev->coord, GX_TG_MTX3x4, GX_TG_NRM, GX_TEXMTX5, 0, GX_PTTEXMTX3);
        scale = av_material_refraction_scale;
        indirect[0][0] = 0.0f;
        indirect[0][1] = 0.0f;
        indirect[0][2] = 0.5f * -(material->refractionScale * scale);
        indirect[1][0] = 0.0f;
        indirect[1][1] = 0.5f * (material->refractionScale * scale);
        indirect[1][2] = 0.0f;
        gx_cache_set_ind_tex_mtx(GX_ITM_0, indirect, 1);
        gx_cache_set_tev_indirect(tev->stage, tev->indStage, GX_ITF_8, GX_ITB_STU, GX_ITM_0, GX_ITW_OFF, GX_ITW_OFF, 0, 0, GX_ITBA_OFF);
        tev->indStage++;
        tev->coord++;
        tev->map++;
        gx_cache_load_tex_obj(&av_material_refraction_screen_tex, tev->map);
        gx_cache_set_tex_coord_gen2(tev->coord, GX_TG_MTX3x4, GX_TG_POS, GX_TEXMTX0, 0, GX_PTTEXMTX4);
        gx_cache_set_tev_kcolor(GX_KCOLOR1, av_material_refraction_color);
        gx_cache_set_tev_kcolor_sel(tev->stage, GX_TEV_KCSEL_K1);
        gx_cache_set_tev_swap_mode(tev->stage, GX_TEV_SWAP0, GX_TEV_SWAP0);
        gx_cache_set_tev_order(tev->stage, tev->coord, tev->map, GX_COLOR0A0);
        gx_cache_set_tev_color_in(tev->stage, GX_CC_CPREV, GX_CC_TEXC, GX_CC_KONST, GX_CC_ZERO);
        gx_cache_set_tev_color_op(tev->stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
        gx_cache_set_tev_alpha_in(tev->stage, GX_CA_APREV, GX_CA_KONST, GX_CA_KONST, GX_CA_ZERO);
        gx_cache_set_tev_alpha_op(tev->stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
        tev->stage++;
        tev->coord++;
        tev->map++;
    }
}

void av_material_set_chan_colors(AvMaterial *material) {
    GXStateColor color;
    GXStateColor ambient;
    s32 useMaterial = 0;
    s32 useAmbient = 0;
    f32 alpha;
    f32 r, g, b;

    if (material->flags & AV_MAT_OWN_COLORS) {
        useAmbient = 1;
        useMaterial = 1;
    } else if (material->flags & AV_MAT_UNTEXTURED) {
        useMaterial = 1;
    }
    alpha = av_material_ambient_color[3];
    if (useAmbient) {
        r = material->ambient.r;
        g = material->ambient.g;
        b = material->ambient.b;
    } else {
        r = 255.0f;
        g = r;
        b = r;
    }
    ambient.a = 255.0f * alpha;
    ambient.r = r * av_material_ambient_color[0];
    ambient.g = g * av_material_ambient_color[1];
    ambient.b = b * av_material_ambient_color[2];
    gxutil_set_amb_color0(ambient);
    if (useMaterial) {
        color.r = material->material.r;
        color.g = material->material.g;
        color.b = material->material.b;
    } else {
        color.r = 0xFF;
        color.g = 0xFF;
        color.b = 0xFF;
    }
    color.a = alpha * material->alpha;
    gxutil_set_mat_color0(color);
}

/* REVIEW NOTE: the vec_set_xyz call is inferred; AX does not show it. With plain stores the registers of its three
 * constants change. */
void av_material_init(void) {
    GXStateColor black = {0, 0, 0, 0};
    GXStateColor white = {255, 255, 255, 255};
    Vec3 up;
    s32 tileT, tileS, row, column;
    s32 tile, s, n;
    s32 offset;
    u8 *texel;

    av_material_ambient_color[0] = av_material_ambient_color[1] = av_material_ambient_color[2] = 1.0f;
    av_material_light_mask = 1;
    av_material_tex_mtx0_set = 0;
    av_material_tex_mtx_set[0] = 0;
    av_material_tex_mtx_set[1] = 0;
    av_material_tex_mtx_set[2] = 0;
    mathutil_mtxA_from_translate_xyz(0.0f, 0.0f, 1.0f);
    mathutil_mtxA_to_mtx(av_material_unit_z_mtx);
    GXLoadTexMtxImm(av_material_unit_z_mtx, GX_TEXMTX1, GX_MTX3x4);

    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    av_material_blend_override_source = -1;
    av_material_blend_override_dest = -1;
    av_material_specular_light_dir = up;
    mathutil_vec_normalize_len(&av_material_specular_light_dir);

    av_material_specular_scale_r = 1.0f;
    av_material_specular_scale_g = 1.0f;
    av_material_specular_scale_b = 1.0f;
    av_material_specular_attn_off = 1;
    av_material_fixed_eye_enabled = 0;
    vec_set_xyz(&av_material_eye, 0.0f, 0.0f, -1.0f);

    memset(av_material_step_texels, 0xFF, 0x20);
    memset(av_material_step_texels + 0x20, 0, 0x20);
    DCFlushRange(av_material_step_texels, sizeof(av_material_step_texels));
    GXInitTexObj(&av_material_step_tex, av_material_step_texels, 16, 4, GX_TF_I8, GX_CLAMP, GX_CLAMP, 0);
    GXInitTexObjLOD(&av_material_step_tex, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, 0, 0, GX_ANISO_1);

    /* 64x64 RGBA8 in 4x4 texel tiles: an AR block, then a GB block holding the texel's own position. */
    for (tileT = 0; tileT < 16; tileT++) {
        for (tileS = 0; tileS < 16; tileS++) {
            tile = tileT * 16 + tileS;
            for (row = 0; row < 4; row++) {
                for (column = 0; column < 4; column++) {
                    s = tileS * 4 + column;
                    n = row * 4 + column;
                    offset = tile * 64 + n * 2;
                    texel = av_material_refraction_offset_texels + offset;
                    texel[0] = 0;
                    texel[1] = 0;
                    texel[32] = (s & 0x3F) << 2;
                    texel[33] = (tileT * 4 + row) << 2;
                }
            }
        }
    }
    DCFlushRange(av_material_refraction_offset_texels, sizeof(av_material_refraction_offset_texels));
    GXInitTexObj(&av_material_refraction_offset_tex, av_material_refraction_offset_texels, 64, 64, GX_TF_RGBA8, GX_MIRROR, GX_MIRROR, 0);
    GXInitTexObjLOD(&av_material_refraction_offset_tex, GX_LIN_MIP_NEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, 0, 0, GX_ANISO_1);

    av_material_refraction_enabled = 0;
    av_material_refraction_color = white;
    av_material_refraction_scale = 1.0f;
    gx_cache_set_blend_mode(GX_BM_NONE, GX_BL_ONE, GX_BL_ZERO, GX_LO_CLEAR);
    gx_cache_set_tev_swap_mode_table(GX_TEV_SWAP0, GX_CH_RED, GX_CH_GREEN, GX_CH_BLUE, GX_CH_ALPHA);
    gx_cache_set_tev_swap_mode_table(GX_TEV_SWAP1, GX_CH_RED, GX_CH_GREEN, GX_CH_BLUE, GX_CH_RED);
    gx_cache_set_tev_swap_mode_table(GX_TEV_SWAP2, GX_CH_RED, GX_CH_GREEN, GX_CH_BLUE, GX_CH_GREEN);
    gx_cache_set_tev_swap_mode_table(GX_TEV_SWAP3, GX_CH_RED, GX_CH_GREEN, GX_CH_BLUE, GX_CH_BLUE);
    gx_cache_set_tev_kcolor(GX_KCOLOR0, black);
    gx_cache_set_tev_kcolor(GX_KCOLOR1, black);
    gx_cache_set_tev_kcolor(GX_KCOLOR2, black);
    gx_cache_set_tev_kcolor(GX_KCOLOR3, black);
    av_material_callback = 0;
    av_material_texture_disabled = 0;
    av_material_lit_sphere_enabled = 0;
}

void av_material_begin_model(AvModel *model, AvMaterial *material) {
    s32 i;

    av_material_state.first = 1;
    if (model->flags & AV_MODEL_CPU_VERTICES) {
        material = (AvMaterial *)((u8 *)material + sizeof(AvSkinList));
    }
    if (av_material_tex_mtx0_set != 0) {
        GXLoadTexMtxImm(av_material_tex_mtx0, GX_TEXMTX2, GX_MTX3x4);
    } else {
        GXLoadTexMtxImm(av_material_unit_z_mtx, GX_TEXMTX2, GX_MTX3x4);
    }
    for (i = 0; i < 3; i++) {
        if (av_material_tex_mtx_set[i] != 0) {
            GXLoadTexMtxImm(av_material_tex_mtx[i], 51 + i * 3, GX_MTX3x4);
        } else {
            GXLoadTexMtxImm(av_material_unit_z_mtx, 51 + i * 3, GX_MTX3x4);
        }
    }
    av_material_set_chan_colors(material);
    av_material_state.specular = material->specular;
    av_material_state.lighting = 0;
    av_material_state.color = AV_COLOR_ZERO;
    av_material_state.alpha = AV_ALPHA_ZERO;
    av_material_state.unread_byte_03 = -1;
    av_material_state.unread_byte_04 = -1;
    av_material_state.unread_byte_05 = -1;
    av_material_state.multiplyStage = 16;
    av_material_state.addStage = 16;
    if (av_material_mul_color_set != 0) {
        gx_cache_set_tev_kcolor(GX_KCOLOR2, av_material_mul_color);
    }
    if (av_material_add_color_set != 0) {
        gx_cache_set_tev_kcolor(GX_KCOLOR3, av_material_add_color);
    }
    av_material_state.blendSource = 4;
    av_material_state.blendDest = 5;
    if (material->flags & AV_MAT_BLEND_SOURCE) {
        av_material_state.blendSource = material->blend & 0xF;
    }
    if (material->flags & AV_MAT_BLEND_DEST) {
        av_material_state.blendDest = (material->blend >> 4) & 0xF;
    }
    gx_cache_set_blend_mode(GX_BM_BLEND, av_material_state.blendSource, av_material_state.blendDest, GX_LO_CLEAR);
    av_material_state.textureCount = -1;
    av_material_state.layerFlags[0] = -1;
    av_material_state.layerFlags[1] = -1;
    av_material_state.layerFlags[2] = -1;
    av_material_state.layerFlags[3] = -1;
    av_material_state.layerTexture[0] = 0xFFFF;
    av_material_state.layerTexture[1] = 0xFFFF;
    av_material_state.layerTexture[2] = 0xFFFF;
    av_material_state.normalMatrixLoaded = 0;
    av_material_state.sphereMatrixLoaded = 0;
    av_material_state.highlightLoaded = 0;
    av_material_state.cleared_word = 0;
    av_material_state.specularLoaded = 0;
    if (av_material_fixed_eye_enabled != 0) {
        mathutil_mtxA_tf_point(&model->center, &av_material_state.eye);
        av_material_state.eye.z -= model->radius;
    } else {
        av_material_state.eye = av_material_eye;
    }
    mathutil_vec_normalize_len(&av_material_state.eye);
}

void av_material_setup(AvMaterial *material, AvTexture *textures) {
    AvTevState tev;
    AvMaterialCall call;
    AvTevInput input;

    tev.texMtx = 30;
    tev.map = 0;
    tev.postMtx = 64;
    tev.indMtx = 0;
    tev.stage = 0;
    tev.coord = 0;
    tev.indStage = 0;
    tev.indTexMtxId = 1;
    tev.cleared_word = 0;
    tev.map = 1;
    tev.texMtx = 45;
    tev.postMtx = 76;
    tev.indMtx = 4;
    av_material_update_specular_color(material);
    if ((material->flags & AV_MAT_UNLIT) == 0) {
        av_material_set_chan_colors(material);
    }
    gxutil_set_material_fog_enable(((material->flags >> 2) & 1) ^ 1);
    input.color = AV_COLOR_RASTER;
    input.alpha = AV_ALPHA_RASTER;
    input.colorMode = 0;
    input.alphaMode = 0;
    input.colorChanged = 0;
    input.alphaChanged = 0;
    if ((material->flags & AV_MAT_UNLIT) != 0) {
        av_material_set_unlit_color(material, &input);
    } else {
        av_material_set_lit_channels(material);
    }
    if (av_material_state.color != input.color) {
        av_material_state.color = input.color;
        input.colorChanged = 1;
    }
    if (av_material_state.alpha != input.alpha) {
        av_material_state.alpha = input.alpha;
        input.alphaChanged = 1;
    }
    if ((material->flags & AV_MAT_UNTEXTURED) != 0 || av_material_texture_disabled != 0) {
        av_material_append_untextured_stage(material, &tev, &input);
    } else {
        gxutil_set_vtx_attr_fmt(GX_VTXFMT0, GX_VA_NRM, GX_NRM_XYZ, GX_F32, 0);
        if (av_material_append_texture_layers(material, &tev, textures, &input) == 0) {
            av_material_append_untextured_stage(material, &tev, &input);
        }
    }
    if ((material->flags & AV_MAT_REFRACTION) != 0) {
        av_material_append_refraction_stage(material, &tev, &input);
    }
    if (av_material_callback != 0) {
        call.first = av_material_state.first;
        call.material = material;
        call.textures = textures;
        call.tev = tev;
        av_material_callback(&call);
        tev = call.tev;
    }
    if (av_material_mul_color_set != 0) {
        if (av_material_state.multiplyStage != tev.stage) {
            av_material_state.multiplyStage = tev.stage;
            av_material_setup_mul_color_stage(tev.stage);
        }
        tev.stage++;
    }
    if (av_material_add_color_set != 0) {
        if (av_material_state.addStage != tev.stage) {
            av_material_state.multiplyStage = tev.stage;
            av_material_setup_add_color_stage(tev.stage);
        }
        tev.stage++;
    }
    gx_cache_set_num_chans(1);
    gx_cache_set_num_tev_stages(tev.stage);
    gx_cache_set_num_tex_gens(tev.coord);
    gx_cache_set_num_ind_stages(tev.indStage);
    av_material_set_blend_mode(material);
    av_material_state.first = 0;
    if ((material->flags & AV_MAT_UNTEXTURED) != 0) {
        av_material_state.textureCount = 0;
    } else {
        av_material_state.textureCount = material->textureCount;
    }
}

void av_material_set_blend_mode(AvMaterial *material) {
    s32 source = 4;
    s32 dest = 5;

    if (av_material_blend_override_source == -1) {
        if ((material->flags & AV_MAT_BLEND_SOURCE) != 0) {
            source = material->blend & 0xF;
        }
    } else {
        source = av_material_blend_override_source;
    }
    if (av_material_blend_override_dest == -1) {
        if ((material->flags & AV_MAT_BLEND_DEST) != 0) {
            dest = (material->blend >> 4) & 0xF;
        }
    } else {
        dest = av_material_blend_override_dest;
    }
    if (av_material_state.blendSource != source || av_material_state.blendDest != dest) {
        gx_cache_set_blend_mode(GX_BM_BLEND, source, dest, GX_LO_CLEAR);
        av_material_state.blendSource = source;
        av_material_state.blendDest = dest;
    }
}

void av_material_append_texture_stage(AvTevState *tev, AvTevInput *input) {
    gx_cache_set_tev_direct(tev->stage);
    gx_cache_set_tev_swap_mode(tev->stage, GX_TEV_SWAP0, GX_TEV_SWAP0);
    gx_cache_set_tev_order(tev->stage, tev->coord, tev->map, GX_COLOR0A0);
    switch (input->colorMode) {
    case 1:
        gx_cache_set_tev_color_in(tev->stage, GX_CC_ZERO, GX_CC_TEXC, GX_CC_ONE, input->color);
        gx_cache_set_tev_color_op(tev->stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
        break;
    case 2:
        gx_cache_set_tev_color_in(tev->stage, GX_CC_ZERO, GX_CC_TEXC, GX_CC_ONE, input->color);
        gx_cache_set_tev_color_op(tev->stage, GX_TEV_SUB, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
        break;
    case 0:
        gx_cache_set_tev_color_in(tev->stage, GX_CC_ZERO, GX_CC_TEXC, input->color, GX_CC_ZERO);
        gx_cache_set_tev_color_op(tev->stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
        break;
    case 4:
        gx_cache_set_tev_color_in(tev->stage, GX_CC_ZERO, GX_CC_TEXC, GX_CC_RASC, GX_CC_ZERO);
        gx_cache_set_tev_color_op(tev->stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVREG2);
        gx_cache_set_tev_alpha_in(tev->stage, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, input->alpha);
        gx_cache_set_tev_alpha_op(tev->stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
        tev->stage++;
        gx_cache_set_tev_direct(tev->stage);
        gx_cache_set_tev_swap_mode(tev->stage, GX_TEV_SWAP0, GX_TEV_SWAP0);
        gx_cache_set_tev_order(tev->stage, tev->coord, tev->map, GX_COLOR_NULL);
        gx_cache_set_tev_color_in(tev->stage, input->color, GX_CC_C2, GX_CC_TEXA, GX_CC_ZERO);
        gx_cache_set_tev_color_op(tev->stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
        break;
    case 3:
        gx_cache_set_tev_color_in(tev->stage, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, input->color);
        gx_cache_set_tev_color_op(tev->stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
        break;
    }
    switch (input->alphaMode) {
    case 1:
        gx_cache_set_tev_alpha_in(tev->stage, GX_CA_TEXA, GX_CA_ZERO, GX_CA_ZERO, input->alpha);
        gx_cache_set_tev_alpha_op(tev->stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
        break;
    case 2:
        gx_cache_set_tev_alpha_in(tev->stage, GX_CA_TEXA, GX_CA_ZERO, GX_CA_ZERO, input->alpha);
        gx_cache_set_tev_alpha_op(tev->stage, GX_TEV_SUB, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
        break;
    case 0:
        gx_cache_set_tev_alpha_in(tev->stage, GX_CA_ZERO, GX_CA_TEXA, input->alpha, GX_CA_ZERO);
        gx_cache_set_tev_alpha_op(tev->stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
        break;
    case 4:
        gx_cache_set_tev_alpha_in(tev->stage, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_TEXA);
        gx_cache_set_tev_alpha_op(tev->stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
        break;
    case 5:
        gx_cache_set_tev_kalpha_sel(tev->stage, GX_TEV_KASEL_1);
        gx_cache_set_tev_alpha_in(tev->stage, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
        gx_cache_set_tev_alpha_op(tev->stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
        break;
    case 3:
        gx_cache_set_tev_alpha_in(tev->stage, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, input->alpha);
        gx_cache_set_tev_alpha_op(tev->stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
        break;
    }
    tev->stage++;
    tev->coord++;
}

#define LoadNormalMatrix() \
    mathutil_mtxA_push(); \
    av_system_mathutil_data->mtxA[0][3] = 0.0f; \
    av_system_mathutil_data->mtxA[1][3] = 0.0f; \
    av_system_mathutil_data->mtxA[2][3] = 0.0f; \
    GXLoadTexMtxImm(av_system_mathutil_data->mtxA, GX_TEXMTX0, GX_MTX3x4); \
    mathutil_mtxA_pop(); \
    av_material_state.normalMatrixLoaded = 1

/* Maps a view direction in matrix A to sphere-map coordinates. */
#define SetSphereRows() \
    av_system_mathutil_data->mtxA[0][3] = 0.5f; \
    av_system_mathutil_data->mtxA[1][0] *= -1.0f; \
    av_system_mathutil_data->mtxA[1][1] *= -1.0f; \
    av_system_mathutil_data->mtxA[1][2] *= -1.0f; \
    av_system_mathutil_data->mtxA[1][3] = 0.5f; \
    av_system_mathutil_data->mtxA[2][0] = 0.0f; \
    av_system_mathutil_data->mtxA[2][1] = 0.0f; \
    av_system_mathutil_data->mtxA[2][2] = 0.0f; \
    av_system_mathutil_data->mtxA[2][3] = 1.0f; \
    mathutil_mtxA_scale_uniform(0.5f)

#define SetSphereMatrix() \
    SetSphereRows(); \
    GXLoadTexMtxImm(av_system_mathutil_data->mtxA, GX_PTTEXMTX0, GX_MTX3x4); \
    mathutil_mtxA_pop()

static inline void AlphaLayer(AvTevState *tev, AvTevInput *input, u32 flags, s32 source) {
    gx_cache_set_tev_direct(tev->stage);
    switch (flags & AV_TEX_ALPHA_FROM) {
    case AV_TEX_ALPHA_FROM_GREEN:
        gx_cache_set_tev_swap_mode_table(GX_TEV_SWAP2, GX_CH_RED, GX_CH_GREEN, GX_CH_BLUE, GX_CH_GREEN);
        gx_cache_set_tev_swap_mode(tev->stage, GX_TEV_SWAP0, GX_TEV_SWAP2);
        break;
    case AV_TEX_ALPHA_FROM_BLUE:
        gx_cache_set_tev_swap_mode_table(GX_TEV_SWAP2, GX_CH_RED, GX_CH_GREEN, GX_CH_BLUE, GX_CH_BLUE);
        gx_cache_set_tev_swap_mode(tev->stage, GX_TEV_SWAP0, GX_TEV_SWAP2);
        break;
    case AV_TEX_ALPHA_FROM_ALPHA:
        gx_cache_set_tev_swap_mode_table(GX_TEV_SWAP2, GX_CH_RED, GX_CH_GREEN, GX_CH_BLUE, GX_CH_ALPHA);
        gx_cache_set_tev_swap_mode(tev->stage, GX_TEV_SWAP0, GX_TEV_SWAP2);
        break;
    default:
        gx_cache_set_tev_swap_mode(tev->stage, GX_TEV_SWAP0, GX_TEV_SWAP1);
        break;
    }
    if (flags & AV_TEX_MATRIX) {
        gx_cache_set_tex_coord_gen2(tev->coord, GX_TG_MTX2x4, source, GX_TEXMTX2, 0, GX_PTIDENTITY);
    } else {
        gx_cache_set_tex_coord_gen2(tev->coord, GX_TG_MTX2x4, source, GX_IDENTITY, 0, GX_PTIDENTITY);
    }
    gx_cache_set_tev_order(tev->stage, tev->coord, tev->map, GX_COLOR0A0);
    gx_cache_set_tev_color_in(tev->stage, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, input->color);
    gx_cache_set_tev_color_op(tev->stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
    gx_cache_set_tev_alpha_in(tev->stage, GX_CA_ZERO, GX_CA_TEXA, input->alpha, GX_CA_ZERO);
    gx_cache_set_tev_alpha_op(tev->stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
    tev->stage++;
    tev->coord++;
}

static inline void BumpLayer(AvTevState *tev, AvTevInput *input, s32 source) {
    s32 bump = tev->coord + 12;

    gxutil_set_vtx_attr_fmt(GX_VTXFMT0, GX_VA_NBT, GX_TEX_ST, GX_F32, 0);
    gx_cache_set_tev_direct(tev->stage);
    gx_cache_set_tex_coord_gen2(tev->coord, GX_TG_MTX2x4, source, GX_IDENTITY, 0, GX_PTIDENTITY);
    gx_cache_set_tev_order(tev->stage, tev->coord, tev->map, GX_COLOR0A0);
    gx_cache_set_tev_swap_mode(tev->stage, GX_TEV_SWAP0, GX_TEV_SWAP0);
    gx_cache_set_tev_color_in(tev->stage, GX_CC_TEXC, GX_CC_ZERO, GX_CC_ZERO, input->color);
    gx_cache_set_tev_color_op(tev->stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 0, GX_TEVPREV);
    gx_cache_set_tev_alpha_in(tev->stage, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, input->alpha);
    gx_cache_set_tev_alpha_op(tev->stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
    tev->stage++;
    tev->coord++;
    gx_cache_set_tev_direct(tev->stage);
    gx_cache_set_tex_coord_gen2(tev->coord, GX_TG_BUMP0, bump, GX_IDENTITY, 0, GX_PTIDENTITY);
    gx_cache_set_tev_order(tev->stage, tev->coord, tev->map, GX_COLOR_NULL);
    gx_cache_set_tev_swap_mode(tev->stage, GX_TEV_SWAP0, GX_TEV_SWAP0);
    gx_cache_set_tev_color_in(tev->stage, GX_CC_TEXC, GX_CC_ZERO, GX_CC_ZERO, GX_CC_CPREV);
    gx_cache_set_tev_color_op(tev->stage, GX_TEV_SUB, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
    gx_cache_set_tev_alpha_in(tev->stage, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
    gx_cache_set_tev_alpha_op(tev->stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
    tev->stage++;
    tev->coord++;
}

void av_material_load_sphere_map_mtxs(void) {
    static Vec3 origin = {0.0f, 0.0f, 0.0f};

    LoadNormalMatrix();
    mathutil_mtxA_push();
    mathutil_mtxA_from_view_look_at(&origin, &av_material_state.eye);
    SetSphereMatrix();
}

void av_material_append_sphere_map_stage(AvTevState *tev, AvTevInput *input, u8 strength, s32 multiply) {
    static Vec3 origin = {0.0f, 0.0f, 0.0f};
    GXStateColor color;

    gx_cache_set_tev_direct(tev->stage);
    gx_cache_set_tev_swap_mode(tev->stage, GX_TEV_SWAP0, GX_TEV_SWAP0);
    if (av_material_state.normalMatrixLoaded == 0) {
        LoadNormalMatrix();
    }
    if (av_material_state.sphereMatrixLoaded == 0) {
        mathutil_mtxA_push();
        mathutil_mtxA_from_view_look_at(&origin, &av_material_state.eye);
        SetSphereMatrix();
        av_material_state.sphereMatrixLoaded = 1;
    }
    color.r = strength;
    color.g = strength;
    color.b = strength;
    color.a = strength;
    gx_cache_set_tev_order(tev->stage, tev->coord, tev->map, GX_COLOR0A0);
    gx_cache_set_tev_kcolor(GX_KCOLOR0, color);
    gx_cache_set_tev_kcolor_sel(tev->stage, GX_TEV_KCSEL_K0);
    gx_cache_set_tex_coord_gen2(tev->coord, GX_TG_MTX3x4, GX_TG_NRM, GX_TEXMTX0, 1, GX_PTTEXMTX0);
    if (multiply) {
        gx_cache_set_tev_color_in(tev->stage, GX_CC_ZERO, GX_CC_TEXC, input->color, GX_CC_ZERO);
    } else {
        gx_cache_set_tev_color_in(tev->stage, GX_CC_ZERO, GX_CC_TEXC, GX_CC_KONST, input->color);
    }
    gx_cache_set_tev_color_op(tev->stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
    gx_cache_set_tev_alpha_in(tev->stage, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, input->alpha);
    gx_cache_set_tev_alpha_op(tev->stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
    tev->stage++;
    tev->coord++;
}

void av_material_append_lit_sphere_map_stages(AvTevState *tev, AvTevInput *input, u8 strength) {
    static Vec3 origin = {0.0f, 0.0f, 0.0f};
    GXStateColor color;

    gx_cache_set_tev_direct(tev->stage);
    gx_cache_set_tev_swap_mode(tev->stage, GX_TEV_SWAP0, GX_TEV_SWAP0);
    if (av_material_state.normalMatrixLoaded == 0) {
        LoadNormalMatrix();
    }
    if (av_material_state.sphereMatrixLoaded == 0) {
        mathutil_mtxA_push();
        mathutil_mtxA_from_view_look_at(&origin, &av_material_state.eye);
        SetSphereMatrix();
        av_material_state.sphereMatrixLoaded = 1;
    }
    color.r = strength;
    color.g = strength;
    color.b = strength;
    color.a = strength;
    gx_cache_set_tev_order(tev->stage, tev->coord, tev->map, GX_COLOR0A0);
    gx_cache_set_tev_kcolor(GX_KCOLOR0, color);
    gx_cache_set_tev_kcolor_sel(tev->stage, GX_TEV_KCSEL_K0);
    gx_cache_set_tex_coord_gen2(tev->coord, GX_TG_MTX3x4, GX_TG_NRM, GX_TEXMTX0, 1, GX_PTTEXMTX0);
    gx_cache_set_tev_color_in(tev->stage, GX_CC_ZERO, GX_CC_TEXC, GX_CC_KONST, GX_CC_ZERO);
    gx_cache_set_tev_color_op(tev->stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVREG1);
    gx_cache_set_tev_alpha_in(tev->stage, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, input->alpha);
    gx_cache_set_tev_alpha_op(tev->stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVREG1);
    tev->stage++;
    tev->coord++;
    gx_cache_set_tev_direct(tev->stage);
    gx_cache_set_tev_swap_mode(tev->stage, GX_TEV_SWAP0, GX_TEV_SWAP0);
    gx_cache_set_tev_order(tev->stage, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
    gx_cache_set_tev_color_in(tev->stage, GX_CC_ZERO, GX_CC_C1, GX_CC_RASC, input->color);
    gx_cache_set_tev_color_op(tev->stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
    gx_cache_set_tev_alpha_in(tev->stage, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_A1);
    gx_cache_set_tev_alpha_op(tev->stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
    tev->stage++;
}

void av_material_load_specular_mtxs(void) {
    f32 view[3][4];
    Vec3 origin = {0.0f, 0.0f, 0.0f};
    Vec3 half;
    Vec3 eye;
    Vec3 up;

    mathutil_mtxA_push();
    half = av_material_specular_light_dir;
    eye = av_material_state.eye;
    eye.x *= -0.9f;
    eye.y *= -0.9f;
    eye.z *= -0.9f;
    half.x = 0.5f * (eye.x + half.x);
    half.y = 0.5f * (eye.y + half.y);
    half.z = 0.5f * (eye.z + half.z);
    up.x = half.x - eye.x;
    up.y = half.y - eye.y;
    up.z = half.z - eye.z;
    mathutil_mtxA_from_view_look_at_up(&origin, &up, &half);
    mathutil_mtxA_to_mtx(view);
    SetSphereRows();
    GXLoadTexMtxImm(av_system_mathutil_data->mtxA, GX_PTTEXMTX1, GX_MTX3x4);
    mathutil_mtxA_from_identity();
    av_system_mathutil_data->mtxA[0][0] = 0.0f;
    av_system_mathutil_data->mtxA[0][2] = 0.5f;
    av_system_mathutil_data->mtxA[0][3] = 0.5f;
    av_system_mathutil_data->mtxA[1][1] = 0.0f;
    av_system_mathutil_data->mtxA[2][2] = 0.0f;
    av_system_mathutil_data->mtxA[2][3] = 1.0f;
    mathutil_mtxA_mult_right(view);
    GXLoadTexMtxImm(av_system_mathutil_data->mtxA, GX_PTTEXMTX2, GX_MTX3x4);
    mathutil_mtxA_pop();
    av_material_state.highlightLoaded = 1;
}

void av_material_append_specular_stages(AvTevState *tev, AvTevInput *input) {
    s32 stage;

    if (av_material_state.specularLoaded == 0) {
        GXStateColor color = av_material_state.specular;

        if (color.r == 0 && color.g == 0 && color.b == 0) {
            color.r = 255;
            color.g = 255;
            color.b = 255;
        }
        color.r *= av_material_specular_scale_r;
        color.g *= av_material_specular_scale_g;
        color.b *= av_material_specular_scale_b;
        gx_cache_set_tev_kcolor(GX_KCOLOR1, color);
        av_material_state.specularLoaded = 1;
    }
    if (av_material_state.normalMatrixLoaded == 0) {
        LoadNormalMatrix();
    }
    if (av_material_state.highlightLoaded == 0) {
        gx_cache_load_tex_obj(&av_material_step_tex, GX_TEXMAP0);
        av_material_load_specular_mtxs();
    }
    stage = tev->stage;
    gx_cache_set_tev_direct(stage);
    gx_cache_set_tev_swap_mode(stage, GX_TEV_SWAP0, GX_TEV_SWAP0);
    gx_cache_set_tev_kcolor_sel(stage, GX_TEV_KCSEL_K1);
    gx_cache_set_tex_coord_gen2(tev->coord, GX_TG_MTX3x4, GX_TG_NRM, GX_TEXMTX0, 1, GX_PTTEXMTX2);
    gx_cache_set_tev_order(stage, tev->coord, GX_TEXMAP0, GX_COLOR0A0);
    gx_cache_set_tev_color_in(stage, GX_CC_ZERO, GX_CC_TEXC, GX_CC_KONST, GX_CC_ZERO);
    gx_cache_set_tev_color_op(stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVREG2);
    gx_cache_set_tev_alpha_in(stage, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, input->alpha);
    gx_cache_set_tev_alpha_op(stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVREG2);
    gx_cache_set_tev_direct(stage + 1);
    gx_cache_set_tev_swap_mode(stage + 1, GX_TEV_SWAP0, GX_TEV_SWAP0);
    gx_cache_set_tev_kcolor_sel(stage + 1, GX_TEV_KCSEL_K1);
    gx_cache_set_tex_coord_gen2(tev->coord + 1, GX_TG_MTX3x4, GX_TG_NRM, GX_TEXMTX0, 1, GX_PTTEXMTX1);
    gx_cache_set_tev_order(stage + 1, tev->coord + 1, tev->map, GX_COLOR0A0);
    gx_cache_set_tev_color_in(stage + 1, GX_CC_ZERO, GX_CC_TEXC, GX_CC_C2, input->color);
    gx_cache_set_tev_color_op(stage + 1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
    gx_cache_set_tev_alpha_in(stage + 1, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, input->alpha);
    gx_cache_set_tev_alpha_op(stage + 1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
    tev->stage += 2;
    tev->coord += 2;
}

s32 av_material_append_texture_layers(AvMaterial *material, AvTevState *tev, AvTexture *textures, AvTevInput *input) {
    u32 kind;
    s32 source;
    u32 *layerFlags;
    AvTexture *texture;
    u16 *index;
    u32 flags;
    u16 *layerTexture;
    s32 remaining;
    s32 count;
    s32 matrix;

    remaining = material->textureCount;
    index = material->textures;
    layerFlags = av_material_state.layerFlags;
    layerTexture = av_material_state.layerTexture;
    count = 0;
    source = 4;
    for (; remaining > 0; remaining--) {
        texture = &textures[*index];
        flags = texture->flags;
        kind = flags & AV_TEX_KIND;
        *layerFlags = kind;
        if (*layerTexture != *index || (texture->flags & AV_TEX_RELOAD)) {
            if (texture->object == 0) {
                continue;
            }
            gx_cache_load_tex_obj(texture->object, tev->map);
            *layerTexture = *index;
        }
        input->colorMode = texture->blend & 0xF;
        input->alphaMode = (texture->blend >> 4) & 0xF;
        if (kind == 0) {
            if (texture->flags & AV_TEX_MATRIX) {
                matrix = (texture->blend >> 8) & 3;
                if (matrix != 0) {
                    gx_cache_set_tex_coord_gen2(tev->coord, GX_TG_MTX2x4, source, 48 + matrix * 3, 0, GX_PTIDENTITY);
                } else {
                    gx_cache_set_tex_coord_gen2(tev->coord, GX_TG_MTX2x4, source, GX_TEXMTX2, 0, GX_PTIDENTITY);
                }
            } else {
                gx_cache_set_tex_coord_gen2(tev->coord, GX_TG_MTX2x4, source, GX_IDENTITY, 0, GX_PTIDENTITY);
            }
            av_material_append_texture_stage(tev, input);
        } else if (flags & AV_TEX_ALPHA) {
            AlphaLayer(tev, input, texture->flags, source);
        } else if (flags & AV_TEX_BUMP) {
            BumpLayer(tev, input, source);
        } else if (flags & AV_TEX_SPHERE_MAP) {
            u8 strength;

            if (flags & AV_TEX_STRENGTH) {
                strength = texture->strength;
            } else {
                strength = 0x80;
            }
            if (av_material_lit_sphere_enabled != 0) {
                av_material_append_lit_sphere_map_stages(tev, input, strength);
            } else {
                av_material_append_sphere_map_stage(tev, input, strength, flags & 0x400000);
            }
        } else {
            av_material_append_specular_stages(tev, input);
        }
        index++;
        input->color = AV_COLOR_PREVIOUS;
        layerFlags++;
        layerTexture++;
        count++;
        input->alpha = AV_ALPHA_PREVIOUS;
        source++;
        tev->map++;
    }
    *layerFlags = -1;
    return count;
}

void av_material_append_untextured_stage(AvMaterial *material, AvTevState *tev, AvTevInput *input) {
    if (av_material_state.textureCount != 0 || input->colorChanged != 0 || input->alphaChanged != 0) {
        gx_cache_set_tev_order(tev->stage, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
        gx_cache_set_tev_color_in(tev->stage, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, input->color);
        gx_cache_set_tev_color_op(tev->stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
        gx_cache_set_tev_alpha_in(tev->stage, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, input->alpha);
        gx_cache_set_tev_alpha_op(tev->stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
    } else if (input->colorChanged != 0) {
        if (input->colorChanged != 0) {
            gx_cache_set_tev_color_in(tev->stage, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, input->color);
        }
        if (input->alphaChanged != 0) {
            gx_cache_set_tev_alpha_in(tev->stage, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, input->alpha);
        }
    }
    av_material_state.layerFlags[0] = -1;
    tev->stage++;
}

void av_material_set_lit_channels(AvMaterial *material) {
    if (material->flags & AV_MAT_VERTEX_COLOR) {
        if (av_material_state.lighting != 4) {
            av_material_state.lighting = 4;
            gx_cache_set_chan_ctrl(GX_ALPHA0, 0, GX_SRC_REG, 1.0f == av_material_ambient_color[3] ? 1 : 0, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
            gx_cache_set_chan_ctrl(GX_COLOR0, 1, GX_SRC_REG, GX_SRC_VTX, av_material_light_mask, GX_DF_CLAMP, av_material_specular_attn_off);
        }
    } else if (av_material_state.lighting != 3) {
        av_material_state.lighting = 3;
        gx_cache_set_chan_ctrl(GX_ALPHA0, 0, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
        gx_cache_set_chan_ctrl(GX_COLOR0, 1, GX_SRC_REG, GX_SRC_REG, av_material_light_mask, GX_DF_CLAMP, av_material_specular_attn_off);
    }
}

void av_material_set_unlit_color(AvMaterial *material, AvTevInput *input) {
    GXStateColor color;

    if (material->flags & AV_MAT_VERTEX_COLOR) {
        if (av_material_state.lighting != 2) {
            av_material_state.lighting = 2;
            if (1.0f == av_material_ambient_color[3]) {
                gx_cache_set_chan_ctrl(GX_COLOR0A0, 0, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
            } else {
                gx_cache_set_chan_ctrl(GX_ALPHA0, 0, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
                gx_cache_set_chan_ctrl(GX_COLOR0, 0, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
            }
        }
    } else {
        av_material_state.lighting = 1;
        if (!(material->flags & (AV_MAT_OWN_COLORS | AV_MAT_UNTEXTURED))) {
            color.r = 0xFF;
            color.g = 0xFF;
            color.b = 0xFF;
        } else {
            color = material->material;
        }
        color.a = material->alpha * av_material_ambient_color[3];
        GXSetTevColor(GX_TEVREG0, color);
        input->color = AV_COLOR_REG0;
        input->alpha = AV_ALPHA_REG0;
    }
}

void av_material_update_specular_color(AvMaterial *material) {
    if (av_material_state.specular.r == material->specular.r && av_material_state.specular.g == material->specular.g &&
        av_material_state.specular.b == material->specular.b) {
        return;
    }
    av_material_state.cleared_word = 0;
    av_material_state.specularLoaded = 0;
    av_material_state.specular.r = material->specular.r;
    av_material_state.specular.g = material->specular.g;
    av_material_state.specular.b = material->specular.b;
}

void av_material_setup_mul_color_stage(s32 stage) {
    gx_cache_set_tev_kcolor_sel(stage, GX_TEV_KCSEL_K2);
    gx_cache_set_tev_kalpha_sel(stage, GX_TEV_KASEL_K2_A);
    gx_cache_set_tev_direct(stage);
    gx_cache_set_tev_order(stage, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
    gx_cache_set_tev_color_in(stage, GX_CC_ZERO, GX_CC_CPREV, GX_CC_KONST, GX_CC_ZERO);
    gx_cache_set_tev_color_op(stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
    gx_cache_set_tev_alpha_in(stage, GX_CA_ZERO, GX_CA_APREV, GX_CA_KONST, GX_CA_ZERO);
    gx_cache_set_tev_alpha_op(stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
}

void av_material_setup_add_color_stage(s32 stage) {
    gx_cache_set_tev_kcolor_sel(stage, GX_TEV_KCSEL_K3);
    gx_cache_set_tev_kalpha_sel(stage, GX_TEV_KASEL_K3_A);
    gx_cache_set_tev_direct(stage);
    gx_cache_set_tev_order(stage, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
    gx_cache_set_tev_color_in(stage, GX_CC_CPREV, GX_CC_ZERO, GX_CC_ZERO, GX_CC_KONST);
    gx_cache_set_tev_color_op(stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
    gx_cache_set_tev_alpha_in(stage, GX_CA_APREV, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
    gx_cache_set_tev_alpha_op(stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
}
