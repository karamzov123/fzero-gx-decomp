#ifndef FONT_CALLBACK_H
#define FONT_CALLBACK_H

struct FontDrawPacket;
struct FontVertex;

typedef void (*FontVertexCallback)(const struct FontDrawPacket *packet, struct FontVertex *vertices);

#endif
