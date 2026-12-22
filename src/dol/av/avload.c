#include "dol/av_model_archive.h"
#include "msl/string.h"
#include "dolphin/os/OSCache.h"
#include "msl/stdio.h"
#include "dolphin/os/OSError.h"
#include "types.h"

typedef struct GXTexObj {
    u32 dummy[8];
} GXTexObj;

typedef struct Layer {
    u32 unk_0;
    u16 unk_4;
    s8 unk_6;
    u8 unk_7;
    GXTexObj *unk_8;
    u8 unk_C[8];
    void *unk_14;
} Layer;

typedef struct TexHeader {
    u32 unk_0;
    u32 unk_4;
    u16 unk_8;
    u16 unk_A;
    u16 unk_C;
} TexHeader;

typedef struct TexFile {
    u32 unk_0;
    u32 unk_4;
    u8 *unk_8;
} TexFile;

typedef void (*AvloadFreeFn)(void *);

uintptr_t lbl_801A6D24;
uintptr_t lbl_801A6D20;
uintptr_t lbl_801A6D1C;
uintptr_t lbl_801A6D18;
uintptr_t lbl_801A6D14;
uintptr_t lbl_801A6D10;
uintptr_t lbl_801A6D0C;
AvloadFreeFn lbl_801A6D08;

extern u32 ARGetDMAStatus(void);
extern void ARStartDMA(u32, void *, u32, u32);
extern void fn_80071C04(void *, uintptr_t);
extern void GXInitTexObj(GXTexObj *, void *, u16, u16, s32, s32, s32, u8);
extern void GXInitTexObjLOD(GXTexObj *, s32, s32, f32, f32, f32, u8, u8, s32);

void fn_8007174C(uintptr_t arg0, uintptr_t arg1);
u32 fn_800717BC(u32 arg0, u32 arg1);
void fn_800718BC(Layer *layer, TexHeader *tex, TexFile *file);

struct fn_80070D60_Arg0 {
    u32 unk_0;
    u32 unk_4;
    u32 unk_8;
    u32 unk_C;
    u32 unk_10;
    u32 unk_14;
};

void fn_80070D60(struct fn_80070D60_Arg0 *arg0) {
    lbl_801A6D24 = arg0->unk_0;
    lbl_801A6D20 = arg0->unk_4;
    lbl_801A6D1C = arg0->unk_8;
    lbl_801A6D18 = arg0->unk_C;
    lbl_801A6D14 = arg0->unk_10;
    lbl_801A6D10 = arg0->unk_14;
}

extern void fn_80071CB4(void);
extern void fn_80071CC0(void);
extern void fn_80071CE0(void);
extern void fn_80071CE8(void);
extern void fn_80071D0C(void);
extern void fn_80071D2C(void);

void fn_80070D94(void) {
    lbl_801A6D24 = (uintptr_t)fn_80071CB4;
    lbl_801A6D20 = (uintptr_t)fn_80071CC0;
    lbl_801A6D1C = (uintptr_t)fn_80071CE0;
    lbl_801A6D18 = (uintptr_t)fn_80071CE8;
    lbl_801A6D14 = (uintptr_t)fn_80071D0C;
    lbl_801A6D10 = (uintptr_t)fn_80071D2C;
}

uintptr_t fn_80070DE0(uintptr_t arg0) {
    uintptr_t v0;
    v0 = lbl_801A6D0C;
    lbl_801A6D0C = arg0;
    return v0;
}

uintptr_t fn_80070DF0(uintptr_t arg0) {
    uintptr_t v0;
    v0 = (uintptr_t)lbl_801A6D08;
    lbl_801A6D08 = (AvloadFreeFn)arg0;
    return v0;
}

extern void fn_80071C64(void);
extern void fn_80071C8C(void);

void fn_80070E00(void) {
    lbl_801A6D0C = (uintptr_t)fn_80071C64;
    lbl_801A6D08 = (AvloadFreeFn)fn_80071C8C;
}

typedef u32 (*fn_80070E1C_Fn0)(u32, u32);
typedef s32 (*fn_80070E1C_Fn1)(u32, u32);
typedef u32 (*fn_80070E1C_Fn2)(u32);
typedef u32 (*fn_80070E1C_Fn3)(u32);
typedef u32 (*fn_80070E1C_Fn4)(u32, u32, u32, u32);
typedef u32 (*fn_80070E1C_Fn5)(u32);
typedef u32 (*fn_80070E1C_Fn6)(u32);

