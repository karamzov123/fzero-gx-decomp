/* Records the graphics command stream of the host build and checks it; tools/consolidate/hostgx.py builds this.
   The recorder stands behind GXPortWrite, the one function a port supplies (include/dolphin/gx.h). The decoder follows
   the public description of the command processor: register loads, display list calls, and draws whose vertex size
   comes from the vertex descriptor and format registers seen in the same stream. A check marked "retail:" expects a fault
   of the original (docs/PLATFORM_BOUNDARY.md lists them); who repairs the fault changes the check. */
#define _GNU_SOURCE
#include "src/dol/perf/perfdraw.c" /* first: it declares the types of the records it draws */
#undef DATA
#include "hostrun.c" /* with no area chosen: expect, near, rnd, uniform, run */
#include <setjmp.h>
#include <sys/mman.h>

#include "dol/av_material.h"
#include "dol/gx_state_cache.h"
#include "dol/gxutil.h"
#include "dolphin/GXVert.h"
#include "dolphin/gx/GXPriv.h"
#include "font.h"
#include "game/font_info.h"
#include "game/scene_work.h"
#include "mathutil_data.h"
#include "rel/main_rel/bitmap_resource.h"
static void same(u32 got, u32 want, const char *what) { expect(got == want, "%s: got %08X, want %08X", what, got, want); }
static u32 bits(f32 f) { u32 u; memcpy(&u, &f, 4); return u; }

/* ---- Console memory. The commands hold 32-bit addresses, so everything they point at lives where the low half of the
   host address is a console address. The registers of the command, pixel and processor interfaces are plain memory. */
#define WINDOW 0x200000000000ull
#define MEMORY (WINDOW + 0x80000000u)
#define MEMORY_SIZE 0x1800000u
#define REGISTERS 0xCC000000u
#define PI_REGISTER(n) (((volatile u32 *)(uintptr_t)(REGISTERS + 0x3000))[n])
#define MAIN_FIFO_SIZE 0x400000u
static u32 memory_used;
static void *console_alloc(u32 size) {
    void *p = (void *)(uintptr_t)(MEMORY + memory_used);
    memory_used += (size + 31) & ~31u;
    if (memory_used > MEMORY_SIZE) abort();
    return p;
}
static void map_memory(void) {
    int flags = MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED | MAP_NORESERVE;
    if (mmap((void *)MEMORY, MEMORY_SIZE, PROT_READ | PROT_WRITE, flags, -1, 0) == MAP_FAILED ||
        mmap((void *)(uintptr_t)REGISTERS, 0x10000, PROT_READ | PROT_WRITE, flags, -1, 0) == MAP_FAILED ||
        mmap((void *)((REGISTERS >> 3) + 0x7fff8000ull), 0x2000, PROT_READ | PROT_WRITE, flags, -1, 0) == MAP_FAILED) {
        perror("mmap");
        exit(2);
    }
}

/* ---- Recorder: a 32-byte gather buffer, written line by line to the processor interface's write pointer, so that
   GXBeginDisplayList and GXEndDisplayList redirect it as they do the console's. */
static u8 gather[32], *stream;
static u32 gathered, streamed;

void GXPortWrite(u32 value, u32 size) {
    while (size--) {
        gather[gathered++] = value >> (8 * size);
        if (gathered == 32) {
            u32 line = PI_REGISTER(5) & 0x03FFFFE0, next = line + 32;
            if (MEMORY + PI_REGISTER(3) == (uintptr_t)stream) { /* the main FIFO: read linearly, drain() starts it again */
                if (streamed + 64 > MAIN_FIFO_SIZE) { printf("    recorder full\n"); abort(); }
                memcpy(stream + streamed, gather, 32);
                streamed += 32;
                next = line;
            } else {
                memcpy((void *)(uintptr_t)(MEMORY + line), gather, 32);
                if (line == (PI_REGISTER(4) & ~31u)) next = PI_REGISTER(3) | 1 << 26; /* the list is full: the wrap bit */
            }
            PI_REGISTER(5) = next;
            gathered = 0;
        }
    }
}
void PPCMtwpar(u32 pipe) { gathered = 0; }
u32 PPCMfwpar(void) { return 0; }

/* ---- Decoder */
typedef struct Draw {
    u32 prim, format, count, size, inList; /* size: bytes per vertex */
    u32 vcd[2], vat[3], bp[256], xf[0x58]; /* the registers at the draw; xf from 0x1000 on */
    const u8 *data;
} Draw;
static u32 cp[256], xf[0x1058], bp[256];
static u8 cpSeen[256], xfSeen[0x1058], bpSeen[256];
static Draw draws[8192];
static u32 drawCount, listCount;
static jmp_buf malformed;
static char fault[200];
static void bad(const char *format, ...) {
    va_list args;
    va_start(args, format);
    vsnprintf(fault, sizeof(fault), format, args);
    va_end(args);
    longjmp(malformed, 1);
}
typedef struct Reader { const u8 *p, *end; } Reader;
static u32 take(Reader *r, u32 size, const char *what) {
    u32 v = 0;
    if (r->end - r->p < (long)size) bad("the stream ends inside %s", what);
    while (size--) v = v << 8 | *r->p++;
    return v;
}
#define FIELD(v, shift, width) ((v) >> (shift) & ((1u << (width)) - 1))

enum { POS = 9, NRM = 10, CLR0 = 11, CLR1 = 12, TEX0 = 13 };
/* Descriptor (0 none, 1 direct, 2 and 3 index) and format of one attribute. */
static u32 kind_of(const Draw *d, int a) {
    if (a < POS) return FIELD(d->vcd[0], a, 1);
    return a < TEX0 ? FIELD(d->vcd[0], 9 + 2 * (a - POS), 2) : FIELD(d->vcd[1], 2 * (a - TEX0), 2);
}
static void format_of(const Draw *d, int a, u32 *count, u32 *type, u32 *frac) {
    static const struct { u8 word, at; } tex[8] = {{0, 21}, {1, 0}, {1, 9}, {1, 18}, {1, 27}, {2, 5}, {2, 14}, {2, 23}};
    u32 v;
    *frac = 0;
    if (a == POS) { *count = FIELD(d->vat[0], 0, 1); *type = FIELD(d->vat[0], 1, 3); *frac = FIELD(d->vat[0], 4, 5); }
    else if (a == NRM) { *count = FIELD(d->vat[0], 9, 1); *type = FIELD(d->vat[0], 10, 3); *frac = *type == 1 ? 6 : 14; }
    else if (a < TEX0) { *count = FIELD(d->vat[0], a == CLR0 ? 13 : 17, 1); *type = FIELD(d->vat[0], a == CLR0 ? 14 : 18, 3); }
    else {
        v = d->vat[tex[a - TEX0].word] >> tex[a - TEX0].at;
        *count = v & 1;
        *type = FIELD(v, 1, 3);
        *frac = a == TEX0 + 4 ? FIELD(d->vat[2], 0, 5) : FIELD(v, 4, 5);
    }
}
static u32 attribute_size(const Draw *d, int a) {
    static const u8 component[5] = {1, 1, 2, 2, 4}, color[6] = {2, 3, 4, 2, 3, 4};
    u32 count, type, frac, kind = kind_of(d, a);
    if (kind == 0) return 0;
    if (a < POS) return 1;
    format_of(d, a, &count, &type, &frac);
    if (kind > 1) return (kind - 1) * (a == NRM && count && d->vat[0] >> 31 ? 3 : 1);
    if (a == CLR0 || a == CLR1) return type < 6 ? color[type] : (bad("colour type %u", type), 0);
    if (type > 4 || (a == NRM && (type == 0 || type == 2))) bad("component type %u of attribute %d", type, a);
    return component[type] * (a == NRM ? (count ? 9 : 3) : a == POS ? 2 + count : 1 + count);
}
static u32 attribute_offset(const Draw *d, int a) {
    u32 offset = 0;
    int i;
    for (i = 0; i < a; i++) offset += attribute_size(d, i);
    return offset;
}
/* Component c of a direct attribute of vertex v: positions, normals and texture coordinates scaled, colours as bytes. */
static double component(const Draw *d, u32 v, int a, u32 c) {
    u32 count, type, frac, raw = 0, size, i;
    const u8 *p = d->data + v * d->size + attribute_offset(d, a);
    if (a < POS || kind_of(d, a) > 1) return p[0];
    format_of(d, a, &count, &type, &frac);
    if (a == CLR0 || a == CLR1) return p[c];
    size = type < 2 ? 1 : type < 4 ? 2 : 4;
    for (i = 0; i < size; i++) raw = raw << 8 | p[c * size + i];
    if (type == 4) { f32 f; memcpy(&f, &raw, 4); return f; }
    return ldexp(type == 1 ? (s8)raw : type == 3 ? (s16)raw : (int)raw, -(int)frac);
}
static int known_bp(u32 r) {
    return r <= 0x04 || (r >= 0x06 && r <= 0x4B) || (r >= 0x4D && r <= 0x56) || r == 0x58 || r == 0x59 ||
           (r >= 0x60 && r <= 0x69) || r >= 0x80;
}
static int known_xf(u32 a) {
    return a < 0x100 || (a >= 0x400 && a < 0x460) || (a >= 0x500 && a < 0x600) || (a >= 0x600 && a < 0x680) ||
           (a >= 0x1000 && a <= 0x1006) || (a >= 0x1008 && a <= 0x1012) || (a >= 0x1018 && a <= 0x1026) || a == 0x103F ||
           (a >= 0x1040 && a <= 0x1047) || (a >= 0x1050 && a <= 0x1057);
}
/* The units downstream are told what the vertex holds and how many colours and texture coordinates are made: the
   transform unit and the rasteriser must agree with each other and with the descriptor. */
