/* Built with -fp_contract off (TU-wide build setting, MWCC's default; SMB1's game code from the same engine builds this way). */
#include "types.h"
#include "msl/string.h"
#include "dolphin/os/OSError.h"
#include "rel/main_rel/globals.h"
#include "ppc_intrinsics.h"

/* String-resource layout shared by the endian conversion and name lookup.
 * bg_win_set_string_table swaps header words 08..18 and both words of each 8-byte row;
 * bg_win_translate_string identifies the name length/offset and result offset fields. */
typedef struct {
    u32 length;
    u32 name_offset;
} BgWinStringEntry;

typedef struct {
    u32 unread_swapped_word;
    u32 value_offset;
} BgWinStringResult;

typedef struct {
    u8 pad_00[0x08];
    u32 count;
    u32 entries_offset;
    u32 results_offset;
    u32 unread_swapped_14;
    u32 unread_swapped_18;
} BgWinStringTable;

/* The loaded string table, kept as an address word. */
typedef struct {
    void *table;
    u32 unused_word;
    u8 pad_8[0x8];
} BgWinStrings;

typedef struct { u32 x; u32 y; u32 z; } BgWinGxPos;
typedef struct {
    u8 pad_0[0x04];
    BgWinGxPos positions[5];
    u8 pad_40[0x0C];
    CourseObject *win_object_kind_2;
    CourseObject *win_object_kind_3;
    CourseObject *win_object_kind_4;
    CourseObject *win_object_kind_5;
    u8 podium_spot_count;
    u8 bg_count;
    u8 ground_count;
    u8 pad_5F;
    CourseObject *podium_spot_objects[5];
    CourseObject *podium_objects[20];
    CourseObject *ground_objects[20];
} BgWinGxWork;
extern s32 mathutil_str_equal(const char *a, const char *b);
BgWinStrings bg_win_strings;

s32 bg_win_gx_register_entry(s32 kind, CourseObject *entry) {
    BgWinGxWork *obj;

    obj = (BgWinGxWork *)current_background.work;
    switch (kind) {
    case 0:
        obj->positions[0] = *(BgWinGxPos *)&entry->pos;
        break;
    case 1:
        obj->positions[1] = *(BgWinGxPos *)&entry->pos;
        break;
    case 2:
        entry->matrix = 0;
        obj->positions[2] = *(BgWinGxPos *)&entry->pos;
        obj->win_object_kind_2 = entry;
        if (obj->bg_count < 20) {
            obj->podium_objects[obj->bg_count] = entry;
        }
        obj->bg_count++;
        break;
    case 3:
        entry->matrix = 0;
        obj->positions[3] = *(BgWinGxPos *)&entry->pos;
        obj->win_object_kind_3 = entry;
        if (obj->bg_count < 20) {
            obj->podium_objects[obj->bg_count] = entry;
        }
        obj->bg_count++;
        break;
    case 4:
        entry->matrix = 0;
        obj->positions[4] = *(BgWinGxPos *)&entry->pos;
        obj->win_object_kind_4 = entry;
        if (obj->bg_count < 20) {
            obj->podium_objects[obj->bg_count] = entry;
        }
        obj->bg_count++;
        break;
    case 5:
        entry->matrix = 0;
        obj->win_object_kind_5 = entry;
        if (obj->bg_count < 20) {
            obj->podium_objects[obj->bg_count] = entry;
        }
        obj->bg_count++;
        break;
    case 6:
        if (obj->podium_spot_count < 5) {
            obj->podium_spot_objects[obj->podium_spot_count] = entry;
        }
        obj->podium_spot_count++;
    case 7:
        if (obj->bg_count < 20) {
            obj->podium_objects[obj->bg_count] = entry;
        }
        obj->bg_count++;
        break;
    case 8:
    case 9:
    case 10:
        if (obj->ground_count < 20) {
            obj->ground_objects[obj->ground_count] = entry;
        }
        obj->ground_count++;
        break;
    default:
        break;
    }
    if (obj->ground_count >= 20) {
        OSPanic("bg_win.c", 0x163, "win gr over");
    }
    if (obj->bg_count >= 20) {
        OSPanic("bg_win.c", 0x164, "win bg over");
    }
    return 1;
}

static inline u32 swap32(u32 value) {
    u32 stored_value;

    stored_value = value;
    return PPC_LWBRX(&stored_value, 0);
}

void bg_win_set_string_table(BgWinStringTable *obj) {
    u32 count;

    bg_win_strings.table = obj;
    if (obj != 0) {
        obj->count = swap32(obj->count);
        obj->entries_offset = swap32(obj->entries_offset);
        obj->results_offset = swap32(obj->results_offset);
        obj->unread_swapped_14 = swap32(obj->unread_swapped_14);
        obj->unread_swapped_18 = swap32(obj->unread_swapped_18);

        count = 0;
        while (count < obj->count) {
            BgWinStringEntry *a = (BgWinStringEntry *)((u8 *)obj + obj->entries_offset) + count;
            BgWinStringResult *b = (BgWinStringResult *)((u8 *)obj + obj->results_offset) + count;

            a->name_offset = swap32(a->name_offset);
            a->length = swap32(a->length);
            b->value_offset = swap32(b->value_offset);
            b->unread_swapped_word = swap32(b->unread_swapped_word);

            count++;
        }
    }
}

char *bg_win_translate_string(char *name) {
    u32 index;
    BgWinStringTable *table;
    u32 name_length;

    table = (BgWinStringTable *)bg_win_strings.table;
    if (table == 0) {
        return name;
    }

    name_length = ((u32)strlen(name));
    index = 0;
    while (index < table->count) {
        BgWinStringEntry *entry = (BgWinStringEntry *)((u8 *)table + table->entries_offset) + index;
        if (name_length == entry->length &&
            mathutil_str_equal((char *)table + entry->name_offset, name) != 0) {
            u32 result_offset = ((BgWinStringResult *)((u8 *)table + table->results_offset))[index].value_offset;
            return (char *)table + result_offset;
        }
        index++;
    }
    return name;
}


