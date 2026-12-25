#ifndef REL_MAIN_REL_SPLINE_API_H
#define REL_MAIN_REL_SPLINE_API_H

#include "game/game_progress.h"
#include "types.h"
#include "game/quat.h"

void game_progress_init(void);
void game_progress_set_default_cars_owned(GameProgress *save);
s16 game_progress_count_owned_cars(void);
s32 game_progress_is_car_owned(s16 car);
s32 game_progress_is_car_new(s16 car);
void game_progress_set_car_owned(s16 value);
void game_progress_add_default_cars_to_shop(void);
s32 game_progress_is_car_owned_or_in_shop(s16 value);
void game_progress_add_car_to_shop(s16 value);
void game_progress_set_default_parts_owned(void);
s32 game_progress_is_part_owned(s32 value);
s32 game_progress_is_part_new(s32 value);
void game_progress_set_part_owned(s16 value);
void game_progress_add_default_parts_to_shop(void);
int game_progress_is_part_in_shop(s16 value);
void game_progress_add_part_to_shop(s16 part);
void game_progress_unscramble(u8 *src, u8 *dst);
void game_progress_init_owned_courses(void);
s32 game_progress_is_course_owned(u8 value);
void game_progress_clear_owned_courses(void);
void game_progress_init_shop_courses(void);
int game_progress_is_course_in_shop(u8 value);
void game_progress_add_course_to_shop(u32 value);
void game_progress_clear_shop_courses(void);
void game_progress_clear_new_courses(void);
void game_progress_clear_course_new(u32 course);
void game_progress_init_music(void);
void game_progress_reset_shop_music_to_mute_city(void);
void game_progress_clear_music(void);
void game_progress_init_shop_music(void);
void game_progress_init_owned_music(void);
void game_progress_init_new_music(void);
void game_progress_add_music_to_shop(s32 value);
void game_progress_remove_music_from_shop(s32 value);
u8 game_progress_is_music_in_shop(s32 music);
void game_progress_clear_music_new(s32 value);
void game_progress_clear_music_owned(s32 value);
u8 game_progress_is_music_owned(s32 shift);
u32 game_progress_get_tickets(void);
void game_progress_set_tickets(u32 value);
char *game_progress_get_item_kind_name(s16 kind, s16 language, char *buffer);
char *game_progress_get_item_name(s16 index, s16 language, char *buffer);
s32 game_progress_is_item_owned(s16 item);
s32 game_progress_is_item_in_shop(s16 item);
s32 game_progress_is_item_new(s16 item);
void game_progress_init_owned_chapters(void);
s32 game_progress_is_chapter_owned(u8 index, u8 shift);
void game_progress_set_chapter_owned(u8 index, u8 shift);
void game_progress_clear_owned_chapters(u8 index);
void game_progress_init_shop_chapters(void);
s32 game_progress_is_chapter_in_shop(u8 index);
void game_progress_add_chapter_to_shop(u8 index);
void game_progress_clear_shop_chapters(void);
void game_progress_init_new_chapters(void);
s32 game_progress_is_chapter_new(u8 index);
void game_progress_set_chapter_new(u8 index);
void game_progress_clear_chapter_new(u8 index);
void game_progress_clear_new_chapters(void);
void game_progress_init_cleared_chapters(void);
s32 game_progress_is_chapter_cleared(u8 index, u8 shift);
void game_progress_set_chapter_cleared(u8 index, u8 shift);
void game_progress_clear_cleared_chapters(s32 index);
void game_progress_set_gp_race_finished(u8 car, u8 class_id, u8 cup, u8 race_index);
void game_progress_unlock_master_class(void);
u32 game_progress_is_master_class_unlocked(void);
s32 game_progress_is_master_class_new(void);
void game_progress_clear_master_class_new(void);
void game_progress_unlock_diamond_cup(void);
int game_progress_is_diamond_cup_unlocked(void);
s32 game_progress_is_diamond_cup_new(void);
void game_progress_clear_diamond_cup_new(void);
s32 game_progress_is_ax_cup_unlocked(s32 for_grand_prix);
void game_progress_set_cup_won(u8 class_id, u8 cup);
s32 game_progress_is_cup_won(u8 class_id, u8 cup);
s32 game_progress_is_ending_movie_unlocked(u32 car);
void game_progress_set_view_preset(s32 value);
u8 game_progress_get_view_preset(void);
void game_progress_clear_asked_questions(void);
void game_progress_set_question_asked(s16 index, u8 bit);
u32 game_progress_is_question_asked(s16 index, u8 bit);
void game_progress_init_subtitles(void);
int game_progress_is_subtitles_on(void);
void game_progress_toggle_subtitles(void);
void game_progress_unlock_ending_movie(s32 index);
u32 game_progress_is_ending_movie_unlocked_raw(s32 index);
f32 spline_eval(f32 value, s32 count, f32 *times, f32 *points, f32 *coefs);
void spline_init(u32 count, f32 *times, f32 *points, f32 *coefs);
void spline_squad_eval(Quat *out, u32 count, f32 value, f32 *times, Quat *quats);

#endif
