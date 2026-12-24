#ifndef REL_MAIN_REL_FACE_API_H
#define REL_MAIN_REL_FACE_API_H

#include "types.h"
#include "rel/main_rel/face.h"

/* rel/main_rel/face.c */
void face_create_heap(void);
void face_destroy_heap(void);
void face_init(void);
void face_preload(u8 *racer_colors);
void face_load_all(void);
void face_free_all(void);
void Face(void *context);
void FaceDisp(void *context);
FaceListEntry *face_get_entry(s32 index);
s32 face_is_players_only(void);
u8 face_get_entry_count(void);
FaceListEntry *face_find_by_rank(s32 player);
u32 face_get_heap(void);

#endif
