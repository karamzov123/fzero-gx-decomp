#ifndef REL_MAIN_REL_ENEMY_CTRL_B_API_H
#define REL_MAIN_REL_ENEMY_CTRL_B_API_H

#include "types.h"

typedef struct {
	s16 x;
	s16 y;
	f32 size;
	s16 number_x;
	s16 number_y;
} HudRankFaceEntry;

/* rel/main_rel/enemy_ctrl_b.c */
void hud_draw_energy_meter_split(s32 car_index, s32 x, s32 y);
void hud_draw_rank_split(s32 car_index, s32 x, s32 y);
void hud_draw_speed_split(s32 car_index, s32 x, s32 y);
void hud_draw_lap_time(u32 pos_x, u32 pos_y, u32 view);
void hud_draw_split_dummy(s32 car_index, s32 x, s32 y);
void hud_draw_lap_count_split(s32 car_index, s32 x, s32 y);
void hud_draw_player_number(s32 car_index, s32 x, s32 y);

s16 hud_draw_rank_faces(const HudRankFaceEntry *entries, u8 count, s32 flag);

#endif
