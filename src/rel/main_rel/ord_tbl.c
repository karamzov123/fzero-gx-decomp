/* The depth-ordered list of things to draw. */
#include "rel/main_rel/ptclput_api.h"
#include "rel/main_rel/ord_tbl_api.h"
#include "game/vec3.h"
#include "types.h"
#include "dol/mathutil.h"
#include "dolphin/types.h"
#include "mathutil.h"

/* Depth ordering table (retail TU between sprite.c and objput.c; SMB1 calls the same module ord_tbl.c).
 * The entries form a linked list ordered by view depth; drawing nodes are inserted after an entry. */

/* The game's shared work block; only the fields this TU uses are named. */

#include "game/scene_work.h"
#include "rel/main_rel/avline_api.h"

void ord_tbl_reset(void);
void clear_ord_table(OrdTblNode *ordTbl, s32 count, u32 order);
void ord_tbl_draw_nodes(OrdTblNode *node);
void ord_tbl_reset_alloc(void);

/* The table's entries (0x1000 nodes); _prolog passes it to ord_tbl_init. */
OrdTblNode ord_tbl_nodes[0x1000];

/* Sets the table buffer and depth range, then resets the table (SMB1 ord_tbl_init). */
void ord_tbl_init(OrdTblNode *buffer, s32 maxEntries, f32 depthOffset, f32 minDepth, f32 maxDepth) {
    game_scene_work->entries = buffer;
    game_scene_work->maxEntries = maxEntries;
    game_scene_work->depthOffset = depthOffset;
    game_scene_work->minDepth = minDepth;
    game_scene_work->maxDepth = maxDepth;
    game_scene_work->depthRange = maxDepth - minDepth;
    ord_tbl_reset();
}

/* Relinks every entry and resets the used range (SMB1 ord_tbl_reset). */
void ord_tbl_reset(void) {
    clear_ord_table(game_scene_work->entries, game_scene_work->maxEntries, 1);
    game_scene_work->lastEntry = &game_scene_work->entries[game_scene_work->maxEntries - 1];
    game_scene_work->firstEntry = &game_scene_work->entries[0];
}

static inline void ord_tbl_note_used_entry(OrdTblNode *entry) {
    if (game_scene_work->lastEntry > entry) {
        game_scene_work->lastEntry = entry;
    }
    if (game_scene_work->firstEntry < entry) {
        game_scene_work->firstEntry = entry;
    }
}

/* Returns the entry for a view-space depth z. */
OrdTblNode *ord_tbl_get_entry_for_z(f32 z) {
    f32 depth;
    s32 index;
    OrdTblNode *entry;

    depth = -z + game_scene_work->depthOffset - game_scene_work->minDepth;
    if (depth < 0.0f) {
        index = 0;
    } else {
        index = game_scene_work->maxEntries * depth / (depth + game_scene_work->depthRange);
        if (index >= game_scene_work->maxEntries) {
            index = game_scene_work->maxEntries - 1;
        }
    }

#ifndef __MWERKS__
    /* A car thrown about by changed values can have a position that is not a number. On the console that ends up at entry 0. */
    if (index < 0) {
        index = 0;
    }
#endif
    entry = &game_scene_work->entries[index];
    ord_tbl_note_used_entry(entry);
    return entry;
}

/* Returns the entry at a fixed index. */
OrdTblNode *ord_tbl_get_entry(s32 index) {
    OrdTblNode *entry;

    entry = &game_scene_work->entries[index];
    ord_tbl_note_used_entry(entry);
    return entry;
}

