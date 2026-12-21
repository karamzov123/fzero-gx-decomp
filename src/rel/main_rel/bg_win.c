/* Built with -fp_contract off (TU-wide build setting, MWCC's default; SMB1's game code from the same engine builds this way). */
#include "types.h"
#include "msl/string.h"
#include "dolphin/os/OSError.h"
#include "rel/main_rel/globals.h"
#include "ppc_intrinsics.h"

/* String-resource layout shared by the endian conversion and name lookup.
 * bg_win_load_string_table swaps header words 08..18 and both words of each 8-byte row;
 * bg_win_lookup_string identifies the name length/offset and result offset fields. */
typedef struct {
    u32 length;
    u32 name_offset;
} BgWinStringEntry;

typedef struct {
    u32 unk_0;
    u32 value_offset;
} BgWinStringResult;

typedef struct {
    u8 pad_00[0x08];
    u32 count;
    u32 entries_offset;
    u32 results_offset;
    u32 unk_14;
    u32 unk_18;
} BgWinStringTable;

/* The loaded string table, kept as an address word. */
typedef struct {
    u32 unk_0;
    u32 unk_4;
    u8 pad_8[0x8];
} BgWinStrings;

typedef struct { u32 x; u32 y; u32 z; } fn_1_15B70C_Vec3;
typedef struct {
    u8 pad_0[0x04];
    fn_1_15B70C_Vec3 grp[5];
    u8 pad_40[0x0C];
    u32 *ptr_4C;
    u32 *ptr_50;
    u32 *ptr_54;
    u32 *ptr_58;
    u8 cnt_5C;
    u8 cnt_5D;
    u8 cnt_5E;
    u8 pad_5F;
    u32 *ptr_60[5];
    u32 *ptr_74[20];
    u32 *ptr_C4[20];
} fn_1_15B70C_Obj;
typedef struct {
    u8 pad_0[0x0C];
    fn_1_15B70C_Vec3 vec;
    u8 pad_18[0x24];
    u32 unk_3C;
} fn_1_15B70C_Entry;
extern s32 fn_8006FC1C(const char *a, const char *b);
BgWinStrings lbl_1_bss_8F8D0;

s32 bg_win_register_entry(s32 kind, fn_1_15B70C_Entry *entry) {
    fn_1_15B70C_Obj *obj;

    obj = (fn_1_15B70C_Obj *)lbl_1_data_2A7E0.unk_3C;
    switch (kind) {
    case 0:
        obj->grp[0] = entry->vec;
        break;
    case 1:
        obj->grp[1] = entry->vec;
        break;
    case 2:
        entry->unk_3C = 0;
        obj->grp[2] = entry->vec;
        obj->ptr_4C = (u32 *)entry;
        if (obj->cnt_5D < 20) {
            obj->ptr_74[obj->cnt_5D] = (u32 *)entry;
        }
        obj->cnt_5D++;
        break;
    case 3:
        entry->unk_3C = 0;
        obj->grp[3] = entry->vec;
        obj->ptr_50 = (u32 *)entry;
        if (obj->cnt_5D < 20) {
            obj->ptr_74[obj->cnt_5D] = (u32 *)entry;
        }
        obj->cnt_5D++;
        break;
    case 4:
        entry->unk_3C = 0;
        obj->grp[4] = entry->vec;
        obj->ptr_54 = (u32 *)entry;
        if (obj->cnt_5D < 20) {
            obj->ptr_74[obj->cnt_5D] = (u32 *)entry;
        }
        obj->cnt_5D++;
        break;
    case 5:
        entry->unk_3C = 0;
        obj->ptr_58 = (u32 *)entry;
        if (obj->cnt_5D < 20) {
            obj->ptr_74[obj->cnt_5D] = (u32 *)entry;
        }
        obj->cnt_5D++;
        break;
    case 6:
        if (obj->cnt_5C < 5) {
            obj->ptr_60[obj->cnt_5C] = (u32 *)entry;
        }
        obj->cnt_5C++;
    case 7:
        if (obj->cnt_5D < 20) {
            obj->ptr_74[obj->cnt_5D] = (u32 *)entry;
        }
        obj->cnt_5D++;
        break;
    case 8:
    case 9:
    case 10:
        if (obj->cnt_5E < 20) {
            obj->ptr_C4[obj->cnt_5E] = (u32 *)entry;
        }
        obj->cnt_5E++;
        break;
    default:
        break;
    }
    if (obj->cnt_5E >= 20) {
        OSPanic("bg_win.c", 0x163, "win gr over");
    }
    if (obj->cnt_5D >= 20) {
        OSPanic("bg_win.c", 0x164, "win bg over");
    }
    return 1;
}

static inline u32 swap32(u32 value) {
    u32 temp;

    temp = value;
    return PPC_LWBRX(&temp, 0);
}

void bg_win_load_string_table(BgWinStringTable *obj) {
    u32 count;

    lbl_1_bss_8F8D0.unk_0 = (u32)obj;
    if (obj != 0) {
        obj->count = swap32(obj->count);
        obj->entries_offset = swap32(obj->entries_offset);
        obj->results_offset = swap32(obj->results_offset);
        obj->unk_14 = swap32(obj->unk_14);
        obj->unk_18 = swap32(obj->unk_18);

        count = 0;
        while (count < obj->count) {
            BgWinStringEntry *a = (BgWinStringEntry *)((u8 *)obj + obj->entries_offset) + count;
            BgWinStringResult *b = (BgWinStringResult *)((u8 *)obj + obj->results_offset) + count;

            a->name_offset = swap32(a->name_offset);
            a->length = swap32(a->length);
            b->value_offset = swap32(b->value_offset);
            b->unk_0 = swap32(b->unk_0);

            count++;
        }
    }
}

char *bg_win_lookup_string(char *name) {
    u32 index;
    BgWinStringTable *table;
    u32 name_length;

    table = (BgWinStringTable *)lbl_1_bss_8F8D0.unk_0;
    if (table == 0) {
        return name;
    }

    name_length = ((u32)strlen(name));
    index = 0;
    while (index < table->count) {
        BgWinStringEntry *entry = (BgWinStringEntry *)((u8 *)table + table->entries_offset) + index;
        if (name_length == entry->length &&
            fn_8006FC1C((char *)table + entry->name_offset, name) != 0) {
            u32 result_offset = ((BgWinStringResult *)((u8 *)table + table->results_offset))[index].value_offset;
            return (char *)table + result_offset;
        }
        index++;
    }
    return name;
}