static void check_draw_state(const Draw *d) {
    u32 colors = (kind_of(d, CLR0) != 0) + (kind_of(d, CLR1) != 0), textures = 0, normals, spec = xf[0x1008], gens = xf[0x103F], stage, i;
    u32 count, type, frac;
    for (i = 0; i < 8; i++) textures += kind_of(d, TEX0 + i) != 0;
    format_of(d, NRM, &count, &type, &frac);
    normals = kind_of(d, NRM) ? 1 + count : 0;
    if (spec != (colors | normals << 2 | textures << 4)) bad("INVTXSPEC %X for %u colours, normals %u, %u textures", spec, colors, normals, textures);
    if (gens != FIELD(bp[0], 0, 4)) bad("%u texture coordinates in XF, %u in BP", gens, FIELD(bp[0], 0, 4));
    if (xf[0x1009] != FIELD(bp[0], 4, 3)) bad("%u colour channels in XF, %u in BP", xf[0x1009], FIELD(bp[0], 4, 3));
    if (cp[0x30] != xf[0x1018] || cp[0x40] != xf[0x1019]) bad("matrix index A/B differ between CP and XF");
    for (i = 0; i < gens; i++) {
        u32 row = FIELD(xf[0x1040 + i], 7, 5), make = FIELD(xf[0x1040 + i], 4, 3);
        if (make == 0 && row >= 5 && row - 5 >= textures) bad("texture coordinate %u is made from input %u of %u", i, row - 5, textures);
        if (make == 0 && row == 1 && !normals) bad("texture coordinate %u is made from a normal the vertex lacks", i);
    }
    for (stage = 0; stage <= FIELD(bp[0], 10, 4); stage++) {
        u32 order = bp[0x28 + stage / 2] >> (stage & 1 ? 12 : 0), map = FIELD(order, 0, 3), coord = FIELD(order, 3, 3), image;
        if (!FIELD(order, 6, 1)) continue;
        if (coord >= gens) bad("stage %u reads texture coordinate %u of %u", stage, coord, gens);
        image = map < 4 ? 0x88 + map : 0xA8 + map - 4;
        if (!bpSeen[image]) bad("stage %u reads texture map %u, which was never loaded", stage, map);
        if (FIELD(bp[0x30 + 2 * coord], 0, 16) != FIELD(bp[image], 0, 10) || FIELD(bp[0x31 + 2 * coord], 0, 16) != FIELD(bp[image], 10, 10))
            bad("coordinate %u is scaled to %ux%u, its texture %u is %ux%u", coord, FIELD(bp[0x30 + 2 * coord], 0, 16) + 1,
                FIELD(bp[0x31 + 2 * coord], 0, 16) + 1, map, FIELD(bp[image], 0, 10) + 1, FIELD(bp[image], 10, 10) + 1);
    }
}
static int check_state = 1, any_alignment;
static void decode(const u8 *data, u32 length, int inList) {
    Reader r = {data, data + length};
    while (r.p < r.end) {
        u32 op = *r.p++, reg, value, i;
        if (op == 0 || op == 0x48) continue;
        if (op == 0x08) {
            reg = take(&r, 1, "a CP load");
            value = take(&r, 4, "a CP load");
            if (reg != 0x10 && reg != 0x20 && reg != 0x30 && reg != 0x40 && reg != 0x50 && reg != 0x60 && (reg < 0x70 || (reg < 0xA0 && (reg & 15) > 7) || reg > 0xBF))
                bad("CP register %02X", reg);
            cp[reg] = value;
            cpSeen[reg] = 1;
        } else if (op == 0x10) {
            u32 head = take(&r, 4, "an XF header"), count = (head >> 16) + 1, first = head & 0xFFFF;
            if (count > 16) bad("XF load of %u words", count);
            for (i = 0; i < count; i++) {
                if (first + i >= 0x1058 || !known_xf(first + i)) bad("XF address %04X", first + i);
                xf[first + i] = take(&r, 4, "XF data");
                xfSeen[first + i] = 1;
            }
        } else if (op == 0x20 || op == 0x28 || op == 0x30 || op == 0x38) {
            take(&r, 4, "an indexed XF load");
        } else if (op == 0x40) {
            u32 address = take(&r, 4, "a list call"), size = take(&r, 4, "a list call");
            if (inList) bad("a display list calls another");
            if (((any_alignment ? 0 : address) | size) & 31) bad("display list at %08X, size %X: not in whole lines", address, size);
            if (address - 0x80000000u >= memory_used || size > memory_used) bad("display list address %08X", address);
            listCount++;
            decode((u8 *)(uintptr_t)(WINDOW + address), size, 1);
        } else if (op == 0x61) {
            u32 mask = bpSeen[0xFE] ? bp[0xFE] & 0xFFFFFF : 0xFFFFFF;
            value = take(&r, 4, "a BP load");
            reg = value >> 24;
            if (!known_bp(reg)) bad("BP register %02X", reg);
            bp[reg] = reg == 0xFE ? value & 0xFFFFFF : (bp[reg] & ~mask) | (value & mask);
            bpSeen[reg] = 1;
            if (reg != 0xFE) bp[0xFE] = 0xFFFFFF; /* the mask holds for one write */
        } else if (op >= 0x80 && op < 0xC0) {
            static const u8 least[8] = {4, 0, 3, 3, 3, 2, 2, 1}, multiple[8] = {4, 0, 3, 1, 1, 2, 1, 1};
            Draw *d = &draws[drawCount];
            u32 prim = FIELD(op, 3, 3);
            d->prim = op & 0xF8;
            d->format = op & 7;
            d->count = take(&r, 2, "a draw");
            d->inList = inList;
            if (d->count == 0) continue; /* the library's flush primitive */
            if (multiple[prim] == 0) bad("primitive %02X", op);
            if (d->count < least[prim] || d->count % multiple[prim]) bad("%u vertices for primitive %02X", d->count, op & 0xF8);
            if (!cpSeen[0x50] || !cpSeen[0x60] || !cpSeen[0x70 + d->format]) bad("draw before its vertex registers");
            d->vcd[0] = cp[0x50];
            d->vcd[1] = cp[0x60];
            for (i = 0; i < 3; i++) d->vat[i] = cp[0x70 + 0x10 * i + d->format];
            if (kind_of(d, POS) == 0) bad("draw without positions");
            d->size = attribute_offset(d, TEX0 + 8);
            if (d->count * d->size > r.end - r.p) bad("%u vertices of %u bytes, %ld bytes left", d->count, d->size, (long)(r.end - r.p));
            d->data = r.p;
            r.p += d->count * d->size;
            memcpy(d->bp, bp, sizeof(bp));
            memcpy(d->xf, xf + 0x1000, sizeof(d->xf));
            if (check_state) check_draw_state(d);
            if (++drawCount == 8192) bad("too many draws");
        } else bad("opcode %02X at offset %lX of %X", op, (long)(r.p - 1 - data), length);
    }
}
/* Decodes what was written since the last call; the stream must end where a command does. */
static u32 drain(void) {
    u32 length = streamed + gathered;
    memcpy(stream + streamed, gather, gathered);
    streamed = gathered = 0;
    drawCount = listCount = 0;
    if (setjmp(malformed)) expect(0, "malformed stream: %s (after %u draws)", fault, drawCount);
    else { decode(stream, length, 0); checks++; }
    return length;
}

/* ---- Stand-ins for what the drawing code calls outside graphics */
MathutilData *av_system_mathutil_data;
u32 __OSBusClock = 162000000, __OSCoreClock = 486000000;
static u8 os_lock;
int OSDisableInterrupts(void) { return os_lock; }
int OSRestoreInterrupts(int level) { return level; }
void *OSGetCurrentThread(void) { return 0; }
void OSRegisterVersion(const char *version) {}
void OSRegisterResetFunction(void *info) {}
void OSInitThreadQueue(void *queue) {}
void OSReport(const char *format, ...) {}
void OSPanic(const char *file, int line, const char *format, ...) { printf("    OSPanic %s:%d %s\n", file, line, format); abort(); }
void *__OSSetInterruptHandler(short interrupt, void *handler) { return 0; }
u32 __OSUnmaskInterrupts(u32 mask) { return 0; }
void PPCSync(void) {}
u32 PPCMfhid2(void) { return 0; }
void PPCMthid2(u32 value) {}
u32 VIGetTvFormat(void) { return 0; }
void DCFlushRange(void *p, u32 size) { volatile u8 last = ((u8 *)p)[size - 1]; }
void *OSAllocFromArenaLo(u32 size, u32 align) { return calloc(1, size); }
void av_load_reset_mem_funcs(void) {}
void av_load_reset_file_funcs(void) {}
void *av_load_alloc(u32 size) { return malloc(size); }
void *av_copy_memset_lc(void *p, u32 value, u32 size) { return memset(p, value, size); }
void PSMTXIdentity(void *m) { int i; for (i = 0; i < 12; i++) ((f32 *)m)[i] = i % 5 == 0; }
void mem_util_copy(void *to, const void *from, u32 size) { memcpy(to, from, size); }
void mem_util_set(void *p, int value, u32 size) { memset(p, value, size); }
u32 perf_current_frame, perf_num_events;
PerfFrame *perf_frames;
PerfEvent *perf_events;
static s32 screen_mode;
s32 screen_get_mode(void) { return screen_mode; }
u16 screen_get_fb_width(void) { return 640; }
u16 screen_get_xfb_height(void) { return 448; }
f32 get_aspect_ratio(void) { return 4.0f / 3.0f; }
void save_perspective(void) {}
void restore_perspective(void) {}
static SceneWork scene;
SceneWork *game_scene_work = &scene;
BitmapResource bitmap_records[188];
static u32 image_format;
s32 bitmap_cache_load(u32 image) { return 1; }
u32 bitmap_get_image_format(u32 image) { return image_format; }
u16 bitmap_get_image_width(u32 image) { return bitmap_records[(image >> 8) & 0xFFFF].images->info[image & 0xFF].width; }
u16 bitmap_get_image_height(u32 image) { return bitmap_records[(image >> 8) & 0xFFFF].images->info[image & 0xFF].height; }

