#ifndef REL_CUSTOMIZE_CUSTOMIZE_API_H
#define REL_CUSTOMIZE_CUSTOMIZE_API_H

#include "game/car_map.h"
#include "game/customize/customize_types.h"
#include "game/main_rel/parts.h"
#include "game/render_view.h"
#include "game/shop_item.h"
#include "types.h"

/* rel/customize/customize.c */
void customize_set_parts_from_garage_slot(s16 garage_slot, s32 check_owned);
void customize_draw_dialog_panel(void);
void customize_draw_dialog_text(s32 y, const char *text);
void customize_draw_dialog_yes_no(u8 *choice);
void customize_get_visible_range(s16 *first, s16 *last, int row_count);
s32 customize_is_garage_slot_changed(s16 index);

extern CustomizeStockParts customize_part_models;
extern RenderView customize_render_views[4];
extern CustomizePanel customize_panel;
extern s16 customize_shop_top_choice;
extern u32 customize_parts_lod_shift;
extern MachineParts customize_garage_part_models[4];
extern CarMapCell customize_car_map_cells[7][7];
extern s16 customize_shop_part_count;
extern ShopItem customize_shop_items[44];
extern s16 customize_shop_item_count;
extern s16 customize_garage_anim_counter;
extern s16 customize_cursor_car;
extern s32 customize_parts_cust_dialog_active;
extern s32 customize_shown_tickets;
extern s16 customize_owned_car_count;
extern s16 customize_owned_cars[41];
extern s16 customize_owned_car_list_count;

#endif
