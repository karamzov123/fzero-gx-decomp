/* Previously matched Japan/PAL units of sel_static_disp_c.c, retained until that TU matches those releases as one unit. */
#include "types.h"
#include "game/pad.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/sel_static_disp.h"
#include "font.h"

typedef struct {
    u32 v[8];
} Word8;

typedef struct {
    u8 pad0[0x4];
    f32 unk_4;
    f32 unk_8;
    f32 unk_C;
    f32 unk_10;
    f32 unk_14;
    u8 pad18[0x18];
    s32 unk_30;
    u8 pad34[0x24];
} Sp8;

typedef struct {
    u32 value[22];
} Fn139F18Data;

typedef struct StaticDispParams {
    s32 id;
    f32 x;
    f32 y;
    f32 z;
    u32 unk1[8];
    s32 count;
    u32 unk2[9];
} StaticDispParams;

struct Struct_26F8 {
    u32 unk00;
    f32 unk04;
    f32 unk08;
    f32 unk0C;
    u8 pad10[0x1C];
    f32 unk2C;
    u32 unk30;
    u8 pad34[4];
    u32 unk38;
    u8 pad3C[0x1C];
};

typedef struct {
    const char *p[9];
} PtrTab;

struct fn_1_13F8C4_lbl_801A6410 {
    u32 unk_0;
};

struct fn_1_149C64_lbl_1_bss_8E43C {
    u32 unk_0;
};

struct fn_1_149C64_lbl_1_bss_8E440 {
    u32 unk_0;
};

typedef struct {
    s16 indices[2];
    u8 pad8[4];
    u32 flags;
} Source;

typedef struct {
    s16 index;
    u8 pad2[0x1e];
    char text[0x320];
    void *object;
    void *handle[4];
} Display;

struct Sig_fn_80071718_fn_80071718_Arg0 {
    u8 pad_0[0xC];
    u32 unk_C;
};

struct Sig_fn_800711A8_fn_800711A8_Entry {
    u8 pad_00[0x24];
    void *field_24;
};

struct Sig_fn_800711A8_fn_800711A8_Arg0 {
    s32 count;
    u8 pad_04[4];
    struct Sig_fn_800711A8_fn_800711A8_Entry **entries;
    u8 pad_0C[4];
    u32 field_10;
    void *field_14;
};

typedef struct {
    u8 data[4];
    f32 value;
    u8 tail[8];
} Fn1_14E9E4Entry;

typedef struct fn_1_150C8C_Entry {
    u8 pad[0x68];
    u32 active;
    u8 tail[0x40];
} fn_1_150C8C_Entry;

typedef struct fn_1_150C8C_Object {
    u8 pad_84[0x84];
    s32 count;
    fn_1_150C8C_Entry entries[1];
} fn_1_150C8C_Object;

typedef struct fn_1_150F30_StaticDisp {
    u8 pad_2728[0x2728];
    s32 unk_2728;
    s32 unk_272c;
} fn_1_150F30_StaticDisp;

typedef struct Fn14E09CValue {
    void *value;
} Fn14E09CValue;

typedef struct Fn14E09CRef {
    u8 pad8[8];
    Fn14E09CValue *value;
} Fn14E09CRef;

typedef struct Fn14E09CObj {
    u8 pad344[0x344];
    Fn14E09CRef *ref;
} Fn14E09CObj;

typedef struct DispNode {
    u8 pad[4];
    f32 value;
} DispNode;

typedef struct DispChildList {
    DispNode *child[3];
} DispChildList;

typedef struct DispObject {
    u32 flags;
    u8 pad0[12];
    f32 value;
    u8 pad1[32];
    DispChildList *children;
} DispObject;

typedef struct fn_1_151668_StaticDispEntry {
    f32 first;
    u8 pad0[0x18];
    f32 values[3];
    DispObject *object;
    u8 active;
    u8 scale_first;
    u8 scale_second;
    u8 clear_flag;
    u8 pad2[0x0c];
} fn_1_151668_StaticDispEntry;

typedef struct fn_1_151668_StaticDisp {
    u8 pad0[0x1830];
    fn_1_151668_StaticDispEntry entries[63];
    u8 pad1[0x30];
    s32 entry_count;
    s32 value_2728;
    s32 value_272c;
} fn_1_151668_StaticDisp;
extern void OSPanic(const char *file, int line, const char *msg, ...);
extern u32 lbl_801A66B4;
extern void fn_1_14E9E4(int arg0, void *arg1);
extern u32 __cvt_fp2unsigned(f32);
extern int sprintf(char *s, const char *format, ...);
extern char *strcpy(char *dst, const char *src);
extern s32 fn_1_3F864(void);
extern void fn_1_A2D84(u32 arg0);
extern void fn_1_14A9D0(u8, int, int, int, int, int);
extern void fn_1_14BFD8(void *, void *, int);
extern u32 lbl_801A66A4;
extern void fn_1_14CA4C(void);
extern u8 lbl_1_bss_5138[260];
extern int fn_1_C24A4(void);
extern u8 fn_1_B7C00(void);
extern void fn_1_320A4(void);
extern u8 lbl_1_rodata_9B04[300];
extern void *fn_1_12ADA0(char *dst, void *arg);
extern void fn_1_8019C(void *arg0);
extern void fn_1_12A7C4(const char *src, char *dst, int size);
extern u8 lbl_8015B200[];
extern size_t strlen(const char *str);
extern void fn_1_12AB38(void *arg0);
extern void *fn_1_D3884(void *arg0);
extern void fn_1_14D728(Source *source, Display *displays);
extern void fn_80071718(void *arg0);
extern void fn_800711A8(void *arg0);
extern s16 fn_1_14F344(s16);
extern u8 lbl_1_rodata_9CDC[1200];
extern Fn1_14E9E4Entry *fn_1_14F608(int arg0);
extern void fn_80008BA8(u32 arg0, u32 arg1, u32 arg2);
extern u8 lbl_1_rodata_A18C[1800];
extern s32 fn_1_14FE48(void *arg0, void *arg1);
extern void *fn_1_14FDAC(void *arg0, void *arg1, s16 arg2, void *arg3);
extern const u8 lbl_1_rodata_AF9C[2040];
extern u8 lbl_1_rodata_B794[240];
extern s16 fn_1_14F090(s16, s16);
extern s16 fn_1_14F01C(s16);
extern u32 lbl_1_rodata_99D8[75];
extern u8 lbl_1_rodata_CB98[324];
extern void fn_1_465D0(char *, int);
extern s32 fn_1_14FD6C(s32 *arg0, s32 *arg1);
extern void qsort(void *arg0, u32 arg1, s32 arg2, void *callback);
extern char *strtok(char *string, const char *delimiters);
extern void fn_1_150C8C(fn_1_150C8C_Object *obj);
extern void fn_1_150F30(fn_1_150F30_StaticDisp *self);
extern f32 lbl_1_rodata_CF70[54];
extern void fn_1_14BFB8(void);
extern u32 lbl_801A63C0;
extern u32 fn_1_14D6D8(s16 index);
extern void fn_1_14DEC8(void *arg0, void *arg1, void *arg2, void *arg3, int arg4);
extern void fn_1_14E09C();
extern void fn_1_14E1E0();
extern u8 lbl_1_rodata_B884[76];
extern u8 lbl_1_rodata_B8D8[1200];
extern u8 lbl_1_rodata_BD88[2400];
extern u8 lbl_1_rodata_C6E8[1200];
extern u8 lbl_1_rodata_CCDC[308];
extern void fn_1_14FD7C(u32 *arg0, u32 arg1);
extern void fn_1_9A508(Obj_1_data_2A7E0 *state);
extern void fn_1_9AD54(void);
extern u32 fn_1_9D260(void);
extern void fn_1_150D3C(Obj_1_data_2A7E0_At3C *arg0, u32 arg1);
extern void fn_1_150654(void);
extern void fn_1_151054(Obj_1_data_2A7E0_At3C *arg);
extern void fn_1_103090(void *entry);
extern void fn_1_1030A4(void *entry);
extern void fn_1_103264(void *entry, void *arg);
extern void fn_1_151668(fn_1_151668_StaticDisp *self);
extern const f32 lbl_1_rodata_CF40[];
extern void fn_1_150F74(void *self);

/* fzgx:begin fn_1_14EEC4 */
typedef struct {
    u32 values[3][6];
} StaticDispTable;

void *fn_1_14EEC4(s16 index, void *obj, s16 subindex) {
    StaticDispTable table;

    table = *(StaticDispTable *)lbl_1_rodata_B884;
    strcpy( obj, (const char *)(table.values[index][subindex]));
    return obj;
}
/* fzgx:end fn_1_14EEC4 */

/* fzgx:begin fn_1_14EF40 */
typedef struct {
    u8 pad[4];
    f32 value;
    u8 tail[8];
} Fn1_14EF40Value;


s16 fn_1_14EF40(void *arg0, void *arg1, void *arg2) {
    Fn1_14EF40Value value;
    s16 accum;

    fn_1_14E9E4( (int)(arg0), (Fn1_14EF40Value *)(&value));
    accum = value.value;
    fn_1_14E9E4( (int)(arg1), (Fn1_14EF40Value *)(&value));
    accum = (accum + value.value);
    fn_1_14E9E4( (int)(arg2), (Fn1_14EF40Value *)(&value));
    return (accum + value.value);
}
/* fzgx:end fn_1_14EF40 */

/* fzgx:begin fn_1_14F014 */
// fn_1_14F014: returns a constant.
int fn_1_14F014(void) {
    return 75;
}
/* fzgx:end fn_1_14F014 */

/* fzgx:begin fn_1_14F01C */
typedef struct {
    u8 unk0[2];
    s16 value;
    u8 unk4[12];
} fn_1_14F01C_Entry;

typedef struct {
    fn_1_14F01C_Entry entries[75];
} fn_1_14F01C_Table;

// Count entries in the static display table whose value matches the argument.
s16 fn_1_14F01C(s16 value) {
    fn_1_14F01C_Table table;
    s16 count;
    s16 i;

    table = *(fn_1_14F01C_Table *)lbl_1_rodata_B8D8;
    i = 0;
    count = 0;
    while (i < 75) {
        if (table.entries[i].value == value) {
            count++;
        }
        i++;
    }
    return count;
}
/* fzgx:end fn_1_14F01C */

/* fzgx:begin fn_1_14F090 */
typedef struct {
    u8 unk0[2];
    s16 value;
    u8 unk4[12];
} fn_1_14F090_Entry;

typedef struct {
    fn_1_14F090_Entry entries[75];
} fn_1_14F090_Table;

// Finds the index of the requested occurrence of a value in the static table.
s16 fn_1_14F090(s16 value, s16 occurrence) {
    fn_1_14F090_Table table;
    s16 i;
    s16 count;

    table = *(fn_1_14F090_Table *)lbl_1_rodata_BD88;
    i = 0;
    count = 0;
    while (i < 75) {
        if (table.entries[i].value == value) {
            if (count == occurrence) {
                return i;
            }
            count++;
        }
        i++;
    }
    return -1;
}
/* fzgx:end fn_1_14F090 */

/* fzgx:begin fn_1_14D5CC noprologue */
#include "types.h"
#include "game/pad.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/sel_static_disp.h"
#include "font.h"

typedef struct {
    u32 v[8];
} Word8;

typedef struct {
    u8 pad0[0x4];
    f32 unk_4;
    f32 unk_8;
    f32 unk_C;
    f32 unk_10;
    f32 unk_14;
    u8 pad18[0x18];
    s32 unk_30;
    u8 pad34[0x24];
} Sp8;

typedef struct {
    u32 value[22];
} Fn139F18Data;

typedef struct StaticDispParams {
    s32 id;
    f32 x;
    f32 y;
    f32 z;
    u32 unk1[8];
    s32 count;
    u32 unk2[9];
} StaticDispParams;

struct Struct_26F8 {
    u32 unk00;
    f32 unk04;
    f32 unk08;
    f32 unk0C;
    u8 pad10[0x1C];
    f32 unk2C;
    u32 unk30;
    u8 pad34[4];
    u32 unk38;
    u8 pad3C[0x1C];
};

