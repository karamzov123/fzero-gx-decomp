#ifndef GAME_COURSE_DATA_H
#define GAME_COURSE_DATA_H

#include "types.h"
#include "layout_check.h"
#include "game/skeleton.h"
#include "game/vec3.h"
#include "game/mtx34.h"
#include "rel/main_rel/background_curve.h"

/* The course file "stage/COLI_COURSE%02d.lz". stcoli.c loads it, turns its file offsets into addresses and owns the
 * one loaded copy (stcoli_data); the collision, car, camera and background code read it through these types. */

struct AvModel;

/* One stretch of a segment, bounded by two planes (distance and normal) with the course's centre line between them. */
typedef struct CourseCheckpoint {
    /* 0x00 */ f32 curve_start; /* position in the segment's curves */
    /* 0x04 */ f32 curve_end;
    /* 0x08 */ f32 start_distance;
    /* 0x0C */ Vec3 start_normal;
    /* 0x18 */ Vec3 start;
    /* 0x24 */ f32 end_distance;
    /* 0x28 */ Vec3 end_normal;
    /* 0x34 */ Vec3 end;
    /* 0x40 */ f32 track_start; /* distance along the course */
    /* 0x44 */ f32 track_end;
    /* 0x48 */ f32 width;
    /* 0x4C */ s8 joins_previous;
    /* 0x4D */ s8 joins_next;
    /* 0x4E */ u8 pad_4E[2];
} CourseCheckpoint;

/* Index of a curve in CourseTrackCurves. */
enum {
    TRACK_SCALE_X, TRACK_SCALE_Y, TRACK_SCALE_Z,
    TRACK_ROT_X, TRACK_ROT_Y, TRACK_ROT_Z,
    TRACK_POS_X, TRACK_POS_Y, TRACK_POS_Z,
    TRACK_CURVE_COUNT
};

/* Scale, rotation and position curves of a track node, three of each. */
typedef struct CourseTrackCurves {
    /* 0x00 */ s32 counts[9];
    /* 0x24 */ BackgroundCurveKey *keys[9];
} CourseTrackCurves;

/* Where the walls of a flat road stand. */
typedef struct CourseWallFrame {
    f32 mtx[3][4];
    f32 width;
} CourseWallFrame;

/* CourseTrackNode.flags; ColiProbe.m_search gathers them from the nodes of a road */
#define ROAD_OUTSIDE 0x1  /* of a cylinder or capsule: the cars drive on the outside */
#define ROAD_NO_COLLISION 0x2
#define ROAD_LEFT_WALL 0x400
#define ROAD_RIGHT_WALL 0x800
#define ROAD_LEFT_WALL_FRAME 0x1000  /* wall_frame places the wall */
#define ROAD_RIGHT_WALL_FRAME 0x2000
#define ROAD_MARK_LAVA 0x20000  /* a strip on the road, like the next three */
#define ROAD_MARK_DIRT 0x40000
#define ROAD_MARK_ICE 0x80000
#define ROAD_MARK_PIT 0x100000
#define ROAD_MARKS 0x1E0000
#define ROAD_MODULATED 0x200000  /* the shape of the road: this and the next four */
#define ROAD_CAPSULE 0x400000
#define ROAD_OPEN_CYLINDER 0x800000
#define ROAD_CYLINDER 0x1000000
#define ROAD_FLAT 0x2000000
#define ROAD_BRANCH 0x4000000  /* one of several parallel roads */

/* A node of the tree that describes the surface of a segment (0x50 bytes). */
typedef struct CourseTrackNode {
    /* 0x00 */ u32 flags;
    /* 0x04 */ CourseTrackCurves *curves;
    /* 0x08 */ CourseWallFrame *wall_frame;
    /* 0x0C */ s32 child_count;
    /* 0x10 */ struct CourseTrackNode *children;
    /* 0x14 */ Vec3 scale;
    /* 0x20 */ Vec3 rot;
    /* 0x2C */ Vec3 pos;
    /* 0x38 */ u32 draw_area_flags;
    /* 0x3C */ f32 right_height; /* of the walls beside the road */
    /* 0x40 */ f32 left_height;
    /* 0x44 */ u8 pad_44[8];
    /* 0x4C */ s32 branch;
} CourseTrackNode;

