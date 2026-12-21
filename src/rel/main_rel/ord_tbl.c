#include "types.h"
#include "dol/mathutil.h"
#include "dolphin/types.h"

/* Depth ordering table (retail TU between sprite.c and objput.c; SMB1 calls the same module ord_tbl.c).
 * The entries form a linked list ordered by view depth; drawing nodes are inserted after an entry. */






typedef struct {
    f32 x, y, z;
} OrdTblVec;

/* The game's shared work block; only the fields this TU uses are named. */

















#include "game/scene_work.h"
extern void ptclput_draw(void);
extern void avline_flush_buffered(void);

void ord_tbl_reset(void);
void clear_ord_table(OrdTblNode *ordTbl, s32 count, u32 order);
void ord_tbl_draw_nodes(OrdTblNode *node);
void ord_tbl_reset_alloc(void);

/* The table's entries (0x1000 nodes); _prolog passes it to ord_tbl_init. */
OrdTblNode lbl_1_bss_64710[0x1000];

/* Sets the table buffer and depth range, then resets the table (SMB1 ord_tbl_init). */
void ord_tbl_init(OrdTblNode *buffer, s32 maxEntries, f32 depthOffset, f32 minDepth, f32 maxDepth) {
    lbl_801A66CC->entries = buffer;
    lbl_801A66CC->maxEntries = maxEntries;
    lbl_801A66CC->depthOffset = depthOffset;
    lbl_801A66CC->minDepth = minDepth;
    lbl_801A66CC->maxDepth = maxDepth;
    lbl_801A66CC->depthRange = maxDepth - minDepth;
    ord_tbl_reset();
}

/* Relinks every entry and resets the used range (SMB1 ord_tbl_reset). */
void ord_tbl_reset(void) {
    clear_ord_table(lbl_801A66CC->entries, lbl_801A66CC->maxEntries, 1);
    lbl_801A66CC->lastEntry = &lbl_801A66CC->entries[lbl_801A66CC->maxEntries - 1];
    lbl_801A66CC->firstEntry = &lbl_801A66CC->entries[0];
}

/* Returns the entry for a view-space depth z. */
OrdTblNode *ord_tbl_get_entry_for_z(f32 z) {
    f32 depth;
    s32 index;
    OrdTblNode *entry;

    depth = -z + lbl_801A66CC->depthOffset - lbl_801A66CC->minDepth;
    if (depth < 0.0f) {
        index = 0;
    } else {
        index = lbl_801A66CC->maxEntries * depth / (depth + lbl_801A66CC->depthRange);
        if (index >= lbl_801A66CC->maxEntries) {
            index = lbl_801A66CC->maxEntries - 1;
        }
    }

    entry = &lbl_801A66CC->entries[index];
    if (lbl_801A66CC->lastEntry > entry) {
        lbl_801A66CC->lastEntry = entry;
    }
    if (lbl_801A66CC->firstEntry < entry) {
        lbl_801A66CC->firstEntry = entry;
    }
    return entry;
}

/* Returns the entry at a fixed index. */
OrdTblNode *ord_tbl_get_entry(s32 index) {
    OrdTblNode *entry;

    entry = &lbl_801A66CC->entries[index];
    if (lbl_801A66CC->lastEntry > entry) {
        lbl_801A66CC->lastEntry = entry;
    }
    if (lbl_801A66CC->firstEntry < entry) {
        lbl_801A66CC->firstEntry = entry;
    }
    return entry;
}

/* Returns the entry for the view depth of pos (SMB1 ord_tbl_get_entry_for_pos). */
OrdTblNode *ord_tbl_get_entry_for_pos(OrdTblVec *pos) {
    OrdTblVec posView;
    f32 x, y, z;
    f32 minDepth;
    f32 depth;
    s32 index;
    OrdTblNode *entry;

    lbl_8006E1B0(pos, &posView);
    minDepth = lbl_801A66CC->minDepth;
    posView.z = -posView.z;
    if (posView.z < minDepth) {
        posView.z = minDepth;
    }
    x = posView.x;
    y = posView.y;
    z = posView.z;
    depth = x * x;
    depth += y * y;
    depth += z * z;
    depth = lbl_8006D0B4(depth) + lbl_801A66CC->depthOffset - minDepth;

    if (depth < 0.0f) {
        index = 0;
    } else {
        index = lbl_801A66CC->maxEntries * depth / (depth + lbl_801A66CC->depthRange);
        if (index >= lbl_801A66CC->maxEntries) {
            index = lbl_801A66CC->maxEntries - 1;
        }
    }

    entry = &lbl_801A66CC->entries[index];
    if (lbl_801A66CC->lastEntry > entry) {
        lbl_801A66CC->lastEntry = entry;
    }
    if (lbl_801A66CC->firstEntry < entry) {
        lbl_801A66CC->firstEntry = entry;
    }
    return entry;
}

/* Draws the used range of the table, then resets it (SMB1 ord_tbl_draw_nodes). */
void DrawOrdSys(void) {
    if (lbl_801A66CC->firstEntry >= lbl_801A66CC->lastEntry) {
        if (lbl_801A66CC->lastEntry > &lbl_801A66CC->entries[0]) {
            lbl_801A66CC->lastEntry[-1].next = NULL;
        }
        ord_tbl_draw_nodes(lbl_801A66CC->firstEntry);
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
    lbl_801A66CC->currPtr = lbl_801A66CC->initPtr;
    lbl_801A66CC->currSize = lbl_801A66CC->initSize;
}

/* Sets the node allocator's buffer (SMB1 ord_tbl_init_buffer). */
void ord_tbl_init_buffer(void *addr, u32 size) {
    lbl_801A66CC->initPtr = addr;
    lbl_801A66CC->initSize = size;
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

    if (lbl_801A66CC->currSize < size) {
        return NULL;
    }
    ptr = lbl_801A66CC->currPtr;
    lbl_801A66CC->currPtr += size;
    lbl_801A66CC->currSize -= size;
    return ptr;
}

/* Returns the index of a table entry, or -1. */
s32 ord_tbl_get_entry_index(OrdTblNode *entry) {
    s32 i;

    for (i = 0; i < 0x1000; i++) {
        if (entry == &lbl_801A66CC->entries[i]) {
            return i;
        }
    }
    return -1;
}