typedef struct {
    const char *p[9];
} PtrTab;

struct fn_1_13F8C4_lbl_801A6410 {
    u32 unk_0;
};

struct fn_1_149C64_lbl_1_bss_8E43C {
    u32 unk_0;
};

struct fn_1_149C64_lbl_1_bss_8E440 {
    u32 unk_0;
};

typedef struct {
    s16 indices[2];
    u8 pad8[4];
    u32 flags;
} Source;

typedef struct {
    s16 index;
    u8 pad2[0x1e];
    char text[0x320];
    void *object;
    void *handle[4];
} Display;

struct Sig_fn_80071718_fn_80071718_Arg0 {
    u8 pad_0[0xC];
    u32 unk_C;
};

struct Sig_fn_800711A8_fn_800711A8_Entry {
    u8 pad_00[0x24];
    void *field_24;
};

struct Sig_fn_800711A8_fn_800711A8_Arg0 {
    s32 count;
    u8 pad_04[4];
    struct Sig_fn_800711A8_fn_800711A8_Entry **entries;
    u8 pad_0C[4];
    u32 field_10;
    void *field_14;
};

typedef struct {
    u8 data[4];
    f32 value;
    u8 tail[8];
} Fn1_14E9E4Entry;

typedef struct fn_1_150C8C_Entry {
    u8 pad[0x68];
    u32 active;
    u8 tail[0x40];
} fn_1_150C8C_Entry;

typedef struct fn_1_150C8C_Object {
    u8 pad_84[0x84];
    s32 count;
    fn_1_150C8C_Entry entries[1];
} fn_1_150C8C_Object;

typedef struct fn_1_150F30_StaticDisp {
    u8 pad_2728[0x2728];
    s32 unk_2728;
    s32 unk_272c;
} fn_1_150F30_StaticDisp;

typedef struct Fn14E09CValue {
    void *value;
} Fn14E09CValue;

typedef struct Fn14E09CRef {
    u8 pad8[8];
    Fn14E09CValue *value;
} Fn14E09CRef;

typedef struct Fn14E09CObj {
    u8 pad344[0x344];
    Fn14E09CRef *ref;
} Fn14E09CObj;

typedef struct DispNode {
    u8 pad[4];
    f32 value;
} DispNode;

typedef struct DispChildList {
    DispNode *child[3];
} DispChildList;

typedef struct DispObject {
    u32 flags;
    u8 pad0[12];
    f32 value;
    u8 pad1[32];
    DispChildList *children;
} DispObject;

typedef struct fn_1_151668_StaticDispEntry {
    f32 first;
    u8 pad0[0x18];
    f32 values[3];
    DispObject *object;
    u8 active;
    u8 scale_first;
    u8 scale_second;
    u8 clear_flag;
    u8 pad2[0x0c];
} fn_1_151668_StaticDispEntry;

typedef struct fn_1_151668_StaticDisp {
    u8 pad0[0x1830];
    fn_1_151668_StaticDispEntry entries[63];
    u8 pad1[0x30];
    s32 entry_count;
    s32 value_2728;
    s32 value_272c;
} fn_1_151668_StaticDisp;
extern void OSPanic(const char *file, int line, const char *msg, ...);
extern u32 lbl_801A66B4;
extern void fn_1_14E9E4(int arg0, void *arg1);
extern u32 __cvt_fp2unsigned(f32);
extern int sprintf(char *s, const char *format, ...);
extern char *strcpy(char *dst, const char *src);
extern s32 fn_1_3F864(void);
extern void fn_1_A2D84(u32 arg0);
extern void fn_1_14A9D0(u8, int, int, int, int, int);
extern void fn_1_14BFD8(void *, void *, int);
extern u32 lbl_801A66A4;
extern void fn_1_14CA4C(void);
extern u8 lbl_1_bss_5138[260];
extern int fn_1_C24A4(void);
extern u8 fn_1_B7C00(void);
extern void fn_1_320A4(void);
extern u8 lbl_1_rodata_9B04[300];
extern void *fn_1_12ADA0(char *dst, void *arg);
extern void fn_1_8019C(void *arg0);
extern void fn_1_12A7C4(const char *src, char *dst, int size);
extern u8 lbl_8015B200[];
extern size_t strlen(const char *str);
extern void fn_1_12AB38(void *arg0);
extern void *fn_1_D3884(void *arg0);
extern void fn_1_14D728(Source *source, Display *displays);
extern void fn_80071718(void *arg0);
extern void fn_800711A8(void *arg0);
extern s16 fn_1_14F344(s16);
extern u8 lbl_1_rodata_9CDC[1200];
extern Fn1_14E9E4Entry *fn_1_14F608(int arg0);
extern void fn_80008BA8(u32 arg0, u32 arg1, u32 arg2);
extern u8 lbl_1_rodata_A18C[1800];
extern s32 fn_1_14FE48(void *arg0, void *arg1);
extern void *fn_1_14FDAC(void *arg0, void *arg1, s16 arg2, void *arg3);
extern const u8 lbl_1_rodata_AF9C[2040];
extern u8 lbl_1_rodata_B794[240];
extern s16 fn_1_14F090(s16, s16);
extern s16 fn_1_14F01C(s16);
extern u32 lbl_1_rodata_99D8[75];
extern u8 lbl_1_rodata_CB98[324];
extern void fn_1_465D0(char *, int);
extern s32 fn_1_14FD6C(s32 *arg0, s32 *arg1);
extern void qsort(void *arg0, u32 arg1, s32 arg2, void *callback);
extern char *strtok(char *string, const char *delimiters);
extern void fn_1_150C8C(fn_1_150C8C_Object *obj);
extern void fn_1_150F30(fn_1_150F30_StaticDisp *self);
extern f32 lbl_1_rodata_CF70[54];
extern void fn_1_14BFB8(void);
extern u32 lbl_801A63C0;
extern u32 fn_1_14D6D8(s16 index);
extern void fn_1_14DEC8(void *arg0, void *arg1, void *arg2, void *arg3, int arg4);
extern void fn_1_14E09C();
extern void fn_1_14E1E0();
extern u8 lbl_1_rodata_B884[76];
extern u8 lbl_1_rodata_B8D8[1200];
extern u8 lbl_1_rodata_BD88[2400];
extern u8 lbl_1_rodata_C6E8[1200];
extern u8 lbl_1_rodata_CCDC[308];
extern void fn_1_14FD7C(u32 *arg0, u32 arg1);
extern void fn_1_9A508(Obj_1_data_2A7E0 *state);
extern void fn_1_9AD54(void);
extern u32 fn_1_9D260(void);
extern void fn_1_150D3C(Obj_1_data_2A7E0_At3C *arg0, u32 arg1);
extern void fn_1_150654(void);
extern void fn_1_151054(Obj_1_data_2A7E0_At3C *arg);
extern void fn_1_103090(void *entry);
extern void fn_1_1030A4(void *entry);
extern void fn_1_103264(void *entry, void *arg);
extern void fn_1_151668(fn_1_151668_StaticDisp *self);
extern const f32 lbl_1_rodata_CF40[];
extern void fn_1_150F74(void *self);

// Keep sampling candidates until one satisfies the required and forbidden flags.
s16 fn_1_14D5CC(s16 arg0, u32 required_mask, u32 forbidden_mask) {
    s16 candidate_index;
    s32 random_value;

    do {
        lbl_801A63C0 = lbl_801A63C0 * 0x676a4b6b + 0x33cb;
        random_value = (lbl_801A63C0 >> 16) & 0x7fff;
        candidate_index =
            fn_1_14F090(arg0, (random_value % fn_1_14F01C(arg0)));
        random_value = fn_1_14D6D8(candidate_index);
    } while ((required_mask & random_value) == 0 ||
             (forbidden_mask & fn_1_14D6D8(candidate_index)) != 0);

    return candidate_index;
}
/* fzgx:end fn_1_14D5CC */

/* fzgx:begin fn_1_14D670 noprologue */
s16 fn_1_14D670(void) {
    u32 value;
    s32 sample;
    s16 result;

    do {
        value = lbl_801A63C0 * 0x676a4b6b + 0x33cb;
        lbl_801A63C0 = value;
        sample = (value >> 16) & 0x7fff;
        result = sample % 30;
    } while (result == 2 || (u16)(result - 4) <= 2);

    return result;
}
/* fzgx:end fn_1_14D670 */

/* fzgx:begin fn_1_14D6D8 noprologue */
typedef struct {
    u32 values[75];
} Table75;

u32 fn_1_14D6D8(s16 index) {
    Table75 values = *(Table75 *)lbl_1_rodata_99D8;

    return values.values[index];
}
/* fzgx:end fn_1_14D6D8 */

/* fzgx:begin fn_1_14D728 noprologue */
typedef struct { u32 values[75]; } InitTable;

void fn_1_14D728(Source *source, Display *displays) {
    char * data = (((char *)&lbl_1_data_43E78));
    InitTable table;
    struct { Display * value; } current;
    Source * base;
    struct { s16 * value; } index_ptr;
    s16 group;

    table = *(InitTable *)lbl_1_rodata_9B04;
    base = source;
    index_ptr.value = source->indices;
    current.value = displays;

    for (group = 0; group < 3u; group++) {
        s16 index = *index_ptr.value;
        current.value->index = index;
        if (index != -1) {
            s16 slot;
            s16 pos;
            for (pos = 0; pos < strlen((char *)((table.values)[index])); pos++) {
                u8 *p = (u8 *)((table.values)[index]);
                u8 c = ((p)[pos]);
                p[pos] = (c == -1) ? -1 : (((((u8 *)&lbl_8015B200)))[c]);
            }
            for (slot = 0; slot < 4; slot++) {
                if (current.value->handle[slot] == 0 && (base->flags & (1 << slot)) != 0) {
                    char buffer[0x20];
                    if (slot == 0)
                        sprintf(buffer, data + 0x1338, ((table.values)[index]), slot);
                    else
                        sprintf(buffer, data + 0x1348, ((table.values)[index]), slot + 1);
                    current.value->handle[slot] = fn_1_12ADA0(buffer, current.value->object);
                    fn_1_8019C(((slot)[current.value->handle]));
                }
            }
            {
                char buffer[0x20];
                sprintf(buffer, data + 0x135c, ((table.values)[index]));
                fn_1_12A7C4(buffer, (char *)current.value + 0x20, 0x320);
            }
        }
        index_ptr.value++;
        current.value = (Display *)((u8 *)current.value + 0x360);
    }
}
/* fzgx:end fn_1_14D728 */

/* fzgx:begin fn_1_14D8DC noprologue */
void fn_1_14D8DC(u8 *arg0, u8 *arg1, s16 arg2) {
    u8 *data;
    u8 *p1;
    u8 *p0;
    s16 i;

    data = lbl_1_data_43E78;
    if (lbl_1_bss_6D82C.unk_0 == 0) {
        fn_1_12AB38(data + 0x136c);
        lbl_1_bss_6D82C.unk_0 = (u32)fn_1_D3884(data + 0x1378);
        fn_1_12AB38(data + 0x1388);
    }

    fn_1_12AB38(data + 0x138c);

    p1 = arg1;
    p0 = arg0;
    for (i = 0; i < arg2; i++) {
        fn_1_14D728( (Source *)(p0), (Display *)(p1));
        p1 += 0xa20;
        p0 += 0x10;
    }

    fn_1_12AB38(data + 0x1388);
}
/* fzgx:end fn_1_14D8DC */

/* fzgx:begin fn_1_14E2DC noprologue */
#include "types.h"
#include "dolphin/types.h"
#include "rel/main_rel/globals.h"
#include "game/pad.h"
#include "rel/main_rel/sel_static_disp.h"
#include "font.h"
#include "rel/main_rel/game.h"
#include "rel/main_rel/car_test.h"


typedef unsigned long u32;

typedef struct {
    u32 v[8];
} Word8;

typedef float f32;

typedef signed long s32;

typedef unsigned char u8;

typedef struct {
    u8 pad0[0x4];
    f32 unk_4;
    f32 unk_8;
    f32 unk_C;
    f32 unk_10;
    f32 unk_14;
    u8 pad18[0x18];
    s32 unk_30;
    u8 pad34[0x24];
} Sp8;

