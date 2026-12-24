#include "dolphin/gx/GXStruct.h"
#include "types.h"
#include "rel/main_rel/bitmap_api.h"
#include "rel/main_rel/bitmap_resource.h"
#include "dolphin/gx/GXFunc.h"
#include "dol/gxutil.h"
#include "dolphin/os/OSCache.h"
#include "msl/string.h"
#include "dolphin/os/OSError.h"
#include "rel/main_rel/heap.h"
#include "dolphin/dvd.h"
#include "dol/avfile.h"
#include "sdk_addresses.h"

/* ARAM DMA request queue (ARQ), Dolphin SDK names */
typedef void (*ARQCallback)(u32 pointerToARQRequest);

typedef struct ARQRequest {
    struct ARQRequest *next;
    u32 owner;
    u32 type;
    u32 priority;
    u32 source;
    u32 dest;
    u32 length;
    ARQCallback callback;
} ARQRequest;

extern void ARQPostRequest(ARQRequest *request, u32 owner, u32 type, u32 priority, uintptr_t source, uintptr_t dest, u32 length,
                           ARQCallback callback);
extern BOOL DVDCancelAsync(DVDCommandBlock *block, DVDCBCallback callback);

extern void disc_error_check(void);

/* An ARAM archive: header, entries (12 bytes each) and name table */
typedef struct ArcHeader {
    u32 magic;
    u32 offset;
    u32 size;
    u32 file_start;
} ArcHeader;

typedef struct ArcEntry {
    u32 name;
    u32 parent_or_offset;
    u32 size;
} ArcEntry;

typedef struct ArcInfo {
    ArcHeader *header;
    ArcEntry *entries;
    void *file_start;
    u32 count;
    char *strings;
    u32 fst_length;
    u32 curr_dir;
} ArcInfo;

extern s32 ARCInitHandle(void *header, ArcInfo *info);
extern s32 ARCConvertPathToEntrynum(ArcInfo *info, const char *path);

extern void reset_exec(void);
extern void timer_slot_start(u32 timer_index);
extern uintptr_t main_load_stream_buffer[2];


extern void GXSetTevColor(s32 id, GXColor color);
extern void bitmap_load_to_arena(s32 index);
extern void bitmap_store_images_ptr(u32 index);
extern void bitmap_load_to_heap(s32 index, s32 heap_id);
extern void sprite_init_objects(void);
extern void sprite_clear_buffer(void);

/* bitmap sets: per set, ten (bitmap, heap_id) pairs ended by -1 */
extern s32 load_mode_bitmap_sets[15][10][2];

/* An ARAM slot. flags: 0x80000000 being loaded, 0x40000000 file, 0x10000000 locked, 0x08000000 unnamed,
 * 0x04000000 archive. */
typedef struct LoadSlot {
    u32 flags;
    s32 id;
    u32 addr;
    u32 size;
} LoadSlot;

/* A queued load command */
typedef struct LoadCommand {
    u32 type;
    intptr_t first_arg;
    uintptr_t second_arg;
} LoadCommand;

/* The file being streamed into ARAM */
typedef struct LoadWork {
    u32 flags;
    AvFile file;
    LoadSlot *slot;
    u32 index;
    u32 chunk;
    u32 remaining;
    u32 total;
} LoadWork;

/* An opened file: kind 1 is a file already in ARAM (slot), else a DOL file */
typedef struct LoadHandle {
    s32 kind;
    AvFile file;
    LoadSlot slot;
} LoadHandle;

typedef void (*LoadCallback)(u32);

/* load.c .bss. The `= 0` objects lead the section in definition order; the others follow in first-use order. */
s32 load_queue_write_index = 0;             /* command queue head */
s32 load_queue_read_index = 0;             /* command queue tail */
volatile s32 load_stream_read_state = 0;    /* stream read state, set by the DVD callbacks load_stream_read_done/load_stream_clear_read_state */
volatile s32 load_stream_aram_busy = 0;    /* stream transfer busy, cleared by the ARQ callback load_stream_aram_done */
volatile s32 load_aram_read_busy = 0;    /* ARAM transfer busy, cleared by the ARQ callback load_aram_read_done */
u8 load_async_write_index = 0;              /* ARQ ring write index */
u8 load_async_read_index = 0;              /* ARQ ring read index */
LoadSlot load_slots[0x400];
LoadCommand load_commands[0x200];
u32 load_aram_cursor;                 /* ARAM allocation cursor */
u32 load_aram_start;                 /* ARAM start */
s32 load_next_free_slot;                 /* next free slot */
s32 load_async_busy[16];             /* ARQ ring busy */
s32 load_stream_kind;                 /* kind of the file being streamed */
s32 load_lock_new_slots;
u8 *load_stream_buffer;                 /* stream buffer */
u32 load_stream_buffer_size;                 /* stream buffer size */
LoadWork load_stream_work;
ARQRequest load_arq_request;
ARQRequest load_async_requests[16];      /* ARQ ring requests */
LoadCallback load_async_callbacks[16];    /* ARQ ring callbacks */
u32 load_aram_end;                 /* ARAM end */

