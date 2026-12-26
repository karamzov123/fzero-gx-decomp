/* Model display: matrix palettes, display-list drawing and model archives. */
#include "dol/av_texture_flags.h"
#include "game/mtx34.h"
#include "dolphin/gx/GXInternal.h"
#include "dol/av.h"
#include "dolphin/base/PPCArch.h"
#include "dolphin/os_address.h"
#include "types.h"
#include "dolphin/gx/GXFunc.h"
#include "dolphin/os/OSArena.h"
#include "dol/gxutil.h"
#include "dol/mathutil.h"
#include "dolphin/os/OSError.h"
#include "version.h"
#include "dolphin/hw_regs.h"
#ifndef __MWERKS__
#include "dolphin/gx.h" /* GX_WRITE_*, for the C forms of the asm kernels */
#endif
#include "dolphin/gx/GXPriv.h"
#include "game/vec3.h"
#include "dol/av_material.h"
#include "dol/av_model_archive.h"
#include "dol/gx_state_cache.h"
#include "dol/avload.h"

#if VERSION == VERSION_PAL
/* The PAL build waits for the write-gather pipe to drain around FIFO work. */
#define WAIT_GATHER_PIPE() \
    while (PPCMfwpar() & 1) { \
    }
#else
#define WAIT_GATHER_PIPE()
#endif

/* Model archive as stored: counts and offsets that av_disp_init_model_archive turns into pointers. */
typedef struct AvModelFile {
    u32 count;
    u32 modelOffset;
    AvModelEntry entries[1];
} AvModelFile;

typedef struct AvTextureList AvTextureList;

/* GXCullMode values. */
typedef enum AvCullMode {
    AV_CULL_NONE,
    AV_CULL_FRONT,
    AV_CULL_BACK,
    AV_CULL_ALL
} AvCullMode;

char *av_disp_str_invalid_model = "Invalid Model";

Mtx *av_disp_mtx_buffer;
Mtx **av_disp_mtx_table;
s32 av_disp_mtx_buffer_on_heap;
AvCullMode av_disp_hw_cull_mode;
u32 av_disp_cull_flip;
s32 av_disp_skip_material;
AvDrawCallback av_disp_draw_callback;

#include "mathutil_data.h"

void av_disp_clear_mtx_buffers(void);
#ifdef __MWERKS__
asm void av_disp_skin_vertices(void *skin);
#else
void av_disp_skin_vertices(void *skin);
#endif
void av_disp_draw_effective_model(AvModel *model, AvSkinList *skin, AvTexture *textures);
void av_disp_draw_effective_model_pass(AvModel *model, AvSkinList *skin, AvTexture *textures, s32 opaque);
/* Original assembly: paired-single copies to the FIFO, dcbt, and the FIFO address as in av_disp_call_display_list. */
#ifdef __MWERKS__
asm void av_disp_draw_strips_offset32(u32 attributes, void *vertices, void *list, u32 count);
asm void av_disp_draw_strips_offset16(u32 attributes, void *vertices, void *list, u32 count);
#else
void av_disp_draw_strips_offset32(u32 attributes, void *vertices, void *list, u32 count);
void av_disp_draw_strips_offset16(u32 attributes, void *vertices, void *list, u32 count);
#endif
AvMaterial *av_disp_draw_material(AvModel *model, AvMaterial *material, AvTexture *textures);
void av_disp_load_material_mtxs(u8 *matrices);
void av_disp_calc_model_mtxs(AvModel *model);
void av_disp_end_model(s32 usesMtxPalette);
void av_disp_set_hw_cull_mode(AvCullMode mode);
u8 *av_disp_init_model(AvModel *model, AvTextureList *textures, u8 *objects, char *name);

void av_disp_init(void) {
    gx_cache_init();
    av_material_ambient_color[3] = 1.0f;
    av_material_set_mul_color(1.0f, 1.0f, 1.0f, 1.0f);
    av_material_set_add_color(0.0f, 0.0f, 0.0f, 0.0f);
    av_disp_draw_callback = 0;
    av_disp_cull_flip = 0;
    av_disp_skip_material = 0;
    av_material_init();
    av_disp_clear_mtx_buffers();
    av_load_reset_mem_funcs();
    av_load_reset_file_funcs();
}

void av_disp_clear_mtx_buffers(void) {
    av_disp_mtx_buffer = 0;
    av_disp_mtx_table = 0;
    av_disp_mtx_buffer_on_heap = 0;
}

Mtx **av_disp_alloc_mtx_buffers(u32 count, s32 useArena) {
    u32 i;
    u8 *top;

    if (useArena != 0) {
        top = OSGetArenaHi();
        top -= (count * sizeof(Mtx)) & ~0x1F;
        av_disp_mtx_buffer = (Mtx *)top;
        top -= (count * sizeof(Mtx *)) & ~0x1F;
        av_disp_mtx_table = (Mtx **)top;
        av_disp_mtx_buffer_on_heap = 0;
        OSSetArenaHi(av_disp_mtx_table);
    } else {
        av_disp_mtx_buffer = av_load_alloc(count * sizeof(Mtx));
        av_disp_mtx_table = av_load_alloc(count * sizeof(Mtx *));
        av_disp_mtx_buffer_on_heap = 1;
        for (i = 0; i < count; i++) {
            av_disp_mtx_table[i] = &av_disp_mtx_buffer[i];
        }
    }
    return av_disp_mtx_table;
}