/* Library functions the headers above do not declare; those without parameter lists take integers and colours only. */
void GXSetScissor(), GXSetScissorBoxOffset(), GXLoadNrmMtxImm(), GXSetCurrentMtx(), GXSetChanAmbColor(), GXInitLightColor(), GXLoadLightObjImm(),
    GXSetTevColor(), GXSetTevKColor(), GXSetTevColorIn(), GXSetTevColorOp(), GXSetTevAlphaIn(), GXSetTevAlphaOp(), GXSetTevKColorSel(),
    GXSetTevKAlphaSel(), GXSetAlphaCompare(), GXSetCopyClear(), GXSetPointSize(), GXSetTexCopySrc(), GXSetTexCopyDst(), GXCopyTex(),
    GXInitTexObj(), GXLoadTexObj(), GXSetClipMode(), GXSetCullMode(), GXSetArray(), GXSetTexCoordGen2(),
    GXResetWriteGatherPipe();
void GXInitTexObjLOD(void *object, u32 minFilter, u32 magFilter, f32 minLod, f32 maxLod, f32 bias, u8 clamp, u8 edge, u32 aniso),
    GXInitLightPos(void *light, f32 x, f32 y, f32 z), GXInitLightDir(void *light, f32 x, f32 y, f32 z),
    GXSetFog(GXFogType type, f32 start, f32 end, f32 nearz, f32 farz, GXColor color);
u32 GXGetTexBufferSize();
void *GXInit(void *base, u32 size);
void gxutil_init(void), av_material_init(void), av_disp_init(void), av_frame_set_default_vtx_fmt(void), av_frame_set_default_z_alpha(void),
    __GXSetDirtyState(void), GXBeginDisplayList(void *list, u32 size);
u32 GXEndDisplayList(void);
void GXCallDisplayList(void *list, u32 size);
static void init_library(void) {
    static f32 stack[64][12];
    map_memory();
    stream = console_alloc(MAIN_FIFO_SIZE);
    av_system_mathutil_data = mathutilData;
    mathutilData->mtx_stack_base = (uintptr_t)stack;
    mathutilData->mtx_stack_ptr = (uintptr_t)stack + sizeof(stack);
    mathutilData->const_one = 1;
    mathutilData->const_half = 0.5f;
    GXInit(stream, MAIN_FIFO_SIZE);
}
/* The graphics part of the game's start-up (avsystem.c), in its order. */
static void init(void) {
    init_library();
    gx_cache = malloc(sizeof(GXStateCache));
    gx_cache_init();
    gxutil_init();
    av_material_init();
    av_disp_init();
    av_frame_set_default_vtx_fmt();
    av_frame_set_default_z_alpha();
    drain();
}

/* ---- Groups */
static void put32(u8 *p, u32 v) { p[0] = v >> 24; p[1] = v >> 16; p[2] = v >> 8; p[3] = v; }
static void one_stage(void) {
    GXSetNumTexGens(0);
    GXSetNumChans(1);
    GXSetTevOrder(0, 0xFF, 0xFF, 4);
    GXSetTevOp(0, 4);
    GXSetNumTevStages(1);
}
/* The decoder must refuse broken streams, or an "ok" below means nothing. */
static int refuses(const u8 *data, u32 length) {
    if (setjmp(malformed)) return 1;
    decode(data, length, 0);
    return 0;
}
static void decoder(void) {
    static const struct { const char *what; u8 refused, length, bytes[40]; } streams[] = {
        {"three plain vertices", 0, 39, {0x90, 0, 3}},
        {"unknown opcode", 1, 1, {0x55}},
        {"cut BP load", 1, 4, {0x61, 0x40, 0, 0}},
        {"unknown BP register", 1, 5, {0x61, 0x5A, 0, 0, 0}},
        {"unknown CP register", 1, 6, {0x08, 0x78, 0, 0, 0, 0}},
        {"XF hole", 1, 9, {0x10, 0, 0, 0x01, 0x00, 0, 0, 0, 0}},
        {"XF load longer than its data", 1, 9, {0x10, 0, 1, 0x10, 0x20, 0, 0, 0, 0}},
        {"XF load of 17 words", 1, 5, {0x10, 0, 16, 0, 0}},
        {"triangles, 4 vertices", 1, 3, {0x90, 0, 4}},
        {"draw cut short", 1, 15, {0x90, 0, 3, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12}},
        {"one byte too many", 1, 40, {0x90, 0, 3, [39] = 0xFF}},
        {"unaligned list", 1, 9, {0x40, 0x80, 0, 0, 4, 0, 0, 0, 32}},
        {"list outside memory", 1, 9, {0x40, 0xC0, 0, 0, 0, 0, 0, 0, 32}},
        {"primitive 88", 1, 3, {0x88, 0, 4}},
    };
    u8 call[9] = {0x40}, *list;
    int i;
    init();
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(0, GX_VA_POS, 1, 4, 0);
    one_stage();
    __GXSetDirtyState();
    drain();
    for (i = 0; i < (int)(sizeof(streams) / sizeof(streams[0])); i++) same(refuses(streams[i].bytes, streams[i].length), streams[i].refused, streams[i].what);
    list = console_alloc(32);
    list[0] = 0x40;
    put32(call + 1, (u32)(uintptr_t)list);
    put32(call + 5, 32);
    expect(refuses(call, 9), "accepted a list that calls a list");
}
static f32 xf_f32(u32 a) { f32 f; memcpy(&f, &xf[a], 4); return f; }
static f32 bp_float20(u32 v) { u32 u = FIELD(v, 19, 1) << 31 | FIELD(v, 11, 8) << 23 | FIELD(v, 0, 11) << 12; f32 f; memcpy(&f, &u, 4); return f; }
static GXColor random_color(void) { GXColor c = {rnd(), rnd(), rnd(), rnd()}; return c; }
static u32 rgba(GXColor c) { return (u32)c.r << 24 | c.g << 16 | c.b << 8 | c.a; }
static void random_matrix(f32 *m, int n) { while (n--) *m++ = uniform(-9, 9); }

/* Fog as the pixel engine computes it from the registers, against (z - start) / (end - start). A and C have 11 bits,
   B has 24, which counts far from a small near plane: hence the tolerance. The library scales B by 8388638, not 2^23. */
