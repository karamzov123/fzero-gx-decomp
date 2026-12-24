/* Loads converted model and texture files with the game's own code and prints what the game then sees; tools/consolidate/
   hostmodel.py builds this, feeds it and compares the text with its own reading of the original file.
   Input, one line for each file: MODE MODEL-FILE TEXTURE-FILE COMMON-TEXTURE-FILE ("-" for none). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "types.h"
#include "dol/av_material.h"
#include "dol/av_model.h"
#include "dol/av_model_archive.h"
#include "dol/gx_state_cache.h"
#include "dolphin/gx/GXPriv.h"
#include "mathutil_lc.h"
#include "rel/main_rel/load_handle.h"

/* the converter's idea of the structs */
_Static_assert(sizeof(AvModel) == 80 && __builtin_offsetof(AvModel, textureObjects) == 40 && __builtin_offsetof(AvModel, matrices) == 48 &&
               __builtin_offsetof(AvModel, skinnedEnd) == 56, "AvModel");
_Static_assert(sizeof(AvTexture) == 40 && __builtin_offsetof(AvTexture, object) == 8 && __builtin_offsetof(AvTexture, blend) == 20 &&
               __builtin_offsetof(AvTexture, image) == 24, "AvTexture");
_Static_assert(sizeof(AvMaterial) == 104 && __builtin_offsetof(AvMaterial, blend) == 64 && __builtin_offsetof(AvMaterial, skinnedList) == 72,
               "AvMaterial");
_Static_assert(sizeof(AvModelEntry) == 16, "AvModelEntry");

typedef f32 Mtx[3][4];
typedef struct TextureEntry { u32 flags, imageOffset; u16 width, height, maxLod, unused_half; } TextureEntry;
typedef struct SkinHeader { u32 vertexCount, sourceOffset, vertexOffset, listOffset, unused_word[3], flags; } SkinHeader;
typedef struct DrawCall { u32 unused_word; AvMaterial *material; AvTexture *textures; u32 unused_tail[11]; } DrawCall;

void *mdlload_model_archive(const char *, void *), *mdlload_model_archive_from_memory(void *, void *, void *);
void *mdlload_model_archive_lz(void *, void *), *mdlload_model_archive_lz_unbuffered(void *, void *);
void *mdlload_texture_list(void *), *mdlload_texture_list_from_memory(void *, void *);
void *mdlload_texture_list_lz(void *), *mdlload_texture_list_lz_unbuffered(void *);
void av_load_free_model_archive(AvModelArchive *), av_load_free_texture_list(struct AvTextureList *);
void av_load_init_external_textures(AvModelArchive *, struct AvTextureList *, const u16 (*)[2]);
u32 som_decode_mem(void *, void *), som_decode_file_async(const char *, void *);
u32 av_disp_calc_vtx_num(AvModelArchive *), av_disp_calc_tex_size(struct AvTextureList *);
void **av_disp_alloc_mtx_buffers(u32, s32);
Mtx *av_disp_reset_model_mtxs(AvModel *, Mtx **);
void av_disp_draw_model(AvModel *);
void *av_disp_set_draw_callback(s32 (*)(DrawCall *));
int load_open(const char *, LoadHandle *);
intptr_t load_close(LoadHandle *), load_read(LoadHandle *, void *, s32, u32);
u32 load_get_size(LoadHandle *);
void av_file_init(void);

/* what the game's files expect from the ones that are not linked */
int __OSCurrHeap;
uintptr_t main_load_stream_buffer[2];
extern GXStateCache *gx_cache;
extern s32 av_disp_hw_cull_mode;
extern Mtx *av_disp_mtx_buffer;
static GXStateCache cache;
static GXData gx_data;
GXData *const gx = &gx_data;
static MathutilData math_data;
MathutilData *av_system_mathutil_data = &math_data;
volatile union { u8 u8; u16 u16; u32 u32; f32 f32; u8 space[32]; } GXWGFifo;
f32 av_material_ambient_color[4];
static char open_path[2][512];
static int open_count;
static const char *list_file;       /* start of the loaded texture file */

static u32 crc_table[256];
static u32 crc(u32 value, const void *data, size_t size) {
    const u8 *p = data;
    value = ~value;
    while (size--) value = crc_table[(value ^ *p++) & 0xFF] ^ (value >> 8);
    return ~value;
}
/* the checksum that COUNT 32-bit words have in the big-endian file */
static u32 crc_words(u32 value, const void *data, size_t count) {
    const u32 *p = data;
    while (count--) {
        u32 word = __builtin_bswap32(*p++);
        value = crc(value, &word, 4);
    }
    return value;
}
static u32 bits(f32 value) { u32 word; memcpy(&word, &value, 4); return word; }

