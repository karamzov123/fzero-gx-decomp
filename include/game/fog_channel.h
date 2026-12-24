#ifndef GAME_FOG_CHANNEL_H
#define GAME_FOG_CHANNEL_H

#include "types.h"

/* Fog type, range and colour. */
typedef struct FogKey {
    s8 type;
    f32 start;
    f32 end;
    u8 r;
    u8 g;
    u8 b;
    s8 enabled;
    s32 fade_frame;   /* 0x10: frames into the fade, 0x20 when done */
} FogKey;

/* One view's fog and the preset it is fading to. */
typedef struct FogChannel {
    FogKey key;
    struct FogChannel *src;
} FogChannel;

extern FogChannel stage_view_fogs[4];

#endif
