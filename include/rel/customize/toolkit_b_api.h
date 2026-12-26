#ifndef REL_CUSTOMIZE_TOOLKIT_B_API_H
#define REL_CUSTOMIZE_TOOLKIT_B_API_H

#include "types.h"
#include "game/emb_projection.h"
#include "game/vec3.h"

/* rel/customize/toolkit_b.c */
void CD_PartsShopDisp(void *context);
void CD_PartsSelDisp(void *context);
void CD_ColChgDisp(void *context);
void CD_CarShopDisp(void *context);
void CD_FZCarSelDisp(void *context);
void CD_SaveNoSel(void *context);
void CD_ShopTopDisp(void *context);
void CD_ItemShopDisp(void *context);
void customize_main_noop(void);
void CustomizeMemcardDisp(void *context);
void CustomizeTopDisp(void *context);
void customize_draw_emblem_paste_view(
    MachineRecord *colors, EmbProjection *projection, Vec3 from, Vec3 to, S16Vec3 angles, f32 time, f32 duration);

#endif