Mtx **av_disp_get_mtx_table(void) {
    return av_disp_mtx_table;
}

Mtx *av_disp_reset_model_mtxs(AvModel *model, Mtx **table) {
    Mtx *entry = (Mtx *)((AvTexture *)(model + 1) + model->textureCount);
    Mtx *result = entry;
    u8 i;

    if (table == 0) {
        table = av_disp_mtx_table;
        for (i = 0; i < model->matrixCount; i++) {
            *table = entry;
            entry++;
            table++;
        }
    } else {
        for (i = 0; i < model->matrixCount; i++) {
            mathutil_mtx_copy(*entry, **table);
            entry++;
            table++;
        }
    }
    return result;
}

u32 av_disp_set_model_mtx_array(AvModel *model, Mtx *matrices) {
    s32 i;

    for (i = 0; i < model->matrixCount; i++) {
        av_disp_mtx_table[i] = matrices;
        matrices++;
    }
    return model->matrixCount;
}

void av_disp_set_alpha(f32 alpha) {
    av_material_ambient_color[3] = alpha;
}

void *av_disp_get_effective_vertices(AvModel *model) {
    u8 *data = (u8 *)model + model->materialOffset;
    u8 *result = data;

    if (model->flags & AV_MODEL_CPU_VERTICES) {
        result += ((AvSkinList *)data)->vertexOffset;
    } else {
        OSReport("Warning: not effective model.\n");
        result = 0;
    }
    return result;
}

void *av_disp_get_effective_header(AvModel *model) {
    u8 *result = (u8 *)model;

    if (model->flags & AV_MODEL_CPU_VERTICES) {
        result += model->materialOffset;
    } else {
        OSReport("Warning: not effective model.\n");
        result = 0;
    }
    return result;
}

AvDrawCallback av_disp_set_draw_callback(AvDrawCallback callback) {
    AvDrawCallback previous = av_disp_draw_callback;

    av_disp_draw_callback = callback;
    return previous;
}

void av_disp_set_cull_flip(s32 flip) {
    u32 mode = 0;

    if (flip) {
        mode = 3;
    }
    av_disp_cull_flip = mode;
}

/* The material after MATERIAL and its display lists. */
static inline AvMaterial *NextMaterial(AvMaterial *material) {
    u8 *next = (u8 *)(material + 1);
    s32 i;

    for (i = 0; i < 2; i++) {
        if (material->lists & (1 << i)) {
            next += material->listSize[i];
        }
    }
    if (material->lists & 0xC) {
        u32 a = ((AvExtraLists *)next)->listSize[0];
        u32 b = ((AvExtraLists *)next)->listSize[1];

        next += sizeof(AvExtraLists);
        next += a;
        next += b;
    }
    return (AvMaterial *)next;
}

static inline u32 CountVertices(AvModel *model) {
    AvMaterial *material = (AvMaterial *)((u8 *)model + model->materialOffset);
    u32 i;
    u32 total = 0;

    for (i = 0; i < model->opaqueCount + model->translucentCount; i++) {
        u32 size = gxutil_get_vertex_size(material->vertexAttributes, 0);

        if (model->flags & AV_MODEL_CPU_VERTICES) {
            if (material->listSize[0] != 0) {
                total += size * material->listSize[0];
            }
            if (material->listSize[1] != 0) {
                total += size * material->listSize[1];
            }
            material++;
        } else {
            if (material->listSize[0] != 0) {
                total += material->listSize[0] / size;
            }
            if (material->listSize[1] != 0) {
                total += material->listSize[1] / size;
            }
            material = NextMaterial(material);
        }
    }
    return total;
}

u32 av_disp_calc_vtx_num(AvModelArchive *archive) {
    u32 i;
    u32 total = 0;

    for (i = 0; i < archive->count; i++) {
        AvModel *model = archive->entries[i].model;

        if (model != 0) {
            total += CountVertices(model);
        }
    }
    return total;
}

u32 av_disp_calc_tex_size(AvTextureList *list) {
    u32 i;
    u32 total = 0;
    u32 maxLod;
    AvTextureFileEntry *texture_entry;

    for (i = 0; i < list->count; i++) {
        texture_entry = &list->entries[i];
        if ((texture_entry->flags & AV_TEXTURE_EMPTY) == 0) {
            maxLod = av_load_calc_max_lod(texture_entry->width, texture_entry->height);
            if (maxLod == -1) {
                maxLod = 0;
            }
            if (texture_entry->maxLod != -1 && texture_entry->maxLod < maxLod) {
                maxLod = texture_entry->maxLod;
            }
            total += GXGetTexBufferSize(
                texture_entry->width, texture_entry->height, texture_entry->flags & AV_TEXTURE_FORMAT, maxLod != 0, maxLod);
        }
    }
    return total;
}

