#ifndef REL_CUSTOMIZE_EMBLEM_API_H
#define REL_CUSTOMIZE_EMBLEM_API_H

#include "types.h"
#include "rel/main_rel/task_types.h"

/* rel/customize/emblem.c */
u8 emblem_maker_get_canvas_index(void);
void emblem_maker_setup(u8 **canvases, TaskManager *calc_manager, TaskManager *disp_manager);
void emblem_maker_clear_event_managers(void);
void emblem_maker_init(void);
void emblem_maker_exit(void);
void emblem_maker_main(void);
void emblem_maker_request_quit(void);
u8 *emblem_maker_get_canvas(void);
u8 *emblem_maker_get_sample(u8 index);
u8 emblem_maker_get_sample_count(void);
void emblem_maker_undo_redo(u32 flags);
u8 emblem_maker_is_undo_oldest(void);
u8 emblem_maker_is_undo_newest(void);
void emblem_maker_push_undo(void);
u8 emblem_maker_matches_undo(void);
void emblem_maker_draw_undo(s16 time);

extern s32 emblem_maker_memcard_visible;
extern s32 emb_memcard_done;

#endif
