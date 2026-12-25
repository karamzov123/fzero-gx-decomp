#ifndef REL_MAIN_REL_STCOLI_API_H
#define REL_MAIN_REL_STCOLI_API_H

#include "types.h"
#include "dol/av_model_archive.h"

typedef struct {
    AvModelArchive *archive;
    u32 unused_word;
} ColiModelSet;

/* rel/main_rel/stcoli.c */
void stcoli_load(s32 course, s32 load_skeletons);
void stcoli_unload(void);
void stcoli_preload(s32 stage, int async);
void *stcoli_get_cpu_zones(void);
void stcoli_patch_sect_joins(s32 index);

#endif
