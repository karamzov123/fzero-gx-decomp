#ifndef REL_MAIN_REL_ORD_TBL_API_H
#define REL_MAIN_REL_ORD_TBL_API_H

/* ord_tbl.c: draws sorted by depth. Allocate a node, set its drawFunc and insert it into the entry for its depth; the
 * nodes and everything allocated with them live until the end of the frame. A larger node starts with an OrdTblNode. */
#include "types.h"
#include "game/scene_work.h"
#include "game/vec3.h"

void ord_tbl_init_buffer(void *addr, u32 size);
void ord_tbl_init(OrdTblNode *buffer, s32 maxEntries, f32 depthOffset, f32 minDepth, f32 maxDepth);
void ord_tbl_reset(void);
OrdTblNode *ord_tbl_get_entry(s32 index);
OrdTblNode *ord_tbl_get_entry_for_z(f32 z);
OrdTblNode *ord_tbl_get_entry_for_pos(Vec3 *pos);
s32 ord_tbl_get_entry_index(OrdTblNode *entry);
void ord_tbl_insert_node(OrdTblNode *tblEntry, OrdTblNode *newNode);
void *ord_tbl_alloc_node(u32 size);
void DrawOrdSys(void);

#endif
