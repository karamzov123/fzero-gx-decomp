/* Previously matched Japan/PAL units of load.c, retained until that TU matches those releases as one unit. */
#include "types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/load.h"
#include "dolphin/dvd.h"
#include "sdk_addresses.h"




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

typedef struct Fn464BCEntry {
    u32 unk_00;
    u32 unk_04;
    u32 unk_08;
} Fn464BCEntry;

typedef struct Fn464BCObject {
    u8 unk_00[4];
    Fn464BCEntry *unk_04;
    u8 unk_08[8];
    u8 *unk_10;
} Fn464BCObject;

typedef struct fn_1_45BF0_LoadEntry {
    u32 unk_0;
    u32 unk_4;
    u32 unk_8;
    u32 unk_c;
} fn_1_45BF0_LoadEntry;

typedef struct {
    u8 pad_0[8];
    u32 aram;
    u32 end;
} LoadArchive;

typedef void (*fn_1_458A0_Sig_ARQPostRequest_ARQCallback)(u32 pointerToARQRequest);

typedef struct fn_1_458A0_Sig_ARQPostRequest_ARQRequest {
    struct fn_1_458A0_Sig_ARQPostRequest_ARQRequest *next;
    u32 owner;
    u32 type;
    u32 priority;
    u32 source;
    u32 dest;
    u32 length;
    fn_1_458A0_Sig_ARQPostRequest_ARQCallback callback;
} fn_1_458A0_Sig_ARQPostRequest_ARQRequest;

typedef void (*fn_1_45E98_Sig_ARQPostRequest_ARQCallback)(u32);

typedef struct fn_1_45E98_Sig_ARQPostRequest_ARQRequest {
    struct fn_1_45E98_Sig_ARQPostRequest_ARQRequest *next;
    u32 owner;
    u32 type;
    u32 priority;
    u32 source;
    u32 dest;
    u32 length;
    fn_1_45E98_Sig_ARQPostRequest_ARQCallback callback;
} fn_1_45E98_Sig_ARQPostRequest_ARQRequest;

typedef struct {
    void *header;
    void *data;
    void *table;
    u32 count;
    void *end;
    u32 unk_14;
    u32 unk_18;
} Fn8006A3DCResult;

typedef struct Sig_fn_8006A3DC_Fn8006A3DCHeader {
    u32 magic;
    u32 data_offset;
    u32 unk_8;
    u32 table_offset;
} Sig_fn_8006A3DC_Fn8006A3DCHeader;

