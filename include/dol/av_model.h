#ifndef DOL_AV_MODEL_H
#define DOL_AV_MODEL_H

#include "types.h"
#include "game/vec3.h"

/* One 0x20-byte texture layer of a model. */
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

#endif