void av_disp_setup_first_material(AvModel *model) {
    AvMaterial *material = (AvMaterial *)((u8 *)model + model->materialOffset);
    AvTexture *textures = (AvTexture *)(model + 1);
    s32 mode = gx_cache->cullMode;

    if (mode != 0) {
        mode ^= 3;
    }
    av_disp_hw_cull_mode = mode;
    if (av_disp_draw_callback == 0) {
        av_material_begin_model(model, material);
    }
    av_material_setup(material, textures);
}

static inline void BeginModel(AvModel *model, AvMaterial *material) {
    s32 mode = gx_cache->cullMode;

    if (mode != 0) {
        mode ^= 3;
    }
    av_disp_hw_cull_mode = mode;
    if (model->flags & AV_MODEL_STITCHED) {
        av_disp_calc_model_mtxs(model);
    } else if ((model->flags & AV_MODEL_SKINNED) && !(model->flags & AV_MODEL_SKIN_RECORDED)) {
        av_disp_skin_vertices(material);
    }
}

static inline void EndModel(AvModel *model) {
    model->flags &= ~(AV_MODEL_RECORDS_SKIN | AV_MODEL_SKIN_RECORDED);
    av_disp_end_model((model->flags >> 2) & 1);
}

void av_disp_draw_model_geometry(AvModel *model) {
    AvMaterial *material = (AvMaterial *)((u8 *)model + model->materialOffset);
    AvTexture *textures = (AvTexture *)(model + 1);
    s32 i;

    BeginModel(model, material);
    av_disp_skip_material = 1;
    if (model->flags & AV_MODEL_CPU_VERTICES) {
        av_disp_draw_effective_model(model, (AvSkinList *)material, textures);
    } else {
        for (i = 0; i < model->opaqueCount + model->translucentCount; i++) {
            material = av_disp_draw_material(model, material, textures);
        }
    }
    av_disp_skip_material = 0;
    EndModel(model);
}

void av_disp_draw_model(AvModel *model) {
    AvMaterial *material = (AvMaterial *)((u8 *)model + model->materialOffset);
    AvTexture *textures = (AvTexture *)(model + 1);
    s32 i;

    BeginModel(model, material);
    if (av_disp_draw_callback == 0) {
        av_material_begin_model(model, material);
    }
    if (model->flags & AV_MODEL_CPU_VERTICES) {
        av_disp_draw_effective_model(model, (AvSkinList *)material, textures);
    } else {
        for (i = 0; i < model->opaqueCount + model->translucentCount; i++) {
            material = av_disp_draw_material(model, material, textures);
        }
    }
    EndModel(model);
}

void av_disp_draw_model_opaque(AvModel *model) {
    AvMaterial *material = (AvMaterial *)((u8 *)model + model->materialOffset);
    AvTexture *textures = (AvTexture *)(model + 1);
    s32 i;

    BeginModel(model, material);
    if (av_disp_draw_callback == 0) {
        av_material_begin_model(model, material);
    }
    if (model->flags & AV_MODEL_CPU_VERTICES) {
        av_disp_draw_effective_model_pass(model, (AvSkinList *)material, textures, 1);
    } else {
        for (i = 0; i < model->opaqueCount; i++) {
            material = av_disp_draw_material(model, material, textures);
        }
    }
    EndModel(model);
}

void av_disp_draw_model_translucent(AvModel *model) {
    AvMaterial *material = (AvMaterial *)((u8 *)model + model->materialOffset);
    AvTexture *textures = (AvTexture *)(model + 1);
    s32 i;

    BeginModel(model, material);
    if (av_disp_draw_callback == 0) {
        av_material_begin_model(model, material);
    }
    if (model->flags & AV_MODEL_CPU_VERTICES) {
        av_disp_draw_effective_model_pass(model, (AvSkinList *)material, textures, 0);
    } else {
        for (i = 0; i < model->opaqueCount; i++) {
            material = NextMaterial(material);
        }
        for (i = 0; i < model->translucentCount; i++) {
            material = av_disp_draw_material(model, material, textures);
        }
    }
    EndModel(model);
}

/* Sets a material up, or asks the draw callback to; returns whether to draw it. */
static inline u8 BeginMaterial(AvMaterial *material, AvTexture *textures) {
    AvDrawCall call;

    if (av_disp_draw_callback != 0) {
        call.material = material;
        call.textures = textures;
        return av_disp_draw_callback(&call);
    }
    if (av_disp_skip_material == 0) {
        av_material_setup(material, textures);
    }
    return 1;
}

/* Original assembly: the FIFO address is built with lis 0xcc00 and ori 0x8000. Compiled code in this game always folds it into the
 * store (lis 0xcc01 and a displacement of -0x8000, 96 functions); among the FIFO writers only the assembly routines of this
 * library use ori. */
