#ifndef REL_MAIN_REL_MACHINE_DISPLAY_H
#define REL_MAIN_REL_MACHINE_DISPLAY_H

#include "types.h"

extern const s16 sels_car_view_y_offsets[42]; /* Vertical offsets by machine */
extern const u32 sels_course_background_image_ids[15]; /* Image IDs */
extern const u32 sels_story_course_background_image_ids[10];

void sels_disp_car_name(s16 x, s16 y, u32 format, s16 index, s16 language, s16 slot,
                 int unavailable, f32 scale_x, f32 scale_y);
void sels_disp_car_name_by_parts(s16 x, s16 y, int format, s16 index, f32 scale_x, f32 scale_y,
                 s16 language, s16 body, s16 cockpit, s16 booster, f32 z);
void sels_disp_car_name_z(s16 x, s16 y, u32 format, s16 index, f32 scale_x, f32 scale_y,
                 s16 language, s16 slot, int unavailable, f32 z);
void sels_disp_car_param_graph(s16 x, s16 y, s16 index, s16 slot, s32 unavailable);

#endif
