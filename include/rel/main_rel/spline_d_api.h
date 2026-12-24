#ifndef REL_MAIN_REL_SPLINE_D_API_H
#define REL_MAIN_REL_SPLINE_D_API_H

#include "types.h"
#include "game/game_progress.h"

/* rel/main_rel/spline_d.c */
void game_progress_add_non_ax_cars_to_shop(void);
void game_progress_add_ax_cars_to_shop(void);
void game_progress_add_non_ax_parts_to_shop(void);
void game_progress_add_ax_parts_to_shop(void);
void game_progress_clear_new_cars(void);
void game_progress_clear_new_parts(void);
void game_progress_scramble(GameProgress *save, u8 *dst);
void game_progress_set_course_new(u32 value);
void game_progress_set_music_new(s32 value);
void game_progress_set_item_owned(s16 item);
void game_progress_clear_item_new(s16 item);
void game_progress_clear_new_items(void);
void game_progress_init_course_records(u32 cup, u32 course_index, CourseRecords *table);

#endif