#ifdef __MWERKS__
asm void av_disp_call_display_list(void *list, u32 size) {
    nofralloc
    li r6, 0x40
    lis r7, 0xcc00
    ori r7, r7, 0x8000
    stb r6, 0x0(r7)
    stw r3, 0x0(r7)
    stw r4, 0x0(r7)
    blr
}
#else
/* GX_CALL_DISPLAY_LIST. The command holds a 32-bit address: a port replaces this call. */
void av_disp_call_display_list(void *list, u32 size) {
    GX_WRITE_U8(0x40);
    GX_WRITE_U32((u32)(uintptr_t)list);
    GX_WRITE_U32(size);
}
#endif

u8 *av_disp_draw_effective_material(AvMaterial *material, AvTexture *textures, AvSkinList *skin, u8 *list, AvModel *model) {
    s32 i;
    AvCullMode mode;
    void *vertices = (u8 *)skin + skin->vertexOffset;

    mode = (material->flags & AV_MAT_TWO_SIDED) ? AV_CULL_NONE : (AvCullMode)(av_disp_cull_flip ^ 2);
    gxutil_set_vtx_desc_direct(material->vertexAttributes);
    if (BeginMaterial(material, textures)) {
        WAIT_GATHER_PIPE();
        __GXSetDirtyState();
        WAIT_GATHER_PIPE();
        for (i = 0; i < 2; i++) {
            if (material->lists & (1 << i)) {
                av_disp_set_hw_cull_mode(mode);
                if (model->flags & AV_MODEL_SKIN_RECORDED) {
                    av_disp_call_display_list(material->skinnedList[i], material->skinnedSize[i]);
                } else {
                    if (model->flags & AV_MODEL_RECORDS_SKIN) {
                        material->skinnedList[i] = (void *)OSRoundUp32B(model->skinnedEnd);
                        gxutil_begin_display_list(material->skinnedList[i], 0x80000);
                        GXResetWriteGatherPipe();
                    }
                    if (skin->flags & 1) {
                        av_disp_draw_strips_offset16(material->vertexAttributes, vertices, list, material->listSize[i]);
                        list += material->listSize[i] * 2;
                    } else {
                        av_disp_draw_strips_offset32(material->vertexAttributes, vertices, list, material->listSize[i]);
                        list += material->listSize[i] * 4;
                    }
                    if (model->flags & AV_MODEL_RECORDS_SKIN) {
                        material->skinnedSize[i] = gxutil_end_display_list();
                        av_disp_call_display_list(material->skinnedList[i], material->skinnedSize[i]);
                        model->skinnedEnd = (u8 *)material->skinnedList[i] + material->skinnedSize[i];
                        model->skinnedSize += material->skinnedSize[i];
                    }
                }
            }
            if (mode != 0) {
                mode = av_disp_cull_flip ^ 1;
            }
        }
    }
    return list;
}

/* Original assembly: paired-single loads and stores with the graphics quantization registers set by hand (mtspr). */
#ifdef __MWERKS__
asm void av_disp_skin_vertices(void *skin) {
    nofralloc
    lwz r4, 0x4(r3)
    lwz r5, 0x8(r3)
    add r4, r3, r4
    add r5, r3, r5
    lis r10, 0xe000
    ori r10, r10, 0x3800
    rlwinm r11, r4, 0, 4, 26
    ori r11, r11, 0x10
    clrrwi r12, r10, 5
    ori r12, r12, 0x12
    mtspr DMA_U, r11
    mtspr DMA_L, r12
    addi r4, r4, 0x800
    lis r6, av_disp_mtx_table@h
    ori r6, r6, av_disp_mtx_table@l
    lwz r6, 0x0(r6)
    lwz r7, 0x0(r3)
    li r8, 0x20
    dcbt r0, r5
wait_dma_idle:
    mfspr r0, 920
    extrwi. r0, r0, 4, 4
    bne wait_dma_idle
    li r3, 0x0
vertex_loop:
    addi r5, r5, 0x40
    dcbt r0, r5
    lbz r9, -0xc(r5)
    subf. r8, r9, r8
    mcrf cr5, cr0
    ps_sub f5, f5, f5
    ps_sub f7, f7, f7
    ps_mr f6, f5
    ps_sub f8, f8, f8
influence_loop:
    add r12, r10, r3
    lfs f4, 0x1c(r12)
    psq_l f0, 0x0(r12), 0, 0
    psq_l f1, 0x8(r12), 1, 0
    psq_l f2, 0xc(r12), 0, 0
    psq_l f3, 0x14(r12), 1, 0
    lhz r11, 0x18(r12)
    slwi r11, r11, 2
    lwzx r11, r6, r11
    psq_l f9, 0x0(r11), 0, 0
    psq_l f10, 0x8(r11), 0, 0
    ps_mul f11, f9, f0
    ps_madd f11, f10, f1, f11
    ps_sum0 f11, f11, f11, f11
    ps_mul f13, f9, f2
    ps_mul f10, f10, f3
    ps_sum1 f13, f13, f10, f13
    psq_l f9, 0x10(r11), 0, 0
    psq_l f10, 0x18(r11), 0, 0
    ps_mul f12, f9, f0
    ps_madd f12, f10, f1, f12
    ps_sum1 f11, f12, f11, f12
    ps_mul f9, f9, f2
    ps_mul f10, f10, f3
    ps_sum1 f10, f9, f10, f9
    ps_sum1 f10, f10, f13, f10
    ps_sum0 f13, f13, f10, f13
    psq_l f9, 0x20(r11), 0, 0
    psq_l f10, 0x28(r11), 0, 0
    ps_mul f0, f9, f0
    ps_madd f1, f10, f1, f0
    ps_sum0 f1, f1, f1, f1
    ps_mul f9, f9, f2
    ps_mul f10, f10, f3
    ps_sum1 f3, f9, f10, f9
    ps_sum0 f3, f3, f3, f3
    ps_madds0 f5, f11, f4, f5
    ps_madds0 f6, f1, f4, f6
    ps_add f7, f13, f7
    ps_add f8, f3, f8
    addi r3, r3, 0x20
    andi. r3, r3, 0x7ff
    subic. r9, r9, 0x1
    bgt influence_loop
    psq_st f5, -0x40(r5), 0, 0
    psq_st f6, -0x38(r5), 1, 0
    psq_st f7, -0x34(r5), 0, 0
    psq_st f8, -0x2c(r5), 1, 0
    bgt cr5, next_vertex
    addi r8, r8, 0x20
    rlwinm r11, r4, 0, 4, 26
    ori r11, r11, 0x8
    xori r12, r3, 0x400
    add r12, r10, r12
    clrrwi r12, r12, 9
    ori r12, r12, 0x12
    mtspr DMA_U, r11
    addi r4, r4, 0x400
    mtspr DMA_L, r12
next_vertex:
    subic. r7, r7, 0x1
    bne vertex_loop
    blr
}
#else
typedef struct HostSkin {
    u32 count;          /* output vertices */
    u32 sourceOffset;
    u32 vertexOffset;
} HostSkin;