void *OSAllocFromHeap(int heap, u32 size) { void *p; return posix_memalign(&p, 32, size) ? NULL : p; }
void *alloc_from_heap(int heap, s32 size, const char *file, int line) { return OSAllocFromHeap(heap, size); }
void alloc_free_to_heap(int heap, void *p, const char *file, int line) { free(p); }
void *OSGetArenaHi(void) { return (void *)(uintptr_t)-1; }        /* mdlload.c then does not walk the archive for its counter */
void OSReport(const char *format, ...) { if (strstr(format, "invalid texture")) printf("invalid texture\n"); }
void OSPanic(const char *file, int line, const char *format, ...) { printf("panic %s:%d %s\n", file, line, format); fflush(stdout); _exit(1); }
void DCInvalidateRange(void *p, u32 size) {}
void DCFlushRange(void *p, u32 size) {}
void disc_error_check(void) {}
void pad_update(void) {}
void reset_exec(void) {}
void VIWaitForRetrace(void) {}
s32 DVDConvertPathToEntrynum(const char *path) {
    snprintf(open_path[open_count & 1], sizeof(open_path[0]), "%s", path);
    return open_count++ & 1;
}
BOOL DVDFastOpen(s32 entry, DVDFileInfo *info) {
    FILE *f = fopen(open_path[entry], "rb");
    if (!f) return 0;
    memset(info, 0, sizeof(*info));
    fseek(f, 0, SEEK_END);
    info->startAddr = entry;
    info->length = ftell(f);
    fclose(f);
    return 1;
}
BOOL DVDClose(DVDFileInfo *info) { return 1; }
/* The disc reads whole 32-byte blocks. Only the file's own bytes are written, so that the sanitizer sees a buffer that is too small. */
s32 DVDReadPrio(DVDFileInfo *info, void *to, s32 size, s32 offset, s32 priority) {
    FILE *f = fopen(open_path[info->startAddr], "rb");
    fseek(f, offset, SEEK_SET);
    if (fread(to, 1, size, f) == 0 && size) abort();
    fclose(f);
    return size;
}
BOOL DVDReadAsyncPrio(DVDFileInfo *info, void *to, s32 size, s32 offset, DVDCallback done, s32 priority) {
    done(DVDReadPrio(info, to, size, offset, priority), info);
    return 1;
}

/* A port's texture object: it has the 0x20 bytes the game reserves. */
typedef struct HostTexture { const void *image; u16 width, height; u8 format, wrapS, wrapT, mipmap; } HostTexture;
void GXInitTexObj(HostTexture *t, const void *image, u16 width, u16 height, u32 format, u32 wrap_s, u32 wrap_t, u8 mipmap) {
    HostTexture value = {image, width, height, format, wrap_s, wrap_t, mipmap};
    memset(t, 0, 32);
    *t = value;
}
void GXInitTexObjLOD(HostTexture *t, u32 min, u32 mag, f32 min_lod, f32 max_lod, f32 bias, u8 clamp, u8 edge, u32 aniso) {
    u8 rest[8] = {min, mag, max_lod, clamp, edge, aniso};
    if (min_lod != 0.0f || max_lod != rest[2]) abort();
    memcpy((u8 *)t + 16, &bias, 4);
    memcpy((u8 *)t + 20, rest, 6);
}

/* These replace the game's (weakened in the object files): they print instead of writing to the graphics FIFO. */
void av_disp_call_display_list(void *list, u32 size) { printf("list cull=%d size=%u %08x\n", av_disp_hw_cull_mode, size, crc(0, list, size)); }
void gxutil_load_pos_nrm_mtx(void *matrix, s32 id) { printf("matrix %d=%d\n", id, (int)((Mtx *)matrix - av_disp_mtx_buffer)); }
void gxutil_set_vtx_desc_direct(u32 attributes) { printf("attributes %x\n", attributes); }
void gxutil_set_vtx_attr_fmt(u32 format, s32 attr, s32 count, s32 type, u8 fraction) {}
void GXSetCurrentMtx(u32 id) {}
void GXInvalidateVtxCache(void) {}
void __GXSetDirtyState(void) {}

static void print_layers(AvModel *model) {
    AvTexture *layer = (AvTexture *)(model + 1);
    int i;
    for (i = 0; i < model->textureCount; i++, layer++) {
        const HostTexture *t = layer->object;
        printf("layer %x %d %d %d %d %d %x ", layer->flags, layer->index, layer->lod_bias, layer->max_aniso, layer->strength,
               layer->replaceable, layer->blend);
        if (t == NULL) {
            printf("none\n");
            continue;
        }
        if (t->image != layer->image) printf("(another image) ");
        printf("%zx %dx%d %d wrap=%d,%d mip=%d filter=%d,%d lod=%d,%.2f clamp=%d edge=%d aniso=%d\n", (const char *)t->image - list_file,
               t->width, t->height, t->format, t->wrapS, t->wrapT, t->mipmap, ((u8 *)t)[20], ((u8 *)t)[21], ((u8 *)t)[22],
               *(f32 *)((u8 *)t + 16), ((u8 *)t)[23], ((u8 *)t)[24], ((u8 *)t)[25]);
    }
}

