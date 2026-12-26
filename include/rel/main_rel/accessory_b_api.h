#ifndef REL_MAIN_REL_ACCESSORY_B_API_H
#define REL_MAIN_REL_ACCESSORY_B_API_H

#include "types.h"
#include "font.h"
#include "game/vec3.h"

/* rel/main_rel/accessory_b.c */
void check_reset(void);
void Check(void *context);
void CheckDisp(void *context);
void check_draw_overhead_tags(void);
void check_draw_marker_tag(
    void *mtx, struct Vec3 *normal, char *text, void *model, u8 is_view_space, u8 is_rival, u8 is_low, f32 persp_tan);
void check_setup_tag_ortho(const FontDrawPacket *packet, FontVertex *vertices);
s8 check_get_car_with_port(s8 car_index);

#endif
