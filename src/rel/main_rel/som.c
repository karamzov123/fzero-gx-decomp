/* Unpacking .lz data, at once or in a thread. */
#include "dol/av.h"
#include "rel/main_rel/_prolog_b_api.h"
#include "rel/main_rel/reset_api.h"
#include "dolphin/os_address.h"
#include "types.h"
#include "game/load_handle.h"
#include "rel/main_rel/load_api.h"
#include "rel/main_rel/som_api.h"
#include "dolphin/vi.h"
#include <dolphin/os/OSThread.h>
#include "dolphin/os/OSCache.h"
#include "dol/mem_util.h"
#include "msl/string.h"
#include "rel/main_rel/heap.h"
#include "ppc_intrinsics.h"
#include "rel/main_rel/globals.h"

volatile u32 som_sync_buffer_size = 0x10000;  /* fzgx-allow: S2 retail keeps the load order */
volatile u32 som_async_buffer_size = 0x8000;  /* fzgx-allow: S2 retail keeps the load order */

typedef void (*SomCallback)(u32);

/* The decoder's argument block and thread (OSThread and a 0x2000-byte stack). The stream state is separate objects,
 * defined here to give retail's .bss addressing. */
u8 som_decode_args[0x10] __attribute__((aligned(32)));
struct SomThread {
    OSThread thread;
    u8 stack[0x2000];
} som_thread __attribute__((aligned(16)));

/* A file request of the stream decoder: a file name, where to decode to, and a callback that gets the size. */
typedef struct SomSource {
    char name[0x80];
    u8 *dst;
    SomCallback callback;
} SomSource;

// REVIEW NOTE: inferred. The request object is volatile because retail keeps the three stores of som_decode_handle_async in source
// order, name[0] first (it becomes the stbu). MWCC's scheduler keeps that order only if the byte store has to stay
// ahead of another instruction, and only two things make that so: the stores are volatile, or they go past the end
// of the declared object (an object declared smaller than 0x80 bytes also matches, measured). With a plain object
// the store of dst comes first (5 rows). The other state of this file next to the object (cursor, offset, buffer
// toggle, ready flag) is volatile in retail too. A pointer to volatile inside som_decode_handle_async gives the same bytes; they
// cannot tell which of the two the original had. som_decode_lzss_stream reads through a plain pointer (a volatile one is 2 rows
// off).
volatile SomSource som_source; /* fzgx-allow: S2 see the REVIEW NOTE above */

extern u8 som_read_byte_async(LoadHandle *file, void **buffers);
/* The stream reader's byte index. volatile: retail stores and reloads it with no call in between. */
volatile u32 som_read_index; /* fzgx-allow: S2 retail reloads it after its own store */
/* The stream reader's file position. */
volatile u32 som_file_offset; /* fzgx-allow: S2 retail keeps the load order */
/* The stream reader's buffer toggle. volatile: retail stores and reloads it with no call in between. */
volatile u8 som_read_buffer_index; /* fzgx-allow: S2 retail reloads it after its own store */
/* The streaming reader's DMA-ready flag: cleared before each read, set by the completion callback som_read_callback and
 * polled in som_read_byte_async's wait loop (plain: 64 rows in som_read_byte_async). */
volatile s32 som_read_done; /* fzgx-allow: S2 set by the DMA completion callback */

/* Retail returns a stack-slot address and immediately dereferences it in the
 * wrapper. Host compilers cannot rely on that lifetime; return the size itself. */
#ifdef __MWERKS__
typedef u32 *SomResult;
#define SOM_RESULT(size) (&(size))
#define SOM_SIZE(result) (*(result))
#else
typedef u32 SomResult;
#define SOM_RESULT(size) (size)
#define SOM_SIZE(result) (result)
#endif

typedef struct SomLzssArgs {
    u8 *src;
    u8 *dst;
    SomCallback callback;
} SomLzssArgs;

SomResult som_decode_lzss_mem(SomLzssArgs *args);
SomResult som_decode_lzss_stream(SomSource *source, const LoadHandle *handle);
u8 som_read_byte_sync(LoadHandle *file, u8 *buffer);

// Decodes a stream from memory: fills in the decoder's arguments and returns the decoded size.
u32 som_decode_mem(void *src, void *dst) {
#ifdef __MWERKS__
    SomLzssArgs *args = (SomLzssArgs *)som_decode_args;
#else
    SomLzssArgs storage;
    SomLzssArgs *args = &storage;
#endif
    args->src = src;
    args->dst = dst;
    args->callback = NULL;
    return SOM_SIZE(som_decode_lzss_mem(args));
}

