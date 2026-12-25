#ifndef DOL_AV_MATERIAL_H
#define DOL_AV_MATERIAL_H

#include "dol/av_callback.h"
#include "types.h"
#include "game/vec3.h"
#include "dol/gx_state_cache.h"
#include "dol/av_model.h"

/* Display model records, as the display code in src/dol/av reads them. Offsets and widths are facts;
 * the names follow the GX state each field feeds. */

/* One 0x60-byte material, followed by its display lists. */
/* AvMaterial.flags */
#define AV_MAT_UNLIT 0x1
#define AV_MAT_TWO_SIDED 0x2
#define AV_MAT_NO_FOG 0x4
#define AV_MAT_OWN_COLORS 0x8  /* its material and ambient colors are used */
#define AV_MAT_BLEND_SOURCE 0x20  /* blend holds the source factor */
#define AV_MAT_BLEND_DEST 0x40  /* blend holds the destination factor */
#define AV_MAT_UNTEXTURED 0x80
#define AV_MAT_VERTEX_COLOR 0x100
#define AV_MAT_REFRACTION 0x200

typedef struct AvMaterial {
    /* 0x00 */ u32 flags;
    /* 0x04 */ GXStateColor material;
    /* 0x08 */ GXStateColor ambient;
    /* 0x0C */ GXStateColor specular;
    /* 0x10 */ u8 unread_byte;
    /* 0x11 */ u8 alpha;
    /* 0x12 */ u8 textureCount;
    /* 0x13 */ u8 lists;
    /* 0x14 */ u8 unread_byte_14;
    /* 0x15 */ u8 id;          /* the material callbacks select by it: a paint colour, a water surface, a road kind */
    /* 0x16 */ u16 textures[3];
    /* 0x1C */ u32 vertexAttributes;
    /* 0x20 */ u8 matrices[8];
    /* 0x28 */ u32 listSize[2];
    /* 0x30 */ Vec3 center;
    /* 0x3C */ f32 refractionScale;
    /* 0x40 */ u32 blend; /* bits 0-3 source, 4-7 destination factor */
    /* 0x44 */ u8 pad_44[4];
    /* 0x48 */ void *skinnedList[2];
    /* 0x50 */ u32 skinnedSize[2];
    /* 0x58 */ u8 pad_58[8];
} AvMaterial;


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

/* The second pair of display lists of a material whose vertices are skinned; the lists follow this header. */
typedef struct AvExtraLists {
    /* 0x00 */ u8 matrices[8];
    /* 0x08 */ u32 listSize[2];
    /* 0x10 */ u8 pad_10[0x10];
} AvExtraLists;

/* Running allocation of TEV stages, texture coordinates, maps and matrices for one material. */
typedef struct AvTevState {
    s32 stage;
    s32 coord;
    s32 texMtx;
    s32 map;
    s32 indStage;
    s32 postMtx;
    s32 indMtx;
    s32 indTexMtxId;
    u32 cleared_word;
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

/* Argument of the material callback (av_material_set_callback), which may append TEV stages. */
struct AvMaterialCall {
    u32 first;
    AvMaterial *material;
    AvTexture *textures;
    AvTevState tev;
};

struct AvDrawCall {
    u32 unused_word;
    AvMaterial *material;
    AvTexture *textures;
    u32 unused_tail[11];
};

extern f32 av_material_ambient_color[4]; /* RGB scale and alpha applied to every material */

/* State the material code keeps from one material to the next. */
typedef struct AvMaterialState {
    /* 0x00 */ u8 first;
    /* 0x01 */ s8 textureCount;
    /* 0x02 */ u8 lighting;
    /* 0x03 */ s8 unread_byte_03;
    /* 0x04 */ s8 unread_byte_04;
    /* 0x05 */ s8 unread_byte_05;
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
    /* 0x48 */ s32 cleared_word;
    /* 0x4C */ s32 specularLoaded;
    /* 0x50 */ Vec3 eye;
} AvMaterialState;

#endif