static void check_fog(f32 start, f32 end, f32 nearz, f32 farz) {
    int i;
    double a = bp_float20(bp[0xEE]), b = bp[0xEF] / 2.0 / 8388638, c = bp_float20(bp[0xF1]);
    for (i = 1; i < 8; i++) {
        double z = start + (end - start) * i / 8, depth = farz / (farz - nearz) * (1 - nearz / z);
        if (z <= nearz || z >= farz) continue;
        near(a / (b - ldexp(depth, -(int)FIELD(bp[0xF0], 0, 5))) - c, (z - start) / (end - start), 0.001 + (z / (end - start)) * (0.001 + 2e-6 * z / nearz), "fog");
    }
}
static void state_transform(void) {
    int n, i;
    f32 m[4][4], p[7], v[6];
    init();
    for (n = 0; n < 300; n++) {
        u32 x = rnd() % 640, y = rnd() % 480, w = 1 + rnd() % 640, h = 1 + rnd() % 480, id = 3 * (rnd() % 10), source = rnd() % 12, matrix = 30 + 3 * (rnd() % 11);
        s32 dx = 2 * (rnd() % 300) - 300, dy = 2 * (rnd() % 300) - 300;
        f32 zn = uniform(0, 0.5f), zf = uniform(0.5f, 1);
        GXColor c[4] = {random_color(), random_color(), random_color(), random_color()};
        u32 light[16];
        random_matrix(&m[0][0], 16);
        GXSetScissor(x, y, w, h);
        GXSetScissorBoxOffset(dx, dy);
        GXSetViewport(x, y, w, h, zn, zf);
        GXLoadPosMtxImm(m, id);
        GXLoadNrmMtxImm(m, id);
        GXSetCurrentMtx(id);
        GXSetChanMatColor(4, c[0]);
        GXSetChanAmbColor(4, c[1]);
        GXSetChanMatColor(5, c[2]);
        GXSetChanAmbColor(5, c[3]);
        GXSetChanCtrl(4, 1, 0, 1, 1 << (n % 8), 2, 1);
        GXInitLightPos((void *)light, m[0][0], m[0][1], m[0][2]);
        GXInitLightDir((void *)light, m[1][0], m[1][1], m[1][2]);
        GXInitLightColor((void *)light, c[3]);
        GXLoadLightObjImm(light, 1 << (n % 8));
        GXSetProjection(m, n & 1);
        GXSetClipMode(n & 1);
        GXSetCullMode(n & 3);
        GXSetArray(GX_VA_POS + n % 12, stream, n & 255);
        GXSetTexCoordGen2(n % 8, n & 1, source, matrix, n >> 1 & 1, 64 + 3 * (n % 20));
        __GXSetDirtyState();
        drain();
        same(xf[0x1005], n & 1, "clip mode");
        same(FIELD(bp[0], 14, 2), (n & 1) << 1 | (n >> 1 & 1), "cull mode"); /* the hardware swaps front and back */
        same(cp[0xA0 + n % 12], (u32)(uintptr_t)stream & 0x3FFFFFFF, "array address");
        same(cp[0xB0 + n % 12], n & 255, "array stride");
        same(xf[0x1040 + n % 8], (~n & 1) << 1 | (source < 4) << 2 | (u32[]){0, 1, 3, 4}[source & 3] * (source < 4) << 7 | (source < 4 ? 0 : source + 1) << 7, "texture coordinate source");
        same(FIELD(cp[n % 8 < 4 ? 0x30 : 0x40], 6 * (n % 8) + (n % 8 < 4 ? 6 : -24), 6), matrix, "texture coordinate matrix");
        same(xf[0x1050 + n % 8], 3 * (n % 20) | (n >> 1 & 1) << 8, "texture coordinate post matrix");
        same(bp[0x20], (y + 342) | (x + 342) << 12, "scissor corner");
        same(bp[0x21], (y + h + 341) | (x + w + 341) << 12, "scissor far corner");
        same(bp[0x59], FIELD((dx + 342) >> 1, 0, 10) | FIELD((dy + 342) >> 1, 0, 10) << 10, "scissor offset");
        for (i = 0; i < 6; i++) v[i] = xf_f32(0x101A + i);
        near(v[0], w / 2.0, 1e-6, "viewport x scale");
        near(v[1], h / -2.0, 1e-6, "viewport y scale");
        near(v[2], (zf - zn) * 16777215.0, 1e-5, "viewport z scale");
        near(v[3], 342 + x + w / 2.0, 1e-6, "viewport x");
        near(v[4], 342 + y + h / 2.0, 1e-6, "viewport y");
        near(v[5], zf * 16777215.0, 1e-6, "viewport z");
        for (i = 0; i < 12; i++) same(xf[id * 4 + i], bits(m[i / 4][i % 4]), "position matrix");
        for (i = 0; i < 9; i++) same(xf[0x400 + id * 3 + i], bits(m[i / 3][i % 3]), "normal matrix");
        same(FIELD(cp[0x30], 0, 6), id, "current matrix");
        same(xf[0x1018], cp[0x30], "current matrix in XF");
        for (i = 0; i < 4; i++) same(xf[(u32[]){0x100C, 0x100A, 0x100D, 0x100B}[i]], rgba(c[i]), "channel colour");
        same(xf[0x100E], 1 | 1 << 1 | (n % 8 < 4 ? 4u << (n % 8) : 0) | 2 << 7 | 1 << 9 | 1 << 10 | (n % 8 > 3 ? 1u << (n % 8 + 7) : 0), "channel control");
        same(xf[0x1010], xf[0x100E], "alpha channel control");
        same(xf[0x603 + 16 * (n % 8)], rgba(c[3]), "light colour");
        for (i = 0; i < 3; i++) same(xf[0x60A + 16 * (n % 8) + i], bits(m[0][i]), "light position");
        for (i = 0; i < 3; i++) near(xf_f32(0x60D + 16 * (n % 8) + i), -m[1][i], 0, "light direction");
        same(xf[0x1026], n & 1, "projection kind");
        p[0] = m[0][0]; p[1] = m[0][n & 1 ? 3 : 2]; p[2] = m[1][1]; p[3] = m[1][n & 1 ? 3 : 2]; p[4] = m[2][2]; p[5] = m[2][3];
        for (i = 0; i < 6; i++) same(xf[0x1020 + i], bits(p[i]), "projection");
        id = 30 + 3 * (rnd() % 10);
        GXLoadTexMtxImm(m, id, n & 1);
        GXLoadTexMtxImm(m, 64 + 3 * (n % 20), 0);
        drain();
        for (i = 0; i < (n & 1 ? 8 : 12); i++) same(xf[id * 4 + i], bits(m[i / 4][i % 4]), "texture matrix");
        for (i = 0; i < 12; i++) same(xf[0x500 + 12 * (n % 20) + i], bits(m[i / 4][i % 4]), "post matrix");
    }
}
static void state_pixels(void) {
    int n, i;
    init();
    for (n = 0; n < 300; n++) {
        GXColor c = random_color(), k = random_color(), clear = random_color(), fog = random_color();
        u32 r[8], stage = rnd() % 16, z = rnd() & 0xFFFFFF, reg = 1 + rnd() % 3;
        f32 start = uniform(1, 500), end = start + uniform(10, 900), nearz = uniform(0.1f, 2), farz = uniform(2000, 90000);
        for (i = 0; i < 8; i++) r[i] = rnd() % 8;
        GXSetTevColor(reg, c);
        drain();
        same(bp[0xE0 + 2 * reg], c.r | c.a << 12, "TEV colour, red and alpha");
        same(bp[0xE1 + 2 * reg], c.b | c.g << 12, "TEV colour, blue and green");
        GXSetTevKColor(reg, k);
        GXSetTevColorIn(stage, r[0], r[1], r[2], r[3]);
        GXSetTevColorOp(stage, r[4] & 1, r[5] % 3, r[6] & 3, r[7] & 1, n & 3);
        GXSetTevAlphaIn(stage, r[4], r[5], r[6], r[7]);
        GXSetTevAlphaOp(stage, r[0] & 1, r[1] % 3, r[2] & 3, r[3] & 1, n & 3);
        GXSetTevKColorSel(stage, r[0]);
        GXSetTevKAlphaSel(stage, r[1]);
        GXSetTevOrder(stage, r[2], r[3], 4);
        GXSetAlphaCompare(r[0], c.r, r[1] & 3, r[2], c.g);
        GXSetZMode(r[3] & 1, r[4], r[5] & 1);
        GXSetBlendMode(1, r[6], r[7], 0);
        GXSetCopyClear(clear, z);
        GXSetFog(2, start, end, nearz, farz, fog);
        GXSetLineWidth(c.b, r[0] % 6);
        GXSetPointSize(c.a, r[1] % 6);
        GXSetTexCopySrc(16, 32, 64 + 4 * r[0], 48);
        GXSetTexCopyDst(64 + 4 * r[0], 48, 4, 0);
        GXCopyTex(stream, 0);
        drain();
        same(bp[0xE0 + 2 * reg], k.r | k.a << 12 | 1 << 23, "constant colour, red and alpha");
        same(bp[0xC0 + 2 * stage], r[3] | r[2] << 4 | r[1] << 8 | r[0] << 12 | (r[5] % 3) << 16 | (r[4] & 1) << 18 | (r[7] & 1) << 19 | (r[6] & 3) << 20 | (n & 3) << 22, "TEV colour stage");
        same(bp[0xC1 + 2 * stage] >> 4, r[7] | r[6] << 3 | r[5] << 6 | r[4] << 9 | (r[1] % 3) << 12 | (r[0] & 1) << 14 | (r[3] & 1) << 15 | (r[2] & 3) << 16 | (n & 3) << 18, "TEV alpha stage");
        same(FIELD(bp[0xF6 + stage / 2], stage & 1 ? 14 : 4, 10), r[0] | r[1] << 5, "constant selection");
        same(FIELD(bp[0x28 + stage / 2], stage & 1 ? 12 : 0, 10), r[3] | r[2] << 3 | 1 << 6, "TEV order");
        same(bp[0xF3], c.r | c.g << 8 | r[0] << 16 | r[2] << 19 | (r[1] & 3) << 22, "alpha compare");
        same(bp[0x40], (r[3] & 1) | r[4] << 1 | (r[5] & 1) << 4, "depth mode");
        same(bp[0x41] & 0xFFE3, 1 | r[7] << 5 | r[6] << 8, "blend mode");
        same(bp[0x4F], clear.r | clear.a << 8, "clear alpha and red");
        same(bp[0x50], clear.b | clear.g << 8, "clear green and blue");
        same(bp[0x51], z, "clear depth");
        same(bp[0xF2], fog.r << 16 | fog.g << 8 | fog.b, "fog colour");
        same(FIELD(bp[0xF1], 21, 3), 2, "fog kind");
        same(FIELD(bp[0x22], 0, 22), c.b | c.a << 8 | (r[0] % 6) << 16 | (r[1] % 6) << 19, "line and point size");
        same(bp[0x4A], (63 + 4 * r[0]) | 47 << 10, "copy size");
        check_fog(start, end, nearz, farz);
    }
}
static void state_textures(void) {
    static const u8 formats[9] = {0, 1, 2, 3, 4, 5, 6, 14, 5}, bitsPerTexel[9] = {4, 8, 8, 16, 16, 16, 32, 4, 16};
    int n;
    init();
    for (n = 0; n < 400; n++) {
        GXTexObj *object = malloc(sizeof(GXTexObj)); /* exact size: the sanitizer sees a write past it */
        u32 k = rnd() % 9, w = 8u << (rnd() % 7), h = 8u << (rnd() % 7), map = rnd() % 8, base = map < 4 ? 0x80 + map : 0xA0 + map - 4, s = rnd() % 3;
        u8 *image = console_alloc(32);
        memory_used -= 32 * (rnd() & 1);
        GXInitTexObj(object, image, w, h, formats[k], s, n % 3, 0);
        GXInitTexObjLOD(object, n % 6, n & 1, 1, 5, 0.5f, n >> 1 & 1, n >> 2 & 1, n % 3);
        GXLoadTexObj(object, map);
        drain();
        same(bp[base + 8], (w - 1) | (h - 1) << 10 | formats[k] << 20, "texture size and format");
        same(bp[base + 0x14], ((u32)(uintptr_t)image & 0x3FFFFFFF) >> 5, "texture address");
        same(bp[base], s | n % 3 << 2 | (n & 1) << 4 | (n % 6 / 2 | (n & 1) << 2) << 5 | (~n >> 2 & 1) << 8 | 16 << 9 | n % 3 << 19 | (n >> 1 & 1) << 21, "texture wrap and filter");
        same(bp[base + 4], 1 * 16 | 5 * 16 << 8, "texture levels");
        if (w * h * bitsPerTexel[k] >= 512) same(GXGetTexBufferSize(w, h, formats[k], 0, 0), w * h * bitsPerTexel[k] / 8, "image bytes");
        GXCopyTex(image, n & 1);
        drain();
        same(bp[0x4B], ((u32)(uintptr_t)image & 0x3FFFFFFF) >> 5, "copy address");
        same(FIELD(bp[0x52], 11, 1), n & 1, "copy clears");
        free(object);
    }
}

/* Random descriptors and formats: the caller writes each component by the public size table, the decoder reads it back
   by the registers the library loaded. */