void load_stream_aram_done(u32 request);
void load_aram_read_done(u32 request);
void load_read_async_done(u32 callback_arg);
int load_is_reading(void);
void load_stream_read_done(s32 result, DVDFileInfo *info);
void load_stream_clear_read_state(s32 result, DVDFileInfo *info);
LoadSlot *load_alloc_slot(u32 size);
int load_find_free_slot(int index);
int load_free_slots_in_range(u32 start, u32 size, u32 *out_end, s32 free_locked);
s32 load_next_command_index(s32 index);
s32 load_find_in_archives(const char *name, LoadSlot **out);
int load_extend_archive(LoadSlot *archive, s32 locked, s32 named);
void load_get_archive_entry_path(ArcInfo *info, u32 index, char *name, u32 size);
s32 load_is_busy(void);
void load_cancel_all(void);
u32 load_queue_set_aram_cursor(u32 value);
void load_set_aram_range(u32 start, u32 end);
u32 load_get_aram_start(void);
u32 load_get_aram_end(void);

void load_init(void) {
    s32 i;
    LoadSlot *p;

    p = load_slots;
    for (i = 0; i < 0x400; i++, p++) {
        p->flags = 0;
    }
    for (i = 0; i < 0x200; i++) {
        load_commands[i].type = 0;
    }
    load_set_aram_range(0x704000, 0xF23FFF);
    load_aram_cursor = load_aram_start;
    load_stream_read_state = 0;
    load_aram_read_busy = 0;
    load_next_free_slot = 0;
    load_stream_aram_busy = 0;
    for (i = 0; i < 16; i++) {
        load_async_busy[i] = 0;
    }
    load_stream_kind = 0;
    load_lock_new_slots = 0;
    load_stream_buffer = (u8 *)main_load_stream_buffer[0];
    load_stream_buffer_size = 0x1E000;
}

void load_stream_aram_done(u32 request) {
    load_stream_aram_busy = 0;
}

#define HALF ((load_stream_buffer_size >> 1) & ~31)