typedef struct HostSkinSource {
    Vec3 position;
    Vec3 normal;
    u16 matrix;
    f32 weight;
} HostSkinSource;

typedef struct HostSkinVertex {
    Vec3 position;
    Vec3 normal;
    u8 texcoords_and_color[0x1C];
    u8 influences;
    u8 unused_tail[0xB];
} HostSkinVertex;

/* Skins positions and normals on the CPU. The asm streams the sources through the locked cache by
   DMA. Positions are weighted; retail adds the rotated normals without the weight. */
void av_disp_skin_vertices(void *skin) {
    HostSkin *header = skin;
    const HostSkinSource *src = (skin + header->sourceOffset);
    HostSkinVertex *out = (skin + header->vertexOffset);
    s32 count = header->count;

    do {
        s32 n = out->influences;
        f32 p[3] = {0.0f, 0.0f, 0.0f};
        f32 q[3] = {0.0f, 0.0f, 0.0f};
        s32 i;

        do {
            f32 (*m)[4] = (f32 (*)[4])av_disp_mtx_table[src->matrix];

            for (i = 0; i < 3; i++) {
                p[i] += (m[i][0] * src->position.x + m[i][1] * src->position.y + m[i][2] * src->position.z + m[i][3]) * src->weight;
                q[i] += m[i][0] * src->normal.x + m[i][1] * src->normal.y + m[i][2] * src->normal.z;
            }
            src++;
        } while (--n > 0);
        out->position.x = p[0];
        out->position.y = p[1];
        out->position.z = p[2];
        out->normal.x = q[0];
        out->normal.y = q[1];
        out->normal.z = q[2];
        out++;
    } while (--count != 0);
}
#endif

void av_disp_draw_effective_model(AvModel *model, AvSkinList *skin, AvTexture *textures) {
    AvMaterial *entry;
    u8 *list;
    s32 i;

    list = (u8 *)skin + skin->listOffset;
    entry = (AvMaterial *)(skin + 1);
    GXInvalidateVtxCache();
    for (i = 0; i < model->opaqueCount; i++) {
        list = av_disp_draw_effective_material(entry, textures, skin, list, model);
        entry++;
    }
    for (i = 0; i < model->translucentCount; i++) {
        list = av_disp_draw_effective_material(entry, textures, skin, list, model);
        entry++;
    }
}

void av_disp_draw_effective_model_pass(AvModel *model, AvSkinList *skin, AvTexture *textures, s32 opaque) {
    AvMaterial *entry;
    u8 *list;
    s32 i;

    list = (u8 *)skin + skin->listOffset;
    entry = (AvMaterial *)(skin + 1);
    GXInvalidateVtxCache();
    if (opaque) {
        for (i = 0; i < model->opaqueCount; i++) {
            list = av_disp_draw_effective_material(entry, textures, skin, list, model);
            entry++;
        }
        return;
    }
    for (i = 0; i < model->opaqueCount; i++) {
        entry++;
    }
    for (i = 0; i < model->translucentCount; i++) {
        list = av_disp_draw_effective_material(entry, textures, skin, list, model);
        entry++;
    }
}

