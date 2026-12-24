#include "types.h"
#include "rel/main_rel/load_handle.h"
#include "rel/main_rel/load_api.h"
#include "rel/main_rel/som_api.h"
#include "dolphin/os/OSCache.h"
#include "dol/mem_util.h"
#include "msl/string.h"
#include "dolphin/os/OSError.h"
#include "rel/main_rel/heap.h"
#include "rel/main_rel/archive_load.h"
#include "ppc_intrinsics.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/archive.h"

extern s32 archive_enabled;
extern s32 archive_disc_fallback;
extern ARCHeader *archive_read(void *file, s32 compressed, s32 leave_gap);
extern void *mdlload_texture_list_from_memory(void *data, void *base);
extern void *mdlload_texture_list(void *name);
extern s32 ArchiveAllocARC(char *name, u32 leave_gap);
extern void *archive_load_tpl_copy(void *path, void **out_copy, u32 *out_size);

extern void av_file_change_dir(const char *path);
extern void ArchiveSetCurrent(intptr_t value);
extern void archive_set_enabled(u32);
extern void archive_change_dir(void *path);
extern void *archive_load_tpl(void *path);

/* fzgx:begin archive_get_data */
u32 archive_saved_heap = 0xFFFFFFFF;
u32 archive_unused_u32_minus_one = 0xFFFFFFFF;
char archive_str_archive_c[] = "archive.c";
char archive_str_set_current_id_unused[] = "ArchiveSetCurrent: id is not used.\n";
char archiveFull[] = "ArchiveAllocARC: Work is full.\n";
char compressedExtension[] = ".lz";
char badFormat[] = "ArchiveAllocARC: Bad archive format.\n";
char missingFile[] = "ArchiveAllocARC: %s doesn't exist.\n";
char headerError[] = "archive_read: Can't get .lz header.\n";
char closeError[] = "archive_read: Can't close .lz file.\n";
char readError[] = "archive_read: Can't read .arc file.\n";
char archive_str_free_already_freed[] = "ArchiveFreeARC: Current work is already freed.\n";
char archive_str_alloc_read_cant_open[] = "alloc_read : Can't open3.";
char archive_str_open_cant_arcopen[] = "archive_open_start_addr: Can't ARCOpen.";

uintptr_t archive_current_id = 0;
s32 archive_enabled = 0;
s32 archive_disc_fallback = 0;
ArchiveTable archive_table;
u8 archive_lz_header[0x20] __attribute__((aligned(32)));

void *archive_get_data(s32 index) {
    if (index == -1) {
        return 0;
    }
    return archive_table.entries[index].data;
}
/* fzgx:end archive_get_data */

/* fzgx:begin archive_set_enabled */
void archive_set_enabled(u32 value) {
    archive_enabled = value;
}
/* fzgx:end archive_set_enabled */

/* fzgx:begin archive_set_disc_fallback */
void archive_set_disc_fallback(u32 value) {
    archive_disc_fallback = value;
}
/* fzgx:end archive_set_disc_fallback */

/* fzgx:begin ArchiveSetCurrent */

// Store the selected entry when it is valid; otherwise report an invalid entry.
void ArchiveSetCurrent(intptr_t value) {
    ArchiveEntry *entry;

    entry = &archive_table.entries[value];
    if (entry->active == 1) {
        archive_current_id = value;
    } else {

        OSPanic(archive_str_archive_c, 0x5d, archive_str_set_current_id_unused);
    }
}
/* fzgx:end ArchiveSetCurrent */

/* fzgx:begin archive_load */
s32 archive_load(void *path) {
    return ArchiveAllocARC( (char *)(void *)(path), 0);
}
/* fzgx:end archive_load */

/* fzgx:begin ArchiveAllocARC */

