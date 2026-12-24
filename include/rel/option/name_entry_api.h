#ifndef REL_OPTION_NAME_ENTRY_API_H
#define REL_OPTION_NAME_ENTRY_API_H

#include "types.h"
#include "rel/main_rel/task_types.h"

/* rel/option/name_entry.c */
void option_name_entry_init(TaskManager *main_manager, TaskManager *disp_manager, u8 port);
s32 option_name_entry_update(void);
void option_name_entry_exit(void);
void option_name_entry_get_name(char *dest);
void option_name_entry_resume(void);

#endif
