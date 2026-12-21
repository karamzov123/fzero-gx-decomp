#ifndef GAME_SCENE_WORK_H
#define GAME_SCENE_WORK_H

/* The scene work block: three locked-cache blocks (0xC00 bytes) that game_main.c takes from fn_800702E4(3) and
   main_rel's render, culling and collision code share through lbl_801A66CC. Every subsystem owns its own range:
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
    f32 offsetY;
    f32 offsetX;
} Frustum;

/* ord_tbl.c */
typedef struct OrdTblNode {
    struct OrdTblNode *next;
    void (*drawFunc)(struct OrdTblNode *);
} OrdTblNode;

/* coli.c, coli_b.c */
struct fn_1_1C0D0_Ctx;

typedef struct ColiContact {
    s32 unk_0;
    s32 unk_4;
    f32 unk_8;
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
    Vec3 pos;
    f32 ax;
    f32 ay;
    Vec3 v0;
    Vec3 e;
    Vec3 m;
    f32 d0;
    f32 d1;
    Vec3 o;
    u32 mask;
} ColiProbe;

typedef struct ColiVolume {
    f32 mtx[3][4];
    Vec3 scale;
    f32 height;
} ColiVolume;

typedef struct ColiState {
    f32 radius;
    f32 unk_1B4;
    s32 count;
    s32 index;
    s32 segment;
    f32 time;
    u32 unk_1C8;
    s32 total;
    s32 num_volumes;
    u32 flags;
    s32 enabled;
    f32 unk_1DC;
    f32 unk_1E0;
    ColiContact hits[5];
    ColiContact contacts[8];
    s32 contact_ids[8];
    s32 num_contacts;
    ColiProbe probes[4];
    ColiVolume volumes[4];
    struct fn_1_1C0D0_Ctx *ctx;
} ColiState;

typedef struct SceneWork {
    /* 0x000 */ f32 unk_0[3][4];          /* camera.c saves mathutil matrix B here; bg_* and effect.c reload it */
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
    /* 0x0E0 */ f32 lights[4][3][4];      /* objput.c */
    /* 0x1A0 */ u8 *currPtr;              /* ord_tbl.c: node allocation buffer */
    /* 0x1A4 */ u8 *initPtr;
    /* 0x1A8 */ u32 initSize;
    /* 0x1AC */ u32 currSize;
    /* 0x1B0 */ ColiState coli;
    /* 0x8B4 */ u8 unk_8B4;               /* game.c: race time minutes, seconds, milliseconds */
    /* 0x8B5 */ u8 unk_8B5;
    /* 0x8B6 */ u16 unk_8B6;
    /* 0x8B8 */ u16 unk_8B8[(0xC00 - 0x8B8) / 2]; /* sprite.c: text packet indices sorted by depth */
} SceneWork;

/* layout self-check (compile-time, no code) */
#ifdef __MWERKS__
typedef char SceneWork_size_check[sizeof(SceneWork) == 0xC00 ? 1 : -1];
typedef char SceneWork_coli_check[sizeof(ColiState) == 0x704 ? 1 : -1];
#endif

extern SceneWork *lbl_801A66CC;

#endif
