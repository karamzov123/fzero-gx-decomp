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

/* SpotLight.flags; without a color bit the color changes with time */
#define SPOT_NO_FADE 0x8000000  /* as bright when it points away from the camera */
#define SPOT_BLUE 0x10000000
#define SPOT_RED 0x20000000
#define SPOT_ON_OBJECT 0x40000000  /* place, size and turn come from the course object */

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

void spot_light_init_peek(SpotLight *light);
void spot_light_exit(SpotLight *light);
void spot_light_update_rot(SpotLight *light, u32 view_count_mask);
void spot_light_draw(SpotLight *light, u32 view_count_mask);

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

void sun_flare_init(CourseFlare *flare, f32 target, u32 count);
void sun_flare_exit(CourseFlare *flare);
void sun_flare_draw(CourseFlare *flare);

#endif
