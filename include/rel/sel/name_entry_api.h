#ifndef REL_SEL_NAME_ENTRY_API_H
#define REL_SEL_NAME_ENTRY_API_H

#include "game/name_entry.h"
#include "types.h"
#include "rel/main_rel/task_types.h"

/* rel/sel/name_entry.c */
void name_entry_init(TaskManager *main_manager, TaskManager *disp_manager, u8 port);
s32 name_entry_update(void);
void name_entry_exit(void);
void name_entry_confirm(void);

extern NameEntryPage name_entry_pages_japanese[4];

#endif
