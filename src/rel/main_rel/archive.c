#include "types.h"
#include "ppc_intrinsics.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/archive.h"

extern s32 lbl_1_bss_897A4;
extern s32 lbl_1_bss_897A8;
extern void OSPanic(const char *file, int line, const char *format, ...);
extern s32 fn_1_45730(void *arg0, void *arg1);
extern u32 fn_1_12A4B0(void *arg0, s32 arg1, s32 arg2);
extern size_t strlen(const char *str);
extern s32 strncmp(const char *s1, const char *s2, size_t n);
extern void *lbl_801A6410;
extern s32 fn_1_458A0(void *arg0, void *arg1, u32 arg2, u32 arg3);
extern void *fn_1_45D0(u32 arg0, u32 arg1, void *arg2, u32 arg3);
extern void fn_1_46B4(u32 arg0, u32 arg1, const char *arg2, int arg3);
extern s32 fn_1_45850(void *arg0);
extern s32 fn_1_45B2C(void *arg0);
extern u32 fn_1_12FD4();
extern void DCFlushRange(void *arg0, u32 arg1);
extern void fn_80008BA8(void *dst, void *src, u32 size);
extern u32 fn_1_4630();
extern void *fn_1_D38A4(void *data, void *base);
extern void *fn_1_D3884(void *name);
extern s32 fn_1_D35B0(void *arg0, u32 arg1, void *arg2);
extern s32 fn_1_D358C(void *arg0, void *arg1);
extern u32 fn_1_12A350(char *name, u32 arg1);
extern void *fn_1_12AC28(void *arg0, void **arg1, void **arg2);
extern s32 fn_1_12ADC8(void *arg0, void *arg1, void *arg2, void *arg3);

extern void fn_80006E10(const char *path);
extern void fn_1_12A2D0(s32 value);
extern void fn_1_12A2B8(u32);
extern void fn_1_12AB38(void *arg0);
extern void *fn_1_12AC00(void *arg0);

/* fzgx:begin fn_1_12A290 */
u32 lbl_1_data_40600 = 0xFFFFFFFF;
u32 lbl_1_data_40604 = 0xFFFFFFFF;
char lbl_1_data_40608[] = "archive.c";
char lbl_1_data_40614[] = "ArchiveSetCurrent: id is not used.\n";
char archiveFull[] = "ArchiveAllocARC: Work is full.\n";
char compressedExtension[] = ".lz";
char badFormat[] = "ArchiveAllocARC: Bad archive format.\n";
char missingFile[] = "ArchiveAllocARC: %s doesn't exist.\n";
char headerError[] = "archive_read: Can't get .lz header.\n";
char closeError[] = "archive_read: Can't close .lz file.\n";
char readError[] = "archive_read: Can't read .arc file.\n";
char lbl_1_data_40720[] = "ArchiveFreeARC: Current work is already freed.\n";
char lbl_1_data_40750[] = "alloc_read : Can't open3.";
char lbl_1_data_4076C[] = "archive_open_start_addr: Can't ARCOpen.";

u32 lbl_1_bss_897A0 = 0;
s32 lbl_1_bss_897A4 = 0;
s32 lbl_1_bss_897A8 = 0;
ArchiveTable lbl_1_bss_897AC;
u8 lbl_1_bss_8B2C0[0x20];

u32 fn_1_12A290(s32 index) {
    if (index == -1) {
        return 0;
    }
    return (uintptr_t)lbl_1_bss_897AC.entries[index].data;
}
/* fzgx:end fn_1_12A290 */

/* fzgx:begin fn_1_12A2B8 */
void fn_1_12A2B8(u32 value) {
    lbl_1_bss_897A4 = value;
}
/* fzgx:end fn_1_12A2B8 */

/* fzgx:begin fn_1_12A2C4 */
void fn_1_12A2C4(u32 value) {
    lbl_1_bss_897A8 = value;
}
/* fzgx:end fn_1_12A2C4 */

/* fzgx:begin fn_1_12A2D0 */

// Store the selected entry when it is valid; otherwise report an invalid entry.
void fn_1_12A2D0(s32 value) {
    ArchiveEntry *entry;

    entry = &lbl_1_bss_897AC.entries[value];
    if (entry->active == 1) {
        lbl_1_bss_897A0 = value;
    } else {

        OSPanic(lbl_1_data_40608, 0x5d, lbl_1_data_40614);
    }
}
/* fzgx:end fn_1_12A2D0 */

/* fzgx:begin fn_1_12A32C */
void fn_1_12A32C(void *arg0) {
    fn_1_12A350( (char *)(void *)(arg0), 0);
}
/* fzgx:end fn_1_12A32C */

/* fzgx:begin fn_1_12A350 */

