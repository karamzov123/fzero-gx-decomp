#ifndef REL_MAIN_REL_BG_AUR_B_API_H
#define REL_MAIN_REL_BG_AUR_B_API_H

#include "thp_decoder.h"
#include "types.h"
#include "game/car_map.h"
#include "game/machine_record.h"

/* rel/main_rel/bg_aur_b.c */
int jpeg_decode(void *jpeg, int mode, void *image, void *u_or_width, void *v_or_height, THPDecoder *work);
void parts_set_color_record(MachineRecord *data);
void parts_set_color_callback(s16 kind, s16 part_id);
void parts_clear_color_callback(void);
u32 parts_get_color_byte(u32 value, s16 index);
void parts_set_color_byte(u32 *value, s16 index, int byte);
void car_map_init_sel(s16 *ids, s16 id_count, CarMapCell *table, s16 rows, s16 cols);
void car_map_init_fzcar_sel(s16 *ids, s16 id_count, CarMapCell *table, s16 rows, s16 cols);
void car_map_init_car_shop(s16 *ids, s16 id_count, CarMapCell *table, s16 rows, s16 cols);
int car_map_is_car_available(s16 id, CarMapCell *table, s16 rows, s16 cols);
s32 car_map_find_car(s16 *grp, s16 *ent, s16 id, u32 mask, CarMapCell *table, s16 rows, s16 cols);
s32 car_map_move_cursor(s16 id, s16 y, s16 x, CarMapCell *table, s16 rows, s16 cols);
s32 car_map_move_cursor_no_wrap(s32 id, s16 y, s16 x, CarMapCell *table, s16 rows, s16 cols);
s32 car_map_move_cursor_nearest(s16 player, s32 id, s16 y, s16 x, CarMapCell *table, s16 rows, s16 cols);

#endif