typedef struct CourseSegment {
    /* 0x00 */ s32 checkpoint_count; /* more than one where the course splits */
    /* 0x04 */ CourseCheckpoint *checkpoints;
    /* 0x08 */ CourseTrackNode *track;
} CourseSegment;

/* A model at one distance. */
typedef struct CourseModelLod {
    /* 0x00 */ u32 flags;
    /* 0x04 */ char *name;
    /* 0x08 */ struct AvModel *model; /* found by name after loading */
    /* 0x0C */ f32 threshold;
} CourseModelLod;

/* A collision triangle. The plane is normal * p + distance = 0; an edge normal lies in it and points to the inside. */
typedef struct CourseTriangle {
    /* 0x00 */ f32 distance;
    /* 0x04 */ Vec3 normal;
    /* 0x10 */ Vec3 vertices[3];
    /* 0x34 */ Vec3 edge_normals[3];
} CourseTriangle;

CHECK_SIZE(CourseTriangle, 0x58);

typedef struct CourseQuad {
    /* 0x00 */ f32 distance;
    /* 0x04 */ Vec3 normal;
    /* 0x10 */ Vec3 vertices[4];
    /* 0x40 */ Vec3 edge_normals[4];
} CourseQuad;

CHECK_SIZE(CourseQuad, 0x70);

/* What the tests see of either: count vertices, then count edge normals. */
typedef struct CoursePoly {
    /* 0x00 */ f32 distance;
    /* 0x04 */ Vec3 normal;
    /* 0x10 */ Vec3 vertices[1];
} CoursePoly;

/* Collision triangles and quads of a placed object. */
typedef struct CourseMesh {
    /* 0x00 */ u32 flags;
    /* 0x04 */ Vec3 center;
    /* 0x10 */ f32 radius;
    /* 0x14 */ s32 triangle_count;
    /* 0x18 */ s32 quad_count;
    /* 0x1C */ CourseTriangle *triangles;
    /* 0x20 */ CourseQuad *quads;
} CourseMesh;

/* CourseModelSet.flags */
#define LODS_LAST_FADES 0x1  /* the last entry is no model: it fades out between the last two thresholds */
#define LODS_BY_DISTANCE 0x2  /* the thresholds are distances, not sizes on the screen */
#define LODS_SECOND_FADE 0x40  /* two more entries at the end hold the range of a second fade */
#define LODS_SECOND_BY_DISTANCE 0x80  /* that range is a distance */
#define LODS_GEOMETRY_ONLY 0x20  /* the materials are already set: for many copies in a row */
#define LODS_BY_VIEW_COUNT 0x100  /* the thresholds are those of background_lod_table_1view and its neighbors */
#define LODS_FADES (LODS_LAST_FADES | LODS_SECOND_FADE)

typedef struct CourseModelSet {
    /* 0x00 */ u32 flags;
    /* 0x04 */ s32 count;
    /* 0x08 */ CourseModelLod *lods;
    /* 0x0C */ CourseMesh *mesh;
} CourseModelSet;

/* A curve that remembers, for each of four views, the key it used last. */
typedef struct CourseObjectTrack {
    /* 0x00 */ s32 cursor[4];
    /* 0x10 */ s32 count;
    /* 0x14 */ BackgroundCurveKey *keys;
} CourseObjectTrack;

typedef struct CourseObjectAnim {
    /* 0x000 */ f32 start;
    /* 0x004 */ f32 end;
    /* 0x008 */ s32 frame[4];
    /* 0x018 */ u32 mask; /* trigger volumes that start the animation */
    /* 0x01C */ CourseObjectTrack scale[3];
    /* 0x064 */ CourseObjectTrack rot[3];
    /* 0x0AC */ CourseObjectTrack pos[3];
    /* 0x0F4 */ CourseObjectTrack visible;
    /* 0x10C */ CourseObjectTrack transparency;
} CourseObjectAnim;