#ifdef __MWERKS__
asm void av_disp_draw_strips_offset32(u32 attributes, void *vertices, void *list, u32 count) {
    nofralloc
    lis r9, 0xcc00
    ori r9, r9, 0x8000
strip_loop:
    lwz r7, 0x0(r5)
    addi r8, r7, 0x1
    li r10, 0x98
    stb r10, 0x0(r9)
    sth r7, 0x0(r9)
    lwzu r11, 0x4(r5)
    dcbt r4, r11
    add r0, r4, r11
vertex_loop:
    lwzu r11, 0x4(r5)
    mr r10, r0
    subic. r7, r7, 0x1
    ble prefetch_done
    dcbt r4, r11
    add r0, r4, r11
prefetch_done:
    mcrf cr1, cr0
    psq_l f0, 0x0(r10), 0, 0
    psq_l f1, 0x8(r10), 1, 0
    psq_l f2, 0xc(r10), 0, 0
    psq_l f3, 0x14(r10), 1, 0
    extrwi. r12, r3, 1, 20
    mcrf cr5, cr0
    extrwi. r12, r3, 1, 18
    mcrf cr6, cr0
    extrwi. r12, r3, 1, 17
    mcrf cr7, cr0
    extrwi. r12, r3, 1, 16
    psq_st f0, 0x0(r9), 0, 0
    psq_st f1, 0x0(r9), 1, 0
    psq_st f2, 0x0(r9), 0, 0
    psq_st f3, 0x0(r9), 1, 0
    beq+ cr5, skip_color0
    lwz r11, 0x30(r10)
    stw r11, 0x0(r9)
skip_color0:
    beq cr6, skip_texcoord0
    psq_l f0, 0x18(r10), 0, 0
    psq_st f0, 0x0(r9), 0, 0
skip_texcoord0:
    beq+ cr7, skip_texcoord1
    psq_l f1, 0x20(r10), 0, 0
    psq_st f1, 0x0(r9), 0, 0
skip_texcoord1:
    beq+ skip_texcoord2
    psq_l f2, 0x28(r10), 0, 0
    psq_st f2, 0x0(r9), 0, 0
skip_texcoord2:
    bgt cr1, vertex_loop
    subf. r6, r8, r6
    bgt strip_loop
    blr
}
#else
/* A vertex colour is four bytes, not a word of the machine's byte order. */
static inline void write_vertex_color(const u8 *rgba) {
    s32 i;

    for (i = 0; i < 4; i++) GX_WRITE_U8(rgba[i]);
}

/* Draws triangle strips of skinned vertices: a vertex count, then byte offsets. */
void av_disp_draw_strips_offset32(u32 attributes, void *vertices, void *list, u32 count) {
    const u32 *in = list;
    s32 left = count;

    do {
        s32 n = *in++;

        left -= n + 1;
        GX_WRITE_U8(0x98);
        GX_WRITE_U16(n);
        do {
            const f32 *v = (vertices + *in++);
            s32 i;

            for (i = 0; i < 6; i++) GX_WRITE_F32(v[i]);
            if (attributes & 0x800) write_vertex_color((const u8 *)&v[12]);
            for (i = 0; i < 3; i++) {
                if (attributes & (0x2000 << i)) {
                    GX_WRITE_F32(v[6 + 2 * i]);
                    GX_WRITE_F32(v[7 + 2 * i]);
                }
            }
        } while (--n > 0);
    } while (left > 0);
}
#endif

/* Original assembly: the FIFO address as in av_disp_call_display_list, a branch hint on one of four equal tests (beq+), and
 * scratch registers up to r12 while r0 is never used. */