extern uintptr_t fn_80078F0C(uintptr_t, uintptr_t, uintptr_t, uintptr_t);

u32 fn_80070E1C(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    u32 alloc;
    u32 size;
    u32 t0;

    t0 = ((fn_80070E1C_Fn0)lbl_801A6D24)(arg0, arg1);
    if (((fn_80070E1C_Fn1)lbl_801A6D20)(arg0, t0) == 0) {
        return 0;
    }
    size = ((fn_80070E1C_Fn2)lbl_801A6D1C)(t0);
    alloc = ((fn_80070E1C_Fn3)lbl_801A6D0C)((size + 31) & ~0x1F);
    if (alloc == 0) {
        fn_8007174C((uintptr_t)"alloc: <%s> not enough memory.", arg0);
    }
    ((fn_80070E1C_Fn4)lbl_801A6D18)(t0, alloc, size, 0);
    ((fn_80070E1C_Fn5)lbl_801A6D14)(t0);
    ((fn_80070E1C_Fn6)lbl_801A6D10)(t0);
    if (*(u32 *)alloc != 0x47434D46) {
        OSReport(("invalid model format<%s>\n"), arg0);
        return 0;
    }
    fn_80078F0C(alloc, arg1, 0, (uintptr_t)("Single Load Model"));
    return alloc;
}

AvModelArchive *fn_80070F44(const char *path, struct AvTextureList *textures) {
    void *file;
    s32 size;
    AvModelArchive *archive;
    s32 handle;

    handle = ((s32 (*)())(lbl_801A6D24))();
    if (((s32 (*)(const char *, s32))(lbl_801A6D20))(path, handle) == 0) {
        return NULL;
    }
    size = ((s32 (*)(s32))(lbl_801A6D1C))(handle);
    archive = (((void *(*)(s32))(lbl_801A6D0C))(((size + 0x1F) & 0xFFFFFFE0) + 0x20));
    if (archive == NULL) {
        fn_8007174C((uintptr_t)("alloc: <%s> not enough memory."), (uintptr_t)path);
    }
    file = ((u8 *)(archive) + 0x20);
    ((s32 (*)(s32, void *, s32, s32))(lbl_801A6D18))(handle, file, size, 0);
    ((s32 (*)(s32))(lbl_801A6D14))(handle);
    ((s32 (*)(s32))(lbl_801A6D10))(handle);
    fn_80078DA8(archive, file, textures);
    return archive;
}

void *fn_80071044(u32 address, u32 size, struct AvTextureList *textures) {
    s32 rounded_size;
    void *buffer;
    void *data;

    rounded_size = (size + 0x1f) & ~0x1f;
    buffer = ((void *(*)(u32))lbl_801A6D0C)(rounded_size + 0x20);
    if (buffer == 0) {
        fn_8007174C((uintptr_t)"alloc: <%s> not enough memory.", (uintptr_t)"from ARAM");
    }
    data = (u8 *)buffer + 0x20;
    DCInvalidateRange(data, rounded_size);
    while (ARGetDMAStatus() != 0) {
    }
    ARStartDMA(1, data, address, size);
    while (ARGetDMAStatus() != 0) {
    }
    fn_80078DA8(buffer, data, textures);
    return buffer;
}

AvModelArchive *fn_80071100(void *data, AvModelArchive *archive, struct AvTextureList *textures) {
    s32 allocated = 0;

    if (archive == NULL) {
        archive = ((void *(*)(u32))lbl_801A6D0C)(32);
        if (archive == NULL) {
            fn_8007174C((uintptr_t)"alloc: <%s> not enough memory.", (uintptr_t)"from MEMORY");
        }
        allocated = 1;
    }
    fn_80078DA8(archive, data, textures);
    if (!allocated) {
        archive->flags |= AV_MODEL_ARCHIVE_CALLER_STORAGE;
    }
    return archive;
}

struct fn_800711A8_Entry {
    u8 pad_00[0x24];
    void *field_24;
};

struct fn_800711A8_Arg0 {
    s32 count;
    u8 pad_04[4];
    struct fn_800711A8_Entry **entries;
    u8 pad_0C[4];
    u32 field_10;
    void *field_14;
};