void load_update(void) {
    LoadCommand *cmd;
    void *file_or_buffer;
    LoadSlot *slot_or_dest;

    if (load_queue_read_index == load_queue_write_index) {
        return;
    }
    cmd = &load_commands[load_queue_read_index];
    switch (cmd->type) {
    case 14:
        cmd->type = 0;
        load_queue_read_index = load_next_command_index(load_queue_read_index);
        break;
    case 12:
        if (load_stream_read_state > 0) {
            break;
        }
        load_stream_buffer = (u8 *)cmd->first_arg;
        load_stream_buffer_size = (u32)cmd->second_arg;
        load_queue_read_index = load_next_command_index(load_queue_read_index);
        break;
    case 11:
        if (load_stream_read_state > 0) {
            break;
        }
        load_aram_cursor = (u32)cmd->first_arg;
        load_queue_read_index = load_next_command_index(load_queue_read_index);
        break;
    case 13:
        if (load_stream_read_state > 0) {
            break;
        }
        ((void (*)(uintptr_t))cmd->first_arg)(cmd->second_arg);
        load_queue_read_index = load_next_command_index(load_queue_read_index);
        break;
    /* commands 1-6 open a file_or_buffer; they share the loader below and differ only in kind */
    case 1: load_stream_kind = 0; goto start;
    case 2: load_stream_kind = 1; goto start; /* same loader, next kind */
    case 3: load_stream_kind = 2; goto start; /* same loader, next kind */
    case 4: load_stream_kind = 3; goto start; /* same loader, next kind */
    case 5: load_stream_kind = 4; goto start; /* same loader, next kind */
    case 6: load_stream_kind = 5;
    start:
        if (load_stream_read_state > 0) {
            break;
        }
        memset(&load_stream_work, 0, sizeof(LoadWork));
        file_or_buffer = &load_stream_work.file;
        if (!av_file_fast_open((s32)cmd->first_arg, file_or_buffer)) {
            OSPanic("load.c", 0x138, "cannot open file\n");
        }
        load_stream_work.flags |= 1;
        load_stream_work.total = av_file_get_size(file_or_buffer);
        load_stream_work.index = 0;
        load_stream_work.remaining = (load_stream_work.total + 31) & ~31;
        load_stream_work.chunk = load_stream_work.remaining < HALF ? load_stream_work.remaining : HALF;
        slot_or_dest = load_alloc_slot(load_stream_work.total);
        load_stream_work.slot = slot_or_dest;
        if (slot_or_dest == NULL) {
            av_file_close(file_or_buffer);
            load_stream_work.flags &= ~1;
            load_queue_read_index = load_next_command_index(load_queue_read_index);
            break;
        }
        slot_or_dest->id = (s32)cmd->first_arg;
        load_stream_read_state = 1;
        if (!av_file_read_async(file_or_buffer, load_stream_buffer, load_stream_work.chunk, load_stream_work.index * HALF, load_stream_read_done,
                         load_stream_clear_read_state, 0)) {
            OSPanic("load.c", 0x150, "cannot read file\n");
        }
        cmd->type = 7;
        break;
    case 7:
        if (load_stream_read_state < 0) {
            cmd->type = 14;
            load_stream_read_state = 0;
            break;
        }
        if (load_stream_read_state != 0) {
            break;
        }
    case 8:
    transfer:
        file_or_buffer = load_stream_buffer + HALF * (load_stream_work.index & 1);
        slot_or_dest = (LoadSlot *)(uintptr_t)(load_stream_work.slot->addr + load_stream_work.index * HALF);
        load_stream_aram_busy = 1;
        ARQPostRequest(&load_arq_request, 0, 0, 1, (uintptr_t)file_or_buffer, (uintptr_t)slot_or_dest, load_stream_work.chunk, load_stream_aram_done);
        load_stream_work.index++;
        load_stream_work.remaining -= load_stream_work.chunk;
        if (load_stream_work.remaining == 0) {
            cmd->type = 10;
            break;
        }
        load_stream_work.chunk = load_stream_work.remaining < HALF ? load_stream_work.remaining : HALF;
        file_or_buffer = load_stream_buffer + HALF * (load_stream_work.index & 1);
        load_stream_read_state = 1;
        if (!av_file_read_async(&load_stream_work.file, file_or_buffer, load_stream_work.chunk, load_stream_work.index * HALF,
                         load_stream_read_done, load_stream_clear_read_state, 0)) {
            OSPanic("load.c", 0x195, "cannot read file\n");
        }
        cmd->type = 9;
    case 9:
        if (load_stream_aram_busy != 0) {
            break;
        }
        if (load_stream_read_state < 0) {
            cmd->type = 14;
            load_stream_read_state = 0;
            break;
        }
        if (load_stream_read_state != 0) {
            break;
        }
        /* both transfers are done: start the next chunk */
        goto transfer;
    case 10:
        if (load_stream_aram_busy != 0) {
            break;
        }
        switch (load_stream_kind) {
        case 0:
            load_stream_work.slot->flags = 0x40000000;
            break;
        case 1:
            load_stream_work.slot->flags = 0x50000000;
            break;
        case 2:
        case 4:
            if (!load_extend_archive(load_stream_work.slot, 0, load_stream_kind == 4)) {
                OSPanic("load.c", 0x1C7, "ARAM archive extend error");
            }
            load_stream_work.slot->flags = (load_stream_kind == 4) ? 0 : 0x4000000;
            break;
        case 3:
        case 5:
            if (!load_extend_archive(load_stream_work.slot, 1, load_stream_kind == 5)) {
                OSPanic("load.c", 0x1D1, "ARAM archive extend error");
            }
            load_stream_work.slot->flags = (load_stream_kind == 5) ? 0 : 0x14000000;
            break;
        }
        av_file_close(&load_stream_work.file);
        load_stream_work.flags &= ~1;
        load_stream_kind = 0;
        load_queue_read_index = load_next_command_index(load_queue_read_index);
        break;
    }
}

int load_open(const char *name, LoadHandle *handle) {
    LoadSlot *slot;
    int status;
    int i;

    status = load_find_in_archives(name, &slot);
    if (status >= 0) {
        handle->kind = 1;
        handle->slot = *slot;
        return 1;
    }

    if (status < 0) {
        status = av_file_path_to_entrynum(name);
    }
    if (status < 0) {
        return 0;
    }

    slot = load_slots;
    for (i = 0; i < 0x400; i++) {
        if ((slot->flags & 0x40000000) != 0 && (slot->flags & 0x08000000) == 0 && slot->id == status) {
            handle->kind = 1;
            handle->slot = *slot;
            return 1;
        }
        slot++;
    }

    handle->kind = 0;
    return av_file_fast_open(status, &handle->file);
}

intptr_t load_close(LoadHandle *handle) {
    intptr_t result;

    switch (handle->kind) {
    case 1:
        result = 1;
        break;
    case 0:
    default:
        result = av_file_close(&handle->file);
        break;
    }
    return result;
}

void load_aram_read_done(u32 request) {
    load_aram_read_busy = 0;
}

intptr_t load_read(LoadHandle *handle, void *addr, s32 length, u32 offset) {
    ARQRequest req;

    switch (handle->kind) {
    case 1:
        load_aram_read_busy = 1;
        DCInvalidateRange(addr, length);
        ARQPostRequest(&req, 0, 1, 1, handle->slot.addr + offset, (uintptr_t)addr, length, load_aram_read_done);
        while (load_is_reading() != 0) {
            reset_exec();
        }
        return length;
    default:
        return av_file_read(&handle->file, addr, length, offset);
    }
}