/* Returns the entry for the view depth of pos (SMB1 ord_tbl_get_entry_for_pos). */
OrdTblNode *ord_tbl_get_entry_for_pos(Vec3 *pos) {
    Vec3 posView;
    f32 x, y, z;
    f32 minDepth;
    f32 depth;
    s32 index;
    OrdTblNode *entry;

    mathutil_mtxA_tf_point(pos, &posView);
    minDepth = game_scene_work->minDepth;
    posView.z = -posView.z;
    if (posView.z < minDepth) {
        posView.z = minDepth;
    }
    x = posView.x;
    y = posView.y;
    z = posView.z;
    depth = mathutil_sqrt(mathutil_sum_of_sq_3(x, y, z)) + game_scene_work->depthOffset - minDepth;

    if (depth < 0.0f) {
        index = 0;
    } else {
        index = game_scene_work->maxEntries * depth / (depth + game_scene_work->depthRange);
        if (index >= game_scene_work->maxEntries) {
            index = game_scene_work->maxEntries - 1;
        }
    }

#ifndef __MWERKS__
    /* A car thrown about by changed values can have a position that is not a number. On the console that ends up at entry 0. */
    if (index < 0) {
        index = 0;
    }
#endif
    entry = &game_scene_work->entries[index];
    ord_tbl_note_used_entry(entry);
    return entry;
}

/* Draws the used range of the table, then resets it (SMB1 ord_tbl_draw_nodes). */
void DrawOrdSys(void) {
    if (game_scene_work->firstEntry >= game_scene_work->lastEntry) {
        if (game_scene_work->lastEntry > &game_scene_work->entries[0]) {
            game_scene_work->lastEntry[-1].next = NULL;
        }
        ord_tbl_draw_nodes(game_scene_work->firstEntry);
    }
    ord_tbl_reset();
    ptclput_draw();
    avline_flush_buffered();
}

/* Clears the nodes and links them first-to-last or last-to-first (SMB1 clear_ord_table). */
void clear_ord_table(OrdTblNode *ordTbl, s32 count, u32 order) {
    s32 i;
    OrdTblNode *node;

    if (order == 0) {
        node = ordTbl;
        for (i = count - 1; i > 0; i--) {
            node->next = node + 1;
            node->drawFunc = NULL;
            node++;
        }
        node->next = NULL;
        node->drawFunc = NULL;
    } else {
        node = &ordTbl[count - 1];
        for (i = count - 1; i > 0; i--) {
            node->next = node - 1;
            node->drawFunc = NULL;
            node--;
        }
        node->next = NULL;
        node->drawFunc = NULL;
    }
    ord_tbl_reset_alloc();
}

/* Calls the draw callback of each node in the list (SMB1 draw_nodes). */
void ord_tbl_draw_nodes(OrdTblNode *node) {
    while (node != NULL) {
        if (node->drawFunc != NULL) {
            node->drawFunc(node);
        }
        node = node->next;
    }
}

/* Rewinds the node allocator (SMB1 reset_alloc_info). */
void ord_tbl_reset_alloc(void) {
    game_scene_work->currPtr = game_scene_work->initPtr;
    game_scene_work->currSize = game_scene_work->initSize;
}

/* Sets the node allocator's buffer (SMB1 ord_tbl_init_buffer). */
void ord_tbl_init_buffer(void *addr, u32 size) {
    game_scene_work->initPtr = addr;
    game_scene_work->initSize = size;
    ord_tbl_reset_alloc();
}

/* Inserts a node after a table entry (SMB1 ord_tbl_insert_node). */
void ord_tbl_insert_node(OrdTblNode *tblEntry, OrdTblNode *newNode) {
    newNode->next = tblEntry->next;
    tblEntry->next = newNode;
}

/* Allocates from the node buffer; NULL when it is full (SMB1 ord_tbl_alloc_node panics instead). */
void *ord_tbl_alloc_node(u32 size) {
    void *ptr;

    if (game_scene_work->currSize < size) {
        return NULL;
    }
    ptr = game_scene_work->currPtr;
    game_scene_work->currPtr += size;
    game_scene_work->currSize -= size;
    return ptr;
}

/* Returns the index of a table entry, or -1. */
s32 ord_tbl_get_entry_index(OrdTblNode *entry) {
    s32 i;

    for (i = 0; i < 0x1000; i++) {
        if (entry == &game_scene_work->entries[i]) {
            return i;
        }
    }
    return -1;
}
