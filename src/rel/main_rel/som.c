#include "types.h"
#include "rel/main_rel/load_api.h"
#include "rel/main_rel/som_api.h"
#include "dolphin/vi.h"
#include "dolphin/os/OSCache.h"
#include "dol/mem_util.h"
#include "msl/string.h"
#include "rel/main_rel/heap.h"
#include "ppc_intrinsics.h"
#include "rel/main_rel/globals.h"

volatile u32 lbl_1_data_5180 = 0x10000;  /* fzgx-allow: S2 retail keeps the load order */
volatile u32 lbl_1_data_5184 = 0x8000;  /* fzgx-allow: S2 retail keeps the load order */
char lbl_1_data_5188[] = "som.c";



typedef void (*SomCallback)(u32);

/* The decoder's argument block and thread (OSThread and a 0x2000-byte stack). The stream state is separate objects,
 * defined here to give retail's .bss addressing. */
u8 lbl_1_bss_1800[0x10] __attribute__((aligned(32)));
u8 lbl_1_bss_1810[8984] __attribute__((aligned(16)));

/* A file request of the stream decoder: a file name, where to decode to, and a callback that gets the size. */
typedef struct SomSource {
    char name[0x80];
    u8 *dst;
    SomCallback callback;
} SomSource;

// REVIEW NOTE: inferred. The request object is volatile because retail keeps the three stores of som_decode_image_async in source
// order, name[0] first (it becomes the stbu). MWCC's scheduler keeps that order only if the byte store has to stay
// ahead of another instruction, and only two things make that so: the stores are volatile, or they go past the end
// of the declared object (an object declared smaller than 0x80 bytes also matches, measured). With a plain object
// the store of dst comes first (5 rows). The other state of this file next to the object (cursor, offset, buffer
// toggle, ready flag) is volatile in retail too. A pointer to volatile inside som_decode_image_async gives the same bytes; they
// cannot tell which of the two the original had. som_decode_lzss_stream reads through a plain pointer (a volatile one is 2 rows
// off).
volatile SomSource lbl_1_bss_3B30; /* fzgx-allow: S2 see the REVIEW NOTE above */

extern u8 som_read_byte_async(void *file, void **buffers);
/* The stream reader's byte index. volatile: retail stores and reloads it with no call in between. */
volatile u32 lbl_1_bss_3B28; /* fzgx-allow: S2 retail reloads it after its own store */
/* The stream reader's file position. */
volatile u32 lbl_1_bss_3B2C; /* fzgx-allow: S2 retail keeps the load order */
/* The stream reader's buffer toggle. volatile: retail stores and reloads it with no call in between. */
volatile u8 lbl_1_bss_3BB8; /* fzgx-allow: S2 retail reloads it after its own store */
/* The streaming reader's DMA-ready flag: cleared before each read, set by the completion callback som_dma_callback and
 * polled in som_read_byte_async's wait loop (plain: 64 rows in som_read_byte_async). */
volatile s32 lbl_1_bss_3BBC; /* fzgx-allow: S2 set by the DMA completion callback */
extern void fn_8000659C(void);
extern u32 OSIsThreadTerminated(u8 *);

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
SomResult som_decode_lzss_stream(SomSource *source, const void *image);
u8 som_read_byte_sync(void *arg0, u8 *arg1);