uintptr_t load_read_async(LoadHandle *handle, void *addr, s32 length, u32 offset, LoadCallback callback) {
    u32 i;
    u32 indexBytes;
    u8 n;
    u32 size;
    u32 off;
    ARQRequest *req;

    i = load_async_write_index;
    n = i + 1;
    load_async_write_index = i + 1;
    indexBytes = i << 2;
    req = &load_async_requests[i];
    *(s32 *)((u8 *)load_async_busy + indexBytes) = 1;
    *(LoadCallback *)((u8 *)load_async_callbacks + indexBytes) = callback;
    off = offset;
    load_async_write_index = (n > 15) ? 0 : n;
    switch (handle->kind) {
    case 1:
        size = length;
        DCInvalidateRange(addr, size);
        ARQPostRequest(req, 0, 1, 1, handle->slot.addr + off, (uintptr_t)addr, size, load_read_async_done);
        return 1;
    default:
        return av_file_read_async(&handle->file, addr, length, off, (DVDCallback)load_read_async_done, load_read_async_done, 0);
    }
}

/* arg0 is passed straight through to the slot's callback (r3 is untouched before bctrl). */
void load_read_async_done(u32 callback_arg) {
    LoadCallback f;
    u8 v;

    load_async_busy[load_async_read_index] = 0;
    f = load_async_callbacks[load_async_read_index];
    if (f != 0) {
        f(callback_arg);
    }
    load_async_read_index++;
    v = load_async_read_index;
    load_async_read_index = (v > 15) ? 0 : v;
}

/* Reports whether an ARAM transfer is active or any ARQ ring entry is pending. */
int load_is_reading(void) {
    s8 i;

    if (load_aram_read_busy != 0) {
        return 1;
    }
    for (i = 0; i < 16; i++) {
        if (load_async_busy[i] != 0) {
            return 1;
        }
    }
    return 0;
}

u32 load_get_size(LoadHandle *handle) {
    u32 result;

    switch (handle->kind) {
    case 1:
        result = handle->slot.size;
        break;
    default:
        result = av_file_get_size(&handle->file);
        break;
    }
    return result;
}

void *load_get_start_addr(LoadHandle *handle) {
    switch (handle->kind) {
    case 1:
        return (void *)handle->slot.addr;
    default:
        return (void *)av_file_get_start_addr(&handle->file);
    }
}

void load_stream_read_done(s32 result, DVDFileInfo *info) {
    reset_exec();
    load_stream_read_state = result < 0 ? result : 0;
}

void load_stream_clear_read_state(s32 result, DVDFileInfo *info) {
    load_stream_read_state = 0;
}

LoadSlot *load_alloc_slot(u32 size) {
    s32 wrapped = 0;
    LoadSlot *slot;
    u32 addr;
    u32 aligned_size;

    aligned_size = (size + 0x1F) & ~0x1F;
    do {
        if (load_aram_end - load_aram_cursor > aligned_size) {
            addr = load_aram_cursor;
            load_aram_cursor = addr + aligned_size;
        } else {
            if (load_aram_end - load_aram_start < aligned_size) {
                return NULL;
            }
            addr = load_aram_start;
            load_aram_cursor = addr + aligned_size;
            if (wrapped != 0) {
                return NULL;
            }
            wrapped = 1;
        }
    } while (((u32)load_free_slots_in_range(addr, aligned_size, &load_aram_cursor, 0)) == 0);

    slot = load_slots;
    slot += load_next_free_slot;
    load_next_free_slot = load_find_free_slot(load_next_free_slot);
    slot->flags = 0x80000000;
    slot->addr = addr;
    slot->size = size;
    return slot;
}

int load_find_free_slot(int index) {
    s32 j;

    for (j = 0; j < 0x400; j++) {
        index++;
        if (load_slots[index].flags == 0) {
            return index;
        }
        if (index >= 0x400) {
            index = 0;
        }
    }
    return index;
}

int load_free_slots_in_range(u32 start, u32 size, u32 *out_end, s32 free_locked) {
    LoadSlot *slot;
    u32 i;
    u32 total;
    u32 end;

    slot = load_slots;
    total = -1;
    for (i = 0; i < 0x400; i++, slot++) {
        if (slot->flags != 0) {
            if (slot->addr < start + size) {
                end = slot->addr + slot->size;
                if (end > start) {
                    if (free_locked == 0 && (slot->flags & 0x10000000) != 0) {
                        if (out_end != 0) {
                            *out_end = end;
                        }
                        return 0;
                    }
                    slot->flags = 0;
                    if (total == (u32)-1) {
                        total = 0;
                    }
                    total += slot->size;
                }
            }
        }
    }
    return total;
}

s32 load_next_command_index(s32 index) {
    index += 1;
    if (index >= 0x200) {
        index = 0;
    }
    return index;
}

