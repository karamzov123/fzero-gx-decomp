#ifndef REL_MAIN_REL_MDLLOAD_API_H
#define REL_MAIN_REL_MDLLOAD_API_H

#include "types.h"
#include "dol/av_model_archive.h"

/* rel/main_rel/mdlload.c */
void *mdlload_model_archive_lz(void *name, void *textures);
void *mdlload_model_archive_lz_unbuffered(void *name, void *textures);
void *mdlload_texture_list(void *name);
void *mdlload_texture_list_from_memory(void *data, void *base);
void *mdlload_texture_list_lz(void *name);
void *mdlload_texture_list_lz_unbuffered(void *name);
void bg_lig_load(void);
void bg_lig_init(void);
void bg_lig_start(void);
void bg_lig_update(void);
void bg_lig_exit(void);
void bg_lig_draw(void);
void bg_lig_noop(void);
s32 bg_lig_register_model(s32 kind, AvModelEntry *entry);

#endif
