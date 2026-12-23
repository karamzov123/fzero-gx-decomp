/* Model display: matrix palettes, display-list drawing and model archives. */
#include "types.h"
#include "dolphin/gx/GXFunc.h"
#include "dolphin/os/OSArena.h"
#include "dol/gxutil.h"
#include "dol/mathutil.h"
#include "dolphin/os/OSError.h"
#include "version.h"
#include "dolphin/hw_regs.h"
#ifndef __MWERKS__
#include "dolphin/gx.h" /* GXWGFifo, for the C forms of the asm kernels */
#endif
#include "game/vec3.h"
#include "dol/av_material.h"
#include "dol/av_model_archive.h"
#include "dol/gx_state_cache.h"

#if VERSION == VERSION_PAL
/* The PAL build waits for the write-gather pipe to drain around FIFO work. */
extern u32 PPCMfwpar(void);
#define WAIT_GATHER_PIPE() \
    while (PPCMfwpar() & 1) { \
    }
#else
#define WAIT_GATHER_PIPE()
#endif

/* Model archive as stored: counts and offsets that fn_80078DA8 turns into pointers. */
typedef struct AvModelFile {
    u32 count;
    u32 modelOffset;
    AvModelEntry entries[1];
} AvModelFile;

typedef struct AvSkinList {
    u32 unk_0;
    u32 unk_4;
    u32 vertexOffset;
    u32 listOffset;
    u8 pad_10[0xC];
    u32 flags;
} AvSkinList;

typedef struct AvTextureFileEntry {
    u32 flags;
    u32 unk_4;
    u16 width;
    u16 height;
    u16 maxLod;
    u16 unk_E;
} AvTextureFileEntry;

typedef struct AvTextureFile {
    u32 count;
    AvTextureFileEntry *entries;
} AvTextureFile;

typedef struct AvTextureList AvTextureList;

typedef struct AvDrawCall {
    u32 unk_0;
    AvMaterial *material;
    AvTexture *textures;
    u32 unk_C[11];
} AvDrawCall;

/* GXCullMode values. */
typedef enum AvCullMode {
    AV_CULL_NONE,
    AV_CULL_FRONT,
    AV_CULL_BACK,
    AV_CULL_ALL
} AvCullMode;

typedef s32 (*AvDrawCallback)(AvDrawCall *call);
typedef f32 AvMtx[3][4];

char *lbl_801A6628 = "Invalid Model";

AvMtx *lbl_801A6DA8;
AvMtx **lbl_801A6DA4;
s32 lbl_801A6DA0;
AvCullMode lbl_801A6D9C;
u32 lbl_801A6D98;
s32 lbl_801A6D94;
AvDrawCallback lbl_801A6D90;

#include "mathutil_data.h"

extern u32 GXGetTexBufferSize(u16 width, u16 height, u32 format, u8 mipmap, u8 max_lod);
extern void GXSetCurrentMtx(u32 id);
extern void GXResetWriteGatherPipe(void);
extern void __GXSetDirtyState(void);
extern void fn_80070D94(void);
extern void fn_80070E00(void);
extern void *fn_80071794(u32 size);
extern u32 fn_800717BC(u32 width, u32 height);
extern void fn_80071C04(AvTexture *texture, AvTextureList *list);
extern void fn_800723B8(void *list, u32 size);
extern u32 fn_800723D8(void);
extern u32 fn_80072404(u32 attributes, s32 direct);
extern void fn_8007264C(u32 format, s32 attr, s32 count, s32 type, u8 fractionalBits);
extern void fn_80074A8C(f32, f32, f32, f32);
extern void fn_80074BC4(f32, f32, f32, f32);
extern void fn_80075240(void);
extern void fn_800756B0(AvModel *model, AvMaterial *material);
extern void fn_80075908(AvMaterial *material, AvTexture *textures);
extern void lbl_8006DFFC(void *, void *, void *);
extern void u_gxutil_upload_some_mtx(void *matrix, s32 id);