void fn_800711A8(struct fn_800711A8_Arg0 *arg0) {
    struct fn_800711A8_Entry *entry;
    s32 offset;
    s32 i;

    offset = 0;
    i = 0;
    while (i < arg0->count) {
        entry = *(struct fn_800711A8_Entry **)((u8 *)arg0->entries + offset);
        if (arg0->field_14 == 0 && entry != 0) {
            void *p = entry->field_24;
            if (p != 0) {
                lbl_801A6D08(p);
            }
        }
        offset += 8;
        i += 1;
    }
    if (arg0->field_14 != 0) {
        lbl_801A6D08(arg0->field_14);
    }
    if (!(arg0->field_10 & 1)) {
        lbl_801A6D08(arg0);
    }
}

struct fn_80071268_Entry {
    void *unk_0;
    void *unk_4;
};

struct fn_80071268_Arg0 {
    s32 count;
    u8 pad_4[4];
    struct fn_80071268_Entry *entries;
};

void *fn_80071268(struct fn_80071268_Arg0 *arg0, u32 arg1) {
    u32 offset;
    s32 i;
    struct fn_80071268_Entry *entry;

    i = 0;
    offset = 0;
    while (i < arg0->count) {
        entry = (struct fn_80071268_Entry *)((u8 *)arg0->entries + offset);
        if (strstr((const char *)entry->unk_4, (const char *)arg1) != 0) {
            return entry->unk_0;
        }
        offset += 8;
        i += 1;
    }
    return 0;
}

struct fn_800712E4_Tbl {
    u16 key;
    u16 value;
};

struct fn_800712E4_Child {
    u32 flags;
    u16 key;
    u16 pad_06;
    u32 field_08;
    u8 pad_0C[0x14];
};

struct fn_800712E4_Entry {
    u8 pad_00[0x18];
    u16 count;
    u8 pad_1A[0xA];
    u32 field_24;
};

struct fn_800712E4_Arg0 {
    s32 count;
    u8 pad_04[4];
    struct fn_800712E4_Entry **entries;
};

struct fn_800712E4_Arg1 {
    u8 pad_00[4];
    u32 field_04;
};

void fn_800712E4(struct fn_800712E4_Arg0 *arg0, struct fn_800712E4_Arg1 *arg1,
                 struct fn_800712E4_Tbl *arg2) {
    struct fn_800712E4_Child *child;
    s32 inner;
    s32 offset;
    s32 i;
    s32 j;
    struct fn_800712E4_Entry *entry;
    struct fn_800712E4_Tbl *p;
    s32 idx;
    u16 v;

    i = 0;
    offset = 0;
    while (i < arg0->count) {
        entry = *(struct fn_800712E4_Entry **)((u8 *)arg0->entries + offset);
        if (entry != 0) {
            child = (struct fn_800712E4_Child *)((u8 *)entry + 0x40);
            j = 0;
            inner = 0;
            while (j < entry->count) {
                if (child->flags & 0x200000) {
                    v = child->key;
                    p = arg2;
                    idx = 0;
                    while (p->key != 0xFFFF) {
                        if (v == p->key) {
                            v = arg2[idx].value;
                            break;
                        }
                        p++;
                        idx++;
                    }
                    child->field_08 = entry->field_24 + inner;
                    fn_800718BC((Layer *)child, (TexHeader *)(arg1->field_04 + (v << 4)),
                                (TexFile *)arg1);
                }
                child++;
                inner += 0x20;
                j++;
            }
        }
        offset += 8;
        i++;
    }
}

struct fn_800713E0_Entry {
    u8 pad_0[0x18];
    u16 count;
};

struct fn_800713E0_Arg0 {
    s32 count;
    u8 pad_4[0x4];
    struct fn_800713E0_Entry **entries;
};

void fn_800713E0(struct fn_800713E0_Arg0 *arg0, uintptr_t arg1) {
    u8 *child;
    s32 offset;
    s32 i;
    s32 j;
    struct fn_800713E0_Entry *entry;

    i = 0;
    offset = 0;
    while (i < arg0->count) {
        entry = *(struct fn_800713E0_Entry **)((u8 *)arg0->entries + offset);
        if (entry != 0) {
            child = (u8 *)entry + 0x40;
            j = 0;
            while (j < entry->count) {
                fn_80071C04(child, arg1);
                child += 0x20;
                j++;
            }
        }
        offset += 8;
        i++;
    }
}

struct fn_80071470_E16_u32 { u32 unk_0; u8 pad_4[0xC]; };
struct fn_80071470_Arg0 {
    u8 pad_0[0x8];
    struct fn_80071470_E16_u32 unk_8[1];
};