/* The texture scroll speeds of a placed object, and where the object was before this frame (for the collision with
 * moving objects). */
typedef struct CourseObjectMotion {
    /* 0x00 */ f32 *uv_scroll[4]; /* u and v speed of up to four textures */
    /* 0x10 */ Vec3 pos;
    /* 0x1C */ s16 rot_x;
    /* 0x1E */ s16 rot_y;
    /* 0x20 */ s16 rot_z;
    /* 0x22 */ u16 pad_22;
    /* 0x24 */ Vec3 scale;
} CourseObjectMotion;

typedef struct CourseMotionRange {
    /* 0x00 */ s32 lo;
    /* 0x04 */ s32 hi;
    /* 0x08 */ u8 motion;
    /* 0x09 */ u8 lap_flags;
    /* 0x0A */ u8 pad_A;
    /* 0x0B */ s8 trigger_area;
    /* 0x0C */ s32 frame[4];
} CourseMotionRange;

typedef struct CourseObjectSkeleton {
    /* 0x00 */ s32 kind; /* index of the skeleton file, set when it is loaded */
    /* 0x04 */ Skeleton *skeleton;
    /* 0x08 */ s32 count;
    /* 0x0C */ CourseMotionRange *ranges;
} CourseObjectSkeleton;

/* CourseObject.flags */
#define OBJECT_LAPS 0xE0  /* drawn only in some laps: background.lap_mask */
#define OBJECT_TOWARD_VIEW 0x400  /* drawn nearer than it is */
#define OBJECT_SKINNED 0x1000  /* loads a skeleton and its motions */
#define OBJECT_MOVES 0x20000  /* keeps its last transform for the collision */
#define OBJECT_TRIGGERED 0x40000  /* starts when a machine enters a trigger area */
#define OBJECT_VISIBLE 0x800000  /* in this frame */
#define OBJECT_MINE_HIT 0x20000000  /* a mine that a machine touched in this frame */
#define OBJECT_MINE_SPENT 0x40000000  /* has gone off: burns like lava, another model */
#define OBJECT_SEMI_OPAQUE 0x80010  /* writes destination alpha 128 */
#define OBJECT_NO_Z_WRITE 0x800
#define OBJECT_UV_SCROLL 0x1E000  /* one bit per texture matrix */
#define OBJECT_ALWAYS_IMMEDIATE 0x200000  /* not through the ordering table */
#define OBJECT_IMMEDIATE_FIRST 0x400000  /* the opaque part now, the rest through the ordering table */
#define OBJECT_ADD_COLOR 0x1000000
#define OBJECT_LIGHTS 0xE000000  /* one bit per light callback */
#define OBJECT_LIGHT(n) (0x2000000 << (n))  /* n: 0 to 2 */
#define OBJECT_WOBBLES 0x100000  /* swings around its place */
#define OBJECT_BILLBOARD 0x300  /* turns to the camera: the two bits are the mode */
#define OBJECT_HIDDEN 0x80000000

/* A placed object (0x40 bytes). */
typedef struct CourseObject {
    /* 0x00 */ u32 flags; /* OBJECT_*; the low bits choose the numbers of views */
    /* 0x04 */ u32 draw_area_mask;
    /* 0x08 */ CourseModelSet *models;
    /* 0x0C */ Vec3 pos;
    /* 0x18 */ s16 rot_x;
    /* 0x1A */ s16 rot_y;
    /* 0x1C */ s16 rot_z;
    /* 0x1E */ u16 anim_flags; /* 1: hold the last frame of the animation */
    /* 0x20 */ Vec3 scale;
    /* 0x2C */ f32 transparency; /* 1: invisible */
    /* 0x30 */ CourseObjectAnim *anim;
    /* 0x34 */ CourseObjectMotion *motion;
    /* 0x38 */ CourseObjectSkeleton *skeleton;
    /* 0x3C */ void *matrix; /* used instead of pos, rot and scale when present */
} CourseObject;

