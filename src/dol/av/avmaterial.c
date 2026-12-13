/* Materials: turns model materials and texture layers into TEV, texture-matrix and lighting state. */
#include "types.h"
#include "mathutil_lc.h"
#include "ppc_intrinsics.h"
#include "game/vec3.h"
#include "dol/av_material.h"
#include "dol/gx_state_cache.h"

typedef struct {
    u32 words[8];
} GXTexObj;

GXTexObj lbl_8019F040;
f32 lbl_8019F060[3][4];
f32 lbl_8019F090[3][3][4];
s32 lbl_8019F120[4]; /* the fourth word is never accessed */
f32 lbl_8019F130[4];
Vec3 lbl_8019F140;
Vec3 lbl_8019F14C;
GXTexObj lbl_8019F158;
f32 lbl_8019F178[3][4];
u8 lbl_8019F1C0[0x40] __attribute__((aligned(32)));
GXTexObj lbl_8019F200;
u8 lbl_8019F220[0x4000] __attribute__((aligned(32)));
AvMaterialState lbl_801A3220;

s32 lbl_801A6D88;
s32 lbl_801A6D84;
GXStateColor lbl_801A6D80;
GXStateColor lbl_801A6D7C;
s32 lbl_801A6D78;
s32 lbl_801A6D74;
f32 lbl_801A6D70;
f32 lbl_801A6D6C;
f32 lbl_801A6D68;
s32 lbl_801A6D64;
s32 lbl_801A6D60;
s32 lbl_801A6D5C;
s32 lbl_801A6D58;
u32 lbl_801A6D54;
GXStateColor lbl_801A6D50;
f32 lbl_801A6D4C;
s32 lbl_801A6D48;
s32 lbl_801A6D44;
AvMaterialCallback lbl_801A6D40;

extern f32 (*lbl_801A6D00)[4]; /* mathutil's matrix A */
extern f32 lbl_8019F008[7];    /* projection parameters */

extern void *memset(void *, int, u32);
extern void DCFlushRange(void *, u32);
extern void GXInitTexObj(GXTexObj *obj, void *image, u16 width, u16 height, int format, int wrapS, int wrapT, u8 mipmap);
extern void GXInitTexObjLOD(GXTexObj *obj, int minFilter, int magFilter, f32 minLod, f32 maxLod, f32 bias, u8 biasClamp,
                            u8 edgeLod, int anisotropy);
extern void GXLoadTexMtxImm(void *matrix, u32 id, s32 type);
extern void GXSetTevColor(u32 id, GXStateColor color);
extern void fn_80072168(u32 enable);
extern void fn_800725DC(GXStateColor color);
extern void fn_80072614(GXStateColor color);
extern void fn_8007264C(u32 format, s32 attr, s32 count, s32 type, u8 fractionalBits);
extern void fn_8006F120(Vec3 *eye, Vec3 *target);
extern void fn_8006F1F0(Vec3 *eye, Vec3 *target, Vec3 *up);
extern void lbl_8006D668(Vec3 *);
extern void lbl_8006D758(void);
extern void lbl_8006D7F4(f32, f32, f32);
extern void lbl_8006DAEC(void);
extern void lbl_8006DB30(void);
extern void lbl_8006DB74(f32 (*)[4]);
extern void lbl_8006DD14(void *, void *);
extern void lbl_8006DFC4(f32 (*)[4]);
extern void lbl_8006E14C(f32);
extern void lbl_8006E1B0(Vec3 *, Vec3 *);

void fn_80075C78(AvMaterial *material);
void fn_80076790(void);
void fn_80077240(AvMaterial *material, AvTevState *tev, AvTevInput *input);
void fn_80077384(AvMaterial *material);
void fn_80077488(AvMaterial *material, AvTevInput *input);
void fn_800775EC(AvMaterial *material);
void fn_80077654(s32 stage);
void fn_80077714(s32 stage);
s32 fn_80076CD4(AvMaterial *material, AvTevState *tev, AvTexture *textures, AvTevInput *input);

/* WARNING: compiler-diff device, not original code: MWCC lays .bss out in first-access order and the literal
 * pool in first-use order. Retail's .bss starts with lbl_8019F040 and puts lbl_8019F140 before lbl_8019F14C, and
 * its pool starts with 0.0f and 255.0f, although no function left in the TU touches them in that order: the
 * linker stripped the code that did. This uncalled stub stands in for it and is stripped the same way.
 * lbl_801A6D54, lbl_801A6D50, lbl_801A6D4C and lbl_801A6D48 are read but never set: the linker removed setters. */
static void avmaterial_stripped_layout(void) {
    memset(&lbl_8019F040, 0, 0);
    memset(lbl_8019F060, 0, 0);
    memset(lbl_8019F090, 0, 0);
    memset(lbl_8019F120, 0, 0);
    memset(lbl_8019F130, 0, 0);
    memset(&lbl_8019F140, 0, 0);
    lbl_8006E14C(0.0f);
    lbl_8006E14C(255.0f);
}

void fn_800749B0(u32 index, void *matrix) {
    if (index == 0) {
        if (matrix != 0) {
            lbl_8006DD14(matrix, lbl_8019F060);
            lbl_801A6D78 = 1;
        } else {
            lbl_801A6D78 = 0;
        }
    } else {
        if (matrix != 0) {
            lbl_8006DD14(matrix, lbl_8019F090[index - 1]);
            lbl_8019F120[(s32)(index - 1)] = 1;
        } else {
            lbl_8019F120[(s32)(index - 1)] = 0;
        }
    }
}