uintptr_t fn_80071470(struct fn_80071470_Arg0 *arg0, u32 arg1) {
    return ((uintptr_t)arg0 + arg0->unk_8[arg1].unk_0);
}

struct AvTextureList *fn_80071484(const char *path) {
    s32 size;
    struct AvTextureList *list;
    s32 *file;
    s32 handle;

    handle = ((s32 (*)())(lbl_801A6D24))();
    if (((s32 (*)(const char *, s32))(lbl_801A6D20))(path, handle) == 0) {
        return NULL;
    }
    size = ((s32 (*)(s32))(lbl_801A6D1C))(handle);
    list = ((void *(*)(s32))(lbl_801A6D0C))(((size + 0x1F) & 0xFFFFFFE0) + 0x20);
    if (list == NULL) {
        fn_8007174C((uintptr_t)"alloc: tex:<%s> not enough memory.", (uintptr_t)path);
    }
    file = (void *)(((uintptr_t)list + 0x3F) & ~(uintptr_t)0x1F);
    ((s32 (*)(s32, void *, s32, s32))(lbl_801A6D18))(handle, file, size, 0);
    ((s32 (*)(s32))(lbl_801A6D14))(handle);
    ((s32 (*)(s32))(lbl_801A6D10))(handle);
    list->count = *file;
    list->entries = file + 1;
    list->file = file;
    list->flags = 0;
    return list;
}

struct AvTextureList *fn_800715A0(u32 address, u32 size) {
    u32 rounded = (size + 31) & ~31;
    struct AvTextureList *list;
    s32 *file;

    list = ((void *(*)(u32))lbl_801A6D0C)(rounded + 32);
    if (list == NULL) {
        fn_8007174C((uintptr_t)"alloc: tex:<%s> not enough memory.", (uintptr_t)"from ARAM");
    }
    file = (s32 *)(((uintptr_t)list + 63) & ~31);
    DCInvalidateRange(file, rounded);
    while (ARGetDMAStatus() != 0) {
    }
    ARStartDMA(1, file, address, size);
    while (ARGetDMAStatus() != 0) {
    }
    list->count = *file;
    list->entries = file + 1;
    list->file = file;
    list->flags = 0;
    return list;
}

struct AvTextureList *fn_80071678(s32 *file, struct AvTextureList *list) {
    s32 allocated = 0;

    if (list == NULL) {
        list = ((void *(*)(s32))lbl_801A6D0C)(0x20);
        if (list == NULL) {
            fn_8007174C((uintptr_t)"alloc: tex:<%s> not enough memory.", (uintptr_t)"from MEMORY");
        }
        allocated = 1;
    }
    list->count = *file;
    list->entries = file + 1;
    list->file = file;
    if (!allocated) {
        list->flags = AV_TEXTURE_LIST_CALLER_STORAGE;
    } else {
        list->flags = 0;
    }
    return list;
}

/* Builds the texture objects of a whole list. Nothing in this game calls it and the linker strips it.
 * REVIEW NOTE: inferred. Super Monkey Ball's version of this library (avdisp.c) has such a function here, between
 * its texture list loaders and the release routine, and it passes 0.0f and the byte LOD limit to GXInitTexObjLOD.
 * This file's literal pool opens with 0.0f and the unsigned conversion constant, ahead of fn_800718BC's 10.0f,
 * and no function left in it uses them in that order. The body is written from this file's own routines. */
GXTexObj *AvTextureListCreateTexObjs(struct AvTextureList *list) {
    TexHeader *tex = list->entries;
    GXTexObj *objs = ((void *(*)(u32))lbl_801A6D0C)(list->count * sizeof(GXTexObj));
    u8 max_lod;
    s32 i;

    for (i = 0; i < list->count; i++, tex++) {
        max_lod = fn_800717BC(tex->unk_8, tex->unk_A);
        if (max_lod == 0xFF) {
            max_lod = 0;
        }
        GXInitTexObj(&objs[i], (u8 *)list->file + tex->unk_4, tex->unk_8, tex->unk_A, tex->unk_0 & 0x1F, 1, 1,
                     max_lod != 0);
        GXInitTexObjLOD(&objs[i], max_lod != 0 ? 5 : 3, 1, 0.0f, max_lod, 0.0f, 0, 1, 0);
    }
    return objs;
}

