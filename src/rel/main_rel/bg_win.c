/* Built with -fp_contract off (TU-wide build setting, MWCC's default; SMB1's game code from the same engine builds this way). */
#include "rel/main_rel/bg_win.h"
#include "dol/av.h"
#include "game/main_rel/course_work.h"
#include "types.h"
#include "msl/string.h"
#include "dolphin/os/OSError.h"
#include "rel/main_rel/globals.h"
#include "game/main_rel/course_work.h"
#include "ppc_intrinsics.h"

/* String-resource layout shared by the endian conversion and name lookup.
 * bg_win_set_string_table swaps header words 08..18 and both words of each 8-byte row;
 * bg_win_translate_string identifies the name length/offset and result offset fields. */

#include "game/main_rel/bg_win_types.h"

BgWinStrings bg_win_strings;

/* the objects by name: indices into background_win_gx_entry_rules (background.c) */
enum {
    WIN_ENTRY_CARDISP,
    WIN_ENTRY_GALDISP,
    WIN_ENTRY_WINNER01,
    WIN_ENTRY_WINNER02,
    WIN_ENTRY_WINNER03,
    WIN_ENTRY_WINNER04,
    WIN_ENTRY_HYOUSYOUSPOT,
    WIN_ENTRY_HYOUSYOU,
    WIN_ENTRY_MUT_GROUND,
    WIN_ENTRY_MUT_STARS,
    WIN_ENTRY_MUT_CITY_LIGHTS
};

s32 bg_win_gx_register_entry(s32 kind, CourseObject *object) {
    BgWinGxWork *work;

    work = current_background.work;
    switch (kind) {
    case WIN_ENTRY_CARDISP:
        work->positions[WIN_POS_UNREAD] = object->pos;
        break;
    case WIN_ENTRY_GALDISP:
        work->positions[WIN_POS_OTHER_ROBS] = object->pos;
        break;
    case WIN_ENTRY_WINNER01:
        object->matrix = 0;
        work->positions[WIN_POS_FIRST_PLACE] = object->pos;
        work->place_objects[0] = object;
        if (work->podium_count < 20) {
            work->podium_objects[work->podium_count] = object;
        }
        work->podium_count++;
        break;
    case WIN_ENTRY_WINNER02:
        object->matrix = 0;
        work->positions[WIN_POS_SECOND_PLACE] = object->pos;
        work->place_objects[1] = object;
        if (work->podium_count < 20) {
            work->podium_objects[work->podium_count] = object;
        }
        work->podium_count++;
        break;
    case WIN_ENTRY_WINNER03:
        object->matrix = 0;
        work->positions[WIN_POS_THIRD_PLACE] = object->pos;
        work->place_objects[2] = object;
        if (work->podium_count < 20) {
            work->podium_objects[work->podium_count] = object;
        }
        work->podium_count++;
        break;
    case WIN_ENTRY_WINNER04:
        object->matrix = 0;
        work->place_objects[3] = object;
        if (work->podium_count < 20) {
            work->podium_objects[work->podium_count] = object;
        }
        work->podium_count++;
        break;
    case WIN_ENTRY_HYOUSYOUSPOT:
        if (work->podium_spot_count < 5) {
            work->podium_spot_objects[work->podium_spot_count] = object;
        }
        work->podium_spot_count++;
    case WIN_ENTRY_HYOUSYOU:
        if (work->podium_count < 20) {
            work->podium_objects[work->podium_count] = object;
        }
        work->podium_count++;
        break;
    case WIN_ENTRY_MUT_GROUND:
    case WIN_ENTRY_MUT_STARS:
    case WIN_ENTRY_MUT_CITY_LIGHTS:
        if (work->ground_count < 20) {
            work->ground_objects[work->ground_count] = object;
        }
        work->ground_count++;
        break;
    default:
        break;
    }
    if (work->ground_count >= 20) {
        OSPanic("bg_win.c", 0x163, "win gr over");
    }
    if (work->podium_count >= 20) {
        OSPanic("bg_win.c", 0x164, "win bg over");
    }
    return 1;
}

static inline u32 swap32(u32 value) {
    u32 stored_value;

    stored_value = value;
    return PPC_LWBRX(&stored_value, 0);
}

void bg_win_set_string_table(BgWinStringTable *table) {
    u32 count;

    bg_win_strings.table = table;
    if (table != 0) {
        table->count = swap32(table->count);
        table->entries_offset = swap32(table->entries_offset);
        table->results_offset = swap32(table->results_offset);
        table->unread_swapped_14 = swap32(table->unread_swapped_14);
        table->unread_swapped_18 = swap32(table->unread_swapped_18);

        for (count = 0; count < table->count; count++) {
            BgWinStringEntry *a = (BgWinStringEntry *)((u8 *)table + table->entries_offset) + count;
            BgWinStringResult *b = (BgWinStringResult *)((u8 *)table + table->results_offset) + count;

            a->name_offset = swap32(a->name_offset);
            a->length = swap32(a->length);
            b->value_offset = swap32(b->value_offset);
            b->unread_swapped_word = swap32(b->unread_swapped_word);

        }
    }
}

char *bg_win_translate_string(char *name) {
    u32 index;
    BgWinStringTable *table;
    u32 name_length;

    table = bg_win_strings.table;
    if (table == 0) {
        return name;
    }

    name_length = (u32)strlen(name);
    for (index = 0; index < table->count; index++) {
        BgWinStringEntry *entry = (BgWinStringEntry *)((u8 *)table + table->entries_offset) + index;
        if (name_length == entry->length &&
            mathutil_str_equal((char *)table + entry->name_offset, name) != 0) {
            u32 result_offset = ((BgWinStringResult *)((u8 *)table + table->results_offset))[index].value_offset;
            return (char *)table + result_offset;
        }
    }
    return name;
}
