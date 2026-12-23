#ifndef GAME_MAIN_REL_COURSE_WORK_H
#define GAME_MAIN_REL_COURSE_WORK_H

#include "types.h"
#include "layout_check.h"
#include "game/spot_light.h"
#include "game/fog_channel.h"
#include "game/main_rel/rain.h"

/* The work memory behind lbl_1_data_2A7E0.unk_3C. Every course lays it out its own way; the course is the one whose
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

typedef struct MdlSpark {
    Vec3 pos;
    Vec3 vel;
    Vec3 scale;
    f32 value;
    s16 phase;
    s16 step;
    s16 count;
} MdlSpark;

/* bg_lig's rain on the ground: a noise texture that bends an animated 16x16 dot texture (fn_1_D4964 draws both). */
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
    MdlSpark sparks[4];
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
    u8 unk_0; /* 1: held in place */
    u8 unk_1;
    u8 unk_2; /* vertices at this node */
    u16 unk_4[4];
    u8 pad_C[4];
    Vec3 unk_10; /* position */
    Vec3 unk_1C; /* previous position */
    Vec3 unk_28; /* rest position */
    Vec3 unk_34; /* velocity */
    f32 unk_40;  /* weight */
} CourseFlagNode;

typedef struct CourseFlagLink {
    CourseFlagNode *unk_0;
    CourseFlagNode *unk_4;
    f32 unk_8; /* rest length squared */
} CourseFlagLink;

typedef struct CourseFlag {
    u32 unk_0;
    void *model;
    u32 unk_8;
    u32 node_count;
    u32 link_count;
    CourseFlagNode *nodes;
    CourseFlagLink *links;
    Vec3 *positions; /* the model's own vertices, put back when the flag is released */
} CourseFlag;

/* bg_san (bg_san.c) */
typedef struct BgSanWork {
    u8 pad_0000[0x6D4];
    SpotLightList spots;
    void *unk_1C58;
    void *unk_1C5C;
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
    void *unk_1584;
    CourseFlare flare;
    void *unk_2260;
    s16 unk_2264[4];
} BgForWork;

#endif
