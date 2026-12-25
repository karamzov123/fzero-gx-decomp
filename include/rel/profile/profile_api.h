#ifndef REL_PROFILE_PROFILE_API_H
#define REL_PROFILE_PROFILE_API_H

#include "game/main_rel/car_types.h"
#include "game/render_view.h"
#include "rel/profile/profile_state.h"
#include "types.h"
#include "font.h"

/* rel/profile/profile.c */
void profile_set_scissor(const FontDrawPacket *packet, FontVertex *vertices);

extern RenderView profile_render_views[2];
extern ProfileMachineText *profile_machine_texts[41];
extern Car profile_machines[41];
extern s16 profile_pilot_list[41];
extern s16 profile_pilot_count;
extern s16 profile_bio_line_count[4];

#endif
