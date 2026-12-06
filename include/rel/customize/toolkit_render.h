#ifndef REL_CUSTOMIZE_TOOLKIT_RENDER_H
#define REL_CUSTOMIZE_TOOLKIT_RENDER_H

#include "types.h"
#include "font_callback.h"

#include "font_color.h"

void fn_1_49738(FontVertexCallback callback);
void fn_1_5233C(const struct FontDrawPacket *packet, struct FontVertex *vertices);
void fn_3_1C278(s16 id, s16 a, s16 b, s16 c, FontVertexCallback color, f32 alpha);
void fn_3_1C8D0(s16 id, FontVertexCallback color, f32 alpha);
void fn_3_2406C(const struct FontDrawPacket *packet, struct FontVertex *vertices);
void fn_3_240A4(const struct FontDrawPacket *packet, struct FontVertex *vertices);
void fn_3_240DC(const struct FontDrawPacket *packet, struct FontVertex *vertices);

#endif