static void vertex_formats(void) {
    static const u8 kinds[8] = {0x80, 0x90, 0x98, 0xA0, 0xA8, 0xB0, 0xB8, 0x80}, counts[8] = {8, 6, 5, 7, 6, 4, 3, 4}, colorBytes[6] = {2, 3, 4, 2, 3, 4};
    static u8 want[4096];
    int n, a;
    u32 i, size, total;
    init();
    for (n = 0; n < 4000; n++) {
        u32 format = rnd() % 8, shape = rnd() % 8, sizes[21] = {0}, textures = rnd() % 9;
        GXClearVtxDesc();
        for (a = 0; a < TEX0 + (int)textures; a++) {
            u32 kind = a < POS ? rnd() & 1 : a == POS ? 1 + rnd() % 3 : a < TEX0 ? rnd() % 4 : 1 + rnd() % 3, count = rnd() & 1, type, frac = rnd() % 32;
            int attribute = a == NRM && (count = rnd() & 1) ? GX_VA_NBT : a;
            GXSetVtxDesc(attribute, kind);
            if (a < POS) { sizes[a] = kind; continue; }
            type = a == NRM ? (u32[]){1, 3, 4}[rnd() % 3] : a < TEX0 && a > NRM ? rnd() % 6 : rnd() % 5;
            GXSetVtxAttrFmt(format, attribute, count, type, frac);
            sizes[a] = kind == 0 ? 0 : kind > 1 ? kind - 1 : a == CLR0 || a == CLR1 ? colorBytes[type]
                     : (u32[]){1, 1, 2, 2, 4}[type] * (a == NRM ? (count ? 9 : 3) : a == POS ? 2 + count : 1 + count);
        }
        for (a = 0, size = 0; a < 21; a++) size += sizes[a];
        GXBegin(kinds[shape], format, counts[shape]);
        total = size * counts[shape];
        for (i = 0; i < total; i++) { want[i] = rnd(); GX_WRITE_U8(want[i]); }
        check_state = 0; /* the descriptors here have no matching texture set-up */
        drain();
        check_state = 1;
        same(drawCount, 1, "draws");
        same(draws[0].size, size, "vertex size");
        same(draws[0].count, counts[shape], "vertices");
        expect(memcmp(draws[0].data, want, total) == 0, "vertex data");
        same(xf[0x1008], ((sizes[CLR0] != 0) + (sizes[CLR1] != 0)) | (sizes[NRM] ? (FIELD(draws[0].vat[0], 9, 1) ? 2 : 1) : 0) << 2 | textures << 4, "INVTXSPEC");
    }
}
static void quad(f32 x, f32 y) {
    GXBegin(0x80, 0, 4);
    GXPosition3f32(x, y, 1);
    GXPosition3f32(x + 1, y, 1);
    GXPosition3f32(x + 1, y + 1, 1);
    GXPosition3f32(x, y + 1, 1);
}
static void display_lists(void) {
    int n;
    init();
    one_stage();
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    for (n = 1; n < 60; n++) {
        u32 size = 0x2000, bytes, i;
        u8 *list = console_alloc(size);
        memset(list, 0xAA, size);
        GXBeginDisplayList(list, size);
        GXResetWriteGatherPipe();
        for (i = 0; i < (u32)n; i++) quad(i, n);
        bytes = GXEndDisplayList();
        same(bytes, (n * 51 + 32) & ~31, "list bytes"); /* the flush adds up to a line */
        drain();
        same(drawCount, 0, "draws leaked to the FIFO");
        GXCallDisplayList(list, bytes);
        drain();
        same(listCount, 1, "list calls");
        same(drawCount, n, "draws in the list");
        for (i = 0; i < drawCount; i++) expect(draws[i].inList && component(&draws[i], 2, POS, 0) == i + 1 && component(&draws[i], 2, POS, 1) == n + 1, "list vertex");
        GXBeginDisplayList(list, 32 * (n * 51 / 32));
        for (i = 0; i < (u32)n; i++) quad(i, n);
        same(GXEndDisplayList(), 0, "size of a list that did not fit");
        drain();
        memory_used -= size;
    }
}
void gxutil_set_fog(f32 start, f32 end, s32 type), gxutil_set_fog_color(GXStateColor color), gxutil_set_material_fog_enable(s32 enable),
    gxutil_set_perspective(f32 fovy, f32 aspect, f32 nearz, f32 farz), gxutil_set_mat_color0(GXStateColor color),
    gxutil_set_amb_color0(GXStateColor color);
u32 gxutil_get_vertex_size(u32 mask, s32 packed);
static void game_helpers(void) {
    int n, i;
    init();
    gxutil_set_fog(1, 2, 2);
    gxutil_set_fog_enable(0);
    gxutil_set_fog_enable(1);
    for (n = 0; n < 300; n++) {
        GXColor c = random_color(), a = random_color();
        f32 start = uniform(5, 500), end = start + uniform(10, 900), nearz = uniform(0.1f, 2), farz = uniform(2000, 90000), fovy = uniform(20, 100);
        u32 was, kind = n % 7 == 0 ? 4 : 2;
        gxutil_set_perspective(fovy, 1.5f, nearz, farz);
        gxutil_set_fog(start, end, kind);
        gxutil_set_fog_color(c);
        gxutil_set_mat_color0(c);
        gxutil_set_amb_color0(a);
        drain();
        near(xf_f32(0x1022), 1 / tan(fovy * M_PI / 360), 1e-5, "projection y");
        near(xf_f32(0x1020), 1 / tan(fovy * M_PI / 360) / 1.5, 1e-5, "projection x");
        if (kind == 2) check_fog(start, end, nearz, farz);
        same(bp[0xF2], c.r << 16 | c.g << 8 | c.b, "fog colour");
        same(xf[0x100C], rgba(c), "material colour");
        same(xf[0x100A], rgba(a), "ambient colour");
        was = bp[0xF1];
        gxutil_set_fog_enable(0);
        drain();
        same(bp[0xF1], was & 0x1FFFFF, "fog off");
        gxutil_set_fog_enable(1);
        drain();
        same(bp[0xF1], was, "fog on again"); /* the game's copy of the register against the library's */
        gxutil_set_material_fog_enable(0);
        gxutil_set_material_fog_enable(1);
        drain();
        same(bp[0xF1], was, "material fog on again");
    }
    gxutil_set_fog_enable(0);
    gxutil_set_fog(10, 20, 2);
    gxutil_set_fog_enable(0);
    drain();
    same(FIELD(bp[0xF1], 21, 3), 2, "retail: fog set while off stays on");
    gxutil_set_fog_enable(1);
    gxutil_set_material_fog_enable(0);
    gxutil_set_fog(10, 30, 2);
    gxutil_set_material_fog_enable(0);
    drain();
    same(FIELD(bp[0xF1], 21, 3), 2, "retail: fog set while off for a material stays on");
    check_state = 0;
    for (n = 0; n < 1000; n++) {
        u32 packed = n & 1, textures = rnd() % 5, mask = (rnd() & 0x1FFF) | 0x200 | ((0x2000 << textures) - 0x2000), size;
        size = gxutil_get_vertex_size(mask, packed) + (packed && textures == 4 ? 4 : 0); /* retail: counts 4 of the last one's 8 bytes */
        gxutil_set_vtx_desc_direct(mask);
        GXBegin(0xB8, packed, 1);
        for (i = 0; i < (int)size; i++) GX_WRITE_U8(1);
        drain();
        same(drawCount == 1 ? draws[0].size : 0, size, "vertex size");
    }
}

/* ---- Models. The display lists are written here byte by byte, as the console's tools stored them. */
void av_disp_draw_model(AvModel *model), av_disp_draw_model_opaque(AvModel *model), av_disp_draw_model_translucent(AvModel *model);
u8 *av_disp_init_model(AvModel *model, void *list, u8 *objects, char *name);
f32 (**av_disp_alloc_mtx_buffers(u32 count, s32 useArena))[3][4];
f32 (*av_disp_reset_model_mtxs(AvModel *model, void *table))[3][4];
void *av_disp_set_draw_callback(void *callback);
void av_material_set_mul_color(f32 r, f32 g, f32 b, f32 a), av_material_set_add_color(f32 r, f32 g, f32 b, f32 a), av_disp_set_alpha(f32 alpha),
    mathutil_mtxA_from_mtx(void *m);

typedef struct SkinHeader { u32 vertexCount, sourceOffset, vertexOffset, listOffset, unused[3], flags; } SkinHeader;
typedef struct SkinSource { f32 position[3], normal[3]; u16 matrix; f32 weight; } SkinSource;
static u8 *out;
static f32 view[3][4];
static u8 image[32] __attribute__((aligned(32)));

/* The lists follow the materials, whose host size is no multiple of 32: only the size of a list is in whole lines. */
static AvModel *new_model(u32 flags, int opaque, int translucent, int textures, int matrices) {
    AvModel *model = console_alloc(0x40000);
    AvTexture *layer = (AvTexture *)(model + 1);
    int i;
    any_alignment = 1;
    memset(model, 0, 0x40000);
    model->flags = flags;
    model->opaqueCount = opaque;
    model->translucentCount = translucent;
    model->textureCount = textures;
    model->matrixCount = matrices;
    memset(model->matrices, 0xFF, 8);
    for (i = 0; i < textures; i++) { layer[i].flags = 0x200000; layer[i].index = i; }
    out = (u8 *)(layer + textures) + matrices * 48;
    out += -(uintptr_t)out & 31;
    model->materialOffset = out - (u8 *)model;
    random_matrix(&view[0][0], 12);
    mathutil_mtxA_from_mtx(view);
    return model;
}
static AvMaterial *new_material(u32 flags, u32 attributes, int textures) {
    AvMaterial *m = (AvMaterial *)out;
    int i;
    out += sizeof(*m);
    m->flags = flags;
    m->material = random_color();
    m->ambient = random_color();
    m->specular = random_color();
    m->alpha = rnd();
    m->vertexAttributes = attributes;
    m->textureCount = textures;
    for (i = 0; i < 3; i++) m->textures[i] = i;
    memset(m->matrices, 0xFF, 8);
    return m;
}
/* A triangle strip whose first position component is `tag`, plus the vertex number. */
static void emit_strip(AvMaterial *m, int list, f32 tag, int vertices) {
    u8 *start = out;
    int v, i;
    *out++ = 0x98;
    *out++ = 0;
    *out++ = vertices;
    for (v = 0; v < vertices; v++) {
        if (m->vertexAttributes & 1) *out++ = 3 * (1 + (v & 1));
        for (i = 0; i < 6; i++, out += 4) put32(out, bits(i ? i + v : tag + v));
        if (m->vertexAttributes & 0x800) { put32(out, 0x11223300 + v); out += 4; }
        for (i = 0; i < 3; i++) if (m->vertexAttributes & (0x2000 << i)) { put32(out, bits(v)); put32(out + 4, bits(i)); out += 8; }
    }
    while ((out - start) & 31) *out++ = 0;
    m->lists |= 1 << list;
    m->listSize[list] = out - start;
}
/* The layers are marked as supplied from outside (0x200000), so the loader is not needed: the game allocates the
   objects and the caller fills them. */