void fn_80074A60(s32 source, s32 dest) {
    lbl_801A6D60 = source;
    lbl_801A6D5C = dest;
}

void fn_80074A6C(void) {
    lbl_801A6D60 = -1;
    lbl_801A6D5C = -1;
}

AvMaterialCallback fn_80074A7C(AvMaterialCallback callback) {
    AvMaterialCallback previous = lbl_801A6D40;

    lbl_801A6D40 = callback;
    return previous;
}

void fn_80074A8C(f32 r, f32 g, f32 b, f32 a) {
    if (1.0f != r || 1.0f != g || 1.0f != b || 1.0f != a) {
        lbl_801A6D88 = 1;
        lbl_801A6D80.r = 255.0f * r;
        lbl_801A6D80.g = 255.0f * g;
        lbl_801A6D80.b = 255.0f * b;
        lbl_801A6D80.a = 255.0f * a;
    } else {
        lbl_801A6D88 = 0;
        lbl_801A6D80.r = 0xFF;
        lbl_801A6D80.g = 0xFF;
        lbl_801A6D80.b = 0xFF;
        lbl_801A6D80.a = 0xFF;
    }
}

void fn_80074B40(GXStateColor *color) {
    if (color->r != 0xFF || color->g != 0xFF || color->b != 0xFF || color->a != 0xFF) {
        lbl_801A6D88 = 1;
        lbl_801A6D80.r = color->r;
        lbl_801A6D80.g = color->g;
        lbl_801A6D80.b = color->b;
        lbl_801A6D80.a = color->a;
    } else {
        lbl_801A6D88 = 0;
        lbl_801A6D80.r = 0xFF;
        lbl_801A6D80.g = 0xFF;
        lbl_801A6D80.b = 0xFF;
        lbl_801A6D80.a = 0xFF;
    }
}

void fn_80074BC4(f32 r, f32 g, f32 b, f32 a) {
    if (0.0f != r || 0.0f != g || 0.0f != b || 0.0f != a) {
        lbl_801A6D84 = 1;
        lbl_801A6D7C.r = 255.0f * r;
        lbl_801A6D7C.g = 255.0f * g;
        lbl_801A6D7C.b = 255.0f * b;
        lbl_801A6D7C.a = 255.0f * a;
    } else {
        lbl_801A6D84 = 0;
        lbl_801A6D7C.r = 0;
        lbl_801A6D7C.g = 0;
        lbl_801A6D7C.b = 0;
        lbl_801A6D7C.a = 0;
    }
}

void fn_80074C74(GXStateColor *color) {
    if (color->r || color->g || color->b || color->a) {
        lbl_801A6D84 = 1;
        lbl_801A6D7C.r = color->r;
        lbl_801A6D7C.g = color->g;
        lbl_801A6D7C.b = color->b;
        lbl_801A6D7C.a = color->a;
    } else {
        lbl_801A6D84 = 0;
        lbl_801A6D7C.r = 0;
        lbl_801A6D7C.g = 0;
        lbl_801A6D7C.b = 0;
        lbl_801A6D7C.a = 0;
    }
}

void fn_80074CF4(f32 r, f32 g, f32 b) {
    lbl_8019F130[0] = r;
    lbl_8019F130[1] = g;
    lbl_8019F130[2] = b;
}

s32 fn_80074D08(s32 lights) {
    s32 previous = lbl_801A6D74;

    lbl_801A6D74 = lights;
    return previous;
}

void fn_80074D18(s32 disabled) {
    lbl_801A6D64 = disabled == 0;
}

void fn_80074D28(Vec3 *direction) {
    lbl_8019F14C = *direction;
    lbl_8006D668(&lbl_8019F14C);
}

void fn_80074D68(f32 r, f32 g, f32 b) {
    lbl_801A6D70 = r;
    lbl_801A6D6C = g;
    lbl_801A6D68 = b;
}

void fn_80074D78(s32 disabled) {
    lbl_801A6D58 = disabled == 0;
}

/* WARNING: compiler-diff device, not original code: without opt_propagation off and the one/matrix locals
 * fn_80074D88 differs by 7 instructions (the constants and the locked-cache base swap registers). */