s32 load_find_in_archives(const char *name, LoadSlot **out) {
    s32 n;
    s32 i;
    s32 result;
    ArcHeader *hdr;
    ARQRequest arq;
    char buf[256];
    LoadSlot *tab;
    u32 key;
    LoadSlot *e;
    s32 ok;

    e = load_slots;
    result = -1;
    for (i = 0; i < 0x400 && result == -1; i++, e++) {
        if ((e->flags & 0x04000000) != 0) {
            while (load_is_reading()) {
                reset_exec();
            }
            load_aram_read_busy = 1;
            DCInvalidateRange(load_stream_buffer, e->size);
            ARQPostRequest(&arq, 0, 1, 1, e->addr, (uintptr_t)load_stream_buffer, e->size, load_aram_read_done);
            while (load_is_reading()) {
                reset_exec();
            }
            hdr = (ArcHeader *)load_stream_buffer;
            {
                ArcInfo res;
                ok = ARCInitHandle(hdr, &res);
                if (!ok) {
                    OSPanic("load.c", 0x370, "not archive file");
                }
                av_file_get_current_dir(buf, 0xff);
                strcat(buf, "/");
                strcat(buf, name);
                result = ARCConvertPathToEntrynum(&res, buf);
            }
            if (result > 0) {
                key = e->addr + ((ArcEntry *)(load_stream_buffer + hdr->offset))[result].parent_or_offset;
                tab = load_slots;
                for (n = 0; n < 0x400; n++, tab++) {
                    if ((tab->flags & 0x48000000) == 0x48000000 && tab->addr == key) {
                        *out = tab;
                        break;
                    }
                }
            }
        }
    }
    return result;
}

/* an entry as load_extend_archive reads it: the type byte, then offset and size */
typedef struct ArcFileEntry {
    u8 type;
    u8 pad_1[3];
    u32 offset;
    u32 size;
} ArcFileEntry;

int load_extend_archive(LoadSlot *archive, s32 locked, s32 named) {
    ARQRequest request;
    char name[0x40];
    ArcInfo result;
    u32 offset;
    ArcHeader *header;
    u32 aram;
    u32 size;
    s32 count;
    ArcFileEntry *entry;
    s32 i;
    LoadSlot *slot;
    s32 k;
    s32 next;
    u32 slotAddr;
    u32 slotSize;

    aram = archive->addr;
    while (load_is_reading()) {
        reset_exec();
    }
    load_aram_read_busy = 1;
    DCInvalidateRange(load_stream_buffer, 0x20);
    ARQPostRequest(&request, 0, 1, 1, aram, (uintptr_t)load_stream_buffer, 0x20, load_aram_read_done);
    while (load_is_reading()) {
        reset_exec();
    }
    header = (ArcHeader *)load_stream_buffer;
    size = (header->size + 0x1f) & ~0x1f;
    offset = header->offset;
    archive->size = size + offset;
    load_aram_read_busy = 1;
    DCInvalidateRange(load_stream_buffer + offset, size);
    ARQPostRequest(&request, 0, 1, 1, aram + offset, (uintptr_t)(load_stream_buffer + offset), size, load_aram_read_done);
    while (load_is_reading()) {
        reset_exec();
    }
    if (ARCInitHandle(header, &result) == 0) {
        OSReport("Not ARAM Archive File !\n");
        return 0;
    }
    entry = (ArcFileEntry *)(load_stream_buffer + offset);
    count = entry->size;
    for (i = 0; i < count; i++, entry++) {
        if (entry->type == 0) {
            slotAddr = entry->offset;
            slotSize = entry->size;
            slot = &load_slots[load_next_free_slot];
            slot->flags = (locked ? 0x10000000 : 0) | 0x40000000;
            slot->addr = aram + slotAddr;
            slot->size = (slotSize + 0x1f) & ~0x1f;
            if (named) {
                load_get_archive_entry_path(&result, i, name, 0x40);
                slot->id = av_file_path_to_entrynum(name);
            } else {
                slot->flags |= 0x08000000;
                slot->id = i;
            }
            next = load_next_free_slot;
            for (k = 0; k < 0x400; k++) {
                next++;
                if (load_slots[next].flags == 0) {
                    break;
                }
                if (next >= 0x400) {
                    next = 0;
                }
            }
            load_next_free_slot = next;
        }
    }
    return 1;
}

void load_get_archive_entry_path(ArcInfo *info, u32 index, char *name, u32 size) {
    char *path;
    ArcEntry *base;
    ArcEntry *entry;
    u32 value;
    s32 flag;

    base = info->entries;
    entry = &base[index];
    path = (char *)alloc_zeroed_from_heap(__OSCurrHeap, size, "load.c", 0x3f4);
    value = entry->name;
    strcpy(name, info->strings + (value & 0x00ffffff));

    while (entry > base) {
        value = entry->name;
        flag = (value & 0xff000000) != 0;
        if (flag != 0) {
            strcpy(path, info->strings + (value & 0x00ffffff));
            strcat(path, "/");
            strcat(path, name);
            strcpy(name, path);
            entry = &base[entry->parent_or_offset];
        } else {
            entry--;
        }
    }

    alloc_free_to_heap(__OSCurrHeap, path, "load.c", 0x402);
}

