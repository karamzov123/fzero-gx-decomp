#ifndef REL_TITLE_NAME_ENTRY_API_H
#define REL_TITLE_NAME_ENTRY_API_H

#include "types.h"
#include "rel/main_rel/task_types.h"

/* rel/title/name_entry.c */
void title_name_entry_init(TaskManager *main_manager, TaskManager *disp_manager, u8 port);
s32 title_name_entry_update(void);
void title_name_entry_exit(void);
void title_name_entry_get_name(char *dest);
void title_name_entry_resume(void);

#endif
