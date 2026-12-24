#ifndef GAME_MAIN_REL_MODEL_VERTEX_H
#define GAME_MAIN_REL_MODEL_VERTEX_H

#include "types.h"
#include "layout_check.h"
#include "game/vec3.h"

/* A vertex of a model that is not skinned, as av_disp_get_effective_vertices returns them. */
typedef struct ModelVertex {
    /* 0x00 */ Vec3 pos;
    /* 0x0C */ Vec3 normal;
    /* 0x18 */ u8 pad_18[0x1D];
    /* 0x35 */ u8 flags;         /* the cloth: how the node on this vertex moves */
    /* 0x36 */ u8 pad_36[0xA];
} ModelVertex;

CHECK_SIZE(ModelVertex, 0x40);

#endif
