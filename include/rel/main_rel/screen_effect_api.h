#ifndef REL_MAIN_REL_SCREEN_EFFECT_API_H
#define REL_MAIN_REL_SCREEN_EFFECT_API_H

#include "game/course_data.h"
#include "dolphin/gx/GXTexObj.h"
#include "types.h"

void screen_effect_free_heap(void);
void screen_effect_set_image(u8 slot, u8 index, void *image);
GXTexObj *screen_effect_get_tex_obj(u8 slot, u8 index);
void screen_effect_check_image_index(u8 slot, u8 index);
void screen_effect_init(void);
void screen_effect_draw_all(void);
void screen_effect_capture(s32 after_draw);
void screen_effect_set_capture_disabled(u8 slot, u8 value);
void screen_effect_free_all(void);
void screen_effect_image_noop(void);
void screen_effect_init_glow(s32 mode);
void screen_effect_draw_glow(void);
void screen_effect_setup_noise(void *effect);
void screen_effect_setup_noise_tev(void);
void screen_effect_load_noise_mtx(void);
u8 screen_effect_depth_to_alpha(u32 depth);
void screen_effect_draw_sphere_cull_front(void);
void screen_effect_draw_sphere_cull_back(void);
void screen_effect_suspend(void);
void screen_effect_resume(void);
void stage_reset(void);
void StageCalc(void *context);
void StageDisp(void *context);
void stage_unload(void);
void stage_find_course_map_model(void);
void stage_draw_course_map_image(s32 large);
void stage_draw_course_map(void);
void stage_init_objects(void);
void stage_init_fog(void);
intptr_t stage_select_lod_model_unit_scale(CourseModelSet *lod_table);
void stage_update_object_anims(void);
void stage_calc_object_centers(void);
void stage_calc_fog_anim(f32 time);
void stage_load(u32 course);
s16 stage_get_course_id(void);
u8 stage_is_file_load_disabled(void);
void stage_preload(s32 stage, int value);
void stage_unlock_files(s32 stage);
void stage_preload_select(s32 lock);
void stage_load_select(u32 course);
void stage_unload_select(void);
void stage_draw_select(s32 lit, s32 spin, u32 x, u32 y, u32 w, u32 h, f32 scale);

void screen_effect_set_distort_tex(GXTexObj *obj);

#endif
