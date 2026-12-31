/* Loading files in the background, through auxiliary memory. */
#include "game/load_command.h"
#include "dolphin/gx/GXEnum.h"
#include "game/image_id.h"
#include "dol/arc.h"
#include "dolphin/gx/GXInternal.h"
#include "dol/av.h"
#include "rel/main_rel/reset_api.h"
#include "rel/main_rel/_prolog_c_api.h"
#include "game/vec3.h"
#include "game/load_handle.h"
#include "dolphin/os_address.h"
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
#include "rel/main_rel/sprite_api.h"
#include "dolphin/ar.h"
#include "minmax.h"
#include "rel/main_rel/_prolog_api.h"
#include "dolphin/GXVert.h"

/* load_stream_kind */
#define STREAM_FILE 0
#define STREAM_FILE_LOCKED 1
#define STREAM_ARCHIVE 2
#define STREAM_ARCHIVE_LOCKED 3
#define STREAM_ARCHIVE_NAMED 4
#define STREAM_ARCHIVE_NAMED_LOCKED 5

/* bitmap sets: per set, ten (bitmap, heap_id) pairs ended by -1 */
extern s32 load_mode_bitmap_sets[15][10][2];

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

typedef void (*LoadCallback)(uintptr_t);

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
intptr_t load_async_busy[16];             /* ARQ ring busy */
s32 load_stream_kind;                 /* kind of the file being streamed */
s32 load_lock_new_slots;
u8 *load_stream_buffer;                 /* stream buffer */
u32 load_stream_buffer_size;                 /* stream buffer size */
LoadWork load_stream_work;
ARQRequest load_arq_request;
ARQRequest load_async_requests[16];      /* ARQ ring requests */
LoadCallback load_async_callbacks[16];    /* ARQ ring callbacks */
u32 load_aram_end;                 /* ARAM end */

void load_stream_aram_done(uintptr_t request);
void load_aram_read_done(uintptr_t request);
void load_read_async_done(uintptr_t callback_arg);
int load_is_reading(void);
void load_stream_read_done(s32 result, DVDFileInfo *info);
void load_stream_clear_read_state(s32 result, DVDFileInfo *info);
LoadSlot *load_alloc_slot(u32 size);
int load_find_free_slot(int index);
int load_free_slots_in_range(u32 start, u32 size, u32 *out_end, s32 free_locked);
s32 load_next_command_index(s32 index);
s32 load_find_in_archives(const char *name, LoadSlot **out);
int load_extend_archive(LoadSlot *archive, s32 locked, s32 named);
void load_get_archive_entry_path(ARCHandle *info, u32 index, char *name, u32 size);
s32 load_is_busy(void);
void load_cancel_all(void);
u32 load_queue_set_aram_cursor(u32 value);
void load_set_aram_range(u32 start, u32 end);
u32 load_get_aram_start(void);
u32 load_get_aram_end(void);

