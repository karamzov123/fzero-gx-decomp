#ifndef REL_MAIN_REL_ENEMY_CTRL_API_H
#define REL_MAIN_REL_ENEMY_CTRL_API_H

#include "game/main_rel/car_types.h"
#include "types.h"
#include "version.h"

u32 enemy_ctrl_get_random_seed(void);
void enemy_ctrl_free(void);
void enemy_ctrl_reset_ai_wrapper(CarBody *body);
void enemy_ctrl_reset_ai(CarBody *body);
u8 *enemy_ctrl_get_line_data(void);
void enemy_ctrl_set_enabled(u8 value);
void hud_draw_screen(void);
void hud_draw_view(void);
void hud_draw_view_1p(void);
void hud_draw_view_split(void);
void hud_draw_view_ac(void);
void hud_draw_vertical_partition(void);
void hud_draw_horizontal_partition(void);
void hud_draw_player_mark(s16 x, s16 y, s16 z, s32 use_rac_images, f32 scale_x, f32 scale_y);
void hud_draw_energy_meter(s32 car_index);
void hud_draw_rank(int car_index);
void hud_draw_rank_ac(int car_index, int x, int y);
void hud_draw_machine_stock(s32 car_index);
void hud_draw_destroy_count(u32 car_index, u32 right_x, s32 y);
void hud_draw_speed(int car_index);
void hud_draw_lap_list(int x, int y);
void hud_start_lap_list_scroll(u8 value);
/* one lap time of the HUD */
typedef struct {
    f32 x;
    f32 y;
    f32 scale_x;
    f32 scale_y;
    f32 alpha;
    u32 time;
    s32 lap;
    GXColor color_add;
    GXColor color;
} HudLapTimeRow;

void hud_draw_lap_time_row(HudLapTimeRow *row);
void hud_draw_race_time(s32 x, s32 y, s32 minutes, s32 seconds, s32 ms);
void hud_show_reverse_warning(int car_index);
void hud_draw_course_out(int car_index);
void hud_draw_story_gauges(void);
void hud_draw_story_messages(void);
void hud_draw_time_left(s32 unused_seconds);
u32 hud_draw_above_race_time_dummy(s32 x, s32 y);
void hud_draw_live_icon(u32 x, u32 y);
void hud_draw_course_view_venue(s16 unused, f32 value);
void hud_draw_outlined_text(f32 x, f32 y, const char *text, f32 alpha);
#if VERSION != VERSION_JPN /* static in the Japanese build */
void hud_draw_course_view_lap_count(u32 unused, s16 lap_count, f32 alpha);
#endif
void hud_draw_course_view_record(u32 unused1, s16 unused2, f32 alpha);
void hud_draw_course_view(void);
void hud_init(void);
void hud_hide_all(void);
void hud_set_lap_time(u32 index, u32 value);
void hud_set_best_lap_time(u32 view, u32 time);
void hud_draw_course_map_marks(f32 fov, f32 x, f32 y);
void hud_draw_energy_meter_for_operation(s32 car_index);
void enemy_ctrl_setup_cars(CarBody *racer);
void enemy_ctrl_apply_ai_output(CarBody *self);

extern f32 enemy_ctrl_line_step;
extern f32 enemy_ctrl_line_scale;

void enemy_ctrl_init(CarBody *cars);
void EnemyTotalControlMain(CarBody *cars);
void EnemyControlMain(CarBody *car);

#endif
