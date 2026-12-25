#ifndef REL_CUSTOMIZE_TOOLKIT_RENDER_H
#define REL_CUSTOMIZE_TOOLKIT_RENDER_H

#include "types.h"
#include "font_callback.h"

#include "font_color.h"

void font_set_vertex_callback(FontVertexCallback callback);
void sprite_outline_callback(const struct FontDrawPacket *packet, struct FontVertex *vertices);
void customize_draw_custom_car_spec(s16 id, s16 body, s16 cockpit, s16 booster, FontVertexCallback callback, f32 alpha);
void customize_draw_car_spec(s16 id, FontVertexCallback callback, f32 alpha);
void customize_set_scissor(const struct FontDrawPacket *packet, struct FontVertex *vertices);
void customize_set_slot_scissor(const struct FontDrawPacket *packet, struct FontVertex *vertices);
void customize_set_scissor_outline(const struct FontDrawPacket *packet, struct FontVertex *vertices);

#endif
