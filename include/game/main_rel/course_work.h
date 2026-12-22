#ifndef GAME_MAIN_REL_COURSE_WORK_H
#define GAME_MAIN_REL_COURSE_WORK_H

#include "types.h"
#include "game/spot_light.h"

/* The work memory behind lbl_1_data_2A7E0.unk_3C. Every course lays it out its own way; the course is the one whose
 * handlers run (the table in background.c, named by its "bg_*" strings). */

/* bg_lig (mdlload.c, bg_lig.c) */
typedef struct BgLigWork {
    u8 pad_0000[0xE7E0];
    SpotLightList spots;
    u32 unk_FD64;
} BgLigWork;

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

/* bg_for (bg_san_d.c, bg_for.c) */
typedef struct BgForWork {
    SpotLightList spots;
    void *unk_1584;
    CourseFlare flare;
    void *unk_2260;
    s16 unk_2264[4];
} BgForWork;

#endif
