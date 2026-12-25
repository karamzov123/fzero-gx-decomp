#ifndef REL_MAIN_REL_BG_CAS_C_API_H
#define REL_MAIN_REL_BG_CAS_C_API_H

#include "game/main_rel/parts.h"
#include "types.h"
#include "game/machine_record.h"

/* rel/main_rel/bg_cas_c.c */
void emb_projection_draw_preview(MachineEmblem *emblem, f32 draw_scale);

void emb_projection_set_customize_selection(u8 category, MachineParts *part_models, MachinePart *selected_parts, u8 show_all);

#endif