u32 fn_1_12A350(char *name, u32 arg1)
{
    int i;
    ArchiveEntry *base = lbl_1_bss_897AC.entries;
    u8 buf[0x60];

    for (i = 0; i < 64; i++) {
        if (base[i].active == 0) {
            lbl_1_bss_897A0 = i;
            goto found; /* skip panic when a free slot exists */
        }
    }
    OSPanic(lbl_1_data_40608, 0x7f, archiveFull);
found:
    if (fn_1_45730(name, buf) == 1) {
        int len = strlen(name);
        u32 flag;
        if (len >= 3 && strncmp(&name[len - 3], compressedExtension, 3) == 0) {
            flag = 1;
        } else {
            flag = 0;
        }
        if (fn_8006A3DC((ARCHeader *)fn_1_12A4B0(buf, flag, arg1),
                        &lbl_1_bss_897AC.entries[lbl_1_bss_897A0].handle) == 0) {
            OSPanic(lbl_1_data_40608, 0x94, badFormat);
        }
    } else {
        OSPanic(lbl_1_data_40608, 0x97, missingFile);
    }
    {
        u32 slot = lbl_1_bss_897A0;
        lbl_1_bss_897AC.entries[slot].active = 1;
        return slot;
    }
}
/* fzgx:end fn_1_12A350 */

/* fzgx:begin fn_1_12A4B0 */
u32 fn_1_12A4B0(void *arg0, s32 arg1, s32 arg2) {
    void *tmp2;
    u32 size;
    void *hp;
    ArchiveEntry *e;
    void *tmp;

    if (arg1 != 0) {
        u32 aligned;

        if (fn_1_458A0(arg0, lbl_1_bss_8B2C0, 0x20, 0) < 0) {
            OSPanic(lbl_1_data_40608, 0xB9, headerError);
        }
        /* The archive header stores two little-endian 32-bit words. */
        hp = lbl_1_bss_8B2C0;
        (void)PPC_LWBRX(hp, 0);
        size = PPC_LWBRX(hp, 4);
        aligned = (size + 0x1F) & ~0x1F;
        if (arg2 != 0) {
            tmp = fn_1_45D0((uintptr_t)lbl_801A6410, aligned, lbl_1_data_40608, 0xC1);
            tmp2 = fn_1_45D0((uintptr_t)lbl_801A6410, aligned, lbl_1_data_40608, 0xC2);
            e = lbl_1_bss_897AC.entries;
            e += lbl_1_bss_897A0;
            e->data = tmp2;
            fn_1_46B4((uintptr_t)lbl_801A6410, (uintptr_t)tmp, lbl_1_data_40608, 0xC3);
        } else {
            tmp = fn_1_45D0((uintptr_t)lbl_801A6410, aligned, lbl_1_data_40608, 0xC5);
            e = lbl_1_bss_897AC.entries;
            e += lbl_1_bss_897A0;
            e->data = tmp;
        }
        if (fn_1_45850(arg0) == 0) {
            OSPanic(lbl_1_data_40608, 0xD2, closeError);
            return 0;
        }
        fn_1_12FD4(arg0, lbl_1_bss_897AC.entries[lbl_1_bss_897A0].data);
        DCFlushRange(lbl_1_bss_897AC.entries[lbl_1_bss_897A0].data, aligned);
    } else {
        u32 aligned;

        aligned = ((u32)fn_1_45B2C(arg0) + 0x1F) & ~0x1F;
        tmp = fn_1_45D0((uintptr_t)lbl_801A6410, (aligned + 0x1F) & ~0x1F, lbl_1_data_40608, 0xF2);
        e = lbl_1_bss_897AC.entries;
        e += lbl_1_bss_897A0;
        e->data = tmp;
        if (fn_1_458A0(arg0, e->data, aligned, 0) < 0) {
            OSPanic(lbl_1_data_40608, 0xF5, readError);
        }
        fn_1_45850(arg0);
    }

    return (uintptr_t)lbl_1_bss_897AC.entries[lbl_1_bss_897A0].data;
}
/* fzgx:end fn_1_12A4B0 */

/* fzgx:begin fn_1_12A6D8 */
s32 fn_1_12A6D8(void *arg0) {
    ARCFileInfo local;
    if (fn_8006A480(&lbl_1_bss_897AC.entries[lbl_1_bss_897A0].handle, arg0, &local) != 0) {
        return (s32)fn_8006A998(&local);
    }
    return 0;
}
/* fzgx:end fn_1_12A6D8 */

/* fzgx:begin fn_1_12A734 */
void fn_1_12A734(s32 idx) {
    if (lbl_1_bss_897AC.entries[idx].active == 1) {
        fn_1_46B4((uintptr_t)lbl_801A6410, (uintptr_t)lbl_1_bss_897AC.entries[idx].data, lbl_1_data_40608, 0x145);
        lbl_1_bss_897AC.entries[idx].active = 0;
    } else {
        OSPanic(lbl_1_data_40608, 0x149, lbl_1_data_40720);
    }
}
/* fzgx:end fn_1_12A734 */