/* Queues a file load; kinds 1, 3 and 5 become 2, 4 and 6 while load_lock_new_slots is set. */
s32 load_queue_file(const char *path, s32 kind) {
    s32 entry;
    s32 index;
    LoadCommand *cmd;
    s32 next;

    if (load_lock_new_slots != 0) {
        switch (kind) {
        case 3:
        case 1:
        case 5:
            kind++;
            break;
        }
    }

    entry = av_file_path_to_entrynum(path);
    if (entry < 0) {
        return -1;
    }

    if (load_queue_write_index == load_queue_read_index) {
        timer_slot_start(2);
    }

    index = load_queue_write_index;
    next = index + 1;
    if (next >= 0x200) {
        next = 0;
    }

    if (load_queue_read_index == next) {
        return -1;
    }

    cmd = load_commands;
    cmd += index;
    load_queue_write_index = next;
    cmd->type = kind;
    cmd->first_arg = entry;
    return index;
}

u32 load_free_slot_at(u32 addr, s32 free_locked) {
    u32 result;

    if (load_is_busy() != 0) {
        load_cancel_all();
    }
    result = load_free_slots_in_range(addr, 1, NULL, free_locked);
    if (result == (u32)-1) {
        result = 0;
    }
    return result;
}

s32 load_is_busy(void) {
    s32 value;

    disc_error_check();
    value = load_queue_read_index;
    return load_queue_write_index != value;
}

s32 load_cancel(u32 index) {
    u32 *flags;
    LoadCommand *cmd = load_commands;
    u32 i;
    LoadSlot *slot;
    s32 type;

    cmd += index;
    type = cmd->type;
    switch (type) {
    case 1:
    case 2:
    case 0xB:
    case 0xD:
        cmd->type = 0xE;
        cmd->first_arg = -1;
        break;
    case 7:
    case 8:
    case 9:
    case 0xA:
        slot = load_slots;
        if (load_stream_work.file.kind == 0) {
            DVDCancelAsync(&load_stream_work.file.info.cb, NULL);
        }
        for (i = 0; i < 0x400; i++, slot++) {
            if (slot->flags != 0 && slot->id == cmd->first_arg) {
                flags = &slot->flags;
                *flags = 0;
                load_aram_cursor = slot->addr;
            }
        }
        break;
    default:
        return 0;
    }
    return 1;
}

/* Frees the slots still being loaded and drops the queued commands. */
void load_cancel_all(void) {
    LoadSlot *slot;
    int i;

    slot = load_slots;
    for (i = 0; i < 0x400;) {
        if (slot->flags == 0x80000000) {
            slot->flags = 0;
            load_aram_cursor = slot->addr;
        }
        i++;
        slot++;
    }
    load_queue_read_index = load_queue_write_index;
}

void load_queue_reset_aram_cursor(void) {
    load_queue_set_aram_cursor(load_aram_start);
}

u32 load_queue_set_aram_cursor(u32 value) {
    s32 next;
    s32 current;
    u32 initial;
    u32 address;
    LoadCommand *cmd;

    address = value;
    initial = load_queue_write_index;
    next = initial + 1;
    current = initial;
    if (next >= 0x200) {
        next = 0;
    }
    if (load_queue_read_index == next) {
        return -1;
    }
    if (address < load_get_aram_start() || address > load_get_aram_end()) {
        address = load_get_aram_start();
    }
    cmd = load_commands;
    cmd += load_queue_write_index;
    load_queue_write_index = next;
    cmd->type = 0xb;
    cmd->first_arg = address;
    return current;
}

/* Queues a call of arg0 with the argument arg1, once the loads before it are done. */
u32 load_queue_call(void *callback, volatile void *callback_arg) { /* fzgx-allow: S2 callers pass volatile cursor/handle slots */
    u32 index;
    s32 next;
    LoadCommand *cmd;
    s32 current;

    index = load_queue_write_index;
    next = index + 1;
    current = index;
    if (next >= 512) {
        next = 0;
    }
    if (load_queue_read_index == next) {
        return -1;
    }
    cmd = load_commands + index;
    load_queue_write_index = next;
    cmd->type = 13;
    cmd->first_arg = (uintptr_t)callback;
    cmd->second_arg = (uintptr_t)callback_arg;
    return current;
}

u32 load_queue_set_stream_buffer(uintptr_t buffer, u32 size) {
    u32 index;
    s32 next;
    LoadCommand *cmd;
    s32 current;

    index = load_queue_write_index;
    next = index + 1;
    current = index;
    if (next >= 512) {
        next = 0;
    }
    if (load_queue_read_index == next) {
        return -1;
    }
    cmd = load_commands + index;
    load_queue_write_index = next;
    cmd->type = 12;
    cmd->first_arg = buffer;
    cmd->second_arg = size;
    return current;
}

