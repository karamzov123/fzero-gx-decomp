#ifndef GAME_MAIN_REL_COURSE_WORK_H
#define GAME_MAIN_REL_COURSE_WORK_H

#include "types.h"
#include "layout_check.h"
#include "game/spot_light.h"
#include "game/fog_channel.h"
#include "game/main_rel/rain.h"

/* The work memory behind current_background.unk_3C. Every course lays it out its own way; the course is the one whose
 * handlers run (the table in background.c, named by its "bg_*" strings). */

/* bg_lig's lightning: up to five flashes one after another, then a pause. */
typedef struct LightningWork {
    f32 brightness;
    s32 index;
    s32 count;
    f32 strengths[5];
    s32 delays[5];
    s32 pause; /* frames until the next series */
    s32 timer; /* frames until the next flash */
} LightningWork;

typedef struct BgLigCloud {
    Vec3 pos;
    Vec3 vel;
    Vec3 scale;
    f32 value;
    s16 phase;
    s16 step;
    s16 count;
} BgLigCloud;

/* bg_lig's rain on the ground: a noise texture that bends an animated 16x16 dot texture (bg_lig_init_rain_road_textures draws both). */
typedef struct RainRippleFrame {
    u8 pixels[0x100];
    u32 tex_obj[8];
} RainRippleFrame;

typedef struct RainRippleWork {
    u32 noise_tex_obj[8];
    u8 noise[0x200];
    RainRippleFrame frames[4][8]; /* by density and time */
    f32 offset_s;
    f32 offset_t;
    s16 densities[4];
    s16 levels[4]; /* density for each view, -1 for none */
    s16 scale_s;
    s16 scale_t;
} RainRippleWork;

/* bg_lig (mdlload.c, bg_lig.c) */
typedef struct BgLigWork {
    f32 view_distance[4]; /* squared distance from the camera to its target, at most 30 */
    u8 pad_0010[0x10];
    RainWork rain;
    u8 pad_C02C[0x14];
    LightningWork lightning;
    BgLigCloud sparks[4];
    u8 pad_C13C[0x4];
    RainRippleWork ripples;
    u8 pad_E77C[0x4];
    FogChannel saved_fog[4]; /* each view's fog before the lightning changed it; type -1 for none */
    SpotLightList spots;
    s32 object_index; /* of the course object of kind 10 */
} BgLigWork;

CHECK_SIZE(BgLigWork, 0xFD68);

/* bg_san's flags: an 11-wide grid of cloth nodes, joined by links, that moves the vertices of a flag model. */
typedef struct CourseFlagNode {
    u8 fixed; /* 1: held in place */
    u8 cleared_byte;
    u8 vtx_count; /* vertices at this node */
    u16 vtx_indices[4];
    u8 pad_C[4];
    Vec3 pos; /* position */
    Vec3 prev_pos; /* previous position */
    Vec3 rest_pos; /* rest position */
    Vec3 vel; /* velocity */
    f32 weight;  /* weight */
} CourseFlagNode;

typedef struct CourseFlagLink {
    CourseFlagNode *a;
    CourseFlagNode *b;
    f32 rest_len_sq; /* rest length squared */
} CourseFlagLink;

typedef struct CourseFlag {
    u32 cleared_word_00;
    void *model;
    u32 cleared_word_08;
    u32 node_count;
    u32 link_count;
    CourseFlagNode *nodes;
    CourseFlagLink *links;
    Vec3 *positions; /* the model's own vertices, put back when the flag is released */
} CourseFlag;

/* bg_san (bg_san.c) */
typedef struct BgSanWork {
    u8 pad_0000[0x6CC];
    void *distort_texture;
    void *unread_model_1_textures;
    SpotLightList spots;
    void *flag_model_a;
    void *flag_model_b;
} BgSanWork;

/* the part of its work that bg_san_c.c uses: the same distances and rain as bg_lig */
typedef struct BgSanRainWork {
    f32 view_distance[4];
    u8 pad_00010[0x14290];
    RainWork rain;
} BgSanRainWork;

/* bg_for (bg_san_d.c, bg_for.c) */
typedef struct BgForWork {
    SpotLightList spots;
    void *leaf_model;
    CourseFlare flare;
    void *green_light_model;
    s16 green_light_fade[4];
} BgForWork;

#endif
