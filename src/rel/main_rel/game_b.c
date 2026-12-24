#include "types.h"
#include "game/scene_models.h"
#include "rel/main_rel/load_api.h"
#include "msl/string.h"
#include "msl/stdio.h"
#include "rel/main_rel/archive_load.h"
#include "rel/main_rel/globals.h"
#include "game/string_table.h"

typedef struct RelocData {
    u32 count;
    uintptr_t values[1];
} RelocData;

extern void *alloc_from_extra_mem_top(uintptr_t size, u32 align);
extern void *mdlload_texture_list(char *path);
extern void av_load_free_model_archive(void *model);
extern void av_load_free_texture_list(void *texture);
extern s32 DVDConvertPathToEntrynum(char *path);
extern u32 av_system_flags;

struct AvTextureList *background_texture_list; /* bg/<course>.tpl (background.c) */
char *scene_model_names[8] = {
    "init/ptnfz",
    "init/sel",
    "init/race",
    "init/custom",
    "init/operation",
    "init/operation_us",
    "init/story",
    NULL,
};

uintptr_t common_model_textures;
AvModelArchive *common_models;
AvModelArchive *effect_models;
uintptr_t effect_model_textures;
AvModelArchive *scene_models[SCENE_MODELS_COUNT];
s32 game_scene_model_entries[7];
void *scene_model_textures[7];
AvModelArchive *background_model_archive; /* bg/<course>.gma (background.c) */

void scene_models_preload_named(u32 index, char *name);
void scene_models_load_named(u32 index, char *name);
void scene_models_free(u32 index);

// Initializes the related game state with the standard allocation size.
void *scene_models_alloc(u32 size) {
    return alloc_from_extra_mem_top(size, 0x20);
}

// Loads the textures and models of init/common.
void scene_models_load_common(void) {
    AvAllocFn previous;
    void *decoded_data;
    if ((av_system_flags & 1) == 0) {
        common_model_textures = 0;
        common_models = 0;
        return;
    }
    previous = av_load_set_alloc_func(scene_models_alloc);
    decoded_data = mdlload_texture_list("init/common.tpl");
    common_model_textures = (uintptr_t)decoded_data;
    common_models = mdlload_model_archive("init/common.gma", decoded_data);
    av_load_set_alloc_func(previous);
}

// Queues the two effect model files for loading.
void scene_models_preload_effects(void) {
    load_queue_file("init/efcmdl.tpl", 1);
    load_queue_file("init/efcmdl.gma", 1);
}

void scene_models_load_effects(void) {
    void *value;
    if (effect_models == 0) {
        value = mdlload_texture_list("init/efcmdl.tpl");
        effect_model_textures = (uintptr_t)value;
        effect_models = mdlload_model_archive("init/efcmdl.gma", value);
    }
}

void scene_models_free_effects(void) {
    if (effect_models != 0) {
        av_load_free_model_archive(effect_models);
        effect_models = 0;
    }
    if (effect_model_textures != 0) {
        av_load_free_texture_list((void *)effect_model_textures);
        effect_model_textures = 0;
    }
}

// Queues the files of one scene model set.
void scene_models_preload(u32 index) {
    scene_models_preload_named(index, scene_model_names[index]);
}

// Queues name.tpl and name.gma.
void scene_models_preload_named(u32 index, char *name) {
    char buffer[128];
    sprintf(buffer, "%s.tpl", name);
    load_queue_file(buffer, 1);
    sprintf(buffer, "%s.gma", name);
    load_queue_file(buffer, 1);
}

// Loads one scene model set into its slot.
void scene_models_load(u32 index) {
    scene_models_load_named(index, scene_model_names[index]);
}

void scene_models_load_named(u32 index, char *name) {
    char tpl_path[128];
    char gma_path[128];
    s32 entry;
    sprintf(gma_path, "%s.gma", name);
    entry = DVDConvertPathToEntrynum(gma_path);
    if (scene_models[index] == 0 || game_scene_model_entries[index] != entry) {
        scene_models_free(index);
        game_scene_model_entries[index] = entry;
        sprintf(tpl_path, "%s.tpl", name);
        scene_model_textures[index] = mdlload_texture_list(tpl_path);
        scene_models[index] = mdlload_model_archive(gma_path, scene_model_textures[index]);
    }
}

void scene_models_free(u32 index) {
    if (scene_model_textures[index] != 0) {
        av_load_free_texture_list(scene_model_textures[index]);
    }
    if (scene_models[index] != 0) {
        av_load_free_model_archive(scene_models[index]);
    }
    scene_model_textures[index] = 0;
    scene_models[index] = 0;
    game_scene_model_entries[index] = -1;
}

void offset_table_relocate(void *raw) {
    RelocData *data = (RelocData *)raw;
    uintptr_t *values = data->values;
    u32 count = data->count;
    u32 i = 0;

    if (count & ((u32)1 << 31)) {
        return;
    }

    for (i = 0; i <= count; i++) {
        values[i] += (uintptr_t)data;
    }

    data->count |= ((u32)1 << 31);
}

char *strtable_get(StringTable *table, u32 index) {
    u32 count = table->count & 0x7fffffff;
    char *str = table->strings;

    if (index >= count) {
        return 0;
    }

    while (index != 0) {
        str += strlen(str) + 1;
        index -= 1;
    }

    return str;
}

int strtable_find(StringTable *table, const char *value) {
    u32 count = table->count & 0x7fffffff;
    char *str = table->strings;
    u32 index = 0;

    while (index < count) {
        if (strcmp(value, str) == 0) {
            return index;
        }
        str += strlen(str) + 1;
        index += 1;
    }

    return -1;
}
