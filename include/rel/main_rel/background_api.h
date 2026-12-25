#ifndef REL_MAIN_REL_BACKGROUND_API_H
#define REL_MAIN_REL_BACKGROUND_API_H

#include "dolphin/gx/GXStruct.h"
#include "game/course_data.h"
#include "types.h"
#include "dol/av_model_archive.h"

void background_init(void);
void background_init_common(void);
void background_start(void);
void BackGroundCalc(void *context);
void background_call_view_hook(void);
void BackGroundDisp(void *context);
void background_unload(void);
void background_preload(int course_id, int flag);
void background_unlock_files(int course_id);
void background_load(int course_id);
void background_reset_object_anims(void);
void background_update_common(void);
void background_draw_common(void);
void background_setup_view(void);
void background_restore_ord_tbl(void);
void background_draw_objects(CourseObject *objects, s32 object_count);
void background_apply_billboard(s32 mode);
void background_pull_mtx_toward_view(void *center, f32 radius);
void *background_find_model(const char *name, s32 match_type);
s32 background_is_3p_or_4p(void);
u32 background_get_view_count_mask(void);
void background_free_model_files(void);
void background_draw_joint_model(AvModel *model, Skeleton *skeleton, void *joint_indices);
s32 background_register_start_model(s32 rule_index, AvModelEntry *entry);
void background_find_start_models(int course_id);
void background_init_start_grid(void);
void background_draw_start_grid(void);
void background_load_skeletons(CourseObject *obj, s32 count);
void background_free_skeletons(CourseObject *items, s32 count);

void background_set_add_color(GXColor *color);
void background_draw_object_range(CourseObject *objects, u32 first, u32 last, Mtx mtx);

#endif
