#ifndef REL_MAIN_REL__PROLOG_D_API_H
#define REL_MAIN_REL__PROLOG_D_API_H

#include "types.h"
#include "rel/main_rel/task_types.h"

/* rel/main_rel/_prolog_d.c */
TaskNode *event_set_free_func(u32 id, void (*on_free)(void *, u32));
TaskCallback event_set_current_func(TaskCallback func);
TaskNode *event_finish_current(void);
void event_exec(void);
void event_exit(void);

#endif
