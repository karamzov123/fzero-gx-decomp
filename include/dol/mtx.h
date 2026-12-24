#ifndef DOL_MTX_H
#define DOL_MTX_H

#include "dolphin/gx/GXPriv.h"
#include "types.h"
#include "game/mtx34.h"

/* dol/mtx/mtx.c */
void C_MTXLightFrustum(Mtx out, f32 t, f32 b, f32 l, f32 r, f32 n, f32 scaleS, f32 scaleT, f32 transS, f32 transT);
void C_MTXLightPerspective(Mtx out, f32 fovY, f32 aspect, f32 scaleS, f32 scaleT, f32 transS, f32 transT);
/* dol/mtx/mtx44.c */
void C_MTXPerspective(Mtx44 out, f32 fovY, f32 aspect, f32 n, f32 f);
void C_MTXFrustum(Mtx44 out, f32 top, f32 bottom, f32 left, f32 right, f32 near, f32 far);
void C_MTXOrtho(Mtx44 out, f32 top, f32 bottom, f32 left, f32 right, f32 near, f32 far);

#endif