/* fzgx:begin fn_1_12A7C4 */
s32 fn_1_12A7C4(void *arg0, void *arg1, void *arg2) {
    void *result;
    ARCFileInfo work;
    u8 info[0x60];

    if (lbl_1_bss_897A4 != 0) {
        s32 count = lbl_1_bss_897A0;
        if (fn_8006A480(&lbl_1_bss_897AC.entries[count].handle, arg0, &work) != 0) {
            result = fn_8006A998(&work);
        } else {
            result = 0;
        }
        if (result != 0) {
            fn_80008BA8( (void *)((u32)arg1), (void *)((u32)result), (u32)arg2);
        } else {
            return 0;
        }
    } else {
        if (fn_1_45730(arg0, info) != 0) {
            s32 aligned;
            aligned = (fn_1_45B2C(info) + 0x1F) & ~0x1F;
            fn_1_458A0(info, arg1, aligned, 0);
            fn_1_45850(info);
        }
    }

    return 1;
}
/* fzgx:end fn_1_12A7C4 */

/* fzgx:begin fn_1_12A8A4 */
s32 fn_1_12A8A4(u32 arg0, void *arg1) {
    void *result;
    ARCFileInfo work;
    u8 info[0x60];

    if (lbl_1_bss_897A4 != 0) {
        s32 count = lbl_1_bss_897A0;
        if (fn_8006A480(&lbl_1_bss_897AC.entries[count].handle,
                        (void *)arg0, &work) != 0) {
            result = fn_8006A998(&work);
        } else {
            result = 0;
        }
        *(void **)arg1 = result;
        if (*(void **)arg1 == 0) {
            return 0;
        }
    } else {
        if (fn_1_45730((void *)arg0, info) != 0) {
            s32 aligned;
            aligned = (fn_1_45B2C(info) + 0x1F) & ~0x1F;
            *(void **)arg1 = (void *)fn_1_45D0((*(u32 *)&lbl_801A6410), aligned,
                                       lbl_1_data_40608, 0x188);
            fn_1_458A0(info, *(void **)arg1, aligned, 0);
            fn_1_45850(info);
        } else {
            OSPanic(lbl_1_data_40608, 0x18C, lbl_1_data_40750);
        }
    }

    return 1;
}
/* fzgx:end fn_1_12A8A4 */

/* fzgx:begin fn_1_12A9BC */
s32 fn_1_12A9BC(void *arg0, void *arg1) {
    void *result;
    s32 ok = 1;
    ARCFileInfo work;
    u8 info[0x50];

    if (lbl_1_bss_897A4 != 0) {
        s32 count = lbl_1_bss_897A0;
        if (fn_8006A480(&lbl_1_bss_897AC.entries[count].handle,
                        arg0, &work) != 0) {
            result = fn_8006A998(&work);
        } else {
            result = 0;
        }
        *(void **)arg1 = result;
        if (*(void **)arg1 == 0) {
            ok = 0;
        }
    } else {
        if (fn_1_45730(arg0, info) != 0) {
{
    s32 aligned;
            aligned = (fn_1_45B2C(info) + 0x1F) & ~0x1F;
            *(void **)arg1 = (void *)fn_1_45D0((*(u32 *)&lbl_801A6410), aligned,
                                       lbl_1_data_40608, 0x1AC);
            fn_1_458A0(info, *(void **)arg1, aligned, 0);
}
            fn_1_45850(info);
        } else {
            ok = 0;
        }
    }

    return ok;
}
/* fzgx:end fn_1_12A9BC */

/* fzgx:begin fn_1_12AAC8 */
void fn_1_12AAC8(void *arg0) {
    ARCFileInfo local_8;
    ARCHandle *obj;

    obj = &lbl_1_bss_897AC.entries[lbl_1_bss_897A0].handle;
    if (fn_8006A480(obj, arg0, &local_8) == 0) {
        OSPanic(lbl_1_data_40608, 0x1BE, lbl_1_data_4076C);
    }
    fn_8006A9AC(&local_8);
}
/* fzgx:end fn_1_12AAC8 */

/* fzgx:begin fn_1_12AB38 */
void fn_1_12AB38(void *arg0) {
    if (lbl_1_bss_897A4 != 0) {
        s32 index = lbl_1_bss_897A0;
        fn_8006A9B4(&lbl_1_bss_897AC.entries[index].handle, arg0);
        if (lbl_1_bss_897A8 != 0) {
            fn_80006E10(arg0);
        }
    } else {
        fn_80006E10(arg0);
    }
}
/* fzgx:end fn_1_12AB38 */

