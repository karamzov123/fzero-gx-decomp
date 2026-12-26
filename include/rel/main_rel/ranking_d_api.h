#ifndef REL_MAIN_REL_RANKING_D_API_H
#define REL_MAIN_REL_RANKING_D_API_H

#include "types.h"
#include "dol/av_model_archive.h"
#include "dol/av_model.h"
#include "rel/main_rel/ranking_archive.h"

/* rel/main_rel/ranking_d.c */
void bitmap_cache_open(int index, int flag);
void bitmap_cache_open_in_heap(int index, int flag, int heap_id);
void bitmap_cache_setup(int index, int flag);
int bitmap_cache_load(int id);
void bitmap_cache_close(int index);
s16 bitmap_cache_touch(s16 value, BitmapCache *entry);
void password_set_data(s32 time_ms, u8 car, u8 body, u8 cockpit, u8 booster, u8 balance, u8 course_id, const void *name,
    u64 player_id, u8 use_ax_car_number);
void password_encode(void);
u8 *password_get_string(void);
u64 password_make_player_id(void);
u8 password_get_body(void);
u8 password_get_cockpit(void);
u8 password_get_booster(void);
u8 *password_get_player_id_string(void);
void bg_win_gx_load(void);
void bg_win_gx_init(void);
void bg_win_gx_start(void);
void bg_win_gx_update(void);
void bg_win_gx_exit(void);
void bg_win_gx_draw(void);
void bg_win_gx_noop(void);
void bg_win_gx_hide_all(void);
void bg_win_gx_show_ground(void);
void bg_win_gx_show_podium(void);
void bg_win_gx_hide_podium(void);
void bg_win_gx_hide_podium_spot(void);
s32 bg_win_gx_register_model(s32 kind, AvModelEntry *entry);

extern u32 bg_win_gx_cleared_work[16];
extern const u8 game_race_points_by_place[32];
extern const u16 game_pilot_points_by_place[];
extern const u16 game_pilot_points_by_place_small_race[];
extern const u16 game_pilot_points_by_destroy_count[];
extern const u16 ranking_vs_points[];
extern const u16 ranking_gp_prize_tickets[4][5][6];
extern const u16 game_class_machine_stocks[];
extern const u16 ranking_gp_prize_parts[4][5][2];
extern const u16 ranking_special_parts[4];
extern const u16 ranking_prize_parts[6][3];

#endif