extern u32 *const gx; /* the GX library context */

void fn_80077848(void);
#ifdef __MWERKS__
asm void fn_80078538(void *skin);
#else
void fn_80078538(void *skin);
#endif
void fn_800786B0(AvModel *model, AvSkinList *skin, AvTexture *textures);
void fn_80078768(AvModel *model, AvSkinList *skin, AvTexture *textures, s32 opaque);
#ifdef __MWERKS__
asm void fn_80078884(u32 attributes, void *vertices, void *list, u32 count);
asm void fn_80078944(u32 attributes, void *vertices, void *list, u32 count);
#else
void fn_80078884(u32 attributes, void *vertices, void *list, u32 count);
void fn_80078944(u32 attributes, void *vertices, void *list, u32 count);
#endif
AvMaterial *fn_800789D8(AvModel *model, AvMaterial *material, AvTexture *textures);
void fn_80078BC4(u8 *matrices);
void fn_80078C28(AvModel *model);
void fn_80078CDC(s32 skinned);
void fn_80078D60(AvCullMode mode);
u8 *fn_80078F0C(AvModel *model, AvTextureList *textures, u8 *objects, char *name);

void fn_800777D4(void) {
    fn_80072778();
    lbl_8019F130[3] = 1.0f;
    fn_80074A8C(1.0f, 1.0f, 1.0f, 1.0f);
    fn_80074BC4(0.0f, 0.0f, 0.0f, 0.0f);
    lbl_801A6D90 = 0;
    lbl_801A6D98 = 0;
    lbl_801A6D94 = 0;
    fn_80075240();
    fn_80077848();
    fn_80070E00();
    fn_80070D94();
}

void fn_80077848(void) {
    lbl_801A6DA8 = 0;
    lbl_801A6DA4 = 0;
    lbl_801A6DA0 = 0;
}

AvMtx **fn_8007785C(u32 count, s32 useArena) {
    u32 i;
    u8 *top;

    if (useArena != 0) {
        top = OSGetArenaHi();
        top -= (count * 48) & ~0x1F;
        lbl_801A6DA8 = (AvMtx *)top;
        top -= (count * 4) & ~0x1F;
        lbl_801A6DA4 = (AvMtx **)top;
        lbl_801A6DA0 = 0;
        OSSetArenaHi(lbl_801A6DA4);
    } else {
        lbl_801A6DA8 = fn_80071794(count * 48);
        lbl_801A6DA4 = fn_80071794(count * 4);
        lbl_801A6DA0 = 1;
        for (i = 0; i < count; i++) {
            lbl_801A6DA4[i] = &lbl_801A6DA8[i];
        }
    }
    return lbl_801A6DA4;
}

AvMtx **fn_80077A18(void) {
    return lbl_801A6DA4;
}

AvMtx *fn_80077A20(AvModel *model, AvMtx **table) {
    AvMtx *entry = (AvMtx *)((AvTexture *)(model + 1) + model->textureCount);
    AvMtx *result = entry;
    u8 i;

    if (table == 0) {
        table = lbl_801A6DA4;
        for (i = 0; i < model->matrixCount; i++) {
            *table = entry;
            entry++;
            table++;
        }
    } else {
        for (i = 0; i < model->matrixCount; i++) {
            lbl_8006DD14(entry, *table);
            entry++;
            table++;
        }
    }
    return result;
}

u32 fn_80077AD0(AvModel *model, AvMtx *matrices) {
    s32 i;

    for (i = 0; i < model->matrixCount; i++) {
        lbl_801A6DA4[i] = matrices;
        matrices++;
    }
    return model->matrixCount;
}

void fn_80077B04(f32 alpha) {
    lbl_8019F130[3] = alpha;
}

void *fn_80077B14(AvModel *model) {
    u8 *data = (u8 *)model + model->materialOffset;
    u8 *result = data;

    if (model->flags & 0x18) {
        result += ((AvSkinList *)data)->vertexOffset;
    } else {
        OSReport("Warning: not effective model.\n");
        result = 0;
    }
    return result;
}

