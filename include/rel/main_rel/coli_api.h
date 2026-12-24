#ifndef REL_MAIN_REL_COLI_API_H
#define REL_MAIN_REL_COLI_API_H

#include "types.h"

void coli_calc_road_frames(s32 index, f32 ratio, void *curve_cache);
int coli_is_sect_range_joined(int current, int next, int limit);
int coli_is_sect_range_without_cylinder_change(int a, int b, int c);
int coli_is_sect_range_without_split(int a, int b, int c);
int coli_is_sect_range_without_merge(int a, int b, int c);
u32 coli_get_trigger_area_flags(void *pos, u32 mask);
u32 coli_get_draw_area_flags(void *pos, u32 mask);
int coli_find_sect_near_start(void *pos, f32 *out);
s32 coli_find_sect_at_distance(f32 *out, s32 start, f32 x);
s32 coli_follow_sect_or_keep(void *point, f32 *ratio, s32 index);

#endif
