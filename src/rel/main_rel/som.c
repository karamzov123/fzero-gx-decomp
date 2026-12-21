#include "types.h"
#include "rel/main_rel/load_api.h"
#include "dolphin/vi.h"
#include "dolphin/os/OSCache.h"
#include "dol/mem_util.h"
#include "msl/string.h"
#include "rel/main_rel/heap.h"
#include "ppc_intrinsics.h"
#include "rel/main_rel/globals.h"

volatile u32 lbl_1_data_5180 = 0x10000;  /* fzgx-allow: S2 retail reloads it at every use, with no call or store between the loads */
volatile u32 lbl_1_data_5184 = 0x8000;  /* fzgx-allow: S2 retail reloads it at every use, with no call or store between the loads */
char lbl_1_data_5188[] = "som.c";

extern u32 lbl_1_bss_3BBC;


typedef void (*SomCallback)(u32);

/* A file request of the stream decoder: a file name, where to decode to, and a callback that gets the size. */
typedef struct SomSource {
    char name[0x80];
    u8 *dst;
    SomCallback callback;
    u8 pad_88[0x4];
} SomSource;

// REVIEW NOTE: inferred. The request object is volatile because retail keeps the three stores of som_decode_image_async in source
// order, name[0] first (it becomes the stbu). MWCC's scheduler keeps that order only if the byte store has to stay
// ahead of another instruction, and only two things make that so: the stores are volatile, or they go past the end
// of the declared object (an object declared smaller than 0x80 bytes also matches, measured). With a plain object
// the store of arg1 comes first (5 rows). The other state of this file next to the object (cursor, offset, buffer
// toggle, ready flag) is volatile in retail too. A pointer to volatile inside som_decode_image_async gives the same bytes; they
// cannot tell which of the two the original had. som_decode_lzss_stream reads through a plain pointer (a volatile one is 2 rows
// off).
extern volatile SomSource lbl_1_bss_3B30; /* fzgx-allow: S2 see the REVIEW NOTE above */

extern u8 som_read_byte_async(void *file, void *buffers);
extern u8 lbl_1_bss_1800[];
/* The stream reader's byte index and file position (som_read_byte_sync) are volatile like the rest of this file's streaming
 * state: retail reloads the index after each access, with no store in between. */
extern volatile u32 lbl_1_bss_3B28; /* fzgx-allow: S2 retail reloads it at every access */
extern volatile u32 lbl_1_bss_3B2C; /* fzgx-allow: S2 retail reloads it at every access */
extern u8 lbl_1_bss_1810[8984];
extern void fn_8000659C(void);
extern u32 OSIsThreadTerminated(u8 *);

u32 *som_decode_lzss_mem(u32 *raw_args);
u32 *som_decode_lzss_stream(SomSource *source, void *image);
u8 som_read_byte_sync(void *arg0, u8 *arg1);

// Decodes a stream from memory: fills in the decoder's arguments and returns the decoded size.
u32 som_decode_mem(u32 arg0, u32 arg1) {
    u32 *state = (u32 *)lbl_1_bss_1800;

    state[0] = arg0;
    state[1] = arg1;
    state[2] = 0;
    return som_decode_lzss_mem(state)[0];
}

typedef struct SomLzssArgs {
    u8 *src;
    u8 *dst;
    void (*callback)(u32 size);
} SomLzssArgs;