void load_init(void) {
    s32 i;
    LoadSlot *slot;

    slot = load_slots;
    for (i = 0; i < 0x400; i++, slot++) {
        slot->flags = 0;
    }
    for (i = 0; i < 0x200; i++) {
        load_commands[i].type = LOAD_CMD_NONE;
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
    load_stream_kind = STREAM_FILE;
    load_lock_new_slots = 0;
    load_stream_buffer = (u8 *)main_load_stream_buffer[0];
    load_stream_buffer_size = 0x1E000;
}

void load_stream_aram_done(uintptr_t request) {
    load_stream_aram_busy = 0;
}

/* One step of the load queue: starts the next command, or continues the file read or ARAM transfer in progress. */
void load_update(void) {
    LoadCommand *cmd;
    void *buffer;
    void *file;
    LoadSlot *slot;
    LoadSlot *dest;

    if (load_queue_read_index == load_queue_write_index) {
        return;
    }
    cmd = &load_commands[load_queue_read_index];
    switch (cmd->type) {
    case LOAD_CMD_CANCELED:
        cmd->type = LOAD_CMD_NONE;
        load_queue_read_index = load_next_command_index(load_queue_read_index);
        break;
    case LOAD_CMD_SET_BUFFER:
        if (load_stream_read_state > 0) {
            break;
        }
        load_stream_buffer = (u8 *)cmd->first_arg;
        load_stream_buffer_size = (u32)cmd->second_arg;
        load_queue_read_index = load_next_command_index(load_queue_read_index);
        break;
    case LOAD_CMD_SET_ARAM_CURSOR:
        if (load_stream_read_state > 0) {
            break;
        }
        load_aram_cursor = (u32)cmd->first_arg;
        load_queue_read_index = load_next_command_index(load_queue_read_index);
        break;
    case LOAD_CMD_CALL:
        if (load_stream_read_state > 0) {
            break;
        }
        ((void (*)(uintptr_t))cmd->first_arg)(cmd->second_arg);
        load_queue_read_index = load_next_command_index(load_queue_read_index);
        break;
    /* commands 1-6 open a buffer; they share the loader below and differ only in kind */
    case LOAD_CMD_FILE: load_stream_kind = STREAM_FILE; goto start;
    case LOAD_CMD_FILE_LOCKED: load_stream_kind = STREAM_FILE_LOCKED; goto start; /* same loader, next kind */
    case LOAD_CMD_ARCHIVE: load_stream_kind = STREAM_ARCHIVE; goto start; /* same loader, next kind */
    case LOAD_CMD_ARCHIVE_LOCKED: load_stream_kind = STREAM_ARCHIVE_LOCKED; goto start; /* same loader, next kind */
    case LOAD_CMD_ARCHIVE_NAMED: load_stream_kind = STREAM_ARCHIVE_NAMED; goto start; /* same loader, next kind */
    case LOAD_CMD_ARCHIVE_NAMED_LOCKED:
        load_stream_kind = STREAM_ARCHIVE_NAMED_LOCKED;
    start:
        if (load_stream_read_state > 0) {
            break;
        }
        memset(&load_stream_work, 0, sizeof(LoadWork));
        file = &load_stream_work.file;
        if (!av_file_fast_open((s32)cmd->first_arg, file)) {
            OSPanic("load.c", 0x138, "cannot open file\n");
        }
        load_stream_work.flags |= 1;
        load_stream_work.total = av_file_get_size(file);
        load_stream_work.index = 0;
        load_stream_work.remaining = OSRoundUp32B(load_stream_work.total);
        load_stream_work.chunk = MIN(load_stream_work.remaining, (load_stream_buffer_size >> 1) & ~31);
        slot = load_alloc_slot(load_stream_work.total);
        load_stream_work.slot = slot;
        if (slot == NULL) {
            av_file_close(file);
            load_stream_work.flags &= ~1;
            load_queue_read_index = load_next_command_index(load_queue_read_index);
            break;
        }
        slot->id = (s32)cmd->first_arg;
        load_stream_read_state = 1;
        if (!av_file_read_async(file, load_stream_buffer, load_stream_work.chunk,
                load_stream_work.index * ((load_stream_buffer_size >> 1) & ~31), load_stream_read_done,
                load_stream_clear_read_state, 0)) {
            OSPanic("load.c", 0x150, "cannot read file\n");
        }
        cmd->type = LOAD_CMD_READ_FIRST;
        break;
    case LOAD_CMD_READ_FIRST:
        if (load_stream_read_state < 0) {
            cmd->type = LOAD_CMD_CANCELED;
            load_stream_read_state = 0;
            break;
        }
        if (load_stream_read_state != 0) {
            break;
        }
    case LOAD_CMD_TRANSFER:
    transfer:
        buffer = load_stream_buffer + ((load_stream_buffer_size >> 1) & ~31) * (load_stream_work.index & 1);
        dest = (LoadSlot *)(uintptr_t)(load_stream_work.slot->addr + load_stream_work.index * ((load_stream_buffer_size >> 1) & ~31));
        load_stream_aram_busy = 1;
        ARQPostRequest(&load_arq_request, 0, 0, 1, (uintptr_t)buffer, (uintptr_t)dest, load_stream_work.chunk, load_stream_aram_done);
        load_stream_work.index++;
        load_stream_work.remaining -= load_stream_work.chunk;
        if (load_stream_work.remaining == 0) {
            cmd->type = LOAD_CMD_FINISH;
            break;
        }
        load_stream_work.chunk = MIN(load_stream_work.remaining, (load_stream_buffer_size >> 1) & ~31);
        buffer = load_stream_buffer + ((load_stream_buffer_size >> 1) & ~31) * (load_stream_work.index & 1);
        load_stream_read_state = 1;
        if (!av_file_read_async(&load_stream_work.file, buffer, load_stream_work.chunk,
                load_stream_work.index * ((load_stream_buffer_size >> 1) & ~31), load_stream_read_done,
                load_stream_clear_read_state, 0)) {
            OSPanic("load.c", 0x195, "cannot read file\n");
        }
        cmd->type = LOAD_CMD_READ_NEXT;
    case LOAD_CMD_READ_NEXT:
        if (load_stream_aram_busy != 0) {
            break;
        }
        if (load_stream_read_state < 0) {
            cmd->type = LOAD_CMD_CANCELED;
            load_stream_read_state = 0;
            break;
        }
        if (load_stream_read_state != 0) {
            break;
        }
        /* both transfers are done: start the next chunk */
        goto transfer;
    case LOAD_CMD_FINISH:
        if (load_stream_aram_busy != 0) {
            break;
        }
        switch (load_stream_kind) {
        case STREAM_FILE:
            load_stream_work.slot->flags = LOAD_SLOT_FILE;
            break;
        case STREAM_FILE_LOCKED:
            load_stream_work.slot->flags = LOAD_SLOT_LOCKED | LOAD_SLOT_FILE;
            break;
        case STREAM_ARCHIVE:
        case STREAM_ARCHIVE_NAMED:
            if (!load_extend_archive(load_stream_work.slot, 0, load_stream_kind == STREAM_ARCHIVE_NAMED)) {
                OSPanic("load.c", 0x1C7, "ARAM archive extend error");
            }
            load_stream_work.slot->flags = (load_stream_kind == STREAM_ARCHIVE_NAMED) ? 0 : LOAD_SLOT_ARCHIVE;
            break;
        case STREAM_ARCHIVE_LOCKED:
        case STREAM_ARCHIVE_NAMED_LOCKED:
            if (!load_extend_archive(load_stream_work.slot, 1, load_stream_kind == STREAM_ARCHIVE_NAMED_LOCKED)) {
                OSPanic("load.c", 0x1D1, "ARAM archive extend error");
            }
            load_stream_work.slot->flags = (load_stream_kind == STREAM_ARCHIVE_NAMED_LOCKED) ? 0 : LOAD_SLOT_LOCKED | LOAD_SLOT_ARCHIVE;
            break;
        }
        av_file_close(&load_stream_work.file);
        load_stream_work.flags &= ~1;
        load_stream_kind = STREAM_FILE;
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
        if ((slot->flags & LOAD_SLOT_FILE) != 0 && (slot->flags & LOAD_SLOT_NO_NAME) == 0 && slot->id == status) {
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

void load_aram_read_done(uintptr_t request) {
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
    indexBytes = i * sizeof(LoadCallback);
    req = &load_async_requests[i];
    *(intptr_t *)((u8 *)load_async_busy + indexBytes) = 1;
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

/* callback_arg is passed straight through to the slot's callback (r3 is untouched before bctrl). */
void load_read_async_done(uintptr_t callback_arg) {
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
    load_stream_read_state = MIN(result, 0);
}

void load_stream_clear_read_state(s32 result, DVDFileInfo *info) {
    load_stream_read_state = 0;
}

LoadSlot *load_alloc_slot(u32 size) {
    s32 wrapped = 0;
    LoadSlot *slot;
    u32 addr;
    u32 aligned_size;

    aligned_size = OSRoundUp32B(size);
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
    slot->flags = LOAD_SLOT_LOADING;
    slot->addr = addr;
    slot->size = size;
    return slot;
}

int load_find_free_slot(int index) {
    s32 j;

    for (j = 0; j < 0x400; j++) {
        index++;
#ifndef __MWERKS__
        /* The console tests the slot before it wraps, so it can hand out load_slots[0x400]. There that is
         * load_commands[0]; here it can be the loader's own busy flag, and the next read never ends. */
        if (index >= 0x400) {
            index = 0;
        }
#endif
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
                    if (free_locked == 0 && (slot->flags & LOAD_SLOT_LOCKED) != 0) {
                        if (out_end != 0) {
                            *out_end = end;
                        }
                        return 0;
                    }
                    slot->flags = 0;
                    if (total == -1) {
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
    ARCHeader *hdr;
    ARQRequest arq;
    char buf[256];
    LoadSlot *tab;
    u32 key;
    LoadSlot *slot;
    s32 ok;

    slot = load_slots;
    result = -1;
    for (i = 0; i < 0x400 && result == -1; i++, slot++) {
        if ((slot->flags & LOAD_SLOT_ARCHIVE) != 0) {
            while (load_is_reading()) {
                reset_exec();
            }
            load_aram_read_busy = 1;
            DCInvalidateRange(load_stream_buffer, slot->size);
            ARQPostRequest(&arq, 0, 1, 1, slot->addr, (uintptr_t)load_stream_buffer, slot->size, load_aram_read_done);
            while (load_is_reading()) {
                reset_exec();
            }
            hdr = (ARCHeader *)load_stream_buffer;
            {
                ARCHandle res;
                ok = ARCInitHandle(hdr, &res);
                if (!ok) {
                    OSPanic("load.c", 0x370, "not archive file");
                }
                av_file_get_current_dir(buf, 0xff);
                strcat(buf, "/");
                strcat(buf, name);
                result = ARCConvertPathToEntrynum(&res, (u8 *)buf);
            }
            if (result > 0) {
                key = slot->addr + ((ARCEntry *)(load_stream_buffer + hdr->fstStart))[result].parentOrPosition;
                tab = load_slots;
                for (n = 0; n < 0x400; n++, tab++) {
                    if ((tab->flags & (LOAD_SLOT_FILE | LOAD_SLOT_NO_NAME)) == (LOAD_SLOT_FILE | LOAD_SLOT_NO_NAME) && tab->addr == key) {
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
#ifdef __MWERKS__
    u8 type;
    u8 pad_1[3];
#else
    u32 name_offset : 24; /* ARCEntry.isDirAndStringOff is one word, whose top byte is the type */
    u32 type : 8;
#endif
    u32 offset;
    u32 size;
} ArcFileEntry;

int load_extend_archive(LoadSlot *archive, s32 locked, s32 named) {
    ARQRequest request;
    char name[0x40];
    ARCHandle result;
    u32 offset;
    ARCHeader *header;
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
    header = (ARCHeader *)load_stream_buffer;
    size = OSRoundUp32B(header->fstSize);
    offset = header->fstStart;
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
            slot->flags = (locked ? LOAD_SLOT_LOCKED : 0) | LOAD_SLOT_FILE;
            slot->addr = aram + slotAddr;
            slot->size = OSRoundUp32B(slotSize);
            if (named) {
                load_get_archive_entry_path(&result, i, name, 0x40);
                slot->id = av_file_path_to_entrynum(name);
            } else {
                slot->flags |= LOAD_SLOT_NO_NAME;
                slot->id = i;
            }
            next = load_next_free_slot;
            for (k = 0; k < 0x400; k++) {
                next++;
#ifndef __MWERKS__
                /* as in load_find_free_slot */
                if (next >= 0x400) {
                    next = 0;
                }
#endif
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

void load_get_archive_entry_path(ARCHandle *info, u32 index, char *name, u32 size) {
    char *path;
    ARCEntry *base;
    ARCEntry *entry;
    u32 value;
    s32 flag;

    base = info->FSTStart;
    entry = &base[index];
    path = alloc_zeroed_from_heap(__OSCurrHeap, size, "load.c", 0x3f4);
    value = entry->isDirAndStringOff;
    strcpy(name, info->FSTStringStart + (value & 0x00ffffff));

    while (entry > base) {
        value = entry->isDirAndStringOff;
        flag = (value & 0xff000000) != 0;
        if (flag != 0) {
            strcpy(path, info->FSTStringStart + (value & 0x00ffffff));
            strcat(path, "/");
            strcat(path, name);
            strcpy(name, path);
            entry = &base[entry->parentOrPosition];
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
        case LOAD_CMD_ARCHIVE:
        case LOAD_CMD_FILE:
        case LOAD_CMD_ARCHIVE_NAMED:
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
    if (result == -1) {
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
    case LOAD_CMD_FILE:
    case LOAD_CMD_FILE_LOCKED:
    case LOAD_CMD_SET_ARAM_CURSOR:
    case LOAD_CMD_CALL:
        cmd->type = LOAD_CMD_CANCELED;
        cmd->first_arg = -1;
        break;
    case LOAD_CMD_READ_FIRST:
    case LOAD_CMD_TRANSFER:
    case LOAD_CMD_READ_NEXT:
    case LOAD_CMD_FINISH:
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
        if (slot->flags == LOAD_SLOT_LOADING) {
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
    cmd->type = LOAD_CMD_SET_ARAM_CURSOR;
    cmd->first_arg = address;
    return current;
}

/* Queues a call of callback with callback_arg, once the loads before it are done. */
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
    cmd->type = LOAD_CMD_CALL;
    cmd->first_arg = (uintptr_t)callback;
    cmd->second_arg = (uintptr_t)callback_arg;
    return current;
}

u32 load_queue_set_stream_buffer(uintptr_t buffer, s32 size) {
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
    cmd->type = LOAD_CMD_SET_BUFFER;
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
    cmd->type = LOAD_CMD_SET_BUFFER;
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
        if ((slot->flags & LOAD_SLOT_LOCKED) != 0 && slot->id == value) {
            slot->flags &= ~LOAD_SLOT_LOCKED;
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
        if (!(slot->flags & LOAD_SLOT_LOCKED)) {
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
        if ((slot->flags & (LOAD_SLOT_FILE | LOAD_SLOT_UNUSED_KIND | LOAD_SLOT_ARCHIVE)) != 0) {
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
        if ((slot->flags & LOAD_SLOT_LOCKED) != 0) {
            total += slot->size;
        }
    }
    return total;
}

static inline void load_put_pos(f32 x, f32 y, f32 z) {
    GXPosition3f32(x, y, z);
}

/* Draws the ARAM map: the whole range, the free range and one bar per slot coloured by its flags. */
void load_draw_aram_map(Vec3 *pos, f32 width, f32 height) {
    LoadSlot *slot;
    s32 i;
    s32 draw;

    gx_cache_set_z_mode(0, GX_ALWAYS, 0);
    gx_cache_set_num_chans(1);
    gx_cache_set_num_tex_gens(0);
    gx_cache_set_num_tev_stages(1);
    gx_cache_set_tev_direct(GX_TEVSTAGE0);
    gx_cache_set_chan_ctrl(GX_COLOR0A0, 0, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_CLAMP, GX_AF_NONE);
    gx_cache_set_tev_swap_mode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP0);
    gx_cache_set_tev_order(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    gx_cache_set_tev_color_in(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_C0);
    gx_cache_set_tev_color_op(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
    gx_cache_set_tev_alpha_in(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_A0);
    gx_cache_set_tev_alpha_op(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
    gx_cache_set_blend_mode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    gx_cache_set_cull_mode(GX_CULL_BACK);
    gxutil_set_vtx_desc_direct(GX_VA_BIT(GX_VA_POS));
    {
        GXColor color = { 0x00, 0x00, 0x00, 0xFF };
        GXSetTevColor(GX_TEVREG0, color);
    }
    GXBegin(GX_QUADS, GX_VTXFMT7, 4);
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
        GXSetTevColor(GX_TEVREG0, color);
    }
    GXBegin(GX_QUADS, GX_VTXFMT7, 4);
    load_put_pos(pos->x, pos->y, pos->z - 0.001f);
    load_put_pos(pos->x + width, pos->y, pos->z - 0.001f);
    load_put_pos(pos->x + width, pos->y + height, pos->z - 0.001f);
    load_put_pos(pos->x, pos->y + height, pos->z - 0.001f);
    {
        GXColor color = { 0x00, 0x00, 0xFF, 0xFF };
        GXSetTevColor(GX_TEVREG0, color);
    }
    GXBegin(GX_QUADS, GX_VTXFMT7, 4);
    load_put_pos(pos->x + load_aram_start * width / 16777216.0f, pos->y, pos->z - 0.002f);
    load_put_pos(pos->x + load_aram_end * width / 16777216.0f, pos->y, pos->z - 0.002f);
    load_put_pos(pos->x + load_aram_end * width / 16777216.0f, pos->y + height, pos->z - 0.002f);
    load_put_pos(pos->x + load_aram_start * width / 16777216.0f, pos->y + height, pos->z - 0.002f);

    slot = load_slots;
    for (i = 0; i < 0x400; i++, slot++) {
        draw = 0;
        if (slot->flags == LOAD_SLOT_FILE) {
            GXColor color = { 0xFF, 0x00, 0x00, 0xFF };
            GXSetTevColor(GX_TEVREG0, color);
            draw = 1;
        } else if (slot->flags == (LOAD_SLOT_LOCKED | LOAD_SLOT_FILE)) {
            GXColor color = { 0xFF, 0x7F, 0xFF, 0xFF };
            GXSetTevColor(GX_TEVREG0, color);
            draw = 1;
        } else if (slot->flags == LOAD_SLOT_UNUSED_KIND) {
            GXColor color = { 0x7F, 0x00, 0x00, 0xFF };
            GXSetTevColor(GX_TEVREG0, color);
            draw = 1;
        } else if (slot->flags == (LOAD_SLOT_UNUSED_KIND | LOAD_SLOT_LOCKED)) {
            GXColor color = { 0x7F, 0x3F, 0x7F, 0xFF };
            GXSetTevColor(GX_TEVREG0, color);
            draw = 1;
        } else if (slot->flags == LOAD_SLOT_LOADING) {
            GXColor color = { 0xFF, 0xFF, 0x00, 0xFF };
            GXSetTevColor(GX_TEVREG0, color);
            draw = 1;
        } else if (slot->flags == LOAD_SLOT_ARCHIVE) {
            GXColor color = { 0x7F, 0x7F, 0x7F, 0xFF };
            GXSetTevColor(GX_TEVREG0, color);
            draw = 1;
        } else if (slot->flags == (LOAD_SLOT_ARCHIVE | LOAD_SLOT_LOCKED)) {
            GXColor color = { 0xFF, 0xFF, 0xFF, 0xFF };
            GXSetTevColor(GX_TEVREG0, color);
            draw = 1;
        } else if (slot->flags == (LOAD_SLOT_NO_NAME | LOAD_SLOT_FILE)) {
            GXColor color = { 0x4F, 0xFF, 0x4F, 0xFF };
            GXSetTevColor(GX_TEVREG0, color);
            draw = 1;
        } else if (slot->flags == (LOAD_SLOT_NO_NAME | LOAD_SLOT_LOCKED | LOAD_SLOT_FILE)) {
            GXColor color = { 0xAF, 0xFF, 0x4F, 0xFF };
            GXSetTevColor(GX_TEVREG0, color);
            draw = 1;
        }
        if (draw) {
            GXBegin(GX_QUADS, GX_VTXFMT7, 4);
            load_put_pos(pos->x + slot->addr * width / 16777216.0f, pos->y, pos->z - 0.002f);
            load_put_pos(pos->x + width * (slot->addr + slot->size) / 16777216.0f, pos->y, pos->z - 0.002f);
            load_put_pos(pos->x + width * (slot->addr + slot->size) / 16777216.0f, pos->y + height, pos->z - 0.002f);
            load_put_pos(pos->x + slot->addr * width / 16777216.0f, pos->y + height, pos->z - 0.002f);
        }
    }
}

/* Loads bitmap 0 into the arena and marks the three bitmap heaps as not made. */
void load_init_bitmaps(void) {
    bitmap_load_to_arena(IMAGE_GROUP_COM);
    bitmap_store_images_ptr(IMAGE_GROUP_COM);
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
