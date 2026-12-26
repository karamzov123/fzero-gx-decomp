#ifndef GAME_ACCESSORY_H
#define GAME_ACCESSORY_H

/* Cloth, hair and earrings of the characters on foot (accessory.c): the vertices of a model are welded into nodes
 * that fall, swing and are held together by links. Hand-owned. */

#include "types.h"
#include "layout_check.h"
#include "game/vec3.h"
#include "game/rob.h"
#include "dol/av_model.h"

/* A point of the cloth. */
/* AccessoryNode.flags */
#define ACCESSORY_NODE_ON_GROUND 0x4
#define ACCESSORY_NODE_FIXED 0x1  /* follows the skeleton; the others hang from it */

/* Accessory.flags */
#define ACCESSORY_RESTART 0x2  /* the next update puts the nodes back to their rest places */

typedef struct AccessoryNode {
    /* 0x00 */ u8 flags;            /* ACCESSORY_NODE_FIXED */
    /* 0x01 */ u8 kind;             /* the row or side it belongs to; the setup functions sort by it */
    /* 0x02 */ u8 vertex_count;
#ifdef __MWERKS__
    /* 0x04 */ u16 vertices[4];     /* the vertices it moves */
    /* 0x0C */ u8 pad_C[4];
#else
    u16 vertices[6];                /* some machines use five, into the padding */
#endif
    /* 0x10 */ Vec3 pos;
    /* 0x1C */ Vec3 prev;
    /* 0x28 */ Vec3 rest;           /* in the space of the joint */
    /* 0x34 */ Vec3 vel;
    /* 0x40 */ f32 weight;          /* 0 for a fixed node, down to -1 for a free one */
} AccessoryNode;
CHECK_SIZE(AccessoryNode, 0x44);

/* Two nodes held at a distance. */
typedef struct AccessoryLink {
    /* 0x00 */ AccessoryNode *a;
    /* 0x04 */ AccessoryNode *b;
    /* 0x08 */ f32 length;          /* squared */
} AccessoryLink;
CHECK_SIZE(AccessoryLink, 0xC);

typedef struct Accessory {
    /* 0x00 */ u8 flags;            /* ACCESSORY_RESTART */
    /* 0x04 */ s32 lod;
    /* 0x08 */ u32 part;            /* which of the 98 parts */
    /* 0x0C */ Rob *owner;          /* NULL when the record is free */
    /* 0x10 */ AvModel *model;
    /* 0x14 */ s32 timer;
    /* 0x18 */ u32 node_count;
    /* 0x1C */ u32 link_count;
    /* 0x20 */ u32 spine_count;
    /* 0x24 */ AccessoryNode *nodes;
    /* 0x28 */ AccessoryLink *links;
    /* 0x2C */ AccessoryNode *spine; /* hair and capes: the line of nodes in the middle */
    /* 0x30 */ AvModel *normal_model; /* gives its normals to the vertices at the same place */
    /* 0x34 */ f32 joint_mtx[3][4]; /* where the joint was in the last frame */
    /* 0x64 */ Vec3 *rest_vertices; /* the vertices as loaded; put back when the accessory is freed */
} Accessory;
CHECK_SIZE(Accessory, 0x68);
CHECK_OFFSET(Accessory, nodes, 0x24);
CHECK_OFFSET(Accessory, rest_vertices, 0x64);

/* accessory.c */
void accessory_init(void);
void accessory_create_for_rob(Rob *rob);
void accessory_destroy_for_rob(Rob *rob);
void accessory_update_for_rob(Rob *rob);
void accessory_draw_for_rob(Rob *rob);
void accessory_draw_clip_for_rob(Rob *rob);
void accessory_draw_for_rob_common(Rob *rob, int flag);
void accessory_free_for_rob(Rob *rob);

#endif  // GAME_ACCESSORY_H
