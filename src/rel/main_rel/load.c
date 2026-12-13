#include "types.h"
#include "dolphin/dvd.h"
#include "sdk_addresses.h"

/* ARAM DMA request queue (ARQ), Dolphin SDK names */
typedef void (*ARQCallback)(u32 pointerToARQRequest);

typedef struct ARQRequest {
    struct ARQRequest *next;
    u32 owner;
    u32 type;
    u32 priority;
    u32 source;
    u32 dest;
    u32 length;
    ARQCallback callback;
} ARQRequest;

extern void ARQPostRequest(ARQRequest *request, u32 owner, u32 type, u32 priority, u32 source, u32 dest, u32 length,
                           ARQCallback callback);
extern BOOL DVDCancelAsync(DVDCommandBlock *block, DVDCBCallback callback);
extern void DCInvalidateRange(void *addr, u32 nBytes);
extern void OSPanic(const char *file, int line, const char *msg, ...);
extern void OSReport(const char *msg, ...);
extern void *memset(void *dst, int value, u32 size);
extern char *strcpy(char *dst, const char *src);
extern char *strcat(char *dst, const char *src);

/* A file opened through the DOL file layer: kind 0 is a DVD file, kind 1 is resident. */
typedef struct LoadFile {
    u32 kind;
    DVDFileInfo info;
    u8 pad_40[8];
} LoadFile;

extern s32 fn_80006C2C(s32 entry, LoadFile *file);
extern s32 fn_80006CE4(LoadFile *file);
extern s32 fn_80006D1C(LoadFile *file, void *addr, s32 length, u32 offset);
extern s32 fn_80006DAC(LoadFile *file, void *addr, s32 length, u32 offset, DVDCallback callback, void *done, s32 prio);
extern u32 fn_80006DE8(LoadFile *file);
extern void *fn_80006DFC(LoadFile *file);
extern void fn_80006FE0(char *buf, u32 size);
extern s32 fn_8000700C(const char *path);
extern void fn_8000659C(void);

/* An ARAM archive: header, entries (12 bytes each) and name table */
typedef struct ArcHeader {
    u32 magic;
    u32 offset;
    u32 size;
    u32 table_offset;
} ArcHeader;

typedef struct ArcEntry {
    u32 name;
    u32 next;
    u32 size;
} ArcEntry;

typedef struct ArcInfo {
    ArcHeader *header;
    ArcEntry *entries;
    void *table;
    u32 count;
    char *strings;
    u32 unk_14;
    u32 unk_18;
} ArcInfo;

extern s32 fn_8006A3DC(void *header, ArcInfo *info);
extern s32 fn_8006A554(ArcInfo *info, const char *path);

extern void fn_1_D3214(void);
extern void fn_1_3BDC(u32 arg0);
extern u32 lbl_801A6410;
extern u32 fn_1_4630();
extern void fn_1_46B4(int heap, void *allocation, const char *file, int line);
extern u32 lbl_1_bss_958[2];

extern void fn_80074918(u8 enable, s32 func, u8 update);
extern void fn_80074788(u8 count);
extern void fn_80074660(u8 count);
extern void fn_80073678(u8 count);
extern void fn_80073C6C(s32 stage);
extern void fn_800747D0(u32 id, u8 enable, s32 ambient, s32 material, u32 lights, s32 diffuse, s32 attenuation);
extern void fn_80072AB0(s32 stage, s32 ras, s32 tex);
extern void fn_800734A8(s32 stage, s32 coord, s32 map, s32 color);
extern void fn_80072C24(s32 stage, s32 a, s32 b, s32 c, s32 d);
extern void fn_80072D64(s32 stage, s32 op, s32 bias, s32 scale, u8 clamp, s32 out);
extern void fn_80072CC4(s32 stage, s32 a, s32 b, s32 c, s32 d);
extern void fn_80072E20(s32 stage, s32 op, s32 bias, s32 scale, u8 clamp, s32 out);
extern void fn_800728A8(s32 type, s32 source, s32 dest, s32 op);
extern void fn_80072864(s32 mode);
extern void fn_8007245C(u32 value);
extern u32 GXSetTevColor(u32, void *);
extern void GXBegin(u32 type, u32 vtxfmt, u16 nverts);

extern void fn_1_47EE4(s32 index);
extern void fn_1_485C8(u32 arg0);
extern void fn_1_48140(int index);
extern void fn_1_48004(s32 index, s32 image);
extern void fn_1_4DDC0(void);
extern void fn_1_4F724(void);

/* bitmap sets: per set, ten (bitmap, image) pairs ended by -1 */
extern s32 lbl_1_data_67F0[];
extern struct {
    s32 id;
    u32 unk_4;
    u32 unk_8;
} lbl_1_data_6CA0[3];

/* An ARAM slot. flags: 0x80000000 being loaded, 0x40000000 file, 0x10000000 locked, 0x08000000 unnamed,
 * 0x04000000 archive. */
typedef struct LoadSlot {
    u32 flags;
    s32 id;
    u32 addr;
    u32 size;
} LoadSlot;

/* A queued load command */
typedef struct LoadCommand {
    u32 type;
    s32 arg0;
    u32 arg1;
} LoadCommand;

/* The file being streamed into ARAM */
typedef struct LoadWork {
    u32 flags;
    LoadFile file;
    LoadSlot *slot;
    u32 index;
    u32 chunk;
    u32 remaining;
    u32 total;
} LoadWork;

/* An opened file: kind 1 is a file already in ARAM (slot), else a DOL file */
typedef struct LoadHandle {
    s32 kind;
    LoadFile file;
    LoadSlot slot;
} LoadHandle;

typedef void (*LoadCallback)(u32);