s32 ArchiveAllocARC(char *name, u32 leave_gap)
{
    int i;
    ArchiveEntry *base = archive_table.entries;
    LoadHandle buf;

    for (i = 0; i < 64; i++) {
        if (base[i].active == 0) {
            archive_current_id = i;
            goto found; /* skip panic when a free slot exists */
        }
    }
    OSPanic(archive_str_archive_c, 0x7f, archiveFull);
found:
    if (load_open(name, &buf) == 1) {
        int len = strlen(name);
        u32 flag;
        if (len >= 3 && strncmp(&name[len - 3], compressedExtension, 3) == 0) {
            flag = 1;
        } else {
            flag = 0;
        }
        if (ARCInitHandle(archive_read(&buf, flag, leave_gap),
                        &archive_table.entries[archive_current_id].handle) == 0) {
            OSPanic(archive_str_archive_c, 0x94, badFormat);
        }
    } else {
        OSPanic(archive_str_archive_c, 0x97, missingFile);
    }
    {
        s32 slot = (s32)archive_current_id;
        archive_table.entries[slot].active = 1;
        return slot;
    }
}
/* fzgx:end ArchiveAllocARC */

/* fzgx:begin archive_read */
ARCHeader *archive_read(void *file, s32 compressed, s32 leave_gap) {
    void *kept_buffer;
    u32 size;
    void *hp;
    ArchiveEntry *e;
    void *new_buffer;

    if (compressed != 0) {
        u32 aligned;

        if (load_read(file, archive_lz_header, 0x20, 0) < 0) {
            OSPanic(archive_str_archive_c, 0xB9, headerError);
        }
        /* The archive header stores two little-endian 32-bit words. */
        hp = archive_lz_header;
        (void)PPC_LWBRX(hp, 0);
        size = PPC_LWBRX(hp, 4);
        aligned = (size + 0x1F) & ~0x1F;
        if (leave_gap != 0) {
            new_buffer = alloc_from_heap(__OSCurrHeap, aligned, archive_str_archive_c, 0xC1);
            kept_buffer = alloc_from_heap(__OSCurrHeap, aligned, archive_str_archive_c, 0xC2);
            e = archive_table.entries;
            e += archive_current_id;
            e->data = kept_buffer;
            alloc_free_to_heap(__OSCurrHeap, new_buffer, archive_str_archive_c, 0xC3);
        } else {
            new_buffer = alloc_from_heap(__OSCurrHeap, aligned, archive_str_archive_c, 0xC5);
            e = archive_table.entries;
            e += archive_current_id;
            e->data = new_buffer;
        }
        if (load_close(file) == 0) {
            OSPanic(archive_str_archive_c, 0xD2, closeError);
            return 0;
        }
        som_decode_handle_async(file, archive_table.entries[archive_current_id].data);
        DCFlushRange(archive_table.entries[archive_current_id].data, aligned);
    } else {
        u32 aligned;

        aligned = ((u32)load_get_size(file) + 0x1F) & ~0x1F;
        new_buffer = alloc_from_heap(__OSCurrHeap, (aligned + 0x1F) & ~0x1F, archive_str_archive_c, 0xF2);
        e = archive_table.entries;
        e += archive_current_id;
        e->data = new_buffer;
        if (load_read(file, e->data, aligned, 0) < 0) {
            OSPanic(archive_str_archive_c, 0xF5, readError);
        }
        load_close(file);
    }

    return archive_table.entries[archive_current_id].data;
}
/* fzgx:end archive_read */

/* fzgx:begin archive_open_start_addr */
void *archive_open_start_addr(void *path) {
    ARCFileInfo local;
    if (ARCOpen(&archive_table.entries[archive_current_id].handle, path, &local) != 0) {
        return ARCGetStartAddrInMem(&local);
    }
    return 0;
}
/* fzgx:end archive_open_start_addr */

/* fzgx:begin ArchiveFreeARC */
void ArchiveFreeARC(s32 idx) {
    if (archive_table.entries[idx].active == 1) {
        alloc_free_to_heap(__OSCurrHeap, archive_table.entries[idx].data, archive_str_archive_c, 0x145);
        archive_table.entries[idx].active = 0;
    } else {
        OSPanic(archive_str_archive_c, 0x149, archive_str_free_already_freed);
    }
}
/* fzgx:end ArchiveFreeARC */