typedef struct {
    u32 value[22];
} Fn139F18Data;

typedef struct StaticDispParams {
    s32 id;
    f32 x;
    f32 y;
    f32 z;
    u32 unk1[8];
    s32 count;
    u32 unk2[9];
} StaticDispParams;

struct Struct_26F8 {
    u32 unk00;
    f32 unk04;
    f32 unk08;
    f32 unk0C;
    u8 pad10[0x1C];
    f32 unk2C;
    u32 unk30;
    u8 pad34[4];
    u32 unk38;
    u8 pad3C[0x1C];
};

typedef struct {
    const char *p[9];
} PtrTab;

struct fn_1_13F8C4_lbl_801A6410 {
    u32 unk_0;
};

struct fn_1_149C64_lbl_1_bss_8E43C {
    u32 unk_0;
};

struct fn_1_149C64_lbl_1_bss_8E440 {
    u32 unk_0;
};

typedef struct {
    s16 indices[2];
    u8 pad8[4];
    u32 flags;
} Source;

typedef struct {
    s16 index;
    u8 pad2[0x1e];
    char text[0x320];
    void *object;
    void *handle[4];
} Display;

struct Sig_fn_80071718_fn_80071718_Arg0 {
    u8 pad_0[0xC];
    u32 unk_C;
};

struct Sig_fn_800711A8_fn_800711A8_Entry {
    u8 pad_00[0x24];
    void *field_24;
};

struct Sig_fn_800711A8_fn_800711A8_Arg0 {
    s32 count;
    u8 pad_04[4];
    struct Sig_fn_800711A8_fn_800711A8_Entry **entries;
    u8 pad_0C[4];
    u32 field_10;
    void *field_14;
};

typedef struct {
    u8 data[4];
    f32 value;
    u8 tail[8];
} Fn1_14E9E4Entry;

typedef struct fn_1_150C8C_Entry {
    u8 pad[0x68];
    u32 active;
    u8 tail[0x40];
} fn_1_150C8C_Entry;

typedef struct fn_1_150C8C_Object {
    u8 pad_84[0x84];
    s32 count;
    fn_1_150C8C_Entry entries[1];
} fn_1_150C8C_Object;

typedef struct fn_1_150F30_StaticDisp {
    u8 pad_2728[0x2728];
    s32 unk_2728;
    s32 unk_272c;
} fn_1_150F30_StaticDisp;

typedef struct Fn14E09CValue {
    void *value;
} Fn14E09CValue;

typedef struct Fn14E09CRef {
    u8 pad8[8];
    Fn14E09CValue *value;
} Fn14E09CRef;

typedef struct Fn14E09CObj {
    u8 pad344[0x344];
    Fn14E09CRef *ref;
} Fn14E09CObj;

typedef struct DispNode {
    u8 pad[4];
    f32 value;
} DispNode;

typedef struct DispChildList {
    DispNode *child[3];
} DispChildList;

typedef struct DispObject {
    u32 flags;
    u8 pad0[12];
    f32 value;
    u8 pad1[32];
    DispChildList *children;
} DispObject;

typedef struct fn_1_151668_StaticDispEntry {
    f32 first;
    u8 pad0[0x18];
    f32 values[3];
    DispObject *object;
    u8 active;
    u8 scale_first;
    u8 scale_second;
    u8 clear_flag;
    u8 pad2[0x0c];
} fn_1_151668_StaticDispEntry;

typedef struct fn_1_151668_StaticDisp {
    u8 pad0[0x1830];
    fn_1_151668_StaticDispEntry entries[63];
    u8 pad1[0x30];
    s32 entry_count;
    s32 value_2728;
    s32 value_272c;
} fn_1_151668_StaticDisp;

typedef unsigned short u16;

typedef struct {
void *value;
} Val;

typedef struct {
u8 pad8[8];
Val *value;
} Ref;

typedef struct {
u8 pad344[0x344];
Ref *ref;
} Obj;

typedef struct CompareEntry {
    s16 index;
    f32 value;
} CompareEntry;

typedef struct fn_1_14DEC8_FontVertex {
f32 x, y, z;
} fn_1_14DEC8_FontVertex;

typedef struct fn_1_14DEC8_FontDrawPacket fn_1_14DEC8_FontDrawPacket;

struct fn_1_14DEC8_FontDrawPacket {
u32 image;
f32 x, y, z;
f32 scale_x, scale_y;
f32 u0, v0, u1, v1;
s16 rotation_z, rotation_y;
f32 alpha;
u32 flags;
f32 depth;
u8 color[4], color_add[4];
u32 format;
u16 width, height;
void* pixels;
fn_1_14DEC8_FontDrawPacket* secondary;
void (*vertex_callback)(fn_1_14DEC8_FontDrawPacket* packet, fn_1_14DEC8_FontVertex* vertices);
u32 unk_54;
};

typedef struct {
    u32 words[3];
} Blend3;

typedef struct {
    u8 *kind;        /* 0x00: descriptor pointer, byte 3 is the blend key */
    f32 f04;
    f32 f08;
    f32 f0C;
    f32 f10;
    f32 f14;
    f32 f18;
    f32 f1C;
    f32 f20;
    f32 f24;
    f32 f28;
    f32 f2C;
    f32 f30;
    f32 f34;
    f32 f38;
    f32 f3C;
    f32 f40;
    f32 f44;
    u8 b48;
    u8 b49;
    u8 pad4A[2];
    f32 f4C;
    f32 f50;
    Blend3 tail[8];  /* 0x54..0xB4 */
} DispEntry;

typedef s32 (*Sig_fn_8007E96C_fn_8007E96C_Compare)(u32, u32);

struct Names {
	u8 *p[75];
};

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Fn183D28Vec3;

typedef struct Pool {
    u8 pad_00[0x48];
    f64 c48;
    u8 pad_50[4];
    f32 c54;
    u8 pad_58[4];
    f32 c5c;
    u8 pad_60[8];
    f32 c68;
    f32 c6c;
    f32 c70;
    u8 pad_74[4];
    f64 c78;
    f64 c80;
} Pool;

typedef struct CameraState151054 {
    u8 pad_0[0x118];
    s32 unk_118;
} CameraState151054;

typedef struct fn_1_150D3C_Entry {
    u8 pad_08[8];
    u32 flags;
    u8 pad_0c[0x20];
    f32 x;
    f32 y;
    f32 z;
    u8 tail[0x74];
} fn_1_150D3C_Entry;

typedef struct Object {
    u8 pad_84[0x84];
    s32 count;
    fn_1_150D3C_Entry entries[1];
} Object;

typedef struct Rotation151054 {
    u32 unk_0;
    f32 unk_4;
} Rotation151054;

typedef struct Display151054 {
    u32 unk_0;
    u8 pad_4[0xC];
    f32 unk_10;
    u8 pad_14[0x20];
    Rotation151054 **unk_34;
} Display151054;

typedef struct Entry151054 {
    f32 unk_1824;
    f32 unk_1828;
    f32 unk_182C;
    f32 unk_1830;
    f32 unk_1834;
    f32 unk_1838;
    f32 unk_183C;
    f32 unk_1840;
    f32 unk_1844;
    f32 unk_1848;
    f32 unk_184C;
    f32 unk_1850;
    f32 unk_1854;
    Display151054 *unk_1858;
    u8 unk_185C;
    u8 unk_185D;
    u8 unk_185E;
    u8 unk_185F;
} Entry151054;

typedef struct State151054 {
    u8 pad_0[0x1824];
    Entry151054 entries[64];
    s32 unk_2724;
    s32 unk_2728;
    s32 unk_272C;
    f32 unk_2730;
    f32 unk_2734;
    f32 unk_2738;
    f32 unk_273C;
    f32 unk_2740;
    f32 unk_2744;
} State151054;

typedef struct fn_1_14DEC8_2_FontVertex {
f32 x, y, z;
} fn_1_14DEC8_2_FontVertex;

typedef struct fn_1_14DEC8_2_FontDrawPacket fn_1_14DEC8_2_FontDrawPacket;

struct fn_1_14DEC8_2_FontDrawPacket {
u32 image;
f32 x, y, z;
f32 scale_x, scale_y;
f32 u0, v0, u1, v1;
s16 rotation_z, rotation_y;
f32 alpha;
u32 flags;
f32 depth;
u8 color[4], color_add[4];
u32 format;
u16 width, height;
void* pixels;
fn_1_14DEC8_2_FontDrawPacket* secondary;
void (*vertex_callback)(fn_1_14DEC8_2_FontDrawPacket* packet, fn_1_14DEC8_2_FontVertex* vertices);
u32 unk_54;
};