/* load.c .bss. The `= 0` objects lead the section in definition order; the others follow in first-use order. */
s32 lbl_1_bss_384C0 = 0;             /* command queue head */
s32 lbl_1_bss_384C4 = 0;             /* command queue tail */
volatile s32 lbl_1_bss_384C8 = 0;    /* stream read state, set by the DVD callbacks fn_1_45BA4/fn_1_45BE0 */
volatile s32 lbl_1_bss_384CC = 0;    /* stream transfer busy, cleared by the ARQ callback fn_1_451D4 */
volatile s32 lbl_1_bss_384D0 = 0;    /* ARAM transfer busy, cleared by the ARQ callback fn_1_45890 */
u8 lbl_1_bss_384D4 = 0;              /* ARQ ring write index */
u8 lbl_1_bss_384D5 = 0;              /* ARQ ring read index */
LoadSlot lbl_1_bss_384D8[0x400];
LoadCommand lbl_1_bss_3C4D8[0x200];
u32 lbl_1_bss_3DCD8;                 /* ARAM allocation cursor */
u32 lbl_1_bss_3DCDC;                 /* ARAM start */
s32 lbl_1_bss_3DCE0;                 /* next free slot */
s32 lbl_1_bss_3DCE4[16];             /* ARQ ring busy */
s32 lbl_1_bss_3DD24;                 /* kind of the file being streamed */
s32 lbl_1_bss_3DD28;
u8 *lbl_1_bss_3DD2C;                 /* stream buffer */
u32 lbl_1_bss_3DD30;                 /* stream buffer size */
LoadWork lbl_1_bss_3DD34;
ARQRequest lbl_1_bss_3DD94;
ARQRequest lbl_1_bss_3DDB4[16];      /* ARQ ring requests */
LoadCallback lbl_1_bss_3DFB4[16];    /* ARQ ring callbacks */
u32 lbl_1_bss_3DFF4;                 /* ARAM end */

void fn_1_451D4(u32 request);
void fn_1_45890(u32 request);
void fn_1_45A58(u32 arg0);
int fn_1_45AD4(void);
void fn_1_45BA4(s32 result, DVDFileInfo *info);
void fn_1_45BE0(s32 result, DVDFileInfo *info);
LoadSlot *fn_1_45BF0(u32 size);
int fn_1_45CD8(int index);
int fn_1_45D78(u32 start, u32 size, u32 *out_end, s32 mode);
s32 fn_1_45E84(s32 index);
s32 fn_1_45E98(const char *name, LoadSlot **out);
int fn_1_46144(LoadSlot *archive, s32 locked, s32 named);
void fn_1_464BC(ArcInfo *info, u32 index, char *name, u32 size);
u32 fn_1_467F4(void);
void fn_1_469BC(void);
u32 fn_1_46A8C(u32 value);
void fn_1_46EB4(u32 start, u32 end);
u32 fn_1_46EC8(void);
u32 fn_1_46ED8(void);

void fn_1_4502C(void) {
    s32 i;
    LoadSlot *p;

    p = lbl_1_bss_384D8;
    for (i = 0; i < 0x400; i++, p++) {
        p->flags = 0;
    }
    for (i = 0; i < 0x200; i++) {
        lbl_1_bss_3C4D8[i].type = 0;
    }
    fn_1_46EB4(0x704000, 0xF23FFF);
    lbl_1_bss_3DCD8 = lbl_1_bss_3DCDC;
    lbl_1_bss_384C8 = 0;
    lbl_1_bss_384D0 = 0;
    lbl_1_bss_3DCE0 = 0;
    lbl_1_bss_384CC = 0;
    for (i = 0; i < 16; i++) {
        lbl_1_bss_3DCE4[i] = 0;
    }
    lbl_1_bss_3DD24 = 0;
    lbl_1_bss_3DD28 = 0;
    lbl_1_bss_3DD2C = (u8 *)lbl_1_bss_958[0];
    lbl_1_bss_3DD30 = 0x1E000;
}

void fn_1_451D4(u32 request) {
    lbl_1_bss_384CC = 0;
}

#define HALF ((lbl_1_bss_3DD30 >> 1) & ~31)