void *fn_80077B64(AvModel *model) {
    u8 *result = (u8 *)model;

    if (model->flags & 0x18) {
        result += model->materialOffset;
    } else {
        OSReport("Warning: not effective model.\n");
        result = 0;
    }
    return result;
}

AvDrawCallback fn_80077BAC(AvDrawCallback callback) {
    AvDrawCallback previous = lbl_801A6D90;

    lbl_801A6D90 = callback;
    return previous;
}

void fn_80077BBC(s32 flip) {
    u32 mode = 0;

    if (flip) {
        mode = 3;
    }
    lbl_801A6D98 = mode;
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
        u32 a = ((u32 *)next)[2];
        u32 b = ((u32 *)next)[3];

        next += 32;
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
        u32 size = fn_80072404(material->vertexAttributes, 0);

        if (model->flags & 0x18) {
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

u32 fn_80077BD4(AvModelArchive *archive) {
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

u32 fn_80077D40(AvTextureFile *file) {
    u32 i;
    u32 total = 0;
    u32 maxLod;
    AvTextureFileEntry *entry;

    for (i = 0; i < file->count; i++) {
        entry = &file->entries[i];
        if ((entry->flags & 0x100) == 0) {
            maxLod = fn_800717BC(entry->width, entry->height);
            if (maxLod == -1) {
                maxLod = 0;
            }
            if (entry->maxLod != -1 && entry->maxLod < maxLod) {
                maxLod = entry->maxLod;
            }
            total += GXGetTexBufferSize(entry->width, entry->height, entry->flags & 0x1F, maxLod != 0, maxLod);
        }
    }
    return total;
}

void fn_80077E0C(AvModel *model) {
    AvMaterial *material = (AvMaterial *)((u8 *)model + model->materialOffset);
    AvTexture *textures = (AvTexture *)(model + 1);
    s32 mode = lbl_801A6D38->cullMode;

    if (mode != 0) {
        mode ^= 3;
    }
    lbl_801A6D9C = mode;
    if (lbl_801A6D90 == 0) {
        fn_800756B0(model, material);
    }
    fn_80075908(material, textures);
}

static inline void BeginModel(AvModel *model, AvMaterial *material) {
    s32 mode = lbl_801A6D38->cullMode;

    if (mode != 0) {
        mode ^= 3;
    }
    lbl_801A6D9C = mode;
    if (model->flags & 4) {
        fn_80078C28(model);
    } else if ((model->flags & 8) && !(model->flags & 0x40)) {
        fn_80078538(material);
    }
}

static inline void EndModel(AvModel *model) {
    model->flags &= ~0x60;
    fn_80078CDC((model->flags >> 2) & 1);
}

void fn_80077E7C(AvModel *model) {
    AvMaterial *material = (AvMaterial *)((u8 *)model + model->materialOffset);
    AvTexture *textures = (AvTexture *)(model + 1);
    s32 i;

    BeginModel(model, material);
    lbl_801A6D94 = 1;
    if (model->flags & 0x18) {
        fn_800786B0(model, (AvSkinList *)material, textures);
    } else {
        for (i = 0; i < model->opaqueCount + model->translucentCount; i++) {
            material = fn_800789D8(model, material, textures);
        }
    }
    lbl_801A6D94 = 0;
    EndModel(model);
}

void fn_80077F8C(AvModel *model) {
    AvMaterial *material = (AvMaterial *)((u8 *)model + model->materialOffset);
    AvTexture *textures = (AvTexture *)(model + 1);
    s32 i;

    BeginModel(model, material);
    if (lbl_801A6D90 == 0) {
        fn_800756B0(model, material);
    }
    if (model->flags & 0x18) {
        fn_800786B0(model, (AvSkinList *)material, textures);
    } else {
        for (i = 0; i < model->opaqueCount + model->translucentCount; i++) {
            material = fn_800789D8(model, material, textures);
        }
    }
    EndModel(model);
}

void fn_800780A4(AvModel *model) {
    AvMaterial *material = (AvMaterial *)((u8 *)model + model->materialOffset);
    AvTexture *textures = (AvTexture *)(model + 1);
    s32 i;

    BeginModel(model, material);
    if (lbl_801A6D90 == 0) {
        fn_800756B0(model, material);
    }
    if (model->flags & 0x18) {
        fn_80078768(model, (AvSkinList *)material, textures, 1);
    } else {
        for (i = 0; i < model->opaqueCount; i++) {
            material = fn_800789D8(model, material, textures);
        }
    }
    EndModel(model);
}

void fn_800781B8(AvModel *model) {
    AvMaterial *material = (AvMaterial *)((u8 *)model + model->materialOffset);
    AvTexture *textures = (AvTexture *)(model + 1);
    s32 i;

    BeginModel(model, material);
    if (lbl_801A6D90 == 0) {
        fn_800756B0(model, material);
    }
    if (model->flags & 0x18) {
        fn_80078768(model, (AvSkinList *)material, textures, 0);
    } else {
        for (i = 0; i < model->opaqueCount; i++) {
            material = NextMaterial(material);
        }
        for (i = 0; i < model->translucentCount; i++) {
            material = fn_800789D8(model, material, textures);
        }
    }
    EndModel(model);
}

/* Sets a material up, or asks the draw callback to; returns whether to draw it. */
static inline u8 BeginMaterial(AvMaterial *material, AvTexture *textures) {
    AvDrawCall call;

    if (lbl_801A6D90 != 0) {
        call.material = material;
        call.textures = textures;
        return lbl_801A6D90(&call);
    }
    if (lbl_801A6D94 == 0) {
        fn_80075908(material, textures);
    }
    return 1;
}

#ifdef __MWERKS__
asm void fn_80078344(void *list, u32 size) {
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
void fn_80078344(void *list, u32 size) {
    GXWGFifo.u8 = 0x40;
    GXWGFifo.u32 = (u32)(uintptr_t)list;
    GXWGFifo.u32 = size;
}
#endif

u8 *fn_80078360(AvMaterial *material, AvTexture *textures, AvSkinList *skin, u8 *list, AvModel *model) {
    s32 i;
    AvCullMode mode;
    void *vertices = (u8 *)skin + skin->vertexOffset;

    mode = (material->flags & 2) ? AV_CULL_NONE : (AvCullMode)(lbl_801A6D98 ^ 2);
    fn_8007245C(material->vertexAttributes);
    if (BeginMaterial(material, textures)) {
        WAIT_GATHER_PIPE();
        __GXSetDirtyState();
        WAIT_GATHER_PIPE();
        for (i = 0; i < 2; i++) {
            if (material->lists & (1 << i)) {
                fn_80078D60(mode);
                if (model->flags & 0x40) {
                    fn_80078344(material->skinnedList[i], material->skinnedSize[i]);
                } else {
                    if (model->flags & 0x20) {
                        material->skinnedList[i] = (void *)(((uintptr_t)model->skinnedEnd + 31) & ~0x1F);
                        fn_800723B8(material->skinnedList[i], 0x80000);
                        GXResetWriteGatherPipe();
                    }
                    if (skin->flags & 1) {
                        fn_80078944(material->vertexAttributes, vertices, list, material->listSize[i]);
                        list += material->listSize[i] * 2;
                    } else {
                        fn_80078884(material->vertexAttributes, vertices, list, material->listSize[i]);
                        list += material->listSize[i] * 4;
                    }
                    if (model->flags & 0x20) {
                        material->skinnedSize[i] = fn_800723D8();
                        fn_80078344(material->skinnedList[i], material->skinnedSize[i]);
                        model->skinnedEnd = (u8 *)material->skinnedList[i] + material->skinnedSize[i];
                        model->skinnedSize += material->skinnedSize[i];
                    }
                }
            }
            if (mode != 0) {
                mode = lbl_801A6D98 ^ 1;
            }
        }
    }
    return list;
}

#ifdef __MWERKS__
asm void fn_80078538(void *skin) {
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
    lis r6, lbl_801A6DA4@h
    ori r6, r6, lbl_801A6DA4@l
    lwz r6, 0x0(r6)
    lwz r7, 0x0(r3)
    li r8, 0x20
    dcbt r0, r5
L_80078584:
    mfspr r0, 920
    extrwi. r0, r0, 4, 4
    bne L_80078584
    li r3, 0x0
L_80078594:
    addi r5, r5, 0x40
    dcbt r0, r5
    lbz r9, -0xc(r5)
    subf. r8, r9, r8
    mcrf cr5, cr0
    ps_sub f5, f5, f5
    ps_sub f7, f7, f7
    ps_mr f6, f5
    ps_sub f8, f8, f8
L_800785B8:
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
    bgt L_800785B8
    psq_st f5, -0x40(r5), 0, 0
    psq_st f6, -0x38(r5), 1, 0
    psq_st f7, -0x34(r5), 0, 0
    psq_st f8, -0x2c(r5), 1, 0
    bgt cr5, L_800786A4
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
L_800786A4:
    subic. r7, r7, 0x1
    bne L_80078594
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
    u8 unk_18[0x1C];
    u8 influences;
    u8 unk_35[0xB];
} HostSkinVertex;

/* Skins positions and normals on the CPU. The asm streams the sources through the locked cache by
   DMA. Positions are weighted; retail adds the rotated normals without the weight. */
void fn_80078538(void *skin) {
    HostSkin *header = skin;
    const HostSkinSource *src = (const HostSkinSource *)((u8 *)skin + header->sourceOffset);
    HostSkinVertex *out = (HostSkinVertex *)((u8 *)skin + header->vertexOffset);
    s32 count = header->count;

    do {
        s32 n = out->influences;
        f32 p[3] = {0.0f, 0.0f, 0.0f};
        f32 q[3] = {0.0f, 0.0f, 0.0f};
        s32 i;

        do {
            f32 (*m)[4] = (f32 (*)[4])lbl_801A6DA4[src->matrix];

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

void fn_800786B0(AvModel *model, AvSkinList *skin, AvTexture *textures) {
    AvMaterial *entry;
    u8 *list;
    s32 i;

    list = (u8 *)skin + skin->listOffset;
    entry = (AvMaterial *)(skin + 1);
    GXInvalidateVtxCache();
    for (i = 0; i < model->opaqueCount; i++) {
        list = fn_80078360(entry, textures, skin, list, model);
        entry++;
    }
    for (i = 0; i < model->translucentCount; i++) {
        list = fn_80078360(entry, textures, skin, list, model);
        entry++;
    }
}

void fn_80078768(AvModel *model, AvSkinList *skin, AvTexture *textures, s32 opaque) {
    AvMaterial *entry;
    u8 *list;
    s32 i;

    list = (u8 *)skin + skin->listOffset;
    entry = (AvMaterial *)(skin + 1);
    GXInvalidateVtxCache();
    if (opaque) {
        for (i = 0; i < model->opaqueCount; i++) {
            list = fn_80078360(entry, textures, skin, list, model);
            entry++;
        }
        return;
    }
    for (i = 0; i < model->opaqueCount; i++) {
        entry++;
    }
    for (i = 0; i < model->translucentCount; i++) {
        list = fn_80078360(entry, textures, skin, list, model);
        entry++;
    }
}

#ifdef __MWERKS__
asm void fn_80078884(u32 attributes, void *vertices, void *list, u32 count) {
    nofralloc
    lis r9, 0xcc00
    ori r9, r9, 0x8000
L_8007888C:
    lwz r7, 0x0(r5)
    addi r8, r7, 0x1
    li r10, 0x98
    stb r10, 0x0(r9)
    sth r7, 0x0(r9)
    lwzu r11, 0x4(r5)
    dcbt r4, r11
    add r0, r4, r11
L_800788AC:
    lwzu r11, 0x4(r5)
    mr r10, r0
    subic. r7, r7, 0x1
    ble L_800788C4
    dcbt r4, r11
    add r0, r4, r11
L_800788C4:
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
    beq+ cr5, L_80078910
    lwz r11, 0x30(r10)
    stw r11, 0x0(r9)
L_80078910:
    beq cr6, L_8007891C
    psq_l f0, 0x18(r10), 0, 0
    psq_st f0, 0x0(r9), 0, 0
L_8007891C:
    beq+ cr7, L_80078928
    psq_l f1, 0x20(r10), 0, 0
    psq_st f1, 0x0(r9), 0, 0
L_80078928:
    beq+ L_80078934
    psq_l f2, 0x28(r10), 0, 0
    psq_st f2, 0x0(r9), 0, 0
L_80078934:
    bgt cr1, L_800788AC
    subf. r6, r8, r6
    bgt L_8007888C
    blr
}
#else
/* Draws triangle strips of skinned vertices: a vertex count, then byte offsets. */
void fn_80078884(u32 attributes, void *vertices, void *list, u32 count) {
    const u32 *in = list;
    s32 left = count;

    do {
        s32 n = *in++;

        left -= n + 1;
        GXWGFifo.u8 = 0x98;
        GXWGFifo.u16 = n;
        do {
            const f32 *v = (const f32 *)((u8 *)vertices + *in++);
            s32 i;

            for (i = 0; i < 6; i++) GXWGFifo.f32 = v[i];
            if (attributes & 0x800) GXWGFifo.u32 = *(const u32 *)&v[12];
            for (i = 0; i < 3; i++) {
                if (attributes & (0x2000 << i)) {
                    GXWGFifo.f32 = v[6 + 2 * i];
                    GXWGFifo.f32 = v[7 + 2 * i];
                }
            }
        } while (--n > 0);
    } while (left > 0);
}
#endif

#ifdef __MWERKS__
asm void fn_80078944(u32 attributes, void *vertices, void *list, u32 count) {
    nofralloc
    lis r9, 0xcc00
    ori r9, r9, 0x8000
    subi r5, r5, 0x2
L_80078950:
    lhzu r7, 0x2(r5)
    addi r8, r7, 0x1
    li r10, 0x99
    stb r10, 0x0(r9)
    sth r7, 0x0(r9)
L_80078964:
    lhzu r11, 0x2(r5)
    add r10, r4, r11
    lwz r12, 0x0(r10)
    stw r12, 0x0(r9)
    lwz r12, 0x4(r10)
    stw r12, 0x0(r9)
    lwz r12, 0x8(r10)
    stw r12, 0x0(r9)
    extrwi. r12, r3, 1, 19
    beq+ L_80078994
    lwz r11, 0x30(r10)
    stw r11, 0x0(r9)
L_80078994:
    extrwi. r12, r3, 1, 18
    beq L_800789A4
    lwz r11, 0xc(r10)
    stw r11, 0x0(r9)
L_800789A4:
    extrwi. r12, r3, 1, 17
    beq L_800789B4
    lwz r11, 0x10(r10)
    stw r11, 0x0(r9)
L_800789B4:
    extrwi. r12, r3, 1, 16
    beq L_800789C4
    lwz r11, 0x14(r10)
    stw r11, 0x0(r9)
L_800789C4:
    subic. r7, r7, 0x1
    bgt L_80078964
    subf. r6, r8, r6
    bgt L_80078950
    blr
}
#else
/* The same with 16-bit counts and offsets, positions only and packed texture coordinates. */
void fn_80078944(u32 attributes, void *vertices, void *list, u32 count) {
    const u16 *in = list;
    s32 left = count;

    do {
        s32 n = *in++;

        left -= n + 1;
        GXWGFifo.u8 = 0x99;
        GXWGFifo.u16 = n;
        do {
            const u32 *v = (const u32 *)((u8 *)vertices + *in++);
            s32 i;

            for (i = 0; i < 3; i++) GXWGFifo.u32 = v[i];
            if (attributes & 0x1000) GXWGFifo.u32 = v[12];
            for (i = 0; i < 3; i++) {
                if (attributes & (0x2000 << i)) GXWGFifo.u32 = v[3 + i];
            }
        } while (--n > 0);
    } while (left > 0);
}
#endif

AvMaterial *fn_800789D8(AvModel *model, AvMaterial *material, AvTexture *textures) {
    u8 *next;
    s32 i;
    AvCullMode mode;
    u8 *sizes;

    mode = (material->flags & 2) ? AV_CULL_NONE : (AvCullMode)(lbl_801A6D98 ^ 2);
    if (model->flags & 4) {
        fn_80078BC4(material->matrices);
    }
    fn_8007245C(material->vertexAttributes);
    next = (u8 *)(material + 1);
    if (BeginMaterial(material, textures)) {
        WAIT_GATHER_PIPE();
        __GXSetDirtyState();
        WAIT_GATHER_PIPE();
        for (i = 0; i < 2; i++) {
            if (material->lists & (1 << i)) {
                WAIT_GATHER_PIPE();
                fn_80078D60(mode);
                WAIT_GATHER_PIPE();
                fn_80078344(next, material->listSize[i]);
                WAIT_GATHER_PIPE();
                next += material->listSize[i];
            }
            if (mode != 0) {
                mode = lbl_801A6D98 ^ 1;
            }
        }
        if (material->lists & 0xC) {
            fn_80078BC4(next);
            sizes = next;
            next += 32;
            for (i = 0; i < 2; i++) {
                WAIT_GATHER_PIPE();
                if (i == 0) {
                    fn_80078D60(lbl_801A6D98 ^ 2);
                } else {
                    fn_80078D60(lbl_801A6D98 ^ 1);
                }
                WAIT_GATHER_PIPE();
                fn_80078344(next, ((u32 *)sizes)[2 + i]);
                WAIT_GATHER_PIPE();
                next += ((u32 *)sizes)[2 + i];
            }
        }
    } else {
        return NextMaterial(material);
    }
    return (AvMaterial *)next;
}

static inline void UploadMatrices(u8 *matrices) {
    s32 i;

    for (i = 0; i < 8; i++) {
        if ((s32)matrices[i] != 0xFF) {
            u_gxutil_upload_some_mtx(&lbl_801A6DA8[matrices[i]], i + 1);
        }
    }
}

void fn_80078BC4(u8 *matrices) {
    UploadMatrices(matrices);
}

void fn_80078C28(AvModel *model) {
    u32 i;

    for (i = 0; i < model->matrixCount; i++) {
        lbl_8006DFFC(lbl_801A6D00->mtxA, lbl_801A6DA4[i], &lbl_801A6DA8[i]);
    }
    UploadMatrices(model->matrices);
}

void fn_80078CDC(s32 skinned) {
    s32 mode;

    if (skinned) {
        GXSetCurrentMtx(0);
    }
    lbl_8019F130[3] = 1.0f;
    mode = lbl_801A6D9C;
    if (mode != 0) {
        mode ^= 3;
    }
    lbl_801A6D38->cullMode = mode;
    fn_8007264C(0, 10, 0, 4, 0);
}

#ifdef __MWERKS__
asm void func_8008D6BC(u32 value) {
    nofralloc
    lis r5, 0xcc00
    li r4, 0x61
    ori r5, r5, 0x8000
    stb r4, 0x0(r5)
    stw r3, 0x0(r5)
    blr
}
#else
void func_8008D6BC(u32 value) { (void)value; }
#endif

void fn_80078D60(AvCullMode mode) {
    u32 genMode;

    if (lbl_801A6D9C != mode) {
        lbl_801A6D9C = mode;
        genMode = (gx[0x204 / 4] & 0xFFFF3FFF) | (mode << 14);
        gx[0x204 / 4] = genMode;
        func_8008D6BC(genMode);
    }
}

void fn_80078DA8(AvModelArchive *archive, AvModelFile *file, AvTextureList *textures) {
    AvModel *model;
    u32 total = 0;
    u32 i;
    u8 *objects;

    archive->count = file->count;
    archive->models = (u8 *)file + file->modelOffset;
    archive->entries = file->entries;
    archive->names = (char *)&archive->entries[file->count];
    archive->flags = 0;
    archive->textureObjects = 0;
    for (i = 0; i < archive->count; i++) {
        AvModelEntry *entry = &archive->entries[i];
        if ((u32)entry->model == 0xFFFFFFFF) {
            entry->model = 0;
            entry->name = lbl_801A6628;
        } else {
            model = (AvModel *)(archive->models + (uintptr_t)entry->model);
            entry->model = model;
            entry->name = archive->names + (uintptr_t)entry->name;
            total += model->textureCount;
        }
    }
    if (textures != 0 && total != 0) {
        archive->textureObjects = fn_80071794(total * 32);
    } else {
        total = 0;
    }
    objects = archive->textureObjects;
    for (i = 0; i < archive->count; i++) {
        AvModelEntry *entry = &archive->entries[i];
        if (entry->model == 0) {
            continue;
        }
        fn_80078F0C(entry->model, textures, objects, entry->name);
        if (total) {
            objects += entry->model->textureCount * 32;
        }
    }
}

char lbl_8015AD68[] = "Warning: not skinning model.\n";
u32 lbl_8015AD88[21] = {1, 1, 1, 1, 1, 1, 1, 1, 1, 3, 3, 1, 1, 2, 2, 2, 2, 2, 2, 2, 2};

u8 *fn_80078F0C(AvModel *model, AvTextureList *list, u8 *objects, char *name) {
    AvTexture *textures = (AvTexture *)(model + 1);
    AvMaterial *material;
    s32 reset = 0;
    s32 i;

    if (list == 0) {
        s32 external = 0;

        for (i = 0; i < model->textureCount; i++) {
            if (textures[i].flags & 0x200000) {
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
            objects += model->textureCount * 32;
        } else {
            model->textureObjects = fn_80071794(model->textureCount * 32);
        }
        if (model->textureObjects == 0) {
            OSReport("Error <%s>\n", name);
            OSPanic("avdisp.c", VERSION_SELECT(2411, 2424, 2411), "not enough texobj memory.");
        }
    } else {
        model->textureObjects = 0;
    }
    for (i = 0; i < model->textureCount; i++) {
        textures[i].object = (u8 *)model->textureObjects + i * 32;
        fn_80071C04(&textures[i], list);
        if ((textures[i].flags & 0x200000) == 0 && textures[i].object == 0) {
            OSReport("Warning: texture init : model <%s> use texno <%d> in tpl invalid.\n", name, textures[i].index);
        }
    }
    material = (AvMaterial *)((u8 *)model + model->materialOffset);
    if (model->flags & 0x18) {
        ((AvSkinList *)material)->flags = model->flags;
        material = (AvMaterial *)((AvSkinList *)material + 1);
    }
    for (i = 0; i < model->opaqueCount + model->translucentCount; i++) {
        if (reset) {
            material->textureCount = 0;
        }
        if (model->flags & 0x18) {
            AvMaterial *current = material++;

            if (current->vertexAttributes & 0x800) {
                current->flags |= 0x100;
            }
            if (current->textureCount == 0) {
                current->flags |= 0x80;
            }
        } else {
            if (material->vertexAttributes & 0x800) {
                material->flags |= 0x100;
            }
            if (material->textureCount == 0) {
                material->flags |= 0x80;
            }
            material = NextMaterial(material);
        }
    }
    return objects;
}