typedef s32 (*Sig_fn_8007E96C_fn_8007E96C_Compare)(u32, u32);
extern u16 lbl_1_bss_50EC[10];
extern u32 lbl_801A66A4;
extern void fn_1_14A1AC(u8 arg);
extern const f32 lbl_1_rodata_99A4;
extern u32 fn_1_5910(void);
extern u32 fn_1_149FB4(s32 index);
extern u8 fn_1_3F864(void);
extern void fn_1_A52B0(s32 index);
extern void fn_1_A2D84(u32 arg0);
extern f64 lbl_1_rodata_99B0;
extern int fn_1_8623C(void);
extern void OSPanic(const char *file, int line, const char *msg, ...);
extern u32 lbl_801A66B4;
extern void fn_1_14E9E4(int arg0, void *arg1);
extern u32 __cvt_fp2unsigned(f32);
extern int sprintf(char *s, const char *format, ...);
extern char *strcpy(char *dst, const char *src);
extern void fn_1_14A9D0();
extern void fn_1_14BFD8(s16 port, u8 *sel, s32 arg2);
extern void fn_1_14CA4C(void);
extern s32 fn_1_C24A4(void);
extern u8 fn_1_B7C00(void);
extern void fn_1_320A4(void);
extern u8 lbl_1_rodata_9B04[300];
extern s32 fn_1_12ADA0(void *arg0, void *arg1);
extern void fn_1_8019C(void *arg0);
extern s32 fn_1_12A7C4(void *arg0, void *arg1, void *arg2);
extern u8 lbl_8015B200[];
extern size_t strlen(const char *str);
extern void fn_1_12AB38(void *arg0);
extern void *fn_1_D3884(void *name);
extern void fn_1_14D728(Source *source, Display *displays);
extern void fn_80071718(void *arg0);
extern void fn_800711A8(void *arg0);
extern s16 fn_1_14F344(s16);
extern u8 lbl_1_rodata_9CDC[1200];
extern u8 *fn_1_14F608(void *arg0);
extern void fn_80008BA8(void *dst, void *src, u32 size);
extern u8 lbl_1_rodata_A18C[1800];
extern s32 fn_1_14FE48(void *arg0, void *arg1);
extern void *fn_1_14FDAC(void *arg0, void *arg1, s16 arg2, void *arg3);
extern const u8 lbl_1_rodata_AF9C[2040];
extern u8 lbl_1_rodata_B794[240];
extern s16 fn_1_14F090(s16, s16);
extern s16 fn_1_14F01C(s16);
extern u32 lbl_1_rodata_99D8[75];
extern u8 lbl_1_rodata_CB98[324];
extern s32 fn_1_465D0(char *path, s32 arg1);
extern s32 fn_1_14FD6C(s32 *arg0, s32 *arg1);
extern void qsort(void *arg0, u32 arg1, s32 arg2, void *callback);
extern char *strtok(char *string, const char *delimiters);
extern void fn_1_150C8C(fn_1_150C8C_Object *obj);
extern void fn_1_150F30(fn_1_150F30_StaticDisp *self);
extern f32 lbl_1_rodata_CF70[54];
extern void fn_1_14BFB8(void);
extern u32 lbl_801A63C0;
extern u32 fn_1_14D6D8(s16 index);
extern void fn_1_14DEC8();
extern void fn_1_14E09C();
extern void fn_1_14E1E0();
extern u8 lbl_1_rodata_B884[76];
extern u8 lbl_1_rodata_B8D8[1200];
extern u8 lbl_1_rodata_BD88[2400];
extern u8 lbl_1_rodata_C6E8[1200];
extern u8 lbl_1_rodata_CCDC[308];
extern void fn_1_14FD7C(u32 *, u32);
extern void fn_1_9A508();
extern void fn_1_9AD54(void);
extern u32 fn_1_9D260(void);
extern void fn_1_150D3C(Object *obj, void *arg);
extern void fn_1_150654(void);
extern void fn_1_151054(State151054 *arg0);
extern void fn_1_103090(void *entry);
extern void fn_1_1030A4(void *entry);
extern void fn_1_103264(void *entry, void *arg);
extern void fn_1_151668(fn_1_151668_StaticDisp *self);
extern const f32 lbl_1_rodata_CF40[];
extern void fn_1_150F74(void *self);
extern void fn_1_3F2A0(void);
extern u32 fn_1_14BE30(void);
extern s32 fn_1_1555B0(s32 value);
extern void fn_1_1556B4(u8 arg0, u8 arg1);
extern u32 lbl_801A66A0;
extern void fn_1_12EF80(s16 value, s16 *row, s16 *column);
extern s16 fn_1_12EF24(s16 row, s16 column);
extern u32 fn_1_F89E4(u8 value);
extern u32 fn_1_155F8C(void);
extern void fn_1_14CAC8(void);
extern void fn_1_A2DC4(u32 arg0);
extern s32 fn_1_14CEB8(u8 *name);
extern void fn_1_155FB4(char *arg);
extern char *strncpy(char *dst, const char *src, size_t n);
extern s32 strncmp(const char *s1, const char *s2, size_t n);
extern void OSReport(const char *msg, ...);
extern u8 *lbl_1_bss_25CD0[];
extern void fn_80008BEC(void *dest, int value, u32 size);
extern u8 *strstr(const u8 *str, const u8 *needle);
extern u8 lbl_1_bss_8E598[148];
extern u8 lbl_1_bss_8E62C[132];
extern const u8 lbl_1_rodata_9828[172];
extern const u8 lbl_1_rodata_98D4[208];
extern void fn_1_517EC(FontDrawPacket *p, s16 x, s16 y, s16 width, s16 height, s16 texture_width, s16 texture_height);
extern const f32 lbl_1_rodata_9C30;
extern void fn_1_55FF0();
extern void fn_80072558(void);
extern void fn_1_151C3C(s16 index, s16 row);
extern void fn_1_556B8(void *value);
extern void fn_1_55210(void *value);
extern void fn_1_151C78(void);
extern void lbl_8006E0A4(void *);
extern void lbl_8006DAEC(void);
extern void lbl_8006DBE4(void);
extern void lbl_8006DC20(void);
extern u8 lbl_1_bss_8E6B0[308];
extern u16 lbl_1_bss_8E7E4[722];
extern char * fn_1_14EBF8(s16, char *, s16);
extern char * fn_1_14EA74(s16, char *, s16);
extern s32 fn_1_14ED00(s32 arg0, void *arg1, s32 arg2);
extern u32 fn_8007E96C(u32, u32, u32, u32, Sig_fn_8007E96C_fn_8007E96C_Compare);
extern u8 fn_1_14E8A4__fzgx_offset_0[];
extern u8 fn_1_14E8CC__fzgx_offset_0[];
extern u8 fn_1_14E8F4__fzgx_offset_0[];
extern u8 fn_1_14E91C__fzgx_offset_0[];
extern u8 fn_1_14E944__fzgx_offset_0[];
extern u8 fn_1_14E96C__fzgx_offset_0[];
extern u8 fn_1_14E9A8__fzgx_offset_0[];
extern u8 fn_1_14EE00__fzgx_offset_64[];
extern u8 fn_1_14EE00__fzgx_offset_6C[];
extern u8 fn_1_14EE00__fzgx_offset_74[];
extern u8 fn_1_14EE00__fzgx_offset_7C[];
extern u8 fn_1_14EE00__fzgx_offset_84[];
extern u8 fn_1_14EE00__fzgx_offset_88[];
extern u8 lbl_1_data_43E78__fzgx_offset_0[];
extern u8 lbl_1_data_43E84__fzgx_offset_0[];
extern u8 lbl_1_data_43E88__fzgx_offset_0[];
extern u8 lbl_1_data_43E9C__fzgx_offset_0[];
extern u8 lbl_1_data_43EA8__fzgx_offset_0[];
extern u8 lbl_1_data_43EB8__fzgx_offset_0[];
extern u8 lbl_1_data_43EC8__fzgx_offset_0[];
extern u8 lbl_1_data_43EE8__fzgx_offset_0[];
extern u8 lbl_1_data_43EF4__fzgx_offset_0[];
extern u8 lbl_1_data_43F08__fzgx_offset_0[];
extern u8 lbl_1_data_43F18__fzgx_offset_0[];
extern u8 lbl_1_data_43F2C__fzgx_offset_0[];
extern u8 lbl_1_data_43F38__fzgx_offset_0[];
extern u8 lbl_1_data_43F4C__fzgx_offset_0[];
extern u8 lbl_1_data_43F54__fzgx_offset_0[];
extern u8 lbl_1_data_43F64__fzgx_offset_0[];
extern u8 lbl_1_data_43F74__fzgx_offset_0[];
extern u8 lbl_1_data_43F84__fzgx_offset_0[];
extern u8 lbl_1_data_43F90__fzgx_offset_0[];
extern u8 lbl_1_data_43FA0__fzgx_offset_0[];
extern u8 lbl_1_data_43FB0__fzgx_offset_0[];
extern u8 lbl_1_data_43FC8__fzgx_offset_0[];
extern u8 lbl_1_data_43FD8__fzgx_offset_0[];
extern u8 lbl_1_data_43FEC__fzgx_offset_0[];
extern u8 lbl_1_data_43FF8__fzgx_offset_0[];
extern u8 lbl_1_data_44008__fzgx_offset_0[];
extern u8 lbl_1_data_44018__fzgx_offset_0[];
extern u8 lbl_1_data_44030__fzgx_offset_0[];
extern u8 lbl_1_data_44038__fzgx_offset_0[];
extern u8 lbl_1_data_44048__fzgx_offset_0[];
extern u8 lbl_1_data_44054__fzgx_offset_0[];
extern u8 lbl_1_data_44064__fzgx_offset_0[];
extern u8 lbl_1_data_44070__fzgx_offset_0[];
extern u8 lbl_1_data_44084__fzgx_offset_0[];
extern u8 lbl_1_data_44090__fzgx_offset_0[];
extern u8 lbl_1_data_440A4__fzgx_offset_0[];
extern u8 lbl_1_data_440B0__fzgx_offset_0[];
extern u8 lbl_1_data_440C0__fzgx_offset_0[];
extern u8 lbl_1_data_440CC__fzgx_offset_0[];
extern u8 lbl_1_data_440DC__fzgx_offset_0[];
extern u8 lbl_1_data_440EC__fzgx_offset_0[];
extern u8 lbl_1_data_44100__fzgx_offset_0[];
extern u8 lbl_1_data_4410C__fzgx_offset_0[];
extern u8 lbl_1_data_44120__fzgx_offset_0[];
extern u8 lbl_1_data_4412C__fzgx_offset_0[];
extern u8 lbl_1_data_44138__fzgx_offset_0[];
extern u8 lbl_1_data_44144__fzgx_offset_0[];
extern u8 lbl_1_data_44154__fzgx_offset_0[];
extern u8 lbl_1_data_44160__fzgx_offset_0[];
extern u8 lbl_1_data_44170__fzgx_offset_0[];
extern u8 lbl_1_data_4417C__fzgx_offset_0[];
extern u8 lbl_1_data_4418C__fzgx_offset_0[];
extern u8 lbl_1_data_4419C__fzgx_offset_0[];
extern u8 lbl_1_data_441AC__fzgx_offset_0[];
extern u8 lbl_1_data_441B8__fzgx_offset_0[];
extern u8 lbl_1_data_441D0__fzgx_offset_0[];
extern u8 lbl_1_data_441DC__fzgx_offset_0[];
extern u8 lbl_1_data_441EC__fzgx_offset_0[];
extern u8 lbl_1_data_441F8__fzgx_offset_0[];
extern u8 lbl_1_data_4420C__fzgx_offset_0[];
extern u8 lbl_1_data_44220__fzgx_offset_0[];
extern u8 lbl_1_data_4423C__fzgx_offset_0[];
extern u8 lbl_1_data_44244__fzgx_offset_0[];
extern u8 lbl_1_data_44250__fzgx_offset_0[];
extern u8 lbl_1_data_44260__fzgx_offset_0[];
extern u8 lbl_1_data_44270__fzgx_offset_0[];
extern u8 lbl_1_data_4427C__fzgx_offset_0[];
extern u8 lbl_1_data_44290__fzgx_offset_0[];
extern u8 lbl_1_data_4429C__fzgx_offset_0[];
extern u8 lbl_1_data_442AC__fzgx_offset_0[];
extern u8 lbl_1_data_442BC__fzgx_offset_0[];
extern u8 lbl_1_data_442D0__fzgx_offset_0[];
extern u8 lbl_1_data_442E0__fzgx_offset_0[];
extern u8 lbl_1_data_442F4__fzgx_offset_0[];
extern u8 lbl_1_data_44304__fzgx_offset_0[];
extern u8 lbl_1_data_4431C__fzgx_offset_0[];
extern u8 lbl_1_data_44328__fzgx_offset_0[];
extern u8 lbl_1_data_4433C__fzgx_offset_0[];
extern u8 lbl_1_data_4434C__fzgx_offset_0[];
extern u8 lbl_1_data_44360__fzgx_offset_0[];
extern u8 lbl_1_data_4436C__fzgx_offset_0[];
extern u8 lbl_1_data_44378__fzgx_offset_0[];
extern u8 lbl_1_data_44384__fzgx_offset_0[];
extern u8 lbl_1_data_44394__fzgx_offset_0[];
extern u8 lbl_1_data_443A4__fzgx_offset_0[];
extern u8 lbl_1_data_443B8__fzgx_offset_0[];
extern u8 lbl_1_data_443C8__fzgx_offset_0[];
extern u8 lbl_1_data_443DC__fzgx_offset_0[];
extern u8 lbl_1_data_443EC__fzgx_offset_0[];
extern u8 lbl_1_data_44400__fzgx_offset_0[];
extern u8 lbl_1_data_44410__fzgx_offset_0[];
extern u8 lbl_1_data_44424__fzgx_offset_0[];
extern u8 lbl_1_data_44430__fzgx_offset_0[];
extern u8 lbl_1_data_44444__fzgx_offset_0[];
extern u8 lbl_1_data_44450__fzgx_offset_0[];
extern u8 lbl_1_data_4445C__fzgx_offset_0[];
extern u8 lbl_1_data_44468__fzgx_offset_0[];
extern u8 lbl_1_data_44478__fzgx_offset_0[];
extern u8 lbl_1_data_4448C__fzgx_offset_0[];
extern u8 lbl_1_data_444AC__fzgx_offset_0[];
extern u8 lbl_1_data_444BC__fzgx_offset_0[];
extern u8 lbl_1_data_444D0__fzgx_offset_0[];
extern u8 lbl_1_data_444DC__fzgx_offset_0[];
extern u8 lbl_1_data_444F0__fzgx_offset_0[];
extern u8 lbl_1_data_444F8__fzgx_offset_0[];
extern u8 lbl_1_data_44504__fzgx_offset_0[];
extern u8 lbl_1_data_44510__fzgx_offset_0[];
extern u8 lbl_1_data_44520__fzgx_offset_0[];
extern u8 lbl_1_data_4452C__fzgx_offset_0[];
extern u8 lbl_1_data_4453C__fzgx_offset_0[];
extern u8 lbl_1_data_44548__fzgx_offset_0[];
extern u8 lbl_1_data_44558__fzgx_offset_0[];
extern u8 lbl_1_data_44568__fzgx_offset_0[];
extern u8 lbl_1_data_4457C__fzgx_offset_0[];
extern u8 lbl_1_data_4458C__fzgx_offset_0[];
extern u8 lbl_1_data_445A8__fzgx_offset_0[];
extern u8 lbl_1_data_445B8__fzgx_offset_0[];
extern u8 lbl_1_data_445CC__fzgx_offset_0[];
extern u8 lbl_1_data_445D8__fzgx_offset_0[];
extern u8 lbl_1_data_445E8__fzgx_offset_0[];
extern u8 lbl_1_data_445F4__fzgx_offset_0[];
extern u8 lbl_1_data_44608__fzgx_offset_0[];
extern u8 lbl_1_data_44614__fzgx_offset_0[];
extern u8 lbl_1_data_44624__fzgx_offset_0[];
extern u8 lbl_1_data_44630__fzgx_offset_0[];
extern u8 lbl_1_data_44640__fzgx_offset_0[];
extern u8 lbl_1_data_44650__fzgx_offset_0[];
extern u8 lbl_1_data_44664__fzgx_offset_0[];
extern u8 lbl_1_data_44670__fzgx_offset_0[];
extern u8 lbl_1_data_44684__fzgx_offset_0[];
extern u8 lbl_1_data_44690__fzgx_offset_0[];
extern u8 lbl_1_data_446A0__fzgx_offset_0[];
extern u8 lbl_1_data_446B0__fzgx_offset_0[];
extern u8 lbl_1_data_446C8__fzgx_offset_0[];
extern u8 lbl_1_data_446D8__fzgx_offset_0[];
extern u8 lbl_1_data_446EC__fzgx_offset_0[];
extern u8 lbl_1_data_446F8__fzgx_offset_0[];
extern u8 lbl_1_data_44708__fzgx_offset_0[];
extern u8 lbl_1_data_44714__fzgx_offset_0[];
extern u8 lbl_1_data_44728__fzgx_offset_0[];
extern u8 lbl_1_data_44738__fzgx_offset_0[];
extern u8 lbl_1_data_44750__fzgx_offset_0[];
extern u8 lbl_1_data_4475C__fzgx_offset_0[];
extern u8 lbl_1_data_4476C__fzgx_offset_0[];
extern u8 lbl_1_data_44778__fzgx_offset_0[];
extern u8 lbl_1_data_44788__fzgx_offset_0[];
extern u8 lbl_1_data_44794__fzgx_offset_0[];
extern u8 lbl_1_data_447A8__fzgx_offset_0[];
extern u8 lbl_1_data_447B0__fzgx_offset_0[];
extern u8 lbl_1_data_447BC__fzgx_offset_0[];
extern u8 lbl_1_data_447C8__fzgx_offset_0[];
extern u8 lbl_1_data_447DC__fzgx_offset_0[];
extern u8 lbl_1_data_447E8__fzgx_offset_0[];
extern u8 lbl_1_data_447FC__fzgx_offset_0[];
extern u8 lbl_1_data_44808__fzgx_offset_0[];
extern struct Names lbl_1_rodata_CE10;
extern s16 fn_1_3F0C8();
extern void fn_1_1507C4(Fn183D28Vec3 *pos, Fn183D28Vec3 *vel);
extern s32 fn_1_58C4(void);
extern void fn_1_5948(u32 arg0);
extern s16 camera_get_mode(void);
extern void fn_1_627C();
extern u32 fn_1_8627C(s32 index);
extern u8 lbl_1_bss_718E0[];
extern u32 fn_1_155F7C(void);
extern u8 lbl_1_rodata_A894[1800];
extern void *fn_1_36AD0(s16 arg0, u32 arg1);
extern void *fn_1_14F6F8(void *arg0, void *arg1, void *arg2, DispEntry *out);
extern void lbl_8006E1B0(Fn183D28Vec3 *, Fn183D28Vec3 *);
extern s32 fn_1_54E34(void *arg0, f32 arg1);
extern f32 fn_1_A71AC(void);
extern s16 fn_1_58E3C(void *source);
extern u32 lbl_8006DCA4(void);
extern u32 lbl_8006D5F0(void *, void *, f32);
extern void *memset(void *, int, u32);
extern void fn_1_1030D4(void *entry, void *arg);
extern f64 lbl_8006D188(s32 value);