typedef struct CourseInstance {
    /* 0x00 */ CourseModelSet *models;
    /* 0x04 */ Vec3 pos;
    /* 0x10 */ s16 rot_x;
    /* 0x12 */ s16 rot_y;
    /* 0x14 */ s16 rot_z;
    /* 0x16 */ u8 pad_16[2];
    /* 0x18 */ Vec3 scale;
} CourseInstance;

typedef struct CourseCellExtra {
    /* 0x00 */ Vec3 center;
    /* 0x0C */ f32 radius;
} CourseCellExtra;

/* The static collision and scenery of a course (cell 0) or of one of its moving parts (0x4B0 bytes). */
typedef struct CourseCell {
    /* 0x000 */ Vec3 pos;
    /* 0x00C */ s16 rot_x;
    /* 0x00E */ s16 rot_y;
    /* 0x010 */ s16 rot_z;
    /* 0x012 */ u16 anim_flags; /* 1: do not repeat the animation */
    /* 0x014 */ BackgroundCurve *anim; /* rotation x, y, z, position x, y, z */
    /* 0x018 */ Vec3 origin;
    /* 0x024 */ CourseTriangle *triangles;
    /* 0x028 */ s16 **triangle_grids[14]; /* per surface kind, columns * rows lists that end with -1 */
    /* 0x060 */ f32 grid_x;
    /* 0x064 */ f32 grid_z;
    /* 0x068 */ f32 grid_width;
    /* 0x06C */ f32 grid_depth;
    /* 0x070 */ s32 columns;
    /* 0x074 */ s32 rows;
    /* 0x078 */ CourseQuad *quads;
    /* 0x07C */ s16 **quad_grids[14];
    /* 0x0B4 */ u8 pad_0B4[4];
    /* 0x0B8 */ void *first_relocated_ptr;
    /* 0x0BC */ u8 pad_0BC[4];
    /* 0x0C0 */ void *second_relocated_ptr;
    /* 0x0C4 */ u8 pad_0C4[4];
    /* 0x0C8 */ void *third_relocated_ptr;
    /* 0x0CC */ u8 pad_0CC[4];
    /* 0x0D0 */ void *fourth_relocated_ptr;
    /* 0x0D4 */ u32 instance_count;
    /* 0x0D8 */ CourseInstance *instances;
    /* 0x0DC */ u32 model_count;
    /* 0x0E0 */ CourseModelSet **models;
    /* 0x0E4 */ u8 pad_0E4[4];
    /* 0x0E8 */ void *fifth_relocated_ptr;
    /* 0x0EC */ u8 pad_0EC[8];
    /* 0x0F4 */ CourseCellExtra *extra;
    /* 0x0F8 */ u8 pad_0F8[0xC];
    /* 0x104 */ u32 flags;
    /* 0x108 */ f32 start; /* frames of the animation; the course's own range when both are 0 */
    /* 0x10C */ f32 end;
    /* 0x110 */ f32 *uv_scroll[4];
    /* 0x120 */ u8 pad_120[0x390];
} CourseCell;

/* The current placement of a cell. */
typedef struct CourseCellState {
    /* 0x00 */ u32 flags;
    /* 0x04 */ u8 pad_04[4];
    /* 0x08 */ Vec3 pos;
    /* 0x14 */ Vec3 previous_offset;
    /* 0x20 */ s16 rot_x;
    /* 0x22 */ s16 rot_y;
    /* 0x24 */ s16 rot_z;
    /* 0x26 */ s16 previous_rot_x;
    /* 0x28 */ s16 previous_rot_y;
    /* 0x2A */ s16 previous_rot_z;
    /* 0x2C */ Mtx matrix;
    /* 0x5C */ Mtx previous_matrix;
    /* 0x8C */ Vec3 center;
    /* 0x98 */ f32 radius;
    /* 0x9C */ u32 kept_on_reset; /* kept when the cells are reset */
} CourseCellState;

