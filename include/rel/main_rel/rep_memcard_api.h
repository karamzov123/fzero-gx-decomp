#ifndef REL_MAIN_REL_REP_MEMCARD_API_H
#define REL_MAIN_REL_REP_MEMCARD_API_H

#include "types.h"
#include "rel/main_rel/task_types.h"

/* rel/main_rel/rep_memcard.c */
void rep_memcard_init(TaskManager *event_manager);
void rep_memcard_exit(void);
s32 rep_memcard_is_busy(void);
void rep_memcard_set_next_state(s32 state);
void rep_memcard_set_data(void *data, u32 size);
u32 rep_memcard_take_data(void *dest);
u8 rep_memcard_is_canceled(void);
void *rep_memcard_get_data(s32 *size);
void subtitle_init(void);
void subtitle_clear(void);
void subtitle_set_pos(u32 x, u32 y);
void subtitle_set_line_spacing(f32 value);
void subtitle_set_char_interval(u32 value);
void subtitle_set_unread_flag(void);
void subtitle_clear_unread_flag(void);
void subtitle_update(void);

#endif