void fn_1_451E4(void) {
    LoadCommand *cmd;
    void *file;
    LoadSlot *block;

    if (lbl_1_bss_384C4 == lbl_1_bss_384C0) {
        return;
    }
    cmd = &lbl_1_bss_3C4D8[lbl_1_bss_384C4];
    switch (cmd->type) {
    case 14:
        cmd->type = 0;
        lbl_1_bss_384C4 = fn_1_45E84(lbl_1_bss_384C4);
        break;
    case 12:
        if (lbl_1_bss_384C8 > 0) {
            break;
        }
        lbl_1_bss_3DD2C = (u8 *)cmd->arg0;
        lbl_1_bss_3DD30 = cmd->arg1;
        lbl_1_bss_384C4 = fn_1_45E84(lbl_1_bss_384C4);
        break;
    case 11:
        if (lbl_1_bss_384C8 > 0) {
            break;
        }
        lbl_1_bss_3DCD8 = cmd->arg0;
        lbl_1_bss_384C4 = fn_1_45E84(lbl_1_bss_384C4);
        break;
    case 13:
        if (lbl_1_bss_384C8 > 0) {
            break;
        }
        ((void (*)(u32))cmd->arg0)(cmd->arg1);
        lbl_1_bss_384C4 = fn_1_45E84(lbl_1_bss_384C4);
        break;
    /* commands 1-6 open a file; they share the loader below and differ only in kind */
    case 1: lbl_1_bss_3DD24 = 0; goto start;
    case 2: lbl_1_bss_3DD24 = 1; goto start; /* same loader, next kind */
    case 3: lbl_1_bss_3DD24 = 2; goto start; /* same loader, next kind */
    case 4: lbl_1_bss_3DD24 = 3; goto start; /* same loader, next kind */
    case 5: lbl_1_bss_3DD24 = 4; goto start; /* same loader, next kind */
    case 6: lbl_1_bss_3DD24 = 5;
    start:
        if (lbl_1_bss_384C8 > 0) {
            break;
        }
        memset(&lbl_1_bss_3DD34, 0, sizeof(LoadWork));
        file = &lbl_1_bss_3DD34.file;
        if (!fn_80006C2C(cmd->arg0, file)) {
            OSPanic("load.c", 0x138, "cannot open file\n");
        }
        lbl_1_bss_3DD34.flags |= 1;
        lbl_1_bss_3DD34.total = fn_80006DE8(file);
        lbl_1_bss_3DD34.index = 0;
        lbl_1_bss_3DD34.remaining = (lbl_1_bss_3DD34.total + 31) & ~31;
        lbl_1_bss_3DD34.chunk = lbl_1_bss_3DD34.remaining < HALF ? lbl_1_bss_3DD34.remaining : HALF;
        block = fn_1_45BF0(lbl_1_bss_3DD34.total);
        lbl_1_bss_3DD34.slot = block;
        if (block == NULL) {
            fn_80006CE4(file);
            lbl_1_bss_3DD34.flags &= ~1;
            lbl_1_bss_384C4 = fn_1_45E84(lbl_1_bss_384C4);
            break;
        }
        block->id = cmd->arg0;
        lbl_1_bss_384C8 = 1;
        if (!fn_80006DAC(file, lbl_1_bss_3DD2C, lbl_1_bss_3DD34.chunk, lbl_1_bss_3DD34.index * HALF, fn_1_45BA4,
                         fn_1_45BE0, 0)) {
            OSPanic("load.c", 0x150, "cannot read file\n");
        }
        cmd->type = 7;
        break;
    case 7:
        if (lbl_1_bss_384C8 < 0) {
            cmd->type = 14;
            lbl_1_bss_384C8 = 0;
            break;
        }
        if (lbl_1_bss_384C8 != 0) {
            break;
        }
    case 8:
    transfer:
        file = lbl_1_bss_3DD2C + HALF * (lbl_1_bss_3DD34.index & 1);
        block = (LoadSlot *)(lbl_1_bss_3DD34.slot->addr + lbl_1_bss_3DD34.index * HALF);
        lbl_1_bss_384CC = 1;
        ARQPostRequest(&lbl_1_bss_3DD94, 0, 0, 1, (u32)file, (u32)block, lbl_1_bss_3DD34.chunk, fn_1_451D4);
        lbl_1_bss_3DD34.index++;
        lbl_1_bss_3DD34.remaining -= lbl_1_bss_3DD34.chunk;
        if (lbl_1_bss_3DD34.remaining == 0) {
            cmd->type = 10;
            break;
        }
        lbl_1_bss_3DD34.chunk = lbl_1_bss_3DD34.remaining < HALF ? lbl_1_bss_3DD34.remaining : HALF;
        file = lbl_1_bss_3DD2C + HALF * (lbl_1_bss_3DD34.index & 1);
        lbl_1_bss_384C8 = 1;
        if (!fn_80006DAC(&lbl_1_bss_3DD34.file, file, lbl_1_bss_3DD34.chunk, lbl_1_bss_3DD34.index * HALF,
                         fn_1_45BA4, fn_1_45BE0, 0)) {
            OSPanic("load.c", 0x195, "cannot read file\n");
        }
        cmd->type = 9;
    case 9:
        if (lbl_1_bss_384CC != 0) {
            break;
        }
        if (lbl_1_bss_384C8 < 0) {
            cmd->type = 14;
            lbl_1_bss_384C8 = 0;
            break;
        }
        if (lbl_1_bss_384C8 != 0) {
            break;
        }
        /* both transfers are done: start the next chunk */
        goto transfer;
    case 10:
        if (lbl_1_bss_384CC != 0) {
            break;
        }
        switch (lbl_1_bss_3DD24) {
        case 0:
            lbl_1_bss_3DD34.slot->flags = 0x40000000;
            break;
        case 1:
            lbl_1_bss_3DD34.slot->flags = 0x50000000;
            break;
        case 2:
        case 4:
            if (!fn_1_46144(lbl_1_bss_3DD34.slot, 0, lbl_1_bss_3DD24 == 4)) {
                OSPanic("load.c", 0x1C7, "ARAM archive extend error");
            }
            lbl_1_bss_3DD34.slot->flags = (lbl_1_bss_3DD24 == 4) ? 0 : 0x4000000;
            break;
        case 3:
        case 5:
            if (!fn_1_46144(lbl_1_bss_3DD34.slot, 1, lbl_1_bss_3DD24 == 5)) {
                OSPanic("load.c", 0x1D1, "ARAM archive extend error");
            }
            lbl_1_bss_3DD34.slot->flags = (lbl_1_bss_3DD24 == 5) ? 0 : 0x14000000;
            break;
        }
        fn_80006CE4(&lbl_1_bss_3DD34.file);
        lbl_1_bss_3DD34.flags &= ~1;
        lbl_1_bss_3DD24 = 0;
        lbl_1_bss_384C4 = fn_1_45E84(lbl_1_bss_384C4);
        break;
    }
}