/* CourseVolume.flags. The other bits below 0x10000 mean something else in every course, those above it start animations. */
#define VOLUME_NO_MOTES 0x1000   /* no floating dust */
#define VOLUME_DARK 0x2000       /* machines get darker, as in a tunnel */
#define VOLUME_AREA_FOG 0x4000   /* the second fog of the course */
#define VOLUME_ANIMATIONS 0xFFFF0000

/* A box that sets flags for what is inside it. */
typedef struct CourseVolume {
    /* 0x00 */ Vec3 pos;
    /* 0x0C */ s16 rot_x;
    /* 0x0E */ s16 rot_y;
    /* 0x10 */ s16 rot_z;
    /* 0x12 */ u8 pad_12[2];
    /* 0x14 */ Vec3 size;
    /* 0x20 */ u32 flags;
} CourseVolume;

/* anim_flags of a course object and of its skeleton */
#define ANIM_NO_REPEAT 0x1  /* stays at the last frame */
#define ANIM_SHIFTED 0x80  /* starts later by current_background.anim_time_offset */
#define ANIM_HIDDEN_NOVICE 0x100  /* not there on this difficulty of a story chapter */
#define ANIM_HIDDEN_STANDARD 0x200
#define ANIM_HIDDEN_EXPERT 0x400
#define ANIM_HIDDEN_ANY 0xF00
#define ANIM_CLOCK_SHIFT 14  /* the two highest bits choose the clock */

/* CourseSpawn.flags */
#define SPAWN_SMOKE 0x2        /* puffs of smoke (bg_for_spawn_smoke) */
#define SPAWN_FLAG0 0x40000000 /* a physics object PHYS_TYPE_FLAG0 */
#define SPAWN_ETANK 0x80000000 /* a physics object PHYS_TYPE_ETANK */

/* A placed effect or physics object. */
typedef struct CourseSpawn {
    /* 0x00 */ Vec3 pos;
    /* 0x0C */ s16 rot_x;
    /* 0x0E */ s16 rot_y;
    /* 0x10 */ s16 rot_z;
    /* 0x12 */ u8 pad_12[2];
    /* 0x14 */ Vec3 scale; /* or a second position */
    /* 0x20 */ u32 flags;
} CourseSpawn;

typedef struct CourseGate {
    /* 0x00 */ Vec3 pos;
    /* 0x0C */ s16 rot_x;
    /* 0x0E */ s16 rot_y;
    /* 0x10 */ s16 rot_z;
    /* 0x12 */ u8 pad_12[2];
    /* 0x14 */ f32 width;
    /* 0x18 */ f32 height;
    /* 0x1C */ u8 pad_1C[4];
    /* 0x20 */ u32 round;
} CourseGate;

/* A physics object that the story mode or the course places (0x38 bytes). */
typedef struct CourseStoryObject {
    /* 0x00 */ u8 pad_00[2];
    /* 0x02 */ u8 delay;
    /* 0x03 */ u8 group; /* low four bits: story difficulty */
    /* 0x04 */ Vec3 size;
    /* 0x10 */ BackgroundCurve *anim; /* rotation x, y, z, position x, y, z */
    /* 0x14 */ Vec3 scale;
    /* 0x20 */ Vec3 rot;
    /* 0x2C */ Vec3 pos;
} CourseStoryObject;

typedef struct CourseModelRecord {
    /* 0x00 */ CourseModelSet *models;
    /* 0x04 */ u8 pad_04[0x20];
} CourseModelRecord;

typedef struct CourseRecord70 {
    /* 0x00 */ void *relocated_ptr_00;
    /* 0x04 */ u8 pad_04[0x20];
    /* 0x24 */ void *relocated_ptr_24;
    /* 0x28 */ u8 pad_28[4];
    /* 0x2C */ void *relocated_ptr_2C;
    /* 0x30 */ u8 pad_30[4];
    /* 0x34 */ void *relocated_ptr_34;
    /* 0x38 */ u8 pad_38[4];
    /* 0x3C */ void *relocated_ptr_3C;
    /* 0x40 */ u8 pad_40[4];
    /* 0x44 */ void *relocated_ptr_44;
    /* 0x48 */ u8 pad_48[4];
    /* 0x4C */ void *relocated_ptr_4C;
    /* 0x50 */ u8 pad_50[4];
    /* 0x54 */ void *relocated_ptr_54;
    /* 0x58 */ u8 pad_58[4];
    /* 0x5C */ void *relocated_ptr_5C;
    /* 0x60 */ u8 pad_60[0x10];
} CourseRecord70;

