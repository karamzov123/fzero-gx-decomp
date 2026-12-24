#ifndef REL_CUSTOMIZE_CUSTOMIZE_API_H
#define REL_CUSTOMIZE_CUSTOMIZE_API_H

#include "types.h"

/* rel/customize/customize.c */
void customize_set_parts_from_garage_slot(s16 garage_slot, s32 check_owned);
void customize_draw_dialog_panel(void);
void customize_draw_dialog_text(s32 y, const char *text);
void customize_draw_dialog_yes_no(u8 *choice);
void customize_get_visible_range(s16 *first, s16 *last, int row_count);
s32 customize_is_garage_slot_changed(s16 index);

#endif