/* LOST CODE (docs/LOST_CODE.md): STRIPPED-FUNCTION STAND-IN, not original code. It keeps the thread object's place in
 * .bss; the lost function probably started the decoder thread. */
static void som_standin_clear_thread(void) { som_thread.stack[0] = 0; }

SomResult som_decode_lzss_mem(SomLzssArgs *args) {
    u8 byte;
    s32 k;
    u32 size;
    s32 ring_pos;
    void (*callback)(u32 size);
    u8 *in;
    u8 *dst;
    u8 *out;
    s32 j;
    u8 text_buf[4096 + 18 - 1];
    s32 i;
    u32 flags;
    u32 end;
    u8 *src;

    src = args->src;
    callback = args->callback;
    out = args->dst;
    end = PPC_LWBRX(src, 0) + 8;
    size = PPC_LWBRX(src, 4);
    if (end == 0 || size == 0) {
        return 0;
    }
    in = src + 8;
    dst = out;
    for (i = 0; i < 4096 - 18; i++) {
        text_buf[i] = 0;
    }
    ring_pos = 4096 - 18;
    flags = 0;
    for (;;) {
        if (((flags >>= 1) & 0x100) == 0) {
            if (in - src >= end) {
                break;
            }
            flags = *in++ | 0xFF00;
        }
        if (flags & 1) {
            if (in - src >= end) {
                break;
            }
            byte = *in++;
            *dst++ = byte;
            text_buf[ring_pos++] = byte;
            ring_pos &= 4096 - 1;
        } else {
            if (in - src >= end) {
                break;
            }
            i = in[0];
            if (in + 1 - src >= end) {
                break;
            }
            j = in[1];
            in += 2;
            i |= (j & 0xF0) << 4;
            j = (j & 0x0F) + 2;
            for (k = 0; k <= j; k++) {
                byte = text_buf[(i + k) & (4096 - 1)];
                *dst++ = byte;
                text_buf[ring_pos++] = byte;
                ring_pos &= 4096 - 1;
            }
        }
    }
    if (callback != NULL) {
        callback(size);
    }
    return SOM_RESULT(size);
}

// Loads an LZSS-compressed file (Okumura layout: N = 4096 ring window, F = 18,
// start position N - F): an 8-byte header (compressed size, decompressed size)
// followed by flag-byte coded literals and 12/4-bit back references.
// Returns the decompressed size, or 0 on failure.
u32 som_decode_file_sync(char *path, u8 *out, u8 *read_buffer) {
    LoadHandle file;
    u32 hdr[2];
    u8 window[0x1000 + 18 - 1];
    u32 offset;
    u32 r;
    u32 pos;
    u8 *dst;
    u32 flags;
    u32 end;
    u32 size;
    int len;
    int k;
    s32 i;
    int n = 0x1000 - 18;
    u8 c;

    som_read_index = 0;
    som_file_offset = 0;
    if (load_open(path, &file) == 0) {
        return 0;
    }
    /* Packing the first byte high preserves file order only on big-endian hosts. */
#ifdef __MWERKS__
    hdr[0] = som_read_byte_sync(&file, read_buffer) << 24;
    hdr[0] |= som_read_byte_sync(&file, read_buffer) << 16;
    hdr[0] |= som_read_byte_sync(&file, read_buffer) << 8;
    hdr[0] |= som_read_byte_sync(&file, read_buffer);
    hdr[1] = som_read_byte_sync(&file, read_buffer) << 24;
    hdr[1] |= som_read_byte_sync(&file, read_buffer) << 16;
    hdr[1] |= som_read_byte_sync(&file, read_buffer) << 8;
    hdr[1] |= som_read_byte_sync(&file, read_buffer);
#else
    for (i = 0; i < 8; i++) {
        ((u8 *)hdr)[i] = som_read_byte_sync(&file, read_buffer);
    }
#endif
    end = PPC_LWBRX(hdr, 0) + 8;
    size = PPC_LWBRX(hdr, 4);
    if (end == 0 || size == 0) {
#ifndef __MWERKS__
        load_close(&file);
#endif
        return 0;
    }
    dst = out;
    pos = 8;
    for (i = 0; i < n; i++) {
        window[i] = 0;
    }
    r = n;
    flags = 0;
    for (;;) {
        flags >>= 1;
        if (!(flags & 0x100)) {
            if (pos >= end) {
                break;
            }
            flags = som_read_byte_sync(&file, read_buffer) | 0xFF00;
            pos++;
        }
        if (flags & 1) {
            if (pos >= end) {
                break;
            }
            c = som_read_byte_sync(&file, read_buffer);
            *dst++ = c;
            pos++;
            window[r++] = c;
            r &= 0xFFF;
        } else {
            if (pos >= end) {
                break;
            }
            offset = som_read_byte_sync(&file, read_buffer);
            if (pos + 1 >= end) {
                break;
            }
            c = som_read_byte_sync(&file, read_buffer);
            offset |= (c & 0xF0) << 4;
            len = (c & 0x0F) + 2;
            pos += 2;
            for (k = 0; k <= len; k++) {
                c = window[(offset + k) & 0xFFF];
                *dst++ = c;
                window[r++] = c;
                r &= 0xFFF;
            }
        }
    }
    load_close(&file);
    return size;
}