#pragma opt_propagation off
void fn_80074D88(AvMaterial *material, AvTevState *tev, AvTevInput *input) {
    f32 one;
    f32 *matrix;
    f32 scale;
    f32 indirect[2][3];

    if (lbl_801A6D54 != 0) {
        lbl_8006DAEC();
        GXLoadTexMtxImm(lbl_801A6D00, 30, 0);
        one = 1.0f;
        lbl_801A6D00[2][0] = 0.0f;
        lbl_801A6D00[2][1] = 0.0f;
        lbl_801A6D00[2][2] = 0.0f;
        matrix = mathutilData->mtxA[0];
        matrix[3] = 0.0f;
        matrix[7] = 0.0f;
        matrix[11] = one;
        GXLoadTexMtxImm(lbl_801A6D00, 45, 0);
        lbl_8006D758();
        lbl_801A6D00[0][0] = 0.5f * -lbl_8019F008[1];
        lbl_801A6D00[1][1] = 0.5f * lbl_8019F008[3];
        lbl_801A6D00[0][2] = 0.5f;
        lbl_801A6D00[1][2] = 0.5f;
        GXLoadTexMtxImm(lbl_801A6D00, 76, 0);
        lbl_8006D758();
        lbl_801A6D00[0][0] = 0.5f;
        lbl_801A6D00[1][1] = 0.5f;
        lbl_801A6D00[0][2] = 0.5f;
        lbl_801A6D00[1][2] = 0.5f;
        GXLoadTexMtxImm(lbl_801A6D00, 73, 0);
        lbl_8006DB30();
        fn_80073778(&lbl_8019F158, tev->map);
        fn_800738E0(tev->indStage, tev->coord, tev->map);
        fn_800745A4(tev->coord, 0, 1, 45, 0, 73);
        scale = lbl_801A6D4C;
        indirect[0][0] = 0.0f;
        indirect[0][1] = 0.0f;
        indirect[0][2] = 0.5f * -(material->unk_3C * scale);
        indirect[1][0] = 0.0f;
        indirect[1][1] = 0.5f * (material->unk_3C * scale);
        indirect[1][2] = 0.0f;
        fn_80073A58(1, indirect, 1);
        fn_80073B50(tev->stage, tev->indStage, 0, 7, 1, 0, 0, 0, 0, 0);
        tev->indStage++;
        tev->coord++;
        tev->map++;
        fn_80073778(&lbl_8019F040, tev->map);
        fn_800745A4(tev->coord, 0, 0, 30, 0, 76);
        fn_800736C0(1, lbl_801A6D50);
        fn_800735C8(tev->stage, 13);
        fn_80072AB0(tev->stage, 0, 0);
        fn_800734A8(tev->stage, tev->coord, tev->map, 4);
        fn_80072C24(tev->stage, 0, 8, 14, 15);
        fn_80072D64(tev->stage, 0, 0, 0, 1, 0);
        fn_80072CC4(tev->stage, 0, 6, 6, 7);
        fn_80072E20(tev->stage, 0, 0, 0, 1, 0);
        tev->stage++;
        tev->coord++;
        tev->map++;
    }
}
#pragma opt_propagation reset

void fn_80075080(AvMaterial *material) {
    GXStateColor color;
    GXStateColor ambient;
    s32 useMaterial = 0;
    s32 useAmbient = 0;
    f32 alpha;
    f32 r, g, b;

    if (material->flags & 8) {
        useAmbient = 1;
        useMaterial = 1;
    } else if (material->flags & 0x80) {
        useMaterial = 1;
    }
    alpha = lbl_8019F130[3];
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
    ambient.r = r * lbl_8019F130[0];
    ambient.g = g * lbl_8019F130[1];
    ambient.b = b * lbl_8019F130[2];
    fn_80072614(ambient);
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
    fn_800725DC(color);
}

/* WARNING: compiler-diff device, not original code: opt_dead_assignments off keeps the one/zero/negative locals
 * below, the float view of lbl_8019F140 keeps its base register. With the literals propagated the three
 * constants swap f0 and f2; a Vec3 store folds the base register (6 instructions). */
#pragma opt_dead_assignments off
void fn_80075240(void) {
    GXStateColor black = {0, 0, 0, 0};
    GXStateColor white = {255, 255, 255, 255};
    Vec3 up;
    s32 tileT, tileS, row, column;
    s32 tile, s, n;
    /* WARNING: compiler-diff device, not original code: one-field carrier; a plain u32 gives 46 instructions
     * of register diff in fn_80075240 */
    struct {
        u32 value;
    } image;

    lbl_8019F130[0] = lbl_8019F130[1] = lbl_8019F130[2] = 1.0f;
    lbl_801A6D74 = 1;
    lbl_801A6D78 = 0;
    lbl_8019F120[0] = 0;
    lbl_8019F120[1] = 0;
    lbl_8019F120[2] = 0;
    lbl_8006D7F4(0.0f, 0.0f, 1.0f);
    lbl_8006DB74(lbl_8019F178);
    GXLoadTexMtxImm(lbl_8019F178, 33, 0);

    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    lbl_801A6D60 = -1;
    lbl_801A6D5C = -1;
    lbl_8019F14C = up;
    lbl_8006D668(&lbl_8019F14C);

    {
        f32 one;
        f32 zero;
        f32 negative;
        f32 *direction;

        one = 1.0f;
        negative = -1.0f;
        zero = 0.0f;
        direction = (f32 *)&lbl_8019F140;
        lbl_801A6D70 = one;
        lbl_801A6D6C = one;
        lbl_801A6D68 = one;
        lbl_801A6D64 = 1;
        lbl_801A6D48 = 0;
        direction[0] = zero;
        direction[1] = zero;
        direction[2] = negative;
    }

    memset(lbl_8019F1C0, 0xFF, 0x20);
    memset(lbl_8019F1C0 + 0x20, 0, 0x20);
    DCFlushRange(lbl_8019F1C0, sizeof(lbl_8019F1C0));
    GXInitTexObj(&lbl_8019F200, lbl_8019F1C0, 16, 4, 1, 0, 0, 0);
    GXInitTexObjLOD(&lbl_8019F200, 1, 1, 0.0f, 0.0f, 0.0f, 0, 0, 0);

    /* 64x64 RGBA8 in 4x4 texel tiles: an AR block, then a GB block holding the texel's own position. */
    image.value = (u32)lbl_8019F220;
    for (tileT = 0; tileT < 16; tileT++) {
        for (tileS = 0; tileS < 16; tileS++) {
            tile = tileT * 16 + tileS;
            for (row = 0; row < 4; row++) {
                for (column = 0; column < 4; column++) {
                    s = tileS * 4 + column;
                    n = row * 4 + column;
                    {
                        s32 texel = tile * 64 + n * 2;

                        texel += image.value;
                        *(u8 *)(texel + 0) = 0;
                        *(u8 *)(texel + 1) = 0;
                        *(u8 *)(texel + 32) = (s & 0x3F) << 2;
                        *(u8 *)(texel + 33) = (tileT * 4 + row) << 2;
                    }
                }
            }
        }
    }
    DCFlushRange(lbl_8019F220, sizeof(lbl_8019F220));
    GXInitTexObj(&lbl_8019F158, lbl_8019F220, 64, 64, 6, 2, 2, 0);
    GXInitTexObjLOD(&lbl_8019F158, 3, 1, 0.0f, 0.0f, 0.0f, 0, 0, 0);

    lbl_801A6D54 = 0;
    lbl_801A6D50 = white;
    lbl_801A6D4C = 1.0f;
    fn_800728A8(0, 1, 0, 0);
    fn_800729B0(0, 0, 1, 2, 3);
    fn_800729B0(1, 0, 1, 2, 0);
    fn_800729B0(2, 0, 1, 2, 1);
    fn_800729B0(3, 0, 1, 2, 2);
    fn_800736C0(0, black);
    fn_800736C0(1, black);
    fn_800736C0(2, black);
    fn_800736C0(3, black);
    lbl_801A6D40 = 0;
    lbl_801A6D58 = 0;
    lbl_801A6D44 = 0;
}
#pragma opt_dead_assignments reset