static void finish_model(AvModel *model) {
    AvTexture *layer = (AvTexture *)(model + 1);
    int i;
    av_disp_init_model(model, 0, 0, "model");
    for (i = 0; i < model->textureCount; i++) {
        layer[i].object = (u8 *)model->textureObjects + 32 * i;
        GXInitTexObj(layer[i].object, image, 8u << i, 16u << i, 6, 1, 1, 0);
    }
}
static void check_tag(int draw, f32 tag, int vertices, u32 attributes) {
    Draw *d = &draws[draw];
    int v, i;
    if (draw >= (int)drawCount) { expect(0, "draw %d of %u is missing", draw, drawCount); return; }
    same(d->count, vertices, "strip vertices");
    same(d->prim, 0x98, "strip");
    for (v = 0; v < vertices; v++) {
        near(component(d, v, POS, 0), tag + v, 1e-6, "vertex x");
        for (i = 0; i < 3; i++) if (attributes & (0x2000 << i)) near(component(d, v, TEX0 + i, 0) + 100 * component(d, v, TEX0 + i, 1), v + 100 * i, 1e-6, "vertex texture coordinate");
        if (attributes & 0x800) for (i = 0; i < 4; i++) near(component(d, v, CLR0, i), (0x11223300 + v) >> (24 - 8 * i) & 255, 0, "vertex colour");
    }
}
static void models(void) {
    int n, i, lists;
    init();
    for (n = 0; n < 200; n++) {
        int textures = n % 4, opaque = 1 + n % 3, translucent = n % 2, drawn = 0;
        u32 attributes = 0x600 | (n & 4 ? 0x800 : 0) | ((0x2000 << textures) - 0x2000);
        AvModel *model = new_model(0, opaque, translucent, textures, 0);
        for (i = 0; i < opaque + translucent; i++) {
            AvMaterial *m = new_material(n & 8 ? 1 : 0, attributes, textures);
            emit_strip(m, 0, 100 * i, 3 + n % 9);
            if (n & 16) emit_strip(m, 1, 100 * i + 50, 4);
        }
        lists = n & 16 ? 2 : 1;
        finish_model(model);
        gxutil_load_pos_nrm_mtxA();
        drain();
        av_disp_draw_model(model);
        drain();
        same(drawCount, lists * (opaque + translucent), "draws");
        for (i = 0; i < opaque + translucent; i++) {
            check_tag(lists * i, 100 * i, 3 + n % 9, attributes);
            if (lists == 2) check_tag(lists * i + 1, 100 * i + 50, 4, attributes);
            same(FIELD(draws[lists * i].bp[0], 14, 2), 2, "culling of the front list"); /* the hardware's codes are swapped */
            if (lists == 2) same(FIELD(draws[lists * i + 1].bp[0], 14, 2), 1, "culling of the back list");
        }
        for (i = 0; i < 12; i++) same(xf[i], bits(view[i / 4][i % 4]), "model matrix");
        for (i = 0; i < textures; i++) same(bp[0x88 + 1 + i], ((8u << i) - 1) | ((16u << i) - 1) << 10 | 6 << 20, "layer texture");
        av_disp_draw_model_opaque(model);
        drain();
        same(drawCount, lists * opaque, "opaque draws");
        av_disp_draw_model_translucent(model);
        drain();
        same(drawCount, lists * translucent, "translucent draws");
        if (translucent) check_tag(0, 100 * opaque, 3 + n % 9, attributes);
        memory_used -= 0x40000;
    }
}
static void model_palette(void) {
    int n, i, j, k;
    init();
    av_disp_alloc_mtx_buffers(8, 0);
    for (n = 0; n < 100; n++) {
        AvModel *model = new_model(4, 1, 0, 1, 3);
        f32 (*palette)[3][4];
        AvMaterial *m = new_material(0, 0x2601, 1);
        emit_strip(m, 0, 7, 6);
        model->matrices[0] = 2;
        m->matrices[1] = n % 3;
        finish_model(model);
        palette = av_disp_reset_model_mtxs(model, 0);
        random_matrix(&palette[0][0][0], 36);
        av_disp_draw_model(model);
        drain();
        same(drawCount, 1, "draws");
        check_tag(0, 7, 6, 0x2601);
        for (k = 0; k < 2; k++)
            for (i = 0; i < 3; i++)
                for (j = 0; j < 4; j++) {
                    f32 (*b)[4] = palette[k ? n % 3 : 2];
                    double want = view[i][0] * b[0][j] + view[i][1] * b[1][j] + view[i][2] * b[2][j] + (j == 3 ? view[i][3] : 0);
                    near(xf_f32(12 * (k + 1) + 4 * i + j), want, 1e-4, "palette matrix");
                }
        same(FIELD(cp[0x30], 0, 6), 0, "matrix after the model");
        memory_used -= 0x40000;
    }
}
static f32 (*skin_palette)[3][4];
/* Two skinned materials, each one strip over its own vertices; `packed` selects the 16-bit form (vertex format 1). */
static AvModel *skinned_model(int packed, int opaque, int translucent, u32 attributes) {
    AvModel *model = new_model(packed ? 0x11 : 8, opaque, translucent, 3, 2);
    SkinHeader *skin = (SkinHeader *)out;
    SkinSource *source;
    u8 *vertices;
    int i, v, materials = opaque + translucent;
    out += sizeof(*skin);
    for (i = 0; i < materials; i++) { AvMaterial *m = new_material(0, attributes, 3); m->lists = 1; m->listSize[0] = 6 + i; }
    out += -(uintptr_t)out & 31;
    source = (SkinSource *)out;
    skin->sourceOffset = out - (u8 *)skin;
    out += 64 * sizeof(*source);
    vertices = out;
    skin->vertexOffset = out - (u8 *)skin;
    skin->vertexCount = 8 * materials;
    out += skin->vertexCount * 64;
    skin->listOffset = out - (u8 *)skin;
    for (v = 0; v < 8 * materials; v++) {
        u8 *p = vertices + 64 * v;
        p[0x34] = 2; /* influences */
        for (i = 0; i < 2; i++) *source++ = (SkinSource){{v, i, 2}, {1, v, i}, i, i ? 0.25f : 0.75f};
        for (i = packed ? 0 : 6; i < 12; i++) if (packed) ((s16 *)p)[i] = 16 * v + i; else ((f32 *)p)[i] = 16 * v + i;
        for (i = 0; i < 4; i++) p[0x30 + i] = 16 * i + v;
    }
    for (i = 0; i < materials; i++) /* a count, then byte offsets of the vertices */
        for (v = -1; v < 5 + i; v++) {
            u32 word = v < 0 ? 5 + i : 64 * (8 * i + v);
            if (packed) { *(u16 *)out = word; out += 2; } else { *(u32 *)out = word; out += 4; }
        }
    finish_model(model);
    skin_palette = av_disp_reset_model_mtxs(model, 0);
    random_matrix(&skin_palette[0][0][0], 24);
    return model;
}
static void check_skinned(int draw, int material, int packed, u32 attributes) {
    Draw *d = &draws[draw];
    u32 n, i, k;
    same(d->count, 5 + material, "strip vertices");
    for (n = 0; n < d->count; n++) {
        u32 v = 8 * material + n;
        for (i = 0; i < 3; i++) {
            f32 *a = skin_palette[0][i], *b = skin_palette[1][i];
            double position = 0.75 * (a[0] * v + a[2] * 2 + a[3]) + 0.25 * (b[0] * v + b[1] + b[2] * 2 + b[3]);
            double normal = a[0] + a[1] * v + b[0] + b[1] * v + b[2]; /* the sum is not weighted */
            near(component(d, n, POS, i), packed ? (16 * v + i) / 8192.0 : position, 1e-4, "skinned position");
            near(component(d, n, NRM, i), packed ? (16 * v + 3 + i) / 16384.0 : normal, 1e-4, "skinned normal");
            for (k = 0; k < 2; k++) near(component(d, n, TEX0 + i, k), (16 * v + 6 + 2 * i + k) / (packed ? 8192.0 : 1), 1e-6, "skinned texture coordinate");
        }
        for (i = 0; i < 4 && attributes & 0x1800; i++) near(component(d, n, attributes & 0x800 ? CLR0 : CLR1, i), 16 * i + v, 0, "vertex colour");
    }
}
/* The strips of both materials, whichever materials were asked for. */
static void draw_skinned(void (*draw)(AvModel *), AvModel *model, int packed, u32 attributes, u32 lists, const char *what) {
    draw(model);
    drain();
    same(drawCount, 2, what);
    same(listCount, lists, "lists");
    same(draws[0].format, packed, "vertex format");
    check_skinned(0, 0, packed, attributes);
    check_skinned(1, 1, packed, attributes);
}
static s32 skip_first(void **call) { static int calls; return calls++ != 0; }
static void model_skinned(void) {
    int packed, n;
    init();
    av_disp_alloc_mtx_buffers(8, 0);
    for (n = 0; n < 4; n++) {
        u32 attributes = 0xE600 | (n & 2 ? (n & 1 ? 0x1000 : 0x800) : 0);
        AvModel *model = skinned_model(packed = n & 1, 1, 1, attributes);
        draw_skinned(av_disp_draw_model, model, packed, attributes, 0, "draws");
        model->flags |= 0x20; /* record the strips as display lists while drawing */
        model->skinnedEnd = console_alloc(0x100000);
        draw_skinned(av_disp_draw_model, model, packed, attributes, 2, "recorded draws");
        same(model->flags & 0x60, 0, "recording ended");
        model->flags |= 0x40; /* draw the recorded lists again */
        draw_skinned(av_disp_draw_model, model, packed, attributes, 2, "replayed draws");
        model->flags &= ~0x40;
        draw_skinned(av_disp_draw_model_translucent, model, packed, attributes, 0, "retail: the translucent pass starts at the opaque strips");
    }
    av_disp_set_draw_callback(skip_first);
    draw_skinned(av_disp_draw_model, skinned_model(0, 2, 0, 0xE600), 0, 0xE600, 0, "retail: a skipped material's strips are drawn by the next");
}
static void check_stage(const Draw *d, int stage, u32 color, u32 alpha, const char *what) {
    same(d->bp[0xC0 + 2 * stage] & 0xFFFF, color, what);
    same(FIELD(d->bp[0xC1 + 2 * stage], 4, 12), alpha, what);
}
/* What av_material_setup leaves for each of four materials, with and without the multiply and add colours. */
static void materials(void) {
    int n, i, k;
    AvModel *model;
    init();
    for (n = 0; n < 400; n++) {
        AvMaterial *m[4];
        u32 mul = n & 1, add = n >> 1 & 1, noted = 16;
        f32 alpha = n & 4 ? 0.5f : 1;
        av_material_set_mul_color(!mul, 1, 1, 1);
        av_material_set_add_color(0, add, 0, 0);
        av_disp_set_alpha(alpha);
        model = new_model(0, 4, 0, 3, 0);
        for (i = 0; i < 4; i++) {
            u32 textures = rnd() % 4;
            m[i] = new_material(rnd() & 0x6B, 0x600 | ((0x2000 << textures) - 0x2000), textures);
            m[i]->blend = rnd() & 0x77;
            emit_strip(m[i], 0, 100 * i, 3);
        }
        finish_model(model);
        av_disp_draw_model(model);
        drain();
        same(drawCount, 4, "draws");
        for (i = 0; i < (int)drawCount; i++) {
            const Draw *d = &draws[i];
            const u32 white = 0xFFFFFF00, unlit = m[i]->flags & 1, own = m[i]->flags & 0x88 /* the game sets 0x80 without textures */, a = m[i]->alpha * alpha;
            const u32 color = (own ? rgba(m[i]->material) & white : white) | a;
            u32 stage = m[i]->textureCount;
            for (k = 0; k < (int)stage; k++) {
                check_stage(d, k, 15 | (k ? 0 : unlit ? 2 : 10) << 4 | 8 << 8 | 15 << 12, 7 | (k ? 0 : unlit ? 1 : 5) << 3 | 4 << 6 | 7 << 9, "texture stage");
                same(FIELD(d->bp[0x28 + k / 2], k & 1 ? 12 : 0, 10), (k + 1) | k << 3 | 1 << 6, "texture of the stage");
                same(FIELD(d->xf[0x40 + k], 7, 5), 5 + k, "source of the texture coordinate");
                same(FIELD(d->xf[0x18], 6 * (k + 1), 6), 60, "matrix of the texture coordinate");
            }
            if (!stage) check_stage(d, stage++, (unlit ? 2 : 10) | 0xFFF0, (unlit ? 1 : 5) | 0xFF8, "stage without a texture");
            if (mul) {
                int kept = add && noted == stage; /* retail: the add branch notes its stage as the multiply stage */
                check_stage(d, stage, kept ? 0x0FFE : 0xF0EF, kept ? 0x1FE : 0xE37, "multiply stage");
                same(FIELD(d->bp[0xF6 + stage / 2], stage & 1 ? 14 : 4, 5), kept ? 15 : 14, "multiply constant");
                same(d->bp[0xE4] << 8 | d->bp[0xE5] >> 12, (0x8FF000u << 8) | 0x8FF, "multiply colour");
                noted = stage++;
            }
            if (add) {
                check_stage(d, stage, 0x0FFE, 0x1FE, "add stage");
                same(FIELD(d->bp[0xF6 + stage / 2], stage & 1 ? 14 : 4, 5), 15, "add constant");
                same(d->bp[0xE7], 0x8FF000, "add colour");
                noted = stage++;
            }
            same(FIELD(d->bp[0], 10, 4) + 1, stage, "stages");
            same(FIELD(d->bp[0], 14, 2), m[i]->flags & 2 ? 0 : 2, "culling");
            same(FIELD(d->bp[0x41], 8, 3), m[i]->flags & 0x20 ? m[i]->blend & 15 : 4, "blend source");
            same(FIELD(d->bp[0x41], 5, 3), m[i]->flags & 0x40 ? m[i]->blend >> 4 & 15 : 5, "blend destination");
            if (unlit) same(FIELD(d->bp[0xE2], 0, 8) << 24 | FIELD(d->bp[0xE3], 12, 8) << 16 | FIELD(d->bp[0xE3], 0, 8) << 8 | FIELD(d->bp[0xE2], 12, 8), color, "unlit colour");
            else same(d->xf[0x0C], color, "material colour");
            if (!unlit) same(d->xf[0x0A], (m[i]->flags & 8 ? rgba(m[i]->ambient) & white : white) | (u32)(255 * alpha), "ambient colour");
        }
        memory_used -= 0x40000;
    }
    av_material_set_mul_color(1, 1, 1, 1);
    av_material_set_add_color(0, 0, 0, 0);
    for (i = 0; i < 3; i++) {
        model = new_model(0, 1, 0, 3, 0);
        emit_strip(new_material(0, 0xE600, 3), 0, 0, 3);
        finish_model(model);
        ((AvTexture *)(model + 1))[i].object = 0;
        av_disp_draw_model(model);
        drain();
        same(FIELD(bp[0], 0, 4), i, "retail: a layer without a texture object ends the layers");
        same(FIELD(bp[0], 10, 4), i ? i - 1 : 0, "stages without the missing layers");
    }
}

