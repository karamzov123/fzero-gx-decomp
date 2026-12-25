#ifndef DOLPHIN_GX_GXFUNC_H
#define DOLPHIN_GX_GXFUNC_H

/* Dolphin SDK GX public functions used across DOL and REL units. */
#include "dolphin/types.h"

void GXBegin(int type, u32 vtxfmt, u16 nverts);
void GXLoadPosMtxImm(const void *mtx, u32 id);
void GXLoadTexMtxImm(const void *mtx, u32 id, int type);
void GXGetProjectionv(f32 *ptr);
void GXSetViewport(f32 left, f32 top, f32 width, f32 height, f32 nearz, f32 farz);
void GXGetViewportv(f32 *vp);
void GXGetScissor(u32 *left, u32 *top, u32 *width, u32 *height);
void GXInvalidateTexAll(void);
void GXInvalidateVtxCache(void);
void GXFlush(void);
void GXDrawDone(void);

#endif