/* the part record's model pointer chain (+0x344, +0x8, +0x0), as fn_1_14DEC8 and fn_1_14E09C read it */
typedef struct {
    void *value;
} fn_1_14E2DC_Val;
typedef struct {
    u8 pad_0[0x8];
    fn_1_14E2DC_Val *value;
} fn_1_14E2DC_Ref;
typedef struct {
    u8 pad_0[0x344];
    fn_1_14E2DC_Ref *ref;
} fn_1_14E2DC_Obj;


/* fn_1_14DEC8 (the body), inlined with arg4 = 0, its two searches for the record + 0x23C / + 0x228 written out */
static inline void fn_1_14E2DC_body(void *arg0, void **arg1, void **arg2, s16 arg3, f32 arg5) {
    fn_1_14E2DC_Obj *obj;
    s16 *entry;
    void *r;
    s16 *p;
    s16 *p1;
    s16 j;
    s16 i;
    void *r1;
    int same;
    void *value;

    same = lbl_1_rodata_9C30 == arg5;
    if (!same) {
        fn_1_55FF0(arg5);
    }
    entry = arg0;
    obj = (fn_1_14E2DC_Obj *)((u8 *)arg0 + (arg3 << 2));
    for (i = 0; (u32)i < 3; i++) {
        if (fn_1_14F344(*entry) == 0) {
            value = obj->ref->value->value;
            if (value != 0) {
                fn_80072558();
                fn_1_151C3C(0, *(s16 *)((u8 *)arg0 + i * 0x360));
                if (same) {
                    fn_1_556B8(value);
                } else {
                    fn_1_55210(value);
                }
                fn_1_151C78();
                r1 = 0;
                p1 = arg0;
                for (j = 0; (u32)j < 3; j++) {
                    if (fn_1_14F344(*p1) == 0) {
                        r1 = (u8 *)arg0 + j * 0x360 + 0x23C;
                        break;
                    }
                    p1 = (s16 *)((u8 *)p1 + 0x360);
                }
                *arg1 = r1;
                r = 0;
                j = 0;
                p = arg0;
                for (; (u32)j < 3; j++) {
                    if (fn_1_14F344(*p) == 0) {
                        r = (u8 *)arg0 + j * 0x360 + 0x228;
                        break;
                    }
                    p = (s16 *)((u8 *)p + 0x360);
                }
                *arg2 = r;
                break;
            }
        }
        entry = (s16 *)((u8 *)entry + 0x360);
        obj = (fn_1_14E2DC_Obj *)((u8 *)obj + 0x360);
    }
}

/* opt_lifetimes off (as fn_1_13A460 and fn_1_13D460 in this file): retail reuses the body loop's registers in the
 * two searches. The cockpit (kind 1) and booster (kind 2) draws of fn_1_14E09C and fn_1_14E1E0 are written out;
 * the booster loop steps slot itself, as retail steps r31 */
#pragma opt_lifetimes off
void fn_1_14E2DC(void *parts, s16 index, f32 alpha) {
    void *cockpit_point = 0;
    void *booster_point = 0;
    s16 *entry;
    fn_1_14E2DC_Obj *slot;
    fn_1_14E2DC_Obj *obj;
    void *value;
    int same;
    s16 i;

    fn_1_14E2DC_body(parts, &cockpit_point, &booster_point, index, alpha);
    slot = (fn_1_14E2DC_Obj *)((u8 *)parts + (index << 2));
    lbl_8006DAEC();
    same = lbl_1_rodata_9C30 == alpha;
    if (cockpit_point != 0) {
        if (!same) {
            fn_1_55FF0(alpha);
        }
        entry = parts;
        obj = slot;
        for (i = 0; (u32)i < 3; i++) {
            if (fn_1_14F344(*entry) == 1) {
                value = obj->ref->value->value;
                if (value != 0) {
                    lbl_8006E0A4(cockpit_point);
                    fn_80072558();
                    fn_1_151C3C(1, *entry);
                    if (same) {
                        fn_1_556B8(value);
                    } else {
                        fn_1_55210(value);
                    }
                    fn_1_151C78();
                }
            }
            entry = (s16 *)((u8 *)entry + 0x360);
            obj = (fn_1_14E2DC_Obj *)((u8 *)obj + 0x360);
        }
    }
    lbl_8006DBE4();
    same = lbl_1_rodata_9C30 == alpha;
    if (booster_point != 0) {
        if (!same) {
            fn_1_55FF0(alpha);
        }
        entry = parts;
        for (i = 0; (u32)i < 3; i++) {
            if (fn_1_14F344(*entry) == 2) {
                value = slot->ref->value->value;
                if (value != 0) {
                    lbl_8006E0A4(booster_point);
                    fn_80072558();
                    fn_1_151C3C(2, *entry);
                    if (same) {
                        fn_1_556B8(value);
                    } else {
                        fn_1_55210(value);
                    }
                    fn_1_151C78();
                }
            }
            entry = (s16 *)((u8 *)entry + 0x360);
            slot = (fn_1_14E2DC_Obj *)((u8 *)slot + 0x360);
        }
    }
    lbl_8006DC20();
}
#pragma opt_lifetimes reset
/* fzgx:end fn_1_14E2DC */

/* fzgx:begin fn_1_14E5E4 noprologue */
#pragma opt_lifetimes off

/* Returns base + i * 0x360 + off for the first of three entries whose kind is 0. */
static inline void *fn_1_14E5E4_find(void *base, int off) {
    s16 i;
    s16 *entry = base;
    void *r = 0;
    for (i = 0; i < 3; i++) {
        if (fn_1_14F344(*entry) == 0) {
            r = (u8 *)base + i * 0x360 + off;
            break;
        }
        entry = (entry + 0x360);
    }
    return r;
}

static inline void *fn_1_14E5E4_find2(void *base, int off) {
    s16 i;
    s16 *entry;
    void *r = 0;
    i = 0;
    entry = base;
    for (; i < 3; i++) {
        if (fn_1_14F344(*entry) == 0) {
            r = (u8 *)base + i * 0x360 + off;
            break;
        }
        entry = (entry + 0x360);
    }
    return r;
}

/* Same-TU siblings fn_1_14DEC8 / fn_1_14E09C (and its kind-2 twin), inlined here by retail. */
static inline void drawKind0(void *arg0, void **arg1, void **argB, s16 arg3, int arg4, f32 arg5) {
    Obj *obj;
    s16 *entry;
    s16 i;
    int same;
    void *value;
    void *second;

    second = *argB;
    same = lbl_1_rodata_9C30 == arg5;
    if (!same) {
        fn_1_55FF0(arg5);
    }

    i = 0;
    entry = arg0;
    obj = (Obj *)((u8 *)arg0 + (arg3 << 2));
    for (; (u32)i < 3; i++) {
        if (fn_1_14F344(*entry) == 0) {
            value = obj->ref->value->value;
            if (value != 0) {
                fn_80072558();
                fn_1_151C3C(0, *(s16 *)((u8 *)arg0 + i * 0x360));
                if (same || arg4 != 0) {
                    fn_1_556B8(value);
                } else {
                    fn_1_55210(value);
                }
                fn_1_151C78();
                value = 0;
                second = arg0;
                for (i = 0; (u32)i < 3; i++) {
                    if (fn_1_14F344(*(s16 *)second) == 0) {
                        value = (u8 *)arg0 + i * 0x360 + 0x23c;
                        break;
                    }
                    second = (u8 *)second + 0x360;
                }
                second = 0;
                *arg1 = value;
                i = 0;
                value = arg0;
                for (; (u32)i < 3; i++) {
                    if (fn_1_14F344(*(s16 *)value) == 0) {
                        second = (u8 *)arg0 + i * 0x360 + 0x228;
                        break;
                    }
                    value = (u8 *)value + 0x360;
                }
                break;
            }
        }
        entry = (s16 *)((u8 *)entry + 0x360);
        obj = (Obj *)((u8 *)obj + 0x360);
    }
    *argB = second;
}