void fn_80071718(struct AvTextureList *list) {
    if ((list->flags & AV_TEXTURE_LIST_CALLER_STORAGE) == 0) {
        lbl_801A6D08(list);
    }
}

void fn_8007174C(uintptr_t arg0, uintptr_t arg1) {
    char buf[1024];
    sprintf(buf, (const char *)arg0, arg1);
    OSPanic("avload.c", 498, buf);
}

void fn_80071794(u32 lab_unused0) {
    ((void (*)(void))lbl_801A6D0C)();
}

u32 fn_800717BC(u32 arg0, u32 arg1) {
    s32 i;
    s32 c0;
    s32 c1;
    s32 v;
    s32 n;
    c1 = 0;
    c0 = 0;
    for (i = 0; i < 10; i++) {
        if ((arg0 & (1u << i)) != 0) {
            c0++;
        }
        if ((arg1 & (1u << i)) != 0) {
            c1++;
        }
    }
    v = arg0;
    if (c0 > 1 || c1 > 1) {
        return -1;
    }
    if (v > (s32)arg1) {
        v = arg1;
    }
    n = 0;
    while (v > 4) {
        v = (v >> 1);
        n++;
    }
    return n;
}

/* fn_800717BC: MWCC inlines it here; -1 when a side is not a power of two */
static inline u32 mip_count(int w, int h) {
    s32 i;
    s32 c0;
    s32 c1;
    s32 n;

    c0 = c1 = 0;
    for (i = 0; i < 10; i++) {
        if ((w & (1 << i)) != 0) {
            c0++;
        }
        if ((h & (1 << i)) != 0) {
            c1++;
        }
    }
    if (c0 > 1 || c1 > 1) {
        return -1;
    }
    if (w > h) {
        w = h;
    }
    n = 0;
    while (w > 4) {
        w >>= 1;
        n++;
    }
    return n;
}

void fn_800718BC(Layer *layer, TexHeader *tex, TexFile *file) {
    u8 max_lod;
    u8 *image;
    s32 wrap_s;
    s32 wrap_t;
    u8 lod;
    s32 format;
    s32 min_filter;
    s32 mag_filter;

    image = file->unk_8 + tex->unk_4;
    if (tex->unk_0 & 0x100) {
        OSReport("invalid texture!\n");
        layer->unk_8 = NULL;
        return;
    }
    switch ((layer->unk_0 >> 2) & 3) {
    case 2:
        wrap_s = 2;
        break;
    case 1:
        wrap_s = 1;
        break;
    default:
        wrap_s = 0;
        break;
    }
    switch ((layer->unk_0 >> 4) & 3) {
    case 2:
        wrap_t = 2;
        break;
    case 1:
        wrap_t = 1;
        break;
    default:
        wrap_t = 0;
        break;
    }
    max_lod = (layer->unk_0 >> 7) & 0xF;
    lod = mip_count(tex->unk_8, tex->unk_A);
    if (lod == 0xFF) {
        if (wrap_t != 0 || wrap_s != 0) {
            OSReport("Warning: texture init : %dx%d texture not support repeat or mirror.\n", tex->unk_8, tex->unk_A);
        }
        wrap_s = 0;
        wrap_t = 0;
        max_lod = 0;
    } else if (max_lod == 15 || lod < max_lod) {
        max_lod = lod;
    }
    /* retail compares the zero-extended u16 with -1 (lhz; cmpwi), as written here */
    if (tex->unk_C != -1 && tex->unk_C < max_lod) {
        max_lod = tex->unk_C;
    }
    format = tex->unk_0 & 0x1F;
    switch (format) {
    case 0:
    case 14:
        if (max_lod != 0) {
            max_lod--;
        }
        break;
    }
    GXInitTexObj(layer->unk_8, image, tex->unk_8, tex->unk_A, format, wrap_s, wrap_t, max_lod != 0);
    layer->unk_14 = image;
    if (layer->unk_0 & 0x800) {
        mag_filter = 0;
        if (max_lod != 0) {
            min_filter = 4;
        } else {
            min_filter = 2;
        }
    } else {
        mag_filter = 1;
        if (max_lod != 0) {
            min_filter = 5;
        } else {
            min_filter = 3;
        }
    }
    GXInitTexObjLOD(layer->unk_8, min_filter, mag_filter, 0.0f, max_lod, layer->unk_6 / 10.0f, 0,
                    (layer->unk_0 >> 6) & 1, layer->unk_7);
}