static s32 print_material(DrawCall *call) {
    const AvMaterial *m = call->material;
    printf("material %x colors=%08x lists=%x textures=%d:%d,%d,%d alpha=%d bytes=%x,%x sizes=%u,%u center=%08x,%08x,%08x refraction=%08x "
           "blend=%x matrices=%08x\n", m->flags, crc(0, &m->material, 12), m->lists, m->textureCount, m->textures[0], m->textures[1],
           m->textures[2], m->alpha, m->unread_byte, m->unread_halfword, m->listSize[0], m->listSize[1], bits(m->center.x),
           bits(m->center.y), bits(m->center.z), bits(m->refractionScale), m->blend, crc(0, m->matrices, 8));
    return 1;
}

static void print_effective(AvModel *model) {
    SkinHeader *skin = (SkinHeader *)((u8 *)model + model->materialOffset);
    const AvMaterial *material = (AvMaterial *)(skin + 1);
    const u8 *vertex = (u8 *)skin + skin->vertexOffset, *source = (u8 *)skin + skin->sourceOffset;
    u32 value = 0, sources = 0, entries = 0, i;
    for (i = 0; i < skin->vertexCount; i++, vertex += 64) {
        value = crc(crc_words(value, vertex, 13), vertex + 52, 12);
        if (model->flags & 8) sources += vertex[52];
    }
    printf("vertices %u %08x\n", skin->vertexCount, value);
    for (value = i = 0; i < sources; i++, source += 32) {
        u16 half[2] = {__builtin_bswap16(*(u16 *)(source + 24)), __builtin_bswap16(*(u16 *)(source + 26))};
        value = crc_words(crc(crc_words(value, source, 6), half, 4), source + 28, 1);
    }
    printf("sources %u %08x\n", sources, value);
    for (i = 0; i < model->opaqueCount + model->translucentCount; i++) entries += material[i].listSize[0] + material[i].listSize[1];
    printf("strips %u %08x flags=%x\n", entries, crc_words(0, (u8 *)skin + skin->listOffset, entries), skin->flags);
}

static void print_model(AvModel *model, Mtx **table) {
    Mtx *matrices = av_disp_reset_model_mtxs(model, NULL);
    int i;
    printf("model %x sphere=%08x,%08x,%08x,%08x counts=%d,%d,%d,%d,%d matrices=%08x,%08x\n", model->flags, bits(model->center.x),
           bits(model->center.y), bits(model->center.z), bits(model->radius), model->textureCount, model->opaqueCount,
           model->translucentCount, model->matrixCount, model->unused_byte, crc(0, model->matrices, 8),
           crc_words(0, matrices, 12 * model->matrixCount));
    print_layers(model);
    if (model->flags & 0x18) {
        print_effective(model);
        for (i = 0; i < 256; i++) table[i] = &math_data.mtxA;     /* identity: skinning gives back the weighted sum of the sources */
    }
    av_disp_draw_model(model);
    if (model->flags & 8) {
        SkinHeader *skin = (SkinHeader *)((u8 *)model + model->materialOffset);
        const u8 *vertex = (u8 *)skin + skin->vertexOffset;
        for (i = 0; i < (int)skin->vertexCount; i++, vertex += 64) {
            const f32 *v = (const f32 *)vertex;
            printf("skinned %.9g %.9g %.9g %.9g %.9g %.9g\n", v[0], v[1], v[2], v[3], v[4], v[5]);
        }
    }
}

static void *whole_file(const char *path) {
    LoadHandle handle;
    void *data;
    if (!load_open(path, &handle)) return NULL;
    data = OSAllocFromHeap(0, (load_get_size(&handle) + 31) & ~31);
    load_read(&handle, data, (load_get_size(&handle) + 31) & ~31, 0);
    return data;
}

static struct AvTextureList *load_list(const char *path, int mode, void **memory) {
    if (path[0] == '-') return NULL;
    if (mode == 0) return mdlload_texture_list((void *)path);
    if (mode == 2) return mdlload_texture_list_lz((void *)path);
    if (mode == 3) return mdlload_texture_list_lz_unbuffered((void *)path);
    *memory = whole_file(path);
    return mdlload_texture_list_from_memory(*memory, NULL);
}