// Decodes a stream from memory: fills in the decoder's arguments and returns the decoded size.
u32 som_decode_mem(void *src, void *dst) {
#ifdef __MWERKS__
    SomLzssArgs *args = (SomLzssArgs *)lbl_1_bss_1800;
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
static void som_probe_1810(void) { lbl_1_bss_1810[0] = 0; }

SomResult som_decode_lzss_mem(SomLzssArgs *args) {
    u8 c;
    s32 k;
    u32 size;
    s32 r;
    void (*callback)(u32 size);
    u8 *p;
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
    p = src + 8;
    dst = out;
    for (i = 0; i < 4096 - 18; i++) {
        text_buf[i] = 0;
    }
    r = 4096 - 18;
    flags = 0;
    for (;;) {
        if (((flags >>= 1) & 0x100) == 0) {
            if (p - src >= end) {
                break;
            }
            flags = *p++ | 0xFF00;
        }
        if (flags & 1) {
            if (p - src >= end) {
                break;
            }
            c = *p++;
            *dst++ = c;
            text_buf[r++] = c;
            r &= 4096 - 1;
        } else {
            if (p - src >= end) {
                break;
            }
            i = p[0];
            if (p + 1 - src >= end) {
                break;
            }
            j = p[1];
            p += 2;
            i |= (j & 0xF0) << 4;
            j = (j & 0x0F) + 2;
            for (k = 0; k <= j; k++) {
                c = text_buf[(i + k) & (4096 - 1)];
                *dst++ = c;
                text_buf[r++] = c;
                r &= 4096 - 1;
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
u32 som_decode_file_sync(char *path, u8 *out, u8 *ctx) {
    u8 file[0x5c];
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

    lbl_1_bss_3B28 = 0;
    lbl_1_bss_3B2C = 0;
    if (fn_1_45730(path, &file) == 0) {
        return 0;
    }
    /* Packing the first byte high preserves file order only on big-endian hosts. */
#ifdef __MWERKS__
    hdr[0] = som_read_byte_sync(&file, ctx) << 24;
    hdr[0] |= som_read_byte_sync(&file, ctx) << 16;
    hdr[0] |= som_read_byte_sync(&file, ctx) << 8;
    hdr[0] |= som_read_byte_sync(&file, ctx);
    hdr[1] = som_read_byte_sync(&file, ctx) << 24;
    hdr[1] |= som_read_byte_sync(&file, ctx) << 16;
    hdr[1] |= som_read_byte_sync(&file, ctx) << 8;
    hdr[1] |= som_read_byte_sync(&file, ctx);
#else
    for (i = 0; i < 8; i++) {
        ((u8 *)hdr)[i] = som_read_byte_sync(&file, ctx);
    }
#endif
    end = PPC_LWBRX(hdr, 0) + 8;
    size = PPC_LWBRX(hdr, 4);
    if (end == 0 || size == 0) {
#ifndef __MWERKS__
        fn_1_45850(&file);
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
            flags = som_read_byte_sync(&file, ctx) | 0xFF00;
            pos++;
        }
        if (flags & 1) {
            if (pos >= end) {
                break;
            }
            c = som_read_byte_sync(&file, ctx);
            *dst++ = c;
            pos++;
            window[r++] = c;
            r &= 0xFFF;
        } else {
            if (pos >= end) {
                break;
            }
            offset = som_read_byte_sync(&file, ctx);
            if (pos + 1 >= end) {
                break;
            }
            c = som_read_byte_sync(&file, ctx);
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
    fn_1_45850(&file);
    return size;
}

u32 som_decode_file_async(const char *path, void *dst) {
    strcpy((char *)&lbl_1_bss_3B30, path);
    lbl_1_bss_3B30.dst = dst;
    lbl_1_bss_3B30.callback = 0;
    return SOM_SIZE(som_decode_lzss_stream((SomSource *)&lbl_1_bss_3B30, NULL));
}

u32 som_decode_image_async(const void *image, void *dst) {
    lbl_1_bss_3B30.name[0] = 0;
    lbl_1_bss_3B30.dst = dst;
    lbl_1_bss_3B30.callback = 0;
    return SOM_SIZE(som_decode_lzss_stream((SomSource *)&lbl_1_bss_3B30, image));
}

u32 som_is_thread_running(void) {
    fn_8000659C();
    return OSIsThreadTerminated(lbl_1_bss_1810) == 0;
}

enum { SOM_READ_FAILED = -1, SOM_READ_PENDING = 0, SOM_READ_READY = 1 };

extern void pad_update_connections(void);
extern void reset_exec(void);

static inline void som_wait_for_read(void) {
    while (lbl_1_bss_3BBC == SOM_READ_PENDING) {
        fn_8000659C();
        pad_update_connections();
        reset_exec();
        VIWaitForRetrace();
    }
}

static inline void som_close_stream(void *file, void **buffers) {
#ifndef __MWERKS__
    /* A resident file close does not drain the next buffer's prefetch. */
    som_wait_for_read();
#endif
    fn_1_45850(file);
    fn_1_46B4(__OSCurrHeap, buffers[1], lbl_1_data_5188, 0x277);
    fn_1_46B4(__OSCurrHeap, buffers[0], lbl_1_data_5188, 0x278);
}

/* LZSS decoder: 4 KB ring buffer, 12-bit offsets, 4-bit lengths (threshold 2). */
SomResult som_decode_lzss_stream(SomSource *source, const void *image) {
    u32 size;
    void *buffers[2];
    u32 header[2];
    u8 file[0x5c];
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
    lbl_1_bss_3B28 = 0;
    lbl_1_bss_3B2C = 0;
    lbl_1_bss_3BB8 = 0;
    if (image != 0) {
        fn_80008BA8(file, image, 0x5c);
    } else if (fn_1_45730(source, file) == 0) {
        return 0;
    }
#ifndef __MWERKS__
    lbl_1_bss_3BBC = SOM_READ_READY;
    if (fn_1_45B2C(file) < 8) {
        fn_1_45850(file);
        return 0;
    }
#endif

    buffers[0] = fn_1_45D0(__OSCurrHeap, lbl_1_data_5184, lbl_1_data_5188, 0x243);
    buffers[1] = fn_1_45D0(__OSCurrHeap, lbl_1_data_5184, lbl_1_data_5188, 0x244);
#ifndef __MWERKS__
    if (buffers[0] == NULL || buffers[1] == NULL) {
        if (buffers[0] != NULL) {
            fn_1_46B4(__OSCurrHeap, buffers[0], lbl_1_data_5188, 0x278);
        }
        if (buffers[1] != NULL) {
            fn_1_46B4(__OSCurrHeap, buffers[1], lbl_1_data_5188, 0x277);
        }
        fn_1_45850(file);
        return 0;
    }
#endif

#ifdef __MWERKS__
    header[0] = som_read_byte_async(file, buffers) << 24;
    header[0] |= som_read_byte_async(file, buffers) << 16;
    header[0] |= som_read_byte_async(file, buffers) << 8;
    header[0] |= som_read_byte_async(file, buffers);
    header[1] = som_read_byte_async(file, buffers) << 24;
    header[1] |= som_read_byte_async(file, buffers) << 16;
    header[1] |= som_read_byte_async(file, buffers) << 8;
    header[1] |= som_read_byte_async(file, buffers);
#else
    for (i = 0; i < 8; i++) {
        ((u8 *)header)[i] = som_read_byte_async(file, buffers);
    }
#endif

    end = PPC_LWBRX(header, 0) + 8;
    size = PPC_LWBRX(header, 4);
    if (end == 0 || size == 0) {
#ifndef __MWERKS__
        som_close_stream(file, buffers);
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
        if (lbl_1_bss_3BBC == SOM_READ_FAILED) {
            break;
        }
#endif
        flags >>= 1;
        if ((flags & 0x100) == 0) {
            if (pos >= end) {
                break;
            }
            flags = som_read_byte_async(file, buffers) | 0xff00;
            pos++;
        }
        if (flags & 1) {
            if (pos >= end) {
                break;
            }
            c = som_read_byte_async(file, buffers);
            *out++ = c;
            pos++;
            window[r] = c;
            r++;
            r &= 0xfff;
        } else {
            if (pos >= end) {
                break;
            }
            offset = som_read_byte_async(file, buffers);
            if (pos + 1 >= end) {
                break;
            }
            len = som_read_byte_async(file, buffers);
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

    som_close_stream(file, buffers);
#ifndef __MWERKS__
    if (lbl_1_bss_3BBC == SOM_READ_FAILED) {
        return 0;
    }
#endif
    if (callback != 0) {
        callback(size);
    }
    return SOM_RESULT(size);
}




u8 som_read_byte_sync(void *arg0, u8 *arg1) {
    s32 size;
    u8 result;
    if (lbl_1_bss_3B28 == 0) {
        size = lbl_1_data_5180;
        if (lbl_1_bss_3B2C + lbl_1_data_5180 > fn_1_45B2C(arg0)) {
            size = (fn_1_45B2C(arg0) - lbl_1_bss_3B2C + 0x1F) & ~0x1F;
        }
        if (size > 0) {
            fn_1_458A0(arg0, arg1, size, lbl_1_bss_3B2C);
        }
        lbl_1_bss_3B2C += lbl_1_data_5180;
    }
    result = arg1[lbl_1_bss_3B28];
    lbl_1_bss_3B28++;
    if (lbl_1_bss_3B28 >= lbl_1_data_5180) {
        lbl_1_bss_3B28 = 0;
    }
    return result;
}

extern uintptr_t fn_1_45964(void *a, void *buf, s32 n, u32 off, void (*cb)(u32));
extern void som_dma_callback(u32 request);

static inline void som_start_read(void *file, void **buffers, int n) {
    uintptr_t queued;
    DCInvalidateRange(buffers[lbl_1_bss_3BB8], lbl_1_data_5184);
    lbl_1_bss_3BBC = SOM_READ_PENDING;
    queued = fn_1_45964(file, buffers[lbl_1_bss_3BB8], n, lbl_1_bss_3B2C, som_dma_callback);
#ifndef __MWERKS__
    /* A refused request has no callback. A successful one may already have completed. */
    if (!queued) {
        lbl_1_bss_3BBC = SOM_READ_FAILED;
    }
#endif
}

u8 som_read_byte_async(void *a, void **b) {
    int n;

    if (lbl_1_bss_3B2C == 0) {
        n = lbl_1_data_5184;
        lbl_1_bss_3BB8 = 0;
        if (lbl_1_bss_3B2C + lbl_1_data_5184 > fn_1_45B2C(a)) {
            n = ((fn_1_45B2C(a) - lbl_1_bss_3B2C) + 0x1f) & ~0x1f;
        }
        if (n > 0) {
            som_start_read(a, b, n);
        }
        lbl_1_bss_3B2C += lbl_1_data_5184;
        lbl_1_bss_3BB8 = 1 - lbl_1_bss_3BB8;
    }

    if (lbl_1_bss_3B28 == 0) {
        n = lbl_1_data_5184;
        if (lbl_1_bss_3B2C + lbl_1_data_5184 > fn_1_45B2C(a)) {
            n = ((fn_1_45B2C(a) - lbl_1_bss_3B2C) + 0x1f) & ~0x1f;
        }
        som_wait_for_read();
#ifndef __MWERKS__
        if (lbl_1_bss_3BBC == SOM_READ_FAILED) {
            return 0;
        }
#endif
        if (n > 0) {
            som_start_read(a, b, n);
        }
        lbl_1_bss_3B2C += lbl_1_data_5184;
        lbl_1_bss_3BB8 = 1 - lbl_1_bss_3BB8;
    }

    {
        u8 *buf = (u8 *)b[lbl_1_bss_3BB8];
        u8 ret = buf[lbl_1_bss_3B28];
        lbl_1_bss_3B28 = lbl_1_bss_3B28 + 1;
        if (lbl_1_bss_3B28 >= lbl_1_data_5184) lbl_1_bss_3B28 = 0;
        return ret;
    }
}

void som_dma_callback(u32 request) {
    (void)request;
    lbl_1_bss_3BBC = SOM_READ_READY;
}

/* MWCC emits .bss objects defined after code in reverse definition order. */
u8 lbl_1_bss_3BC0[0x20] __attribute__((aligned(32)));
