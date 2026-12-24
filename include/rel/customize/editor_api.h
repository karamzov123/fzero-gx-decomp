#ifndef REL_CUSTOMIZE_EDITOR_API_H
#define REL_CUSTOMIZE_EDITOR_API_H

#include "types.h"

/* rel/customize/editor.c */
void customize_editor_init(void);
void customize_editor_open(void);
void customize_editor_open_wait_press(void);
void customize_editor_free_previews(void);
void customize_editor_cycle_zoom(void);
void customize_editor_update(void);
void customize_editor_draw_window(s16 time);

#endif