/* ---- Sprites */
void sprite_draw_buffer(void), sprite_draw_tiled(FontDrawPacket *packet, f32 dx, f32 dy),
    sprite_draw_nine_slice_margins(FontDrawPacket *packet, f32 width, f32 height, f32 left, f32 right, f32 top, f32 bottom);
s32 sprite_draw_now(FontDrawPacket *packet);
void sprite_begin_draw(void), TEXSprPut_Sub(const FontDrawPacket *sprite);
static void add_image(int index) {
    static BitmapImageInfo info[4];
    static BitmapImages set = {4, info, 0, 0};
    static u32 (*objects)[8];
    int i;
    if (!objects) {
        objects = malloc(4 * 32);
        set.textures = objects;
        for (i = 0; i < 4; i++) {
            info[i].width = 64 << (i & 1);
            info[i].height = 32 << (i >> 1);
            GXInitTexObj((GXTexObj *)objects[i], image, info[i].width, info[i].height, 6, 0, 0, 0);
        }
    }
    bitmap_records[index].loaded = 1;
    bitmap_records[index].images = &set;
}
/* The quad a packet describes: aligned about its position, scaled, turned about it, then narrowed about the anchor. */
static void check_quad(const Draw *d, const FontDrawPacket *p, double w, double h) {
    static const u8 right[4] = {0, 1, 1, 0}, below[4] = {0, 0, 1, 1};
    int v;
    same(d->prim | d->format, 0x87, "quad in vertex format 7");
    same(d->count, 4, "quad vertices");
    for (v = 0; v < 4; v++) {
        int across = p->flags & 3, down = p->flags >> 2 & 3;
        double x = (right[v] - (across == 2 ? 0.5 : across == 3 ? 1 : 0)) * w * p->scale_x, y = (below[v] - (down == 2 ? 0.5 : down == 3 ? 1 : 0)) * h * p->scale_y;
        double turn = -p->rotation_z * M_PI / 32768, sx = p->x + x * cos(turn) - y * sin(turn), sy = p->y + x * sin(turn) + y * cos(turn);
        int flipU = p->flags >> 19 & 1, flipV = p->flags >> 20 & 1;
        if (p->flags & 0x8000000 && screen_mode) sx = p->wide_anchor_x + 0.75 * (sx - p->wide_anchor_x);
        near(component(d, v, POS, 0), sx, 2e-4, "sprite x");
        near(component(d, v, POS, 1), sy, 2e-4, "sprite y");
        near(component(d, v, POS, 2), -p->z, 0, "sprite z");
        near(component(d, v, TEX0, 0), right[v] ^ flipU ? p->u1 : p->u0, 0, "sprite u");
        near(component(d, v, TEX0, 1), below[v] ^ flipV ? p->v1 : p->v0, 0, "sprite v");
    }
}
static FontDrawPacket random_packet(void) {
    FontDrawPacket p = sprite_default_packet;
    p.image = 5 << 8 | rnd() % 4;
    p.x = uniform(0, 640); p.y = uniform(0, 480); p.z = uniform(0, 10);
    p.scale_x = uniform(0.1f, 3); p.scale_y = uniform(0.1f, 3);
    p.u0 = uniform(0, 0.4f); p.v0 = uniform(0, 0.4f); p.u1 = uniform(0.5f, 1); p.v1 = uniform(0.5f, 1);
    p.rotation_z = rnd() & 1 ? rnd() : 0;
    p.alpha = uniform(0, 1);
    p.color = random_color();
    p.color_add = random_color();
    p.wide_anchor_x = 320;
    p.flags = (rnd() & 0x1F) % 11 | (rnd() & 1 ? 0x8000000 : 0) | (rnd() & 1 ? 0x80000 : 0) | (rnd() & 1 ? 0x100000 : 0);
    return p;
}
static void check_sprite_colors(const FontDrawPacket *p, int additive, int limit) {
    u32 c[3] = {p->color.r, p->color.g, p->color.b}, a[3] = {p->color_add.r, p->color_add.g, p->color_add.b}, i;
    for (i = 0; i < 3 && additive; i++) { a[i] = c[i] + a[i] > 255 && limit ? 255 : (u8)(c[i] + a[i]); c[i] = 0; }
    same(bp[0xE2], c[0] | (u32)(255 * p->alpha) << 12, "sprite colour, red and alpha");
    same(bp[0xE3], c[2] | c[1] << 12, "sprite colour, blue and green");
    same(bp[0xE4] & 0xFFF, a[0], "sprite added red");
    same(bp[0xE5], a[2] | a[1] << 12, "sprite added blue and green");
}
/* The mask's texture matrix takes a point of its turned and scaled unit square back to the square. */
static void check_mask(const Draw *d, const FontDrawPacket *m) {
    const BitmapImageInfo *info = &bitmap_records[5].images->info[m->image & 3];
    double turn = m->rotation_z * M_PI / 32768, u = 0.3, v = 0.7;
    double x = m->x + m->scale_x * (u * cos(turn) - v * sin(turn)), y = m->y + m->scale_y * (u * sin(turn) + v * cos(turn));
    near(xf_f32(132) * x + xf_f32(133) * y + xf_f32(135), u, 2e-3, "mask u");
    near(xf_f32(136) * x + xf_f32(137) * y + xf_f32(139), v, 2e-3, "mask v");
    same(FIELD(d->xf[0x18], 12, 6), 33, "mask matrix");
    same(bp[0x89] & 0xFFFFF, (info->width - 1) | (info->height - 1) << 10, "mask texture");
    same(FIELD(d->bp[0x28], 12, 7), 1 | 1 << 3 | 1 << 6, "mask texture of the stage");
    check_stage(d, 1, m->format ? 0x8F0F : 0xFFF0, m->format ? 0x9C7 : 0xE07 | 4 << 3, "mask stage");
}
static void sprites(void) {
    int n;
    init();
    add_image(5);
    for (n = 0; n < 1000; n++) {
        FontDrawPacket p = random_packet(), mask = random_packet();
        BitmapImageInfo *info = &bitmap_records[5].images->info[p.image & 3];
        screen_mode = rnd() % 2;
        image_format = n % 5 == 0 ? rnd() & 1 : 6;
        if (n & 1) { p.flags |= 0x800000; p.format = 5; p.width = 24; p.height = 40; p.pixels = calloc(24 * 40, 2); }
        if (n % 5 == 1) { p.flags |= 0x1000000; p.mask = &mask; mask.flags = 0; mask.format = rnd() & 1 ? 0 : 5; }
        sprite_draw_now(&p);
        if (n & 1) free(p.pixels);
        drain();
        same(drawCount, 1, "sprite draws");
        check_quad(&draws[0], &p, n & 1 ? 24 : info->width, n & 1 ? 40 : info->height);
        check_sprite_colors(&p, !(n & 1) && image_format < 2, 1);
        same(FIELD(draws[0].bp[0], 0, 4), n % 5 == 1 ? 2 : 1, "texture coordinates, with a mask");
        if (n % 5 == 1) check_mask(&draws[0], &mask);
        same(xf[0x1026], 1, "orthographic");
    }
}
static void has_quad(double x0, double y0, double x1, double y1, double u0, double v0, double u1, double v1, const char *what) {
    const double want[8] = {x0, y0, u0, v0, x1, y1, u1, v1};
    u32 i, c;
    for (i = 0; i < drawCount; i++) {
        for (c = 0; c < 8 && fabs(component(&draws[i], c & 4 ? 2 : 0, c & 2 ? TEX0 : POS, c & 1) - want[c]) < 2e-3; c++) {}
        if (c == 8) { checks++; return; }
    }
    expect(0, "%s: no quad from %g %g to %g %g", what, x0, y0, x1, y1);
}
static void sprite_groups(void) {
    int n, i, k;
    init();
    add_image(5);
    screen_mode = 0;
    image_format = 6;
    for (n = 0; n < 200; n++) {
        FontDrawPacket p = sprite_default_packet, many[64];
        const BitmapImageInfo *info = &bitmap_records[5].images->info[n & 3];
        double last = -1e9, iw = info->width, ih = info->height;
        int w = 100 + rnd() % 300, h = 80 + rnd() % 200, left = 1 + rnd() % 9, right = 1 + rnd() % 9, top = 1 + rnd() % 9, bottom = 1 + rnd() % 9;
        const double x[4] = {10, 10 + left, 10 + w - right, 10 + w}, y[4] = {20, 20 + top, 20 + h - bottom, 20 + h};
        const double u[4] = {0, left / iw, (iw - right) / iw, 1}, v[4] = {0, top / ih, (ih - bottom) / ih, 1};
        p.image = 5 << 8 | (n & 3);
        p.x = 10 + (n % 3 == 1 ? w / 2.0f : n % 3 == 2 ? w : 0);
        p.y = 20;
        p.flags = 1 + n % 3;
        sprite_draw_nine_slice_margins(&p, w, h, left, right, top, bottom);
        sprite_draw_buffer();
        drain();
        same(drawCount, 9, "nine-slice draws");
        for (i = 0; i < 3; i++) for (k = 0; k < 3; k++) has_quad(x[k], y[i], x[k + 1], y[i + 1], u[k], v[i], u[k + 1], v[i + 1], "nine-slice");
        p.x = 10;
        p.flags = 0;
        sprite_draw_tiled(&p, w, h);
        sprite_draw_buffer();
        drain();
        same(drawCount, ceil(w / iw) * ceil(h / ih), "tiles");
        for (i = 0; i * ih < h; i++) for (k = 0; k * iw < w; k++) {
            double tw = fmin(iw, w - k * iw), th = fmin(ih, h - i * ih);
            has_quad(10 + k * iw, 20 + i * ih, 10 + k * iw + tw, 20 + i * ih + th, 0, 0, tw / iw, th / ih, "tile");
        }
        for (i = 0; i < 64; i++) { many[i] = random_packet(); many[i].flags &= ~0x8000000; SprToBuf(&many[i]); }
        sprite_draw_buffer();
        drain();
        same(drawCount, 64, "buffered draws");
        for (i = 0; i < (int)drawCount; i++) {
            double z = component(&draws[i], 0, POS, 2);
            expect(z >= last, "sprite %d is in front of the one drawn after it", i);
            last = z;
        }
    }
}
extern GXTexObj font_glyph_tex_objs[];
static void font_glyphs(void) {
    int n;
    init();
    screen_mode = 0;
    image_format = 6;
    for (n = 0; n < 8; n++) GXInitTexObj(&font_glyph_tex_objs[n], image, 24 + 8 * n, 24, 0, 0, 0, 0);
    for (n = 0; n < 500; n++) {
        FontDrawPacket p = random_packet();
        int font = rnd() % 44, glyph = rnd() % 8;
        p.image = font << 16 | glyph;
        p.flags = (p.flags & 0x800000F) | 0x400000 | (n & 1 ? 0x10000000 : 0);
        screen_mode = rnd() % 2;
        sprite_begin_draw();
        TEXSprPut_Sub(&p);
        drain();
        same(drawCount, 1, "glyph draws");
        check_quad(&draws[0], &p, font_table[font].width, font_table[font].height);
        check_sprite_colors(&p, !(n & 1), 0); /* retail: the sum wraps, where sprite_draw_quad limits it */
        same(FIELD(draws[0].bp[0x88], 0, 10), 23 + 8 * glyph, "glyph texture");
    }
}

