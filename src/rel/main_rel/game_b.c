#include "types.h"
#include "game/scene_models.h"
#include "rel/main_rel/load_api.h"
#include "msl/string.h"
#include "msl/stdio.h"
#include "rel/main_rel/archive_load.h"
#include "rel/main_rel/globals.h"

typedef struct RelocData {
    u32 count;
    u32 values[1];
} RelocData;

typedef struct StringTable {
    u32 count;
    char *strings;
} StringTable;

extern void *fn_1_48B0(u32 size, u32 align);
extern void *fn_1_D3884(char *path);
extern void fn_800711A8(void *model);
extern void fn_80071718(void *texture);
extern s32 DVDConvertPathToEntrynum(char *path);
extern u32 lbl_801A6CE0;

struct AvTextureList *lbl_1_bss_384B8; /* bg/<course>.tpl (background.c) */
char *lbl_1_data_66A0[8] = {
    "init/ptnfz",
    "init/sel",
    "init/race",
    "init/custom",
    "init/operation",
    "init/operation_us",
    "init/story",
    NULL,
};

uintptr_t lbl_1_bss_38450;
AvModelArchive *lbl_1_bss_38454;
AvModelArchive *lbl_1_bss_38458;
uintptr_t lbl_1_bss_3845C;
AvModelArchive *lbl_1_bss_38460[SCENE_MODELS_COUNT];
s32 lbl_1_bss_3847C[7];
void *lbl_1_bss_38498[7];
AvModelArchive *lbl_1_bss_384B4; /* bg/<course>.gma (background.c) */

void game_b_load_stage_named(u32 index, char *name);
void game_b_load_extra_named(u32 index, char *name);
void game_b_free_extra(u32 index);

// Initializes the related game state with the standard allocation size.
void *game_b_alloc_state(u32 size) {
    return fn_1_48B0(size, 0x20);
}

// Initializes the shared resource handles when the subsystem is enabled.
void game_b_init_resources(void) {
    AvAllocFn previous;
    void *decoded_data;
    if ((lbl_801A6CE0 & 1) == 0) {
        lbl_1_bss_38450 = 0;
        lbl_1_bss_38454 = 0;
        return;
    }
    previous = fn_80070DE0(game_b_alloc_state);
    decoded_data = fn_1_D3884("init/common.tpl");
    lbl_1_bss_38450 = (uintptr_t)decoded_data;
    lbl_1_bss_38454 = fn_1_D358C("init/common.gma", decoded_data);
    fn_80070DE0(previous);
}

// Initializes both shared data blocks with their default state.
void game_b_load_efcmdl(void) {
    fn_1_465D0("init/efcmdl.tpl", 1);
    fn_1_465D0("init/efcmdl.gma", 1);
}

void game_b_init_effect_archive(void) {
    void *value;
    if (lbl_1_bss_38458 == 0) {
        value = fn_1_D3884("init/efcmdl.tpl");
        lbl_1_bss_3845C = (uintptr_t)value;
        lbl_1_bss_38458 = fn_1_D358C("init/efcmdl.gma", value);
    }
}

void game_b_free_effect_archive(void) {
    if (lbl_1_bss_38458 != 0) {
        fn_800711A8(lbl_1_bss_38458);
        lbl_1_bss_38458 = 0;
    }
    if (lbl_1_bss_3845C != 0) {
        fn_80071718((void *)lbl_1_bss_3845C);
        lbl_1_bss_3845C = 0;
    }
}

// Forwards the selected message entry to the formatter.
void game_b_load_stage_by_index(u32 index) {
    game_b_load_stage_named(index, lbl_1_data_66A0[index]);
}

// Format the value with each registered template and publish both results.
void game_b_load_stage_named(u32 index, char *name) {
    char buffer[128];
    sprintf(buffer, "%s.tpl", name);
    fn_1_465D0(buffer, 1);
    sprintf(buffer, "%s.gma", name);
    fn_1_465D0(buffer, 1);
}

// Forwards the indexed message entry to the follow-up handler.
void game_b_load_extra_by_index(u32 index) {
    game_b_load_extra_named(index, lbl_1_data_66A0[index]);
}

void game_b_load_extra_named(u32 index, char *name) {
    char tpl_path[128];
    char gma_path[128];
    s32 entry;
    sprintf(gma_path, "%s.gma", name);
    entry = DVDConvertPathToEntrynum(gma_path);
    if (lbl_1_bss_38460[index] == 0 || lbl_1_bss_3847C[index] != entry) {
        game_b_free_extra(index);
        lbl_1_bss_3847C[index] = entry;
        sprintf(tpl_path, "%s.tpl", name);
        lbl_1_bss_38498[index] = fn_1_D3884(tpl_path);
        lbl_1_bss_38460[index] = fn_1_D358C(gma_path, lbl_1_bss_38498[index]);
    }
}

void game_b_free_extra(u32 index) {
    if (lbl_1_bss_38498[index] != 0) {
        fn_80071718(lbl_1_bss_38498[index]);
    }
    if (lbl_1_bss_38460[index] != 0) {
        fn_800711A8(lbl_1_bss_38460[index]);
    }
    lbl_1_bss_38498[index] = 0;
    lbl_1_bss_38460[index] = 0;
    lbl_1_bss_3847C[index] = -1;
}

void game_b_reloc_table(RelocData *data) {
    u32 *values = data->values;
    u32 count = data->count;
    u32 i = 0;

    if (count & ((u32)1 << 31)) {
        return;
    }

    for (i = 0; i <= count; i++) {
        values[i] += (u32)data;
    }

    data->count |= ((u32)1 << 31);
}

char *game_b_strtable_get(StringTable *table, u32 index) {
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

int game_b_strtable_find(StringTable *table, const char *value) {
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