s32 load_queue_reset_stream_buffer(void) {
    LoadCommand *cmd;
    uintptr_t value;
    s32 current;
    s32 next;

    value = main_load_stream_buffer[0];
    current = (u32)load_queue_write_index; /* read unsigned, like the other queue writers */
    next = current + 1;
    if (next >= 0x200) {
        next = 0;
    }
    if (load_queue_read_index == next) {
        return -1;
    }
    cmd = load_commands + current;
    load_queue_write_index = next;
    cmd->type = 0xc;
    cmd->first_arg = value;
    cmd->second_arg = 0x20000 - 0x2000;
    return current;
}

u32 load_get_aram_cursor(void) {
    return load_aram_cursor;
}

s32 load_get_file_addr(const char *path) {
    s32 value;
    s32 i;
    LoadSlot *slot;

    value = av_file_path_to_entrynum(path);
    if (value == -1) {
        return -1;
    }
    slot = load_slots;
    for (i = 0; i < 0x400;) {
        if (slot->flags != 0 && slot->id == value) {
            return slot->addr;
        }
        i++;
        slot++;
    }
    return -1;
}

s32 load_unlock_file(const char *path) {
    LoadSlot *slot;
    s32 count;
    s32 i;
    s32 value;

    count = 0;
    value = av_file_path_to_entrynum(path);
    slot = load_slots;
    for (i = 0; i < 1024; i++, slot++) {
        if ((slot->flags & 0x10000000) != 0 && slot->id == value) {
            slot->flags &= ~0x10000000;
            count++;
        }
    }
    return count;
}

void load_set_lock_new_slots(u32 value) {
    load_lock_new_slots = value;
}

void load_set_aram_range(u32 start, u32 end) {
    load_aram_start = start;
    load_aram_end = end;
}

u32 load_get_aram_start(void) {
    return load_aram_start;
}

u32 load_get_aram_end(void) {
    return load_aram_end;
}

/* Called from game_init: drops the queue, then frees every slot that is not locked (0x10000000, set in
 * load_extend_archive) and lowers the next free slot. */
void load_free_unlocked_slots(void) {
    LoadSlot *slot;
    s32 i;

    if (load_is_busy()) {
        load_cancel_all();
    }
    slot = load_slots;
    for (i = 0; i < 0x400; i++, slot++) {
        if (!(slot->flags & 0x10000000)) {
            slot->flags = 0;
            if (i < load_next_free_slot) {
                load_next_free_slot = i;
            }
        }
    }
}

void load_free_all_slots(void) {
    LoadSlot *slot;
    s32 j;

    if (load_is_busy()) {
        load_cancel_all();
    }
    slot = load_slots;
    for (j = 0; j < 0x400; j++, slot++) {
        slot->flags = 0;
    }
    load_next_free_slot = 0;
}

u32 load_get_aram_size(void) {
    return load_aram_end - load_aram_start;
}

u32 load_calc_used_size(void) {
    LoadSlot *slot;
    u32 i;
    u32 total;

    total = 0;
    slot = load_slots;
    for (i = 0; i < 0x400; i++, slot++) {
        if ((slot->flags & 0x64000000) != 0) {
            total += slot->size;
        }
    }
    return total;
}

u32 load_calc_locked_size(void) {
    LoadSlot *slot;
    u32 i;
    u32 total;

    total = 0;
    slot = load_slots;
    for (i = 0; i < 0x400; i++, slot++) {
        if ((slot->flags & 0x10000000) != 0) {
            total += slot->size;
        }
    }
    return total;
}

#include "dolphin/GXVert.h"

typedef struct Pos {
    f32 x, y, z;
} Pos;

static inline void load_put_pos(f32 x, f32 y, f32 z) {
    GXPosition3f32(x, y, z);
}

