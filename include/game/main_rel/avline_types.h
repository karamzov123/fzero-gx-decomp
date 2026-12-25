#ifndef GAME_MAIN_REL_AVLINE_TYPES_H
#define GAME_MAIN_REL_AVLINE_TYPES_H

#include "game/vec3.h"
#include "types.h"
#include "dolphin/gx/GXStruct.h"

/* A line vertex (0x10 bytes). */
typedef struct {
    Vec3 pos;
    GXColor color;
} AvVertex;

/* A queued line strip (0x104 bytes). */
typedef struct {
    u16 line_width;
    u16 count;
    AvVertex verts[16];
} AvLine;

/* The line render state (0x1C bytes). */
typedef struct {
    u8 line_width;
    u32 blendType; /* 0x04 */
    u32 blendSrc; /* 0x08 */
    u32 blendDst; /* 0x0C */
    u32 blendOp; /* 0x10 */
    u32 line_tex_offset; /* 0x14 */
    u32 copied_word;
} AvLineState;

#endif