/* fzgx:begin archive_copy_file */
s32 archive_copy_file(const char *path, void *dst, u32 size) {
    void *result;
    ARCFileInfo work;
    LoadHandle info;

    if (archive_enabled != 0) {
        intptr_t id = archive_current_id;
        if (ARCOpen(&archive_table.entries[id].handle, path, &work) != 0) {
            result = ARCGetStartAddrInMem(&work);
        } else {
            result = 0;
        }
        if (result != 0) {
            mem_util_copy(dst, result, size);
        } else {
            return 0;
        }
    } else {
        if (load_open(path, &info) != 0) {
            s32 aligned;
            aligned = (load_get_size(&info) + 0x1F) & ~0x1F;
            load_read(&info, dst, aligned, 0);
            load_close(&info);
        }
    }

    return 1;
}
/* fzgx:end archive_copy_file */

/* fzgx:begin alloc_read */
s32 alloc_read(const char *path, void *out_data) {
    void *result;
    ARCFileInfo work;
    LoadHandle info;

    if (archive_enabled != 0) {
        intptr_t id = archive_current_id;
        if (ARCOpen(&archive_table.entries[id].handle,
                        (void *)path, &work) != 0) {
            result = ARCGetStartAddrInMem(&work);
        } else {
            result = 0;
        }
        *(void **)out_data = result;
        if (*(void **)out_data == 0) {
            return 0;
        }
    } else {
        if (load_open((void *)path, &info) != 0) {
            s32 aligned;
            aligned = (load_get_size(&info) + 0x1F) & ~0x1F;
            *(void **)out_data = alloc_from_heap(__OSCurrHeap, aligned,
                                       archive_str_archive_c, 0x188);
            load_read(&info, *(void **)out_data, aligned, 0);
            load_close(&info);
        } else {
            OSPanic(archive_str_archive_c, 0x18C, archive_str_alloc_read_cant_open);
        }
    }

    return 1;
}
/* fzgx:end alloc_read */

/* fzgx:begin archive_try_alloc_read */
s32 archive_try_alloc_read(void *path, void *out_data) {
    void *result;
    s32 ok = 1;
    ARCFileInfo work;
    LoadHandle info;

    if (archive_enabled != 0) {
        intptr_t id = archive_current_id;
        if (ARCOpen(&archive_table.entries[id].handle,
                        path, &work) != 0) {
            result = ARCGetStartAddrInMem(&work);
        } else {
            result = 0;
        }
        *(void **)out_data = result;
        if (*(void **)out_data == 0) {
            ok = 0;
        }
    } else {
        if (load_open(path, &info) != 0) {
{
    s32 aligned;
            aligned = (load_get_size(&info) + 0x1F) & ~0x1F;
            *(void **)out_data = alloc_from_heap(__OSCurrHeap, aligned,
                                       archive_str_archive_c, 0x1AC);
            load_read(&info, *(void **)out_data, aligned, 0);
}
            load_close(&info);
        } else {
            ok = 0;
        }
    }

    return ok;
}
/* fzgx:end archive_try_alloc_read */

/* fzgx:begin archive_get_file_size */
u32 archive_get_file_size(void *path) {
    ARCFileInfo file_info;
    ARCHandle *obj;

    obj = &archive_table.entries[archive_current_id].handle;
    if (ARCOpen(obj, path, &file_info) == 0) {
        OSPanic(archive_str_archive_c, 0x1BE, archive_str_open_cant_arcopen);
    }
    return ARCGetLength(&file_info);
}
/* fzgx:end archive_get_file_size */

/* fzgx:begin archive_change_dir */
void archive_change_dir(void *path) {
    if (archive_enabled != 0) {
        intptr_t index = archive_current_id;
        ARCChangeDir(&archive_table.entries[index].handle, path);
        if (archive_disc_fallback != 0) {
            av_file_change_dir(path);
        }
    } else {
        av_file_change_dir(path);
    }
}
/* fzgx:end archive_change_dir */

/* fzgx:begin archive_free_file_data */
// Free the data of a file; does nothing while an archive is current,
// the data then lies inside the archive.
void archive_free_file_data(void *file_data) {
    if (archive_enabled == 0) {
        alloc_free_to_heap(__OSCurrHeap, file_data, archive_str_archive_c, 0x1e0);
    }
}
/* fzgx:end archive_free_file_data */