void fn_800756B0(AvModel *model, AvMaterial *material) {
    s32 i;

    lbl_801A3220.first = 1;
    if (model->flags & 0x18) {
        material = (AvMaterial *)((u8 *)material + 0x20);
    }
    if (lbl_801A6D78 != 0) {
        GXLoadTexMtxImm(lbl_8019F060, 36, 0);
    } else {
        GXLoadTexMtxImm(lbl_8019F178, 36, 0);
    }
    for (i = 0; i < 3; i++) {
        if (lbl_8019F120[i] != 0) {
            GXLoadTexMtxImm(lbl_8019F090[i], 51 + i * 3, 0);
        } else {
            GXLoadTexMtxImm(lbl_8019F178, 51 + i * 3, 0);
        }
    }
    fn_80075080(material);
    lbl_801A3220.specular = material->specular;
    lbl_801A3220.lighting = 0;
    lbl_801A3220.color = AV_COLOR_ZERO;
    lbl_801A3220.alpha = AV_ALPHA_ZERO;
    lbl_801A3220.unk_3 = -1;
    lbl_801A3220.unk_4 = -1;
    lbl_801A3220.unk_5 = -1;
    lbl_801A3220.multiplyStage = 16;
    lbl_801A3220.addStage = 16;
    if (lbl_801A6D88 != 0) {
        fn_800736C0(2, lbl_801A6D80);
    }
    if (lbl_801A6D84 != 0) {
        fn_800736C0(3, lbl_801A6D7C);
    }
    lbl_801A3220.blendSource = 4;
    lbl_801A3220.blendDest = 5;
    if (material->flags & 0x20) {
        lbl_801A3220.blendSource = material->blend & 0xF;
    }
    if (material->flags & 0x40) {
        lbl_801A3220.blendDest = (material->blend >> 4) & 0xF;
    }
    fn_800728A8(1, lbl_801A3220.blendSource, lbl_801A3220.blendDest, 0);
    lbl_801A3220.textureCount = -1;
    lbl_801A3220.layerFlags[0] = -1;
    lbl_801A3220.layerFlags[1] = -1;
    lbl_801A3220.layerFlags[2] = -1;
    lbl_801A3220.layerFlags[3] = -1;
    lbl_801A3220.layerTexture[0] = 0xFFFF;
    lbl_801A3220.layerTexture[1] = 0xFFFF;
    lbl_801A3220.layerTexture[2] = 0xFFFF;
    lbl_801A3220.normalMatrixLoaded = 0;
    lbl_801A3220.sphereMatrixLoaded = 0;
    lbl_801A3220.highlightLoaded = 0;
    lbl_801A3220.unk_48 = 0;
    lbl_801A3220.specularLoaded = 0;
    if (lbl_801A6D48 != 0) {
        lbl_8006E1B0(&model->center, &lbl_801A3220.eye);
        lbl_801A3220.eye.z = lbl_801A3220.eye.z - model->radius;
    } else {
        lbl_801A3220.eye = lbl_8019F140;
    }
    lbl_8006D668(&lbl_801A3220.eye);
}

void fn_80075908(AvMaterial *material, AvTexture *textures) {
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
    tev.unk_1C = 1;
    tev.unk_20 = 0;
    tev.map = 1;
    tev.texMtx = 45;
    tev.postMtx = 76;
    tev.indMtx = 4;
    fn_800775EC(material);
    if ((material->flags & 1) == 0) {
        fn_80075080(material);
    }
    fn_80072168(((material->flags >> 2) & 1) ^ 1);
    input.color = AV_COLOR_RASTER;
    input.alpha = AV_ALPHA_RASTER;
    input.colorMode = 0;
    input.alphaMode = 0;
    input.colorChanged = 0;
    input.alphaChanged = 0;
    if ((material->flags & 1) != 0) {
        fn_80077488(material, &input);
    } else {
        fn_80077384(material);
    }
    if (lbl_801A3220.color != input.color) {
        lbl_801A3220.color = input.color;
        input.colorChanged = 1;
    }
    if (lbl_801A3220.alpha != input.alpha) {
        lbl_801A3220.alpha = input.alpha;
        input.alphaChanged = 1;
    }
    if ((material->flags & 0x80) != 0 || lbl_801A6D58 != 0) {
        fn_80077240(material, &tev, &input);
    } else {
        fn_8007264C(0, 10, 0, 4, 0);
        if (fn_80076CD4(material, &tev, textures, &input) == 0) {
            fn_80077240(material, &tev, &input);
        }
    }
    if ((material->flags & 0x200) != 0) {
        fn_80074D88(material, &tev, &input);
    }
    if (lbl_801A6D40 != 0) {
        call.first = lbl_801A3220.first;
        call.material = material;
        call.textures = textures;
        call.tev = tev;
        lbl_801A6D40(&call);
        tev = call.tev;
    }
    if (lbl_801A6D88 != 0) {
        if (lbl_801A3220.multiplyStage != tev.stage) {
            lbl_801A3220.multiplyStage = tev.stage;
            fn_80077654(tev.stage);
        }
        tev.stage++;
    }
    if (lbl_801A6D84 != 0) {
        if (lbl_801A3220.addStage != tev.stage) {
            lbl_801A3220.multiplyStage = tev.stage;
            fn_80077714(tev.stage);
        }
        tev.stage++;
    }
    fn_80074788(1);
    fn_80073678(tev.stage);
    fn_80074660(tev.coord);
    fn_80073898(tev.indStage);
    fn_80075C78(material);
    lbl_801A3220.first = 0;
    if ((material->flags & 0x80) != 0) {
        lbl_801A3220.textureCount = 0;
    } else {
        lbl_801A3220.textureCount = material->textureCount;
    }
}

