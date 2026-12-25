#ifndef REL_MAIN_REL_SEL_STATIC_DISP_D_API_H
#define REL_MAIN_REL_SEL_STATIC_DISP_D_API_H

#include "game/machine_record.h"
#include "types.h"
#include "game/car_load_entry.h"
#include "game/machine_parameters.h"
#include "game/main_rel/parts.h"

/* Which of the three parts of a machine a part is; part numbers 0-24, 25-49 and 50-74. */
enum { PART_BODY, PART_COCKPIT, PART_BOOSTER };

#define PART_KINDS 3u /* unsigned: retail compares the kind unsigned in every loop over the three */
typedef struct {
    s16 language;
    u32 code;
    char name[0x40];
} NameCacheEntry;
typedef struct {
    s16 next;
    NameCacheEntry entries[20];
} NameCache;

/* rel/main_rel/sel_static_disp_d.c */
s16 parts_get_random_flagged(s16 kind, u32 required_mask, u32 forbidden_mask);
u32 parts_get_flags(s16 index);
char *parts_get_name(s16 part, char *out, s16 language);
s16 parts_get_total_weight(s16 body, s16 cockpit, s16 booster);
s16 parts_get_count(void);
s16 parts_get_count_of_kind(s16 kind);
s16 parts_get_part_of_kind(s16 kind, s16 index);
s16 parts_get_flagged_index_in_kind(s16 wanted, s16 kind, u32 mask);
s16 parts_get_kind(s16 part);
void parts_queue_car_files(PartSelection *selection, u8 *unused);
MachineParameterRecord *parts_calc_car_parameters(s16 body, s16 cockpit, s16 booster, MachineParameterRecord *out);
void parts_calc_record_parameters(s16 index, MachineParameterRecord *out);
void parts_init_name_codes(s32 *out, s16 count);
char *parts_get_car_name(s16 body, s16 cockpit, s16 booster, char *out, s16 language);

extern s32 parts_name_codes[77];
extern NameCache parts_name_cache;

void parts_free_car_emblems(CarEmblemModel (*emblems)[6]);

void parts_copy_from_record(CarLoadEntry *entry, MachineRecord *record);

#endif
