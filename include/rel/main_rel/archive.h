#ifndef REL_MAIN_REL_ARCHIVE_H
#define REL_MAIN_REL_ARCHIVE_H

#include "dol/av_model_archive.h"
#include "types.h"
#include "dolphin/arc.h"
#include "rel/main_rel/globals.h"

// Each 0x6C-byte slot embeds the handle initialized by ARCInitHandle.
typedef struct ArchiveEntry {
    s32 active;
    u8 pad_4[0x48];
    ARCHandle handle;
    ARCHeader *data;
} ArchiveEntry;

typedef struct {
    ArchiveEntry entries[64];
    u8 pad_1B00[0x14];
} ArchiveTable;
extern ArchiveTable archive_table;


extern uintptr_t archive_current_id;
extern u8 archive_lz_header[0x20];
extern u32 archive_saved_heap;

ARCHeader *archive_get_data(s32 index);
void archive_set_enabled(u32 value);
void archive_set_disc_fallback(u32 value);
void ArchiveSetCurrent(intptr_t value);
s32 archive_load(void *path);
s32 ArchiveAllocARC(char *name, u32 leave_gap);
void *archive_open_start_addr(void *path);
void ArchiveFreeARC(s32 idx);
s32 archive_copy_file(const char *path, void *dst, u32 size);
s32 alloc_read(const char *path, void **out_data);
s32 archive_try_alloc_read(void *path, u16 **out_data);
u32 archive_get_file_size(void *path);
void archive_change_dir(void *path);
void archive_free_file_data(void *file_data);
struct AvTextureList *archive_load_tpl(const char *path);
struct AvTextureList *archive_load_tpl_copy(const char *path, void **out_copy, u32 *out_size);
AvModelArchive *archive_load_gma(const char *path, struct AvTextureList *textures);
AvModelArchive *archive_load_gma_copy(const char *path, struct AvTextureList *textures, void **copy, u32 *size);
u32 archive_set_saved_heap(u32 value);
u32 archive_take_saved_heap(void);

#endif  // REL_MAIN_REL_ARCHIVE_H