/* fzgx:begin fn_1_12ABB4 */
// Register the archive table only on its first use.
void fn_1_12ABB4(void *archive) {
    if (lbl_1_bss_897A4 == 0) {
        fn_1_46B4((u32)lbl_801A6410, (u32)archive, lbl_1_data_40608, 0x1e0);
    }
}
/* fzgx:end fn_1_12ABB4 */

/* fzgx:begin fn_1_12AC00 */
void *fn_1_12AC00(void *arg0) {
    return fn_1_12AC28(arg0, 0, 0);
}
/* fzgx:end fn_1_12AC00 */

/* fzgx:begin fn_1_12AC28 */
void *fn_1_12AC28(void *arg0, void **arg1, void **arg2) {
    void *ret;
    void *lookup;
    void *archive;
    ARCFileInfo info1;
    ARCFileInfo info2;

    if (lbl_1_bss_897A4 != 0) {
        if (fn_8006A480(&lbl_1_bss_897AC.entries[lbl_1_bss_897A0].handle, arg0, &info1) != 0) {
            lookup = fn_8006A998(&info1);
        } else {
            lookup = 0;
        }
        archive = lookup;
        if (lookup != 0) {
            if (arg1 != 0 && arg2 != 0) {
                if (fn_8006A480(&lbl_1_bss_897AC.entries[lbl_1_bss_897A0].handle, arg0, &info2) == 0) {
                    OSPanic(lbl_1_data_40608, 0x1be, lbl_1_data_4076C);
                }
                *arg2 = (void *)fn_8006A9AC(&info2);
                if (*arg2 != 0) {
                    *arg1 = (void *)fn_1_4630(lbl_801A6410, *arg2,
                        lbl_1_data_40608, 0x1fc);
                    fn_80008BA8(*arg1, lookup, (u32)*arg2);
                    archive = *arg1;
                }
                ret = fn_1_D38A4(archive, 0);
            } else {
                ret = fn_1_D38A4(lookup, 0);
            }
        } else if (lbl_1_bss_897A8 != 0) {
            ret = fn_1_D3884(arg0);
        } else {
            ret = 0;
        }
    } else {
        ret = fn_1_D3884(arg0);
    }
    return ret;
}
/* fzgx:end fn_1_12AC28 */

/* fzgx:begin fn_1_12ADA0 */
s32 fn_1_12ADA0(void *arg0, void *arg1) {
    return fn_1_12ADC8(arg0, arg1, 0, 0);
}
/* fzgx:end fn_1_12ADA0 */

/* fzgx:begin fn_1_12ADC8 */
s32 fn_1_12ADC8(void *arg0, void *arg1, void *arg2, void *arg3) {
    ARCFileInfo loc_14;
    ARCFileInfo loc_8;
    u32 v0;
    u32 v26;

    if (lbl_1_bss_897A4 != 0) {
        if (fn_8006A480(&lbl_1_bss_897AC.entries[lbl_1_bss_897A0].handle, arg0, &loc_14) != 0) {
            v0 = (u32)fn_8006A998(&loc_14);
        } else {
            v0 = 0;
        }
        v26 = v0;
        if (v0 != 0) {
            if ((arg2 != 0) && (arg3 != 0)) {
                if (fn_8006A480(&lbl_1_bss_897AC.entries[lbl_1_bss_897A0].handle, arg0, &loc_8) == 0) {
                    OSPanic(lbl_1_data_40608, 0x1BE, lbl_1_data_4076C);
                }
                *(u32 *)arg3 = (u32)fn_8006A9AC(&loc_8);
                if (*(u32 *)arg3 != 0) {
                    *(u32 *)arg2 = fn_1_4630(lbl_801A6410, *(u32 *)arg3, lbl_1_data_40608, 0x22A);
                    fn_80008BA8((void *)*(u32 *)arg2, (void *)v0, *(u32 *)arg3);
                    v26 = *(u32 *)arg2;
                }
                return fn_1_D35B0((void *)v26, 0, arg1);
            }
            return fn_1_D35B0((void *)v0, 0, arg1);
        }
        if (lbl_1_bss_897A8 != 0) {
            return fn_1_D358C(arg0, arg1);
        }
        return 0;
    }
    return fn_1_D358C(arg0, arg1);
}

/* fzgx:end fn_1_12ADC8 */

/* fzgx:begin fn_1_12AF50 */
u32 fn_1_12AF50(u32 value) {
    u32 old_value = lbl_1_data_40600;
    lbl_1_data_40600 = value;
    return old_value;
}
/* fzgx:end fn_1_12AF50 */

/* fzgx:begin fn_1_12AF64 */
u32 fn_1_12AF64(void) {
    u32 value;

    value = lbl_1_data_40600;
    lbl_1_data_40600 = -1;
    return value;
}
/* fzgx:end fn_1_12AF64 */
