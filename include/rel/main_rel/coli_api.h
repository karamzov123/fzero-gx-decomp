#ifndef REL_MAIN_REL_COLI_API_H
#define REL_MAIN_REL_COLI_API_H

#include "game/course_data.h"
#include "game/main_rel/car_types.h"
#include "game/scene_work.h"
#include "game/vec3.h"
#include "types.h"

ColiState *coli_get_state(void);
f32 coli_get_road_width(ColiProbe *road, f32 *out_ratio);
void coli_calc_mtxA_on_road(ColiProbe *road, s32 point_only, Vec3 *out, f32 pos, f32 width, f32 height_ratio);
void coli_get_road_point(ColiProbe *road, f32 pos, Vec3 *out);
void coli_calc_road_frames(f32 ratio, s32 index, CurveCache *curve_cache);
int coli_is_sect_range_joined(int current, int next, int limit);
int coli_is_sect_range_without_cylinder_change(int a, int b, int sect_count);
int coli_is_sect_range_without_split(int a, int b, int c);
int coli_is_sect_range_without_merge(int a, int b, int c);
u32 coli_get_trigger_area_flags(void *pos, u32 mask);
u32 coli_get_draw_area_flags(Vec3 *pos, u32 mask);
int coli_find_sect_near_start(Vec3 *pos, f32 *out);
s32 coli_find_sect_at_distance(f32 *out, f32 x, s32 start);
s32 coli_follow_sect_or_keep(Vec3 *point, f32 *ratio, s32 index);
s32 coli_touch_surfaces(Vec3 *end_pos, Vec3 *start_pos, s32 mask, s32 sect);
s32 coli_walk_to_sect(Vec3 *pos, f32 *ratio, s32 idx, s32 *branch, s32 strict);
f32 coli_get_sect_ratio(Vec3 *pos, s32 idx, s32 branch);
u32 coli_sweep_road(Vec3 *end, Vec3 *start, u32 flags, s32 *sects, u32 branch_record_count, TrackQuery *ctx, CurveCache *curve_cache);
s32 coli_find_nearest_branch(Vec3 *pos);
int coli_is_sect_range_joined_within(int a, int b, int count, f32 threshold);
int coli_is_branch_count_monotonic(int first, int second, int count, int no_rise);
void coli_test_no_road(Vec3 *end, Vec3 *start, u32 flags, CourseTrackNode *node, Vec3 *node_scale, void *ctx, CurveCache *curve_cache, s32 sect, f32 time);
f32 coli_calc_lineseg_lineseg_distance_sq(Vec3 *p1, Vec3 *p2, Vec3 *p3, Vec3 *p4, Vec3 *outA, Vec3 *outB);
s32 coli_find_sect_on_branch(Vec3 *pos, f32 *out_ratio, s32 index, s32 branch, Vec3 *out_pos);
s32 coli_follow_sect(Vec3 *pos, f32 *ratio, intptr_t index);
s32 coli_check_in_sect(Vec3 *pos, s32 idx, s32 branch);
void coli_draw_no_road(CourseTrackNode *self, f32 *frame, f32 t);
void coli_draw_road_line(uintptr_t road_scale, f32 left, f32 right);
void coli_draw_surface_strip(CourseTrackNode *self, f32 *frame, f32 t);
void coli_draw_cylinder_road(CourseTrackNode *entity, Vec3 *scale, f32 t);
s32 coli_pass_time_extension_gate(Vec3 *end, Vec3 *start, u32 *mask);

s32 coli_find_nearest_sect(Vec3 *pos, f32 *out_ratio);

void coli_test_flat_road(Vec3 *end, Vec3 *start, u32 search_flags, CourseTrackNode *seg, Vec3 *scale, TrackQuery *ctx, CurveCache *curve_cache, s32 id, f32 time);

f32 coli_calc_point_lineseg_distance(Vec3 *point, Vec3 *start, Vec3 *end, Vec3 *closest);

#endif