int fn_1_45730(const char *name, LoadHandle *handle) {
    LoadSlot *slot;
    int status;
    int i;

    status = fn_1_45E98(name, &slot);
    if (status >= 0) {
        handle->kind = 1;
        handle->slot = *slot;
        return 1;
    }

    if (status < 0) {
        status = fn_8000700C(name);
    }
    if (status < 0) {
        return 0;
    }

    slot = lbl_1_bss_384D8;
    for (i = 0; i < 0x400; i++) {
        if ((slot->flags & 0x40000000) != 0 && (slot->flags & 0x08000000) == 0 && slot->id == status) {
            handle->kind = 1;
            handle->slot = *slot;
            return 1;
        }
        slot++;
    }

    handle->kind = 0;
    return fn_80006C2C(status, &handle->file);
}

s32 fn_1_45850(LoadHandle *handle) {
    s32 result;

    switch (handle->kind) {
    case 1:
        result = 1;
        break;
    case 0:
    default:
        result = fn_80006CE4(&handle->file);
        break;
    }
    return result;
}

void fn_1_45890(u32 request) {
    lbl_1_bss_384D0 = 0;
}

s32 fn_1_458A0(LoadHandle *handle, void *addr, s32 length, u32 offset) {
    ARQRequest req;

    switch (handle->kind) {
    case 1:
        lbl_1_bss_384D0 = 1;
        DCInvalidateRange(addr, length);
        ARQPostRequest(&req, 0, 1, 1, handle->slot.addr + offset, (u32)addr, length, fn_1_45890);
        while (fn_1_45AD4() != 0) {
            fn_1_D3214();
        }
        return length;
    default:
        return fn_80006D1C(&handle->file, addr, length, offset);
    }
}

u32 fn_1_45964(LoadHandle *handle, void *addr, s32 length, u32 offset, LoadCallback callback) {
    u32 i;
    u32 indexBytes;
    u8 n;
    u32 size;
    u32 off;
    ARQRequest *req;

    i = lbl_1_bss_384D4;
    n = i + 1;
    lbl_1_bss_384D4 = i + 1;
    indexBytes = i << 2;
    req = &lbl_1_bss_3DDB4[i];
    *(s32 *)((u8 *)lbl_1_bss_3DCE4 + indexBytes) = 1;
    *(LoadCallback *)((u8 *)lbl_1_bss_3DFB4 + indexBytes) = callback;
    off = offset;
    lbl_1_bss_384D4 = (n > 15) ? 0 : n;
    switch (handle->kind) {
    case 1:
        size = length;
        DCInvalidateRange(addr, size);
        ARQPostRequest(req, 0, 1, 1, handle->slot.addr + off, (u32)addr, size, fn_1_45A58);
        return 1;
    default:
        return fn_80006DAC(&handle->file, addr, length, off, (DVDCallback)fn_1_45A58, fn_1_45A58, 0);
    }
}

/* arg0 is passed straight through to the slot's callback (r3 is untouched before bctrl). */
void fn_1_45A58(u32 arg0) {
    LoadCallback f;
    u8 v;

    lbl_1_bss_3DCE4[lbl_1_bss_384D5] = 0;
    f = lbl_1_bss_3DFB4[lbl_1_bss_384D5];
    if (f != 0) {
        f(arg0);
    }
    lbl_1_bss_384D5++;
    v = lbl_1_bss_384D5;
    lbl_1_bss_384D5 = (v > 15) ? 0 : v;
}

/* Reports whether an ARAM transfer is active or any ARQ ring entry is pending. */
int fn_1_45AD4(void) {
    s8 i;

    if (lbl_1_bss_384D0 != 0) {
        return 1;
    }
    for (i = 0; i < 16; i++) {
        if (lbl_1_bss_3DCE4[i] != 0) {
            return 1;
        }
    }
    return 0;
}

u32 fn_1_45B2C(LoadHandle *handle) {
    u32 result;

    switch (handle->kind) {
    case 1:
        result = handle->slot.size;
        break;
    default:
        result = fn_80006DE8(&handle->file);
        break;
    }
    return result;
}

void *fn_1_45B68(LoadHandle *handle) {
    switch (handle->kind) {
    case 1:
        return (void *)handle->slot.addr;
    default:
        return fn_80006DFC(&handle->file);
    }
}

void fn_1_45BA4(s32 result, DVDFileInfo *info) {
    fn_1_D3214();
    lbl_1_bss_384C8 = result < 0 ? result : 0;
}

void fn_1_45BE0(s32 result, DVDFileInfo *info) {
    lbl_1_bss_384C8 = 0;
}

LoadSlot *fn_1_45BF0(u32 size) {
    s32 wrapped = 0;
    LoadSlot *slot;
    u32 addr;
    u32 aligned_size;

    aligned_size = (size + 0x1F) & ~0x1F;
    do {
        if (lbl_1_bss_3DFF4 - lbl_1_bss_3DCD8 > aligned_size) {
            addr = lbl_1_bss_3DCD8;
            lbl_1_bss_3DCD8 = addr + aligned_size;
        } else {
            if (lbl_1_bss_3DFF4 - lbl_1_bss_3DCDC < aligned_size) {
                return NULL;
            }
            addr = lbl_1_bss_3DCDC;
            lbl_1_bss_3DCD8 = addr + aligned_size;
            if (wrapped != 0) {
                return NULL;
            }
            wrapped = 1;
        }
    } while (((u32)fn_1_45D78(addr, aligned_size, &lbl_1_bss_3DCD8, 0)) == 0);

    slot = lbl_1_bss_384D8;
    slot += lbl_1_bss_3DCE0;
    lbl_1_bss_3DCE0 = fn_1_45CD8(lbl_1_bss_3DCE0);
    slot->flags = 0x80000000;
    slot->addr = addr;
    slot->size = size;
    return slot;
}

int fn_1_45CD8(int index) {
    s32 j;

    for (j = 0; j < 0x400; j++) {
        index++;
        if (lbl_1_bss_384D8[index].flags == 0) {
            return index;
        }
        if (index >= 0x400) {
            index = 0;
        }
    }
    return index;
}

