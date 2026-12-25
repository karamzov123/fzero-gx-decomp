#ifndef REL_MAIN_REL_MDLLOAD_API_H
#define REL_MAIN_REL_MDLLOAD_API_H

#include "types.h"
#include "dol/av_model_archive.h"

/* rel/main_rel/mdlload.c */
AvModelArchive *mdlload_model_archive_lz(const char *path, struct AvTextureList *textures);
AvModelArchive *mdlload_model_archive_lz_unbuffered(const char *path, struct AvTextureList *textures);
struct AvTextureList *mdlload_texture_list(const char *path);
struct AvTextureList *mdlload_texture_list_from_memory(struct AvTextureFile *data, struct AvTextureList *base);
struct AvTextureList *mdlload_texture_list_lz(const char *path);
struct AvTextureList *mdlload_texture_list_lz_unbuffered(const char *path);
void bg_lig_load(void);
void bg_lig_init(void);
void bg_lig_start(void);
void bg_lig_update(void);
void bg_lig_exit(void);
void bg_lig_draw(void);
void bg_lig_noop(void);
s32 bg_lig_register_model(s32 kind, AvModelEntry *entry);

#endif
