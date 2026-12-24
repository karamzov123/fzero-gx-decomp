#ifndef DOL_GX_TABLES_H
#define DOL_GX_TABLES_H

#include "types.h"

#include "dolphin/gx/GXRenderMode.h"

/* GXFrameBuf.c's render modes */
extern GXRenderModeObj GXNtsc480IntDf;
extern GXRenderModeObj GXNtsc480Int;
extern GXRenderModeObj GXNtsc480Prog;
extern GXRenderModeObj GXMpal480IntDf;
extern GXRenderModeObj GXPal528IntDf;
extern GXRenderModeObj GXEurgb60Hz480IntDf;

extern GXRenderModeObj *av_system_render_mode_ptr; /* the render mode in use */
extern GXRenderModeObj av_system_render_mode;  /* the one in use after the overscan adjustment */

void VIConfigure(const GXRenderModeObj *rm);
void GXAdjustForOverscan(const GXRenderModeObj *rmin, GXRenderModeObj *rmout, u16 hor, u16 ver);
void GXSetCopyFilter(u8 aa, const u8 sample_pattern[12][2], u8 vf, const u8 vfilter[7]);
f32 GXGetYScaleFactor(u16 efbHeight, u16 xfbHeight);

#endif