int fn_1_45D78(u32 start, u32 size, u32 *out_end, s32 mode) {
    u32 limit;
    LoadSlot *slot;
    u32 i;
    u32 total;
    u32 end;

    limit = start + size;
    slot = lbl_1_bss_384D8;
    total = -1;
    for (i = 0; i < 0x400; i++, slot++) {
        if (slot->flags != 0) {
            if (slot->addr < limit) {
                end = slot->addr + slot->size;
                if (end > start) {
                    if (mode == 0 && (slot->flags & 0x10000000) != 0) {
                        if (out_end != 0) {
                            *out_end = end;
                        }
                        return 0;
                    }
                    slot->flags = 0;
                    if (total == (u32)-1) {
                        total = 0;
                    }
                    total += slot->size;
                }
            }
        }
    }
    return total;
}

s32 fn_1_45E84(s32 index) {
    index += 1;
    if (index >= 0x200) {
        index = 0;
    }
    return index;
}

s32 fn_1_45E98(const char *name, LoadSlot **out) {
    s32 n;
    s32 i;
    s32 result;
    ArcHeader *hdr;
    ARQRequest arq;
    char buf[256];
    LoadSlot *tab;
    u32 key;
    LoadSlot *e;
    s32 ok;

    e = lbl_1_bss_384D8;
    result = -1;
    for (i = 0; i < 0x400 && result == -1; i++, e++) {
        if ((e->flags & 0x04000000) != 0) {
            while (fn_1_45AD4()) {
                fn_1_D3214();
            }
            lbl_1_bss_384D0 = 1;
            DCInvalidateRange(lbl_1_bss_3DD2C, e->size);
            ARQPostRequest(&arq, 0, 1, 1, e->addr, (u32)lbl_1_bss_3DD2C, e->size, fn_1_45890);
            while (fn_1_45AD4()) {
                fn_1_D3214();
            }
            hdr = (ArcHeader *)lbl_1_bss_3DD2C;
            {
                ArcInfo res;
                ok = fn_8006A3DC(hdr, &res);
                if (!ok) {
                    OSPanic("load.c", 0x370, "not archive file");
                }
                fn_80006FE0(buf, 0xff);
                strcat(buf, "/");
                strcat(buf, name);
                result = fn_8006A554(&res, buf);
            }
            if (result > 0) {
                key = e->addr + ((ArcEntry *)(lbl_1_bss_3DD2C + hdr->offset))[result].next;
                tab = lbl_1_bss_384D8;
                for (n = 0; n < 0x400; n++, tab++) {
                    if ((tab->flags & 0x48000000) == 0x48000000 && tab->addr == key) {
                        *out = tab;
                        break;
                    }
                }
            }
        }
    }
    return result;
}

/* an entry as fn_1_46144 reads it: the type byte, then offset and size */
typedef struct ArcFileEntry {
    u8 type;
    u8 pad_1[3];
    u32 offset;
    u32 size;
} ArcFileEntry;

int fn_1_46144(LoadSlot *archive, s32 locked, s32 named) {
    ARQRequest request;
    char name[0x40];
    ArcInfo result;
    u32 offset;
    ArcHeader *header;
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
    while (fn_1_45AD4()) {
        fn_1_D3214();
    }
    lbl_1_bss_384D0 = 1;
    DCInvalidateRange(lbl_1_bss_3DD2C, 0x20);
    ARQPostRequest(&request, 0, 1, 1, aram, (u32)lbl_1_bss_3DD2C, 0x20, fn_1_45890);
    while (fn_1_45AD4()) {
        fn_1_D3214();
    }
    header = (ArcHeader *)lbl_1_bss_3DD2C;
    size = (header->size + 0x1f) & ~0x1f;
    offset = header->offset;
    archive->size = size + offset;
    lbl_1_bss_384D0 = 1;
    DCInvalidateRange(lbl_1_bss_3DD2C + offset, size);
    ARQPostRequest(&request, 0, 1, 1, aram + offset, (u32)(lbl_1_bss_3DD2C + offset), size, fn_1_45890);
    while (fn_1_45AD4()) {
        fn_1_D3214();
    }
    if (fn_8006A3DC(header, &result) == 0) {
        OSReport("Not ARAM Archive File !\n");
        return 0;
    }
    entry = (ArcFileEntry *)(lbl_1_bss_3DD2C + offset);
    count = entry->size;
    for (i = 0; i < count; i++, entry++) {
        if (entry->type == 0) {
            slotAddr = entry->offset;
            slotSize = entry->size;
            slot = &lbl_1_bss_384D8[lbl_1_bss_3DCE0];
            slot->flags = (locked ? 0x10000000 : 0) | 0x40000000;
            slot->addr = aram + slotAddr;
            slot->size = (slotSize + 0x1f) & ~0x1f;
            if (named) {
                fn_1_464BC(&result, i, name, 0x40);
                slot->id = fn_8000700C(name);
            } else {
                slot->flags |= 0x08000000;
                slot->id = i;
            }
            next = lbl_1_bss_3DCE0;
            for (k = 0; k < 0x400; k++) {
                next++;
                if (lbl_1_bss_384D8[next].flags == 0) {
                    break;
                }
                if (next >= 0x400) {
                    next = 0;
                }
            }
            lbl_1_bss_3DCE0 = next;
        }
    }
    return 1;
}