typedef struct Sig_fn_8006A3DC_Fn8006A3DCResult {
    void *header, *data, *table;
    u32 count;
    void *end;
    u32 unk_14;
    u32 unk_18;
} Sig_fn_8006A3DC_Fn8006A3DCResult;
extern s32 fn_1_45E84(s32);
extern fn_1_45BF0_LoadEntry *fn_1_45BF0(u32 size);
extern void fn_1_45BE0(void);
extern void fn_1_45BA4(s32);
extern void fn_1_451D4(void);
extern int fn_1_46144(LoadArchive *archive, s32 locked, s32 named);
extern void *memset(void *, int, u32);
extern u32 fn_80006C2C(s32 arg0, u32 arg1);
extern void *fn_80006DE8(void *);
extern u32 fn_80006CE4(u32);
extern u32 fn_80006DAC(void *, void *, u32, u32, void *, void *, u32);
extern void ARQPostRequest(ARQRequest *request, u32 owner, u32 type, u32 priority, u32 source, u32 dest, u32 length, ARQCallback callback);
extern void OSPanic(const char *file, int line, const char *msg, ...);
extern void fn_1_45E98(u32 arg0, void *arg1);
extern s32 fn_8000700C();
extern void DCInvalidateRange(void *, u32);
extern void fn_1_45890(void);
extern void fn_1_D3214(void);
extern int fn_1_45AD4(void);
extern u32 fn_80006D1C(void *arg0);
extern void fn_1_45A58(u32 arg0);
extern u32 lbl_1_bss_3DCE4[17];
extern void *fn_80006DFC(void *arg);
extern void fn_1_3BDC(u32 arg0);
extern void fn_8000659C(void);
extern u32 lbl_1_bss_384C4;
extern u32 fn_1_46A8C(u32 value);
extern u32 lbl_1_bss_3DCD8;
extern u32 lbl_1_bss_3DD28[179];
extern void fn_1_47EE4(s32 index);
extern void fn_1_485C8(u32 arg0);
extern void fn_1_48140(int index);
extern void fn_1_4DDC0(void);
extern void fn_1_4F724(void);
extern u8 lbl_1_bss_3E024[52];
extern char lbl_1_data_1A3AC[5];
extern char *strcpy(char *dst, const char *src);
extern u32 lbl_801A6410;
extern u32 fn_1_4630();
extern void fn_1_46B4(u32 arg0, u32 arg1, const char *arg2, int arg3);
extern char *strcat(char *dest, const char *src);
extern void fn_1_48004(s32 index, s32 image);
extern int fn_1_45D78(u32 start, u32 size, u32 *out_end, s32 mode);
extern int fn_1_45CD8(int);
extern s32 fn_8006A3DC(void *header, Fn8006A3DCResult *result);
extern void fn_80006FE0(u32 arg0, u32 arg1);
extern s32 fn_8006A554(void *, void *);
extern u8 fn_1_451E4__fzgx_offset_104[];
extern u8 fn_1_451E4__fzgx_offset_110[];
extern u8 fn_1_451E4__fzgx_offset_11C[];
extern u8 fn_1_451E4__fzgx_offset_128[];
extern u8 fn_1_451E4__fzgx_offset_26C[];
extern u8 fn_1_451E4__fzgx_offset_298[];
extern u8 fn_1_451E4__fzgx_offset_39C[];
extern u8 fn_1_451E4__fzgx_offset_3D8[];
extern u8 fn_1_451E4__fzgx_offset_534[];
extern u8 fn_1_451E4__fzgx_offset_64[];
extern u8 fn_1_451E4__fzgx_offset_78[];
extern u8 fn_1_451E4__fzgx_offset_A0[];
extern u8 fn_1_451E4__fzgx_offset_C0[];
extern u8 fn_1_451E4__fzgx_offset_EC[];
extern u8 fn_1_451E4__fzgx_offset_F8[];
extern u32 fn_1_46EC8(void);
extern u32 fn_1_46ED8(void);
extern void fn_1_464BC(Fn464BCObject *object, u32 index, void *arg2, void *arg3);
extern void OSReport(const char *msg, ...);
extern u32 fn_1_467F4(void);
extern void fn_1_469BC(void);
extern u32 lbl_1_bss_958[2];
extern void fn_80074918(u8 arg0, s32 arg1, u8 arg2);
extern void fn_80074788(u32 arg0);
extern void fn_80074660(u32 arg0);
extern void fn_80073678(u32 arg0);
extern void fn_80073C6C(s32 index);
extern void fn_800747D0(u32 arg0, u32 arg1, s32 arg2, s32 arg3, u32 arg4, s32 arg5, s32 arg6);
extern void fn_80072AB0(s32 arg0, s32 arg1, s32 arg2);
extern void fn_800734A8(u32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern void fn_80072C24(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern void fn_80072D64(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5);
extern void fn_80072CC4(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern void fn_80072E20(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5);
extern void fn_800728A8(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern void fn_80072864(u32 arg0);
extern void fn_8007245C(u32 value);
extern u32 fn_800371F8(u32, void *);
extern void fn_8003462C(u32 type, u32 vtxfmt, u16 nverts);

/* fzgx:begin fn_1_46A60 */
void fn_1_46A60(void) {
    fn_1_46A8C(lbl_1_bss_3DCDC);
}
/* fzgx:end fn_1_46A60 */

/* fzgx:begin fn_1_46A8C */
typedef struct {
    u32 type;
    u32 value;
    u32 unk_8;
} Entry;

typedef struct {
    u32 unk_0;
    u32 unk_4;
    u8 unk_8[0x4010];
    Entry entries[0x200];
} State;


u32 fn_1_46A8C(u32 value) {
    State *base;
    s32 next;
    s32 current;
    u32 initial;
    u32 arg;
    Entry *entry;

    base = (State *)&lbl_1_bss_384C0;
    arg = value;
    initial = base->unk_0;
    next = initial + 1;
    current = initial;
    if (next >= 0x200) {
        next = 0;
    }

    if ((s32)base->unk_4 == next) {
        return -1;
    }

    if (arg < fn_1_46EC8() || arg > fn_1_46ED8()) {
        arg = fn_1_46EC8();
    }

    entry = base->entries;
    entry += base->unk_0;
    base->unk_0 = next;
    entry->type = 0xb;
    entry->value = arg;

    return current;
}
/* fzgx:end fn_1_46A8C */

/* fzgx:begin fn_1_45CD8 */
int fn_1_45CD8(int index) {
    s32 j;

    for (j = 0; j < 0x400; j++) {
        index++;
        if ((&lbl_1_bss_384D8.unk_0)[index * 4] == 0) {
            return index;
        }
        if (index >= 0x400) {
            index = 0;
        }
    }

    return index;
}
/* fzgx:end fn_1_45CD8 */

/* fzgx:begin fn_1_45D78 */
typedef struct {
    u32 unk_0;
    u32 unk_4;
    u32 unk_8;
    u32 unk_C;
} fn_1_45D78_LoadEntry;

int fn_1_45D78(u32 start, u32 size, u32 *out_end, s32 mode) {
    u32 limit;
    fn_1_45D78_LoadEntry *entry;
    u32 i;
    u32 total;
    u32 end;

    limit = start + size;
    entry = (fn_1_45D78_LoadEntry *)&lbl_1_bss_384D8;
    total = -1;
    for (i = 0; i < 0x400; i++, entry++) {
        if (entry->unk_0 != 0) {
            if (entry->unk_8 < limit) {
                end = entry->unk_8 + entry->unk_C;
                if (end > start) {
                    if (mode == 0 && (entry->unk_0 & 0x10000000) != 0) {
                        if (out_end != 0) {
                            *out_end = end;
                        }
                        return 0;
                    }
                    entry->unk_0 = 0;
                    if (total == (u32)-1) {
                        total = 0;
                    }
                    total += entry->unk_C;
                }
            }
        }
    }
    return total;
}
/* fzgx:end fn_1_45D78 */

/* fzgx:begin fn_1_45E84 */
s32 fn_1_45E84(s32 value) {
    value += 1;
    if (value >= 0x200) {
        value = 0;
    }
    return value;
}
/* fzgx:end fn_1_45E84 */

/* fzgx:begin fn_1_46C70 */
s32 fn_1_46C70(void) {
    s32 value;
    s32 i;
    Obj_1_bss_384D8 *entry;

    value = fn_8000700C();
    if (value == -1) {
        return -1;
    }

    entry = &lbl_1_bss_384D8;
    for (i = 0; i < 0x400; ) {
        if (entry->unk_0 != 0 && (s32)entry->unk_4 == value) {
            return entry->unk_8;
        }
        i++;
        entry = (Obj_1_bss_384D8 *)((u8 *)entry + 0x10);
    }
    return -1;
}
/* fzgx:end fn_1_46C70 */

/* fzgx:begin fn_1_46DC4 */
s32 fn_1_46DC4(s32 value) {
    u8 *entry;
    s32 count;
    s32 i;

    count = 0;
    value = fn_8000700C( (const char *)(s32)(value));
    entry = (u8 *)&lbl_1_bss_384D8;
    for (i = 0; i < 1024; i++, entry += 0x10) {
        if ((((Obj_1_bss_384D8 *)entry)->unk_0 & 0x10000000) != 0 &&
            (s32)((Obj_1_bss_384D8 *)entry)->unk_4 == value) {
            ((Obj_1_bss_384D8 *)entry)->unk_0 &= ~0x10000000;
            count++;
        }
    }
    return count;
}
/* fzgx:end fn_1_46DC4 */

/* fzgx:begin fn_1_46EA8 */
void fn_1_46EA8(u32 value) {
    lbl_1_bss_3DD28[0] = value;
}
/* fzgx:end fn_1_46EA8 */

/* fzgx:begin fn_1_46EB4 */
void fn_1_46EB4(u32 value, u32 value2) {
    lbl_1_bss_3DCDC = value;
    lbl_1_bss_3DFF4.unk_0 = value2;
}
/* fzgx:end fn_1_46EB4 */

/* fzgx:begin fn_1_46EC8 */
// Returns the current load-state value.
u32 fn_1_46EC8(void) {
    return lbl_1_bss_3DCDC;
}
/* fzgx:end fn_1_46EC8 */

/* fzgx:begin fn_1_46ED8 */
u32 fn_1_46ED8(void) {
    return lbl_1_bss_3DFF4.unk_0;
}
/* fzgx:end fn_1_46ED8 */

/* fzgx:begin fn_1_45730 noprologue */
#include "types.h"
#include "rel/main_rel/load.h"

extern int fn_1_45E98(void *arg0, void **result);
extern int fn_8000700C(void *arg0);
extern int fn_80006C2C(int status, void *arg0);

typedef struct {
    u32 flags;
    s32 unk_4;
    u32 unk_8;
    u32 unk_C;
} LoadEntry;

typedef struct {
    u32 unk_0;
    u8 pad_4[0x48];
    LoadEntry entry;
} LoadResult;

int fn_1_45730(void *arg0, LoadResult *result) {
    LoadEntry *entry;
    int status;
    int i;

    status = fn_1_45E98(arg0, (void **)&entry);
    if (status >= 0) {
        result->unk_0 = 1;
        result->entry = *entry;
        return 1;
    }

    if (status < 0) {
        status = fn_8000700C(arg0);
    }
    if (status < 0) {
        return 0;
    }

    entry = (LoadEntry *)&lbl_1_bss_384D8;
    for (i = 0; i < 0x400; i++) {
        if ((entry->flags & 0x40000000) != 0 &&
            (entry->flags & 0x08000000) == 0 &&
            entry->unk_4 == status) {
            result->unk_0 = 1;
            result->entry = *entry;
            return 1;
        }
        entry++;
    }

    result->unk_0 = 0;
    return fn_80006C2C(status, (u8 *)result + 4);
}
/* fzgx:end fn_1_45730 */

/* fzgx:begin fn_1_45850 noprologue */
#include "types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/load.h"
#include "dolphin/dvd.h"
#include "sdk_addresses.h"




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

typedef struct Fn464BCEntry {
    u32 unk_00;
    u32 unk_04;
    u32 unk_08;
} Fn464BCEntry;

typedef struct Fn464BCObject {
    u8 unk_00[4];
    Fn464BCEntry *unk_04;
    u8 unk_08[8];
    u8 *unk_10;
} Fn464BCObject;

typedef struct fn_1_45BF0_LoadEntry {
    u32 unk_0;
    u32 unk_4;
    u32 unk_8;
    u32 unk_c;
} fn_1_45BF0_LoadEntry;

typedef struct {
    u8 pad_0[8];
    u32 aram;
    u32 end;
} LoadArchive;

typedef void (*fn_1_45E98_Sig_ARQPostRequest_ARQCallback)(u32);

typedef struct fn_1_45E98_Sig_ARQPostRequest_ARQRequest {
    struct fn_1_45E98_Sig_ARQPostRequest_ARQRequest *next;
    u32 owner;
    u32 type;
    u32 priority;
    u32 source;
    u32 dest;
    u32 length;
    fn_1_45E98_Sig_ARQPostRequest_ARQCallback callback;
} fn_1_45E98_Sig_ARQPostRequest_ARQRequest;

typedef struct {
    void *header;
    void *data;
    void *table;
    u32 count;
    void *end;
    u32 unk_14;
    u32 unk_18;
} Fn8006A3DCResult;

typedef struct Sig_fn_8006A3DC_Fn8006A3DCHeader {
    u32 magic;
    u32 data_offset;
    u32 unk_8;
    u32 table_offset;
} Sig_fn_8006A3DC_Fn8006A3DCHeader;

typedef struct Sig_fn_8006A3DC_Fn8006A3DCResult {
    void *header, *data, *table;
    u32 count;
    void *end;
    u32 unk_14;
    u32 unk_18;
} Sig_fn_8006A3DC_Fn8006A3DCResult;

typedef void (*Sig_ARQPostRequest_ARQCallback)(u32);

typedef struct Sig_ARQPostRequest_ARQRequest {
    struct Sig_ARQPostRequest_ARQRequest *next;
    u32 owner;
    u32 type;
    u32 priority;
    u32 source;
    u32 dest;
    u32 length;
    Sig_ARQPostRequest_ARQCallback callback;
} Sig_ARQPostRequest_ARQRequest;
extern void fn_1_46EB4(u32, u32);
extern u32 lbl_1_bss_958[2];
extern u32 lbl_1_bss_384CC;
extern s32 fn_1_45E84(s32 value);
extern fn_1_45BF0_LoadEntry *fn_1_45BF0(u32 size);
extern void fn_1_45BE0(void);
extern void fn_1_45BA4(s32 value);
extern void fn_1_451D4(void);
extern int fn_1_46144(LoadArchive *archive, s32 locked, s32 named);
extern void *memset(void *, int, u32);
extern u32 fn_80006C2C(s32 arg0, u32 arg1);
extern void *fn_80006DE8(void *);
extern u32 fn_80006CE4(u32);
extern u32 fn_80006DAC(void *, void *, u32, u32, void *, void *, u32);
extern void ARQPostRequest(ARQRequest *request, u32 owner, u32 type, u32 priority, u32 source, u32 dest, u32 length, ARQCallback callback);
extern void OSPanic(const char *file, int line, const char *msg, ...);
extern void fn_1_45E98(u32 arg0, void *arg1);
extern s32 fn_8000700C();
extern void fn_1_45A58(u32 arg0);
extern void DCInvalidateRange(void *, u32);
extern void fn_1_D3214(void);
extern void fn_1_45890(void);
extern s32 fn_8006A3DC(void *header, Fn8006A3DCResult *result);
extern void fn_80006FE0(void *arg0, u32 arg1);
extern char *strcat(char *dest, const char *src);
extern s32 fn_8006A554(void *, void *);
extern u8 fn_1_451E4__fzgx_offset_104[];
extern u8 fn_1_451E4__fzgx_offset_110[];
extern u8 fn_1_451E4__fzgx_offset_11C[];
extern u8 fn_1_451E4__fzgx_offset_128[];
extern u8 fn_1_451E4__fzgx_offset_26C[];
extern u8 fn_1_451E4__fzgx_offset_298[];
extern u8 fn_1_451E4__fzgx_offset_39C[];
extern u8 fn_1_451E4__fzgx_offset_3D8[];
extern u8 fn_1_451E4__fzgx_offset_534[];
extern u8 fn_1_451E4__fzgx_offset_64[];
extern u8 fn_1_451E4__fzgx_offset_78[];
extern u8 fn_1_451E4__fzgx_offset_A0[];
extern u8 fn_1_451E4__fzgx_offset_C0[];
extern u8 fn_1_451E4__fzgx_offset_EC[];
extern u8 fn_1_451E4__fzgx_offset_F8[];
extern char *strcpy(char *dst, const char *src);
extern u32 fn_1_46EC8(void);
extern u32 fn_1_46ED8(void);
extern u32 lbl_1_bss_3DCE4[17];
extern void *fn_80006DFC(void *arg);
extern void fn_1_3BDC(u32 arg0);
extern void fn_8000659C(void);
extern u32 lbl_1_bss_384C4;
extern u32 fn_1_46A8C(u32 value);
extern u32 lbl_1_bss_3DCD8;
extern u32 lbl_1_bss_3DD28[179];
extern void fn_1_47EE4(s32 index);
extern void fn_1_485C8(u32 arg0);
extern void fn_1_48140(int index);
extern void fn_1_4DDC0(void);
extern void fn_1_4F724(void);
extern u8 lbl_1_bss_3E024[52];
extern char lbl_1_data_1A3AC[5];
extern u32 lbl_801A6410;
extern u32 fn_1_4630();
extern void fn_1_46B4(int heap, void *allocation, const char *file, int line);
extern void fn_1_48004(s32 index, s32 image);
extern void fn_1_464BC(Fn464BCObject *object, u32 index, void *arg2, void *arg3);
extern void OSReport(const char *msg, ...);
extern int fn_1_45AD4(void);
extern u32 fn_80006D1C(void *arg0);
extern int fn_1_45D78(u32 start, u32 size, u32 *out_end, s32 mode);
extern int fn_1_45CD8(int index);
extern u32 fn_1_467F4(void);
extern void fn_1_469BC(void);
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
extern u32 fn_800371F8(u32, void *);
extern void fn_8003462C(u32 type, u32 vtxfmt, u16 nverts);

struct fn_1_45850_Arg0 {
    u32 unk_0;
};

u32 fn_1_45850(struct fn_1_45850_Arg0 *arg0) {
    u32 v0;
    u32 t0;

    v0 = (u32)arg0;
    switch (arg0->unk_0) {
    case 1:
        v0 = 1;
        break;
    case 0:
    default:
        v0 += 4;
        t0 = fn_80006CE4(v0);
        v0 = t0;
        break;
    }
    return v0;
}
/* fzgx:end fn_1_45850 */

/* fzgx:begin fn_1_45890 noprologue */
// Clear the load-state flag before starting a new load.
void fn_1_45890(void) {
    lbl_1_bss_384D0 = 0;
}
/* fzgx:end fn_1_45890 */

/* fzgx:begin fn_1_458A0 noprologue */
struct fn_1_458A0_Arg0 {
    u32 unk_0;
    u8 pad_4[0x50];
    u32 unk_54;
};

static inline void set_load_flag(void) {
    lbl_1_bss_384D0 = 1;
}

s32 fn_1_458A0(struct fn_1_458A0_Arg0 *arg0, void *arg1, s32 arg2, u32 arg3) {
    ARQRequest req;
    switch (arg0->unk_0) {
    case 1:
        set_load_flag();
        DCInvalidateRange(arg1, arg2);
        ARQPostRequest(&req, 0, 1, 1, arg0->unk_54 + arg3, (u32)arg1, arg2, (ARQCallback)fn_1_45890);
        while (fn_1_45AD4() != 0) {
            fn_1_D3214();
        }
        return arg2;
    default:
        return fn_80006D1C((u8 *)arg0 + 4);
    }
}
/* fzgx:end fn_1_458A0 */

/* fzgx:begin fn_1_45AD4 noprologue */
#include "types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/load.h"
#include "dolphin/dvd.h"
#include "sdk_addresses.h"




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

typedef struct Fn464BCEntry {
    u32 unk_00;
    u32 unk_04;
    u32 unk_08;
} Fn464BCEntry;

typedef struct Fn464BCObject {
    u8 unk_00[4];
    Fn464BCEntry *unk_04;
    u8 unk_08[8];
    u8 *unk_10;
} Fn464BCObject;

typedef struct fn_1_45BF0_LoadEntry {
    u32 unk_0;
    u32 unk_4;
    u32 unk_8;
    u32 unk_c;
} fn_1_45BF0_LoadEntry;

typedef struct {
    u8 pad_0[8];
    u32 aram;
    u32 end;
} LoadArchive;

typedef void (*fn_1_45E98_Sig_ARQPostRequest_ARQCallback)(u32);

typedef struct fn_1_45E98_Sig_ARQPostRequest_ARQRequest {
    struct fn_1_45E98_Sig_ARQPostRequest_ARQRequest *next;
    u32 owner;
    u32 type;
    u32 priority;
    u32 source;
    u32 dest;
    u32 length;
    fn_1_45E98_Sig_ARQPostRequest_ARQCallback callback;
} fn_1_45E98_Sig_ARQPostRequest_ARQRequest;

typedef struct {
    void *header;
    void *data;
    void *table;
    u32 count;
    void *end;
    u32 unk_14;
    u32 unk_18;
} Fn8006A3DCResult;

typedef struct Sig_fn_8006A3DC_Fn8006A3DCHeader {
    u32 magic;
    u32 data_offset;
    u32 unk_8;
    u32 table_offset;
} Sig_fn_8006A3DC_Fn8006A3DCHeader;

typedef struct Sig_fn_8006A3DC_Fn8006A3DCResult {
    void *header, *data, *table;
    u32 count;
    void *end;
    u32 unk_14;
    u32 unk_18;
} Sig_fn_8006A3DC_Fn8006A3DCResult;

typedef void (*Sig_ARQPostRequest_ARQCallback)(u32);

typedef struct Sig_ARQPostRequest_ARQRequest {
    struct Sig_ARQPostRequest_ARQRequest *next;
    u32 owner;
    u32 type;
    u32 priority;
    u32 source;
    u32 dest;
    u32 length;
    Sig_ARQPostRequest_ARQCallback callback;
} Sig_ARQPostRequest_ARQRequest;
extern void fn_1_46EB4(u32, u32);
extern u32 lbl_1_bss_958[2];
extern u32 lbl_1_bss_384CC;
extern s32 fn_1_45E84(s32 value);
extern fn_1_45BF0_LoadEntry *fn_1_45BF0(u32 size);
extern void fn_1_45BE0(void);
extern void fn_1_45BA4(s32 value);
extern void fn_1_451D4(void);
extern int fn_1_46144(LoadArchive *archive, s32 locked, s32 named);
extern void *memset(void *, int, u32);
extern u32 fn_80006C2C(s32 arg0, u32 arg1);
extern void *fn_80006DE8(void *);
extern u32 fn_80006CE4(u32);
extern u32 fn_80006DAC(void *, void *, u32, u32, void *, void *, u32);
extern void ARQPostRequest(ARQRequest *request, u32 owner, u32 type, u32 priority, u32 source, u32 dest, u32 length, ARQCallback callback);
extern void OSPanic(const char *file, int line, const char *msg, ...);
extern void fn_1_45E98(u32 arg0, void *arg1);
extern s32 fn_8000700C();
extern void fn_1_45A58(u32 arg0);
extern void DCInvalidateRange(void *, u32);
extern void fn_1_D3214(void);
extern void fn_1_45890(void);
extern s32 fn_8006A3DC(void *header, Fn8006A3DCResult *result);
extern void fn_80006FE0(void *arg0, u32 arg1);
extern char *strcat(char *dest, const char *src);
extern s32 fn_8006A554(void *, void *);
extern u8 fn_1_451E4__fzgx_offset_104[];
extern u8 fn_1_451E4__fzgx_offset_110[];
extern u8 fn_1_451E4__fzgx_offset_11C[];
extern u8 fn_1_451E4__fzgx_offset_128[];
extern u8 fn_1_451E4__fzgx_offset_26C[];
extern u8 fn_1_451E4__fzgx_offset_298[];
extern u8 fn_1_451E4__fzgx_offset_39C[];
extern u8 fn_1_451E4__fzgx_offset_3D8[];
extern u8 fn_1_451E4__fzgx_offset_534[];
extern u8 fn_1_451E4__fzgx_offset_64[];
extern u8 fn_1_451E4__fzgx_offset_78[];
extern u8 fn_1_451E4__fzgx_offset_A0[];
extern u8 fn_1_451E4__fzgx_offset_C0[];
extern u8 fn_1_451E4__fzgx_offset_EC[];
extern u8 fn_1_451E4__fzgx_offset_F8[];
extern char *strcpy(char *dst, const char *src);
extern u32 fn_1_46EC8(void);
extern u32 fn_1_46ED8(void);
extern u32 lbl_1_bss_3DCE4[17];
extern void *fn_80006DFC(void *arg);
extern void fn_1_3BDC(u32 arg0);
extern void fn_8000659C(void);
extern u32 lbl_1_bss_384C4;
extern u32 fn_1_46A8C(u32 value);
extern u32 lbl_1_bss_3DCD8;
extern u32 lbl_1_bss_3DD28[179];
extern void fn_1_47EE4(s32 index);
extern void fn_1_485C8(u32 arg0);
extern void fn_1_48140(int index);
extern void fn_1_4DDC0(void);
extern void fn_1_4F724(void);
extern u8 lbl_1_bss_3E024[52];
extern char lbl_1_data_1A3AC[5];
extern u32 lbl_801A6410;
extern u32 fn_1_4630();
extern void fn_1_46B4(int heap, void *allocation, const char *file, int line);
extern void fn_1_48004(s32 index, s32 image);
extern void fn_1_464BC(Fn464BCObject *object, u32 index, void *arg2, void *arg3);
extern void OSReport(const char *msg, ...);
extern int fn_1_45AD4(void);
extern u32 fn_80006D1C(void *arg0);
extern int fn_1_45D78(u32 start, u32 size, u32 *out_end, s32 mode);
extern int fn_1_45CD8(int index);
extern u32 fn_1_467F4(void);
extern void fn_1_469BC(void);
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
extern u32 fn_800371F8(u32, void *);
extern void fn_8003462C(u32 type, u32 vtxfmt, u16 nverts);

// Reports whether loading is already active or any load slot is occupied.
int fn_1_45AD4(void) {
    s8 i;

    if ((s32)lbl_1_bss_384D0 != 0) {
        return 1;
    }

    for (i = 0; i < 16; i++) {
        if ((s32)lbl_1_bss_3DCE4[i] != 0) {
            return 1;
        }
    }

    return 0;
}
/* fzgx:end fn_1_45AD4 */

/* fzgx:begin fn_1_45B2C noprologue */
typedef struct Fn145B2CData {
    s32 kind;
    u8 pad[0x54];
    void *value;
} Fn145B2CData;

void *fn_1_45B2C(Fn145B2CData *data) {
    void *result;
    switch (data->kind) {
    case 1:
        result = data->value;
        break;
    default:
        result = fn_80006DE8(&data->kind + 1);
        break;
    }
    return result;
}
/* fzgx:end fn_1_45B2C */

/* fzgx:begin fn_1_45B68 noprologue */
typedef struct Fn45B68Object {
    s32 state;
    u8 _pad[0x50];
    void *value;
} Fn45B68Object;

void *fn_1_45B68(Fn45B68Object *obj) {
    switch (obj->state) {
    case 1:
        return obj->value;
    default:
        return fn_80006DFC((u8 *)obj + 4);
    }
}
/* fzgx:end fn_1_45B68 */

/* fzgx:begin fn_1_45BA4 noprologue */
void fn_1_45BA4(s32 value) {
    fn_1_D3214();
    lbl_1_bss_384C8 = value & (value >> 31);
}
/* fzgx:end fn_1_45BA4 */

/* fzgx:begin fn_1_45BE0 noprologue */
void fn_1_45BE0(void) {
    lbl_1_bss_384C8 = 0;
}
/* fzgx:end fn_1_45BE0 */

/* fzgx:begin fn_1_45E98 noprologue */
#include "types.h"
#include "rel/main_rel/globals.h"

/* Non-owning view of load.c BSS, through its buffer pointer at +0x586c.
 * Individual retail objects retain their definitions and ownership. */
extern u8 lbl_1_bss_384C0[0x5870];

extern void fn_1_D3214(void);
extern void fn_1_45890(u32);
extern void DCInvalidateRange(void *, u32);
typedef void (*Sig_ARQPostRequest_ARQCallback)(u32);
typedef struct Sig_ARQPostRequest_ARQRequest {
    struct Sig_ARQPostRequest_ARQRequest *next;
    u32 owner;
    u32 type;
    u32 priority;
    u32 source;
    u32 dest;
    u32 length;
    Sig_ARQPostRequest_ARQCallback callback;
} Sig_ARQPostRequest_ARQRequest;
extern void ARQPostRequest(Sig_ARQPostRequest_ARQRequest *, u32, u32, u32, u32, void *, u32, Sig_ARQPostRequest_ARQCallback);
typedef struct Sig_fn_8006A3DC_Fn8006A3DCHeader {
    u32 magic;
    u32 data_offset;
    u32 unk_8;
    u32 table_offset;
} Sig_fn_8006A3DC_Fn8006A3DCHeader;
typedef struct Sig_fn_8006A3DC_Fn8006A3DCResult {
    void *header, *data, *table;
    u32 count;
    void *end;
    u32 unk_14;
    u32 unk_18;
} Sig_fn_8006A3DC_Fn8006A3DCResult;
extern s32 fn_8006A3DC(Sig_fn_8006A3DC_Fn8006A3DCHeader *, Sig_fn_8006A3DC_Fn8006A3DCResult *);
extern void OSPanic(const char *, int, const char *, ...);
extern void fn_80006FE0(char *, u32);
extern void strcat(void *, void *);
extern s32 fn_8006A554(void *, void *);
typedef struct {
    u32 unk_0;
    u32 unk_4;
    u32 unk_8;
    u32 unk_C;
} fn_1_45E98_Entry;
typedef struct {
    char filename[0x88];
    char message[0x14];
    char path[0x10];
} fn_1_45E98_Data;
static inline int is_busy(u8 *base) {
    s8 n;
    if (*(s32 *)(base + 0x10) != 0) return 1;
    for (n = 0; n < 16; n++) {
        if (((s32 *)(base + 0x5824))[n] != 0) return 1;
    }
    return 0;
}

extern u8 fn_1_451E4__fzgx_offset_104[];
extern u8 fn_1_451E4__fzgx_offset_110[];
extern u8 fn_1_451E4__fzgx_offset_11C[];
extern u8 fn_1_451E4__fzgx_offset_128[];
extern u8 fn_1_451E4__fzgx_offset_26C[];
extern u8 fn_1_451E4__fzgx_offset_298[];
extern u8 fn_1_451E4__fzgx_offset_39C[];
extern u8 fn_1_451E4__fzgx_offset_3D8[];
extern u8 fn_1_451E4__fzgx_offset_534[];
extern u8 fn_1_451E4__fzgx_offset_64[];
extern u8 fn_1_451E4__fzgx_offset_78[];
extern u8 fn_1_451E4__fzgx_offset_A0[];
extern u8 fn_1_451E4__fzgx_offset_C0[];
extern u8 fn_1_451E4__fzgx_offset_EC[];
extern u8 fn_1_451E4__fzgx_offset_F8[];
static union {u32 words[34]; char view[0x88];} fzgx_pool_native_lbl_1_data_6730_filename = {{0x6C6F6164, 0x2E630000, 0x63616E6E, 0x6F74206F, 0x70656E20, 0x66696C65, 0x0A000000, 0x63616E6E, 0x6F742072, 0x65616420, 0x66696C65, 0x0A000000, 0x4152414D, 0x20617263, 0x68697665, 0x20657874, 0x656E6420, 0x6572726F, 0x72000000, (u32)fn_1_451E4__fzgx_offset_534, (u32)fn_1_451E4__fzgx_offset_EC, (u32)fn_1_451E4__fzgx_offset_F8, (u32)fn_1_451E4__fzgx_offset_104, (u32)fn_1_451E4__fzgx_offset_110, (u32)fn_1_451E4__fzgx_offset_11C, (u32)fn_1_451E4__fzgx_offset_128, (u32)fn_1_451E4__fzgx_offset_26C, (u32)fn_1_451E4__fzgx_offset_298, (u32)fn_1_451E4__fzgx_offset_39C, (u32)fn_1_451E4__fzgx_offset_3D8, (u32)fn_1_451E4__fzgx_offset_A0, (u32)fn_1_451E4__fzgx_offset_78, (u32)fn_1_451E4__fzgx_offset_C0, (u32)fn_1_451E4__fzgx_offset_64}}; /* fzgx-allow: A1 measured pool bytes and bindings */
static char fzgx_pool_native_lbl_1_data_6730_message[0x14] = {0x6E, 0x6F, 0x74, 0x20, 0x61, 0x72, 0x63, 0x68, 0x69, 0x76, 0x65, 0x20, 0x66, 0x69, 0x6C, 0x65, 0x00, 0x00, 0x00, 0x00}; /* fzgx-allow: A1 measured pool bytes and bindings */
static s8 fzgx_pool_native_lbl_1_data_6730_path[0x10] = {0x2F, 0x00, 0x00, 0x00, 0x4E, 0x6F, 0x74, 0x20, 0x41, 0x52, 0x41, 0x4D, 0x20, 0x41, 0x72, 0x63}; /* fzgx-allow: A1 measured pool bytes and bindings */

void fn_1_45E98(u32 arg0, void *arg1) {
    u8 *base;
    s32 n;
    s32 i;
    s32 result;
    Sig_fn_8006A3DC_Fn8006A3DCHeader *hdr;
    Sig_ARQPostRequest_ARQRequest arq;
    char buf[256];
    fn_1_45E98_Entry *tab;
    u32 key;
    fn_1_45E98_Entry *e;
    s32 tmp_call3;

    base = (u8 *)&lbl_1_bss_384C0;

    e = (fn_1_45E98_Entry *)(base + 0x18);
    result = -1;
    for (i = 0; i < 0x400 && result == -1; i++, e++) {
        if ((e->unk_0 & 0x04000000) != 0) {
            while (is_busy(base)) fn_1_D3214();
            *(u32 *)(base + 0x10) = 1;
            DCInvalidateRange((*(void **)(base + 0x586c)), e->unk_C);
            ARQPostRequest(&arq, 0, 1, 1, e->unk_8, *(void **)(base + 0x586c), e->unk_C, fn_1_45890);
            while (is_busy(base)) fn_1_D3214();
            hdr = *(Sig_fn_8006A3DC_Fn8006A3DCHeader **)(base + 0x586c);
{
    Sig_fn_8006A3DC_Fn8006A3DCResult res;
            tmp_call3 = fn_8006A3DC(hdr, &res);
            if (!tmp_call3) {
                OSPanic(fzgx_pool_native_lbl_1_data_6730_filename.view, 0x370, fzgx_pool_native_lbl_1_data_6730_message);
            }
            fn_80006FE0(buf, 0xff);
            strcat(buf, fzgx_pool_native_lbl_1_data_6730_path);
            strcat(buf, (void *)arg0);
            result = fn_8006A554(&res, buf);
}
            if (result > 0) {
                key = e->unk_8 + *(u32 *)(*(u8 **)(base + 0x586c) + hdr->data_offset + result * 12 + 4);
                tab = (fn_1_45E98_Entry *)(base + 0x18);
                for (n = 0; n < 0x400; n++, tab++) {
                    if ((tab->unk_0 & 0x48000000) == 0x48000000 && tab->unk_8 == key) {
                        *(fn_1_45E98_Entry **)arg1 = tab;
                        break;
                    }
                }
            }
        }
    }
}
/* fzgx:end fn_1_45E98 */

/* fzgx:begin fn_1_469BC noprologue */
#include "types.h"

extern u32 lbl_1_bss_384C0[];

// Clears invalid entries in the load table and mirrors its first value.
void fn_1_469BC(void) {
    u32 *base;
    u32 *entry;
    int i;

    base = lbl_1_bss_384C0;
    entry = base + 6;
    for (i = 0; i < 0x400;) {
        if (entry[0] == ((u32)1 << 31)) {
            entry[0] = 0;
            base[0x1606] = entry[2];
        }
        i++;
        entry += 4;
    }
    base[1] = base[0];
}
/* fzgx:end fn_1_469BC */