void fn_80075C78(AvMaterial *material) {
    s32 source = 4;
    s32 dest = 5;

    if (lbl_801A6D60 == -1) {
        if ((material->flags & 0x20) != 0) {
            source = material->blend & 0xF;
        }
    } else {
        source = lbl_801A6D60;
    }
    if (lbl_801A6D5C == -1) {
        if ((material->flags & 0x40) != 0) {
            dest = (material->blend >> 4) & 0xF;
        }
    } else {
        dest = lbl_801A6D5C;
    }
    if (lbl_801A3220.blendSource != source || lbl_801A3220.blendDest != dest) {
        fn_800728A8(1, source, dest, 0);
        lbl_801A3220.blendSource = source;
        lbl_801A3220.blendDest = dest;
    }
}

void fn_80075D48(AvTevState *tev, AvTevInput *input) {
    fn_80073C6C(tev->stage);
    fn_80072AB0(tev->stage, 0, 0);
    fn_800734A8(tev->stage, tev->coord, tev->map, 4);
    switch (input->colorMode) {
    case 1:
        fn_80072C24(tev->stage, 15, 8, 12, input->color);
        fn_80072D64(tev->stage, 0, 0, 0, 1, 0);
        break;
    case 2:
        fn_80072C24(tev->stage, 15, 8, 12, input->color);
        fn_80072D64(tev->stage, 1, 0, 0, 1, 0);
        break;
    case 0:
        fn_80072C24(tev->stage, 15, 8, input->color, 15);
        fn_80072D64(tev->stage, 0, 0, 0, 1, 0);
        break;
    case 4:
        fn_80072C24(tev->stage, 15, 8, 10, 15);
        fn_80072D64(tev->stage, 0, 0, 0, 1, 3);
        fn_80072CC4(tev->stage, 7, 7, 7, input->alpha);
        fn_80072E20(tev->stage, 0, 0, 0, 1, 0);
        tev->stage++;
        fn_80073C6C(tev->stage);
        fn_80072AB0(tev->stage, 0, 0);
        fn_800734A8(tev->stage, tev->coord, tev->map, 0xFF);
        fn_80072C24(tev->stage, input->color, 6, 9, 15);
        fn_80072D64(tev->stage, 0, 0, 0, 1, 0);
        break;
    case 3:
        fn_80072C24(tev->stage, 15, 15, 15, input->color);
        fn_80072D64(tev->stage, 0, 0, 0, 1, 0);
        break;
    }
    switch (input->alphaMode) {
    case 1:
        fn_80072CC4(tev->stage, 4, 7, 7, input->alpha);
        fn_80072E20(tev->stage, 0, 0, 0, 1, 0);
        break;
    case 2:
        fn_80072CC4(tev->stage, 4, 7, 7, input->alpha);
        fn_80072E20(tev->stage, 1, 0, 0, 1, 0);
        break;
    case 0:
        fn_80072CC4(tev->stage, 7, 4, input->alpha, 7);
        fn_80072E20(tev->stage, 0, 0, 0, 1, 0);
        break;
    case 4:
        fn_80072CC4(tev->stage, 7, 7, 7, 4);
        fn_80072E20(tev->stage, 0, 0, 0, 1, 0);
        break;
    case 5:
        fn_80073620(tev->stage, 0);
        fn_80072CC4(tev->stage, 7, 7, 7, 6);
        fn_80072E20(tev->stage, 0, 0, 0, 1, 0);
        break;
    case 3:
        fn_80072CC4(tev->stage, 7, 7, 7, input->alpha);
        fn_80072E20(tev->stage, 0, 0, 0, 1, 0);
        break;
    }
    tev->stage++;
    tev->coord++;
}

static inline void LoadNormalMatrix(void) {
    lbl_8006DAEC();
    lbl_801A6D00[0][3] = 0.0f;
    lbl_801A6D00[1][3] = 0.0f;
    lbl_801A6D00[2][3] = 0.0f;
    GXLoadTexMtxImm(lbl_801A6D00, 30, 0);
    lbl_8006DB30();
    lbl_801A3220.normalMatrixLoaded = 1;
}

