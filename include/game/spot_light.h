#ifndef GAME_SPOT_LIGHT_H
#define GAME_SPOT_LIGHT_H

#include "types.h"
#include "game/vec3.h"
#include "game/course_data.h"

/* One screen point whose depth and alpha are read back after the frame is drawn (background_c.c). */
typedef struct PeekZPoint {
    s16 x;
    s16 y;
    u32 depth; /* 0 asks for a new reading */
    u8 alpha;
} PeekZPoint;

/* A request for `count` points, linked into the list that peek_z_exec walks. */
typedef struct PeekZNode {
    struct PeekZNode *next;
    s32 count;
    PeekZPoint *points;
} PeekZNode;

void peek_z_add_node(PeekZNode *node);
void peek_z_remove_node(PeekZNode *node);

/* A light beam attached to a course object (0xAC bytes; the "SPOT LIGHT" of the retail messages). */
typedef struct SpotLight {
    CourseObject *object;
    u8 pad_04[0x04];
    u32 flags;
    Vec3 pos;
    f32 length;
    u8 pad_1C[0x04];
    f32 radius;
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    Vec3 color;
    Vec3 points[4];
    s32 point_count;
    f32 visibility;
    PeekZNode peek;
    PeekZPoint peek_points[4];
} SpotLight;

typedef struct SpotLightList {
    s32 count;
    SpotLight lights[32];
} SpotLightList;

void fn_1_103090(SpotLight *light);
void fn_1_1030A4(SpotLight *light);
void fn_1_1030D4(SpotLight *light, void *arg);
void fn_1_103264(SpotLight *light, void *arg);

typedef struct CourseFlarePeek {
    PeekZNode node;
    PeekZPoint points[20];
} CourseFlarePeek;

/* The sun flare of a course: up to 20 sampled points per viewport. */
typedef struct CourseFlare {
    CourseObject *object;
    Vec3 offsets[4][20];
    f32 visibility[4][20];
    f32 target[4];
    f32 count[4];
    Vec3 points[4][20];
    CourseFlarePeek peek[4];
    struct AvModel *model;
} CourseFlare;

void fn_1_103D28(CourseFlare *flare, f32 target, u32 count);
void fn_1_103F10(CourseFlare *flare);
void fn_1_103F58(CourseFlare *flare);

#endif