/* ---- The performance bars */
static void performance_done(void) {}
static void performance(void) {
    static PerfEntry entries[3];
    static PerfEvent events[3] = {{0, 1, 0, {1, 2, 3, 4}}, {0, 0, 0, {5, 6, 7, 8}}, {0, 2, 0, {9, 10, 11, 12}}};
    PerfFrame frame = {entries, 3, 9000000, 5000};
    u32 i, v, lines = 0;
    int found = 0, missed = 0;
    init();
    for (i = 0; i < 3; i++) {
        u32 *counter = entries[i].cpReq;
        entries[i].id = i;
        entries[i].start = 1000000 * (i + 1);
        entries[i].end = 1500000 * (i + 1);
        entries[i].gpStart = 1100000 * (i + 1);
        entries[i].gpEnd = 1900000 * (i + 1);
        entries[i].cacheMissCycles[1] = 100000 * (i + 1);
        for (; counter < entries[i].rasClocks; counter += 2) counter[1] = 40000;
        entries[i].rasClocks[1] = 200000;
    }
    perf_num_events = 3;
    perf_frames = &frame;
    perf_events = events;
    __PERFDrawInit(performance_done);
    PERFSetDrawBWBarKey(1);
    PERFPreDraw();
    PERFDumpScreen();
    drain();
    for (i = 0; i < drawCount; i++) {
        Draw *d = &draws[i];
        same(d->size, 12, "bar vertex size");
        lines += d->prim == 0xA8;
        for (v = 0; v < d->count; v++) {
            near(component(d, v, POS, 2), -1, 0, "bar depth");
            expect(component(d, v, POS, 0) >= 0 && component(d, v, POS, 0) <= 616.5, "bar x %g", component(d, v, POS, 0));
        }
        /* 50 * 100000 / 800000 high, for the two events the graphics processor worked on */
        for (v = 0; v < 3 && d->prim == 0x80; v++)
            missed += fabs(component(d, 1, POS, 1) - component(d, 0, POS, 1) - 6.25) < 1e-3 && fabs(component(d, 0, POS, 0) - 616.0 * 1100000 * (v + 1) / (__OSCoreClock / 60 * 2)) < 1e-2;
        if (d->xf[0x0C] == 0x01020304) {
            found++;
            near(component(d, 0, POS, 0), 616.0 * 1000000 / (__OSCoreClock / 60 * 2), 1e-4, "event bar start");
            near(component(d, 1, POS, 0), 616.0 * 1500000 / (__OSCoreClock / 60 * 2), 1e-4, "event bar end");
        }
    }
    expect(lines > 5 && found == 1 && missed == 2, "%u line draws, %d event bars, %d cache bars", lines, found, missed);
}

int main(void) {
    run("decoder: refuses broken streams", decoder);
    run("library: matrices, viewport, scissor, channels, lights", state_transform);
    run("library: TEV, pixel engine, fog", state_pixels);
    run("library: textures and copies", state_textures);
    run("library: random vertex descriptors and formats", vertex_formats);
    run("library: display lists", display_lists);
    run("gxutil: fog, projection, colours, matrices, vertex size", game_helpers);
    run("avdisp: models, 0 to 3 texture layers", models);
    run("avdisp: matrix palette", model_palette);
    run("avdisp: skinned models, recorded and replayed", model_skinned);
    run("avmaterial: stages, colours and blending of materials", materials);
    run("sprite: one quad", sprites);
    run("sprite: nine-slice, tiles, sorted buffer", sprite_groups);
    run("font: glyph quads", font_glyphs);
    run("perfdraw: bars", performance);
    return 0;
}