/* Maps a view direction in matrix A to sphere-map coordinates. */
static inline void SetSphereRows(void) {
    lbl_801A6D00[0][3] = 0.5f;
    lbl_801A6D00[1][0] *= -1.0f;
    lbl_801A6D00[1][1] *= -1.0f;
    lbl_801A6D00[1][2] *= -1.0f;
    lbl_801A6D00[1][3] = 0.5f;
    lbl_801A6D00[2][0] = 0.0f;
    lbl_801A6D00[2][1] = 0.0f;
    lbl_801A6D00[2][2] = 0.0f;
    lbl_801A6D00[2][3] = 1.0f;
    lbl_8006E14C(0.5f);
}

static inline void SetSphereMatrix(void) {
    SetSphereRows();
    GXLoadTexMtxImm(lbl_801A6D00, 64, 0);
    lbl_8006DB30();
}

static inline void AlphaLayer(AvTevState *tev, AvTevInput *input, u32 flags, s32 source) {
    fn_80073C6C(tev->stage);
    switch (flags & 0xC0000) {
    case 0x40000:
        fn_800729B0(2, 0, 1, 2, 1);
        fn_80072AB0(tev->stage, 0, 2);
        break;
    case 0x80000:
        fn_800729B0(2, 0, 1, 2, 2);
        fn_80072AB0(tev->stage, 0, 2);
        break;
    case 0xC0000:
        fn_800729B0(2, 0, 1, 2, 3);
        fn_80072AB0(tev->stage, 0, 2);
        break;
    default:
        fn_80072AB0(tev->stage, 0, 1);
        break;
    }
    if (flags & 0x20000) {
        fn_800745A4(tev->coord, 1, source, 36, 0, 125);
    } else {
        fn_800745A4(tev->coord, 1, source, 60, 0, 125);
    }
    fn_800734A8(tev->stage, tev->coord, tev->map, 4);
    fn_80072C24(tev->stage, 15, 15, 15, input->color);
    fn_80072D64(tev->stage, 0, 0, 0, 1, 0);
    fn_80072CC4(tev->stage, 7, 4, input->alpha, 7);
    fn_80072E20(tev->stage, 0, 0, 0, 1, 0);
    tev->stage++;
    tev->coord++;
}

static inline void BumpLayer(AvTevState *tev, AvTevInput *input, s32 source) {
    s32 bump = tev->coord + 12;

    fn_8007264C(0, 25, 1, 4, 0);
    fn_80073C6C(tev->stage);
    fn_800745A4(tev->coord, 1, source, 60, 0, 125);
    fn_800734A8(tev->stage, tev->coord, tev->map, 4);
    fn_80072AB0(tev->stage, 0, 0);
    fn_80072C24(tev->stage, 8, 15, 15, input->color);
    fn_80072D64(tev->stage, 0, 0, 0, 0, 0);
    fn_80072CC4(tev->stage, 7, 7, 7, input->alpha);
    fn_80072E20(tev->stage, 0, 0, 0, 1, 0);
    tev->stage++;
    tev->coord++;
    fn_80073C6C(tev->stage);
    fn_800745A4(tev->coord, 2, bump, 60, 0, 125);
    fn_800734A8(tev->stage, tev->coord, tev->map, 255);
    fn_80072AB0(tev->stage, 0, 0);
    fn_80072C24(tev->stage, 8, 15, 15, 0);
    fn_80072D64(tev->stage, 1, 0, 0, 1, 0);
    fn_80072CC4(tev->stage, 7, 7, 7, 0);
    fn_80072E20(tev->stage, 0, 0, 0, 1, 0);
    tev->stage++;
    tev->coord++;
}

void fn_80076134(void) {
    static Vec3 origin = {0.0f, 0.0f, 0.0f};

    LoadNormalMatrix();
    lbl_8006DAEC();
    fn_8006F120(&origin, &lbl_801A3220.eye);
    SetSphereMatrix();
}

void fn_80076238(AvTevState *tev, AvTevInput *input, u8 strength, s32 multiply) {
    static Vec3 origin = {0.0f, 0.0f, 0.0f};
    GXStateColor color;

    fn_80073C6C(tev->stage);
    fn_80072AB0(tev->stage, 0, 0);
    if (lbl_801A3220.normalMatrixLoaded == 0) {
        LoadNormalMatrix();
    }
    if (lbl_801A3220.sphereMatrixLoaded == 0) {
        lbl_8006DAEC();
        fn_8006F120(&origin, &lbl_801A3220.eye);
        SetSphereMatrix();
        lbl_801A3220.sphereMatrixLoaded = 1;
    }
    color.r = strength;
    color.g = strength;
    color.b = strength;
    color.a = strength;
    fn_800734A8(tev->stage, tev->coord, tev->map, 4);
    fn_800736C0(0, color);
    fn_800735C8(tev->stage, 12);
    fn_800745A4(tev->coord, 0, 1, 30, 1, 64);
    if (multiply) {
        fn_80072C24(tev->stage, 15, 8, input->color, 15);
    } else {
        fn_80072C24(tev->stage, 15, 8, 14, input->color);
    }
    fn_80072D64(tev->stage, 0, 0, 0, 1, 0);
    fn_80072CC4(tev->stage, 7, 7, 7, input->alpha);
    fn_80072E20(tev->stage, 0, 0, 0, 1, 0);
    tev->stage++;
    tev->coord++;
}