void fn_1_464BC(ArcInfo *info, u32 index, char *name, u32 size) {
    char *path;
    ArcEntry *base;
    ArcEntry *entry;
    u32 value;
    s32 flag;

    base = info->entries;
    entry = &base[index];
    path = (char *)fn_1_4630(lbl_801A6410, size, "load.c", 0x3f4);
    value = entry->name;
    strcpy(name, info->strings + (value & 0x00ffffff));

    while (entry > base) {
        value = entry->name;
        flag = (value & 0xff000000) != 0;
        if (flag != 0) {
            strcpy(path, info->strings + (value & 0x00ffffff));
            strcat(path, "/");
            strcat(path, name);
            strcpy(name, path);
            entry = &base[entry->next];
        } else {
            entry--;
        }
    }

    fn_1_46B4(lbl_801A6410, path, "load.c", 0x402);
}

/* Queues a file load; kinds 1, 3 and 5 become 2, 4 and 6 while lbl_1_bss_3DD28 is set. */
s32 fn_1_465D0(const char *path, s32 kind) {
    s32 entry;
    s32 index;
    LoadCommand *cmd;
    s32 next;

    if (lbl_1_bss_3DD28 != 0) {
        switch (kind) {
        case 3:
        case 1:
        case 5:
            kind++;
            break;
        }
    }

    entry = fn_8000700C(path);
    if (entry < 0) {
        return -1;
    }

    if (lbl_1_bss_384C0 == lbl_1_bss_384C4) {
        fn_1_3BDC(2);
    }

    index = lbl_1_bss_384C0;
    next = index + 1;
    if (next >= 0x200) {
        next = 0;
    }

    if (lbl_1_bss_384C4 == next) {
        return -1;
    }

    cmd = lbl_1_bss_3C4D8;
    cmd += index;
    lbl_1_bss_384C0 = next;
    cmd->type = kind;
    cmd->arg0 = entry;
    return index;
}

u32 fn_1_466B0(u32 arg0, s32 arg1) {
    struct { u32 value; } result;
    s32 start;
    struct { u32 value; } i;
    struct { LoadSlot *value; } tab;
    u32 flags;

    if ((s32)fn_1_467F4() != 0) {
        fn_1_469BC();
    }
    result.value = -1;
    for (i.value = 0, tab.value = lbl_1_bss_384D8; i.value < 0x400; i.value++, tab.value++) {
        flags = tab.value->flags;
        if (flags != 0) {
            start = tab.value->addr;
            if (start < arg0 + 1 && start + tab.value->size > arg0) {
                if (arg1 == 0 && (flags & 0x10000000)) {
                    result.value = 0;
                    break;
                }
                flags = 0;
                tab.value->flags = flags;
                if (result.value == (u32)-1) {
                    result.value = flags;
                }
                result.value += tab.value->size;
            }
        }
    }
    {
        u32 out = result.value;
        if (result.value == (u32)-1) {
            out = 0;
        }
        return out;
    }
}

u32 fn_1_467F4(void) {
    s32 value;

    fn_8000659C();
    value = lbl_1_bss_384C4;
    return lbl_1_bss_384C0 != value;
}

s32 fn_1_46838(u32 index) {
    u32 *flags;
    LoadCommand *cmd = lbl_1_bss_3C4D8;
    u32 i;
    LoadSlot *slot;
    s32 type;

    cmd += index;
    type = cmd->type;
    switch (type) {
    case 1:
    case 2:
    case 0xB:
    case 0xD:
        cmd->type = 0xE;
        cmd->arg0 = -1;
        break;
    case 7:
    case 8:
    case 9:
    case 0xA:
        slot = lbl_1_bss_384D8;
        if (lbl_1_bss_3DD34.file.kind == 0) {
            DVDCancelAsync(&lbl_1_bss_3DD34.file.info.cb, NULL);
        }
        for (i = 0; i < 0x400; i++, slot++) {
            if (slot->flags != 0 && slot->id == cmd->arg0) {
                flags = &slot->flags;
                *flags = 0;
                lbl_1_bss_3DCD8 = slot->addr;
            }
        }
        break;
    default:
        return 0;
    }
    return 1;
}

/* Frees the slots still being loaded and drops the queued commands. */
void fn_1_469BC(void) {
    LoadSlot *slot;
    int i;

    slot = lbl_1_bss_384D8;
    for (i = 0; i < 0x400;) {
        if (slot->flags == 0x80000000) {
            slot->flags = 0;
            lbl_1_bss_3DCD8 = slot->addr;
        }
        i++;
        slot++;
    }
    lbl_1_bss_384C4 = lbl_1_bss_384C0;
}

void fn_1_46A60(void) {
    fn_1_46A8C(lbl_1_bss_3DCDC);
}

u32 fn_1_46A8C(u32 value) {
    s32 next;
    s32 current;
    u32 initial;
    u32 arg;
    LoadCommand *cmd;

    arg = value;
    initial = lbl_1_bss_384C0;
    next = initial + 1;
    current = initial;
    if (next >= 0x200) {
        next = 0;
    }
    if (lbl_1_bss_384C4 == next) {
        return -1;
    }
    if (arg < fn_1_46EC8() || arg > fn_1_46ED8()) {
        arg = fn_1_46EC8();
    }
    cmd = lbl_1_bss_3C4D8;
    cmd += lbl_1_bss_384C0;
    lbl_1_bss_384C0 = next;
    cmd->type = 0xb;
    cmd->arg0 = arg;
    return current;
}

u32 fn_1_46B44(u32 arg0, u32 arg1) {
    u32 index;
    s32 next;
    LoadCommand *cmd;
    s32 current;

    index = lbl_1_bss_384C0;
    next = index + 1;
    current = index;
    if (next >= 512) {
        next = 0;
    }
    if (lbl_1_bss_384C4 == next) {
        return -1;
    }
    cmd = lbl_1_bss_3C4D8 + index;
    lbl_1_bss_384C0 = next;
    cmd->type = 13;
    cmd->arg0 = arg0;
    cmd->arg1 = arg1;
    return current;
}