/* Draws the ARAM map: the whole range, the free range and one bar per slot coloured by its flags. */
void load_draw_aram_map(Pos *pos, f32 width, f32 height) {
    LoadSlot *slot;
    s32 i;
    s32 draw;

    gx_cache_set_z_mode(0, 7, 0);
    gx_cache_set_num_chans(1);
    gx_cache_set_num_tex_gens(0);
    gx_cache_set_num_tev_stages(1);
    gx_cache_set_tev_direct(0);
    gx_cache_set_chan_ctrl(4, 0, 0, 0, 0, 2, 2);
    gx_cache_set_tev_swap_mode(0, 0, 0);
    gx_cache_set_tev_order(0, 255, 255, 4);
    gx_cache_set_tev_color_in(0, 15, 15, 15, 2);
    gx_cache_set_tev_color_op(0, 0, 0, 0, 1, 0);
    gx_cache_set_tev_alpha_in(0, 7, 7, 7, 1);
    gx_cache_set_tev_alpha_op(0, 0, 0, 0, 1, 0);
    gx_cache_set_blend_mode(1, 4, 5, 0);
    gx_cache_set_cull_mode(2);
    gxutil_set_vtx_desc_direct(512);
    {
        GXColor color = { 0x00, 0x00, 0x00, 0xFF };
        GXSetTevColor(1, color);
    }
    GXBegin(128, 7, 4);
    load_put_pos(pos->x, pos->y, pos->z);
    load_put_pos(pos->x + width, pos->y, pos->z);
    load_put_pos(pos->x + width, pos->y + height, pos->z);
    load_put_pos(pos->x, pos->y + height, pos->z);
    width -= 1.0f;
    height -= 1.0f;
    pos->x += 1.0f;
    pos->y += 1.0f;
    {
        GXColor color = { 0x7F, 0x7F, 0x7F, 0xFF };
        GXSetTevColor(1, color);
    }
    GXBegin(128, 7, 4);
    load_put_pos(pos->x, pos->y, pos->z - 0.001f);
    load_put_pos(pos->x + width, pos->y, pos->z - 0.001f);
    load_put_pos(pos->x + width, pos->y + height, pos->z - 0.001f);
    load_put_pos(pos->x, pos->y + height, pos->z - 0.001f);
    {
        GXColor color = { 0x00, 0x00, 0xFF, 0xFF };
        GXSetTevColor(1, color);
    }
    GXBegin(128, 7, 4);
    load_put_pos(pos->x + load_aram_start * width / 16777216.0f, pos->y, pos->z - 0.002f);
    load_put_pos(pos->x + load_aram_end * width / 16777216.0f, pos->y, pos->z - 0.002f);
    load_put_pos(pos->x + load_aram_end * width / 16777216.0f, pos->y + height, pos->z - 0.002f);
    load_put_pos(pos->x + load_aram_start * width / 16777216.0f, pos->y + height, pos->z - 0.002f);

    slot = load_slots;
    for (i = 0; i < 0x400; i++, slot++) {
        draw = 0;
        if (slot->flags == 0x40000000) {
            GXColor color = { 0xFF, 0x00, 0x00, 0xFF };
            GXSetTevColor(1, color);
            draw = 1;
        } else if (slot->flags == 0x50000000) {
            GXColor color = { 0xFF, 0x7F, 0xFF, 0xFF };
            GXSetTevColor(1, color);
            draw = 1;
        } else if (slot->flags == 0x20000000) {
            GXColor color = { 0x7F, 0x00, 0x00, 0xFF };
            GXSetTevColor(1, color);
            draw = 1;
        } else if (slot->flags == 0x30000000) {
            GXColor color = { 0x7F, 0x3F, 0x7F, 0xFF };
            GXSetTevColor(1, color);
            draw = 1;
        } else if (slot->flags == 0x80000000) {
            GXColor color = { 0xFF, 0xFF, 0x00, 0xFF };
            GXSetTevColor(1, color);
            draw = 1;
        } else if (slot->flags == 0x04000000) {
            GXColor color = { 0x7F, 0x7F, 0x7F, 0xFF };
            GXSetTevColor(1, color);
            draw = 1;
        } else if (slot->flags == 0x14000000) {
            GXColor color = { 0xFF, 0xFF, 0xFF, 0xFF };
            GXSetTevColor(1, color);
            draw = 1;
        } else if (slot->flags == 0x48000000) {
            GXColor color = { 0x4F, 0xFF, 0x4F, 0xFF };
            GXSetTevColor(1, color);
            draw = 1;
        } else if (slot->flags == 0x58000000) {
            GXColor color = { 0xAF, 0xFF, 0x4F, 0xFF };
            GXSetTevColor(1, color);
            draw = 1;
        }
        if (draw) {
            GXBegin(128, 7, 4);
            load_put_pos(pos->x + slot->addr * width / 16777216.0f, pos->y, pos->z - 0.002f);
            load_put_pos(pos->x + width * (slot->addr + slot->size) / 16777216.0f, pos->y, pos->z - 0.002f);
            load_put_pos(pos->x + width * (slot->addr + slot->size) / 16777216.0f, pos->y + height, pos->z - 0.002f);
            load_put_pos(pos->x + slot->addr * width / 16777216.0f, pos->y + height, pos->z - 0.002f);
        }
    }
}

/* Loads bitmap 0 into the arena and marks the three bitmap heaps as not made. */
void load_init_bitmaps(void) {
    bitmap_load_to_arena(0);
    bitmap_store_images_ptr(0);
    bitmap_heaps[0].heap = -1;
    bitmap_heaps[1].heap = -1;
    bitmap_heaps[2].heap = -1;
}

void load_mode_bitmaps(s16 index) {
    s32 *entry;
    s32 i;

    entry = load_mode_bitmap_sets[index][0];
    for (i = 0; i < 10; i++, entry += 2) {
        if (entry[0] != -1) {
            bitmap_load_to_heap(entry[0], entry[1]);
        } else {
            return;
        }
    }
}

/* Frees the bitmaps of one set. */
void load_free_mode_bitmaps(s16 index) {
    s32 *entry;
    s32 i;

    entry = load_mode_bitmap_sets[index][0];
    for (i = 0; i < 10; i++) {
        if (entry[i * 2] != -1) {
            bitmap_free(entry[i * 2]);
        } else {
            sprite_init_objects();
            sprite_clear_buffer();
            break;
        }
    }
}