void fn_800764A0(AvTevState *tev, AvTevInput *input, u8 strength) {
    static Vec3 origin = {0.0f, 0.0f, 0.0f};
    GXStateColor color;

    fn_80073C6C(tev->stage);
    fn_80072AB0(tev->stage, 0, 0);
    if (lbl_801A3220.normalMatrixLoaded == 0) {
        LoadNormalMatrix();
    }
    if (lbl_801A3220.sphereMatrixLoaded == 0) {
        lbl_8006DAEC();
        fn_8006F120(&origin, &lbl_801A3220.eye);
        SetSphereMatrix();
        lbl_801A3220.sphereMatrixLoaded = 1;
    }
    color.r = strength;
    color.g = strength;
    color.b = strength;
    color.a = strength;
    fn_800734A8(tev->stage, tev->coord, tev->map, 4);
    fn_800736C0(0, color);
    fn_800735C8(tev->stage, 12);
    fn_800745A4(tev->coord, 0, 1, 30, 1, 64);
    fn_80072C24(tev->stage, 15, 8, 14, 15);
    fn_80072D64(tev->stage, 0, 0, 0, 1, 2);
    fn_80072CC4(tev->stage, 7, 7, 7, input->alpha);
    fn_80072E20(tev->stage, 0, 0, 0, 1, 2);
    tev->stage++;
    tev->coord++;
    fn_80073C6C(tev->stage);
    fn_80072AB0(tev->stage, 0, 0);
    fn_800734A8(tev->stage, 0xFF, 0xFF, 0xFF);
    fn_80072C24(tev->stage, 15, 4, 10, input->color);
    fn_80072D64(tev->stage, 0, 0, 0, 1, 0);
    fn_80072CC4(tev->stage, 7, 7, 7, 2);
    fn_80072E20(tev->stage, 0, 0, 0, 1, 0);
    tev->stage++;
}

void fn_80076790(void) {
    f32 inverse[3][4];
    Vec3 origin = {0.0f, 0.0f, 0.0f};
    Vec3 half;
    Vec3 eye;
    Vec3 up;

    lbl_8006DAEC();
    half = lbl_8019F14C;
    eye = lbl_801A3220.eye;
    eye.x *= -0.9f;
    eye.y *= -0.9f;
    eye.z *= -0.9f;
    half.x = 0.5f * (eye.x + half.x);
    half.y = 0.5f * (eye.y + half.y);
    half.z = 0.5f * (eye.z + half.z);
    up.x = half.x - eye.x;
    up.y = half.y - eye.y;
    up.z = half.z - eye.z;
    fn_8006F1F0(&origin, &up, &half);
    lbl_8006DB74(inverse);
    SetSphereRows();
    GXLoadTexMtxImm(lbl_801A6D00, 67, 0);
    lbl_8006D758();
    lbl_801A6D00[0][0] = 0.0f;
    lbl_801A6D00[0][2] = 0.5f;
    lbl_801A6D00[0][3] = 0.5f;
    lbl_801A6D00[1][1] = 0.0f;
    lbl_801A6D00[2][2] = 0.0f;
    lbl_801A6D00[2][3] = 1.0f;
    lbl_8006DFC4(inverse);
    GXLoadTexMtxImm(lbl_801A6D00, 70, 0);
    lbl_8006DB30();
    lbl_801A3220.highlightLoaded = 1;
}

void fn_8007698C(AvTevState *tev, AvTevInput *input) {
    s32 stage;

    if (lbl_801A3220.specularLoaded == 0) {
        GXStateColor color = lbl_801A3220.specular;

        if (color.r == 0 && color.g == 0 && color.b == 0) {
            color.r = 255;
            color.g = 255;
            color.b = 255;
        }
        color.r *= lbl_801A6D70;
        color.g *= lbl_801A6D6C;
        color.b *= lbl_801A6D68;
        fn_800736C0(1, color);
        lbl_801A3220.specularLoaded = 1;
    }
    if (lbl_801A3220.normalMatrixLoaded == 0) {
        LoadNormalMatrix();
    }
    if (lbl_801A3220.highlightLoaded == 0) {
        fn_80073778(&lbl_8019F200, 0);
        fn_80076790();
    }
    stage = tev->stage;
    fn_80073C6C(stage);
    fn_80072AB0(stage, 0, 0);
    fn_800735C8(stage, 13);
    fn_800745A4(tev->coord, 0, 1, 30, 1, 70);
    fn_800734A8(stage, tev->coord, 0, 4);
    fn_80072C24(stage, 15, 8, 14, 15);
    fn_80072D64(stage, 0, 0, 0, 1, 3);
    fn_80072CC4(stage, 7, 7, 7, input->alpha);
    fn_80072E20(stage, 0, 0, 0, 1, 3);
    fn_80073C6C(stage + 1);
    fn_80072AB0(stage + 1, 0, 0);
    fn_800735C8(stage + 1, 13);
    fn_800745A4(tev->coord + 1, 0, 1, 30, 1, 67);
    fn_800734A8(stage + 1, tev->coord + 1, tev->map, 4);
    fn_80072C24(stage + 1, 15, 8, 6, input->color);
    fn_80072D64(stage + 1, 0, 0, 0, 1, 0);
    fn_80072CC4(stage + 1, 7, 7, 7, input->alpha);
    fn_80072E20(stage + 1, 0, 0, 0, 1, 0);
    tev->stage += 2;
    tev->coord += 2;
}