/* fzgx:begin archive_load_tpl */
void *archive_load_tpl(void *path) {
    return archive_load_tpl_copy(path, 0, 0);
}
/* fzgx:end archive_load_tpl */

/* fzgx:begin archive_load_tpl_copy */
void *archive_load_tpl_copy(void *path, void **out_copy, u32 *out_size) {
    void *ret;
    void *lookup;
    void *tpl_data;
    ARCFileInfo info1;
    ARCFileInfo info2;

    if (archive_enabled != 0) {
        if (ARCOpen(&archive_table.entries[archive_current_id].handle, path, &info1) != 0) {
            lookup = ARCGetStartAddrInMem(&info1);
        } else {
            lookup = 0;
        }
        tpl_data = lookup;
        if (lookup != 0) {
            if (out_copy != 0 && out_size != 0) {
                if (ARCOpen(&archive_table.entries[archive_current_id].handle, path, &info2) == 0) {
                    OSPanic(archive_str_archive_c, 0x1be, archive_str_open_cant_arcopen);
                }
                *out_size = ARCGetLength(&info2);
                if (*out_size != 0) {
                    *out_copy = alloc_zeroed_from_heap(__OSCurrHeap, *out_size,
                        archive_str_archive_c, 0x1fc);
                    mem_util_copy(*out_copy, lookup, *out_size);
                    tpl_data = *out_copy;
                }
                ret = mdlload_texture_list_from_memory(tpl_data, 0);
            } else {
                ret = mdlload_texture_list_from_memory(lookup, 0);
            }
        } else if (archive_disc_fallback != 0) {
            ret = mdlload_texture_list(path);
        } else {
            ret = 0;
        }
    } else {
        ret = mdlload_texture_list(path);
    }
    return ret;
}
/* fzgx:end archive_load_tpl_copy */

/* fzgx:begin archive_load_gma */
void *archive_load_gma(const char *path, void *texture) {
    return archive_load_gma_copy(path, texture, 0, 0);
}
/* fzgx:end archive_load_gma */

/* fzgx:begin archive_load_gma_copy */
void *archive_load_gma_copy(const char *path, void *texture, void **copy, u32 *size) {
    ARCFileInfo file_info;
    ARCFileInfo length_info;
    void *file_data;
    void *model_data;

    if (archive_enabled != 0) {
        if (ARCOpen(&archive_table.entries[archive_current_id].handle, path, &file_info) != 0) {
            file_data = ARCGetStartAddrInMem(&file_info);
        } else {
            file_data = 0;
        }
        model_data = file_data;
        if (file_data != 0) {
            if ((copy != 0) && (size != 0)) {
                if (ARCOpen(&archive_table.entries[archive_current_id].handle, path, &length_info) == 0) {
                    OSPanic(archive_str_archive_c, 0x1BE, archive_str_open_cant_arcopen);
                }
                *size = (u32)ARCGetLength(&length_info);
                if (*size != 0) {
                    *copy = alloc_zeroed_from_heap(__OSCurrHeap, *size, archive_str_archive_c, 0x22A);
                    mem_util_copy(*copy, file_data, *size);
                    model_data = *copy;
                }
                return mdlload_model_archive_from_memory(model_data, 0, texture);
            }
            return mdlload_model_archive_from_memory(file_data, 0, texture);
        }
        if (archive_disc_fallback != 0) {
            return mdlload_model_archive(path, texture);
        }
        return 0;
    }
    return mdlload_model_archive(path, texture);
}

/* fzgx:end archive_load_gma_copy */

/* fzgx:begin archive_set_saved_heap */
u32 archive_set_saved_heap(u32 value) {
    u32 old_value = archive_saved_heap;
    archive_saved_heap = value;
    return old_value;
}
/* fzgx:end archive_set_saved_heap */

/* fzgx:begin archive_take_saved_heap */
u32 archive_take_saved_heap(void) {
    u32 value;

    value = archive_saved_heap;
    archive_saved_heap = -1;
    return value;
}
/* fzgx:end archive_take_saved_heap */