u32 som_decode_file_async(const char *path, void *dst) {
    strcpy((char *)&som_source, path);
    som_source.dst = dst;
    som_source.callback = 0;
    return SOM_SIZE(som_decode_lzss_stream((SomSource *)&som_source, NULL));
}

u32 som_decode_handle_async(const LoadHandle *handle, void *dst) {
    som_source.name[0] = 0;
    som_source.dst = dst;
    som_source.callback = 0;
    return SOM_SIZE(som_decode_lzss_stream((SomSource *)&som_source, handle));
}

s32 som_is_thread_running(void) {
    disc_error_check();
    return OSIsThreadTerminated(&som_thread.thread) == 0;
}

enum { SOM_READ_FAILED = -1, SOM_READ_PENDING = 0, SOM_READ_READY = 1 };

static inline void som_wait_for_read(void) {
    while (som_read_done == SOM_READ_PENDING) {
        disc_error_check();
        pad_update();
        reset_exec();
        VIWaitForRetrace();
    }
}

static inline void som_close_stream(LoadHandle *file, void **buffers) {
#ifndef __MWERKS__
    /* A resident file close does not drain the next buffer's prefetch. */
    som_wait_for_read();
#endif
    load_close(file);
    alloc_free_to_heap(__OSCurrHeap, buffers[1], "som.c", 0x277);
    alloc_free_to_heap(__OSCurrHeap, buffers[0], "som.c", 0x278);
}

/* LZSS decoder: 4 KB ring buffer, 12-bit offsets, 4-bit lengths (threshold 2). */
SomResult som_decode_lzss_stream(SomSource *source, const LoadHandle *handle) {
    u32 size;
    void *buffers[2];
    u32 header[2];
    LoadHandle file;
    u8 window[0x1000 + 0x12 - 1];
    int offset;
    int r;
    u32 pos;
    u8 *out;
    u32 flags;
    u8 *dst;
    u32 end;
    SomCallback callback;
    int len;
    int k;
    long i;
    u8 c;

    dst = source->dst;
    callback = source->callback;
    som_read_index = 0;
    som_file_offset = 0;
    som_read_buffer_index = 0;
    if (handle != 0) {
        mem_util_copy(&file, handle, sizeof(file));
    } else if (load_open((const char *)source, &file) == 0) {
        return 0;
    }
#ifndef __MWERKS__
    som_read_done = SOM_READ_READY;
    if (load_get_size(&file) < 8) {
        load_close(&file);
        return 0;
    }
#endif

    buffers[0] = alloc_from_heap(__OSCurrHeap, som_async_buffer_size, "som.c", 0x243);
    buffers[1] = alloc_from_heap(__OSCurrHeap, som_async_buffer_size, "som.c", 0x244);
#ifndef __MWERKS__
    if (buffers[0] == NULL || buffers[1] == NULL) {
        if (buffers[0] != NULL) {
            alloc_free_to_heap(__OSCurrHeap, buffers[0], "som.c", 0x278);
        }
        if (buffers[1] != NULL) {
            alloc_free_to_heap(__OSCurrHeap, buffers[1], "som.c", 0x277);
        }
        load_close(&file);
        return 0;
    }
#endif

#ifdef __MWERKS__
    header[0] = som_read_byte_async(&file, buffers) << 24;
    header[0] |= som_read_byte_async(&file, buffers) << 16;
    header[0] |= som_read_byte_async(&file, buffers) << 8;
    header[0] |= som_read_byte_async(&file, buffers);
    header[1] = som_read_byte_async(&file, buffers) << 24;
    header[1] |= som_read_byte_async(&file, buffers) << 16;
    header[1] |= som_read_byte_async(&file, buffers) << 8;
    header[1] |= som_read_byte_async(&file, buffers);
#else
    for (i = 0; i < 8; i++) {
        ((u8 *)header)[i] = som_read_byte_async(&file, buffers);
    }
#endif

    end = PPC_LWBRX(header, 0) + 8;
    size = PPC_LWBRX(header, 4);
    if (end == 0 || size == 0) {
#ifndef __MWERKS__
        som_close_stream(&file, buffers);
#endif
        return 0;
    }

    out = dst;
    pos = 8;
    for (i = 0; i < 0xfee; i++) {
        window[i] = 0;
    }
    r = 0xfee;
    flags = 0;
    for (;;) {
#ifndef __MWERKS__
        if (som_read_done == SOM_READ_FAILED) {
            break;
        }
#endif
        flags >>= 1;
        if ((flags & 0x100) == 0) {
            if (pos >= end) {
                break;
            }
            flags = som_read_byte_async(&file, buffers) | 0xff00;
            pos++;
        }
        if (flags & 1) {
            if (pos >= end) {
                break;
            }
            c = som_read_byte_async(&file, buffers);
            *out++ = c;
            pos++;
            window[r] = c;
            r++;
            r &= 0xfff;
        } else {
            if (pos >= end) {
                break;
            }
            offset = som_read_byte_async(&file, buffers);
            if (pos + 1 >= end) {
                break;
            }
            len = som_read_byte_async(&file, buffers);
            pos += 2;
            offset |= (len & 0xf0) << 4;
            len = (len & 0xf) + 2;
            for (k = 0; k <= len; k++) {
                c = window[(offset + k) & 0xfff];
                *out++ = c;
                window[r] = c;
                r++;
                r &= 0xfff;
            }
        }
    }

    som_close_stream(&file, buffers);
#ifndef __MWERKS__
    if (som_read_done == SOM_READ_FAILED) {
        return 0;
    }
#endif
    if (callback != 0) {
        callback(size);
    }
    return SOM_RESULT(size);
}