#ifdef __MWERKS__
asm void av_disp_draw_strips_offset16(u32 attributes, void *vertices, void *list, u32 count) {
    nofralloc
    lis r9, 0xcc00
    ori r9, r9, 0x8000
    subi r5, r5, 0x2
strip_loop:
    lhzu r7, 0x2(r5)
    addi r8, r7, 0x1
    li r10, 0x99
    stb r10, 0x0(r9)
    sth r7, 0x0(r9)
vertex_loop:
    lhzu r11, 0x2(r5)
    add r10, r4, r11
    lwz r12, 0x0(r10)
    stw r12, 0x0(r9)
    lwz r12, 0x4(r10)
    stw r12, 0x0(r9)
    lwz r12, 0x8(r10)
    stw r12, 0x0(r9)
    extrwi. r12, r3, 1, 19
    beq+ skip_color1
    lwz r11, 0x30(r10)
    stw r11, 0x0(r9)
skip_color1:
    extrwi. r12, r3, 1, 18
    beq skip_texcoord0
    lwz r11, 0xc(r10)
    stw r11, 0x0(r9)
skip_texcoord0:
    extrwi. r12, r3, 1, 17
    beq skip_texcoord1
    lwz r11, 0x10(r10)
    stw r11, 0x0(r9)
skip_texcoord1:
    extrwi. r12, r3, 1, 16
    beq skip_texcoord2
    lwz r11, 0x14(r10)
    stw r11, 0x0(r9)
skip_texcoord2:
    subic. r7, r7, 0x1
    bgt vertex_loop
    subf. r6, r8, r6
    bgt strip_loop
    blr
}
#else
/* The same with 16-bit counts and offsets, and packed (s16) positions, normals and texture coordinates. */
void av_disp_draw_strips_offset16(u32 attributes, void *vertices, void *list, u32 count) {
    const u16 *in = list;
    s32 left = count;

    do {
        s32 n = *in++;

        left -= n + 1;
        GX_WRITE_U8(0x99);
        GX_WRITE_U16(n);
        do {
            const u16 *v = (const u16 *)((u8 *)vertices + *in++);
            s32 i;

            for (i = 0; i < 6; i++) GX_WRITE_U16(v[i]);
            if (attributes & 0x1000) write_vertex_color((const u8 *)&v[24]);
            for (i = 0; i < 3; i++) {
                if (attributes & (0x2000 << i)) {
                    GX_WRITE_U16(v[6 + 2 * i]);
                    GX_WRITE_U16(v[7 + 2 * i]);
                }
            }
        } while (--n > 0);
    } while (left > 0);
}
#endif

AvMaterial *av_disp_draw_material(AvModel *model, AvMaterial *material, AvTexture *textures) {
    u8 *next;
    s32 i;
    AvCullMode mode;
    AvExtraLists *extra;

    mode = (material->flags & AV_MAT_TWO_SIDED) ? AV_CULL_NONE : (AvCullMode)(av_disp_cull_flip ^ 2);
    if (model->flags & AV_MODEL_STITCHED) {
        av_disp_load_material_mtxs(material->matrices);
    }
    gxutil_set_vtx_desc_direct(material->vertexAttributes);
    next = (u8 *)(material + 1);
    if (BeginMaterial(material, textures)) {
        WAIT_GATHER_PIPE();
        __GXSetDirtyState();
        WAIT_GATHER_PIPE();
        for (i = 0; i < 2; i++) {
            if (material->lists & (1 << i)) {
                WAIT_GATHER_PIPE();
                av_disp_set_hw_cull_mode(mode);
                WAIT_GATHER_PIPE();
                av_disp_call_display_list(next, material->listSize[i]);
                WAIT_GATHER_PIPE();
                next += material->listSize[i];
            }
            if (mode != 0) {
                mode = av_disp_cull_flip ^ 1;
            }
        }
        if (material->lists & 0xC) {
            av_disp_load_material_mtxs(next);
            extra = (AvExtraLists *)next;
            next += sizeof(AvExtraLists);
            for (i = 0; i < 2; i++) {
                WAIT_GATHER_PIPE();
                if (i == 0) {
                    av_disp_set_hw_cull_mode(av_disp_cull_flip ^ 2);
                } else {
                    av_disp_set_hw_cull_mode(av_disp_cull_flip ^ 1);
                }
                WAIT_GATHER_PIPE();
                av_disp_call_display_list(next, extra->listSize[i]);
                WAIT_GATHER_PIPE();
                next += extra->listSize[i];
            }
        }
    } else {
        return NextMaterial(material);
    }
    return (AvMaterial *)next;
}

static inline void LoadMatrices(u8 *matrices) {
    s32 i;

    for (i = 0; i < 8; i++) {
        if ((s32)matrices[i] != 0xFF) {
            gxutil_load_pos_nrm_mtx(&av_disp_mtx_buffer[matrices[i]], i + 1);
        }
    }
}

void av_disp_load_material_mtxs(u8 *matrices) {
    LoadMatrices(matrices);
}

void av_disp_calc_model_mtxs(AvModel *model) {
    u32 i;

    for (i = 0; i < model->matrixCount; i++) {
        mathutil_mtx_mult(av_system_mathutil_data->mtxA, *av_disp_mtx_table[i], av_disp_mtx_buffer[i]);
    }
    LoadMatrices(model->matrices);
}

void av_disp_end_model(s32 usesMtxPalette) {
    s32 mode;

    if (usesMtxPalette) {
        GXSetCurrentMtx(GX_PNMTX0);
    }
    av_material_ambient_color[3] = 1.0f;
    mode = av_disp_hw_cull_mode;
    if (mode != 0) {
        mode ^= 3;
    }
    gx_cache->cullMode = mode;
    gxutil_set_vtx_attr_fmt(GX_VTXFMT0, GX_VA_NRM, GX_NRM_XYZ, GX_F32, 0);
}