static void print_list(struct AvTextureList *list) {
    const TextureEntry *entry = list->entries;
    int i;
    printf("textures %d size=%u\n", list->count, av_disp_calc_tex_size(list));
    for (i = 0; i < list->count; i++, entry++) {
        if (entry->flags & 0x100) printf("texture none\n");
        else printf("texture %x %x %dx%d %d\n", entry->flags, entry->imageOffset, entry->width, entry->height, entry->maxLod);
    }
}

static void *aligned(u32 size) { return OSAllocFromHeap(0, size); }
static LoadHandle handle;
static struct DVDFileInfo *get_handle(void) { return (struct DVDFileInfo *)&handle; }
static void after_close(struct DVDFileInfo *file) {}

int main(int argc, char **argv) {
    static char line[2048], models[512], textures[512], common[512];
    static u16 swaps[256][2];
    AvFileCallbacks files = {get_handle, (void *)load_open, (void *)load_get_size, (void *)load_read, (void *)load_close, after_close};
    Mtx **table;
    int i, j, mode;

    for (i = 0; i < 256; i++) {
        u32 value = i;
        for (j = 0; j < 8; j++) value = value & 1 ? 0xEDB88320 ^ (value >> 1) : value >> 1;
        crc_table[i] = value;
    }
    for (i = 1; i < argc; i++) swaps[(i - 1) / 2][(i - 1) % 2] = atoi(argv[i]);
    main_load_stream_buffer[0] = (uintptr_t)OSAllocFromHeap(0, 0x20000);
    av_file_init();
    av_load_set_file_funcs(&files);
    av_load_set_alloc_func(aligned);
    av_load_set_free_func(free);
    gx_cache = &cache;
    math_data.mtxA[0][0] = math_data.mtxA[1][1] = math_data.mtxA[2][2] = 1.0f;
    table = av_disp_alloc_mtx_buffers(256, 0);
    av_disp_set_draw_callback(print_material);
    while (fgets(line, sizeof(line), stdin) && sscanf(line, "%d %511s %511s %511s", &mode, models, textures, common) == 4) {
        void *memory[3] = {0};
        if (mode == 4) {        /* a packed retail file, through both of the game's decoders */
            u8 *packed = whole_file(models);
            u32 size = *(u32 *)(packed + 4);
            printf("== %d %s %s\n", mode, models, textures);
            for (i = 0; i < 2; i++) {
                u8 *out = OSAllocFromHeap(0, size);
                if ((i ? som_decode_file_async(models, out) : som_decode_mem(packed, out)) != size) printf("wrong size\n");
                printf("unpacked %u %08x\n", size, crc(0, out, size));
                free(out);
            }
            free(packed);
            continue;
        }
        struct AvTextureList *list = load_list(textures, mode, &memory[0]), *shared = NULL;
        AvModelArchive *archive = NULL;
        printf("== %d %s %s\n", mode, models, textures);
        if (list) {
            list_file = (const char *)list->file;
            print_list(list);
        }
        if (models[0] != '-') {
            if (mode == 0) archive = mdlload_model_archive(models, list);
            else if (mode == 2) archive = mdlload_model_archive_lz(models, list);
            else if (mode == 3) archive = mdlload_model_archive_lz_unbuffered(models, list);
            else archive = mdlload_model_archive_from_memory(memory[1] = whole_file(models), NULL, list);
        }
        if (archive) {
            u32 vertices = av_disp_calc_vtx_num(archive);
            for (i = j = 0; i < (int)archive->count; i++) j |= archive->entries[i].model && archive->entries[i].model->flags & 0x18;
            if (j) printf("archive %u vertices=-\n", archive->count);
            else printf("archive %u vertices=%u\n", archive->count, vertices);
            for (i = 0; i < (int)archive->count; i++) {
                printf("name %s\n", archive->entries[i].name);
                if (archive->entries[i].model) print_model(archive->entries[i].model, table);
            }
            if (common[0] != '-') {
                shared = load_list(common, 1, &memory[2]);
                av_load_init_external_textures(archive, shared, swaps);
                list_file = (const char *)shared->file;
                for (i = 0; i < (int)archive->count; i++) {
                    AvTexture *layer = (AvTexture *)(archive->entries[i].model + 1);
                    if (!archive->entries[i].model) continue;
                    for (j = 0; j < archive->entries[i].model->textureCount; j++, layer++) {
                        const HostTexture *t = layer->object;
                        if (layer->flags & 0x200000)
                            printf("common %zx %dx%d %d\n", (const char *)t->image - list_file, t->width, t->height, t->format);
                    }
                }
                av_load_free_texture_list(shared);
            }
            av_load_free_model_archive(archive);
        }
        if (list) av_load_free_texture_list(list);
        for (i = 0; i < 3; i++) free(memory[i]);
    }
    return 0;
}