typedef struct CourseRecordA0 {
    /* 0x00 */ u8 pad_00[0xC];
    /* 0x0C */ void *relocated_ptr_0C;
    /* 0x10 */ u8 pad_10[4];
    /* 0x14 */ void *relocated_ptr_14;
    /* 0x18 */ u8 pad_18[4];
    /* 0x1C */ void *relocated_ptr_1C;
    /* 0x20 */ u8 pad_20[0x80];
} CourseRecordA0;

typedef struct CourseFile {
    /* 0x00 */ f32 start; /* frames of the course's own animation */
    /* 0x04 */ f32 end;
    /* 0x08 */ s32 segment_count;
    /* 0x0C */ CourseSegment *segments;
    /* 0x10 */ u8 pad_10[4];
    /* 0x14 */ void *cpu_zone_list;
    /* 0x18 */ s32 cell_count;
    /* 0x1C */ CourseCell *cells;
    /* 0x20 */ void *relocated_ptr_20;
    /* 0x24 */ f32 *min_y; /* below this and 900 units more, a machine has fallen off */
    /* 0x28 */ u8 pad_28[4];
    /* 0x2C */ void *relocated_ptr_2C;
    /* 0x30 */ u8 pad_30[0xC];
    /* 0x3C */ void *relocated_ptr_3C;
    /* 0x40 */ u8 pad_40[4];
    /* 0x44 */ void *relocated_ptr_44;
    /* 0x48 */ s32 object_count;
    /* 0x4C */ s32 first_solid_object;
    /* 0x50 */ s32 first_trigger_object;
    /* 0x54 */ CourseObject *objects;
    /* 0x58 */ u8 pad_58[4];
    /* 0x5C */ s32 model_record_count;
    /* 0x60 */ CourseModelRecord *model_records;
    /* 0x64 */ s32 model_set_count;
    /* 0x68 */ CourseModelSet *model_sets;
    /* 0x6C */ s32 word_count;
    /* 0x70 */ void **words;
    /* 0x74 */ s32 record70_count;
    /* 0x78 */ CourseRecord70 *records70;
    /* 0x7C */ u8 pad_7C;
    /* 0x7D */ u8 is_open; /* 1: a stretch that does not lead back to its start */
    /* 0x7E */ u8 pad_7E[2];
    /* 0x80 */ BackgroundCurve *fog_curves; /* six curves */
    /* 0x84 */ s8 *fog_type;
    /* 0x88 */ s32 recordA0_count;
    /* 0x8C */ CourseRecordA0 *recordsA0;
    /* 0x90 */ f32 *length;
    /* 0x94 */ s32 effect_volume_count;
    /* 0x98 */ CourseVolume *effect_volumes;
    /* 0x9C */ s32 trigger_volume_count;
    /* 0xA0 */ CourseVolume *trigger_volumes;
    /* 0xA4 */ s32 spawn_count;
    /* 0xA8 */ CourseSpawn *spawns;
    /* 0xAC */ s32 gate_count;
    /* 0xB0 */ CourseGate *gates;
    /* 0xB4 */ s32 story_object_count;
    /* 0xB8 */ CourseStoryObject *story_objects;
    /* 0xBC */ s16 **segment_grid; /* columns * rows lists of segments that end with -1 */
    /* 0xC0 */ f32 grid_x;
    /* 0xC4 */ f32 grid_z;
    /* 0xC8 */ f32 grid_width;
    /* 0xCC */ f32 grid_depth;
    /* 0xD0 */ s32 grid_columns;
    /* 0xD4 */ s32 grid_rows;
} CourseFile;

#endif