/* Original assembly: the FIFO address as in av_disp_call_display_list, with r0 never used. */
#ifdef __MWERKS__
asm void av_disp_write_bp_reg(u32 value) {
    nofralloc
    lis r5, 0xcc00
    li r4, 0x61
    ori r5, r5, 0x8000
    stb r4, 0x0(r5)
    stw r3, 0x0(r5)
    blr
}
#else
void av_disp_write_bp_reg(u32 value) {
    GX_WRITE_U8(0x61);
    GX_WRITE_U32(value);
}
#endif

void av_disp_set_hw_cull_mode(AvCullMode mode) {
    u32 genMode;

    if (av_disp_hw_cull_mode != mode) {
        av_disp_hw_cull_mode = mode;
        genMode = (gx->genMode & 0xFFFF3FFF) | (mode << 14);
        gx->genMode = genMode;
        av_disp_write_bp_reg(genMode);
    }
}

void av_disp_init_model_archive(AvModelArchive *archive, AvModelFile *file, AvTextureList *textures) {
    AvModel *model;
    u32 total = 0;
    u32 i;
    u8 *objects;

    archive->count = file->count;
    archive->models = (AvModel *)((u8 *)file + file->modelOffset);
    archive->entries = file->entries;
    archive->names = (char *)&archive->entries[file->count];
    archive->flags = 0;
    archive->textureObjects = 0;
    for (i = 0; i < archive->count; i++) {
        AvModelEntry *model_entry = &archive->entries[i];
        if (model_entry->model == (void *)-1) {
            model_entry->model = 0;
            model_entry->name = av_disp_str_invalid_model;
        } else {
            model = (AvModel *)((u8 *)archive->models + (uintptr_t)model_entry->model);
            model_entry->model = model;
            model_entry->name = archive->names + (uintptr_t)model_entry->name;
            total += model->textureCount;
        }
    }
    if (textures != 0 && total != 0) {
        archive->textureObjects = av_load_alloc(total * sizeof(GXTexObj));
    } else {
        total = 0;
    }
    objects = archive->textureObjects;
    for (i = 0; i < archive->count; i++) {
        AvModelEntry *model_entry = &archive->entries[i];
        if (model_entry->model == 0) {
            continue;
        }
        av_disp_init_model(model_entry->model, textures, objects, model_entry->name);
        if (total) {
            objects += model_entry->model->textureCount * sizeof(GXTexObj);
        }
    }
}

char av_disp_str_not_skinning_model[] = "Warning: not skinning model.\n";
u32 av_disp_unused_word_table[21] = {1, 1, 1, 1, 1, 1, 1, 1, 1, 3, 3, 1, 1, 2, 2, 2, 2, 2, 2, 2, 2};

u8 *av_disp_init_model(AvModel *model, AvTextureList *list, u8 *objects, char *name) {
    AvTexture *textures = (AvTexture *)(model + 1);
    AvMaterial *material;
    s32 reset = 0;
    s32 i;

    if (list == 0) {
        s32 external = 0;

        for (i = 0; i < model->textureCount; i++) {
            if (textures[i].flags & AV_TEX_EXTERNAL) {
                external++;
            }
        }
        if (external != model->textureCount) {
            reset = 1;
            model->textureCount = 0;
        }
    }
    if (model->textureCount != 0) {
        if (objects != 0) {
            model->textureObjects = objects;
            objects += model->textureCount * sizeof(GXTexObj);
        } else {
            model->textureObjects = av_load_alloc(model->textureCount * sizeof(GXTexObj));
        }
        if (model->textureObjects == 0) {
            OSReport("Error <%s>\n", name);
            OSPanic("avdisp.c", VERSION_SELECT(2411, 2424, 2411), "not enough texobj memory.");
        }
    } else {
        model->textureObjects = 0;
    }
    for (i = 0; i < model->textureCount; i++) {
        textures[i].object = (GXTexObj *)model->textureObjects + i;
        av_support_init_layer_texture(&textures[i], list);
        if ((textures[i].flags & AV_TEX_EXTERNAL) == 0 && textures[i].object == 0) {
            OSReport("Warning: texture init : model <%s> use texno <%d> in tpl invalid.\n", name, textures[i].index);
        }
    }
    material = (AvMaterial *)((u8 *)model + model->materialOffset);
    if (model->flags & AV_MODEL_CPU_VERTICES) {
        ((AvSkinList *)material)->flags = model->flags;
        material = (AvMaterial *)((AvSkinList *)material + 1);
    }
    for (i = 0; i < model->opaqueCount + model->translucentCount; i++) {
        if (reset) {
            material->textureCount = 0;
        }
        if (model->flags & AV_MODEL_CPU_VERTICES) {
            AvMaterial *current = material++;

            if (current->vertexAttributes & 0x800) {
                current->flags |= AV_MAT_VERTEX_COLOR;
            }
            if (current->textureCount == 0) {
                current->flags |= AV_MAT_UNTEXTURED;
            }
        } else {
            if (material->vertexAttributes & 0x800) {
                material->flags |= AV_MAT_VERTEX_COLOR;
            }
            if (material->textureCount == 0) {
                material->flags |= AV_MAT_UNTEXTURED;
            }
            material = NextMaterial(material);
        }
    }
    return objects;
}