static inline void drawKinds(void *arg0, void *arg1, void *argB, s16 arg2, int arg3, f32 arg4) {
    s16 i;
    void *value;
    Obj *obj;
    Obj *obj2;
    s16 *entry;
    int same;

    same = lbl_1_rodata_9C30 == arg4;
    if (arg1 != 0) {
        if (!same) {
            fn_1_55FF0(arg4);
        }

        entry = arg0;
        obj = (Obj *)((u8 *)arg0 + (arg2 << 2));
        for (i = 0; (u32)i < 3; i++) {
            if (fn_1_14F344(*entry) == 1) {
                value = obj->ref->value->value;
                if (value != 0) {
                    lbl_8006E0A4(arg1);
                    fn_80072558();
                    fn_1_151C3C(1, *entry);
                    if (same || arg3 != 0) {
                        fn_1_556B8(value);
                    } else {
                        fn_1_55210(value);
                    }
                    fn_1_151C78();
                }
            }
            entry = (s16 *)((u8 *)entry + 0x360);
            obj = (Obj *)((u8 *)obj + 0x360);
        }
    }
    lbl_8006DBE4();
    same = lbl_1_rodata_9C30 == arg4;
    if (argB != 0) {
        if (!same) {
            fn_1_55FF0(arg4);
        }

        entry = arg0;
        obj2 = (Obj *)((u8 *)arg0 + (arg2 << 2));
        for (i = 0; (u32)i < 3; i++) {
            if (fn_1_14F344(*entry) == 2) {
                value = obj2->ref->value->value;
                if (value != 0) {
                    lbl_8006E0A4(argB);
                    fn_80072558();
                    fn_1_151C3C(2, *entry);
                    if (same || arg3 != 0) {
                        fn_1_556B8(value);
                    } else {
                        fn_1_55210(value);
                    }
                    fn_1_151C78();
                }
            }
            entry = (s16 *)((u8 *)entry + 0x360);
            obj2 = (Obj *)((u8 *)obj2 + 0x360);
        }
    }
}

void fn_1_14E5E4(void *arg0, s16 arg1, f32 arg2) {
    void *a;
    void *b;

    a = 0;
    b = 0;
    drawKind0(arg0, &a, &b, arg1, 1, arg2);
    lbl_8006DAEC();
    drawKinds(arg0, a, b, arg1, 1, arg2);
    lbl_8006DC20();
}
/* fzgx:end fn_1_14E5E4 */

/* fzgx:begin fn_1_14E8A4 noprologue */
#include "types.h"
#include "dolphin/types.h"
#include "rel/main_rel/globals.h"
#include "game/pad.h"
#include "rel/main_rel/sel_static_disp.h"
#include "font.h"
#include "rel/main_rel/game.h"
#include "rel/main_rel/car_test.h"


typedef unsigned long u32;

typedef struct {
    u32 v[8];
} Word8;

typedef float f32;

typedef signed long s32;

typedef unsigned char u8;

typedef struct {
    u8 pad0[0x4];
    f32 unk_4;
    f32 unk_8;
    f32 unk_C;
    f32 unk_10;
    f32 unk_14;
    u8 pad18[0x18];
    s32 unk_30;
    u8 pad34[0x24];
} Sp8;

typedef struct {
    u32 value[22];
} Fn139F18Data;

typedef struct StaticDispParams {
    s32 id;
    f32 x;
    f32 y;
    f32 z;
    u32 unk1[8];
    s32 count;
    u32 unk2[9];
} StaticDispParams;

struct Struct_26F8 {
    u32 unk00;
    f32 unk04;
    f32 unk08;
    f32 unk0C;
    u8 pad10[0x1C];
    f32 unk2C;
    u32 unk30;
    u8 pad34[4];
    u32 unk38;
    u8 pad3C[0x1C];
};

typedef struct {
    const char *p[9];
} PtrTab;

struct fn_1_13F8C4_lbl_801A6410 {
    u32 unk_0;
};

struct fn_1_149C64_lbl_1_bss_8E43C {
    u32 unk_0;
};

struct fn_1_149C64_lbl_1_bss_8E440 {
    u32 unk_0;
};

typedef struct {
    s16 indices[2];
    u8 pad8[4];
    u32 flags;
} Source;

typedef struct {
    s16 index;
    u8 pad2[0x1e];
    char text[0x320];
    void *object;
    void *handle[4];
} Display;

struct Sig_fn_80071718_fn_80071718_Arg0 {
    u8 pad_0[0xC];
    u32 unk_C;
};

struct Sig_fn_800711A8_fn_800711A8_Entry {
    u8 pad_00[0x24];
    void *field_24;
};

struct Sig_fn_800711A8_fn_800711A8_Arg0 {
    s32 count;
    u8 pad_04[4];
    struct Sig_fn_800711A8_fn_800711A8_Entry **entries;
    u8 pad_0C[4];
    u32 field_10;
    void *field_14;
};

typedef struct {
    u8 data[4];
    f32 value;
    u8 tail[8];
} Fn1_14E9E4Entry;

typedef struct fn_1_150C8C_Entry {
    u8 pad[0x68];
    u32 active;
    u8 tail[0x40];
} fn_1_150C8C_Entry;

typedef struct fn_1_150C8C_Object {
    u8 pad_84[0x84];
    s32 count;
    fn_1_150C8C_Entry entries[1];
} fn_1_150C8C_Object;

typedef struct fn_1_150F30_StaticDisp {
    u8 pad_2728[0x2728];
    s32 unk_2728;
    s32 unk_272c;
} fn_1_150F30_StaticDisp;

typedef struct Fn14E09CValue {
    void *value;
} Fn14E09CValue;

typedef struct Fn14E09CRef {
    u8 pad8[8];
    Fn14E09CValue *value;
} Fn14E09CRef;

typedef struct Fn14E09CObj {
    u8 pad344[0x344];
    Fn14E09CRef *ref;
} Fn14E09CObj;

typedef struct DispNode {
    u8 pad[4];
    f32 value;
} DispNode;

typedef struct DispChildList {
    DispNode *child[3];
} DispChildList;

typedef struct DispObject {
    u32 flags;
    u8 pad0[12];
    f32 value;
    u8 pad1[32];
    DispChildList *children;
} DispObject;

typedef struct fn_1_151668_StaticDispEntry {
    f32 first;
    u8 pad0[0x18];
    f32 values[3];
    DispObject *object;
    u8 active;
    u8 scale_first;
    u8 scale_second;
    u8 clear_flag;
    u8 pad2[0x0c];
} fn_1_151668_StaticDispEntry;

typedef struct fn_1_151668_StaticDisp {
    u8 pad0[0x1830];
    fn_1_151668_StaticDispEntry entries[63];
    u8 pad1[0x30];
    s32 entry_count;
    s32 value_2728;
    s32 value_272c;
} fn_1_151668_StaticDisp;

typedef unsigned short u16;

typedef struct {
void *value;
} Val;

typedef struct {
u8 pad8[8];
Val *value;
} Ref;

typedef struct {
u8 pad344[0x344];
Ref *ref;
} Obj;

typedef struct CompareEntry {
    s16 index;
    f32 value;
} CompareEntry;

typedef struct fn_1_14DEC8_FontVertex {
f32 x, y, z;
} fn_1_14DEC8_FontVertex;

typedef struct fn_1_14DEC8_FontDrawPacket fn_1_14DEC8_FontDrawPacket;

struct fn_1_14DEC8_FontDrawPacket {
u32 image;
f32 x, y, z;
f32 scale_x, scale_y;
f32 u0, v0, u1, v1;
s16 rotation_z, rotation_y;
f32 alpha;
u32 flags;
f32 depth;
u8 color[4], color_add[4];
u32 format;
u16 width, height;
void* pixels;
fn_1_14DEC8_FontDrawPacket* secondary;
void (*vertex_callback)(fn_1_14DEC8_FontDrawPacket* packet, fn_1_14DEC8_FontVertex* vertices);
u32 unk_54;
};

typedef struct {
    u32 words[3];
} Blend3;

typedef struct {
    u8 *kind;        /* 0x00: descriptor pointer, byte 3 is the blend key */
    f32 f04;
    f32 f08;
    f32 f0C;
    f32 f10;
    f32 f14;
    f32 f18;
    f32 f1C;
    f32 f20;
    f32 f24;
    f32 f28;
    f32 f2C;
    f32 f30;
    f32 f34;
    f32 f38;
    f32 f3C;
    f32 f40;
    f32 f44;
    u8 b48;
    u8 b49;
    u8 pad4A[2];
    f32 f4C;
    f32 f50;
    Blend3 tail[8];  /* 0x54..0xB4 */
} DispEntry;

typedef s32 (*Sig_fn_8007E96C_fn_8007E96C_Compare)(u32, u32);

struct Names {
	u8 *p[75];
};

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Fn183D28Vec3;

typedef struct Pool {
    u8 pad_00[0x48];
    f64 c48;
    u8 pad_50[4];
    f32 c54;
    u8 pad_58[4];
    f32 c5c;
    u8 pad_60[8];
    f32 c68;
    f32 c6c;
    f32 c70;
    u8 pad_74[4];
    f64 c78;
    f64 c80;
} Pool;

typedef struct CameraState151054 {
    u8 pad_0[0x118];
    s32 unk_118;
} CameraState151054;

typedef struct fn_1_150D3C_Entry {
    u8 pad_08[8];
    u32 flags;
    u8 pad_0c[0x20];
    f32 x;
    f32 y;
    f32 z;
    u8 tail[0x74];
} fn_1_150D3C_Entry;

typedef struct Object {
    u8 pad_84[0x84];
    s32 count;
    fn_1_150D3C_Entry entries[1];
} Object;

typedef struct Rotation151054 {
    u32 unk_0;
    f32 unk_4;
} Rotation151054;

typedef struct Display151054 {
    u32 unk_0;
    u8 pad_4[0xC];
    f32 unk_10;
    u8 pad_14[0x20];
    Rotation151054 **unk_34;
} Display151054;

typedef struct Entry151054 {
    f32 unk_1824;
    f32 unk_1828;
    f32 unk_182C;
    f32 unk_1830;
    f32 unk_1834;
    f32 unk_1838;
    f32 unk_183C;
    f32 unk_1840;
    f32 unk_1844;
    f32 unk_1848;
    f32 unk_184C;
    f32 unk_1850;
    f32 unk_1854;
    Display151054 *unk_1858;
    u8 unk_185C;
    u8 unk_185D;
    u8 unk_185E;
    u8 unk_185F;
} Entry151054;

typedef struct State151054 {
    u8 pad_0[0x1824];
    Entry151054 entries[64];
    s32 unk_2724;
    s32 unk_2728;
    s32 unk_272C;
    f32 unk_2730;
    f32 unk_2734;
    f32 unk_2738;
    f32 unk_273C;
    f32 unk_2740;
    f32 unk_2744;
} State151054;

typedef struct fn_1_14DEC8_2_FontVertex {
f32 x, y, z;
} fn_1_14DEC8_2_FontVertex;

typedef struct fn_1_14DEC8_2_FontDrawPacket fn_1_14DEC8_2_FontDrawPacket;

struct fn_1_14DEC8_2_FontDrawPacket {
u32 image;
f32 x, y, z;
f32 scale_x, scale_y;
f32 u0, v0, u1, v1;
s16 rotation_z, rotation_y;
f32 alpha;
u32 flags;
f32 depth;
u8 color[4], color_add[4];
u32 format;
u16 width, height;
void* pixels;
fn_1_14DEC8_2_FontDrawPacket* secondary;
void (*vertex_callback)(fn_1_14DEC8_2_FontDrawPacket* packet, fn_1_14DEC8_2_FontVertex* vertices);
u32 unk_54;
};

