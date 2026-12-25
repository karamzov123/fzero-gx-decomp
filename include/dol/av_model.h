#ifndef DOL_AV_MODEL_H
#define DOL_AV_MODEL_H

#include "types.h"
#include "game/vec3.h"

/* One 0x20-byte texture layer of a model. */
/* AvTexture.flags */
#define AV_TEX_SPHERE_MAP 0x1
#define AV_TEX_BUMP 0x2
#define AV_TEX_ALPHA 0x2000  /* only the alpha of the layer is used */
#define AV_TEX_RELOAD 0x10000  /* loaded again although the same texture is there */
#define AV_TEX_MATRIX 0x20000  /* its coordinates go through a texture matrix */
#define AV_TEX_ALPHA_FROM 0xC0000  /* AV_TEX_ALPHA: the channel that is read */
#define AV_TEX_ALPHA_FROM_GREEN 0x40000
#define AV_TEX_ALPHA_FROM_BLUE 0x80000
#define AV_TEX_ALPHA_FROM_ALPHA 0xC0000
#define AV_TEX_STRENGTH 0x100000  /* AV_TEX_SPHERE_MAP: strength is set */
#define AV_TEX_EXTERNAL 0x200000  /* the game supplies the texture object */

typedef struct AvTexture {
    /* 0x00 */ u32 flags;
    /* 0x04 */ u16 index;
    /* 0x06 */ s8 lod_bias;    /* in tenths */
    /* 0x07 */ u8 max_aniso;
    /* 0x08 */ void *object;
    /* 0x0C */ u8 strength;
    /* 0x0D */ u8 replaceable;      /* 1: the layer whose texture the race swaps (bg_common.c) */
    /* 0x10 */ u32 blend; /* bits 0-3 colour mode, 4-7 alpha mode, 8-9 texture matrix */
    /* 0x14 */ void *image;
    /* 0x18 */ u8 pad_18[8];
} AvTexture;

/* AvModel.flags */
#define AV_MODEL_STITCHED 0x4  /* has a matrix for each of its pieces */
#define AV_MODEL_SKINNED 0x8  /* the CPU moves its vertices */
#define AV_MODEL_EFFECTIVE 0x10
#define AV_MODEL_RECORDS_SKIN 0x20  /* this draw records its vertices as display lists; nothing sets it */
#define AV_MODEL_SKIN_RECORDED 0x40  /* those lists are drawn instead; nothing sets it */
#define AV_MODEL_CPU_VERTICES (AV_MODEL_SKINNED | AV_MODEL_EFFECTIVE)  /* an AvSkinList follows the header */

/* 0x40-byte model header; AvTexture layers follow it. */
typedef struct AvModel {
    /* 0x00 */ u32 magic;
    /* 0x04 */ u32 flags;
    /* 0x08 */ Vec3 center;
    /* 0x14 */ f32 radius;
    /* 0x18 */ u16 textureCount;
    /* 0x1A */ u16 opaqueCount;
    /* 0x1C */ u16 translucentCount;
    /* 0x1E */ u8 matrixCount;
    /* 0x1F */ u8 unused_byte;
    /* 0x20 */ u32 materialOffset;
    /* 0x24 */ void *textureObjects;
    /* 0x28 */ u8 matrices[8];
    /* 0x30 */ u8 *skinnedEnd;
    /* 0x34 */ u32 skinnedSize;
    /* 0x38 */ u8 pad_38[8];
} AvModel;

typedef struct AvSkinList {
    u32 vertexCount;
    u32 sourceOffset;
    u32 vertexOffset;
    u32 listOffset;
    u8 pad_10[0xC];
    u32 flags;
} AvSkinList;

#endif