u32 *som_decode_lzss_mem(u32 *raw_args) {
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
    SomLzssArgs *args = (SomLzssArgs *)raw_args;

    src = args->src;
    callback = args->callback;
    out = args->dst;
    end = PPC_LWBRX(src, 0) + 8;
    size = PPC_LWBRX(src, 4);
    if (end == 0 || size == 0) {
        return NULL;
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
    /* Retail returns this stack-slot address; som_decode_mem immediately reads it.
     * Preserve the original lifetime bug rather than inventing static storage. */
    return &size;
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

u32 som_decode_file_async(void *arg0, u32 arg1) {
    strcpy((char *)&lbl_1_bss_3B30, (const char *)arg0);
    lbl_1_bss_3B30.dst = (u8 *)arg1;
    lbl_1_bss_3B30.callback = 0;
    return *som_decode_lzss_stream((SomSource *)&lbl_1_bss_3B30, 0);
}

u32 som_decode_image_async(u32 arg0, u32 arg1, u32 arg2) {
    u32 *t0;
    lbl_1_bss_3B30.name[0] = 0;
    lbl_1_bss_3B30.dst = (u8 *)arg1;
    lbl_1_bss_3B30.callback = 0;
    t0 = som_decode_lzss_stream((SomSource *)&lbl_1_bss_3B30, (void *)arg0);
    return *t0;
}

u32 som_is_thread_running(void) {
    fn_8000659C();
    return OSIsThreadTerminated(lbl_1_bss_1810) == 0;
}

/* LZSS decoder: 4 KB ring buffer, 12-bit offsets, 4-bit lengths (threshold 2). */
u32 *som_decode_lzss_stream(SomSource *source, void *image) {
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

    typedef struct {
        u8 pad_00[0x2328];
        u32 unk_2328;
        u32 unk_232C;
        u8 pad_2330[0x88];
        u8 unk_23B8;
    } SomState;
    SomState *som_state = (SomState *)lbl_1_bss_1800;

    dst = source->dst;
    callback = source->callback;
    som_state->unk_2328 = 0;
    som_state->unk_232C = 0;
    som_state->unk_23B8 = 0;
    if (image != 0) {
        fn_80008BA8(file, image, 0x5c);
    } else if (fn_1_45730(source, file) == 0) {
        return 0;
    }

    buffers[0] = fn_1_45D0(__OSCurrHeap, lbl_1_data_5184, lbl_1_data_5188, 0x243);
    buffers[1] = fn_1_45D0(__OSCurrHeap, lbl_1_data_5184, lbl_1_data_5188, 0x244);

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

    fn_1_45850(file);
    fn_1_46B4(__OSCurrHeap, buffers[1], lbl_1_data_5188, 0x277);
    fn_1_46B4(__OSCurrHeap, buffers[0], lbl_1_data_5188, 0x278);
    if (callback != 0) {
        callback(size);
    }
    return &size;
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

extern void fn_1_45964(void *a, void *buf, int n, u32 off, void *cb);
extern void som_dma_callback(void);
extern void fn_8000659C(void);
extern void pad_update_connections(void);
extern void reset_exec(void);
typedef struct {
    u8 _0[0x2328];
    volatile u32 w2328;   // 0x2328  read cursor (active buffer)
    u32 w232c;   // 0x232c  write offset
    u8 _pad1[0x23b8 - 0x232c - 4];
    volatile u8 b23b8;    // 0x23b8  buffer toggle
    u8 _pad2[3];
    volatile s32 w23bc;   // 0x23bc  DMA-ready flag
} SomRing;


u8 som_read_byte_async(void *a, void *b_ptr) {
    u32 *b = (u32 *)b_ptr;
    SomRing *s = (SomRing *)lbl_1_bss_1800;
    int n;

    if (s->w232c == 0) {
        n = lbl_1_data_5184;
        s->b23b8 = 0;
        if (s->w232c + lbl_1_data_5184 > fn_1_45B2C(a)) {
            n = ((fn_1_45B2C(a) - s->w232c) + 0x1f) & ~0x1f;
        }
        if (n > 0) {
            DCInvalidateRange((void *)b[s->b23b8], lbl_1_data_5184);
            s->w23bc = 0;
            fn_1_45964(a, (void *)b[s->b23b8], n, s->w232c, som_dma_callback);
        }
        s->w232c += lbl_1_data_5184;
        s->b23b8 = 1 - s->b23b8;
    }

    if (s->w2328 == 0) {
        n = lbl_1_data_5184;
        if (s->w232c + lbl_1_data_5184 > fn_1_45B2C(a)) {
            n = ((fn_1_45B2C(a) - s->w232c) + 0x1f) & ~0x1f;
        }
        while (s->w23bc == 0) {
            fn_8000659C();
            pad_update_connections();
            reset_exec();
            VIWaitForRetrace();
        }
        if (n > 0) {
            DCInvalidateRange((void *)b[s->b23b8], lbl_1_data_5184);
            s->w23bc = 0;
            fn_1_45964(a, (void *)b[s->b23b8], n, s->w232c, som_dma_callback);
        }
        s->w232c += lbl_1_data_5184;
        s->b23b8 = 1 - s->b23b8;
    }

    {
        u8 *buf = (u8 *)b[s->b23b8];
        u8 ret = buf[s->w2328];
        s->w2328 = s->w2328 + 1;
        if (s->w2328 >= lbl_1_data_5184) s->w2328 = 0;
        return ret;
    }
}

void som_dma_callback(void) {
    lbl_1_bss_3BBC = 1;
}

/* MWCC emits .bss objects defined after code in reverse definition order. */
u8 lbl_1_bss_3BC0[0x20] __attribute__((aligned(32)));
u32 lbl_1_bss_3BBC __attribute__((aligned(4)));
volatile SomSource lbl_1_bss_3B30 __attribute__((aligned(16))); /* fzgx-allow: S2 see its declaration */
volatile u32 lbl_1_bss_3B2C; /* fzgx-allow: S2 see its declaration */
volatile u32 lbl_1_bss_3B28; /* fzgx-allow: S2 see its declaration */
u8 lbl_1_bss_1810[8984] __attribute__((aligned(16)));
u8 lbl_1_bss_1800[0x10] __attribute__((aligned(32)));