u8 som_read_byte_sync(LoadHandle *file, u8 *buffer) {
    s32 size;
    u8 result;
    if (som_read_index == 0) {
        size = som_sync_buffer_size;
        if (som_file_offset + som_sync_buffer_size > load_get_size(file)) {
            size = OSRoundUp32B(load_get_size(file) - som_file_offset);
        }
        if (size > 0) {
            load_read(file, buffer, size, som_file_offset);
        }
        som_file_offset += som_sync_buffer_size;
    }
    result = buffer[som_read_index];
    som_read_index++;
    if (som_read_index >= som_sync_buffer_size) {
        som_read_index = 0;
    }
    return result;
}

extern uintptr_t load_read_async(LoadHandle *handle, void *addr, s32 length, u32 offset, void (*callback)(uintptr_t));
extern void som_read_callback(uintptr_t request);

static inline void som_start_read(LoadHandle *file, void **buffers, int n) {
    uintptr_t queued;
    DCInvalidateRange(buffers[som_read_buffer_index], som_async_buffer_size);
    som_read_done = SOM_READ_PENDING;
    queued = load_read_async(file, buffers[som_read_buffer_index], n, som_file_offset, som_read_callback);
#ifndef __MWERKS__
    /* A refused request has no callback. A successful one may already have completed. */
    if (!queued) {
        som_read_done = SOM_READ_FAILED;
    }
#endif
}

static inline void som_queue_next_read(int n, LoadHandle *file, void **buffers) {
    if (n > 0) {
        som_start_read(file, buffers, n);
    }
    som_file_offset += som_async_buffer_size;
    som_read_buffer_index = 1 - som_read_buffer_index;
}

u8 som_read_byte_async(LoadHandle *file, void **buffers) {
    int n;

    if (som_file_offset == 0) {
        n = som_async_buffer_size;
        som_read_buffer_index = 0;
        if (som_file_offset + som_async_buffer_size > load_get_size(file)) {
            n = OSRoundUp32B(load_get_size(file) - som_file_offset);
        }
        som_queue_next_read(n, file, buffers);
    }

    if (som_read_index == 0) {
#ifndef __MWERKS__
        /* From TheMrIron2/fzgx-ps3: yield during long LZ decompression so the ADX music decoder runs. */
        extern void OSYieldThread(void);
        OSYieldThread();
#endif
        n = som_async_buffer_size;
        if (som_file_offset + som_async_buffer_size > load_get_size(file)) {
            n = OSRoundUp32B(load_get_size(file) - som_file_offset);
        }
        som_wait_for_read();
#ifndef __MWERKS__
        if (som_read_done == SOM_READ_FAILED) {
            return 0;
        }
#endif
        som_queue_next_read(n, file, buffers);
    }

    {
        u8 *buf = buffers[som_read_buffer_index];
        u8 ret = buf[som_read_index];
        som_read_index += 1;
        if (som_read_index >= som_async_buffer_size) som_read_index = 0;
        return ret;
    }
}

void som_read_callback(uintptr_t request) {
    (void)request;
    som_read_done = SOM_READ_READY;
}

/* MWCC emits .bss objects defined after code in reverse definition order. */
u8 som_lz_header[0x20] __attribute__((aligned(32)));