typedef s32 (*Sig_fn_8007E96C_fn_8007E96C_Compare)(u32, u32);
extern u16 lbl_1_bss_50EC[10];
extern u32 lbl_801A66A4;
extern void fn_1_14A1AC(u8 arg);
extern const f32 lbl_1_rodata_99A4;
extern u32 fn_1_5910(void);
extern u32 fn_1_149FB4(s32 index);
extern u8 fn_1_3F864(void);
extern void fn_1_A52B0(s32 index);
extern void fn_1_A2D84(u32 arg0);
extern f64 lbl_1_rodata_99B0;
extern int fn_1_8623C(void);
extern void OSPanic(const char *file, int line, const char *msg, ...);
extern u32 lbl_801A66B4;
extern void fn_1_14E9E4(int arg0, void *arg1);
extern u32 __cvt_fp2unsigned(f32);
extern int sprintf(char *s, const char *format, ...);
extern char *strcpy(char *dst, const char *src);
extern void fn_1_14A9D0();
extern void fn_1_14BFD8(s16 port, u8 *sel, s32 arg2);
extern void fn_1_14CA4C(void);
extern s32 fn_1_C24A4(void);
extern u8 fn_1_B7C00(void);
extern void fn_1_320A4(void);
extern u8 lbl_1_rodata_9B04[300];
extern s32 fn_1_12ADA0(void *arg0, void *arg1);
extern void fn_1_8019C(void *arg0);
extern s32 fn_1_12A7C4(void *arg0, void *arg1, void *arg2);
extern u8 lbl_8015B200[];
extern size_t strlen(const char *str);
extern void fn_1_12AB38(void *arg0);
extern void *fn_1_D3884(void *name);
extern void fn_1_14D728(Source *source, Display *displays);
extern void fn_80071718(void *arg0);
extern void fn_800711A8(void *arg0);
extern s16 fn_1_14F344(s16);
extern u8 lbl_1_rodata_9CDC[1200];
extern u8 *fn_1_14F608(void *arg0);
extern void fn_80008BA8(void *dst, void *src, u32 size);
extern u8 lbl_1_rodata_A18C[1800];
extern s32 fn_1_14FE48(void *arg0, void *arg1);
extern void *fn_1_14FDAC(void *arg0, void *arg1, s16 arg2, void *arg3);
extern const u8 lbl_1_rodata_AF9C[2040];
extern u8 lbl_1_rodata_B794[240];
extern s16 fn_1_14F090(s16, s16);
extern s16 fn_1_14F01C(s16);
extern u32 lbl_1_rodata_99D8[75];
extern u8 lbl_1_rodata_CB98[324];
extern s32 fn_1_465D0(char *path, s32 arg1);
extern s32 fn_1_14FD6C(s32 *arg0, s32 *arg1);
extern void qsort(void *arg0, u32 arg1, s32 arg2, void *callback);
extern char *strtok(char *string, const char *delimiters);
extern void fn_1_150C8C(fn_1_150C8C_Object *obj);
extern void fn_1_150F30(fn_1_150F30_StaticDisp *self);
extern f32 lbl_1_rodata_CF70[54];
extern void fn_1_14BFB8(void);
extern u32 lbl_801A63C0;
extern u32 fn_1_14D6D8(s16 index);
extern void fn_1_14DEC8();
extern void fn_1_14E09C();
extern void fn_1_14E1E0();
extern u8 lbl_1_rodata_B884[76];
extern u8 lbl_1_rodata_B8D8[1200];
extern u8 lbl_1_rodata_BD88[2400];
extern u8 lbl_1_rodata_C6E8[1200];
extern u8 lbl_1_rodata_CCDC[308];
extern void fn_1_14FD7C(u32 *, u32);
extern void fn_1_9A508();
extern void fn_1_9AD54(void);
extern u32 fn_1_9D260(void);
extern void fn_1_150D3C(Object *obj, void *arg);
extern void fn_1_150654(void);
extern void fn_1_151054(State151054 *arg0);
extern void fn_1_103090(void *entry);
extern void fn_1_1030A4(void *entry);
extern void fn_1_103264(void *entry, void *arg);
extern void fn_1_151668(fn_1_151668_StaticDisp *self);
extern const f32 lbl_1_rodata_CF40[];
extern void fn_1_150F74(void *self);
extern void fn_1_3F2A0(void);
extern u32 fn_1_14BE30(void);
extern s32 fn_1_1555B0(s32 value);
extern void fn_1_1556B4(u8 arg0, u8 arg1);
extern u32 lbl_801A66A0;
extern void fn_1_12EF80(s16 value, s16 *row, s16 *column);
extern s16 fn_1_12EF24(s16 row, s16 column);
extern u32 fn_1_F89E4(u8 value);
extern u32 fn_1_155F8C(void);
extern void fn_1_14CAC8(void);
extern void fn_1_A2DC4(u32 arg0);
extern s32 fn_1_14CEB8(u8 *name);
extern void fn_1_155FB4(char *arg);
extern char *strncpy(char *dst, const char *src, size_t n);
extern s32 strncmp(const char *s1, const char *s2, size_t n);
extern void OSReport(const char *msg, ...);
extern u8 *lbl_1_bss_25CD0[];
extern void fn_80008BEC(void *dest, int value, u32 size);
extern u8 *strstr(const u8 *str, const u8 *needle);
extern u8 lbl_1_bss_8E598[148];
extern u8 lbl_1_bss_8E62C[132];
extern const u8 lbl_1_rodata_9828[172];
extern const u8 lbl_1_rodata_98D4[208];
extern void fn_1_517EC(FontDrawPacket *p, s16 x, s16 y, s16 width, s16 height, s16 texture_width, s16 texture_height);
extern const f32 lbl_1_rodata_9C30;
extern void fn_1_55FF0();
extern void fn_80072558(void);
extern void fn_1_151C3C(s16 index, s16 row);
extern void fn_1_556B8(void *value);
extern void fn_1_55210(void *value);
extern void fn_1_151C78(void);
extern void lbl_8006E0A4(void *);
extern void lbl_8006DAEC(void);
extern void lbl_8006DBE4(void);
extern void lbl_8006DC20(void);
extern u8 lbl_1_bss_8E6B0[308];
extern u16 lbl_1_bss_8E7E4[722];
extern char * fn_1_14EBF8(s16, char *, s16);
extern char * fn_1_14EA74(s16, char *, s16);
extern s32 fn_1_14ED00(s32 arg0, void *arg1, s32 arg2);
extern u32 fn_8007E96C(u32, u32, u32, u32, Sig_fn_8007E96C_fn_8007E96C_Compare);
extern u8 fn_1_14E8A4__fzgx_offset_0[];
extern u8 fn_1_14E8CC__fzgx_offset_0[];
extern u8 fn_1_14E8F4__fzgx_offset_0[];
extern u8 fn_1_14E91C__fzgx_offset_0[];
extern u8 fn_1_14E944__fzgx_offset_0[];
extern u8 fn_1_14E96C__fzgx_offset_0[];
extern u8 fn_1_14E9A8__fzgx_offset_0[];
extern u8 fn_1_14EE00__fzgx_offset_64[];
extern u8 fn_1_14EE00__fzgx_offset_6C[];
extern u8 fn_1_14EE00__fzgx_offset_74[];
extern u8 fn_1_14EE00__fzgx_offset_7C[];
extern u8 fn_1_14EE00__fzgx_offset_84[];
extern u8 fn_1_14EE00__fzgx_offset_88[];
extern u8 lbl_1_data_43E78__fzgx_offset_0[];
extern u8 lbl_1_data_43E84__fzgx_offset_0[];
extern u8 lbl_1_data_43E88__fzgx_offset_0[];
extern u8 lbl_1_data_43E9C__fzgx_offset_0[];
extern u8 lbl_1_data_43EA8__fzgx_offset_0[];
extern u8 lbl_1_data_43EB8__fzgx_offset_0[];
extern u8 lbl_1_data_43EC8__fzgx_offset_0[];
extern u8 lbl_1_data_43EE8__fzgx_offset_0[];
extern u8 lbl_1_data_43EF4__fzgx_offset_0[];
extern u8 lbl_1_data_43F08__fzgx_offset_0[];
extern u8 lbl_1_data_43F18__fzgx_offset_0[];
extern u8 lbl_1_data_43F2C__fzgx_offset_0[];
extern u8 lbl_1_data_43F38__fzgx_offset_0[];
extern u8 lbl_1_data_43F4C__fzgx_offset_0[];
extern u8 lbl_1_data_43F54__fzgx_offset_0[];
extern u8 lbl_1_data_43F64__fzgx_offset_0[];
extern u8 lbl_1_data_43F74__fzgx_offset_0[];
extern u8 lbl_1_data_43F84__fzgx_offset_0[];
extern u8 lbl_1_data_43F90__fzgx_offset_0[];
extern u8 lbl_1_data_43FA0__fzgx_offset_0[];
extern u8 lbl_1_data_43FB0__fzgx_offset_0[];
extern u8 lbl_1_data_43FC8__fzgx_offset_0[];
extern u8 lbl_1_data_43FD8__fzgx_offset_0[];
extern u8 lbl_1_data_43FEC__fzgx_offset_0[];
extern u8 lbl_1_data_43FF8__fzgx_offset_0[];
extern u8 lbl_1_data_44008__fzgx_offset_0[];
extern u8 lbl_1_data_44018__fzgx_offset_0[];
extern u8 lbl_1_data_44030__fzgx_offset_0[];
extern u8 lbl_1_data_44038__fzgx_offset_0[];
extern u8 lbl_1_data_44048__fzgx_offset_0[];
extern u8 lbl_1_data_44054__fzgx_offset_0[];
extern u8 lbl_1_data_44064__fzgx_offset_0[];
extern u8 lbl_1_data_44070__fzgx_offset_0[];
extern u8 lbl_1_data_44084__fzgx_offset_0[];
extern u8 lbl_1_data_44090__fzgx_offset_0[];
extern u8 lbl_1_data_440A4__fzgx_offset_0[];
extern u8 lbl_1_data_440B0__fzgx_offset_0[];
extern u8 lbl_1_data_440C0__fzgx_offset_0[];
extern u8 lbl_1_data_440CC__fzgx_offset_0[];
extern u8 lbl_1_data_440DC__fzgx_offset_0[];
extern u8 lbl_1_data_440EC__fzgx_offset_0[];
extern u8 lbl_1_data_44100__fzgx_offset_0[];
extern u8 lbl_1_data_4410C__fzgx_offset_0[];
extern u8 lbl_1_data_44120__fzgx_offset_0[];
extern u8 lbl_1_data_4412C__fzgx_offset_0[];
extern u8 lbl_1_data_44138__fzgx_offset_0[];
extern u8 lbl_1_data_44144__fzgx_offset_0[];
extern u8 lbl_1_data_44154__fzgx_offset_0[];
extern u8 lbl_1_data_44160__fzgx_offset_0[];
extern u8 lbl_1_data_44170__fzgx_offset_0[];
extern u8 lbl_1_data_4417C__fzgx_offset_0[];
extern u8 lbl_1_data_4418C__fzgx_offset_0[];
extern u8 lbl_1_data_4419C__fzgx_offset_0[];
extern u8 lbl_1_data_441AC__fzgx_offset_0[];
extern u8 lbl_1_data_441B8__fzgx_offset_0[];
extern u8 lbl_1_data_441D0__fzgx_offset_0[];
extern u8 lbl_1_data_441DC__fzgx_offset_0[];
extern u8 lbl_1_data_441EC__fzgx_offset_0[];
extern u8 lbl_1_data_441F8__fzgx_offset_0[];
extern u8 lbl_1_data_4420C__fzgx_offset_0[];
extern u8 lbl_1_data_44220__fzgx_offset_0[];
extern u8 lbl_1_data_4423C__fzgx_offset_0[];
extern u8 lbl_1_data_44244__fzgx_offset_0[];
extern u8 lbl_1_data_44250__fzgx_offset_0[];
extern u8 lbl_1_data_44260__fzgx_offset_0[];
extern u8 lbl_1_data_44270__fzgx_offset_0[];
extern u8 lbl_1_data_4427C__fzgx_offset_0[];
extern u8 lbl_1_data_44290__fzgx_offset_0[];
extern u8 lbl_1_data_4429C__fzgx_offset_0[];
extern u8 lbl_1_data_442AC__fzgx_offset_0[];
extern u8 lbl_1_data_442BC__fzgx_offset_0[];
extern u8 lbl_1_data_442D0__fzgx_offset_0[];
extern u8 lbl_1_data_442E0__fzgx_offset_0[];
extern u8 lbl_1_data_442F4__fzgx_offset_0[];
extern u8 lbl_1_data_44304__fzgx_offset_0[];
extern u8 lbl_1_data_4431C__fzgx_offset_0[];
extern u8 lbl_1_data_44328__fzgx_offset_0[];
extern u8 lbl_1_data_4433C__fzgx_offset_0[];
extern u8 lbl_1_data_4434C__fzgx_offset_0[];
extern u8 lbl_1_data_44360__fzgx_offset_0[];
extern u8 lbl_1_data_4436C__fzgx_offset_0[];
extern u8 lbl_1_data_44378__fzgx_offset_0[];
extern u8 lbl_1_data_44384__fzgx_offset_0[];
extern u8 lbl_1_data_44394__fzgx_offset_0[];
extern u8 lbl_1_data_443A4__fzgx_offset_0[];
extern u8 lbl_1_data_443B8__fzgx_offset_0[];
extern u8 lbl_1_data_443C8__fzgx_offset_0[];
extern u8 lbl_1_data_443DC__fzgx_offset_0[];
extern u8 lbl_1_data_443EC__fzgx_offset_0[];
extern u8 lbl_1_data_44400__fzgx_offset_0[];
extern u8 lbl_1_data_44410__fzgx_offset_0[];
extern u8 lbl_1_data_44424__fzgx_offset_0[];
extern u8 lbl_1_data_44430__fzgx_offset_0[];
extern u8 lbl_1_data_44444__fzgx_offset_0[];
extern u8 lbl_1_data_44450__fzgx_offset_0[];
extern u8 lbl_1_data_4445C__fzgx_offset_0[];
extern u8 lbl_1_data_44468__fzgx_offset_0[];
extern u8 lbl_1_data_44478__fzgx_offset_0[];
extern u8 lbl_1_data_4448C__fzgx_offset_0[];
extern u8 lbl_1_data_444AC__fzgx_offset_0[];
extern u8 lbl_1_data_444BC__fzgx_offset_0[];
extern u8 lbl_1_data_444D0__fzgx_offset_0[];
extern u8 lbl_1_data_444DC__fzgx_offset_0[];
extern u8 lbl_1_data_444F0__fzgx_offset_0[];
extern u8 lbl_1_data_444F8__fzgx_offset_0[];
extern u8 lbl_1_data_44504__fzgx_offset_0[];
extern u8 lbl_1_data_44510__fzgx_offset_0[];
extern u8 lbl_1_data_44520__fzgx_offset_0[];
extern u8 lbl_1_data_4452C__fzgx_offset_0[];
extern u8 lbl_1_data_4453C__fzgx_offset_0[];
extern u8 lbl_1_data_44548__fzgx_offset_0[];
extern u8 lbl_1_data_44558__fzgx_offset_0[];
extern u8 lbl_1_data_44568__fzgx_offset_0[];
extern u8 lbl_1_data_4457C__fzgx_offset_0[];
extern u8 lbl_1_data_4458C__fzgx_offset_0[];
extern u8 lbl_1_data_445A8__fzgx_offset_0[];
extern u8 lbl_1_data_445B8__fzgx_offset_0[];
extern u8 lbl_1_data_445CC__fzgx_offset_0[];
extern u8 lbl_1_data_445D8__fzgx_offset_0[];
extern u8 lbl_1_data_445E8__fzgx_offset_0[];
extern u8 lbl_1_data_445F4__fzgx_offset_0[];
extern u8 lbl_1_data_44608__fzgx_offset_0[];
extern u8 lbl_1_data_44614__fzgx_offset_0[];
extern u8 lbl_1_data_44624__fzgx_offset_0[];
extern u8 lbl_1_data_44630__fzgx_offset_0[];
extern u8 lbl_1_data_44640__fzgx_offset_0[];
extern u8 lbl_1_data_44650__fzgx_offset_0[];
extern u8 lbl_1_data_44664__fzgx_offset_0[];
extern u8 lbl_1_data_44670__fzgx_offset_0[];
extern u8 lbl_1_data_44684__fzgx_offset_0[];
extern u8 lbl_1_data_44690__fzgx_offset_0[];
extern u8 lbl_1_data_446A0__fzgx_offset_0[];
extern u8 lbl_1_data_446B0__fzgx_offset_0[];
extern u8 lbl_1_data_446C8__fzgx_offset_0[];
extern u8 lbl_1_data_446D8__fzgx_offset_0[];
extern u8 lbl_1_data_446EC__fzgx_offset_0[];
extern u8 lbl_1_data_446F8__fzgx_offset_0[];
extern u8 lbl_1_data_44708__fzgx_offset_0[];
extern u8 lbl_1_data_44714__fzgx_offset_0[];
extern u8 lbl_1_data_44728__fzgx_offset_0[];
extern u8 lbl_1_data_44738__fzgx_offset_0[];
extern u8 lbl_1_data_44750__fzgx_offset_0[];
extern u8 lbl_1_data_4475C__fzgx_offset_0[];
extern u8 lbl_1_data_4476C__fzgx_offset_0[];
extern u8 lbl_1_data_44778__fzgx_offset_0[];
extern u8 lbl_1_data_44788__fzgx_offset_0[];
extern u8 lbl_1_data_44794__fzgx_offset_0[];
extern u8 lbl_1_data_447A8__fzgx_offset_0[];
extern u8 lbl_1_data_447B0__fzgx_offset_0[];
extern u8 lbl_1_data_447BC__fzgx_offset_0[];
extern u8 lbl_1_data_447C8__fzgx_offset_0[];
extern u8 lbl_1_data_447DC__fzgx_offset_0[];
extern u8 lbl_1_data_447E8__fzgx_offset_0[];
extern u8 lbl_1_data_447FC__fzgx_offset_0[];
extern u8 lbl_1_data_44808__fzgx_offset_0[];
extern struct Names lbl_1_rodata_CE10;
extern s16 fn_1_3F0C8();
extern void fn_1_1507C4(Fn183D28Vec3 *pos, Fn183D28Vec3 *vel);
extern s32 fn_1_58C4(void);
extern void fn_1_5948(u32 arg0);
extern s16 camera_get_mode(void);
extern void fn_1_627C();
extern u32 fn_1_8627C(s32 index);
extern u8 lbl_1_bss_718E0[];
extern u32 fn_1_155F7C(void);
extern u8 lbl_1_rodata_A894[1800];
extern void *fn_1_36AD0(s16 arg0, u32 arg1);
extern void *fn_1_14F6F8(void *arg0, void *arg1, void *arg2, DispEntry *out);
extern void lbl_8006E1B0(Fn183D28Vec3 *, Fn183D28Vec3 *);
extern s32 fn_1_54E34(void *arg0, f32 arg1);
extern f32 fn_1_A71AC(void);
extern s16 fn_1_58E3C(void *source);
extern u32 lbl_8006DCA4(void);
extern u32 lbl_8006D5F0(void *, void *, f32);
extern void *memset(void *, int, u32);
extern void fn_1_1030D4(void *entry, void *arg);
extern f64 lbl_8006D188(s32 value);

