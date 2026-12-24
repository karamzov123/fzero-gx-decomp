#ifndef GAME_SCENE_WORK_H
#define GAME_SCENE_WORK_H

/* The scene work block: three locked-cache blocks (0xC00 bytes) that game_main.c takes from av_system_alloc_lc_blocks(3) and
   main_rel's render, culling and collision code share through game_scene_work. Every subsystem owns its own range:
   ord_tbl.c the draw-order table (0x30 and 0x1A0), frustum.c the view frustum (0x50), objput.c four light
   matrices (0xE0), coli.c / coli_b.c the collision state (0x1B0), game.c the race time (0x8B4), sprite.c the
   sorted text-packet indices (0x8B8); the vector at 0xD4 is scratch that many callers reuse. The ranges were
   recovered from eleven private views of the block, which agree (ColiState ends exactly where the race time
   begins). Hand-owned. */
#include "types.h"
#include "game/vec3.h"

/* frustum.c */
typedef Vec3 FrustumVec;
typedef S16Vec3 FrustumAngles;

typedef struct Frustum {
    FrustumVec eye;
    FrustumVec worldNormals[4];
    FrustumVec viewNormals[4];
    FrustumAngles rot;
    f32 fov;
    f32 aspect;
    f32 offsetX;
    f32 offsetY;
} Frustum;

/* ord_tbl.c */
typedef struct OrdTblNode {
    struct OrdTblNode *next;
    void (*drawFunc)(struct OrdTblNode *);
} OrdTblNode;

/* Casts a draw function that takes its own node type. */
typedef void (*OrdTblDrawFunc)(OrdTblNode *);

/* coli.c, coli_b.c */
struct TrackQuery;

typedef struct ColiContact {
    s32 branch;
    s32 sect;
    f32 ratio;
    u32 flags;
    f32 t;
    Vec3 point;
    Vec3 normal;
    Vec3 correction;
    Vec3 position;
    u32 *link;
} ColiContact;

typedef struct ColiProbe {
    u8 pad_0[0x30];
    Vec3 scale;
    f32 capsule_flat_width;
    f32 capsule_diameter;
    Vec3 pos;
    Vec3 forward;
    Vec3 up;
    f32 road_flat_width;
    f32 hcylin;
    Vec3 floor_pos;
    u32 m_search;
} ColiProbe;

typedef struct ColiVolume {
    f32 mtx[3][4];
    Vec3 scale;
    f32 height;
} ColiVolume;

typedef struct ColiState {
    f32 radius;
    f32 half_width;
    s32 branch_count;
    s32 branch;
    s32 sect;
    f32 ratio;
    u32 node_flags;
    s32 branch_record_count;
    s32 num_volumes;
    u32 surface_flags;
    s32 match_any_branch;
    f32 capsule_flat_width;
    f32 capsule_diameter;
    ColiContact hits[5];
    ColiContact contacts[8];
    s32 contact_ids[8];
    s32 num_contacts;
    ColiProbe probes[4];
    ColiVolume volumes[4];
    struct TrackQuery *ctx;
} ColiState;

typedef struct SceneWork {
    /* 0x000 */ f32 prev_view_mtx[3][4];          /* camera.c saves mathutil matrix B here; bg_* and effect.c reload it */
    /* 0x030 */ OrdTblNode *entries;      /* ord_tbl.c: depth buckets (background.c halves them per viewport) */
    /* 0x034 */ s32 maxEntries;
    /* 0x038 */ f32 depthOffset;
    /* 0x03C */ f32 minDepth;
    /* 0x040 */ f32 maxDepth;
    /* 0x044 */ OrdTblNode *lastEntry;
    /* 0x048 */ OrdTblNode *firstEntry;
    /* 0x04C */ f32 depthRange;
    /* 0x050 */ Frustum frustum;
    /* 0x0D4 */ Vec3 scratchVec;          /* frustum view point, collision delta, shadow position, camera direction */
    /* 0x0E0 */ f32 texMtxs[4][3][4];      /* objput.c */
    /* 0x1A0 */ u8 *currPtr;              /* ord_tbl.c: node allocation buffer */
    /* 0x1A4 */ u8 *initPtr;
    /* 0x1A8 */ u32 initSize;
    /* 0x1AC */ u32 currSize;
    /* 0x1B0 */ ColiState coli;
    /* 0x8B4 */ u8 race_min;               /* game.c: race time minutes, seconds, milliseconds */
    /* 0x8B5 */ u8 race_sec;
    /* 0x8B6 */ u16 race_ms;
    /* 0x8B8 */ u16 sorted_packets[(0xC00 - 0x8B8) / 2]; /* sprite.c: text packet indices sorted by depth */
} SceneWork;

/* layout self-check (compile-time, no code) */
#ifdef __MWERKS__
typedef char SceneWork_size_check[sizeof(SceneWork) == 0xC00 ? 1 : -1];
typedef char SceneWork_coli_check[sizeof(ColiState) == 0x704 ? 1 : -1];
#endif

extern SceneWork *game_scene_work;

#endif
