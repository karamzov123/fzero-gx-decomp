#ifndef GAME_MOTES_H
#define GAME_MOTES_H

#include "dol/av_model_archive.h"
#include "types.h"
#include "game/vec3.h"

/* The motes that drift in front of the camera on some courses (bg_aur.c, bg_cas_d.c and spline_b.c each have their own
 * start, update and draw functions). They fill a cube of 6 units that is repeated around the camera. */
typedef struct Mote {
    Vec3 pos;
    Vec3 prev;
    Vec3 vel;
    f32 alpha;
    f32 size;
    f32 base_size;
    s32 life;       /* in frames; 0: free */
} Mote;

/* the work area of a course with COUNT motes */
#define MOTES(COUNT)                                                          \
    struct {                                                                  \
        struct AvTextureList *texture;                                                        \
        struct AvTextureList *texture2;                                                       \
        f32 camera_speed;   /* distance that the camera moved this frame */   \
        f32 density;        /* 0 to 1: how many of them are born */           \
        s32 active;                                                           \
        Mote motes[COUNT];                                                    \
    }

/* the model that carries their texture */
typedef struct MoteModel {
    u8 pad_00[0x24];
    struct AvTextureList *texture;
} MoteModel;

#endif