s32 fn_80076CD4(AvMaterial *material, AvTevState *tev, AvTexture *textures, AvTevInput *input) {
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
    layerFlags = lbl_801A3220.layerFlags;
    layerTexture = lbl_801A3220.layerTexture;
    count = 0;
    source = 4;
    while (remaining > 0) {
        texture = &textures[*index];
        flags = texture->flags;
        kind = flags & 0x50A003;
        *layerFlags = kind;
        if (*layerTexture != *index || (texture->flags & 0x10000)) {
            if (texture->object == 0) {
                goto next; /* a layer without a texture object is not counted */
            }
            fn_80073778(texture->object, tev->map);
            *layerTexture = *index;
        }
        input->colorMode = texture->blend & 0xF;
        input->alphaMode = (texture->blend >> 4) & 0xF;
        if (kind == 0) {
            if (texture->flags & 0x20000) {
                matrix = (texture->blend >> 8) & 3;
                if (matrix != 0) {
                    fn_800745A4(tev->coord, 1, source, 48 + matrix * 3, 0, 125);
                } else {
                    fn_800745A4(tev->coord, 1, source, 36, 0, 125);
                }
            } else {
                fn_800745A4(tev->coord, 1, source, 60, 0, 125);
            }
            fn_80075D48(tev, input);
        } else if (flags & 0x2000) {
            AlphaLayer(tev, input, texture->flags, source);
        } else if (flags & 2) {
            BumpLayer(tev, input, source);
        } else if (flags & 1) {
            u8 strength;

            if (flags & 0x100000) {
                strength = texture->strength;
            } else {
                strength = 0x80;
            }
            if (lbl_801A6D44 != 0) {
                fn_800764A0(tev, input, strength);
            } else {
                fn_80076238(tev, input, strength, flags & 0x400000);
            }
        } else {
            fn_8007698C(tev, input);
        }
        index++;
        input->color = AV_COLOR_PREVIOUS;
        layerFlags++;
        layerTexture++;
        count++;
        input->alpha = AV_ALPHA_PREVIOUS;
        source++;
        tev->map++;
    next:
        remaining--;
    }
    *layerFlags = -1;
    return count;
}

void fn_80077240(AvMaterial *material, AvTevState *tev, AvTevInput *input) {
    if (lbl_801A3220.textureCount != 0 || input->colorChanged != 0 || input->alphaChanged != 0) {
        fn_800734A8(tev->stage, 255, 255, 4);
        fn_80072C24(tev->stage, 15, 15, 15, input->color);
        fn_80072D64(tev->stage, 0, 0, 0, 1, 0);
        fn_80072CC4(tev->stage, 7, 7, 7, input->alpha);
        fn_80072E20(tev->stage, 0, 0, 0, 1, 0);
    } else if (input->colorChanged != 0) {
        if (input->colorChanged != 0) {
            fn_80072C24(tev->stage, 15, 15, 15, input->color);
        }
        if (input->alphaChanged != 0) {
            fn_80072CC4(tev->stage, 7, 7, 7, input->alpha);
        }
    }
    lbl_801A3220.layerFlags[0] = -1;
    tev->stage++;
}

void fn_80077384(AvMaterial *material) {
    if (material->flags & 0x100) {
        if (lbl_801A3220.lighting != 4) {
            lbl_801A3220.lighting = 4;
            fn_800747D0(2, 0, 0, 1.0f == lbl_8019F130[3] ? 1 : 0, 0, 0, 2);
            fn_800747D0(0, 1, 0, 1, lbl_801A6D74, 2, lbl_801A6D64);
        }
    } else if (lbl_801A3220.lighting != 3) {
        lbl_801A3220.lighting = 3;
        fn_800747D0(2, 0, 0, 0, 0, 0, 2);
        fn_800747D0(0, 1, 0, 0, lbl_801A6D74, 2, lbl_801A6D64);
    }
}

void fn_80077488(AvMaterial *material, AvTevInput *input) {
    GXStateColor color;

    if (material->flags & 0x100) {
        if (lbl_801A3220.lighting != 2) {
            lbl_801A3220.lighting = 2;
            if (1.0f == lbl_8019F130[3]) {
                fn_800747D0(4, 0, 1, 1, 0, 0, 2);
            } else {
                fn_800747D0(2, 0, 0, 0, 0, 0, 2);
                fn_800747D0(0, 0, 1, 1, 0, 0, 2);
            }
        }
    } else {
        lbl_801A3220.lighting = 1;
        if (!(material->flags & 0x88)) {
            color.r = 0xFF;
            color.g = 0xFF;
            color.b = 0xFF;
        } else {
            color = material->material;
        }
        color.a = material->alpha * lbl_8019F130[3];
        GXSetTevColor(1, color);
        input->color = AV_COLOR_REG0;
        input->alpha = AV_ALPHA_REG0;
    }
}

void fn_800775EC(AvMaterial *material) {
    if (lbl_801A3220.specular.r == material->specular.r && lbl_801A3220.specular.g == material->specular.g &&
        lbl_801A3220.specular.b == material->specular.b) {
        return;
    }
    lbl_801A3220.unk_48 = 0;
    lbl_801A3220.specularLoaded = 0;
    lbl_801A3220.specular.r = material->specular.r;
    lbl_801A3220.specular.g = material->specular.g;
    lbl_801A3220.specular.b = material->specular.b;
}

void fn_80077654(s32 stage) {
    fn_800735C8(stage, 14);
    fn_80073620(stage, 30);
    fn_80073C6C(stage);
    fn_800734A8(stage, 255, 255, 255);
    fn_80072C24(stage, 15, 0, 14, 15);
    fn_80072D64(stage, 0, 0, 0, 1, 0);
    fn_80072CC4(stage, 7, 0, 6, 7);
    fn_80072E20(stage, 0, 0, 0, 1, 0);
}

void fn_80077714(s32 stage) {
    fn_800735C8(stage, 15);
    fn_80073620(stage, 31);
    fn_80073C6C(stage);
    fn_800734A8(stage, 255, 255, 255);
    fn_80072C24(stage, 0, 15, 15, 14);
    fn_80072D64(stage, 0, 0, 0, 1, 0);
    fn_80072CC4(stage, 0, 7, 7, 6);
    fn_80072E20(stage, 0, 0, 0, 1, 0);
}