u32 fn_1_46BA0(u32 arg0, u32 arg1) {
    u32 index;
    s32 next;
    LoadCommand *cmd;
    s32 current;

    index = lbl_1_bss_384C0;
    next = index + 1;
    current = index;
    if (next >= 512) {
        next = 0;
    }
    if (lbl_1_bss_384C4 == next) {
        return -1;
    }
    cmd = lbl_1_bss_3C4D8 + index;
    lbl_1_bss_384C0 = next;
    cmd->type = 12;
    cmd->arg0 = arg0;
    cmd->arg1 = arg1;
    return current;
}

s32 fn_1_46BFC(u32 arg0) {
    LoadCommand *cmd;
    u32 value;
    s32 current;
    s32 next;

    value = lbl_1_bss_958[0];
    current = (u32)lbl_1_bss_384C0; /* read unsigned, like the other queue writers */
    next = current + 1;
    if (next >= 0x200) {
        next = 0;
    }
    if (lbl_1_bss_384C4 == next) {
        return -1;
    }
    cmd = lbl_1_bss_3C4D8 + current;
    lbl_1_bss_384C0 = next;
    cmd->type = 0xc;
    cmd->arg0 = value;
    cmd->arg1 = 0x20000 - 0x2000;
    return current;
}

u32 fn_1_46C60(void) {
    return lbl_1_bss_3DCD8;
}

s32 fn_1_46C70(const char *path) {
    s32 value;
    s32 i;
    LoadSlot *slot;

    value = fn_8000700C(path);
    if (value == -1) {
        return -1;
    }
    slot = lbl_1_bss_384D8;
    for (i = 0; i < 0x400;) {
        if (slot->flags != 0 && slot->id == value) {
            return slot->addr;
        }
        i++;
        slot++;
    }
    return -1;
}

s32 fn_1_46DC4(const char *path) {
    LoadSlot *slot;
    s32 count;
    s32 i;
    s32 value;

    count = 0;
    value = fn_8000700C(path);
    slot = lbl_1_bss_384D8;
    for (i = 0; i < 1024; i++, slot++) {
        if ((slot->flags & 0x10000000) != 0 && slot->id == value) {
            slot->flags &= ~0x10000000;
            count++;
        }
    }
    return count;
}

void fn_1_46EA8(u32 value) {
    lbl_1_bss_3DD28 = value;
}

void fn_1_46EB4(u32 start, u32 end) {
    lbl_1_bss_3DCDC = start;
    lbl_1_bss_3DFF4 = end;
}

u32 fn_1_46EC8(void) {
    return lbl_1_bss_3DCDC;
}

u32 fn_1_46ED8(void) {
    return lbl_1_bss_3DFF4;
}

/* Called from fn_1_36330: drops the queue, then frees every slot that is not locked (0x10000000, set in
 * fn_1_46144) and lowers the next free slot. */
void fn_1_46EE8(void) {
    LoadSlot *slot;
    s32 i;

    if (fn_1_467F4()) {
        fn_1_469BC();
    }
    slot = lbl_1_bss_384D8;
    for (i = 0; i < 0x400; i++, slot++) {
        if (!(slot->flags & 0x10000000)) {
            slot->flags = 0;
            if (i < lbl_1_bss_3DCE0) {
                lbl_1_bss_3DCE0 = i;
            }
        }
    }
}

void fn_1_4706C(void) {
    LoadSlot *slot;
    s32 j;

    if (fn_1_467F4()) {
        fn_1_469BC();
    }
    slot = lbl_1_bss_384D8;
    for (j = 0; j < 0x400; j++, slot++) {
        slot->flags = 0;
    }
    lbl_1_bss_3DCE0 = 0;
}

u32 fn_1_47184(void) {
    return lbl_1_bss_3DFF4 - lbl_1_bss_3DCDC;
}

u32 fn_1_471A0(void) {
    LoadSlot *slot;
    u32 i;
    u32 total;

    total = 0;
    slot = lbl_1_bss_384D8;
    for (i = 0; i < 0x400; i++, slot++) {
        if ((slot->flags & 0x64000000) != 0) {
            total += slot->size;
        }
    }
    return total;
}

u32 fn_1_47268(void) {
    LoadSlot *slot;
    u32 i;
    u32 total;

    total = 0;
    slot = lbl_1_bss_384D8;
    for (i = 0; i < 0x400; i++, slot++) {
        if ((slot->flags & 0x10000000) != 0) {
            total += slot->size;
        }
    }
    return total;
}

typedef union PPCWGPipe {
    u8 u8;
    u16 u16;
    u32 u32;
    s8 s8;
    s16 s16;
    s32 s32;
    f32 f32;
    f64 f64;
} PPCWGPipe;

/* GX write-gather FIFO: hardware register, every store must reach it. */
volatile PPCWGPipe GXWGFifo : FZGX_ADDR_GXFIFO;

typedef struct Pos {
    f32 x, y, z;
} Pos;

typedef struct Color {
    u8 r, g, b, a;
} Color;

static inline void VERT(f32 x, f32 y, f32 z) {
    GXWGFifo.f32 = x;
    GXWGFifo.f32 = y;
    GXWGFifo.f32 = z;
}

