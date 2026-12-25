#ifndef REL_MAIN_REL_SCREEN_EFFECT_B_API_H
#define REL_MAIN_REL_SCREEN_EFFECT_B_API_H

#include "types.h"
#include "dol/av_model_archive.h"
#include "game/course_data.h"

/* rel/main_rel/screen_effect_b.c */
intptr_t stage_select_lod_model(CourseModelSet *lod_table, u32 *out, s32 coarsest, f32 scale);
AvModel *stage_select_lod_model_with_fade(CourseModelSet *lod_table, u32 *out_flags, f32 *outF, s32 coarsest, f32 scale);
AvModel *stage_select_lod_model_by_table(CourseModelSet *lod_table, u32 *out_flags, f32 *outF, CourseModelSet *threshold_table, f32 scale);
AvModelArchive *stage_get_model_archive(void);

#endif
