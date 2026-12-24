#ifndef REL_MAIN_REL_GAME_B_API_H
#define REL_MAIN_REL_GAME_B_API_H

#include "types.h"
#include "game/string_table.h"

/* rel/main_rel/game_b.c */
void *scene_models_alloc(u32 size);
void scene_models_load_common(void);
void scene_models_preload_effects(void);
void scene_models_load_effects(void);
void scene_models_free_effects(void);
void scene_models_preload(u32 index);
void scene_models_preload_named(u32 index, char *name);
void scene_models_load(u32 index);
void scene_models_load_named(u32 index, char *name);
void scene_models_free(u32 index);
void offset_table_relocate(void *raw);
char *strtable_get(StringTable *table, u32 index);
s32 strtable_find(StringTable *table, const char *value);

#endif
