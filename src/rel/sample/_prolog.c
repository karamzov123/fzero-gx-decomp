/* Start-up loader: decrypts and unpacks the main module. */
#include "dol/av.h"
#include "dolphin/dvd.h"
extern BOOL DVDOpen(const char *fileName, DVDFileInfo *fileInfo);
#include "types.h"
#include "byte_order.h"
#include "dolphin/os/OSArena.h"
#include "dolphin/os/OSTime.h"
#include "msl/string.h"
#include "ppc_intrinsics.h"
#include "version.h"

/* PRAGMA EVIDENCE: the key string lives in .rodata, so the file builds its literals read-only */
#pragma readonly_strings on

extern int prolog_calc_constant(int, int, int, int);
struct PrologModule { u8 pad[0x20]; u32 bss_size; u8 pad24[0x10]; u32 entry; u8 pad38[0x10]; u32 fix_size; };
struct PrologName { u8 pad0[0x8]; u16 name_half; u8 pad0A[0xA]; u32 name_word; };
extern u32 sample_lz_decode(void *,void *);
extern u32 OSLinkFixed(struct PrologModule *,void *);
u32 _prolog(void) {
    const char *magic;
    s32 load_offset;
    u32 key_state;
    DVDFileInfo file;
    u8 name_buffer[121];
    u32 block_size;
    int negated_key;
    u8 *name;
    u32 key;
    u32 half;
    u32 size;
    u32 *data;
    u32 i;
    void *bss;
    u32 moduleSize;
    void *lab_t0;
#if VERSION == VERSION_JPN
    magic = "BAKA";
#else
    magic = "FUCK";
#endif
    block_size = prolog_calc_constant((0x20000 - 13115), 9561, 324, (0x310000 + 4425));
    load_offset = block_size * (((OSGetTick()) & (block_size - 1)) + 1);
    negated_key = prolog_calc_constant(VERSION_SELECT(0x2CA0000 - 7570, 0x2CA0000 - 7570, 0x920000 + 6476),
        VERSION_SELECT(0xCDDA, 0xCDDA, 0x10000 + 23899), VERSION_SELECT(24859, 24859, 6172),
        VERSION_SELECT(0x680000 + 17194, 0x680000 + 17194, 0x270000 - 18963));
    key_state = -negated_key;
    name = (u8 *)(((uintptr_t)&name_buffer[3] & ~0x3));
    lab_t0 = name;
    memset(lab_t0, 98, 40);
    PPC_STWBRX(BE32(*(u32 *)magic) ^ VERSION_SELECT(11566, 11566, 9508), name, 0);
    key = key_state - VERSION_SELECT(0x461CB145, 0x461CB145, 0x75417F34);
    name[2] += VERSION_SELECT(0x10, 0x10, 0x24);
    name[3] += VERSION_SELECT(0x27, 0x27, 0x2B);
    PPC_STWBRX(key, name, 4);
    name[16] = name[15] = key >> 8;
    name[11] = name[6];
    name[12] = name[7];
    half = PPC_LHBRX(name, 10) + 0x203;
    ((struct PrologName *)name)->name_half = half;
    name[14] = half;
    name[13] = half >> 8;
    name[10] -= 0x33;
    name[17] -= 0x34;
    name[20] += 12;
    ((struct PrologName *)name)->name_word ^= 0x62A782;
    name[19] ^= 11;
    DVDOpen((char *)name, &file);
    lab_t0 = name;
    memset(lab_t0, 0, 50);
    size = (file.length + block_size - 1) & ~(block_size - 1);
    data = OSAllocFromArenaHi(size, block_size);
    disc_read_sync(&file, data, size, 0);
    DVDClose(&file);
    for (i = 0; i < size / 4; i++) {
        key_state = key_state * VERSION_SELECT(0x180A9B36BB94LL, 0x180A9B36BB94LL, 0x0CE0B5FB6483LL) +
            VERSION_SELECT(0xCD8F3, 0xCD8F3, 0x4F107);
        data[i] ^= key_state;
    }
    {
        struct PrologModule *module;
        module = (struct PrologModule *)(load_offset + (uintptr_t)OSGetArenaLo());
        sample_lz_decode(data, module);
        bss = (void *)((((((uintptr_t)module) + 31) + module->fix_size)) & ~31);
        moduleSize = (u32)((uintptr_t)bss + module->bss_size - (uintptr_t)module);
        OSSetArenaLo(module);
        module = OSAllocFromArenaLo(moduleSize, 32);
        OSLinkFixed(module, bss);
        return module->entry;
    }
}

// Key-schedule helper used by the line__.bin loader stub: a + (c * b - d).
int prolog_calc_constant(int a, int b, int c, int d) {
    return a + (c * b - d);
}

typedef struct SampleLzArgs {
    u8 *src;
    u8 *dst;
    void (*callback)(u32 size);
} SampleLzArgs;

u32 *sample_lz_decode_impl(SampleLzArgs *args);

u32 sample_lz_decode(void *src, void *dst) {
    SampleLzArgs args;
    args.src = src;
    args.dst = dst;
    args.callback = 0;
    return *sample_lz_decode_impl(&args);
}

#define N 4096
#define F 18
#define THRESHOLD 2

u32 *sample_lz_decode_impl(SampleLzArgs *args) {
    u8 byte;
    s32 k;
#ifndef __MWERKS__
    static /* the original returns the address of this local; the caller reads it before the stack is used again */
#endif
    u32 size;
    s32 ring_pos;
    void (*callback)(u32 size);
    u8 *in;
    u8 *dst;
    u8 *out;
    s32 j;
    u8 text_buf[N + F - 1];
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
        return NULL;
    }
    in = src + 8;
    dst = out;
    for (i = 0; i < N - F; i++) {
        text_buf[i] = 0;
    }
    ring_pos = N - F;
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
            ring_pos &= N - 1;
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
            j = (j & 0x0F) + THRESHOLD;
            for (k = 0; k <= j; k++) {
                byte = text_buf[(i + k) & (N - 1)];
                *dst++ = byte;
                text_buf[ring_pos++] = byte;
                ring_pos &= N - 1;
            }
        }
    }
    if (callback != NULL) {
        callback(size);
    }
    return &size;
}
