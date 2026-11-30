#ifndef DOL_AV_MATERIAL_H
#define DOL_AV_MATERIAL_H

#include "types.h"
#include "game/vec3.h"
#include "dol/gx_state_cache.h"

/* Display model records, as the display code in src/dol/av reads them. Offsets and widths are facts;
 * the names follow the GX state each field feeds. */

/* One 0x20-byte texture layer of a model. */
typedef struct AvTexture {
    /* 0x00 */ u32 flags;
    /* 0x04 */ u16 index;
    /* 0x06 */ u16 unk_6;
    /* 0x08 */ void *object;
    /* 0x0C */ u8 strength;
    /* 0x10 */ u32 blend; /* bits 0-3 colour mode, 4-7 alpha mode, 8-9 texture matrix */
    /* 0x14 */ u8 pad_14[0xC];
} AvTexture;

/* One 0x60-byte material, followed by its display lists. */
typedef struct AvMaterial {
    /* 0x00 */ u32 flags;
    /* 0x04 */ GXStateColor material;
    /* 0x08 */ GXStateColor ambient;
    /* 0x0C */ GXStateColor specular;
    /* 0x10 */ u8 unk_10;
    /* 0x11 */ u8 alpha;
    /* 0x12 */ u8 textureCount;
    /* 0x13 */ u8 lists;
    /* 0x14 */ u16 unk_14;
    /* 0x16 */ u16 textures[3];
    /* 0x1C */ u32 vertexAttributes;
    /* 0x20 */ u8 matrices[8];
    /* 0x28 */ u32 listSize[2];
    /* 0x30 */ Vec3 center;
    /* 0x3C */ f32 unk_3C;
    /* 0x40 */ u32 blend; /* bits 0-3 source, 4-7 destination factor */
    /* 0x44 */ u8 pad_44[4];
    /* 0x48 */ void *skinnedList[2];
    /* 0x50 */ u32 skinnedSize[2];
    /* 0x58 */ u8 pad_58[8];
} AvMaterial;

/* 0x40-byte model header; AvTexture layers follow it. */
typedef struct AvModel {
    /* 0x00 */ u32 unk_0;
    /* 0x04 */ u32 flags;
    /* 0x08 */ Vec3 center;
    /* 0x14 */ f32 radius;
    /* 0x18 */ u16 textureCount;
    /* 0x1A */ u16 opaqueCount;
    /* 0x1C */ u16 translucentCount;
    /* 0x1E */ u8 matrixCount;
    /* 0x1F */ u8 unk_1F;
    /* 0x20 */ u32 materialOffset;
    /* 0x24 */ void *textureObjects;
    /* 0x28 */ u8 matrices[8];
    /* 0x30 */ u8 *skinnedEnd;
    /* 0x34 */ u32 skinnedSize;
    /* 0x38 */ u8 pad_38[8];
} AvModel;

/* TEV stage inputs (the GXTevColorArg and GXTevAlphaArg values the material code passes on). */
typedef enum AvColorInput {
    AV_COLOR_PREVIOUS = 0,
    AV_COLOR_REG0 = 2,
    AV_COLOR_RASTER = 10,
    AV_COLOR_ZERO = 15
} AvColorInput;

typedef enum AvAlphaInput {
    AV_ALPHA_PREVIOUS = 0,
    AV_ALPHA_REG0 = 1,
    AV_ALPHA_RASTER = 5,
    AV_ALPHA_ZERO = 7
} AvAlphaInput;

/* Running allocation of TEV stages, texture coordinates, maps and matrices for one material. */
typedef struct AvTevState {
    s32 stage;
    s32 coord;
    s32 texMtx;
    s32 map;
    s32 indStage;
    s32 postMtx;
    s32 indMtx;
    u32 unk_1C;
    u32 unk_20;
    u8 pad_24[8];
} AvTevState;

/* Colour and alpha inputs handed from one TEV stage to the next. */
typedef struct AvTevInput {
    s32 colorChanged;
    s32 alphaChanged;
    AvColorInput color;
    AvAlphaInput alpha;
    s16 colorMode;
    s16 alphaMode;
} AvTevInput;

/* Argument of the material callback (fn_80074A7C), which may append TEV stages. */
typedef struct AvMaterialCall {
    u32 first;
    AvMaterial *material;
    AvTexture *textures;
    AvTevState tev;
} AvMaterialCall;

typedef void (*AvMaterialCallback)(AvMaterialCall *call);

extern f32 lbl_8019F130[4]; /* RGB scale and alpha applied to every material */

/* State the material code keeps from one material to the next. */
typedef struct AvMaterialState {
    /* 0x00 */ u8 first;
    /* 0x01 */ s8 textureCount;
    /* 0x02 */ u8 lighting;
    /* 0x03 */ s8 unk_3;
    /* 0x04 */ s8 unk_4;
    /* 0x05 */ s8 unk_5;
    /* 0x08 */ s32 multiplyStage;
    /* 0x0C */ s32 addStage;
    /* 0x10 */ GXStateColor specular;
    /* 0x14 */ AvColorInput color;
    /* 0x18 */ AvAlphaInput alpha;
    /* 0x1C */ s32 blendSource;
    /* 0x20 */ s32 blendDest;
    /* 0x24 */ u32 layerFlags[4];
    /* 0x34 */ u16 layerTexture[3];
    /* 0x3C */ s32 normalMatrixLoaded;
    /* 0x40 */ s32 sphereMatrixLoaded;
    /* 0x44 */ s32 highlightLoaded;
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ s32 specularLoaded;
    /* 0x50 */ Vec3 eye;
} AvMaterialState;

#endif