typedef struct {
    s16 value;
    s16 sort_key;
} Fn1_14E8A4Entry;

int fn_1_14E8A4(const Fn1_14E8A4Entry *arg0, const Fn1_14E8A4Entry *arg1) {
    if (arg0->sort_key == arg1->sort_key) {
        return arg0->value - arg1->value;
    }
    return arg0->sort_key - arg1->sort_key;
}
/* fzgx:end fn_1_14E8A4 */

/* fzgx:begin fn_1_14E8CC noprologue */
typedef struct {
    s16 value;
    u8 pad[8];
    s16 sort_key;
} Fn1_14E8CCEntry;

int fn_1_14E8CC(const Fn1_14E8CCEntry *arg0, const Fn1_14E8CCEntry *arg1) {
    if (arg0->sort_key == arg1->sort_key) {
        return arg0->value - arg1->value;
    }
    return arg0->sort_key - arg1->sort_key;
}
/* fzgx:end fn_1_14E8CC */

/* fzgx:begin fn_1_14E8F4 noprologue */
typedef struct {
    s16 value;
    u8 padding[8];
    s16 sort_key;
} Fn1_14E8F4Entry;

int fn_1_14E8F4(const Fn1_14E8F4Entry *arg0, const Fn1_14E8F4Entry *arg1) {
    if (arg0->sort_key == arg1->sort_key) {
        return arg0->value - arg1->value;
    }
    return arg1->sort_key - arg0->sort_key;
}
/* fzgx:end fn_1_14E8F4 */

/* fzgx:begin fn_1_14E91C noprologue */
typedef struct {
    s16 value;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 sort_key;
} Fn1_14E91CEntry;

int fn_1_14E91C(const Fn1_14E91CEntry *arg0, const Fn1_14E91CEntry *arg1) {
    if (arg0->sort_key == arg1->sort_key) {
        return arg0->value - arg1->value;
    }
    return arg0->sort_key - arg1->sort_key;
}
/* fzgx:end fn_1_14E91C */

/* fzgx:begin fn_1_14E944 noprologue */
typedef struct {
    s16 value;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 sort_key;
} Fn1_14E944Entry;

int fn_1_14E944(const Fn1_14E944Entry *arg0, const Fn1_14E944Entry *arg1) {
    if (arg0->sort_key == arg1->sort_key) {
        return arg0->value - arg1->value;
    }
    return arg1->sort_key - arg0->sort_key;
}
/* fzgx:end fn_1_14E944 */

/* fzgx:begin fn_1_14E96C noprologue */
s32 fn_1_14E96C(const CompareEntry *a, const CompareEntry *b)
{
    if (a->value == b->value) {
        return a->index - b->index;
    }
    return (a->value - b->value);
}
/* fzgx:end fn_1_14E96C */

/* fzgx:begin fn_1_14E9A8 noprologue */
s32 fn_1_14E9A8(const CompareEntry *a, const CompareEntry *b)
{
    if (a->value == b->value) {
        return a->index - b->index;
    }
    return (b->value - a->value);
}
/* fzgx:end fn_1_14E9A8 */

/* fzgx:begin fn_1_14E9E4 noprologue */
typedef struct {
    Fn1_14E9E4Entry entries[75];
} Fn1_14E9E4Blob;


void fn_1_14E9E4(int arg0, void *arg1) {
    Fn1_14E9E4Blob buf;

    buf = *(Fn1_14E9E4Blob *)lbl_1_rodata_9CDC;
    buf.entries[(s16)arg0].value = ((Fn1_14E9E4Entry *)fn_1_14F608( (void *)(int)(arg0)))->value;
    fn_80008BA8( (void *)((u32)(arg1)), (void *)((u32)(&buf.entries[(s16)arg0])), 16);
}
/* fzgx:end fn_1_14E9E4 */

/* fzgx:begin fn_1_14EA74 noprologue */
typedef struct {
    u8 bytes[0x708];
} Fn1_14EA74Blob;


char * fn_1_14EA74(s16 arg0, char *arg1, s16 arg2) {
    char first[0x40];
    u8 second[0x40];
    Fn1_14EA74Blob local;
    const char *data;
    u8 *base;
    s32 index;

    data = (((char *)&lbl_1_data_43E78));
    local = *(const Fn1_14EA74Blob *)lbl_1_rodata_A18C;
    base = local.bytes;
    index = arg0 * 0x18 + arg2 * 4;
    if ((s16)fn_1_14FE48(*(void **)(base + index), (void *)(data + 0x2428)) < 2) {
        sprintf(arg1, data + 0x242c,
                fn_1_14FDAC(*(void **)(base + index), (void *)(data + 0x2428), 0, first));
    } else {
        if (fn_1_14F344(arg0) == 0) {
            fn_1_14FDAC(*(void **)(base + index), (void *)(data + 0x2428), 0, first);
            fn_1_14FDAC(*(void **)(base + index), (void *)(data + 0x2428), 1, second);
            if (second[0] == 0x2d) {
                sprintf(arg1, data + 0x2430, first, second);
            } else {
                sprintf(arg1, data + 0x2438, first, second);
            }
        }
        sprintf(arg1, data + 0x2438,
                fn_1_14FDAC(*(void **)(base + index), (void *)(data + 0x2428), 0, first),
                fn_1_14FDAC(*(void **)(base + index), (void *)(data + 0x2428), 1, second));
    }
    return arg1;
}
/* fzgx:end fn_1_14EA74 */