/* Draws the ARAM map: the whole range, the free range and one bar per slot coloured by its flags. */
void fn_1_47330(Pos *pos, f32 width, f32 height) {
    LoadSlot *slot;
    s32 i;
    s32 draw;

    fn_80074918(0, 7, 0);
    fn_80074788(1);
    fn_80074660(0);
    fn_80073678(1);
    fn_80073C6C(0);
    fn_800747D0(4, 0, 0, 0, 0, 2, 2);
    fn_80072AB0(0, 0, 0);
    fn_800734A8(0, 255, 255, 4);
    fn_80072C24(0, 15, 15, 15, 2);
    fn_80072D64(0, 0, 0, 0, 1, 0);
    fn_80072CC4(0, 7, 7, 7, 1);
    fn_80072E20(0, 0, 0, 0, 1, 0);
    fn_800728A8(1, 4, 5, 0);
    fn_80072864(2);
    fn_8007245C(512);
    {
        Color color = { 0x00, 0x00, 0x00, 0xFF };
        GXSetTevColor(1, &color);
    }
    GXBegin(128, 7, 4);
    VERT(pos->x, pos->y, pos->z);
    VERT(pos->x + width, pos->y, pos->z);
    VERT(pos->x + width, pos->y + height, pos->z);
    VERT(pos->x, pos->y + height, pos->z);
    width -= 1.0f;
    height -= 1.0f;
    pos->x += 1.0f;
    pos->y += 1.0f;
    {
        Color color = { 0x7F, 0x7F, 0x7F, 0xFF };
        GXSetTevColor(1, &color);
    }
    GXBegin(128, 7, 4);
    VERT(pos->x, pos->y, pos->z - 0.001f);
    VERT(pos->x + width, pos->y, pos->z - 0.001f);
    VERT(pos->x + width, pos->y + height, pos->z - 0.001f);
    VERT(pos->x, pos->y + height, pos->z - 0.001f);
    {
        Color color = { 0x00, 0x00, 0xFF, 0xFF };
        GXSetTevColor(1, &color);
    }
    GXBegin(128, 7, 4);
    VERT(pos->x + lbl_1_bss_3DCDC * width / 16777216.0f, pos->y, pos->z - 0.002f);
    VERT(pos->x + lbl_1_bss_3DFF4 * width / 16777216.0f, pos->y, pos->z - 0.002f);
    VERT(pos->x + lbl_1_bss_3DFF4 * width / 16777216.0f, pos->y + height, pos->z - 0.002f);
    VERT(pos->x + lbl_1_bss_3DCDC * width / 16777216.0f, pos->y + height, pos->z - 0.002f);

    slot = lbl_1_bss_384D8;
    for (i = 0; i < 0x400; i++, slot++) {
        draw = 0;
        if (slot->flags == 0x40000000) {
            Color color = { 0xFF, 0x00, 0x00, 0xFF };
            GXSetTevColor(1, &color);
            draw = 1;
        } else if (slot->flags == 0x50000000) {
            Color color = { 0xFF, 0x7F, 0xFF, 0xFF };
            GXSetTevColor(1, &color);
            draw = 1;
        } else if (slot->flags == 0x20000000) {
            Color color = { 0x7F, 0x00, 0x00, 0xFF };
            GXSetTevColor(1, &color);
            draw = 1;
        } else if (slot->flags == 0x30000000) {
            Color color = { 0x7F, 0x3F, 0x7F, 0xFF };
            GXSetTevColor(1, &color);
            draw = 1;
        } else if (slot->flags == 0x80000000) {
            Color color = { 0xFF, 0xFF, 0x00, 0xFF };
            GXSetTevColor(1, &color);
            draw = 1;
        } else if (slot->flags == 0x04000000) {
            Color color = { 0x7F, 0x7F, 0x7F, 0xFF };
            GXSetTevColor(1, &color);
            draw = 1;
        } else if (slot->flags == 0x14000000) {
            Color color = { 0xFF, 0xFF, 0xFF, 0xFF };
            GXSetTevColor(1, &color);
            draw = 1;
        } else if (slot->flags == 0x48000000) {
            Color color = { 0x4F, 0xFF, 0x4F, 0xFF };
            GXSetTevColor(1, &color);
            draw = 1;
        } else if (slot->flags == 0x58000000) {
            Color color = { 0xAF, 0xFF, 0x4F, 0xFF };
            GXSetTevColor(1, &color);
            draw = 1;
        }
        if (draw) {
            GXBegin(128, 7, 4);
            VERT(pos->x + slot->addr * width / 16777216.0f, pos->y, pos->z - 0.002f);
            VERT(pos->x + width * (slot->addr + slot->size) / 16777216.0f, pos->y, pos->z - 0.002f);
            VERT(pos->x + width * (slot->addr + slot->size) / 16777216.0f, pos->y + height, pos->z - 0.002f);
            VERT(pos->x + slot->addr * width / 16777216.0f, pos->y + height, pos->z - 0.002f);
        }
    }
}

/* Reset the loading state and clear the associated resource markers. */
void fn_1_479B0(void) {
    fn_1_47EE4(0);
    fn_1_485C8(0);
    lbl_1_data_6CA0[0].id = -1;
    lbl_1_data_6CA0[1].id = -1;
    lbl_1_data_6CA0[2].id = -1;
}

void fn_1_479F0(s16 index) {
    s32 *entry;
    s32 i;

    entry = lbl_1_data_67F0 + index * 20;
    for (i = 0; i < 10; i++, entry += 2) {
        if (entry[0] != -1) {
            fn_1_48004(entry[0], entry[1]);
        } else {
            return;
        }
    }
}

/* Process the ten load entries associated with the selected index. */
void fn_1_47A60(s16 index) {
    s32 *entry;
    s32 i;

    entry = lbl_1_data_67F0 + index * 20;
    for (i = 0; i < 10; i++) {
        if (entry[i * 2] != -1) {
            fn_1_48140(entry[i * 2]);
        } else {
            fn_1_4DDC0();
            fn_1_4F724();
            break;
        }
    }
}
