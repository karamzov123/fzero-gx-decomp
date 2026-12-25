#ifndef REL_MAIN_REL_CUSTOM_MEMCARD_API_H
#define REL_MAIN_REL_CUSTOM_MEMCARD_API_H

#include "types.h"
#include "rel/main_rel/task_types.h"

/* rel/main_rel/custom_memcard.c */
void custom_memcard_init(TaskManager *main_manager, TaskManager *disp_manager);
#ifdef __MWERKS__
void CustomMemcardMain(); /* no prototype: a task takes an argument, but emb_paste_editor.c calls it without one */
#else
void CustomMemcardMain(void *context);
#endif
void custom_memcard_exit(void);
void custom_memcard_request_save(void *data, s32 slot);
void custom_memcard_request_load(void *data, s32 slot);
void custom_memcard_request_game_save(void);
s32 custom_memcard_is_busy(void);
int custom_memcard_get_last_slot(void);
void custom_memcard_start_garage_load(void);
s32 custom_memcard_is_garage_loading(void);
s32 custom_memcard_update_garage_load(void);

extern u32 custom_memcard_last_slot;

#endif
